#!/usr/bin/env bash
# Copy the ESPHome configs from the Home Assistant share into tools/work/ha-config (read only on the HA side).
set -euo pipefail
source "$(dirname "${BASH_SOURCE[0]}")/env.sh"

if [[ -z "$HA_USER" || -z "$HA_PASS" ]]; then
  echo "Set HA_USER and HA_PASS in tools/local.env" >&2
  exit 1
fi
auth="$(mktemp)"
trap 'rm -f "$auth"' EXIT
chmod 600 "$auth"
printf 'username = %s\npassword = %s\n' "$HA_USER" "$HA_PASS" >"$auth"

mkdir -p "$HA_SYNC_DIR"
tar_file="$(mktemp)"
trap 'rm -f "$auth" "$tar_file"' EXIT
# Archive the ESPHome folder without its git data and build cache, then keep only the YAML files
smbclient "$HA_SMB" -A "$auth" -D "$HA_ESPHOME_DIR" -TcX "$tar_file" .git .esphome .device-builder-peer-link-key.bin \
  >/dev/null 2>&1
tar -xf "$tar_file" -C "$HA_SYNC_DIR" --wildcards '*.yaml'
find "$HA_SYNC_DIR" -name '*.yaml' | sed "s|$HA_SYNC_DIR/||; s|^\./||" | sort
