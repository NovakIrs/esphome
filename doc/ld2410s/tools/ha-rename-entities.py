#!/usr/bin/env python3
"""Rename the Home Assistant entity IDs of the test device to 829d5c_esp32_*, 829d5c_ld2410s_* and 829d5c_bmp280_*.

Usage: ha-rename-entities.py [--apply]
Without --apply only the plan is printed. Needs HA_URL and HA_TOKEN (a long-lived access token) in tools/local.env.
Home Assistant does not update automations, scripts or dashboards that use the old IDs; the plan lists where
each old ID is still referenced (from tools/work/ha-storage, refreshed by this script over the share).
"""

import asyncio
import json
import os
import pathlib
import re
import subprocess
import sys

import websockets

TOOLS = pathlib.Path(__file__).resolve().parent
DEVICE_MAC = "24:0a:c4:82:9d:5c"
PREFIX = "829d5c"


def load_env() -> dict[str, str]:
    out = subprocess.run(
        ["bash", "-c", f"set -a && source {TOOLS}/env.sh && env"], capture_output=True, text=True, check=True
    ).stdout
    return dict(line.split("=", 1) for line in out.splitlines() if "=" in line)


def slug(text: str) -> str:
    return re.sub(r"_+", "_", re.sub(r"[^a-z0-9]+", "_", text.lower())).strip("_")


def group_and_name(entity: dict) -> tuple[str, str] | None:
    """Pick the group (esp32, ld2410s, bmp280) and the short name for one entity of the device."""
    name = entity.get("original_name") or ""
    platform = entity.get("platform")
    if platform == "derivative":
        return "bmp280", "pressure_derivative"
    base = slug(re.sub(r"^(esp32[-_]829d5c|ld2410s)\s+", "", name, flags=re.IGNORECASE))
    if entity["entity_id"].startswith("update."):
        return "esp32", "firmware"
    if base in ("temperature", "pressure"):
        return "bmp280", base
    if base in ("uptime", "restart", "restart_safe_mode", "shutdown", "restart_with_factory_default_settings"):
        return "esp32", base
    # wifi-diag.yaml (names "ESP IP Address", "WiFi Signal dB", ...) and esp32-debug.yaml
    if base.startswith(("esp_", "wifi_")) or base in (
        "heap_free", "heap_max_block", "loop_time", "cpu_frequency", "device_info", "reset_reason",
    ):
        return "esp32", base.removeprefix("esp_")
    if name.lower() in ("presence",):
        return "ld2410s", "presence"
    return "ld2410s", base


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

        async def call(payload: dict) -> dict:
            nonlocal msg_id
            msg_id += 1
            await ws.send(json.dumps({"id": msg_id, **payload}))
            while True:
                reply = json.loads(await ws.recv())
                if reply.get("id") == msg_id:
                    if not reply.get("success"):
                        raise RuntimeError(reply.get("error"))
                    return reply["result"]

        devices = await call({"type": "config/device_registry/list"})
        device = next(d for d in devices if [ "mac", DEVICE_MAC] in d.get("connections", []))
        entities = [e for e in await call({"type": "config/entity_registry/list"}) if e.get("device_id") == device["id"]]

        plan = []
        for entity in sorted(entities, key=lambda e: e["entity_id"]):
            picked = group_and_name(entity)
            domain = entity["entity_id"].split(".", 1)[0]
            new_id = f"{domain}.{PREFIX}_{picked[0]}_{picked[1]}"
            if new_id != entity["entity_id"]:
                plan.append((entity["entity_id"], new_id))

        storage = TOOLS / "work" / "ha-storage"
        texts = {p.name: p.read_text(errors="ignore") for p in storage.glob("*") if p.is_file() and "registry" not in p.name}
        print(f"Device: {device.get('name_by_user') or device['name']}, {len(entities)} entities, {len(plan)} to rename\n")
        new_ids = [n for _, n in plan]
        if len(set(new_ids)) != len(new_ids):
            print("Two entities would get the same ID; stopping", file=sys.stderr)
            return 1
        for old, new in plan:
            refs = [name for name, text in texts.items() if re.search(r"\b" + re.escape(old) + r"\b", text)]
            print(f"{old:72} -> {new}" + (f"   (used in {', '.join(refs)})" if refs else ""))
        if "--apply" not in sys.argv:
            print("\nDry run; run with --apply to rename")
            return 0
        for old, new in plan:
            await call({"type": "config/entity_registry/update", "entity_id": old, "new_entity_id": new})
            print(f"renamed {old} -> {new}")
    return 0


if __name__ == "__main__":
    sys.exit(asyncio.run(main()))
