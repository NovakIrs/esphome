#!/usr/bin/env bash
# Copy the test configs from tools/configs next to the Home Assistant configs, so their !include paths resolve.
# Needs tools/ha-sync.sh first. Nothing is written to Home Assistant.
set -euo pipefail
source "$(dirname "${BASH_SOURCE[0]}")/env.sh"

if [[ ! -f "$HA_CONFIG_DIR/secrets.yaml" ]]; then
  echo "Run tools/ha-sync.sh first" >&2
  exit 1
fi
cp -r "$TOOLS_DIR/configs/." "$HA_CONFIG_DIR/"
(cd "$TOOLS_DIR/configs" && find . -name '*.yaml' | sed 's|^\./||' | sort)
