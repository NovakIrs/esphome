# LD2410S calibration in the ESPHome component

State as of 3 Dec 2026. How the module calibrates (command `0x0009`, the formula, the sequence, the limits and what
the host must do) is in [ld2410s.md §2.8](ld2410s.md#28-calibration); this file covers the ESPHome component: its
options, what it does, its problems and the open questions. Component facts come from branch `ld2410s-dev-2`
`dc9a86271d` (`esphome/components/ld2410s/`). Markers:

- **[S]** static analysis of the firmware, not checked on a device;
- **[HW]** seen on the test device (`esp32-829d5c`, firmware 1.1.1, [analysis.md §8](analysis.md#8-results-on-hardware-2930-nov-2026));
- **[C]** read in the component code.

Related documents: [firmware analysis §15](firmware/LD2410S-firmware-analysis.md#15-calibration-auto-threshold-0x09),
[analysis §3](analysis.md#3-calibration-in-minimal-output-mode).

Contents:

- [1. In ESPHome](#1-in-esphome)
- [2. What the component does](#2-what-the-component-does)
- [3. Bugs and problems](#3-bugs-and-problems)
- [4. Recommendations](#4-recommendations)
- [5. Open questions and checks on a device](#5-open-questions-and-checks-on-a-device)
- [6. Exposing the four threshold arrays in ESPHome](#6-exposing-the-four-threshold-arrays-in-esphome)

## 1. In ESPHome

```yaml
button:
  - platform: ld2410s
    auto_calibration:
      name: Auto calibration
      trigger_factor: 2   # 1–65535
      hold_factor: 1      # 1–65535
      scan_time: 120s     # 1 s – 65535 s
sensor:
  - platform: ld2410s
    calibration_progress:
      name: Calibration progress
binary_sensor:
  - platform: ld2410s
    calibration_running:
      name: Calibration running
```

Validation in `button.py:28-35` [C]. The ranges do not match what the firmware can use; see
[3.2](#32-esphome-component-dev-2-dc9a86271d).

## 2. What the component does

```text
 ESPHome                                   LD2410S
   │ FF 00 01 00  (config on) ───────────────▶│ stops the radar, config mode
   │◀─────────────────────── FF 01 ACK ───────│
   │ 09 00 p3 p8 p13 ────────────────────────▶│ p3, p8, p13 to RAM, report type = 3
   │◀─────────────────────── 09 01 00 00 ─────│ plain ACK (no progress in it)
   │ FE 00 (config off) ─────────────────────▶│ type 3 → calibration start (0x0800BB38)
   │◀─────────────────────── FE 01 ACK ───────│
   │◀──── F4..F1 03 00 03 pp pp F8..F5 ───────│ progress frame every ≈ 238–260 ms
   │              ...                         │ (no presence frames during the scan)
   │◀──── progress 100 % ─────────────────────│ thresholds computed, saved to flash,
   │                                          │ 10 ms pause, SYSRESETREQ
   │                (≈ 3 s silence)           │ bootloader + boot
   │◀──── 6E 00 00 00 62 (minimal) ───────────│ state 0, minimal output, config off
   │ (component waits 5 s after 100 %)        │
   │ FF → 73 → 77 → FE (re-read thresholds) ─▶│
```

[S] for the module side; the ACK `09 01`, the progress frames in minimal mode and the lockup after 100 % are [HW]
(analysis §8.3).

| Step | Code (dev-2) |
| --- | --- |
| Button → `start_calibration()`: refused before init, on firmware < 1.1.1, or when a scan is already queued, running or being sent | `ld2410s.cpp:352` |
| Queued as `WORK_CALIBRATION`; sent as one config session `FF 09 FE` | `ld2410s.cpp:125`, `start_work_` |
| ACK of 0x09 → `handle_calibration_progress_(0)`: `calibrating_ = true`, `calibration_running` on | `ld2410s.cpp:745` |
| Type 3 frame (any output mode) → progress sensor; a type 3 frame with no scan known (ESP rebooted mid-scan) also sets `calibrating_` | `ld2410s.cpp:660`, `:366` |
| While `calibrating_`: no other command is sent, the link timeout (5 s) is off | `ld2410s.cpp:228`, `:515` |
| 100 % → `calibration_running` off; end 5 s after the first 100 % frame (`CALIBRATION_SETTLE_MS`) | `ld2410s.cpp:217-226` |
| No progress for 10 s before 100 % → warning "progress stopped at N %" and end | `ld2410s.cpp:129`, `:221` |
| `finish_calibration_()` → re-read trigger and hold (`FF 73 77 FE`) when the threshold numbers are configured | `ld2410s.cpp:390` |
| Threshold edits and factory reset are refused while the scan runs | `ld2410s.cpp:311`, `:333` |

## 3. Bugs and problems

### 3.1. Firmware

The firmware facts behind these labels are in [ld2410s.md](ld2410s.md); the labels are used below and in other
documents.

| # | Problem | In ld2410s.md |
| --- | --- | --- |
| F1 | A config command sent within ≈ 1 s after the 100 % frame gets no answer, and the module stays silent until power off | §2.8 (after the 100 % report), §4.4 L13 |
| F2 | Calibration ends with a reset and drops the output mode to minimal | §2.8, §4.4 L14 |
| F3 | Every movement during the scan sets the thresholds of those gates to that movement + factor (insensitive gates) | §2.8 (before) |
| F4 | An empty gate gets 40–41 dB + factor, at random, higher than the factory far-gate values | §2.8 (results) |
| F5 | `dB + factor` above 255 wraps (e.g. 60 + 200 = 4 dB: the gate triggers on anything) | §2.8 (limits) |
| F6 | A factor above 255 is silently cut to its low byte (256 → 0) | §2.8 (limits) |
| F7 | Scan time below 6 s: no maxima are collected, all gates get the random 40–41 dB + factor | §2.8 (limits) |
| F8 | Scan time 0: division by zero in the progress, calibration ends on the first frame with random thresholds | §2.8 (limits) |
| F9 | Scan time ≥ 16 384 s: calibration never ends, progress wraps | §2.8 (limits) |
| F10 | 0x74 and 0x78 factors (p4, p9) and the p7 reset period cannot be given with 0x09 | §2.8 (what the host must do) |
| F11 | An aborted calibration leaves its maxima in RAM; a second calibration in the same power-on cycle starts from them | §2.8 (other facts) |
| F12 | Any byte sent during the scan wakes the module into config mode and stops the radar; 0x7A + 0xFE then cancels the scan without changing thresholds | §2.8 (during) |
| F13 | The scan takes ≈ 95 % of the set time | §2.8 (sequence) |
| F14 | Every calibration erases and writes 7 flash pages | §2.8, §2.9 |
| F15 | Hold (0x76) is always trigger (0x72) − (p3 − p8); with the factory factors exactly 1 dB below trigger | §2.8 (results) |

### 3.2. ESPHome component (dev-2 `dc9a86271d`)

| # | Problem | Where [C] | Effect | Proposed fix |
| --- | --- | --- | --- | --- |
| E1 | **Standard output is not restored after calibration.** The module comes back in minimal output (F2), but `finish_calibration_()` only re-reads thresholds; `standard_output_` stays true and `WORK_OUTPUT_MODE` is never queued. No link timeout happens either, because minimal frames keep arriving | `ld2410s.cpp:390`; `WORK_OUTPUT_MODE` is requested only from `set_standard_output()` (`:402`) | With `standard_output` on, the gate energy sensors (and v8 limits) stop updating after a calibration until the switch is toggled or the ESP restarts; the switch still shows on | In `finish_calibration_()`, also request `WORK_OUTPUT_MODE` when standard output is on (or add 0x7A to the re-read sequence) |
| E2 | Validation lets through values the firmware cannot use: factors up to 65535 (F5, F6), scan time 1–5 s (F7) and ≥ 16 384 s (F9) | `button.py:28-35` | Wrong thresholds without a warning; with ≥ 16 384 s the scan never ends and `calibrating_` blocks every other command until the ESP restarts | Factors 0–10 (or at most 0–160 so 93 + factor ≤ 255), scan time 10–600 s, as the HLK tool |
| E3 | Factor 0 is refused although the firmware accepts it | `button.py:28-29` (`min=1`) | A user cannot set threshold = measured maximum | `min=0` |
| E4 | After an ESP reboot during a scan the init sequence can send `FF` before the first progress frame is parsed, which stops the scan (F12); the guard in `run_sequence_` only holds once `calibrating_` is set | `ld2410s.cpp:239` then `:515` | Scan cancelled; possible but not seen on the device | Wait for one data frame (or ≈ 500 ms of RX) before the first init command |
| E5 | 0x74 and 0x78 change with every calibration, but the component neither reads nor shows them | `THRESHOLDS_READ_SEQUENCE` reads 0x73/0x77 only | The user sees only half of the result; a later factory reset restores them | Optional: log 0x75/0x79 after the scan; how to show them: [section 6](#6-exposing-the-four-threshold-arrays-in-esphome) |
| E6 | The factory reset restores all four threshold arrays (trigger, confirm, hold, still) and six parameters, but not p3, p4, p7, p8, p9, p13 | `FACTORY_RESET_SEQUENCE`, `PARAMETER_KEYS` | Values set by the HLK tool or an earlier 0x09 stay; only p4, p9, p7 affect a later calibration | Optional: add them to the 0x70 write of the factory reset |
| E7 | Comment says the module "leaves configuration mode" after 0x09; in the firmware the scan starts on the `FE` the component sends | `ld2410s.cpp:123-124` | None (the sequence is right) | Fix the comment |
| E8 | If the 100 % frame is lost, the end is detected only by the 10 s silence and logged as "progress stopped at 99 %" although the scan finished | `ld2410s.cpp:221-224` | Misleading warning only; thresholds are still re-read | Accept, or log at info level when the module came back with minimal frames |
| E9 | Threshold numbers are limited to 10–100 dB; a calibrated value above 100 (only with factors > 7) is shown but cannot be set back by the slider | `number.py:40` | Minor | None needed if E2 limits the factors |

Already fixed in dev-2 (kept here because they were real):

- The 5 s settle after 100 % (F1) — found on hardware, `CALIBRATION_SETTLE_MS`.
- Thresholds not updated in HA after calibration until a restart (PR #8486 field report) — fixed by the re-read in
  `finish_calibration_()`.
- Time checks counted from `last_progress_at_ = 0` blocked work after boot and after the 32-bit counter wrapped
  (doc/claude.md §9); the check now runs only while `calibrating_`.
- Guards described in the v5 commit (`7cb3a86e42`): a second press, a late 100 % frame and the link timeout cannot
  start anything during the scan, and threshold edits are refused; covered by the unit tests
  `CalibrationWaitsForTheScan`, `CalibrationDoublePressRunsOnce`, `ThresholdEditDuringCalibrationIsRefused`
  (`tests/components/ld2410s/ld2410s_parameter_write.cpp`).

## 4. Recommendations

For users:

1. Leave the room and switch off moving sources (fans, curtains in a draft) for the whole scan; anything that moves
   ends up in the thresholds (F3).
2. Keep the factory factors (2/1) unless detection is too sensitive; change them in steps of 1–3 dB.
3. Use 60–120 s. Do not calibrate from an automation (flash wear, F14).
4. After calibration, check trigger/hold in the gate numbers; lower far gates that got 42–43 dB if they must detect
   (F4).
5. With `standard_output` on, toggle the switch after calibration until E1 is fixed.

For the component (in this order of value): E1, E2 + E3, E4; E5–E9 are optional.

## 5. Open questions and checks on a device

1. Lockup after 100 % (F1): send one `FF` at +0.1 s, +1 s, +3 s, +4 s after the 100 % frame and see which windows
   lock the module; confirms or rejects the bootloader hypothesis.
2. Output mode after calibration (F2, E1): with `standard_output` on, run a 30 s scan and check the VV log for
   standard vs. minimal frames afterwards.
3. Empty gates (F4): after a scan in an empty room, read 0x73/0x77 and look for 42/43 and 41/42 dB on the far gates.
4. The [HW] values trigger 100… / hold 94 on all gates (analysis §8.5) do not fit the formula (maximum ≈ 93 dB + factor,
   hold = trigger − 1). Either an earlier tool used large factors, or the formula/energy range is wrong. Run a scan
   with known factors and compare.
5. Scan time limits (F7, F9) and factor wrap (F5) are static findings; a 3 s scan and a factor 200 scan on the test
   device would confirm them cheaply (restore afterwards with the factory reset button).
6. ESP reboot during a scan (E4): OTA in the middle of a 120 s scan and check whether the scan completes.
7. Background speed of `E_A` (hypothesis, not checked): during the scan the k = 3 background of `E_A` adapts at
   ≈ 4.2 frames/s (time constant ≈ 1.9 s), but in state 0 the same filter runs at 0.5 Hz (≈ 16 s). Slow changes in
   the scene (drift, a curtain) leave a larger residue in state 0 than during the scan, so a calibrated 0x72 may be
   lower than state 0 needs and give false triggers. Check: after a scan in an empty room, watch the reported state
   with report type 2 for false 0 → 1 transitions and compare the energies in state 0 with 0x72.
8. Threshold interface ([section 6](#6-exposing-the-four-threshold-arrays-in-esphome)), not checked: whether
   `api.respond` still works after the action waits (`wait_until`) for the UART reply, and how much RAM one threshold
   `number` costs on ESP32 and ESP8266.

## 6. Exposing the four threshold arrays in ESPHome

Status: discussion only (3 Dec 2026); no option is chosen and nothing is implemented. Calibration writes all four
arrays ([ld2410s.md §2.8](ld2410s.md#28-calibration)), but the component shows only two of them (E5 in
[section 3.2](#32-esphome-component-dev-2-dc9a86271d)).

### 6.1. Current state [C]

From `number.py` in dev-2 `dc9a86271d`:

- The config has optional keys `gate_0` … `gate_15`. Each gate has optional `trigger_threshold` (0x72) and
  `hold_threshold` (0x76), so there are at most 2 × 16 = 32 threshold `number` entities.
- Only the gates and keys in the YAML create an entity. If no gate is configured, the threshold code is not compiled
  (`USE_LD2410S_THRESHOLDS`, `USE_LD2410S_THRESHOLD_NUMBERS`).
- Every threshold number has `entity_category: config`, range 10–100 dB and step 1. A change is written with
  `control_threshold(entity, value)`.
- `disabled_by_default` is not set, so every configured threshold is visible in Home Assistant at once.

Adding 0x74 and 0x78 the same way gives up to 4 × 16 = 64 entities.

### 6.2. Names for 0x74 and 0x78

The existing keys say what the threshold does (`trigger`, `hold`), not which state uses it. The proposed names
follow the same rule. What each threshold does is described in [ld2410s.md §2.4](ld2410s.md#24-detection-states) and [§2.5](ld2410s.md#25-thresholds).

| Array | What the threshold does | Proposed key | Key in improvements.md F1 |
| --- | --- | --- | --- |
| 0x72 | state 0 → 1: first movement | `trigger_threshold` | — |
| 0x74 | state 1 → 2: confirms the movement within ≈ 5.7 s, otherwise back to 0 (filters noise spikes) | `confirm_threshold` | `check_threshold` |
| 0x76 | state 2: every hit restarts the hold timer | `hold_threshold` | — |
| 0x78 | state 3 → 2: after the hold timer runs out, looks for a still person (16-frame average) | `still_threshold` | `countdown_threshold` |

Reasons for not using the F1 names ([improvements.md](improvements.md), F1 = thresholds of states 1 and 3):

- `check` is too general: every threshold checks something.
- `countdown` names the timer, not the threshold. The name does not tell the user that this threshold decides how
  easily a still person is found.

`still` is a known word for ESPHome users: LD2410 has `still_threshold` and `move_threshold` for each gate. The
documentation must still explain the difference: on LD2410S this threshold is used only in state 3 and only for
gates up to 7.

The F1 names are also correct if the keys should follow the state names of this document; the choice is open.

Descriptive names by what each array catches (all four are movement thresholds,
[ld2410s.md §2.5](ld2410s.md#25-thresholds)):

**All four arrays are motion thresholds [S].** Every state removes the static background with MTI before it compares
with a threshold ([ld2410s.md §2.1](ld2410s.md#21-background-fmcw-chirps-fft-and-mti)), so nothing that stands completely still is ever detected. The arrays
differ only in how small and how slow a movement they can catch. Names such as "trigger static" / "hold static" for
0x72 and 0x76 would be wrong: calibration computes both from the same maximum `max_A` and only the factor differs
([ld2410s.md §2.8](ld2410s.md#28-calibration)), so trigger and hold measure energy the same way.

| Array | State | Processing | What it actually catches | Descriptive name |
| --- | --- | --- | --- | --- |
| 0x72 | 0 clear | 1 chirp, k = 3 | movement that wakes the sensor | trigger move |
| 0x74 | 1 presence check | 3 chirps averaged (≈ 4.8 dB less noise), k = 3, all 16 gates, no local-maximum condition | the same movement again, more sensitively | confirm move |
| 0x76 | 2 presence | 1 chirp, k = 3 | movement that keeps presence | hold move |
| 0x78 | 3 absence check | 3 chirps, k = 6 (≈ 15 s background), 16-frame average, gates 0–7 only | breathing and small shifts of a still person | hold micro move |

Only state 3 has real "still / micro" behaviour: the background is almost frozen and the 16-frame average lifts
breathing out of the noise. The proposed YAML keys are in the table above.

### 6.3. Options for the Home Assistant interface

| Option | In Home Assistant | Good | Bad |
| --- | --- | --- | --- |
| a. One `number` per gate and array (current pattern) | 64 entities at most, only the ones in the YAML | History per gate, works from the dashboard without scripts, no new code pattern | RAM for each entity (not measured), a long entity list; add `disabled_by_default: true` so Home Assistant hides them until the user enables them |
| b. Multiplexed: gate `number` (0–15), array `select`, value `number` | 3 entities; the value is read when the selection changes and written when it is set | Easy to use by hand from the dashboard | In an automation one read needs three service calls and a wait for the UART reply; an equal value gives no state change, so the wait times out; the dashboard and an automation change the same selection and spoil each other's reads; no history per gate; ESPHome entities have no attributes, so (gate, array, value) can only come as text or as a `homeassistant.event`; a table of 16 gates needs a custom card |
| c. API actions with a response (`api: actions:` with `api.respond`, `esphome/components/api/__init__.py:180`) | Services such as `read_thresholds(table)` returning all 16 values and `write_threshold(table, gate, value)` | One call returns the whole answer in `response_variable`; no waiting for a state change, no races, no entities | Nothing visible in the dashboard without a script or a card; the action must wait for the UART reply before `api.respond` (open question 8 in [section 5](#5-open-questions-and-checks-on-a-device)) |

Reading a whole array fits the protocol: 0x73, 0x75, 0x77 and 0x79 return all 16 gates in one reply, so choosing a
gate for a read (option b) is artificial.

Example call for option c in a Home Assistant script:

```yaml
- action: esphome.radar_read_thresholds
  data: {table: 0x72}
  response_variable: r      # r.gates = [100, 100, 97, ...]
```

