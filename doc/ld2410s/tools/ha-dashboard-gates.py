#!/usr/bin/env python3
"""Show the per-gate thresholds of the test device as a two-row table on the "DS ESP32 LD2410S" dashboard view.

Usage: ha-dashboard-gates.py [--apply] [--columns N]
Removes the v2 threshold cards (one gate selector plus trigger, hold and SNR numbers, and the table text sensors)
and adds a full-width section with the trigger and hold threshold of gates 0-15, N gates per row (default 16).
Each gate is a tile with -1/+1 buttons; a click on its name opens the entity dialog. Running it again replaces the
section it added.
Without --apply only the result is printed. Needs HA_URL and HA_TOKEN in tools/local.env.
"""

import asyncio
import json
import pathlib
import re
import subprocess
import sys
import time

import websockets

TOOLS = pathlib.Path(__file__).resolve().parent
DASHBOARD = "lovelace"
VIEW_PATH = "ld2410s_DS2"
GATES = 16
ENTITY = "number.829d5c_ld2410s_gate_{gate}_{kind}"
# Cards that use any of these IDs are the v2 threshold cards
OLD_IDS = re.compile(r"esp32_829d5c_(threshold_|trigththresholdresholdger_selected_gate|tthreshold_snr)")
# A section holding this entity is the table this script added
MARKER = "829d5c_ld2410s_gate_0_trigger"


def threshold_rows(kind: str, title: str, columns: int) -> list[dict]:
    """One horizontal stack per row of gates; each tile shows the value between -1 and +1 buttons."""
    rows = []
    for first in range(0, GATES, columns):
        tiles = [
            {
                "type": "tile",
                "entity": ENTITY.format(gate=g, kind=kind),
                "name": str(g),
                "vertical": True,
                "hide_state": True,
                "features_position": "bottom",
                "features": [{"type": "numeric-input", "style": "buttons"}],
            }
            for g in range(first, min(first + columns, GATES))
        ]
        stack = {"type": "horizontal-stack", "cards": tiles, "grid_options": {"columns": "full", "rows": "auto"}}
        if first == 0:
            stack["title"] = title
        rows.append(stack)
    return rows


def gate_section(columns: int) -> dict:
    return {
        "type": "grid",
        "column_span": 10,
        "cards": [
            {"type": "heading", "heading": "Gate thresholds", "heading_style": "title", "icon": "mdi:table"},
            *threshold_rows("trigger", "Trigger threshold (dB)", columns),
            *threshold_rows("hold", "Hold threshold (dB)", columns),
        ],
    }


def load_env() -> dict[str, str]:
    out = subprocess.run(
        ["bash", "-c", f"set -a && source {TOOLS}/env.sh && env"], capture_output=True, text=True, check=True
    ).stdout
    return dict(line.split("=", 1) for line in out.splitlines() if "=" in line)


def rework(config: dict, columns: int) -> tuple[dict, list[str]]:
    config = json.loads(json.dumps(config))
    view = next(v for v in config["views"] if v.get("path") == VIEW_PATH)
    changes = []
    sections = []
    for section in view["sections"]:
        if MARKER in json.dumps(section):
            changes.append("replace the gate table section added earlier")
            continue
        kept = [card for card in section.get("cards", []) if not OLD_IDS.search(json.dumps(card))]
        if len(kept) != len(section.get("cards", [])):
            changes.append(f"remove {len(section['cards']) - len(kept)} v2 threshold cards")
            section["cards"] = kept
        sections.append(section)
    # Before the logbook section, which is the last one
    sections.insert(len(sections) - 1 if sections and sections[-1]["cards"][:1] and
                    sections[-1]["cards"][0].get("type") == "logbook" else len(sections), gate_section(columns))
    changes.append(f"add the gate table section ({GATES} gates x trigger/hold, {columns} per row)")
    view["sections"] = sections
    return config, changes


async def main() -> int:
    env = load_env()
    url, token = env.get("HA_URL", "http://homeassistant.ka11:8123"), env.get("HA_TOKEN", "")
    if not token:
        print("Set HA_TOKEN (a long-lived access token) in tools/local.env", file=sys.stderr)
        return 1
    ws_url = re.sub(r"^http", "ws", url.rstrip("/")) + "/api/websocket"
    async with websockets.connect(ws_url, max_size=None) as ws:
        await ws.recv()
        await ws.send(json.dumps({"type": "auth", "access_token": token}))
        if json.loads(await ws.recv()).get("type") != "auth_ok":
            print("Authentication failed", file=sys.stderr)
            return 1
        msg_id = 0

        async def call(payload: dict):
            nonlocal msg_id
            msg_id += 1
            await ws.send(json.dumps({"id": msg_id, **payload}))
            while True:
                reply = json.loads(await ws.recv())
                if reply.get("id") == msg_id:
                    if not reply.get("success"):
                        raise RuntimeError(reply.get("error"))
                    return reply.get("result")

        ids = {e["entity_id"] for e in await call({"type": "config/entity_registry/list"})}
        needed = [ENTITY.format(gate=g, kind=k) for k in ("trigger", "hold") for g in range(GATES)]
        if missing := [e for e in needed if e not in ids]:
            print(f"Gate entities missing in Home Assistant, stopping: {', '.join(missing)}", file=sys.stderr)
            return 1
        config = await call({"type": "lovelace/config", "url_path": DASHBOARD})
        columns = int(sys.argv[sys.argv.index("--columns") + 1]) if "--columns" in sys.argv else GATES
        fixed, changes = rework(config, columns)
        print("\n".join(changes))
        if "--apply" not in sys.argv:
            print("Dry run; run with --apply to save")
            return 0
        backup = TOOLS / "work" / "ha-backup" / (time.strftime("%Y%m%d-%H%M%S") + "-dashboard-gates")
        backup.mkdir(parents=True)
        (backup / f"lovelace.{DASHBOARD}.json").write_text(json.dumps(config, indent=1, ensure_ascii=False))
        await call({"type": "lovelace/config/save", "url_path": DASHBOARD, "config": fixed})
        if await call({"type": "lovelace/config", "url_path": DASHBOARD}) != fixed:
            print(f"Saved dashboard differs from the reworked one; backup in {backup}", file=sys.stderr)
            return 1
        print(f"Saved and verified; backup in {backup}")
    return 0


if __name__ == "__main__":
    sys.exit(asyncio.run(main()))
