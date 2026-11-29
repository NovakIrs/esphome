#!/usr/bin/env bash
# Compile a config and flash it over USB. Usage: usb-upload.sh [config.yaml] [--no-logs]
# Needs tools/setup.sh, tools/ha-sync.sh and membership in the dialout group.
set -euo pipefail
source "$(dirname "${BASH_SOURCE[0]}")/env.sh"

config="${1:-$HA_CONFIG_DIR/$DEVICE_CONFIG}"
shift || true
if [[ ! -w "$SERIAL_PORT" ]]; then
  echo "No write access to $SERIAL_PORT (dialout group?)" >&2
  exit 1
fi
cd "$(dirname "$config")"
esphome_cmd run "$(basename "$config")" --device "$SERIAL_PORT" "$@"
