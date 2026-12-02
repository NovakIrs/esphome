# ld2410s — analysis of the manufacturer's documentation

Analysis for the plan of branches v3–v7 and dev-2 ([plan.md](plan.md)). The sources are Hi-Link's documents converted to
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

Operation Guide 3.1: firmware 1.1.0 and 1.0.1 work only with the old tool (V1.2.0.15), firmware 1.1.1 only with the new one
(V1.3.0.1), because the threshold commands are different.

| Item | Firmware 1.0.1 / 1.1.0 (User manual V1.2) | Firmware 1.1.1 (Protocol V1.00) |
| --- | --- | --- |
| Thresholds | 4 tables: trigger and hold for gates 0–7, trigger SNR and hold SNR for gates 8–15 | 2 tables: trigger and hold for gates 0–15 |
| Commands | `0x72`/`0x73` trigger+hold gates 0–7, `0x74`/`0x75` SNR gates 8–15 | `0x72`/`0x73` trigger 0–15, `0x76`/`0x77` hold 0–15 |
| Per-gate energy | none | standard output mode, 16 values |

Guide 3.2.6 and 3.3.1: "trigger threshold" and "trigger SNR threshold" are the same thing with a different range for gates
0–7 and 8–15; in the new firmware they are merged into one trigger threshold (the same for hold). The HLK tool logs confirm this: on
firmware v1.1.1 the tool reads and writes only `TriggerThreshold` and `HoldThreshold`, never SNR
([tool-artifacts §2](firmware/doc/md/hlk-ld2410s-tool-artifacts.md#2-threshold-commands-change-with-the-firmware)).

**Consequence:** the original v2 read and wrote three tables (`0x73`, `0x77`, `0x75`), which is a mix of the two protocols.
The plan supports only firmware 1.1.1 (two tables). Older firmware can be updated with the manufacturer's tool
([firmware-update](firmware/doc/md/hlk-ld2410s-firmware-update.md)).

## 3. Calibration in minimal output mode

**Answer: yes, the module sends progress frames in minimal mode too.** Confirmed by the manufacturer's record of the serial
communication (Guide 4.1.2); not yet checked on our hardware.

- Protocol V1.00 §2.1: the module has three report formats: minimal, standard and "automatic threshold progress".
  The third is used "only when automatic thresholds are generated", so independently of the selected output mode.
- Guide 4.1.2, the official procedure over the serial port: enable config mode, send `0x0009`, disable config mode.
  The output mode does not change. The next command after enabling config mode must arrive within 3 s.
- Terminal screenshot with Guide 4.1.2 (transcribed in
  [firmware/doc/md/hlk-ld2410s-operation-guide-v1.0.md](firmware/doc/md/hlk-ld2410s-operation-guide-v1.0.md#412-automatically-generate-thresholds-using-serial-port-commands)):
  - before the command the module is in minimal mode (`6E 00 00 00 62` arrive);
  - to `0x0009` the module replies with the usual ACK `FD FC FB FA 04 00 09 01 00 00 04 03 02 01`;
  - after leaving config mode only progress frames `F4 F3 F2 F1 03 00 03 xx 00 F8 F7 F6 F5` arrive, about
    every 260 ms; short presence frames do not arrive during calibration;
  - progress rises by 1 about every 1.3 s, which matches a percentage with a scan time of 120 s.
- Progress frame: header `F4 F3 F2 F1`, length `03 00`, type `0x03`, progress 2 bytes (LE), end `F8 F7 F6 F5`.
  The protocol says "progress \*100": the value is a percentage (0–100); that 100 means the end is not shown in the record.
- Command `0x0009` carries three `uint16` values: trigger factor (example 2), retention (hold) factor (example 1) and
  scan time (example `0x78` = 120). Guide 4.1.1: generation takes 120 s. Value ranges are not documented.
- The current dev receives this frame (standard header) and silently ignores it because it accepts only type `0x01`
  (`ld2410s.cpp:274-280`). v5 adds handling of type `0x03`.

Field test from PR #8486 (Merikei, 15 Aug 2025): "the gates aren't auto-updating after calibration until I restart the
node". The cause was not found; dev-2 therefore explicitly reads the thresholds again after calibration.

## 4. Factory reset

- Protocol V1.00 has no factory reset command. List of commands: output mode (`0x7A`), version (`0x00`), config mode
  (`0xFF`/`0xFE`), serial number (`0x10`/`0x11`), general parameters (`0x70`/`0x71`), automatic thresholds (`0x09`),
  trigger thresholds (`0x72`/`0x73`), hold thresholds (`0x76`/`0x77`).
- User manual §4.3: the "Reset" button in the tool "will send the default parameters to the sensor". So the reset is a write
  of the default values, and v4 does the same.
- The default values are in the "Default parameters" screenshot in Operation Guide §2.3.1 (HLK tool 1.3.0.1,
  firmware v1.1.1):

  | Parameter | Default (Guide §2.3.1) | On the wire | v2 `factory_reset()` |
  | --- | --- | --- | --- |
  | Nearest distance | 0 m | gate 0 | 0 |
  | Farthest distance | 8.4 m | gate 12 | 16 |
  | No-presence time | 40 s | 40 | 10 |
  | Status frequency | 4.0 Hz | 40 | 80 |
  | Distance frequency | 0.5 Hz | 5 | 80 |
  | Response speed | Normal | 5 | 5 |

  | Gate | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8–15 |
  | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
  | Trigger (dB) | 48 | 42 | 36 | 34 | 32 | 31 | 31 | 31 | 31 |
  | Hold (dB) | 45 | 42 | 33 | 32 | 28 | 28 | 28 | 28 | 28 |

- User manual V1.04 (screenshot of tool 1.3.0.1, firmware 1.1.1) gives the same trigger thresholds, but different
  hold thresholds for gates 2–4: **45, 42, 36, 33, 32**, 28… (Guide §2.3.1: 45, 42, **33, 32, 28**, 28…). Which table is
  really the factory one can only be found by reading `0x77` from a new module; until then v4 uses Guide §2.3.1 and states
  the difference in the PR.
- The thresholds are the same as the trigger and hold tables in v2 (`ld2410s.h:89-101` at `f12579615`), but the parameters differ: v2
  did not use the documented values. v4 uses the values from Guide §2.3.1. The SNR table from v2 is not used on 1.1.1.
- `appConfig.xml` from the tool ([tool-artifacts §4](firmware/doc/md/hlk-ld2410s-tool-artifacts.md#4-appconfigxml)) has the same
  frequencies (4.0 / 0.5 Hz), 8.4 m and 40 s, which confirms the parameter values.

## 5. Standard output mode and per-gate energy

- `0x007A` with the value `00 00 01 00 00 00` turns on standard mode, `00 00 00 00 00 00` minimal mode. Protocol §2.2.1
  says "00 00 00 01 00 00", and the frame example below it `00 00 01 00 00 00`; v2 used the second form and it worked.
- Standard frame: type `0x01`, state (1 B), distance (2 B), 2 reserved bytes, then 16 × 4 B of energy, in total
  70 bytes of data. The whole frame is 80 bytes and fits in the existing 96-byte buffer (`RX_BUFFER_SIZE`).
- The manufacturer's reference code ([reference-code](firmware/doc/md/hlk-ld2410s-reference-code.md)) calculates the same:
  `int power_2410s = log10(power) * 10;`.
- Guide §3.5.4 gives an example frame with energy and calculates dB as `10·log10(v)`: gate 0 = `BC 1B 00 00` = 7100 →
  38.5 dB. So the conversion from v2 is the one the manufacturer uses too.
- **Correction (2 Dec 2026, firmware analysis §14):** the firmware compares `20·log10(v/100 + 0.001)` with the threshold, not
  `10·log10(v)` (for 7100: 37.0 instead of 38.5 dB). Since 2 Dec 2026 the component (v6, v8, dev-2) uses the firmware scale, so
  the energy, `energy_min`/`energy_max` and the thresholds can be compared. Not checked on the device.
- Merikei (PR #8486, 14 Jul 2025) asked for the maximum instead of the average and for values in dB, because the thresholds are set in dB.

## 6. Per-gate thresholds

- Write (`0x72`, `0x76`): `(2 B key + 4 B value) × N`, the key is the gate number 0–15. N can be less than 16, so
  only some of the gates can be written.
- Read (`0x73`, `0x77`): the request carries a list of keys, the response 4 B status + 16 × 4 B values.
- **The unit on the wire is not clear.** Guide §3.5.4 ("Threshold parameter description" [translated]): the value in the tool is
  `N` dB, and over the serial port `M`, with `N = 10·log10(M)` and `M = 10^(N/10)`; example: 48 dB ≈ 65536, 70 dB ≈
  10000000. On the other hand, the examples in Protocol V1.00 §2.2.10–2.2.13 send and receive small numbers (50, 46, 34…; hold 15,
  9), and v2 wrote dB values directly (48, 42, 36…). If the Guide is right, v2 wrote thresholds of about 17 dB.
  This must be checked by reading `0x73` from the module before v4 and v7 ([§8](#8-results-on-hardware-2930-nov-2026)).
- User manual V1.04 (the tool's parameter table) describes the trigger and hold threshold as an "absolute energy threshold for
  gates 0–15, 10~95 dB"; it has no frame example, so it does not settle the unit on the wire either.
- The range of values on the wire for firmware 1.1.1 is not documented. Old firmware: 10–95 dB (gates 0–7) and 5–63 dB (SNR, gates
  8–15). Examples in protocol V1.00: trigger 50, 46, 34, 32…, hold 15…9.
- For `0x76`, `0x72` and `0x70` the protocol returns a 2 B status (0 success, 1 failure).

## 7. Differences between the current dev code and the documentation

Fixed in v3 (`ld2410s-v3-fw-check`, [plan §4.1](plan.md#41-v3--firmware-check-ld2410s-v3-fw-check)).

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
   (as in manual V1.04, not as in Guide §2.3.1). The factory reset in the code uses these values.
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

1. How the module compares energy with the threshold (point 6 above); test with a person in front of the radar.
2. Range of the trigger/hold factors and of the scan time.
3. Range of thresholds on firmware 1.1.1 (after calibration the module itself wrote 100, above the "10~95 dB" from the tool).
4. Whether the module remembers the output mode after a power loss.
