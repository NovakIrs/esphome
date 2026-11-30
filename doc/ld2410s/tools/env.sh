#!/usr/bin/env bash
# Common settings for the ld2410s test tools. Sourced by the other scripts.
# Override any value in tools/local.env (not committed).

TOOLS_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
WORK_DIR="${WORK_DIR:-$TOOLS_DIR/work}"
VENV_DIR="${VENV_DIR:-$TOOLS_DIR/.venv}"

# Home Assistant Samba share holding the ESPHome configs
HA_SMB="${HA_SMB:-//homeassistant.ka11/config}"
HA_ESPHOME_DIR="${HA_ESPHOME_DIR:-esphome}"
HA_USER="${HA_USER:-}"
HA_PASS="${HA_PASS:-}"
# Home Assistant API (tools/ha-rename-entities.py): base URL and a long-lived access token
HA_URL="${HA_URL:-http://homeassistant.ka11:8123}"
HA_TOKEN="${HA_TOKEN:-}"

# Test device
DEVICE_HOST="${DEVICE_HOST:-esp32-829d5c.local}"
DEVICE_CONFIG="${DEVICE_CONFIG:-ds-esp32-829d5c-upstream.yaml}"
SERIAL_PORT="${SERIAL_PORT:-/dev/ttyUSB0}"
SERIAL_BAUD="${SERIAL_BAUD:-115200}"

# ESPHome source installed into the venv: a local checkout (e.g. a worktree of ld2410s-dev-2) or a pip spec
ESPHOME_SRC="${ESPHOME_SRC:-git+https://github.com/esphome/esphome.git@dev}"

if [[ -f "$TOOLS_DIR/local.env" ]]; then
  # shellcheck source=/dev/null
  source "$TOOLS_DIR/local.env"
fi

HA_SYNC_DIR="$WORK_DIR/ha-config"
HA_CONFIG_DIR="$HA_SYNC_DIR/$HA_ESPHOME_DIR"
LOG_DIR="$WORK_DIR/logs"
mkdir -p "$WORK_DIR" "$LOG_DIR"

# Read one key from the downloaded secrets.yaml without printing it
secret() {
  local key="$1"
  grep -E "^${key}:" "$HA_CONFIG_DIR/secrets.yaml" 2>/dev/null | head -1 |
    sed -E 's/^[^:]+:[[:space:]]*//; s/[[:space:]]+#.*$//; s/^"(.*)"$/\1/; s/^'"'"'(.*)'"'"'$/\1/'
}

esphome_cmd() {
  if [[ ! -x "$VENV_DIR/bin/esphome" ]]; then
    echo "ESPHome is not installed; run tools/setup.sh first" >&2
    return 1
  fi
  "$VENV_DIR/bin/esphome" "$@"
}
