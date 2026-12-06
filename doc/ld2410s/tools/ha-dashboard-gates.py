#!/usr/bin/env python3
"""Show the per-gate settings of the test device as a table on the "DS ESP32 LD2410S" dashboard view.

Usage: ha-dashboard-gates.py [--apply] [--columns N]
Puts the detection state (tile colored by state: Clear red, Presence check green, Presence white, Absence check
blue; hidden while unavailable) and the target gate after the presence tile in the section with factory reset.
Puts the wake-up range extension after the maximum distance tile, with the same look.
When number.*_scan_time exists (v5), adds its tile with - / + buttons after the calibration progress.
Adds a full-width section with one column per gate, N gates per row (default 16), and these rows:
  distance the gate covers; trigger, confirm, hold and still thresholds (still only gates 0-7) with +1/-1 buttons;
  energy of every frame, only while the output mode is not Minimal.
The buttons run script.ld2410s_threshold_step (copy in tools/ha-scripts.yaml), which has to be in Home Assistant
first.
It also removes the v2 threshold cards and the card of the old energy_values text sensor, and makes the
output mode select always visible (it replaces the standard output switch of v6 to v8). Running it again replaces the section it added.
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
GATE_WIDTH_M = 0.7
PREFIX = "829d5c_ld2410s"
THRESHOLD = f"number.{PREFIX}_gate_{{gate}}_{{kind}}"
# Threshold tables in the order of the detection states that use them, with the number of gates each has
THRESHOLDS = (("trigger", GATES), ("confirm", GATES), ("hold", GATES), ("still", 8))
ENERGY_FRAME = f"sensor.{PREFIX}_gate_{{gate}}_energy_frame"
# Output mode select (v9); it replaced the standard output switch of v6 to v8
OUTPUT_MODE = f"select.{PREFIX}_output_mode"
OLD_STANDARD_OUTPUT = f"switch.{PREFIX}_standard_output"
CALIBRATION_PROGRESS = f"sensor.{PREFIX}_calibration_progress"
# Calibration scan time number (v5); its tile is added only when the entity exists
SCAN_TIME = f"number.{PREFIX}_scan_time"
DETECTION_STATE = f"sensor.{PREFIX}_detection_state_text"
PRESENCE = f"binary_sensor.{PREFIX}_presence"
FACTORY_RESET = f"button.{PREFIX}_factory_reset"
MAX_DISTANCE = f"number.{PREFIX}_max_distance"
TARGET_GATE = f"sensor.{PREFIX}_target_gate"
WAKE_UP_RANGE_EXTENSION = f"number.{PREFIX}_wake_up_range_extension"
# Cards that use any of these IDs are the v2 threshold cards or the old energy text sensor
OLD_IDS = re.compile(r"esp32_829d5c_(threshold_|trigththresholdresholdger_selected_gate|tthreshold_snr)|"
                     rf"{PREFIX}_energy_values")
# A section holding this entity is the table this script added
MARKER = f"{PREFIX}_gate_0_trigger"
# Home Assistant script (scripts.yaml) that adds a step to a number within its min and max
STEP_SCRIPT = "script.ld2410s_threshold_step"
FULL_ROW = {"columns": "full", "rows": "auto"}
# Tile color for each detection state text, the same colors as the living-room RGB LED automation
DETECTION_STATE_COLORS = (("Clear", "red"), ("Presence check", "green"), ("Presence", "white"),
                          ("Absence check", "blue"))


def step_button(entity: str, step: int) -> dict:
    """A button that runs the step script; the number domain has no increment action of its own."""
    action = {"action": "perform-action", "perform_action": STEP_SCRIPT, "data": {"number_entity": entity, "step": step}}
    return {
        "type": "button",
        "icon": "mdi:plus" if step > 0 else "mdi:minus",
        "show_name": False,
        "show_state": False,
        "icon_height": "20px",
        "tap_action": action,
        "hold_action": {"action": "none"},
    }


def value(entity: str, dialog_entity: str | None = None) -> dict:
    """Only the value, no icon or name; a click opens the dialog of dialog_entity (default: entity)."""
    more_info = {"action": "more-info"} | ({"entity": dialog_entity} if dialog_entity else {})
    return {
        "type": "button",
        "entity": entity,
        "show_name": False,
        "show_icon": False,
        "show_state": True,
        "tap_action": more_info,
        "hold_action": {"action": "none"},
    }


def row(cards: list[dict], title: str | None, **extra) -> dict:
    stack = {"type": "horizontal-stack", "cards": cards, "grid_options": FULL_ROW, **extra}
    if title:
        stack["title"] = title
    return stack


def gate_rows(gates: range, titles: bool) -> list[dict]:
    def stepped(shown: str, stepped_entity: str) -> dict:
        return {
            "type": "vertical-stack",
            "cards": [step_button(stepped_entity, 1), value(shown, stepped_entity), step_button(stepped_entity, -1)],
        }

    def distance(gate: int) -> dict:
        text = f"{gate * GATE_WIDTH_M:.1f}–{(gate + 1) * GATE_WIDTH_M:.1f}"
        return {"type": "heading", "heading": text, "heading_style": "subtitle"}

    def threshold(gate: int, kind: str, count: int) -> dict:
        if gate >= count:  # the module has no still threshold past gate 7
            return {"type": "heading", "heading": "–", "heading_style": "subtitle"}
        entity = THRESHOLD.format(gate=gate, kind=kind)
        return stepped(entity, entity)

    only_standard = [{"condition": "state", "entity": OUTPUT_MODE, "state_not": "Minimal"}]
    return [
        row([distance(g) for g in gates], "Gate distance (m)" if titles else None),
        *(row([threshold(g, kind, count) for g in gates], f"{kind.capitalize()} threshold (dB)" if titles else None)
          for kind, count in THRESHOLDS),
        row([value(ENERGY_FRAME.format(gate=g)) for g in gates], "Energy of every frame (dB)" if titles else None,
            visibility=only_standard),
    ]


def gate_section(columns: int) -> dict:
    rows = []
    for first in range(0, GATES, columns):
        rows += gate_rows(range(first, min(first + columns, GATES)), first == 0)
    return {
        "type": "grid",
        "column_span": 10,
        "cards": [
            {"type": "heading", "heading": "Gates", "heading_style": "title", "icon": "mdi:table"},
            *rows,
        ],
    }


def detection_row() -> dict:
    """Detection state and target gate, placed after the presence tile in the factory reset section."""
    # A tile color cannot follow the state, so one tile per state; none is shown while unavailable
    states = [{"type": "conditional",
               "conditions": [{"condition": "state", "entity": DETECTION_STATE, "state": text}],
               "card": {"type": "tile", "entity": DETECTION_STATE, "name": "Detection State", "color": color}}
              for text, color in DETECTION_STATE_COLORS]
    return {"type": "horizontal-stack",
            "cards": [*states, {"type": "tile", "entity": TARGET_GATE, "name": "Target Gate"}],
            "grid_options": {"columns": 12, "rows": "auto"}}


def load_env() -> dict[str, str]:
    out = subprocess.run(
        ["bash", "-c", f"set -a && source {TOOLS}/env.sh && env"], capture_output=True, text=True, check=True
    ).stdout
    return dict(line.split("=", 1) for line in out.splitlines() if "=" in line)


def move_after(sections: list[dict], entity: str, anchor: str, changes: list[str]) -> None:
    """Move the tile of entity right after the tile of anchor, also inside stacks, with the anchor's size."""
    def find(target: str, cards: list[dict] | None = None) -> tuple[list[dict], int] | None:
        for card_list in [cards] if cards is not None else [s.get("cards", []) for s in sections]:
            for index, card in enumerate(card_list):
                if card.get("type") == "tile" and card.get("entity") == target:
                    return card_list, index
                if "cards" in card and (found := find(target, card["cards"])):
                    return found
        return None

    if (moved := find(entity)) is None or (place := find(anchor)) is None:
        return
    cards, index = moved
    if cards is place[0] and index == place[1] + 1:
        return
    card = cards.pop(index)
    cards, index = find(anchor)
    card.pop("grid_options", None)
    if "grid_options" in cards[index]:
        card["grid_options"] = dict(cards[index]["grid_options"])
    cards.insert(index + 1, card)
    changes.append(f"move {entity} after {anchor}")


def replace_standard_output(cards: list[dict], changes: list[str]) -> None:
    """Replace the standard output switch tile, also inside grids and stacks, with the output mode select."""
    for i, card in enumerate(cards):
        if card.get("entity") == OLD_STANDARD_OUTPUT:
            cards[i] = {"type": "tile", "entity": OUTPUT_MODE, "name": "Output mode", "features_position": "bottom",
                        "features": [{"type": "select-options"}]}
            changes.append("replace the standard output switch with the output mode select")
        replace_standard_output(card.get("cards", []), changes)


def rework(config: dict, columns: int, scan_time: bool = False) -> tuple[dict, list[str]]:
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
            changes.append(f"remove {len(section['cards']) - len(kept)} v2 threshold or energy_values cards")
            section["cards"] = kept
        replace_standard_output(kept, changes)
        for card in kept:
            # The energy moved to the table, so the mode no longer takes turns with the old energy card
            if card.get("entity") == OUTPUT_MODE and card.pop("visibility", None) is not None:
                changes.append("show the output mode select always")
        sections.append(section)
    if scan_time and SCAN_TIME not in json.dumps(sections):
        sections[0].setdefault("cards", []).append(
            {"type": "tile", "entity": SCAN_TIME, "name": "Calibration Scan Time", "features_position": "bottom",
             "features": [{"type": "numeric-input", "style": "buttons"}]})
        changes.append("add the calibration scan time tile with - / + buttons")
    move_after(sections, SCAN_TIME, CALIBRATION_PROGRESS, changes)
    move_after(sections, OUTPUT_MODE, SCAN_TIME if scan_time else CALIBRATION_PROGRESS, changes)
    for section in sections:
        cards = section.get("cards", [])
        at = next((i for i, card in enumerate(cards) if card.get("entity") == MAX_DISTANCE), None)
        if at is None:
            continue
        # Same look as the maximum distance tile, right after it; drop the tile a previous run added
        tile = json.loads(json.dumps(cards[at])) | {"entity": WAKE_UP_RANGE_EXTENSION, "name": "Wake-up Range Extension"}
        cards[:] = [card for card in cards if card.get("entity") != WAKE_UP_RANGE_EXTENSION]
        cards.insert(cards.index(next(c for c in cards if c.get("entity") == MAX_DISTANCE)) + 1, tile)
        changes.append("put the wake-up range extension after maximum distance, styled like it")
        break
    else:
        print(f"No {MAX_DISTANCE} tile, wake-up range extension not placed", file=sys.stderr)
    for section in sections:
        cards = section.get("cards", [])
        if FACTORY_RESET not in json.dumps(cards):
            continue
        # Drop the row a previous run added, then put it right after the card holding the presence tile
        cards[:] = [card for card in cards if DETECTION_STATE not in json.dumps(card)]
        if (at := next((i for i, card in enumerate(cards) if PRESENCE in json.dumps(card)), None)) is None:
            print(f"No {PRESENCE} card in the factory reset section, detection state not placed", file=sys.stderr)
            break
        cards.insert(at + 1, detection_row())
        changes.append("put the detection state and target gate after presence in the factory reset section")
        break
    # Before the logbook section, which is the last one
    sections.insert(len(sections) - 1 if sections and sections[-1]["cards"][:1] and
                    sections[-1]["cards"][0].get("type") == "logbook" else len(sections), gate_section(columns))
    changes.append(f"add the gate table section ({GATES} gates, {columns} per row)")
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
        needed = [THRESHOLD.format(gate=g, kind=k) for k, count in THRESHOLDS for g in range(count)]
        needed += [ENERGY_FRAME.format(gate=g) for g in range(GATES)]
        needed += [STEP_SCRIPT, OUTPUT_MODE, DETECTION_STATE, TARGET_GATE, WAKE_UP_RANGE_EXTENSION]
        if missing := [e for e in needed if e not in ids]:
            print(f"Entities missing in Home Assistant, stopping: {', '.join(missing)}", file=sys.stderr)
            return 1
        config = await call({"type": "lovelace/config", "url_path": DASHBOARD})
        columns = int(sys.argv[sys.argv.index("--columns") + 1]) if "--columns" in sys.argv else GATES
        fixed, changes = rework(config, columns, SCAN_TIME in ids)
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
