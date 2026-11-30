#!/usr/bin/env bash
# Create the Python venv and install ESPHome from ESPHOME_SRC (a local checkout is installed editable).
set -euo pipefail
source "$(dirname "${BASH_SOURCE[0]}")/env.sh"

if [[ ! -x "$VENV_DIR/bin/python" ]]; then
  python3 -m venv "$VENV_DIR"
fi
"$VENV_DIR/bin/python" -m pip install --upgrade pip wheel >/dev/null
if [[ -d "$ESPHOME_SRC" ]]; then
  "$VENV_DIR/bin/python" -m pip install -e "$ESPHOME_SRC"
else
  "$VENV_DIR/bin/python" -m pip install "$ESPHOME_SRC"
fi
"$VENV_DIR/bin/python" -m pip install websockets >/dev/null  # for ha-rename-entities.py
"$VENV_DIR/bin/esphome" version
if ! id -nG | tr ' ' '\n' | grep -qx dialout; then
  echo "Note: $(id -un) is not in the dialout group; USB logs and uploads need:" >&2
  echo "  sudo usermod -aG dialout $(id -un)   (then log in again)" >&2
fi
