# ld2410s — test hardware

State as of 29 Nov 2026. Passwords, keys and the content of `secrets.yaml` are not here; access to the Home Assistant
share is in `tools/local.env`, which is not committed ([tools/README.md](tools/README.md)).

## Device

| Item | Value |
| --- | --- |
| Name | `esp32-829d5c` (in the configuration "DnevnaSoba 829D5C ESP32 .186 LD2410S BMP280") |
| Board | `esp32dev`, ESP-IDF (`mcu/esp32-idf.yaml`) |
| IP | 192.168.11.186, `esp32-829d5c.local` (a comment in the configuration says .1.186; that address does not respond) |
| USB | `/dev/ttyUSB0`, Silicon Labs CP210x UART Bridge (`10c4:ea60`); user `novaki` is in the `dialout` group |
| Radar | LD2410S on UART `TX` / `RX` (GPIO1 / GPIO3, the same UART as the USB serial port) |
| Other | BMP280 on I2C (SDA GPIO21, SCL GPIO22, address 0x76) |

Because the radar uses the same UART as the USB connection, the logger does not write to USB: in normal operation
nothing appears on USB (commands to the radar are sent only at startup). Logs are read via the web server
(`tools/web-logs.sh`) or the API (`tools/api-logs.sh`). Flash over WiFi (`tools/ota-upload.sh`). Flashing over USB
(`tools/usb-upload.sh`) works, but afterwards the radar does not respond until the board is switched off and on
([Test history](#test-history)). Older configurations (`.esp32-829d5c-NovakIrs-ld2410s.yaml`,
`.esp32-829d5c-ld2410s-github-test.yaml`) use GPIO17 (TX) and GPIO16 (RX).

## Configurations on Home Assistant

Share `smb://homeassistant.ka11/config/esphome/`; the user and password are in `tools/local.env`. Writing to HA
happens only on the user's explicit request.
`tools/ha-sync.sh` makes a copy of the configurations in `tools/work/ha-config/` (not committed).

| File | Content |
| --- | --- |
| `ds-esp32-829d5c.yaml` | main configuration; includes one of `radar/ld2410s-*.yaml` |
| `radar/ld2410s-pr10452.yaml` | `external_components: github://pr#10452`, distance + presence |
| `radar/ld2410s-pr8486.yaml` | original v2 with all entities (thresholds as text sensors, calibration, energy, switch) |
| `radar/ld2410s-NovakIrs-ld2410s*.yaml` | variants with the fork's branches (`ld2410s`, `ld2410s_v1`, `ld2410s_dev`) |
| `radar/ld2410s-dev-2.yaml` | `github://NovakIrs/esphome@ld2410s-dev-2` with all entities of v3–v7 (16 gates × trigger/hold, factory reset, calibration, standard mode, energy); since 30 Nov 2026 |
| `common/logger-ld2410s.yaml` | logger `VERY_VERBOSE` for `ld2410s` |

29 Nov 2026, on the user's request: `radar/ld2410s-dev-2.yaml` was added on HA, and in `ds-esp32-829d5c.yaml` the
radar package was switched from `radar/ld2410s-NovakIrs-ld2410s_dev.yaml` to `radar/ld2410s-dev-2.yaml` (only that
line changed; backup in `tools/work/ha-backup/`). Before that, the device ran firmware from the `ld2410s_dev` branch:
the radar correctly sent short frames `6E 00 00 00 62` about every 2 s, and the BMP280 reported NA. The flashing
history is in [Test history](#test-history).

The local test configuration in [tools/configs/](tools/configs/) uses ld2410s from upstream ESPHome `dev` (without
`external_components`): `ds-esp32-829d5c-upstream.yaml` is the same HA configuration with the radar package
`radar/ld2410s-upstream.yaml`. `tools/prepare-config.sh` puts it next to the HA configurations in `tools/work/`; HA is
not changed. Checked with `esphome config` (ESPHome 2026.12.0-dev): valid. The code branches are tested with
`ESPHOME_SRC` pointing at their worktree ([tools/README.md](tools/README.md)).

## Test history

### 29 Nov 2026 — `ld2410s-dev-2` (= upstream `dev` `3cbed68ab`) on `esp32-829d5c`

Build: ESPHome 2026.12.0-dev from `tools/.venv`, ESP-IDF 6.1.1; RAM 27.2%, flash 53.5%.

1. **USB flashing** (`esphome run --device /dev/ttyUSB0`): successful, hash verified. After the restart the radar
   does not respond: `No acknowledgement for command 00FF, resending`, then `starting over in 15 s`, in a loop; not a
   single byte arrives on RX (not even dropped frames). TX works (the commands are visible on USB). The logger is on
   `UART0`, the radar on `UART1` routed to GPIO1/GPIO3, so the assignment is not the cause.
2. **Switching the board off and on**: the radar works immediately:

   ```text
   [D][ld2410s:400]: Firmware 1.1.1
   [D][ld2410s:382]: Parameters: gates 0 to 16, no delay 10 s, frequencies 80/80 dHz, response speed 5
   [D][ld2410s:345]: Setup done
   [W][component:326]: ld2410s cleared Warning flag
   ```

   Conclusion: during USB flashing, esptool and the bootloader send data over the pins the radar shares and lock it
   up; restarting the ESP does not recover it because the radar is powered from the board.
3. **OTA flashing** (`esphome upload --device 192.168.11.186`): 981,520 bytes (674,294 compressed), 9.7 s,
   "OTA successful". After the restart the radar works without switching power off: firmware 1.1.1, parameters read,
   no warnings about a missing acknowledgement.

The parameters on the module (16 gates, 10 s, 8.0/8.0 Hz, Normal) are the values from `factory_reset()` of the
original v2, not the factory values from the documentation (12 gates, 40 s, 4.0/0.5 Hz;
[analysis §4](analysis.md#4-factory-reset)): the v2 factory reset was run on this module earlier.

### 29–30 Nov 2026 — `ld2410s-v3-fw-check` and `ld2410s-dev-2` (v3–v7) over OTA

Build: ESPHome 2026.12.0-dev from the venv of the branch's worktree, ESP-IDF 6.1.1, local configuration with all
entities in `tools/work/` (not committed). All uploads over OTA.

- **v3:** firmware 1.1.1 read without the version text sensor, no warning.
- **Thresholds (v7):** reading and writing work; the unit on the wire is dB
  ([analysis §8](analysis.md#8-results-on-hardware-2930-nov-2026)).
- **Standard mode (v6):** switching in both directions works; the energy per gate is published.
- **Calibration (v5):** the first attempt locked up the module (command right after 100 %); after switching power off,
  the module went back to factory values by itself. With a 5 s wait after 100 %, calibration and re-reading the
  thresholds work.
- **Factory reset (v4):** writes the parameters and both tables without being rejected; after the test the module is
  at factory values.
- **HA configuration (30 Nov 2026, on the user's request):** `radar/ld2410s-dev-2.yaml` on HA now includes all
  entities of v3–v7; checked with `esphome config` (2026.12.0-dev, component fetched from the GitHub branch). The HA
  build needs ESPHome from `dev` (release 2026.11.x does not have the required core code). A backup of the previous
  version is in `tools/work/ha-backup/`.
- After the last test the module was calibrated in the room (trigger 93–98, hold 90–94).

### 30 Nov 2026 — log without WiFi noise, connection drops, log of received frames

- **WiFi noise:** `mcu/esp32-idf.yaml` (shared with other devices) sets the ESP-IDF `log_level: VERBOSE`. On the
  user's request, `ds-esp32-829d5c.yaml` on HA now sets `esp32: framework: log_level: WARN` for this device; after
  OTA there are no `wifi`/`phy_comm`/`httpd` lines in the log.
- **Connection drops:** after OTA flashing of the HA configuration, the component reported "No data for 5 s (0 frames
  dropped), starting over" about every 7 s; the module did not send a single frame. The parameters on the module were
  then gates 0–7, 40 s, 0.5/0.5 Hz, Fast (someone had changed them). Writing a state frequency of 4 Hz stopped the
  loop. Measurement with the log of received frames: at both 4 Hz and 0.5 Hz the module sends ~4 short frames per
  second, so the frequency is not the cause. The cause of the module's silence was not found (a calibration had been
  done before that); no fix to the connection monitoring was made.
- **Log of received frames:** a new commit on v3 (`1f77bbaaef`) logs every received frame at VV level (`< …`).
