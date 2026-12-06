# Per-gate energy limits (v8-limits)

Branch `ld2410s-v8-limits`, define `USE_LD2410S_ENERGY_LIMITS`. It works only together with the standard output (v6), so the branch was
made on top of `ld2410s-v6-standard-mode`.

Contents:

- [1. Goal](#1-goal)
- [2. Logic](#2-logic)
- [3. How to read the result](#3-how-to-read-the-result)
- [4. Decisions the request did not specify](#4-decisions-the-request-did-not-specify)
- [5. YAML and entities](#5-yaml-and-entities)
- [6. Implementation](#6-implementation)
- [7. Dashboard](#7-dashboard)
- [8. Tests](#8-tests)

## 1. Goal

The energy sensor from v6 shows the highest value of a gate in the last second. This shows the current level, but not the
range in which the energy moves over a longer time, and one short spike (measurement on 1 Dec 2026: ~50.7 dB on all 16 gates
at once) hides it completely. To choose the trigger and hold thresholds you need a band: the level below which the energy does not drop even when the
space is quiet, and the level the energy holds when a target is present. The limits are collected while the standard output is on,
preferably for hours, and the thresholds are then chosen within them.

## 2. Logic

For each gate `g` the component keeps the last 10 **valid** energy values (in dB, from standard frames) and
two limits:

| Limit | Initial value | Rule after each frame |
| --- | --- | --- |
| `energy_min[g]` | highest possible (255) | `max(last 10)`; if it is less than `energy_min[g]`, it becomes the new `energy_min[g]` |
| `energy_max[g]` | lowest possible (0) | `min(last 10)`; if it is greater than `energy_max[g]`, it becomes the new `energy_max[g]` |

The first 9 valid values after the standard output is turned on only fill the history; the limits are calculated from the 10th,
when the history is full. After that, each new valid value moves the gate's window by one place.

**Raw energy 0 is not valid** (added 1 Dec 2026; until 2 Dec 2026 the exception applied to 0 dB, i.e. raw 0 or 1
on the old scale): it is not written into that gate's history,
so it affects neither `energy_min` nor `energy_max`. That is why each gate has its own history: a frame in which one gate is 0
moves the windows of the other gates, but not its own. Only skipping zeros inside a shared window of 10 frames
would not be enough: one spike surrounded by zeros (gate 0 on the test device: mostly 0, sometimes 59 dB) would then be
the only value in the window and would raise `energy_max` as if it were a held level.

Meaning:

- `max(last 10)` is the energy peak in a window of 10 frames. Its lowest value during the measurement,
  `energy_min`, is the **quietest window**: the energy peak when nothing was happening.
- `min(last 10)` is the level the energy **held** for all 10 frames. Its highest value during the measurement,
  `energy_max`, is the strongest held level, for example from a person standing or sitting in the gate.
- A short spike (one or a few frames) raises the window's `max`, but not the window's `min`, so it does not change `energy_max`;
  `energy_min` does not take it anyway, because it picks the lowest peak. That is why the limits resist the spikes that spoil the v6
  maximum.

Example for one gate (values in dB, window of 10):

| Period | Energy | Window `max` | Window `min` | `energy_min` | `energy_max` |
| --- | --- | --- | --- | --- | --- |
| empty room | 28–33 | 33 | 28 | 33 | 28 |
| one-frame spike | 28–33, once 51 | 51 | 28 | 33 | 28 |
| person sitting in the gate | 44–50 | 50 | 44 | 33 | 44 |
| empty, quieter | 27–31 | 31 | 27 | **31** | 44 |

Band after the measurement: 31–44 dB.

## 3. How to read the result

- **`energy_min` < `energy_max`**: a band exists. The trigger threshold should be above `energy_min` (otherwise the empty
  space triggers) and below `energy_max` (otherwise a present person does not trigger); the same for the hold threshold, usually lower than the trigger.
- **`energy_min` ≥ `energy_max`**: during the measurement there was no held target in the gate stronger than the noise, so no band exists.
  This is expected for gates where nobody stayed; for them the limits say something only about the noise.
- `energy_min` is the quietest moment, not the worst noise. If the empty space has occasional stronger interference, a threshold exactly at
  `energy_min` + 1 dB can trigger; that is why the threshold is chosen with a margin. How long the module needs the energy to be above the
  threshold before it reports presence (one frame, several frames, averaging) is still not known
  ([analysis.md §9](analysis.md#9-open-questions)).
- Gates outside `min_distance`/`max_distance` are calculated the same way, but the module does not use them for presence.
- First measurement on the device (1 Dec 2026, ~1 min): gates 1–8 `energy_max` 35–39, `energy_min` 31–34 dB (a band
  exists); distant gates `energy_max` < `energy_min`. Gate 0: the module often sends 0, so without the exception for 0
  `energy_min` was 0 and `energy_max` `unknown`; with the exception, gate 0 gets limits only after it collects 10 valid values.

> **dB scale (2 Dec 2026):** the component now calculates dB the way the firmware does when it compares energy with the thresholds,
> `20·log10(v/100 + 0.001)` ([firmware analysis §14](firmware/LD2410S-firmware-analysis.md)). Measurements in this file until
> 2 Dec 2026 are on the old scale `10·log10(v)`; conversion: new ≈ 2 · old − 40 (e.g. 30 → 20, 35 → 30, 50 → 60).

## 4. Decisions the request did not specify

| Question | Decision | Reason |
| --- | --- | --- |
| When a new measurement starts | each time the standard output is turned on (and after a restart); turning it off sets the sensors to `unknown`, as with the energy from v6 | the switch is the only natural "start"; without standard frames there is no data |
| Resolution | whole dB on the threshold scale (`20·log10(v/100 + 0.001)`, like the firmware; rounded, values ≤ 0 dB as 0; until 2 Dec 2026 `10·log10(v)`), stored as `uint8_t` | thresholds are whole dB; 16 × 10 values fit in 160 bytes instead of 640 with raw `uint32_t` |
| Highest/lowest possible value | 255 / 0 | `20·log10((2³² − 1)/100)` ≈ 153 dB, so 255 cannot be measured; raw 0 is not written |
| When it is published | only when a limit changes | limits change rarely; no state for every frame |
| What is shown before the gate's 10th valid value | `unknown` | the limit is not calculated yet |
| Calibration progress frames (type `0x03`) | do not go into the history | they are not energy |
| Window length | 10 frames; for minimal frames ~4 per second was measured, for standard frames it was not measured separately (estimate ~2.5 s) | the request asks for a number of frames, not a time |

## 5. YAML and entities

```yaml
sensor:
  - platform: ld2410s
    gate_0:
      energy:
        name: Gate 0 Energy
      energy_min:
        name: Gate 0 Energy Min
      energy_max:
        name: Gate 0 Energy Max
```

All three keys are optional and independent; each gate can have any subset. `energy_min`/`energy_max` also enable
`USE_LD2410S_STANDARD_OUTPUT`, because without standard frames there is no data. Unit dB, whole number, category
`diagnostic`. On the test device the IDs are `sensor.829d5c_ld2410s_gate_N_energy_min/_max`.

## 6. Implementation

- `sensor.py`: the table `_GATE_SENSORS` (key, setter on the hub, define) replaces the single `energy` key from v6,
  so v8 adds only two table rows and constants. The same sensor schema for all three keys.
- `ld2410s.h`: `set_energy_min_sensor()` / `set_energy_max_sensor()`, arrays of pointers to sensors,
  `uint8_t energy_history_[16][10]`, `energy_limit_min_[16]`, `energy_limit_max_[16]`, position and number of values
  in the history for each gate. RAM: 160 + 32 + 32 bytes of data + 128 bytes of pointers.
- `ld2410s.cpp`: `handle_energy_()` (v6) calls `add_energy_(gate, db)` for each gate for every raw value other than 0; `add_energy_()` writes
  the value into the gate's history, after it is filled calculates the window's `max`/`min` and publishes the limit that changed.
  `set_standard_output(true)` resets the history and the limits, `set_standard_output(false)` sets the sensors to NAN.
- Generating branches: `split.py` gets `v8` (`USE_LD2410S_ENERGY_LIMITS`); branch v8 = `split.py … v6,v8` on top of the v6
  commit, dev-2 history v3 → v4 → v6 → v7 → v5 → v8.
- Because of the table in `sensor.py` the v6 commit also changes (same code, different form), so v6, v7, v5 and dev-2 get new
  commits (force-push with approval).

## 7. Dashboard

In the "Gates" section of the "DS ESP32 LD2410S" view, below the energy row, two new rows with the same display condition
(standard output on): the upper "Energy max" (`energy_max`, the strongest held level) and the lower "Energy min"
(`energy_min`, the quietest peak). `ha-dashboard-gates.py` creates them together with the rest of the table.

Since 5 Dec 2026 the table rows are: gate distance; trigger, confirm, hold and still thresholds (absolute dB, +1/−1,
still only gates 0–7); energy of every frame (`energy_frame`); change from the frame before (`energy_delta`); highest
of the last second (`energy`); max; min. Above the table: detection state (text), target gate and wake-up range
extension.

## 8. Tests

C++ unit test: the first 9 frames give no limits, the 10th does; a one-frame spike does not change `energy_max`; a held higher
level raises `energy_max`; a quieter window lowers `energy_min`; turning off gives NAN, turning on again starts
from the beginning. Plus a build test (`common.yaml` with `energy_min`/`energy_max` for gate 0) and a test on the device.
