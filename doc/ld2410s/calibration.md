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
   │ 09 00 trig hold scan ───────────────────▶│ factors and scan time to RAM, report type = 3
   │◀─────────────────────── 09 01 00 00 ─────│ plain ACK (no progress in it)
   │ FE 00 (config off) ─────────────────────▶│ type 3 → calibration start (0x0800BB38)
   │◀─────────────────────── FE 01 ACK ───────│
   │◀──── F4..F1 03 00 03 pp pp F8..F5 ───────│ progress frame every ≈ 254 ms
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
| F4 | An empty gate gets 40 or 41 dB + factor from a fixed pseudo-random sequence (the same after every restart), higher than the factory far-gate values | §2.8 (results) |
| F5 | `dB + factor` above 255 wraps (e.g. 60 + 200 = 4 dB: the gate triggers on anything) | §2.8 (limits) |
| F6 | A factor above 255 is silently cut to its low byte (256 → 0) | §2.8 (limits) |
| F7 | Scan time below 6 s: no maxima are collected, all gates get 40 or 41 dB + factor [HW: 5 s scan] | §2.8 (limits) |
| F8 | Scan time 0: calibration ends on the first frame (progress is a float division by 0, no crash), gates as in F7 | §2.8 (limits) |
| F9 | Scan time ≥ 16 384 s: calibration never ends, progress wraps | §2.8 (limits) |
| F10 | The confirm and still factors (0x04, 0x09) and the absence check length (0x07, reset period of the still measurement) cannot be given with 0x09 | §2.8 (what the host must do) |
| F11 | An aborted calibration leaves its maxima in RAM; a second calibration in the same power-on cycle starts from them | §2.8 (other facts) |
| F12 | Any byte sent during the scan wakes the module into config mode and stops the radar; 0x7A + 0xFE then cancels the scan without changing thresholds | §2.8 (during) |
| F13 | The scan takes slightly more than the set time (≈ 102 %, ≈ 254 ms per frame) [HW] | §2.8 (sequence) |
| F14 | Every calibration erases and writes 7 flash pages | §2.8, §2.9 |
| F15 | Hold (0x76) is trigger (0x72) − (trigger factor − hold factor); with the factory factors exactly 1 dB below trigger. On the test module only on gates 2–15 [HW] | §2.8 (results) |
| F16 | The test module's calibration does not match the published image on gates 0–3 and swaps the empty-gate values of confirm and still [HW] | §2.8 |
| F17 | The first configuration session after the restart that ends calibration drops out right after its first ACK [HW] | §4.1.4 |

### 3.2. ESPHome component (dev-2 `dc9a86271d`)

The bugs found in the calibration code of `dev-2` are taken by versions of [ld2410s-plan.md](ld2410s-plan.md), with
their details there (status 6 Dec 2026):

| # | Problem | Version |
| --- | --- | --- |
| E1 | standard output not restored after calibration (F2) | v5 (whole init after calibration), v6 (output mode set again) |
| E2 | factors and scan time not limited (F5–F9) | v5 (factors 0–10, scan time 10–600 s) |
| E3 | factor 0 refused | v5 |
| E4 | an ESP restart during a scan can stop it (F12) | v5 |
| E5 | `0x74` and `0x78` not read after a calibration | v7 (all four sets read back) |
| E6 | factory reset leaves the calibration factors, absence check length and scan time | v4 (all 13 parameters) |
| E7 | wrong comment on when the scan starts | v5 |
| E8 | a lost 100 % frame logged as stopped at 99 % | v5 |
| E9 | threshold numbers limited to 100 dB | v7 (range up to 103 dB) |

## 4. Recommendations

For users:

1. Leave the room and switch off moving sources (fans, curtains in a draft) for the whole scan; anything that moves
   ends up in the thresholds (F3).
2. Keep the factory factors (2/1) unless detection is too sensitive; change them in steps of 1–3 dB.
3. Use 60–120 s. Do not calibrate from an automation (flash wear, F14).
4. After calibration, check trigger/hold in the gate numbers; lower far gates that got 42–43 dB if they must detect
   (F4).
5. With `standard_output` on, toggle the switch after calibration until E1 is fixed (v5, v6).

For the component: see [§3.2](#32-esphome-component-dev-2-dc9a86271d).

## 5. Open questions and checks on a device

The device checks for the component (output mode after calibration, an ESP restart during a scan, re-reading after
calibration) are in the device tests of v5 and v6 of [ld2410s-plan.md](ld2410s-plan.md); the questions below are
about the module.

1. Lockup after 100 % (F1): send one `FF` at +0.1 s, +1 s, +3 s, +4 s after the 100 % frame and see which windows
   lock the module; confirms or rejects the bootloader hypothesis.
3. Empty gates (F4): done with a 5 s scan [HW, hardware.md 3–4 Dec 2026]: trigger 42/43 and hold 41/42 on gates 4–15 as
   the code predicts; gates 0–3 differ (F16).
4. The [HW] values trigger 100… / hold 94 on all gates (analysis §8.5) do not fit the formula (maximum ≈ 93 dB + factor,
   hold = trigger − 1). Either an earlier tool used large factors, or the formula/energy range is wrong. Run a scan
   with known factors and compare.
5. Scan time limits (F7, F9) and factor wrap (F5) are static findings; a 3 s scan and a factor 200 scan on the test
   device would confirm them cheaply (restore afterwards with the factory reset button).
7. Background speed of `E_A` (hypothesis, not checked): during the scan the k = 3 background of `E_A` adapts at
   ≈ 3.9 frames/s (time constant ≈ 2 s), but in state 0 the same filter runs at 0.5 Hz (≈ 16 s). Slow changes in
   the scene (drift, a curtain) leave a larger residue in state 0 than during the scan, so a calibrated 0x72 may be
   lower than state 0 needs and give false triggers. Check: after a scan in an empty room, watch the reported state
   with report type 2 for false 0 → 1 transitions and compare the energies in state 0 with 0x72.
8. Threshold interface ([section 6](#6-exposing-the-four-threshold-arrays-in-esphome)), not checked: whether
   `api.respond` still works after the action waits (`wait_until`) for the UART reply, and how much RAM one threshold
   `number` costs on ESP32 and ESP8266.

## 6. Exposing the four threshold arrays in ESPHome

Status: **implemented on 5 Dec 2026 in dev-2 (uncommitted), option a** (one `number` per gate and array) with the
keys `trigger_threshold`, `confirm_threshold`, `hold_threshold` and `still_threshold` (still only `gate_0` …
`gate_7`). Init and the read after calibration read all four arrays; an edit writes only the arrays and gates that
changed, so one edit is one command and one flash erase. Sections 6.1–6.4 below are the discussion before the
decision; 6.1 describes the state before it.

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
| 0x74 | state 1 → 2: confirms the movement within 23 frames (≈ 6 s), otherwise back to 0 (filters noise spikes) | `confirm_threshold` | `check_threshold` |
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

