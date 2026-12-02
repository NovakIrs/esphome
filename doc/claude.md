# Instructions for Claude sessions — ld2410s (state as of 2 Dec 2026)

Read this file first, then [ld2410s/README.md](ld2410s/README.md), [ld2410s/plan.md](ld2410s/plan.md) (§0 status),
[ld2410s/analysis.md](ld2410s/analysis.md) (§8 results from the hardware, §9 open questions) and
[ld2410s/hardware.md](ld2410s/hardware.md). The older tracking files ([ld2410s/tracking/](ld2410s/tracking/)) describe
the state from August 2026, before the merge, and serve only as history.

Contents:

- [1. User and working rules](#1-user-and-working-rules)
- [2. Branches and worktrees](#2-branches-and-worktrees)
- [3. How branches v4–v7 and dev-2 were built](#3-how-branches-v4v7-and-dev-2-were-built)
- [4. What the component does now](#4-what-the-component-does-now)
- [5. Protocol and hardware: established facts](#5-protocol-and-hardware-established-facts)
- [6. Test device and tools](#6-test-device-and-tools)
- [7. Home Assistant](#7-home-assistant)
- [8. Open tasks](#8-open-tasks)
- [9. Pitfalls that have already cost time](#9-pitfalls-that-have-already-cost-time)

## 1. User and working rules

- User: Ivan Novak (GitHub `NovakIrs`), author of the ld2410s component in ESPHome.
- All generated `.md` documentation (in `doc/` and anywhere else on this branch) is written in English.
- Replies to the user are in Serbian or English, following the language of the question.
- Code, code comments and commit messages for PRs are in English.
- Commit messages **without** `Co-Authored-By` (explicit request from the user). Title `[ld2410s] …` for the code
  branches, `docs(ld2410s): …` (description in Serbian) for the doc branch.
- The `ld2410s-doc` branch is only for documentation, analyses, plans, tools and test configurations of the
  **upstream** version. The code branches are clean branches from upstream `dev`, without `doc/`.
- Secrets (HA share user/password, HA token) are only in `doc/ld2410s/tools/local.env` (in `.gitignore`); never in
  tracked files or in a commit. `tools/work/` (copies of HA configurations with `secrets.yaml`, backups, logs) is
  not committed.
- Writing to HA (Samba share, API) only on explicit request, with a backup in `tools/work/ha-backup/` and a check
  after the write. The permission mode blocks writes to files the user did not mention and `git push --force`; in that
  case stop and ask.
- Before changing entity IDs in HA, search **all** YAML files (`packages/` was missed, see §9).
- Flash over **OTA**; after USB flashing the radar does not respond until power is switched off.
- Other Claude sessions sometimes work on `ld2410s-doc` at the same time (2 Dec 2026: `ld2410s`, `firmware-06`).
  Before a commit, look at `git status`/`git log`, commit only your own changes (temporary index or `git add -p`) and
  notify the others via `SendMessage`.

## 2. Branches and worktrees

Main checkout: `/home/novaki/Dev/git/github/NovakIRs/esphome` (on `ld2410s-doc`). Remote `origin` =
`NovakIrs/esphome`, `upstream` = `esphome/esphome`. Worktrees next to it, each with its own branch:

| Branch | Local | `origin` | Content |
| --- | --- | --- | --- |
| `ld2410s-doc` | — | pushed | documentation, tools (`doc/`) |
| `ld2410s-v3-fw-check` | `1f77bbaaef` | same | firmware version is always read, warning < 1.1.1, `firmware_supported_()`; min `max_distance` 1 gate, `no_delay` 10 s; VV log of received frames |
| `ld2410s-v4-factory-reset` | `3aa7802bd7` | same | factory reset button (all four threshold sets) |
| `ld2410s-v5-auto-calibration` | `acab149f57` | same | automatic calibration |
| `ld2410s-v6-standard-mode` | `41f5445c06` | same | standard mode, energy sensor for each gate |
| `ld2410s-v7-manual-calibration` | `964b783a7b` | same | trigger/hold threshold per gate |
| `ld2410s-v8-limits` | `26ff06e4bd` (on top of v6) | same | energy limits per gate ([ld2410s/min-max.md](ld2410s/min-max.md)) |
| `ld2410s-dev-2` | `dc9a86271d` | same | v3 + v4 + v6 + v7 + v5 (calibration with re-reading of thresholds) + v8 |

2 Dec 2026: firmware dB scale for energy (v6, v8) and factory reset with all four threshold sets (v4); v4, v6, v8 and
dev-2 force-pushed, v5 and v7 unchanged.

v8-limits (1 Dec 2026) is a new branch on top of v6; because of the gate sensor table in `sensor.py`, v6 and dev-2 were
force-pushed again, v4, v5 and v7 stayed the same. The history of v4–v7 and dev-2 was rebuilt on 1 Dec 2026 on v3
`1f77bbaaef` and force-pushed (with the user's approval): energy per gate instead of `energy_values`, maximum of the
last second. Until the PRs exist, a change to a feature goes into its commit (again `split.py` +
`--force-with-lease`); after the PRs are opened, only new commits.

All are on upstream `dev` `6d7f2ab92c`. PRs to `esphome/esphome` are **not open**. Development venv:
`../esphome-ld2410s-dev-2/venv` and `../esphome-ld2410s-v3-fw-check/venv` (`pip install -e . -r requirements_test.txt
-r requirements_dev.txt`).

## 3. How branches v4–v7 and dev-2 were built

- Each feature in dev-2 is under its own define: `USE_LD2410S_THRESHOLDS` (reading and writing tables),
  `USE_LD2410S_THRESHOLD_NUMBERS` (v7), `USE_LD2410S_FACTORY_RESET` (v4), `USE_LD2410S_CALIBRATION` (v5),
  `USE_LD2410S_STANDARD_OUTPUT` (v6), `USE_LD2410S_ENERGY_LIMITS` (v8). Shared code (job queue `pending_`,
  `start_work_`, skipping commands that older firmware does not have) has no define.
- Work is done **in dev-2**, and the branches are generated from it: `doc/ld2410s/tools/branch/regen.sh <v3-commit>`
  calls `split.py` (unifdef for C++ and the C++ test, Python platforms from v3 or trimmed, `defines.h`, test stub,
  `common.yaml`). `split.py SRC DST BASE v4,v5,v6,v7` gives dev-2 byte for byte (checked). `unifdef` 2.12 is unpacked in
  `tools/work/unifdef/` (`apt-get download unifdef && dpkg-deb -x …`, without sudo).
- dev-2 history: v3 → v4 → v6 → v7 → v5 → v8, each commit is `split.py` for a set of features (v4 / v4,v6 /
  v4,v6,v7 / v4,v6,v7,v5 / all); the commit messages are in `tools/branch/msg/` (`v5-dev2` for dev-2). Rebuilding: copy
  `esphome/` and `tests/` from dev-2 as the source, `git reset --hard <v3>`, then for each step `split.py` +
  ruff/clang-format + commit; the final tree must be the same as the source (`diff -r`). Feature branches:
  `commit --amend -F msg/vN`; v8 after a new v6 with `reset --soft <v6>` + commit.
- Tests: `tools/branch/test-branches.sh` (unit + build for each branch); dev-2: `script/cpp_unit_test.py ld2410s`
  (39), `script/test_build_components -e compile -c ld2410s` (4/4), `pytest tests/integration/test_uart_mock_ld2410s.py`
  (3). Size without tests (limit 1000): v3 22, v4 262, v5 303, v6 196, v7 297, dev-2 742.
- An independent code review (agent) found 4 bugs in the calibration; all fixed and covered by tests.

## 4. What the component does now

| YAML | Function |
| --- | --- |
| `button: factory_reset` | writes factory values in one config session (8.4 m, 0, 40 s, 4/0.5 Hz, Normal; all four threshold sets from the 1.1.1 firmware binary: trigger `0x72` 48 42 36 34 32 31…, hold `0x76` 45 42 36 33 32 28…, undocumented `0x74` ("check" state) 43 40 35 35 33 33 30… and `0x78` ("countdown" state) 42 38 29 28 28 25…) |
| `button: auto_calibration` (+ `trigger_factor` 2, `hold_factor` 1, `scan_time` 120s) | calibration `0x0009` |
| `sensor: calibration_progress`, `binary_sensor: calibration_running` | progress (%) and state |
| `switch: standard_output` | standard/minimal output (`0x7A`) |
| `sensor: gate_0 … gate_15: energy` | highest gate energy in the last second, whole dB on the firmware threshold scale (`20·log10(v/100 + 0.001)`, ≤ 0 dB shown as 0; since 2 Dec 2026); `unknown` when standard output is off |
| `sensor: gate_0 … gate_15: energy_min / energy_max` (v8) | quietest peak and strongest sustained level of 10 valid gate values (raw 0 is skipped), since standard output was switched on ([min-max.md](ld2410s/min-max.md)) |
| `number: gate_0 … gate_15: trigger_threshold / hold_threshold` | thresholds 10–100 dB, writes the whole table |

Factory reset, calibration and thresholds work only on firmware ≥ 1.1.1 (`firmware_supported_()`).

## 5. Protocol and hardware: established facts

- Module: LD2410S, firmware **1.1.1** (the latest; no newer one exists — search on 29 Nov 2026). Manufacturer
  documentation in [ld2410s/firmware/doc/md/](ld2410s/firmware/doc/md/), originals in
  [ld2410s/firmware/doc/raw/](ld2410s/firmware/doc/raw/).
- Analysis of firmware 1.1.1 (static, Ghidra/capstone): [ld2410s/firmware/](ld2410s/firmware/CLAUDE.md); the original
  `.bin`, documents (`doc/raw`, `doc/md`) and the manufacturer's tools (`hlk-tools/`) are in the same folder.
- Firmware 1.1.1 has **four** threshold tables, one for each detection state: trigger `0x72`/`0x73` (empty),
  undocumented `0x74`/`0x75` ("check" after triggering), hold `0x76`/`0x77` (present), undocumented
  `0x78`/`0x79` ("countdown" after the hold time runs out). Reads of `0x75`/`0x79` were checked to be the same as
  `0x73`/`0x77` (2 Dec 2026, temporary button with `uart.write` in the local configuration). In older firmware
  `0x74`/`0x75` were SNR thresholds.
- The only module reset command is `0x64` (IAP): it erases flash pages `0x0800F400` and the parameters, then does
  SYSRESETREQ; it is not a safe reset. End config `0xFE` resets signal processing (the MTI background) without flash.
- The ACK to `0xFF` reports a buffer of 128 B (protocol 3); the module's RX buffer has no bounds check, so do not send
  sequences > ~100 B.
- **Thresholds are dB as a plain number on the wire** (48 = 48 dB), not `10^(dB/10)`; a write persists after restart.
- **Calibration:** ACK `09 01`, progress frames of type `0x03` also in minimal mode, ~every 260 ms; a command sent
  right after 100 % locks up the module until power is switched off → the component waits 5 s.
- The real factory hold thresholds are from manual V1.04 (45 42 **36 33 32** 28…), not from the Operation Guide. After
  the component's factory reset (2 Dec 2026), all four sets read from the module are the factory values from the
  firmware binary (trigger 48 42 36 34 32 31…, `0x74` 43 40 35 35 33 33 30…, hold 45 42 36 33 32 28…, `0x78` 42 38 29
  28 28 25…).
- Measurement on 2 Dec 2026 (new scale, after OTA of dev-2 `dc9a86271d`, no person in front of the radar): gate 0 is
  still always 0, gate 1 came back (52–61 dB), gates 2–15 38–63 dB — above the factory thresholds (31–48); presence
  not checked.
- Energy in the standard frame is raw. The firmware compares it with the threshold as `20·log10(v/100 + 0.001)`
  ([firmware analysis](ld2410s/firmware/LD2410S-firmware-analysis.md) §14); since 2 Dec 2026 the component uses the
  same scale (earlier `10·log10(v)`; new ≈ 2 · old − 40). The values below are on the old scale. Measurement on
  1 Dec 2026 with no person in front of the radar: current values 27–35 dB, on several gates 0.3–3.6 dB above the
  trigger threshold, yet presence OFF; occasionally one jump to ~50.7 dB on **all** 16 gates (not a target). On the
  firmware scale that is 14–30 dB, so below the thresholds — this explains why presence did not switch on. Gate 0 was
  then 58–64 dB (new scale 76–88), outside `min_distance` 0.7 m.
- At a state frequency of 4 Hz and of 0.5 Hz, the module sends ~4 short frames per second. Once the module was silent
  for more than 5 s (loop "No data for 5 s") until a parameter write woke it up; cause unknown.

## 6. Test device and tools

- `esp32-829d5c` (esp32dev, ESP-IDF), IP **192.168.11.186** (`esp32-829d5c.local`), USB `/dev/ttyUSB0` (CP210x;
  user `novaki` is in `dialout`). Radar on UART `TX`/`RX` (GPIO1/3) — the same as USB, so the serial log has no logger
  output; logs via the web server or the API. BMP280 on I2C 0x76 does not work (NA).
- Tools in [ld2410s/tools/](ld2410s/tools/README.md): `setup.sh` (venv `tools/.venv`, ESPHome dev), `ha-sync.sh`
  (copy of `/config/esphome` into `tools/work/ha-config/`), `web-logs.sh`, `api-logs.sh`, `serial-log.py` (without
  reset), `ota-upload.sh`, `usb-upload.sh`, `prepare-config.sh`, `ha-rename-entities.py`, `ha-fix-dashboard.py`,
  `branch/watch.sh`, `branch/states.py` (state overview from `/events`).
- Building a code branch: the venv of that branch's worktree (`../esphome-ld2410s-<branch>/venv/bin/esphome run <cfg>
  --device 192.168.11.186`), with a local configuration in `tools/work/ha-config/esphome/` (e.g.
  `ds-esp32-829d5c-dev2-local.yaml` with all entities, not committed).
- Web server: `POST` requests need `-H 'Content-Length: 0'`; login from `secrets.yaml`
  (`web_server_username/password`). Restart: `POST /switch/esp32_829d5c%20Restart/turn_on`; after a restart, init
  reads the parameters and thresholds from the module.
- Commands the component does not send (e.g. `0x75`/`0x79`): a temporary `button: platform: template` with
  `uart.write` (`id: uart_bus`) in the local configuration; the replies are visible in the VV log ("< FD:FC:FB:FA…",
  "Unexpected acknowledgement"), and the component carries on normally. After the check, remove the button and flash
  again.

## 7. Home Assistant

- HA at `homeassistant.ka11` (Samba `//homeassistant.ka11/config`, API `http://homeassistant.ka11:8123`, token in
  `local.env`). The ESPHome add-on is **2026.11.1** and cannot build dev-2 (core `frame_reader.h` is missing); build
  locally (`tools/.venv`, 2026.12.0-dev) and OTA, or the dev add-on.
- `ds-esp32-829d5c.yaml` includes `wifi/wifi-diag.yaml`, `mcu/esp32-debug.yaml` and `radar/ld2410s-dev-2.yaml`
  (`github://NovakIrs/esphome@ld2410s-dev-2`, all entities) and has `esp32: framework: log_level: WARN` (no WiFi
  noise; `mcu/esp32-idf.yaml` is shared, do not touch it).
- Device in HA: name "esp32 829d5c", room DnevnaSoba. Entity IDs were renamed on 30 Nov 2026 to
  `829d5c_esp32_*`, `829d5c_ld2410s_*`, `829d5c_bmp280_*` (`ha-rename-entities.py`). HA builds the ID of new entities
  from the room + the user-given device name, so new entities again get a long prefix — run the script again.
- References to the old IDs fixed in `automations.yaml` and 6 packages (`packages/lights_ds/…`, `sensors/
  pressure_average.yaml`, `TV/ds_tlc.yaml`, `telegram/exec_environment.yaml`, `region/climate.yaml`); configuration
  check and `reload_all` passed. Backups: `tools/work/ha-backup/`.
- The Overview dashboard (`lovelace`) was switched to the new IDs on 30 Nov 2026 with the `ha-fix-dashboard.py` tool
  (WebSocket `lovelace/config/save`; do not change `.storage` while HA is running): 57 references, only the ID in
  existing cards; `minimal_output` → `standard_output` with reversed visibility conditions. The v2 threshold cards on
  the "DS ESP32 LD2410S" view were replaced by a "Gates" section above the logbook (`ha-dashboard-gates.py`): a column
  per gate, rows gate distance / trigger with +1 and −1 / hold relative to trigger with +1 and −1 / energy (only when
  `standard_output` is on). The buttons run `script.ld2410s_threshold_step` (HA `scripts.yaml`, copy
  `tools/ha-scripts.yaml`); the relative hold values are template sensors `sensor.829d5c_ld2410s_gate_N_hold_offset`
  (HA `packages/sensors/ld2410s_829d5c_gates.yaml`, copy `tools/ha-package-ld2410s-gates.yaml`). The
  `standard_output` switch is always visible. Since 1 Dec 2026 the device configuration includes
  `wifi/wifi-diag.yaml` and `mcu/esp32-debug.yaml`, so the WiFi/`device_info` cards on the "ESP32 829d5c" view work
  too (`829d5c_esp32_*`). "Standard output" is on the "DS ESP32 LD2410S" view right after the firmware. The
  "Baćevac" dashboard and the items of other devices were not touched.
- The 66 `unavailable` automations are old registry entries ("restored"), not a result of these changes.

## 8. Open tasks

1. Detection test with a person in front of the radar (§5): confirm the firmware dB scale (the moment presence
   switches on compared with energy and threshold) and why gates 2–15 are now above the factory thresholds with no
   person.
2. PRs: v3 first; v4, v5, v7 carry v3 until it is merged ("depends on #…"); v6 independent. For each PR an
   esphome.io docs PR (branch `next`), the PR template, `prek`, `script/clang-tidy` (not run), the hardware test as a
   comment. After v3–v7 are merged: dev-2 merges `upstream/dev`, and only the re-reading of thresholds after
   calibration remains.
3. Possibly a log of thresholds in the v2 format (comma) or text sensors for whole tables (the user's question is still
   open).
4. Cause of the module's occasional silence (§5).
5. BMP280 NA on the test device (not ld2410s).
6. Gate 0: until 21:38 UTC on 1 Dec 2026 energy 58–64 dB (old scale, with zeros in between), since then the module
   sends only 0 (confirmed in the VV log); gate 1 was 0 on 1 Dec and works again on 2 Dec. Factory reset and restart
   (End config `0xFE` resets the MTI background) do not help. Hypothesis from the firmware analysis: MTI
   `(int16)(x − bg)` gives an exact 0 when the input is saturated (strong reflection < 0.7 m); check: move objects in
   front of the radar, switch off power to the radar.
7. The `energy` sensor keeps the old value when only raw zeros arrive in the window (it is published only when the
   maximum is ≠ 0); proposal: `unknown` for such a window — waiting for the user's decision.
8. Fixed on 1 Dec 2026 (v6, pushed): `standard_output` was not restored after a restart (`ApplySwitch` has no
   `setup()`, and the hub had no pointer to the switch, so nobody called `restore()`). Now `SUB_SWITCH(standard_output)`
   and `restore(false)` before the first init sequence in `loop()`; checked on the device (on → OTA → stayed on).

## 9. Pitfalls that have already cost time

- The local `origin/dev` goes stale; for the state of upstream, always `git fetch upstream dev`.
- Web server `/events` (SSE) lines have `\r\n`; read the state value from the JSON (`branch/states.py`), not from the
  columns of the `web-logs.sh` output.
- In Python scripts, load `env.sh` with `set -a`, otherwise the `local.env` variables are not in the environment.
- `unifdef` does not simplify `defined(A) || defined(B)` when only one is known — `split.py` does that afterwards.
  From `#elif defined(X)` it makes `#if   defined(X)` (several spaces); `split.py` turns it back into `#ifdef X`.
- In the sandbox, `git checkout`/`commit` do not work in worktrees (`.git/worktrees` is read-only), nor do the
  PlatformIO build (`~/.platformio` is read-only) and OTA/web server on the LAN; run those commands outside the
  sandbox. Without that, `test-branches.sh` reports an empty "build:", and `regen.sh` "index.lock: Read-only file
  system".
- Binary files in `firmware/doc/raw/` and `firmware/hlk-tools/` are protected by `.gitattributes` (`-text`); otherwise
  the repo changes CRLF → LF.
- When renaming IDs in HA, references are also in `packages/`, `core.config_entries` (helpers) and the dashboard.
- In the component code: the "5 s after calibration" check, counted from `last_progress_at_ = 0`, blocked work after
  boot and after the counter wrapped past zero — do not tie time checks to an uninitialized "last time".
