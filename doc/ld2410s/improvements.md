# ld2410s — what to improve in the ESPHome component after the analysis of firmware 1.1.1

Status: 6 Dec 2026. The findings were made on branch `ld2410s-dev-2`, commit `dc9a86271d`. Everything that a version
of [ld2410s-plan.md](ld2410s-plan.md) takes was moved there, with its details; this file keeps the labels with the
version that takes each one ([§1](#1-where-each-item-went)), and what no version takes yet ([§2](#2-not-planned-yet)).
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

K1–K7, R1–R6 and F1–F8 in [§1](#1-where-each-item-went) are this file's own labels.

Reliability labels:

- **device** — checked on the module;
- **firmware** — static analysis of the firmware binary, not checked on the module;
- **code** — read in the component's code (paths are relative to `esphome/components/ld2410s/` in dev-2).

Contents:

- [0. Module parameters](#0-module-parameters)
- [1. Where each item went](#1-where-each-item-went)
- [2. Not planned yet](#2-not-planned-yet)
- [3. What not to use](#3-what-not-to-use)

## 0. Module parameters

Names, meaning, factory values and valid ranges: [ld2410s.md §2.6](ld2410s.md#26-configuration-parameters). This
document names the parameters as there; the old labels `p0`–`p13` (word `N` in `0x70`/`0x71`) still appear in older
notes and in the tracking files.

| Label | Word | Name (ld2410s.md) | In the component (version of the plan) |
| --- | --- | --- | --- |
| p0 | 0x00 | state lock | test actions `lock_state` / `unlock_state` (v9); locked states in reports are read as 0–3 (v6) |
| p1 | 0x01 | wake-up range extension | `wake_up_range_extension` (v7) |
| p2 | 0x02 | status reporting frequency | `status_reporting_frequency` (v2, checks v3) |
| p3 | 0x03 | trigger calibration factor | `trigger_factor` (through `0x09`, v5) |
| p4 | 0x04 | confirm calibration factor | `confirm_factor` (v8) |
| p5 | 0x05 | farthest gate | `max_distance` (v1/v2, order and checks v3) |
| p6 | 0x06 | no-presence time | `no_delay` (v2, range v3) |
| p7 | 0x07 | absence check length | `absence_check_time` (v8) |
| p8 | 0x08 | hold calibration factor | `hold_factor` (through `0x09`, v5) |
| p9 | 0x09 | still calibration factor | `still_factor` (v8) |
| p10 | 0x0A | nearest gate | `min_distance` (v1/v2, order and checks v3) |
| p11 | 0x0B | response speed | `response_speed` (v2) |
| p12 | 0x0C | distance reporting frequency | `distance_reporting_frequency` (v2, checks v3) |
| p13 | 0x0D | calibration scan time | `number: scan_time` (sent with `0x09`, v5) |

All 13 stored parameters (all but the state lock) are written by the factory reset (v4).

## 1. Where each item went

The details of each item are in the version section of [ld2410s-plan.md](ld2410s-plan.md) (v3 §7.1, v4 §7.2, v5 §7.3,
v6 §7.4, v7 §7.5, v8 §7.6, v9 §7.7).

| Label | Item | Version |
| --- | --- | --- |
| K1 | standard output lost after calibration | v5 (whole init after calibration), v6 (output mode set again after a module restart) |
| K2 | nearest gate before farthest gate, min < max check, read back | v3 |
| K3 | ratio of the two reporting frequencies | v3 (check and docs) |
| K4 | repeated reports in state 2 | v6 (a repeated frame is not a new reading) |
| K5 | short "no presence" after every configuration session | v3 (masked for the component's own sessions) |
| K6 | threshold writes wear the flash | v7 (only changed gates of changed sets, merged over ~1 s) |
| K7 | energy sensor of a gate that only gives 0 | v6 (`unknown` after 3 zero frames, D17) |
| R1 | locked-up module, no watchdog | v3: error after 4 failed inits; power switch: plan §9.1 (later, D20) |
| R2 | error text on the UART | v3 (logged once) |
| R3 | wake-up acknowledgement of `0xFF` | v3 (resend, test) |
| R3a | first session after a module restart drops out | v3 (resend on the wake-up acknowledgement), v5 (after calibration) |
| R4 | configuration mode times out after 3 s | v3 (`0xFE` and a new init after two timeouts) |
| R5 | longest burst 108 B | v4 (comment on the frame size) |
| R6 | unexpected module restart | v6 |
| F1 | confirm and still thresholds | v7 |
| F2 | confirm and still calibration factors | v8 (not in v5) |
| F3 | absence check length | v8 |
| F4 | wake-up range extension | v7 |
| F5 | engineering report (type 2) | v9 |
| F6 | target gate from the standard report | v6 (`target_gate`) |
| F7 | serial number | v8 |
| — | state lock as a test action | v9 |
| F8 | factory reset of all 13 parameters | v4 |
| §6 (old) | user documentation points | the "Docs" items of v3 (no-presence time, mounting), v5 (calibration), v6 (energy scale, gate stuck at 0), v7 (thresholds, flash wear) |
| §8 (old) | device checks | the device tests of v3 (range order), v5 (calibration end, OTA during a scan), v6 (energy after a calibration), v7 (thresholds); K3 (distance frequency above status) is no longer needed, since v3 refuses that setting |

## 2. Not planned yet

What the analysis proposed and neither a version nor [ld2410s-plan.md §9](ld2410s-plan.md#9-for-later-consideration) (for later
consideration) takes.

| # | Item | What the user would get | Size and risk |
| --- | --- | --- | --- |
| — | Module firmware update from ESPHome (IAP `0x60`–`0x65`) | update without Hi-Link's Windows tool | large and risky: the bootloader is not read (O1), a failed update leaves a module that only the vendor's tool can save |

## 3. What not to use

- `0x01`, `0x02`, `0x12` (SPI access to the radar chip): `0x02` writes its result to the stack (D6); there is no documented meaning of
  the registers (O10).
- `0x64` as a "software reset": it erases the IAP flag and the parameters; Hi-Link's tool expects the bootloader to wait
  for an image afterwards, and it is not known whether it ever starts the application again without one (O1,
  [hlk-tool §7.3](hlk-tool/HLK-LD2410S-tool-analysis.md#73-what-this-says-about-0x64-and-the-bootloader)). Do the factory reset by writing (v4).
- `0x65` without `0xFE` after it: it stops the config mode timer (D5).
- Updating the module's firmware from ESPHome (IAP `0x60`–`0x65`): the sequence and the packet format are now known from
  Hi-Link's tool ([hlk-tool §7](hlk-tool/HLK-LD2410S-tool-analysis.md#7-firmware-upgrade)); the bootloader itself is not
  read (O1), so today only as an idea.
