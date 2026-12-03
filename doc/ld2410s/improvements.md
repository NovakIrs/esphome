# ld2410s — what to improve in the ESPHome component after the analysis of firmware 1.1.1

Status: 2 Dec 2026. The code was read on branch `ld2410s-dev-2`, commit `dc9a86271d` (v3 + v4 + v6 + v7 + v5 + v8).
The findings about the module come from [ld2410s.md](ld2410s.md) and from checks on the device `esp32-829d5c`
([firmware/CLAUDE.md](firmware/CLAUDE.md), "Verified on hardware").

The labels D1–D14, R1–R25, O1–O14 and the "firmware §…" section numbers in this file refer to the former protocol
reference `firmware/LD2410S-protocol-v1.1.1.md`, which was merged into [ld2410s.md](ld2410s.md) on 3 Dec 2026. Where they
are now:

| Old label | Now |
| --- | --- |
| D1, D2, D3, D4 | [ld2410s.md §4.4](ld2410s.md#44-firmware-limitations-the-host-must-respect) L1, L2, L3, L4 |
| D5 (0x65), D6 (0x02) | [ld2410s.md §4.3.9](ld2410s.md#439-firmware-update-iap), [§4.3.8](ld2410s.md#438-engineering-commands) |
| D7, D8, D9, D10, D11, D12, D13, D14 | §4.4 L5, L7, L6, L8, L9, L10, L11, L12 |
| R1–R23 | [ld2410s.md §4.5](ld2410s.md#45-differences-between-the-hi-link-documents-and-the-firmware) D1–D23 (same order) |
| R24 (0xFF buffer size) | [ld2410s.md §4.3.2](ld2410s.md#432-session) |
| R25 | §4.5 D24 |
| O1–O14 | [firmware analysis §19](firmware/LD2410S-firmware-analysis.md#19-open-questions-and-checks-on-a-device) (same numbers) |
| firmware §3.x, §4.x, §5.x, §6.x, §7.x | ld2410s.md §4.1–4.2, §4.3, §2.2–2.5, §2.8, §5 |

R1–R6 in [section 3](#3-robustness-against-module-defects) are this file's own labels.

Reliability labels:

- **device** — checked on the module;
- **firmware** — static analysis of the firmware binary, not checked on the module;
- **code** — read in the component's code (paths are relative to `esphome/components/ld2410s/` in dev-2).

Contents:

- [0. Module parameters p0–p13](#0-module-parameters-p0p13)
- [1. Already done](#1-already-done)
- [2. Bugs in the component](#2-bugs-in-the-component)
- [3. Robustness against module defects](#3-robustness-against-module-defects)
- [4. Hidden module features worth exposing](#4-hidden-module-features-worth-exposing)
- [5. What not to use](#5-what-not-to-use)
- [6. User documentation (esphome.io)](#6-user-documentation-esphomeio)
- [7. Suggested order](#7-suggested-order)
- [8. Device checks before implementation](#8-device-checks-before-implementation)

## 0. Module parameters p0–p13

Names, meaning, factory values and valid ranges: [ld2410s.md §2.6](ld2410s.md#26-configuration-parameters). `pN` below is
the parameter with word `N` in `0x70`/`0x71`.

| Label | Word | Name (ld2410s.md) | In the component |
| --- | --- | --- | --- |
| p0 | 0x00 | state lock | — |
| p1 | 0x01 | wake-up range extension | — |
| p2 | 0x02 | status reporting frequency | `status_reporting_frequency` |
| p3 | 0x03 | trigger calibration factor | `trigger_factor` (through `0x09`) |
| p4 | 0x04 | confirm calibration factor | — |
| p5 | 0x05 | farthest gate | `max_distance` |
| p6 | 0x06 | no-presence time | `no_delay` |
| p7 | 0x07 | absence check length | — |
| p8 | 0x08 | hold calibration factor | `hold_factor` (through `0x09`) |
| p9 | 0x09 | still calibration factor | — |
| p10 | 0x0A | nearest gate | `min_distance` |
| p11 | 0x0B | response speed | `response_speed` |
| p12 | 0x0C | distance reporting frequency | `distance_reporting_frequency` |
| p13 | 0x0D | calibration scan time | `scan_time` (through `0x09`) |

## 1. Already done

| What | Branch | Basis |
| --- | --- | --- |
| The firmware version is always read; thresholds, calibration and factory reset only on ≥ 1.1.1 | v3 | older firmware has different threshold commands (R14) |
| Energy in dB on the firmware scale: `20·log10(v/100 + 0.001)` | v6, v8 | R19, firmware §5.2 |
| Factory reset writes the parameters and **all four** threshold sets in one config session | v4 | firmware §7.3 (method 2), device (all four sets read after the reset) |
| Raw energy 0 does not go into `energy_min`/`energy_max` | v8 | the first frame after a state change is all zeros (firmware §5.2) |
| One command in flight, 300 ms pause after the ACK, a sequence always starts with `0xFF` and ends with `0xFE`, a read has at most 16 keys | v3+ | D2, D3, D4, D7; code: `ld2410s.cpp:141` |
| `standard_output` is restored after an ESP restart | v6 | code |

## 2. Bugs in the component

### K1. After calibration the standard output is lost (high priority)

- **Module:** at the end of calibration it does a SYSRESETREQ and after the restart it sends **minimal** frames; the report type
  (`0x7A`) is not saved in flash (firmware §4.7, §6.4).
- **Component:** `finish_calibration_()` (`ld2410s.cpp:390`) requests only `WORK_THRESHOLDS_READ` (`FF 73 77 FE`), without
  `0x7A` (code). The module restart takes about 3 s, less than the `LINK_TIMEOUT_MS` of 5 s (`ld2410s.cpp:143`), so a new
  init does not start either. Result: the `standard_output` switch is on, but the per-gate energy and `energy_min/max` stop changing.
  Not checked on the device.
- **Proposal:** after calibration run the whole init (`restart_init_()`: reads the parameters and thresholds and sends `0x7A`), not
  only the threshold read. Calibration also writes parameters p3, p8, p13 to flash, so reading the parameters is useful as well.
- **More broadly (see R6):** every unexpected module restart (calibration, `0x64`, voltage drop) brings back the minimal output.

### K2. Order of `p5` and `p10` and the min < max check (high priority)

- **Module:** every write of `p5` (farthest gate) or `p10` (nearest) is checked against the **current** value of the other;
  if `p5 ≤ p10`, the firmware silently corrects them (`p5 = p10 + 1` etc.). That is why `p10` should be written before `p5` (firmware §4.9,
  R10).
- **Component:** the keys go in the order `0x05, 0x0A, …` (`ld2410s.cpp:63`), so `p5` before `p10`; `set_parameter()`
  (`ld2410s.cpp:261`) does not check `min_distance < max_distance`, and after the write it publishes its own value, not the one
  the module kept (code).
- **Example:** the module has 7 m – 9.8 m (`p10` = 10, `p5` = 14), the user sets 1.4 m – 3.5 m (`p10` = 2, `p5` = 5).
  Writing `p5` = 5 ≤ 10 → the module sets `p5` = 11; then `p10` = 2. Result 1.4 m – 7.7 m, while HA shows 3.5 m.
- **Proposal:** in `PARAMETER_KEYS` put `0x0A` before `0x05`; in `set_parameter()` refuse (or move the other parameter)
  when it would be `min ≥ max`, with a warning in the log; after writing the parameters, read them again (`0x71`) in the same
  session, so that HA shows the module's state.

### K3. Frequencies `p2` and `p12` without a check of their ratio (medium priority)

- **Module:** in state 2 it measures every `p2 / p12` periods (integer division). `p12 > p2` gives a division by zero
  (O4, not checked), and a `p2` that is not a multiple of `p12` makes the hold shorter than `p6` (firmware §3.9).
- **Component:** `status_reporting_frequency` (`p2`) and `distance_reporting_frequency` (`p12`) are independent numbers
  0.5–8 Hz (`number.py:64`), with no check of their ratio (code).
- **Proposal:** in `set_parameter()` allow only `p12 ≤ p2` and `p2` divisible by `p12` (e.g. 4 Hz / 0.5 Hz is fine,
  4 Hz / 1.5 Hz is not); in the documentation explain that `p2` sets how often a report arrives, and `p12` how often
  a real measurement is made.

### K4. Repeated reports in state 2 spoil the history for `energy_min`/`energy_max` (medium priority)

- **Module:** in state 2 (present), with the factory `p2` = 4 Hz and `p12` = 0.5 Hz, 7 of 8 reports are copies of the
  previous one (D13, firmware §3.9); real measurements arrive every 2 s.
- **Component:** v8 counts every frame as a new value (`ld2410s.cpp:888`, `add_energy_`), so the window of 10
  frames in state 2 is only one or two measurements, and the "held level" (`energy_max`) becomes "one measurement" (code).
- **Proposal:** skip a frame whose energies are all the same as in the previous one (16 × `uint32` comparison, no new memory
  except one 64 B buffer or a hash). The same applies to calculating speed or trend if that is ever added.
- On the device, check O3 (type 2 shows the copies and the hold timer).

### K5. Every config session gives a short "no presence" (medium priority)

- **Module:** `0xFE` always returns detection to state 0 (D12); presence is confirmed again only through state 1 (up to
  ~5.7 s).
- **Component:** a config session is opened by init, by every change of a number/switch and by the threshold read after calibration (code).
  In HA this looks like a short drop in presence, so an automation can turn off the light.
- **Proposal:** if the target was present before the session, after `0xFE` keep `target` for e.g. 6 s more or until the first frame
  with state ≥ 2, and only for sessions the component started. Alternative: only document it. User's decision.

### K6. Writing thresholds always erases flash twice (low priority)

- **Module:** every write of `0x70`–`0x78` erases 7 flash pages, even when nothing changes (D8).
- **Component:** changing one threshold writes both the trigger and the hold table (`THRESHOLDS_WRITE_SEQUENCE`,
  `ld2410s.cpp:115`); the ±1 buttons on the dashboard can cause dozens of writes (code).
- **Proposal:** a "changed" bit per table and writing only the changed one; delay the write ~1 s after the last change (one
  `set_timeout` with an id) so a series of clicks is merged into one write.

### K7. The `energy` sensor stays at an old value when only zeros arrive (low priority)

- Already recorded in [../claude.md](../claude.md) §8 point 7: a window in which a gate's raw energy is always 0 publishes
  nothing. Proposal: publish `unknown` (NAN) for such a window. Waiting for the user's decision.

## 3. Robustness against module defects

| # | Defect | Today in the component | Proposal |
| --- | --- | --- | --- |
| R1 | RX lock-up (D1) and no watchdog (D14): the module does not respond until the power is turned off | after 5 s of silence a new init every 15 s (`ld2410s.cpp:142`, `:251`), without end (code) | optional `power_pin` or `power_switch` (e.g. a MOSFET on the radar's 3.3 V): after N failed inits turn the power off for ~1 s, wait 3 s (firmware §3.10), then init; without the option at least one `ESP_LOGE` after N attempts |
| R2 | The module sends ASCII errors (`Error State`, `PY32_SPI_Read_Regs Error` …) on the same UART and stops (D11) | they are seen only as rejected frames (`ld2410s.cpp:635`) (code) | recognize the start `=====` / `PY32` / `Error` in a byte sequence outside a frame and report an error; with R1 turn the power off |
| R3 | Waking from sleep: the first bytes are lost, the module sends an ACK for `0xFF` by itself (D3) | the sequence starts with `0xFF`, an unexpected ACK is ignored, the timeout repeats (code) | fine; add a test for the case "ACK `FF` instead of `73`" |
| R4 | Config mode expires after 3 s without notice (D4) | 300 ms pause, 300 ms timeout, 2 repeats (code) | fine; after two timeouts start the session again from the beginning (`0xFF`), do not send the next command |
| R5 | Longest burst without a pause 108 B (D1) | the component's longest frame is the threshold write, 108 B (code) | fine; note in the `CMD_FRAME_MAX_SIZE` comment that 108 B is the module's limit |
| R6 | An unexpected module restart (calibration, `0x64`, voltage drop) brings back the minimal output and the factory `p0` | not detected (code) | if `standard_output_` is on but a minimal frame (`6E … 62`) arrives longer than ~2 s after init, start init again; this also covers K1 |

## 4. Hidden module features worth exposing

| # | Feature | What the user gets | YAML proposal | Reliability | Effort |
| --- | --- | --- | --- | --- | --- |
| F1 | Thresholds of state 1 ("presence check", `0x74`/`0x75`) and state 3 ("absence check", `0x78`/`0x79`) | tuning of false wake-ups (state 1 looks at **all 16** gates) and of losing a still person (state 3 uses an average of 16 frames) | `gate_N: check_threshold`, `countdown_threshold` as `number` (config category, disabled by default); init reads `0x75`/`0x79` | device (read and factory values) | medium (extension of v7, `THRESHOLD_COUNT` 2 → 4) |
| F2 | Calibration factors `p4` (for `0x74`) and `p9` (for `0x78`) | calibration produces all four sets; today only `p3`/`p8` are chosen through `0x09` | `auto_calibration`: `confirm_factor`, `still_factor`; write `0x70` before `0x09` in the same session | firmware | small |
| F3 | `p7`: length of state 3 (in units of 4 frames, factory 6 ≈ 5.7 s) | shorter/longer wait before "nobody there" after the hold time expires | `number: absence_check_time` (s) | firmware | small |
| F4 | `p1`: range extension in state 0 (`maxGate = p5 + p1`, factory 4) | fewer false wake-ups from far away (`p1` = 0) | `number: wake_extension` (gates) | firmware | small |
| F5 | Engineering report, type 2 (`0x7A` = 2, 89 B) | internal state 0–3 ("presence check" and "absence check" become visible), remaining hold, state 3 counter, return flag; energies as in type 1 | `select: output_mode` (minimal / standard / engineering) instead of the switch; `text_sensor: detection_state`, `sensor: hold_remaining` | firmware | medium; the frame is 99 B, and `RX_BUFFER_SIZE` is 96 B, so the buffer must be made larger |
| F6 | The "Reserved" field in the standard frame = detected gate × 70 cm (R5) | the gate where the target is, without interpolation | `sensor: detection_gate` or `raw_distance` | firmware | small |
| F7 | Serial number (`0x11`, documented) | module identification | `text_sensor: serial_number` | firmware | small |
| F8 | Factory reset of parameters `p1`, `p3`, `p4`, `p7`, `p8`, `p9`, `p13` | a full return to factory settings (today only the 6 documented parameters) | extend `DEFAULT_PARAMETERS` with the keys from firmware §7.4 (90 B frame) | firmware | small |

`p0` (locking state 0x10–0x13) is useful only for testing; do not expose it, or only as a debug action.

## 5. What not to use

- `0x01`, `0x02`, `0x12` (SPI access to the radar chip): `0x02` writes its result to the stack (D6); there is no documented meaning of
  the registers (O10).
- `0x64` as a "software reset": it erases the IAP flag and the parameters; it is not known whether the bootloader then starts
  the application (O1, firmware §7.5). Do the factory reset by writing (already done in v4).
- `0x65` without `0xFE` after it: it stops the config mode timer (D5).
- Updating the module's firmware from ESPHome (IAP `0x60`–`0x65`) makes sense only after O1 and the format of the IAP
  blocks are cleared up; today only as an idea.

## 6. User documentation (esphome.io)

- Energy and thresholds are on the same scale: `dB = 20·log10(v/100)`; hold is an **absolute** threshold (R8, R25), not a difference from
  the trigger. The dashboard "hold offset" is only a display.
- Four threshold sets and detection states ([ld2410s.md §2.4](ld2410s.md#24-detection-states)): trigger wakes up,
  the presence check confirms (up to ~5.7 s), hold keeps, the absence check gives ~5.7 s more before "nobody there". Total from the last movement: `no_delay` + ~5.7 s.
- After every settings change the module briefly reports "no presence" (K5), unless K5 is fixed in the code.
- A gate that always gives energy 0 (on the test device gate 0, on 1 Dec also gate 1) is most likely saturated because of
  a strong reflection at < 0.7 m (firmware: MTI `(int16)(x − bg)`); mounting advice: nothing in front of the radar closer than ~0.7 m.
- Calibration restarts the module; do not send commands while it runs; after 100 % the module is silent for ~3 s (the component already respects this).
- Writes wear the flash (D8): do not change thresholds from an automation in a loop.

## 7. Suggested order

| Order | Items | Where | Reason |
| --- | --- | --- | --- |
| 1 | K1 + R6, K2, K3 | v5 (K1), v3 or v4 (K2, K3), dev-2 | bugs the user sees or that set up the module wrongly; small and easy to test |
| 2 | K4, K7 | v8 (K4), v6 (K7) | accuracy of the new energy sensors |
| 3 | F1 + F2, F8 | v7 (F1), v5 (F2), v4 (F8) | uses the already checked read of `0x75`/`0x79` |
| 4 | K5, K6 | v7 / shared code | behavior in HA and flash life; K5 needs a decision |
| 5 | F5, F6, F3, F4, F7 | new branch (e.g. v9-engineering) | new features, more code and entities |
| 6 | R1, R2 | new branch | needs extra hardware (a power switch) for the full effect |

Each item: change in dev-2 → `split.py` → tests (`test-branches.sh`) → OTA to `esp32-829d5c` → check in the VV log.
The branches do not have PRs yet, so the change goes into the branch commit (force-push with approval).

## 8. Device checks before implementation

| For | Check | How |
| --- | --- | --- |
| K1, R6 | whether minimal frames arrive after calibration while `standard_output` is on | start a calibration, watch the VV log and the energy sensors after 100 % |
| K2 | silent correction of `p5`/`p10` | from 7–9.8 m set 1.4–3.5 m, then restart the ESP (init reads `0x71`) |
| K3 | behavior for `p12 > p2` (O4) | only on a test module: `p2` = 0.5 Hz, `p12` = 1 Hz, a person in front of the radar |
| K4, F5 | report copies in state 2 and the hold length (O3) | a temporary button with `uart.write` for `0x7A` = 2 (like the `0x75`/`0x79` check), VV log |
| K5 | length of the presence drop after `0xFE` | a person in front of the radar, change one threshold, time until "present" again |
| F1 | writing `0x74`/`0x78` changes the behavior of states 1 and 3 | type 2 report, a high `0x74` threshold on one gate, movement on that gate |
