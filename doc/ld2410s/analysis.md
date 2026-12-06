# ld2410s — analysis of the manufacturer's documentation

Analysis for the plan of the versions v3–v8 ([ld2410s-plan.md](ld2410s-plan.md)). The sources are Hi-Link's documents converted to
[firmware/doc/md/](firmware/doc/md/) (originals in the public Google Drive folder
<https://drive.google.com/drive/folders/1wC8KC-DaNavNbpeVouZ1HdiBzZ9YrAcg>, link from PR #8486). Compared with
upstream `esphome/esphome` `dev`, commit `db3a47784` (29 Nov 2026), and the original v2, commit `f12579615`.

Contents:

- [1. Sources](#1-sources)
- [2. Two protocol versions](#2-two-protocol-versions)
- [3. Calibration in minimal output mode](#3-calibration-in-minimal-output-mode)
- [4. Factory reset](#4-factory-reset)
- [5. Standard output mode and per-gate energy](#5-standard-output-mode-and-per-gate-energy)
- [6. Per-gate thresholds](#6-per-gate-thresholds)
- [7. Differences between the current dev code and the documentation](#7-differences-between-the-current-dev-code-and-the-documentation)
- [8. Results on hardware (29–30 Nov 2026)](#8-results-on-hardware-2930-nov-2026)
- [9. Open questions](#9-open-questions)

## 1. Sources

| Document | Firmware | File |
| --- | --- | --- |
| Serial Communication Protocol V1.00 (2024-08-23) | 1.1.1 | [firmware/doc/md/hlk-ld2410s-serial-communication-protocol-v1.00.md](firmware/doc/md/hlk-ld2410s-serial-communication-protocol-v1.00.md) |
| User manual V1.2 (2023-10-31; named V1.3 on the drive) | 1.1.0 | [firmware/doc/md/hlk-ld2410s-user-manual-v1.3.md](firmware/doc/md/hlk-ld2410s-user-manual-v1.3.md) |
| Operation Guide 1.0 | 1.1.0 and 1.1.1 | [firmware/doc/md/hlk-ld2410s-operation-guide-v1.0.md](firmware/doc/md/hlk-ld2410s-operation-guide-v1.0.md) |
| Firmware update instructions (V1.1.1) | 1.1.1 | [firmware/doc/md/hlk-ld2410s-firmware-update.md](firmware/doc/md/hlk-ld2410s-firmware-update.md) |
| Configuration and logs of the HLK tool 1.3.0.1 | several versions | [firmware/doc/md/hlk-ld2410s-tool-artifacts.md](firmware/doc/md/hlk-ld2410s-tool-artifacts.md) |
| User manual V1.04 (2024-08-23, Chinese, translated) | 1.1.1 | [firmware/doc/md/hlk-ld2410s-user-manual-v1.04-zh.md](firmware/doc/md/hlk-ld2410s-user-manual-v1.04-zh.md) |
| Reference code for parsing reports (STM32) | 1.1.1 | [firmware/doc/md/hlk-ld2410s-reference-code.md](firmware/doc/md/hlk-ld2410s-reference-code.md) |
| Serial Communication Protocol V1.00, Chinese (differences from the English one) | 1.1.1 | [firmware/doc/md/hlk-ld2410s-serial-communication-protocol-v1.00-zh.md](firmware/doc/md/hlk-ld2410s-serial-communication-protocol-v1.00-zh.md) |
| Operation Guide 1.0, Chinese (differences from the English one) | 1.1.0 and 1.1.1 | [firmware/doc/md/hlk-ld2410s-operation-guide-v1.0-zh.md](firmware/doc/md/hlk-ld2410s-operation-guide-v1.0-zh.md) |
| User manual V1.3 (2023-11-29, Chinese, differences) | 1.1.0 | [firmware/doc/md/hlk-ld2410s-user-manual-v1.3-zh.md](firmware/doc/md/hlk-ld2410s-user-manual-v1.3-zh.md) |
| Firmware update instructions, Chinese (translated) | 1.1.1 | [firmware/doc/md/hlk-ld2410s-firmware-update-zh.md](firmware/doc/md/hlk-ld2410s-firmware-update-zh.md) |
| Notice for the HLK tool (Chinese, translated) | 1.0.1–1.1.1 | [firmware/doc/md/hlk-ld2410s-tool-notice-zh.md](firmware/doc/md/hlk-ld2410s-tool-notice-zh.md) |

Search on 29 Nov 2026 (manufacturer's site `hlktech.com`, downloads from `h.hlktech.com`, forum `ask.hlktech.com`,
GitHub, Tasmota): **there is no firmware newer than 1.1.1 and no protocol newer than V1.00**. The firmware from the site is byte-for-byte
the same as ours (sha256 `3030955…de8b05`). The only newer document is the Chinese user manual V1.04, and with it
reference code for STM32; the documents are in [firmware/doc/raw/](firmware/doc/raw/), the archives in
[firmware/hlk-tools/](firmware/hlk-tools/) (with `SHA256SUMS-hlktech.com-2026-11-29`).

The documents from Google Drive are already in English; only the Chinese folder names and the labels on figures were translated (marked
`[translated]`).

## 2. Two protocol versions

The module facts (firmware 1.0.1/1.1.0 against 1.1.1, the threshold commands of each) are in
[ld2410s.md §1.2](ld2410s.md#12-firmware-versions).

**Consequence for the component:** the original v2 read and wrote three tables (`0x73`, `0x77`, `0x75`), which is a
mix of the two protocols. The plan supports only firmware 1.1.1. Older firmware can be updated with the manufacturer's
tool ([firmware-update](firmware/doc/md/hlk-ld2410s-firmware-update.md)).

## 3. Calibration in minimal output mode

Answer: yes, the module sends progress frames in minimal mode too [HW]. The module side of calibration is in
[ld2410s.md §2.8](ld2410s.md#28-calibration).

- The dev code before v5 received the progress frame (standard header) and silently ignored it because it accepted only
  type `0x01` (`ld2410s.cpp:274-280`). v5 adds handling of type `0x03`.
- Field test from PR #8486 (Merikei, 15 Aug 2025): "the gates aren't auto-updating after calibration until I restart
  the node". The cause was not found; dev-2 therefore explicitly reads the thresholds again after calibration.

## 4. Factory reset

The module has no factory reset command; the factory values and how to restore them are in
[ld2410s.md §5](ld2410s.md#5-factory-defaults). Hi-Link's Operation Guide §2.3.1 shows wrong hold values for gates
2–4 ([ld2410s.md §4.5](ld2410s.md#45-differences-between-the-hi-link-documents-and-the-firmware), D21); v4 uses the
values read from the module ([§8](#8-results-on-hardware-2930-nov-2026)).

v2 `factory_reset()` (`f12579615`) did not use the documented parameters: farthest gate 16, no-presence time 10 s,
status and distance frequency 80 (8 Hz), response speed 5; its trigger and hold tables were the factory ones, its SNR
table belongs to the old firmware.

## 5. Standard output mode and per-gate energy

The standard report and the energy scale are in [ld2410s.md §4.2.4](ld2410s.md#424-standard-report-type-1) and
[§2.3](ld2410s.md#23-energy-and-db).

- v2 used `0x7A` with `00 00 01 00 00 00` and it worked. The whole standard frame is 80 bytes and fits in the
  component's 96-byte buffer (`RX_BUFFER_SIZE`).
- v2 converted energy as `10·log10(v)`, like Hi-Link's reference code. Since 2 Dec 2026 the component (v6, v8, dev-2)
  uses the firmware scale `20·log10(v/100 + 0.001)`, so energy, `energy_min`/`energy_max` and the thresholds can be
  compared.
- Merikei (PR #8486, 14 Jul 2025) asked for the maximum instead of the average and for values in dB, because the
  thresholds are set in dB.

## 6. Per-gate thresholds

The threshold commands, their format and the unit on the wire (plain dB) are in
[ld2410s.md §2.5](ld2410s.md#25-thresholds) and [§4.3.6](ld2410s.md#436-thresholds). Before the device test the unit was
unclear: Operation Guide §3.5.4 suggested `10^(dB/10)` on the wire; v2 wrote plain dB. The test settled it
([§8](#8-results-on-hardware-2930-nov-2026), point 1).

## 7. Differences between the current dev code and the documentation

Fixed in v3 of the new chain ([ld2410s-plan.md §5.3](ld2410s-plan.md#53-number-ranges-the-module-accepts): farthest gate 0.7–11.2 m,
nearest gate 0–10.5 m, `no_delay` 10–120 s).

| Parameter | Documentation (Protocol Table 2-2) | dev `number.py` |
| --- | --- | --- |
| Farthest gate (`max_distance`) | 1–16 | 0–16 gates (`_DISTANCE_RANGE` min 0) |
| No-presence time (`no_delay`) | 10–120 s (Guide 3.3.4: minimum 10 s) | 1–120 s |

## 8. Results on hardware (29–30 Nov 2026)

Module with firmware 1.1.1 on `esp32-829d5c`, code from branch `ld2410s-dev-2` ([hardware.md](hardware.md)).

1. **The unit of the thresholds on the wire is dB as a plain number.** `0x73`/`0x77` return small numbers (48, 42…; after
   calibration 95–100), not `10^(dB/10)`. The formula from Guide §3.5.4 does not apply to the wire.
2. **Writing thresholds works:** gate 15 trigger 95 → 90 was read as 90 after an ESP restart, then set back to 95.
3. **Calibration:** the module acknowledges `0x0009` (`09 01`), in minimal mode it sends progress frames about every
   260 ms (1 % per 0.3 s with a 30 s scan), then 100 %. **A config mode command sent in the same second in which
   100 % arrives gets no response, and the module locks up until its power is turned off.** With a 5 s wait after
   100 % all commands work.
4. **Real factory values:** after the stuck calibration and turning the power off, the module went back by itself to
   8.4 m / 0 / 40 s / 4.0 Hz / 0.5 Hz / Normal, trigger 48, 42, 36, 34, 32, 31… and **hold 45, 42, 36, 33, 32, 28…**
   (as in manual V1.04, not as in Guide §2.3.1). The factory reset in the code uses these values. Note (3 Dec 2026):
   the application code empties the settings flash only with `0x64` or an interrupted save, and a power cycle keeps
   the thresholds, so this return to factory values is not explained; it may be tied to the hang itself (firmware
   analysis §19, O18).
5. **Calibration result in this room:** trigger 100, 100, 97, 97, 95…, hold 94 on all gates — the same values
   that were on the module before the tests (so from an earlier calibration).
6. **Energy and thresholds are not on the same scale.** Energy converted as `10·log10` (like the manufacturer's reference code)
   is 40–52 after calibration and 64–66 after the factory reset, and presence is OFF even when the energy is above the trigger
   threshold. How the module compares energy with the threshold was not found; checking detection needs a test with a person in front of the radar.
   **Explanation (2 Dec 2026, static analysis of the firmware):** the module compares `20·log10(v/100 + 0.001)`; on that scale
   "40–52" is really 40–64 dB, and the 27–35 dB from the 1 Dec measurement is 14–30 dB, so below the thresholds. The component now uses
   that scale.
7. Standard mode works (`7A` with `00 00 01 00 00 00`), factory reset works (`70`, then `72` and `76`, nothing refused).

## 9. Open questions

1. How the module compares energy with the threshold (point 6 above); test with a person in front of the radar
   (still open, [../claude.md](../claude.md) §8 point 1).
2. Answered: the module checks no range; factors and scan time are limited by the component in v5
   ([ld2410s.md §2.8](ld2410s.md#28-calibration), [ld2410s-plan.md §7](ld2410s-plan.md#7-version-v5-automatic-calibration)).
3. Answered: thresholds are 0–255 on the wire, a calibration gives at most about 93 dB + factor
   ([ld2410s.md §2.5](ld2410s.md#25-thresholds)); the v7 numbers cover up to 103 dB.
4. Answered: no, the output mode is lost on every module restart
   ([ld2410s.md §2.9](ld2410s.md#29-what-is-stored-and-what-is-lost-on-restart)); v6 sets it again.
