#!/usr/bin/env bash
# Compile a config (if needed) and flash it over WiFi (OTA). Usage: ota-upload.sh [config.yaml] [--no-compile]
# Needs tools/setup.sh and tools/ha-sync.sh first. Preferred over USB on esp32-829d5c: USB flashing shares the
# radar's UART pins and leaves the LD2410S hung until a power cycle.
set -euo pipefail
source "$(dirname "${BASH_SOURCE[0]}")/env.sh"

config="${1:-$HA_CONFIG_DIR/$DEVICE_CONFIG}"
shift || true
compile=1
if [[ "${1:-}" == "--no-compile" ]]; then
  compile=0
fi
cd "$(dirname "$config")"
log="$LOG_DIR/ota-upload-$(date +%Y%m%d-%H%M%S).log"
if [[ "$compile" -eq 1 ]]; then
  esphome_cmd compile "$(basename "$config")" 2>&1 | tee "$log"
fi
esphome_cmd upload "$(basename "$config")" --device "$DEVICE_HOST" 2>&1 | tee -a "$log"
