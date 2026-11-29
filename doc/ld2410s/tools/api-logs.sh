#!/usr/bin/env bash
# Show logs over the native API with `esphome logs`. Usage: api-logs.sh [config.yaml]
# Needs tools/setup.sh and tools/ha-sync.sh first.
set -euo pipefail
source "$(dirname "${BASH_SOURCE[0]}")/env.sh"

config="${1:-$HA_CONFIG_DIR/$DEVICE_CONFIG}"
cd "$(dirname "$config")"
esphome_cmd logs "$(basename "$config")" --device "$DEVICE_HOST" | tee "$LOG_DIR/api-$(date +%Y%m%d-%H%M%S).log"
