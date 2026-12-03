# LD2410S automatic calibration (command 0x0009)

State as of 3 Dec 2026. Firmware facts come from static analysis of firmware 1.1.1 (Ghidra pseudo-C
[`firmware/decompiled/c/ld2410s_fw_v1.1.1.c`](firmware/decompiled/c/ld2410s_fw_v1.1.1.c) and the disassembly
[`firmware/decompiled/fw_disasm_functions.txt`](firmware/decompiled/fw_disasm_functions.txt), branch `ld2410s-doc`
`ec9a66d0fd`). Component facts come from branch `ld2410s-dev-2` `dc9a86271d` (`esphome/components/ld2410s/`). Every
claim is marked:

- **[S]** static analysis of the firmware, not checked on a device;
- **[HW]** seen on the test device (`esp32-829d5c`, firmware 1.1.1, [analysis.md §8](analysis.md#8-results-on-hardware-2930-nov-2026));
- **[C]** read in the component code.

Related documents: [firmware analysis §15](firmware/LD2410S-firmware-analysis.md#15-calibration-auto-threshold-0x09),
[protocol §6](firmware/LD2410S-protocol-v1.1.1.md#6-calibration-0x09),
[analysis §3](analysis.md#3-calibration-in-minimal-output-mode).

Contents:

- [1. Summary](#1-summary)
- [2. Input parameters](#2-input-parameters)
- [3. The process](#3-the-process)
- [4. Results](#4-results)
- [5. Bugs and problems](#5-bugs-and-problems)
- [6. Recommendations](#6-recommendations)
- [7. Open questions and checks on a device](#7-open-questions-and-checks-on-a-device)
- [8. Background: FMCW, FFT, chirps, MTI and detection states](#8-background-fmcw-fft-chirps-mti-and-detection-states)
- [9. Exposing the four threshold arrays in ESPHome](#9-exposing-the-four-threshold-arrays-in-esphome)

## 1. Summary

Calibration measures the room for a set time and builds **all four** per-gate threshold arrays from the strongest
energy seen in each gate, plus a fixed margin ("factor") in dB:

```text
threshold[g] = round(20·log10(max energy in gate g + 0.001)) + factor
```

It does not learn a noise floor or an average; it takes the **maximum**. Anything that moves in range during the
scan raises the thresholds of those gates. At the end the module saves the new thresholds to flash and **resets
itself** (MCU reset), so it comes back in minimal output with config mode off. [S]

| Array | Detection state that uses it | Energy measured during the scan | Factor |
| --- | --- | --- | --- |
| 0x72 trigger | 0 empty | `max_A`: one chirp, MTI k = 3 | p3 (from 0x09) |
| 0x74 check (undocumented) | 1 candidate check | `max_C`: average of chirps 1–3, MTI k = 3 | p4 (only via 0x70) |
| 0x76 hold | 2 presence | `max_A` (the same as 0x72) | p8 (from 0x09) |
| 0x78 countdown (undocumented) | 3 countdown to absence | `max_B`: 16-frame average of chirps 1–3, MTI k = 6 | p9 (only via 0x70) |

The ESPHome component (v5, in dev-2) shows trigger (0x72) and hold (0x76) only; 0x74 and 0x78 also change, but the
component neither reads nor shows them.

The terms chirp, MTI k and the detection states 0–3 are explained in
[section 8](#8-background-fmcw-fft-chirps-mti-and-detection-states).

## 2. Input parameters

### 2.1. Command 0x0009

```text
FD FC FB FA | 08 00 | 09 00 | trigger factor u16 | hold factor u16 | scan time u16 (s) | 04 03 02 01
```

The handler (0x08004D78) accepts the command only in config mode and only with length exactly 8. It does no range
check. [S]

| Word | Written to | Stored as | Factory | Effect |
| --- | --- | --- | --- | --- |
| trigger factor | p3 (0x200014F0) | **u8** (low byte only) | 2 | dB added to `max_A` for array 0x72 |
| hold factor | p8 (0x200014F2) | **u8** (low byte only) | 1 | dB added to `max_A` for array 0x76 |
| scan time | p13 (0x200014F4) | u16 | 120 s | number of frames = `p13 × 4` |

The command itself starts nothing: it stores the three values in RAM and sets the report type to 3. Calibration
starts on the following `0xFE` (end config). The values reach flash only at the end of a successful calibration,
together with the thresholds. [S]

### 2.2. Saved parameters that also take part

These are set only through command 0x70 (the component never writes them) and are read from the saved structure:

| Parameter | Factory | Effect on calibration |
| --- | --- | --- |
| p4 | 2 | dB added to `max_C` for array 0x74 |
| p9 | 1 | dB added to `max_B` for array 0x78 |
| p7 | 6 | every `p7 × 4` frames (24 ≈ 5.7 s) the k = 6 background and the 16-frame history are reset, so `max_B` is measured over short windows, just as state 3 lasts `p7 × 4` frames in detection |

The nearest and farthest gate (p10, p5) do **not** limit calibration: all 16 gates get new thresholds. [S]

### 2.3. How each input changes the result

- **Factor +1 → threshold +1 dB → that state is less sensitive.** A threshold is compared as
  `20·log10(E + 0.001) ≥ threshold`, so +6 dB of factor means the target must reflect twice the amplitude.
- **Trigger factor (p3)** sets how far above the empty room a movement must be to wake the sensor (state 0 → 1).
  Too small: false triggers from the same noise sources that were measured. Too large: slow or small movements are
  missed.
- **Hold factor (p8)** sets the margin of the presence state. Because 0x72 and 0x76 come from the **same** maximum,
  with the factory factors hold is always exactly trigger − 1 dB after calibration. Presence is held by every frame
  above 0x76, so a smaller hold factor holds presence longer (more easily by noise).
- **p4 / p9** do the same for the check and countdown states; 0x09 cannot change them.
- **Scan time (p13)**: longer gives more chance to catch rare noise peaks (higher, more robust thresholds) and more
  chance that someone walks in (wrong, too high thresholds). Maxima are collected only from frame 24 on, so a scan
  shorter than 6 s collects nothing (see [5.1](#51-firmware)).

### 2.4. In ESPHome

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
[5.2](#52-esphome-component-dev-2-dc9a86271d).

## 3. The process

### 3.1. Sequence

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

### 3.2. Start (0xFE with report type 3)

`cmd_00FE_end_config` (0x08004EC4) sees type 3 and calls `signal_state_reset` (0x0800BB38): it clears the average,
history and two of the MTI backgrounds, sets the frame counter 0x20000DDA to 0 and loads the radar configuration for
4 chirps per frame. From then on `radar_frame_dispatch` (0x08006014) sends every frame to
`auto_threshold_process_frame` (0x080039A8) instead of detection. Detection and the state machine do not run, and the
OT2 pin is not updated. [S]

### 3.3. Every frame

Frame period fixed at 0x3D = 61 ticks of 1/256 s ≈ 0.238 s (≈ 4.2 frames/s). [S]

1. `coherent_average_4chirp` (0x0800B80C) computes three energies per gate from the same 4 chirps:
   - `E_A`: chirp 0 through its own MTI k = 3 (as detection in states 0 and 2);
   - `E_C`: chirps 1–3 through MTI k = 3, averaged (as state 1);
   - `E_B1`: chirps 1–3 through MTI k = 6, averaged (as state 3).
   Every `p7 × 4` frames the k = 6 path and its history are reset.
2. `compute_energy_and_autothr_avg` (0x08007588): after 8 warm-up frames `E_B1` goes into a 16-frame history and
   `E_B = Σ / 16` (always divided by 16, also when fewer frames are stored).
3. The frame counter (u16) is incremented.
4. `auto_threshold_step` (0x080052EC): when the counter is > 23 (from the 24th frame), the per-gate maxima are
   updated: `max_A` (0x2000095C), `max_B` (0x2000091C), `max_C` (0x200008DC).
5. A type 3 report is sent:
   `F4 F3 F2 F1 | 03 00 | 03 | progress u16 LE | F8 F7 F6 F5`,
   `progress = (int)(counter / (p13 × 4) × 100)`.

The first 23 frames (≈ 5.5 s) are skipped because the MTI backgrounds still converge: right after a reset the
background-removed signal is the whole static scene, so it would give huge maxima.

### 3.4. Timing

The firmware assumes 4 frames per second, the real rate is ≈ 4.2, so the scan takes ≈ 95 % of the set time (120 s →
≈ 114 s) [S]. Progress rises by 1 % about every 1.14 s at 120 s; on the device 1 % per ≈ 0.3 s with a 30 s scan [HW].

### 3.5. End

When `counter ≥ p13 × 4` (in the same call, after the 100 % report has been sent): the thresholds are computed
([4.1](#41-threshold-formula)), the maxima are cleared, the whole working structure (four arrays + parameters,
0x5C bytes) is saved to flash 0x0800F800 (7 pages erased and written), then `delay_ms(10)` and
`error_handler_reset` → SYSRESETREQ. There is no ACK or "done" frame other than the 100 % progress report. [S]

### 3.6. What the ESPHome component does [C]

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

## 4. Results

### 4.1. Threshold formula

`auto_threshold_step` (0x080052EC), for each gate `g` [S]:

```text
dB(x) = (int)(20·log10(x + 0.001) + 0.5)          // rounded
if max ≤ 1.0:  max = 100 + rand() % 10           // raw ≤ 100: an "empty" gate → 40 or 41 dB
0x72[g] = (u8)(dB(max_A[g]) + p3)
0x76[g] = (u8)(dB(max_A[g]) + p8)
0x74[g] = (u8)(dB(max_C[g]) + p4)
0x78[g] = (u8)(dB(max_B[g]) + p9)
```

- `max` is the float amplitude `E` (the report sends `E × 100`); in the component's energy sensor scale,
  `dB = 20·log10(raw/100 + 0.001)`, so the threshold is "highest energy-sensor value seen during the scan + factor".
- The amplitude of one gate is at most ≈ √2 · 32767 ≈ 46 341 (int16 I/Q after MTI), so a measured dB is at most
  ≈ 93 dB, and a threshold at most 93 + factor. [S]
- An empty gate (nothing above raw 100) does **not** get a low threshold: it gets 40–41 dB + factor at random,
  which is higher than the factory values for far gates (31 / 28 dB). [S]

### 4.2. Example with the factory factors

| Measured maximum | 0x72 (p3 = 2) | 0x76 (p8 = 1) |
| --- | --- | --- |
| raw 5 000 (E = 50, 34 dB) | 36 | 35 |
| raw 50 000 (E = 500, 54 dB) | 56 | 55 |
| raw ≤ 100 (empty gate) | 42 or 43 | 41 or 42 |

### 4.3. What persists and what the host sees afterwards

- The four arrays and p3, p8, p13 are in flash; a power cycle keeps them. Only the factory reset of the component (or
  0x64, or another calibration) changes them again.
- After the reset: ≈ 3 s silence, then minimal frames, state 0, config off, report type 0 (the type is not stored).
  A host that uses standard output must switch it on again. [S]
- The new thresholds are used from the first frame after the boot (`load_default_thresholds` loads them from flash).
- Seen on the device [HW] (analysis §8.5): trigger 100, 100, 97, 97, 95…, hold 94 on all gates. These were the values
  on the module before the tests, so they come from an earlier calibration with unknown factors; they do not fit the
  formula with the factory factors (see [7](#7-open-questions-and-checks-on-a-device)).

## 5. Bugs and problems

### 5.1. Firmware

| # | Problem | Cause | Evidence | Host workaround |
| --- | --- | --- | --- | --- |
| F1 | A config command sent within ≈ 1 s after the 100 % frame gets no answer, and the module stays silent until power off | The module saves flash and resets 10 ms after the 100 % frame; a byte during the reset or boot window is the likely cause. Hypothesis: the IAP bootloader (not in the .bin) sees UART traffic and stays in upgrade mode | [HW] symptom; cause not confirmed | Send nothing for ≥ 5 s after 100 % (the component does) |
| F2 | Calibration ends with a reset and drops the output mode to minimal | `error_handler_reset` after the save; report type is not stored | [S] | Send 0x7A again after the end |
| F3 | Every movement during the scan sets the thresholds of those gates to that movement + factor (insensitive gates) | Maximum, not a statistic; no outlier rejection | [S] | Empty room for the whole scan; check the result |
| F4 | An empty gate gets 40–41 dB + factor, at random, higher than the factory far-gate values | `max ≤ 1.0 → 100 + rand() % 10` | [S] | Lower far-gate thresholds by hand afterwards if needed |
| F5 | `dB + factor` above 255 wraps (e.g. 60 + 200 = 4 dB: the gate triggers on anything) | Result stored as u8 without a check | [S] | Keep the factors small (the HLK tool offers 0–10) |
| F6 | A factor above 255 is silently cut to its low byte (256 → 0) | 0x09 stores only the low byte of each factor | [S] | Factors 0–255, in practice 0–10 |
| F7 | Scan time below 6 s: no maxima are collected, all gates get the random 40–41 dB + factor | Maxima only from frame 24; end at `p13 × 4` frames | [S] | Scan time ≥ 10 s (the HLK tool offers 10–600 s) |
| F8 | Scan time 0: division by zero in the progress, calibration ends on the first frame with random thresholds | No range check | [S] | Never send 0 |
| F9 | Scan time ≥ 16 384 s: calibration never ends, progress wraps | Frame counter is u16 (`ldrh`/`strh` at 0x080039EA), compared with `p13 × 4` in 32 bits | [S] | Scan time ≤ 16 383 s, in practice ≤ 600 s |
| F10 | 0x74 and 0x78 factors (p4, p9) and the p7 reset period cannot be given with 0x09 | Only p3, p8, p13 are in the command | [S] | Write p4/p9/p7 with 0x70 before 0x09 |
| F11 | An aborted calibration leaves its maxima in RAM; a second calibration in the same power-on cycle starts from them | The maxima are cleared only at the end of a successful scan; `signal_state_reset` does not clear them | [S] | Power-cycle (or let a scan finish) before calibrating again |
| F12 | Any byte sent during the scan wakes the module into config mode and stops the radar; 0x7A + 0xFE then cancels the scan without changing thresholds | UART wake-up path (firmware analysis §17.3) | [S] | Send nothing during the scan |
| F13 | The scan takes ≈ 95 % of the set time | Fixed period 61 ticks vs. the assumed 4 frames/s | [S]; rate [HW] | Cosmetic |
| F14 | Every calibration erases and writes 7 flash pages | Whole structure saved | [S] | Do not run calibration in a loop or by automation |
| F15 | Hold (0x76) is always trigger (0x72) − (p3 − p8); with the factory factors exactly 1 dB below trigger | Both come from `max_A` | [S] | Adjust hold by hand if a longer hold is wanted |

### 5.2. ESPHome component (dev-2 `dc9a86271d`)

| # | Problem | Where [C] | Effect | Proposed fix |
| --- | --- | --- | --- | --- |
| E1 | **Standard output is not restored after calibration.** The module comes back in minimal output (F2), but `finish_calibration_()` only re-reads thresholds; `standard_output_` stays true and `WORK_OUTPUT_MODE` is never queued. No link timeout happens either, because minimal frames keep arriving | `ld2410s.cpp:390`; `WORK_OUTPUT_MODE` is requested only from `set_standard_output()` (`:402`) | With `standard_output` on, the gate energy sensors (and v8 limits) stop updating after a calibration until the switch is toggled or the ESP restarts; the switch still shows on | In `finish_calibration_()`, also request `WORK_OUTPUT_MODE` when standard output is on (or add 0x7A to the re-read sequence) |
| E2 | Validation lets through values the firmware cannot use: factors up to 65535 (F5, F6), scan time 1–5 s (F7) and ≥ 16 384 s (F9) | `button.py:28-35` | Wrong thresholds without a warning; with ≥ 16 384 s the scan never ends and `calibrating_` blocks every other command until the ESP restarts | Factors 0–10 (or at most 0–160 so 93 + factor ≤ 255), scan time 10–600 s, as the HLK tool |
| E3 | Factor 0 is refused although the firmware accepts it | `button.py:28-29` (`min=1`) | A user cannot set threshold = measured maximum | `min=0` |
| E4 | After an ESP reboot during a scan the init sequence can send `FF` before the first progress frame is parsed, which stops the scan (F12); the guard in `run_sequence_` only holds once `calibrating_` is set | `ld2410s.cpp:239` then `:515` | Scan cancelled; possible but not seen on the device | Wait for one data frame (or ≈ 500 ms of RX) before the first init command |
| E5 | 0x74 and 0x78 change with every calibration, but the component neither reads nor shows them | `THRESHOLDS_READ_SEQUENCE` reads 0x73/0x77 only | The user sees only half of the result; a later factory reset restores them | Optional: log 0x75/0x79 after the scan; how to show them: [section 9](#9-exposing-the-four-threshold-arrays-in-esphome) |
| E6 | The factory reset restores trigger/hold/check/countdown and six parameters, but not p3, p4, p7, p8, p9, p13 | `FACTORY_RESET_SEQUENCE`, `PARAMETER_KEYS` | Values set by the HLK tool or an earlier 0x09 stay; only p4, p9, p7 affect a later calibration | Optional: add them to the 0x70 write of the factory reset |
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

## 6. Recommendations

For users:

1. Leave the room and switch off moving sources (fans, curtains in a draft) for the whole scan; anything that moves
   ends up in the thresholds (F3).
2. Keep the factory factors (2/1) unless detection is too sensitive; change them in steps of 1–3 dB.
3. Use 60–120 s. Do not calibrate from an automation (flash wear, F14).
4. After calibration, check trigger/hold in the gate numbers; lower far gates that got 42–43 dB if they must detect
   (F4).
5. With `standard_output` on, toggle the switch after calibration until E1 is fixed.

For the component (in this order of value): E1, E2 + E3, E4; E5–E9 are optional.

## 7. Open questions and checks on a device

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
8. Threshold interface ([section 9](#9-exposing-the-four-threshold-arrays-in-esphome)), not checked: whether
   `api.respond` still works after the action waits (`wait_until`) for the UART reply, and how much RAM one threshold
   `number` costs on ESP32 and ESP8266.

## 8. Background: FMCW, FFT, chirps, MTI and detection states

### 8.1. FMCW

FMCW (frequency-modulated continuous wave) is how the radar measures distance. A pulse radar measures the time until
the echo returns (≈ 6.7 ns for 1 m), which is hard with cheap electronics. An FMCW radar instead sends a wave whose
frequency rises steadily, e.g. from 24.0 to 24.25 GHz within tens of microseconds. One such sweep is a **chirp**.

```text
frequency
   ▲        sent       received (late by Δt)
   │          ╱          ╱
   │        ╱          ╱
   │      ╱  ↕ Δf    ╱
   │    ╱          ╱
   │  ╱          ╱
   └──────────────────────▶ time
```

While the echo travels, the transmitter has already moved to a higher frequency. The receiver mixes the sent and the
received signal and gets their **difference Δf** (the beat frequency, kHz to MHz, easy to measure). A farther object
gives a later echo and a larger Δf: **distance ↔ beat frequency**.

The smallest distance step the radar can separate depends on how far the frequency rises in one chirp (bandwidth B):
`Δd = c / 2B`. The LD2410S gate is 0.7 m, which gives B ≈ 214 MHz (our calculation, not a vendor figure).

### 8.2. FFT

The FFT (fast Fourier transform) turns a signal over time into its frequencies: which frequencies it contains and how
strong each is. The beat signal is a sum of sine waves, one per reflecting object, each with the frequency of its
distance:

```text
beat signal (time)                   after the FFT (frequency = distance)
 ∿∿∿∿∿∿∿∿∿∿∿∿∿∿∿∿                    │      █
  (wall at 3 m + person at 1.4 m)     │  █   █
                                      │  █ ▁ █ ▁ ▁
                                      └──┴─┴─┴─┴─┴──▶
                                       gate 2   gate 4
```

The FFT splits this mixture into bins; each bin is a range of distances, i.e. one **gate** of 0.7 m. Each bin is a
**complex number** (I/Q):

- **amplitude**: how strongly that gate reflects;
- **phase**: the exact position inside the gate. The wavelength is ≈ 12.5 mm, so a movement of ≈ 6 mm turns the
  phase by a full circle. This is why the radar sees breathing: the chest moves a few millimetres, the phase changes
  a lot, the amplitude hardly at all.

In the LD2410S the radar chip ICL1112 does the FMCW and the FFT itself and sends the MCU 16 complex bins per chirp
over SPI; the MCU (PY32) does no FFT [S]:

```text
ICL1112 (radar chip)                        PY32 (MCU)
┌──────────────────────────────┐   SPI    ┌────────────────────────────┐
│ chirp → mix → ADC → FFT      │ ───────▶ │ MTI → average → |E| → dB   │
│ = 16 complex bins            │ 16 × I/Q │ → compare with thresholds  │
└──────────────────────────────┘          └────────────────────────────┘
```

### 8.3. Chirps and frames

A **frame** is the group of chirps processed together (firmware analysis
[§14](firmware/LD2410S-firmware-analysis.md#14-energy-generation-and-reporting)) [S]:

| State | Chirps per frame | Used |
| --- | --- | --- |
| 0 empty, 2 presence | 1 | that chirp |
| 1 check, 3 countdown, calibration | 4 | average of chirps 1–3; chirp 0 is skipped |

The average is **coherent**: the complex values are added with their phase. A real echo adds up in phase, noise has a
random phase and partly cancels, so the signal-to-noise ratio improves by about √3 (≈ 4.8 dB). That is why the states
that must confirm or keep a weak target (1 and 3) use 4 chirps. The code does not say why chirp 0 is skipped; a likely
reason is that the first chirp after the radar wakes up is not stable yet (assumption).

### 8.4. MTI and k

MTI (moving target indication) removes everything that does not move. A wall or a cupboard gives the same complex
value in its gate chirp after chirp. The firmware keeps an estimate of this still background for each gate and
subtracts it (0x0800D8A8) [S]:

```text
bg = bg + (x − bg) / 2^k     // the background slowly follows the input
y  = x − bg                  // only what changed remains
```

This is an exponential moving average. **k sets how long the filter remembers**: a new value enters the background
with weight 1/2^k, and the time constant is about 2^k frames.

| k | Weight of a new value | Time constant | At ≈ 4.2 frames/s (states 1, 3, calibration) | At 0.5 Hz (state 0) |
| --- | --- | --- | --- | --- |
| 3 | 1/8 | ≈ 8 frames | ≈ 1.9 s | ≈ 16 s |
| 6 | 1/64 | ≈ 64 frames | ≈ 15 s | — |

- **Small k (3)**: the background adapts fast. Sudden changes (walking) show well, but a person who stops soon
  "sinks" into the background and disappears from the energy. Used in states 0, 1 and 2.
- **Large k (6)**: the background is almost frozen. Slow, small changes (breathing, shifting on a chair) stay
  visible much longer. Used in state 3, which checks whether someone is still sitting quietly before reporting
  "nobody"; the energy there is also averaged over 16 frames.

On every state change the background is reset (`bg = x`), so the first output is exactly 0. This is where the
occasional all-zero energies in the reports come from.

### 8.5. Detection states 0–3

The firmware runs a state machine with four internal states (firmware analysis
[§16.3](firmware/LD2410S-firmware-analysis.md#163-state-machine-0x0800c9dc--0x0800c830)). Each state has its own
threshold array, its own number of chirps, MTI k and measurement rate [S]:

| State | Meaning | Thresholds | Chirps, MTI k | Rate (factory) | Gates checked |
| --- | --- | --- | --- | --- | --- |
| 0 empty | nobody; waiting for the first movement | 0x72 trigger | 1, k = 3 | p11, 0.5 Hz (every 2 s) | nearest … farthest + p1 (4 extra gates) |
| 1 check | something moved; confirm it | 0x74 | 4, k = 3 | ≈ 4.2 Hz | all 16 |
| 2 presence | someone is there; hold presence | 0x76 hold | 1, k = 3 | p2, 4 Hz | nearest … farthest |
| 3 countdown | no movement for the hold time; last check for a still person | 0x78 | 4, k = 6, 16-frame average | ≈ 4.2 Hz | nearest … gate 7, only if average ≥ 20 dB |

A gate is a target when `20·log10(E + 0.001) ≥ threshold[gate]`; in states 0, 2 and 3 it must also be a local
maximum (not weaker than its neighbour gates).

```text
            target                      target before frame 24, gate < farthest
 ┌─────────┐ ────────────▶ ┌─────────┐ ─────────────────────────────────▶ ┌──────────┐
 │ 0 EMPTY │               │ 1 CHECK │                                    │2 PRESENCE│◀─┐ target:
 └─────────┘ ◀──────────── └─────────┘                                    └──────────┘──┘ timer = T
      ▲      24 frames (≈ 5.7 s), no confirmed target                         │ timer runs out
      │                                                                       ▼
      │         p7 × 4 frames (≈ 5.7 s) without a target          ┌──────────────┐  target
      └────────────────────────────────────────────────────────── │ 3 COUNTDOWN  │ ────────▶ 2
                                                                   └──────────────┘
```

- **0 → 1**: one frame with a target above 0x72.
- **1 → 2**: a target above 0x74 at a gate nearer than the farthest gate within 24 frames (≈ 5.7 s); otherwise back
  to 0. This filters out single noise spikes.
- **2**: every frame with a target above 0x76 sets the hold timer to `T = p6 × p12 / 10` frames (factory 20 frames,
  meant as ≈ 40 s = the no-presence time p6); every frame without one counts it down. At 0 → state 3.
- **3 → 2**: a still person (averaged energy above 0x78) brings it back to presence. **3 → 0**: `p7 × 4` frames
  (factory 24 ≈ 5.7 s) without a target; the first 8 frames cannot detect anything.

So from the last movement to "nobody" it takes about p6 + 5.7 s (a conclusion from the code; the real frame rate in
state 2 is not measured).

**All four arrays are motion thresholds [S].** Every state removes the static background with MTI before it compares
with a threshold ([section 8.4](#84-mti-and-k)), so nothing that stands completely still is ever detected. The arrays
differ only in how small and how slow a movement they can catch. Names such as "trigger static" / "hold static" for
0x72 and 0x76 would be wrong: calibration computes both from the same maximum `max_A` and only the factor differs
([section 4.1](#41-threshold-formula)), so trigger and hold measure energy the same way.

| Array | State | Processing | What it actually catches | Descriptive name |
| --- | --- | --- | --- | --- |
| 0x72 | 0 empty | 1 chirp, k = 3 | movement that wakes the sensor | trigger move |
| 0x74 | 1 check | 3 chirps averaged (≈ 4.8 dB less noise), k = 3, all 16 gates, no local-maximum condition | the same movement again, more sensitively | confirm move |
| 0x76 | 2 presence | 1 chirp, k = 3 | movement that keeps presence | hold move |
| 0x78 | 3 countdown | 3 chirps, k = 6 (≈ 15 s background), 16-frame average, gates 0–7 only | breathing and small shifts of a still person | hold micro move |

Only state 3 has real "still / micro" behaviour: the background is almost frozen and the 16-frame average lifts
breathing out of the noise. The proposed YAML keys are in [section 9.2](#92-names-for-0x74-and-0x78).

**Delay until presence is reported [S].** The 5.7 s of state 1 (24 frames) is the longest wait for a confirmation,
not a fixed delay: state 1 goes to 2 on the first frame (≈ 0.24 s) above 0x74. While in state 1 the module reports 1,
which the component treats as "no target", so presence appears only in state 2. The delay from a movement to presence
is the sum of:

| Part | Duration |
| --- | --- |
| State 0 measures once per p11 period | up to 2 s (factory 0.5 Hz), up to 1 s with response speed "fast" |
| First frame(s) of state 1 are weaker: the background is reset on entry, so one of the three averaged chirps is 0 | ≈ 0.25–0.5 s |
| Confirmation in state 1 | usually 1–2 frames (≈ 0.25–0.5 s), at most 5.7 s |

For a person walking normally into the room this gives about **0.5–3 s**; 5.7 s or more only for a weak or sporadic
movement. The 5.7 s does appear on the absence side: state 3 adds p7 × 4 frames ≈ 5.7 s after the hold time
(≈ p6 + 5.7 s, factory ≈ 46 s). Not measured; check with report type 2 by logging the times of the 0 → 1 → 2
transitions while someone enters the room.

What the module reports is not the internal state:

| Internal state | Reported state | Meaning for the host | OT2 pin |
| --- | --- | --- | --- |
| 0 | 0 | nobody | low |
| 1 | 1 | nobody (check running) | low |
| 2 or 3 | 2 | presence | high |
| 2 or 3 after a return from 3 | 3 | presence, found again in the countdown | high |

The countdown (state 3) is not visible: the module still reports 2. The ESPHome component treats reported 0 and 1 as
"no target" and 2 and 3 as "target".

How the states relate to calibration: each threshold array belongs to one state, so calibration measures each array
the way that state measures energy (table in [section 1](#1-summary)): `E_A` like states 0 and 2, `E_C` like state 1,
`E_B` like state 3.

## 9. Exposing the four threshold arrays in ESPHome

Status: discussion only (3 Dec 2026); no option is chosen and nothing is implemented. Calibration writes all four
arrays ([section 1](#1-summary)), but the component shows only two of them (E5 in
[section 5.2](#52-esphome-component-dev-2-dc9a86271d)).

### 9.1. Current state [C]

From `number.py` in dev-2 `dc9a86271d`:

- The config has optional keys `gate_0` … `gate_15`. Each gate has optional `trigger_threshold` (0x72) and
  `hold_threshold` (0x76), so there are at most 2 × 16 = 32 threshold `number` entities.
- Only the gates and keys in the YAML create an entity. If no gate is configured, the threshold code is not compiled
  (`USE_LD2410S_THRESHOLDS`, `USE_LD2410S_THRESHOLD_NUMBERS`).
- Every threshold number has `entity_category: config`, range 10–100 dB and step 1. A change is written with
  `control_threshold(entity, value)`.
- `disabled_by_default` is not set, so every configured threshold is visible in Home Assistant at once.

Adding 0x74 and 0x78 the same way gives up to 4 × 16 = 64 entities.

### 9.2. Names for 0x74 and 0x78

The existing keys say what the threshold does (`trigger`, `hold`), not which state uses it. The proposed names
follow the same rule. What each threshold does is described in [section 8.5](#85-detection-states-03).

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

### 9.3. Options for the Home Assistant interface

| Option | In Home Assistant | Good | Bad |
| --- | --- | --- | --- |
| a. One `number` per gate and array (current pattern) | 64 entities at most, only the ones in the YAML | History per gate, works from the dashboard without scripts, no new code pattern | RAM for each entity (not measured), a long entity list; add `disabled_by_default: true` so Home Assistant hides them until the user enables them |
| b. Multiplexed: gate `number` (0–15), array `select`, value `number` | 3 entities; the value is read when the selection changes and written when it is set | Easy to use by hand from the dashboard | In an automation one read needs three service calls and a wait for the UART reply; an equal value gives no state change, so the wait times out; the dashboard and an automation change the same selection and spoil each other's reads; no history per gate; ESPHome entities have no attributes, so (gate, array, value) can only come as text or as a `homeassistant.event`; a table of 16 gates needs a custom card |
| c. API actions with a response (`api: actions:` with `api.respond`, `esphome/components/api/__init__.py:180`) | Services such as `read_thresholds(table)` returning all 16 values and `write_threshold(table, gate, value)` | One call returns the whole answer in `response_variable`; no waiting for a state change, no races, no entities | Nothing visible in the dashboard without a script or a card; the action must wait for the UART reply before `api.respond` (open question 8 in [section 7](#7-open-questions-and-checks-on-a-device)) |

Reading a whole array fits the protocol: 0x73, 0x75, 0x77 and 0x79 return all 16 gates in one reply, so choosing a
gate for a read (option b) is artificial.

Example call for option c in a Home Assistant script:

```yaml
- action: esphome.radar_read_thresholds
  data: {table: 0x72}
  response_variable: r      # r.gates = [100, 100, 97, ...]
```
