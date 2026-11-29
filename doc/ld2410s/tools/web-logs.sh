#!/usr/bin/env bash
# Stream logs and state changes from the device's web server (/events). Usage: web-logs.sh [seconds]
# Needs tools/ha-sync.sh first (web server login comes from secrets.yaml).
set -euo pipefail
source "$(dirname "${BASH_SOURCE[0]}")/env.sh"

seconds="${1:-0}"
user="$(secret web_server_username)"
pass="$(secret web_server_password)"
log="$LOG_DIR/web-$(date +%Y%m%d-%H%M%S).log"
args=(-s -N --anyauth -u "$user:$pass" "http://$DEVICE_HOST/events")
if [[ "$seconds" -gt 0 ]]; then
  args=(-m "$seconds" "${args[@]}")
fi
echo "Logging to $log" >&2
curl "${args[@]}" | python3 -u -c '
import json, sys, time
event = None
for line in sys.stdin:
    line = line.rstrip("\r\n")
    if line.startswith("event: "):
        event = line[7:]
    elif line.startswith("data: ") and event in ("log", "state"):
        data = line[6:]
        if event == "state":
            try:
                d = json.loads(data)
                data = "STATE %s = %s" % (d.get("name_id", d.get("id")), d.get("state", d.get("value")))
            except ValueError:
                pass
        print(time.strftime("%H:%M:%S"), data, flush=True)
' | tee "$log" || true
