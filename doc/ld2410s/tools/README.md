# ld2410s — tools for testing, logging and upload

Scripts for working with the test device from [../hardware.md](../hardware.md). They can be run from any folder.

| File | Purpose |
| --- | --- |
| `env.sh` | shared settings; reads `local.env` |
| `local.env.example` | example for `local.env` (user and password for the HA share, device address, port) |
| `setup.sh` | creates `.venv` and installs ESPHome from `ESPHOME_SRC` (local checkout or pip spec) |
| `ha-sync.sh` | copies ESPHome configurations from the HA share into `work/ha-config/` (the HA side is only read) |
| `prepare-config.sh` | copies `configs/` next to the HA configurations in `work/ha-config/esphome/` |
| `configs/ds-esp32-829d5c-upstream.yaml` | copy of the device's HA configuration with ld2410s from upstream ESPHome `dev` (default `DEVICE_CONFIG`) |
| `configs/radar/ld2410s-upstream.yaml` | radar package without `external_components`: the component from the ESPHome installed in `.venv`, all current entities |
| `web-logs.sh [seconds]` | logs and state changes via the device's web server (`/events`) |
| `api-logs.sh [config.yaml]` | logs via the native API (`esphome logs`) |
| `serial-log.py [--hex]` | reads the USB serial port without resetting the board |
| `ota-upload.sh [config.yaml] [--no-compile]` | compiles and flashes over WiFi (OTA); recommended |
| `ha-rename-entities.py [--apply]` | renames the entity IDs of the test device in HA (`829d5c_esp32_*`, `829d5c_ld2410s_*`, `829d5c_bmp280_*`); without `--apply` only shows the plan; needs `HA_TOKEN` |
| `ha-fix-dashboard.py [--apply]` | in the cards of the Overview dashboard, changes the old entity IDs of the test device to the new ones (`minimal_output` → `standard_output` with reversed state conditions); does not touch cards of entities that no longer exist; makes a backup in `work/ha-backup/` before writing |
| `ha-dashboard-gates.py [--apply] [--columns N]` | on the "DS ESP32 LD2410S" view, creates the "Gates" section: a column per gate, rows distance / trigger with +1 and −1 / hold relative to trigger with +1 and −1 / energy (only with standard output); removes the v2 threshold cards and the `energy_values` card; needs [ha-scripts.yaml](ha-scripts.yaml) in HA `scripts.yaml` and [ha-package-ld2410s-gates.yaml](ha-package-ld2410s-gates.yaml) in HA `packages/sensors/ld2410s_829d5c_gates.yaml`; running it again replaces the section |
| `usb-upload.sh [config.yaml]` | compiles and flashes over USB (`esphome run --device`); the radar locks up afterwards |

## First run

```bash
cd doc/ld2410s/tools
cp local.env.example local.env && chmod 600 local.env   # fill in HA_USER and HA_PASS
./setup.sh
./ha-sync.sh
./prepare-config.sh
./web-logs.sh 30
./ota-upload.sh        # flashes ds-esp32-829d5c-upstream.yaml over WiFi
```

## What is not committed

The `.gitignore` in this folder excludes:

- `local.env` — user and password for the HA share;
- `work/` — copy of the HA configurations (including `secrets.yaml`) and logs (`work/logs/`);
- `.venv/` — Python environment.

## Notes

- The USB port (`/dev/ttyUSB0`) belongs to the `dialout` group; without membership, `serial-log.py` and `usb-upload.sh`
  do not work: `sudo usermod -aG dialout $USER`, then log in again.
- On `esp32-829d5c` the radar uses the same UART as USB, so the serial output mixes the log and the commands to the
  radar; for logs, `web-logs.sh` or `api-logs.sh` is more reliable.
- This branch keeps only configurations for the upstream version. A code branch (v3–v7, dev-2) is tested without new
  files here: point `ESPHOME_SRC` at that branch's worktree and run `setup.sh` again; the component is then taken from
  that checkout.
