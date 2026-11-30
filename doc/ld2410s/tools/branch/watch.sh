#!/usr/bin/env bash
# Usage: watch.sh SECONDS - wait for the device web server, then print ld2410s log lines and radar entity states
T="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
source "$T/env.sh"
for i in $(seq 1 24); do c=$(curl -s -m 2 -o /dev/null -w '%{http_code}' "http://$DEVICE_HOST/"); [ "$c" = 401 ] && break; sleep 5; done
"$T/web-logs.sh" "${1:-40}" 2>/dev/null | sed 's/\x1b\[[0-9;]*m//g' | grep -aE 'ld2410s|STATE' | grep -av '> FD:FC'
