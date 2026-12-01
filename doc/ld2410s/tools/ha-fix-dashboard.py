#!/usr/bin/env python3
"""Point the Home Assistant dashboard cards at the renamed entity IDs of the test device.

Usage: ha-fix-dashboard.py [--apply]
Without --apply only the changes are printed. Needs HA_URL and HA_TOKEN (a long-lived access token) in tools/local.env.
Only entity IDs inside existing cards are changed; cards whose entity no longer exists are left alone. With --apply the
current dashboard is saved to tools/work/ha-backup/<time>-dashboard/ first and read back after saving.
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

# Old ID -> new ID. The first group is the same entity (same unique_id) under a new ID, the rest are the
# entities of the v2 config replaced by the same function in the dev-2 config.
RENAME = {
    "binary_sensor.ds_presence2": "binary_sensor.829d5c_ld2410s_presence",
    "sensor.ds_moving_distance2": "sensor.829d5c_ld2410s_target_distance",
    "sensor.ds_2_pressure": "sensor.829d5c_bmp280_pressure",
    "sensor.ds_temperature_2": "sensor.829d5c_bmp280_temperature",
    "sensor.esp32_829d5c_uptime": "sensor.829d5c_esp32_uptime",
    "switch.esp32_829d5c_restart": "switch.829d5c_esp32_restart",
    "switch.esp32_829d5c_restart_safe_mode": "switch.829d5c_esp32_restart_safe_mode",
    "switch.esp32_829d5c_restart_with_factory_default_settings": "switch.829d5c_esp32_restart_with_factory_default_settings",
    "switch.esp32_829d5c_shutdown": "switch.829d5c_esp32_shutdown",
    "binary_sensor.esp32_829d5c_calibration_running": "binary_sensor.829d5c_ld2410s_calibration_running",
    "button.esp32_829d5c_factory_reset": "button.829d5c_ld2410s_factory_reset",
    "button.esp32_829d5c_start_auto_calibration": "button.829d5c_ld2410s_auto_calibration",
    "sensor.esp32_829d5c_calibration_progress": "sensor.829d5c_ld2410s_calibration_progress",
    "sensor.esp32_829d5c_firmware_version": "sensor.829d5c_ld2410s_firmware",
    "number.esp32_829d5c_min_detect_distance": "number.829d5c_ld2410s_min_distance",
    "number.esp32_829d5c_max_detect_distance": "number.829d5c_ld2410s_max_distance",
    "number.esp32_829d5c_no_detect_report_delay": "number.829d5c_ld2410s_no_delay",
    "number.esp32_829d5c_status_reporting_frequency": "number.829d5c_ld2410s_status_reporting_frequency",
    "number.esp32_829d5c_distance_reporting_frequency": "number.829d5c_ld2410s_distance_reporting_frequency",
    "select.esp32_829d5c_response_speed": "select.829d5c_ld2410s_response_speed",
    # wifi-diag.yaml and esp32-debug.yaml, back in the device config since 1. 12. 2026
    **{
        f"sensor.esp32_829d5c_{name}": f"sensor.829d5c_esp32_{name}"
        for name in (
            "mac_wifi_address", "ip_address", "dns_address", "connected_ssid", "connected_bssid",
            "wifi_signal_percent", "wifi_signal_db", "latest_scan_results", "device_info",
        )
    },
}
# Old switch -> new switch with the opposite meaning: state conditions on it are flipped and the card name follows
INVERTED = {
    "switch.esp32_829d5c_minimal_output": ("switch.829d5c_ld2410s_standard_output", "Minimal output", "Standard output"),
}


def load_env() -> dict[str, str]:
    out = subprocess.run(
        ["bash", "-c", f"set -a && source {TOOLS}/env.sh && env"], capture_output=True, text=True, check=True
    ).stdout
    return dict(line.split("=", 1) for line in out.splitlines() if "=" in line)


def fix(node, changes: list[str]):
    if isinstance(node, list):
        return [fix(item, changes) for item in node]
    if isinstance(node, str):
        if node in RENAME:
            changes.append(f"{node} -> {RENAME[node]}")
            return RENAME[node]
        if node in INVERTED:
            changes.append(f"{node} -> {INVERTED[node][0]} (inverted)")
            return INVERTED[node][0]
        return node
    if not isinstance(node, dict):
        return node
    inverted = {new: (old_name, new_name) for new, old_name, new_name in INVERTED.values()}
    was_inverted = node.get("entity") in INVERTED
    node = {key: fix(value, changes) for key, value in node.items()}
    if was_inverted and node.get("condition") == "state" and node.get("state") in ("on", "off"):
        node["state"] = "off" if node["state"] == "on" else "on"
        changes.append(f"  condition on {node['entity']}: state -> {node['state']}")
    if was_inverted and node.get("name") == inverted[node["entity"]][0]:
        node["name"] = inverted[node["entity"]][1]
        changes.append(f"  card name -> {node['name']}")
    return node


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
        targets = list(RENAME.values()) + [new for new, _, _ in INVERTED.values()]
        if missing := [t for t in targets if t not in ids]:
            print(f"New IDs missing in Home Assistant, stopping: {', '.join(missing)}", file=sys.stderr)
            return 1
        config = await call({"type": "lovelace/config", "url_path": DASHBOARD})
        changes: list[str] = []
        fixed = fix(config, changes)
        print("\n".join(changes) or "Nothing to change")
        print(f"\n{sum(not c.startswith(' ') for c in changes)} IDs to change")
        if not changes or "--apply" not in sys.argv:
            print("Dry run; run with --apply to save" if changes else "")
            return 0
        backup = TOOLS / "work" / "ha-backup" / (time.strftime("%Y%m%d-%H%M%S") + "-dashboard")
        backup.mkdir(parents=True)
        (backup / f"lovelace.{DASHBOARD}.json").write_text(json.dumps(config, indent=1, ensure_ascii=False))
        await call({"type": "lovelace/config/save", "url_path": DASHBOARD, "config": fixed})
        if await call({"type": "lovelace/config", "url_path": DASHBOARD}) != fixed:
            print(f"Saved dashboard differs from the fixed one; backup in {backup}", file=sys.stderr)
            return 1
        print(f"Saved and verified; backup in {backup}")
    return 0


if __name__ == "__main__":
    sys.exit(asyncio.run(main()))
