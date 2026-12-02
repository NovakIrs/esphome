# ld2410s — improvement plan (v3–v7 and dev-2)

Plan for continuing work on the `esphome/components/ld2410s` component after the merge of PR #10452 (base) and #8486 (Part 2).
Based on upstream `esphome/esphome` `dev`, commit `db3a47784` (29 Nov 2026), the original v2 (`f12579615`),
the manufacturer's documentation ([analysis.md](analysis.md), [firmware/doc/md/](firmware/doc/md/)) and the current contribution rules
([§8](#8-esphome-contribution-rules)).

Contents:

- [0. Status (30 Nov 2026)](#0-status-30-nov-2026)
- [1. Goal and branches](#1-goal-and-branches)
- [2. Order of work](#2-order-of-work)
- [3. Shared code](#3-shared-code)
- [4. Feature branches](#4-feature-branches)
- [5. dev-2 and the final PR](#5-dev-2-and-the-final-pr)
- [6. Tests](#6-tests)
- [7. Documentation for esphome.io](#7-documentation-for-esphomeio)
- [8. ESPHome contribution rules](#8-esphome-contribution-rules)
- [9. Decisions to confirm](#9-decisions-to-confirm)
- [10. Out of scope](#10-out-of-scope)

## 0. Status (30 Nov 2026)

| Branch | Status |
| --- | --- |
| `ld2410s-v3-fw-check` | pushed; unit 28, integration 3, build 4/4; OTA test passed |
| `ld2410s-v4-factory-reset` | generated from dev-2; unit 31, build 4/4; OTA test on dev-2 passed |
| `ld2410s-v5-auto-calibration` | generated from dev-2; unit 29, build 4/4; OTA test on dev-2 passed (with a 5 s wait) |
| `ld2410s-v6-standard-mode` | generated from dev-2; unit 29, build 4/4; OTA test on dev-2 passed |
| `ld2410s-v7-manual-calibration` | generated from dev-2; unit 30, build 4/4; OTA test on dev-2 passed |
| `ld2410s-dev-2` | all features; unit 34, integration 3, build 4/4 |

**How the branches are made:** each feature in dev-2 is under its own define (`USE_LD2410S_THRESHOLDS`,
`…_THRESHOLD_NUMBERS`, `…_FACTORY_RESET`, `…_CALIBRATION`, `…_STANDARD_OUTPUT`). Branches v4–v7 are produced from dev-2
with the `unifdef` tool (C++ and the C++ test), together with a script that reduces the Python platforms, `defines.h`, the test stub and `common.yaml`
to that feature; the shared code (the `pending_` work queue, skipping commands for older firmware) is therefore
byte-for-byte the same in all branches. The script has been checked: for all four features it gives exactly dev-2. History
of dev-2: v3, then one commit each for v4, v6, v7 and v5 (v5 last because it also carries re-reading the thresholds after calibration).

Size without tests (added − deleted compared to upstream `dev`, including v3): v3 22, v4 262, v5 303, v6 196, v7 297,
dev-2 742 — all below the limit of 1000.

## 1. Goal and branches

When merging Part 2, bdraco wrote (PR #8486, 12 Oct 2026): "The gate thresholds, calibration, energy values and
the minimal-output switch are left for Part 3." This plan splits that into five PRs: the first (v3) adds the firmware check, and the other four add features;
one integration branch goes with them.

| Branch | Content | PR |
| --- | --- | --- |
| `ld2410s-doc` | manufacturer documentation (.md), analysis, this plan, tracking files | no, fork only |
| `ld2410s-v3-fw-check` | the firmware version is always read, a warning for firmware older than 1.1.1, `firmware_supported_()` for v4, v5 and v7; fixed minimums of `max_distance` (1 gate) and `no_delay` (10 s) | yes, first |
| `ld2410s-v4-factory-reset` | factory reset button (writes the default parameters and thresholds) | yes |
| `ld2410s-v5-auto-calibration` | automatic calibration button, progress sensor, "running" binary sensor | yes |
| `ld2410s-v6-standard-mode` | standard output mode switch, text sensor with per-gate energy (maximums) | yes |
| `ld2410s-v7-manual-calibration` | per-gate thresholds (trigger and hold, gates 0–15) as `number` entities | yes |
| `ld2410s-dev-2` | v3 + v4 + v5 + v6 + v7 + re-reading thresholds after calibration | final PR |

All branches start from `upstream/dev`. All new sensors, buttons, switches and numbers are optional: the hub without them must
compile and work as it does today (check: the existing `common-bare.yaml`).

## 2. Order of work

1. **`ld2410s-doc`** (done in this session, waiting for push): documentation, analysis, plan.
2. **`ld2410s-dev-2` first**, from `upstream/dev`. The commits are arranged so they can be moved with `cherry-pick`:
   1. `[ld2410s] Add pending work requests and command sequences` (shared code, [§3.1](#31-work-requests-and-sequences))
   0. v3 commit `[ld2410s] Always read the firmware version and fix the parameter ranges` (already done on
      branch `ld2410s-v3-fw-check`, [§4.1](#41-v3--firmware-check-ld2410s-v3-fw-check))
   2. `[ld2410s] Add gate threshold tables` (shared code for v4 and v7, [§3.2](#32-threshold-tables))
   3. one commit per feature: v4, v5, v6, v7
   4. `[ld2410s] Re-read gate thresholds after auto calibration` (link between v5 + v7)
3. Hardware test of the whole dev-2 branch ([§6.4](#64-hardware)).
4. **Splitting out v3–v7**: each branch from `upstream/dev`, then `git cherry-pick` of the needed commits from dev-2:

   | Branch | Commits from dev-2 |
   | --- | --- |
   | v3 | already exists (`ld2410s-v3-fw-check`) |
   | v4 | v3, 2.1, 2.2 (only the write part), v4 |
   | v5 | v3, 2.1, v5 |
   | v6 | 2.1, v6 |
   | v7 | v3, 2.1, 2.2, v7 |

   v4, v5 and v7 depend on v3 (firmware check), so they carry it until v3 is merged; the PR description says
   "depends on #<v3>". v6 does not depend on v3.
   The shared commits are byte-for-byte the same in all branches, so after the first PR is merged, for the others they become
   "already exists" when `dev` is merged in. If v4 needs only part of 2.2, that commit is split in two in dev-2 (write / read)
   so the cherry-pick stays clean.
5. For each branch: build, tests, size check (`git diff --numstat upstream/dev -- esphome/` without `tests/`
   must be below 1000 lines), then PR (draft until the tests pass).
6. After v3–v7 are merged: `ld2410s-dev-2` is updated by merging `upstream/dev` (no force-push), only commit 2.4 remains,
   and it becomes the final PR ([§5](#5-dev-2-and-the-final-pr)).

Commit messages follow the repo rules: title `[ld2410s] …` in English, no `Co-Authored-By` (rule 13 in
[tracking/esphome-claude.md](tracking/esphome-claude.md)).

## 3. Shared code

Features that overlap have the same code in all branches. The starting point is the existing pattern in `ld2410s.cpp`
(`parameters_known_` / `parameters_dirty_`, PROGMEM sequences, `start_sequence_` / `run_sequence_`), with no new
mechanism for a command queue.

### 3.1. Work requests and sequences

- `parameters_dirty_` is generalized into a request bit mask `uint8_t pending_`, one bit per kind of work:
  `PENDING_PARAMETERS`, `PENDING_THRESHOLDS`, `PENDING_CALIBRATION`, `PENDING_OUTPUT_MODE`. Each PR adds only its own
  bit; the enum is `enum class Pending : uint8_t`.
- Each kind of work has its own PROGMEM sequence, like the existing `WRITE_SEQUENCE`:

  | Work | Sequence |
  | --- | --- |
  | parameters (exists) | `FF 70 FE` |
  | thresholds (v4, v7) | `FF 72 76 FE` |
  | calibration (v5) | `FF 09 FE` |
  | output mode (v6) | `FF 7A FE` |
  | factory reset (v4) | `FF 70 72 76 FE` |

- `loop()`: when no sequence is active, init is finished and `pending_ != 0`, it takes the lowest set bit
  (`__builtin_ctz`, pattern from `dfrobot_sen0609`), clears it and starts the sequence. The pause after the last ACK stays
  as today (`in_gap`).
- `restart_init_()` clears all requests, as it clears `parameters_dirty_` today.
- A refused write (ACK ≠ 0) for `0x70`, `0x72` and `0x76` leads to the same thing it does today for `0x70`: leaving config mode and
  reading again.
- `send_command_()` gets one `case` for each new command. `CMD_FRAME_MAX_SIZE` grows to the largest frame (writing 16 thresholds:
  4 + 2 + 2 + 16 × 6 + 4 = 108 bytes).

### 3.2. Threshold tables

Firmware 1.1.1 has two tables: trigger (`0x72` write / `0x73` read) and hold (`0x76` / `0x77`), 16 gates each
([analysis §6](analysis.md#6-per-gate-thresholds)). The third (SNR) table from v2 is not carried over
([analysis §2](analysis.md#2-two-protocol-versions)).

- Storage: `uint8_t thresholds_[THRESHOLD_TABLE_COUNT][GATE_COUNT]` in dB (32-bit on the wire; the type depends on the unit
  on the wire, [analysis §6](analysis.md#6-per-gate-thresholds)),
  `bool thresholds_known_`. Define `USE_LD2410S_THRESHOLDS`, set by the v4 button and the v7 numbers, added to
  `esphome/core/defines.h` like the existing two.
- Write: `put_le16(gate)` + `put_le32(value)` for 16 gates; read: 16 keys in the request, response 4 B status +
  16 × 4 B. Value check on read as in `handle_parameters_()`: a value larger than a byte → the table stays
  unknown, writing is not allowed.
- A descriptive PROGMEM table `{read_cmd, write_cmd}` per table, so that reading, writing and publishing go through one loop.

## 4. Feature branches

### 4.1. v3 — firmware check (`ld2410s-v3-fw-check`)

Status 29 Nov 2026: implemented in the worktree `../esphome-ld2410s-v3-fw-check` (from upstream `dev` `6d7f2ab92`),
not committed. Tests pass: `script/cpp_unit_test.py ld2410s` (28) and
`tests/integration/test_uart_mock_ld2410s.py` (3).

- **The version is always read:** `VERSION_READ_CMD` is in `INIT_SEQUENCE` regardless of the version text sensor; the values
  are kept in `uint16_t firmware_[3]`. `USE_LD2410S_VERSION` now enables only the text sensor.
- **Check:** `firmware_supported_()` is true for firmware 1.1.1 or newer (`MIN_FIRMWARE` in PROGMEM). For older
  firmware, init finishes normally, with the warning "Firmware older than 1.1.1, only presence, distance and the common
  parameters are supported". v4 (factory reset), v5 (automatic calibration) and v7 (manual calibration) use
  `firmware_supported_()` and refuse to work on older firmware, with a warning.
- **Fixed ranges** ([analysis §7](analysis.md#7-differences-between-the-current-dev-code-and-the-documentation)):
  `max_distance` from 0.7 m (1 gate) instead of 0, `no_delay` from 10 s instead of 1 s.
- **Tests:** the link-lost fixture now reports firmware 1.1.0 and the test checks the warning; the main test (firmware 1.2.3)
  checks that there is no warning.
- No other bugs were found in the current dev code.

### 4.2. v4 — factory reset (`ld2410s-v4-factory-reset`)

- **YAML:** `button: - platform: ld2410s` with `factory_reset:`. Schema `button.factory_reset_button_schema(button.ApplyButton)`,
  `apply="factory_reset()"` (pattern from `ld2412/button.py`).
- **Behavior:** the module has no reset command ([analysis §4](analysis.md#4-factory-reset)). `factory_reset()` writes
  the default values into `parameters_` and `thresholds_` (PROGMEM tables), sets both requests and starts
  the sequence `FF 70 72 76 FE`. It then publishes the new values to the existing `number`/`select` entities.
- **Default values** from Operation Guide §2.3.1 ([analysis §4](analysis.md#4-factory-reset)): parameters
  0 / 12 gates (8.4 m) / 40 s / 4.0 Hz / 0.5 Hz / Normal; thresholds trigger 48, 42, 36, 34, 32, 31… and hold 45, 42,
  33, 32, 28… (same as in v2). The parameters from v2 (16 gates, 10 s, 8/8 Hz) are not factory values and are not used.
- Works only if `firmware_supported_()` (v3); otherwise a warning and nothing is sent.
- **Blocker:** the unit of the thresholds on the wire (dB or linear, [analysis §8](analysis.md#8-results-on-hardware-2930-nov-2026)).
  Until it is checked on hardware, v4 is not opened as a PR.
- **Output mode** is not touched (it is not a module parameter).
- The reset works even if the module has not yet reported its values, because it writes everything.

### 4.3. v5 — automatic calibration (`ld2410s-v5-auto-calibration`)

- **YAML:**

  ```yaml
  button:
    - platform: ld2410s
      auto_calibration:
        name: Auto calibration
        trigger_factor: 2     # optional, default 2
        hold_factor: 1        # optional, default 1
        scan_time: 120s       # optional, default 120 s
  sensor:
    - platform: ld2410s
      calibration_progress:
        name: Calibration progress
  binary_sensor:
    - platform: ld2410s
      calibration_running:
        name: Calibration running
  ```

  The options are part of the button schema (user's answer: optional YAML keys with default values). Validation:
  factors `cv.int_range(min=1, max=65535)`, time `cv.positive_time_period_seconds` up to 65535 s; the exact ranges are not
  documented ([analysis §8](analysis.md#8-results-on-hardware-2930-nov-2026)).
- The button works only if `firmware_supported_()` (v3); otherwise a warning and nothing is sent.
- **Behavior:** sequence `FF 09 FE`, the command frame carries three `uint16`. The output mode is not changed: progress frames
  also arrive in minimal mode ([analysis §3](analysis.md#3-calibration-in-minimal-output-mode)).
- **Receiving:** `handle_data_frame_()` gets a branch for type `0x03`: progress (LE `uint16`, 0–100) goes into
  `SensorWithDedup<uint8_t>`; the first frame sets `calibration_running` to true, the value 100 to false.
- **Safeguards:**
  - while calibration is running, other requests (`pending_`) wait for it to finish;
  - if progress stops arriving (scan_time + margin, e.g. 30 s), calibration is declared finished with a
    warning;
  - a new button press while calibration is running is ignored.
- On `0x0009` the module sends the usual ACK `09 01 00 00`, and during calibration it sends no short frames, only
  progress frames about every 260 ms ([analysis §3](analysis.md#3-calibration-in-minimal-output-mode)). The progress
  frame must therefore refresh `last_frame_at_`, so that link monitoring (5 s) does not start a new init in the middle of calibration.

### 4.4. v6 — standard output mode (`ld2410s-v6-standard-mode`)

- **YAML:**

  ```yaml
  switch:
    - platform: ld2410s
      standard_output:
        name: Standard output
  text_sensor:
    - platform: ld2410s
      energy_values:
        name: Energy values
  ```

- **Switch:** `switch.switch_schema(switch.ApplySwitch, …)` with `restore_mode` (default "always off",
  as today: minimal mode). The init sequence sends `0x7A` with the value the switch asks for; changing the switch sets
  `PENDING_OUTPUT_MODE`.
- **Energy (user's answer: as in v2, a text sensor with maximums):** standard frame type `0x01`, 16 × `uint32`
  after 2 reserved bytes. Conversion to dB `10·log10(v)` (since 2 Dec 2026 `20·log10(v/100 + 0.001)`, the threshold scale in the firmware), maximum per gate since the standard mode was turned on,
  published as the text "g0,g1,…,g15" only when a maximum changes. The text buffer is on the stack (`snprintf`), no
  heap. In minimal mode the sensor is "unknown" (Merikei's request).
- **Length check:** a frame is processed only if it has the full 70 bytes of data (fix for a bug in v2, which checked
  ≥ 7).
- Presence and distance from the standard frame are published as today.

### 4.5. v7 — manual calibration (`ld2410s-v7-manual-calibration`)

- **YAML** (pattern from `ld2412/number.py`):

  ```yaml
  number:
    - platform: ld2410s
      gate_0:
        trigger_threshold:
          name: Gate 0 trigger threshold
        hold_threshold:
          name: Gate 0 hold threshold
      # gate_1 … gate_15, each optional
  ```

- **Python:** a `for x in range(16)` loop with `numbers.create(..., partial(hub.set_threshold_number, table, x),
  apply="control_threshold(entity, value)")`, unit dB, `entity_category: config`.
- **C++:** `std::array<number::Number *, GATE_COUNT>` per table; `control_threshold()` finds the table and the gate by
  pointer, writes the value into `thresholds_`, sets `PENDING_THRESHOLDS`. The write covers the whole table (both tables in
  one config session), so gates that are not in the YAML keep the value read from the module.
- **Init:** `0x73` and `0x77` are added to `INIT_SEQUENCE` under `USE_LD2410S_THRESHOLDS`; they are read and written only if
  `firmware_supported_()` (v3), because older firmware has different threshold commands.
- **Number range:** 10–95 dB, step 1 (the manufacturer's tool shows "10~95 dB"); check on hardware.
- **Blocker:** the unit of the thresholds on the wire. If it is linear (Guide §3.5.4), the numbers are in dB, and the wire gets
  `10^(dB/10)` (the value no longer fits in a byte, storage becomes `uint32_t`). Decision after reading `0x73` from the module
  ([analysis §8](analysis.md#8-results-on-hardware-2930-nov-2026)).
- No "selected gate" from v2: each gate is a separate entity, all values are visible at once.

## 5. dev-2 and the final PR

- dev-2 = v4 + v5 + v6 + v7 + the commit "Re-read gate thresholds after auto calibration": when progress reaches 100,
  a request to read the thresholds is set (`FF 73 77 FE`) and the new values are published by the v7 numbers.
- Until v3–v7 are merged, dev-2 is used for integration and hardware tests; it is not opened as a PR.
- When all are merged: merge `upstream/dev` into dev-2, the difference from `dev` is only the last commit; a small
  PR `[ld2410s] Re-read gate thresholds after auto calibration` is opened.
- If the review of one of v3–v7 asks for a change, the same change also goes into dev-2 (same commit, cherry-pick in the opposite direction), so
  the code stays the same.

## 6. Tests

### 6.1. YAML build tests

- `tests/components/ld2410s/common.yaml` gets the entities of each feature (in each branch only its own).
- `common-bare.yaml` stays without ld2410s entities except `has_target`, with `template` entities of the new platforms
  (`button`, `switch`, `sensor`) to check that other components' entities do not pull in the code of ld2410s features.
- Platforms as today: esp32-idf, esp8266-ard, rp2040-ard, test-bare esp8266-ard. No existing test file is
  deleted (rule 12 in [tracking/esphome-claude.md](tracking/esphome-claude.md)).
- `script/test_build_components -e compile -c ld2410s`.

### 6.2. C++ unit tests (gtest)

Following the pattern of `ld2410s_parameter_write.cpp`, `script/cpp_unit_test.py ld2410s`:

- v3: (done) warning for firmware 1.1.0 in the integration test, no warning for 1.2.3;
- v4: command order `FF 70 72 76 FE` and frame contents with the default values;
- v5: frame `09` with three values; progress frames 0 → 50 → 100 change the sensor and the binary sensor; timeout without progress;
- v6: `7A` carries standard/minimal mode according to the switch; parsing of the 70-byte frame, rejecting a shorter one;
- v7: init reads `73` and `77`; changing one number writes the whole table with the other values that were read; a value
  larger than a byte prevents writing.

### 6.3. Integration tests (uart_mock)

Extending `tests/integration/test_uart_mock_ld2410s.py` and the fixture: one scenario per feature
(module responses from the examples in protocol V1.00).

### 6.4. Hardware

Skill `hardware-test`: ESP32 + LD2410S with firmware 1.1.1; check the open questions from
[analysis §8](analysis.md#8-results-on-hardware-2930-nov-2026). The result is posted as a comment on the PR,
marking only the boards that were really tested.

Flash `esp32-829d5c` over OTA; after flashing over USB the radar does not respond until the board is powered off and
on again ([hardware.md](hardware.md)). The module has firmware 1.1.1.

### 6.5. Before every PR

`prek run --all-files`, `script/clang-tidy --changed --all-headers`, `pytest tests/unit_tests`, build and tests from
§6.1–6.3. If something cannot be run locally, this is stated in the PR.

## 7. Documentation for esphome.io

A PR marked as a new feature without a link to an esphome.io PR gets `needs-docs`, which blocks the merge. For each of
v3–v7 a separate docs PR on the `next` branch of the `esphome/esphome.io` repo, the ld2410s page plus the component index.

## 8. ESPHome contribution rules

Summary of the current rules (developers.esphome.io, `AGENTS.md`, workflows in `esphome/esphome`, 29 Nov 2026):

- **Skills in the repo** (`.agents/skills/`, also available as `.claude/skills/`): for this work `component-codegen`,
  `config-validation`, `component-tests` (uart_mock integration tests), `embedded-memory`, `hardware-test`,
  `silent-failure-review`, `code-review`, `pr-workflow`. Load the matching one before working.

- **Size:** the bot adds `too-big` if (added − deleted) outside `tests/` is over 1000 lines; such a PR is not
  reviewed. Small PRs are recommended, one platform per PR.
- **Title:** `[ld2410s] …`; the PR template is filled in completely, with an example `config.yaml` and a link to the docs PR.
- **Dependent PRs** are allowed with links to each other and the order in the description; here v3–v7 are intentionally independent.
- **No force-push** after the review has started; update by merging `dev`.
- **Code:** `SUB_*` macros, `PUBLISH_STATE`, `Apply*` entities, `App.get_loop_component_start_time()`, no `delay()`
  over 10 ms, no heap allocation after `setup()`, `final` classes, members ordered without padding, `enum class : uint8_t`,
  a sequence step stays pending until a valid response arrives.
- **Python:** walrus, `CONF_` constants in the component, `DOMAIN` in every `__init__.py`, no reading of other components' configuration.
- **Tests:** a new feature without changes in `tests/` gets `needs-tests`.

## 9. Decisions to confirm

1. Key names: `factory_reset`, `auto_calibration` (+ `trigger_factor`, `hold_factor`, `scan_time`),
   `calibration_progress`, `calibration_running`, `standard_output`, `energy_values`,
   `gate_N.trigger_threshold` / `hold_threshold`. v2 used `has_calibration_running`, `minimal_output`
   (on = minimal mode), `threshold_trigger` and similar.
2. Unit of the thresholds on the wire (dB or linear) — check on hardware before v4 and v7.
3. Support only for firmware 1.1.1 (two threshold tables); older firmware gets a warning in the log and in the documentation.
4. Threshold range in v7 (proposal 10–95 dB).

## 10. Out of scope

- An action to write the whole threshold table from an automation (pattern `dfrobot_sen0395`), if needed.
- Support for firmware 1.0.1/1.1.0 (SNR tables).
