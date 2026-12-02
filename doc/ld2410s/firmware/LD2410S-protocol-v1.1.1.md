# HLK-LD2410S: protocol reference for firmware V1.1.1

Reference of the UART protocol of the Hi-Link HLK-LD2410S radar module with firmware V1.1.1, written from the
decompiled firmware. It is meant for people who write a host driver (ESPHome component `ld2410s`) and for testers:
what the module really does with each byte, not only what the official PDF says.

- Firmware: `HLK-LD2410S(new_1.1.1).bin` (50 944 B), application base 0x08002C00.
- Method: static analysis (Ghidra pseudo-C, disassembler, unpacked RW section), compared with the Hi-Link documents.
- Branch: `ld2410s-doc`, folder `doc/ld2410s/firmware/`.
- Date: 2 Dec 2026
- **Nothing in this document has been checked on a device.** Confirm on a module before relying on it in a product.

## Contents

- [1. Introduction and legend](#1-introduction-and-legend)
  - [1.1. Sources](#11-sources)
  - [1.2. Certainty markers](#12-certainty-markers)
- [2. Hardware](#2-hardware)
  - [2.1. Chips and memory](#21-chips-and-memory)
  - [2.2. Block diagram](#22-block-diagram)
  - [2.3. Connectors J1 and J2](#23-connectors-j1-and-j2)
  - [2.4. MCU GPIO and peripherals](#24-mcu-gpio-and-peripherals)
  - [2.5. Power supply and connection to the host](#25-power-supply-and-connection-to-the-host)
  - [2.6. Radar characteristics](#26-radar-characteristics)
  - [2.7. Technical limits](#27-technical-limits)
- [3. Communication](#3-communication)
  - [3.1. UART](#31-uart)
  - [3.2. Command frame and ACK](#32-command-frame-and-ack)
  - [3.3. Status codes and errors](#33-status-codes-and-errors)
  - [3.4. Report frames](#34-report-frames)
  - [3.5. Type 0 minimal report](#35-type-0-minimal-report)
  - [3.6. Type 1 standard report](#36-type-1-standard-report)
  - [3.7. Type 2 engineering report](#37-type-2-engineering-report)
  - [3.8. Type 3 calibration progress](#38-type-3-calibration-progress)
  - [3.9. Report rate](#39-report-rate)
  - [3.10. Timing rules](#310-timing-rules)
  - [3.11. Config mode, timeout and wake-up](#311-config-mode-timeout-and-wake-up)
- [4. Commands](#4-commands)
  - [4.1. Dispatcher overview](#41-dispatcher-overview)
  - [4.2. 0x00FF Enable configuration](#42-0x00ff-enable-configuration)
  - [4.3. 0x00FE End configuration](#43-0x00fe-end-configuration)
  - [4.4. 0x0000 Read firmware version](#44-0x0000-read-firmware-version)
  - [4.5. 0x0010 Write serial number](#45-0x0010-write-serial-number)
  - [4.6. 0x0011 Read serial number](#46-0x0011-read-serial-number)
  - [4.7. 0x007A Switch output mode](#47-0x007a-switch-output-mode)
  - [4.8. 0x0009 Automatically update threshold](#48-0x0009-automatically-update-threshold)
  - [4.9. 0x0070 Write generic parameters](#49-0x0070-write-generic-parameters)
  - [4.10. 0x0071 Read generic parameters](#410-0x0071-read-generic-parameters)
  - [4.11. Parameters p0 to p13](#411-parameters-p0-to-p13)
  - [4.12. 0x0072 and 0x0073 trigger thresholds](#412-0x0072-and-0x0073-trigger-thresholds)
  - [4.13. 0x0074 and 0x0075 state 1 thresholds](#413-0x0074-and-0x0075-state-1-thresholds)
  - [4.14. 0x0076 and 0x0077 hold thresholds](#414-0x0076-and-0x0077-hold-thresholds)
  - [4.15. 0x0078 and 0x0079 state 3 thresholds](#415-0x0078-and-0x0079-state-3-thresholds)
  - [4.16. 0x0001 radar register write](#416-0x0001-radar-register-write)
  - [4.17. 0x0002 radar register read](#417-0x0002-radar-register-read)
  - [4.18. 0x0012 engineering parameters](#418-0x0012-engineering-parameters)
  - [4.19. 0x0060 IAP readiness query](#419-0x0060-iap-readiness-query)
  - [4.20. 0x0065 IAP read chip ID](#420-0x0065-iap-read-chip-id)
  - [4.21. 0x0061 IAP read flag](#421-0x0061-iap-read-flag)
  - [4.22. 0x0064 IAP erase and restart](#422-0x0064-iap-erase-and-restart)
- [5. Gates and detection](#5-gates-and-detection)
  - [5.1. Gate and distance](#51-gate-and-distance)
  - [5.2. Energy and dB](#52-energy-and-db)
  - [5.3. Nearest and farthest gate](#53-nearest-and-farthest-gate)
  - [5.4. Four threshold arrays](#54-four-threshold-arrays)
  - [5.5. State machine](#55-state-machine)
  - [5.6. Detection rules per state](#56-detection-rules-per-state)
  - [5.7. Distance calculation](#57-distance-calculation)
  - [5.8. Setting the gates from the host](#58-setting-the-gates-from-the-host)
- [6. Calibration 0x09](#6-calibration-0x09)
  - [6.1. Calibration parameters](#61-calibration-parameters)
  - [6.2. Frame-by-frame flow](#62-frame-by-frame-flow)
  - [6.3. Threshold formula](#63-threshold-formula)
  - [6.4. End, flash and restart](#64-end-flash-and-restart)
  - [6.5. What the host does before and after](#65-what-the-host-does-before-and-after)
- [7. Factory state](#7-factory-state)
  - [7.1. What is stored where](#71-what-is-stored-where)
  - [7.2. Factory values](#72-factory-values)
  - [7.3. Restore methods](#73-restore-methods)
  - [7.4. Frames for method 2](#74-frames-for-method-2)
  - [7.5. Risks](#75-risks)
- [8. Known defects and recommendations for the host](#8-known-defects-and-recommendations-for-the-host)
  - [8.1. Firmware defects](#81-firmware-defects)
  - [8.2. Recommendations for the host driver](#82-recommendations-for-the-host-driver)
- [9. Differences between the documentation and the firmware](#9-differences-between-the-documentation-and-the-firmware)
- [10. Open questions and checks on a device](#10-open-questions-and-checks-on-a-device)

## 1. Introduction and legend

### 1.1. Sources

Order of authority (when they differ, the higher one applies):

| # | Source | Path |
|---|---|---|
| 1 | Ghidra pseudo-C of the application | `decompiled/c/ld2410s_fw_v1.1.1.c` (HAL and libraries in the other `.c` files of the same folder) |
| 1 | Disassembler | `decompiled/fw_disasm_functions.txt` |
| 1 | Unpacked RW section (RAM from 0x20000000) | `decompiled/rw_section_0x20000000.bin`: command table +0x150, factory thresholds +0xF0, period table +0x130 |
| 2 | Existing analysis | `LD2410S-firmware-analysis.md` (revisions 3 and 4), `CLAUDE.md` |
| 3 | Hi-Link documents | `doc/md/HLK-LD2410S_serial_communication_protocol-V1.00.md`, `HLK-LD2410S_User_manual-V1.3.md`, `HLK-LD2410S_Operation_Guide-1.0.md`, `The_introduction_of_Updating_Firmware.md` |

Conventions: function addresses are addresses in flash (for example 0x08003BC4), variable addresses are RAM
addresses. All multi-byte numbers in frames are little-endian. The example frames were built by a script from the
format in the code; the values in the examples are made up or factory values.

### 1.2. Certainty markers

| Marker | Meaning |
|---|---|
| **C** | Confirmed in the code; the marker is followed by the function address (for example C 0x08003BC4). When "disasm" is given, it was also checked in the assembly, because Ghidra differed there or the point is critical. |
| **D** | From the Hi-Link documentation (the document is named). |
| **I** | Inference from the code: not directly visible in one line, but derived from several places or from the conventions of the PY32 HAL. |
| **N** | Not checked, open; the way to check it is given where known. |

All C and I markers are static analysis; "confirmed in the code" does not mean "measured on a device".

## 2. Hardware

### 2.1. Chips and memory

| Item | Value | Source |
|---|---|---|
| MCU | Puya **PY32F030K28** (ARM Cortex-M0+, 64 KB flash, 8 KB RAM). The marking "F030K28" can be seen on the chip in `doc/md/img/serial_protocol/fig1-1b_ld2410s_back_j1.png`. | D (photo), C (Puya HAL, strings `PY32_SPI_Read_Regs Error`, 0x0800AB64) |
| Radar SoC | Iclegend **ICL1112**, 24 GHz; gives 16 complex range bins per chirp, the MCU does no FFT | D (User manual, ch. 1), C (0x0800D230) |
| MCU clock | HSI with the trim value from 0x1FFF0F10 and PLL; probably 48 MHz (24 MHz × 2) | C 0x0800380C (configuration), I (frequency), N (measure) |
| LPTIM clock | LSI, prescaler 0xE00 (probably /128), tick ≈ 1/256 s; sleep times in table 0x20000130 are in these ticks | C 0x080037A0, 0x0800380C, I |
| Bootloader (IAP) | about 11 KB before 0x08002C00; **not** in the .bin file | I (layout), C (the application copies the vectors from 0x08002C00 to RAM and sets VTOR, 0x08003748) |
| Application | 0x08002C00 to about 0x0800F300 | C (size of the .bin) |
| IAP flag | 0x0800F400 (1 page of 128 B) | C 0x0800668C, 0x08006744 |
| Parameter flash | 0x0800F800 (length word) + 0x0800F804 (data), 7 pages × 128 B up to 0x0800FB7F | C 0x0800529C |
| Serial number | 0x0800FB80 (length) + 0x0800FB84 (32 B) | C 0x08005254 |
| Compiler | ARM Compiler, without optimization (-O0), soft-float, Puya HAL | C (code structure, `__aeabi_*`) |
| Watchdog | **does not exist** (IWDG and WWDG are not used) | C (analysis, section 10.2) |

### 2.2. Block diagram

```
                  24 GHz antenna
                        │
             ┌──────────┴──────────┐
             │  ICL1112 (radar SoC) │
             └──┬───────────────┬──┘
   registers    │ SPI2 master   │ SPI1 slave + DMA (circular)
   {reg,hi,lo}  │ 0x40003800    │ 0x40013000, frames 0xAA … 0x55,
                │ PB2, PA8–PA10 │ PA5–PA7, PB0; 16 bins × I/Q int16 (BE)
             ┌──┴───────────────┴──┐
             │  PY32F030K28 (MCU)   │── PA12 (output, role in 2.4)
             │  detection, protocol │
             └──┬─────────┬──────┬─┘
        USART2  │ PA4 TX  │ PA3 RX (and EXTI wake-up)
       115200   │         │       └── PA2 → OT2 (presence)
                ▼         ▲
              J2 pin 3  J2 pin 4            J1: SWD (DIO, CLK)
              (OT1)     (RX)
```

Sources: C 0x08005E30 (SPI2 pins), C 0x080093B0 (SPI1 pins and DMA channel 0x4002001C), C 0x0800D2F8 (USART2
pins), C 0x0800752C (EXTI on PA3), C 0x0800BE68 (PA2), C 0x08006094 (SPI frame 0xAA … 0x55, based on the function
naming). The role of each SPI pin (SCK, MOSI, MISO, NSS) has not been found (N).

### 2.3. Connectors J1 and J2

**J1, SWD** (D: Serial protocol V1.00, table 1-1):

| Pin | Name | Function | Voltage |
|---|---|---|---|
| 1 | GND | ground | – |
| 2 | DIO | SWD data | 0–3.3 V |
| 3 | CLK | SWD clock | 0–3.3 V |
| 4 | 3V3 | power supply | 3.0–3.6 V, typically 3.3 V |

**J2, power supply and UART** (D: Serial protocol V1.00, table 1-2; in the PDF the rows are wrongly labelled
"J1Pin1…5"):

| Pin | Name | Function (document) | GPIO (code) | GPIO source |
|---|---|---|---|---|
| 1 | 3V3 | power supply 3.0–3.6 V | – | – |
| 2 | GND | ground | – | – |
| 3 | OT1 | module UART_TX | PA4, USART2 AF9 | C 0x0800D2F8; I (PA4 = TX because PA3 is RX) |
| 4 | RX | module UART_RX | PA3, USART2 AF4, and EXTI for wake-up | C 0x0800D2F8, 0x0800752C |
| 5 | OT2 | high = presence, low = nobody | PA2, push-pull output | C 0x0800BE68, 0x08006D20; I (PA2 = pin 5, the schematic is not available) |

On the PY32F030, SWD is usually on PA13/PA14; this is not from these sources (N).

### 2.4. MCU GPIO and peripherals

| Resource | Use | Source |
|---|---|---|
| USART2 0x40004400 | host UART, 115200 8N1, receive by interrupt (RXNEIE), blocking transmit (`HAL_UART_Transmit`, timeout 1000 ms) | C 0x0800D374, 0x0800DFD0 |
| PA4 | USART2 TX, mode 0x12 (by the PY32 HAL convention AF open-drain), internal pull-up | C 0x0800D2F8; I (meaning of 0x12) |
| PA3 | USART2 RX, internal pull-up; before sleep EXTI on both edges (IRQ6) | C 0x0800D2F8, 0x0800752C |
| PA2 | OT2: low when the reported state is 0 or 1, high when it is 2 or 3; set on every report | C 0x0800BEB8, 0x0800BEC8, 0x08006D20 |
| PA12 | push-pull, low at boot; high at the start of radar frame processing, low after wake-up, before the radar is initialized again. The pin is high during the whole sleep, so it probably turns off or blocks the ICL1112 | C 0x0800B6E8, 0x0800C804, 0x0800C81E, 0x080067B4; I (purpose) |
| SPI2 0x40003800 | master, ICL1112 registers: write `{reg, hi, lo}`, read `{reg|0x80, 0, 0}`, timeout 5000 | C 0x0800ABC0, 0x0800AB64, 0x0800C514 |
| SPI1 0x40013000 | slave, DMA channel 2 in circular mode, receives chirps | C 0x080093B0, 0x0800C4A8 |
| TIM14 0x40002000 | config mode timeout timer: PSC 4799, ARR 29999 (3 s at a 48 MHz clock) | C 0x0800D1B8, 0x0800A7CE; D (Operation Guide 2.2.2: "3 seconds") |
| LPTIM1 0x40007C00 | wake-up from STOP mode; ARR = period of the current state (`cfg+2`) | C 0x080037A0, 0x080037C8 |
| SysTick | HAL tick (1 ms) and detection of a pause on the RX line | C 0x0800D3AC |

### 2.5. Power supply and connection to the host

| Item | Value | Source |
|---|---|---|
| Power supply | 3.0–3.6 V, typically 3.3 V; no marked spectral peak of ripple below 100 kHz | D (User manual, table 2-1 and ch. 10) |
| Average current | 0.04 / 0.12 / 0.6 mA (min / typ / max, office); "0.1 mA at 1 Hz reporting"; graphs: 45 µA (minimum rate), 349 µA (medium), 446 µA (maximum) | D (User manual, ch. 1 and 2) |
| Logic level | 3.3 V (0–3.3 V on all J2 pins) | D |
| Connections | host TX → RX (J2-4), host RX ← OT1 (J2-3), GND, 3V3; OT2 optionally to a host input | D (User manual table 4-1, Operation Guide 1) |

Recommendations for the host (I, from the code in 2.4 and 3.11):

- Keep the module RX line at a defined high level, also while the host starts. Every edge on PA3 wakes the MCU and
  puts the module into config mode (3.11), so a floating or low host TX stops the reports.
- The module TX is probably open-drain with an internal pull-up. If the edges are slow on a longer cable, an external
  pull-up to 3.3 V is reasonable; not checked by measurement (N).
- For recovery from a lock-up (8.1), feed the module power through a switch that the host controls; there is no
  reset pin on J2.

### 2.6. Radar characteristics

| Item | Value | Source |
|---|---|---|
| Band | 24–24.25 GHz, sweep bandwidth 0.25 GHz, EIRP 10 dBm | D (User manual, table 2-1) |
| Gates | 16 gates (0–15), 70 cm per gate | C 0x080070E4 (`gate × 0x46`) |
| Range | motion 10 m (table) or 8 m (text of the same document), stationary 4 m; angle ±60° when mounted on a wall at 1.5–2 m | D (User manual; the document contradicts itself on range) |
| Distance accuracy | ±0.35 m (theoretical) | D (User manual, ch. 11) |
| Factory farthest gate | 12 (8.4 m) | C 0x0800AD44 |
| Measurement rate | per state: 0.5 Hz (empty, factory), ≈ 4.2 Hz (check and countdown), 4 Hz reports and 0.5 Hz measurements in presence; see 3.9 | C, I |
| Operating temperature | −40 to 85 °C | D |

### 2.7. Technical limits

| Limit | Consequence | Source |
|---|---|---|
| No watchdog | every lock-up lasts until the power is turned off | C (analysis 10.2) |
| RX buffer of 128 B without a bounds check | a run of bytes without a pause longer than 128 B corrupts the RX state (8.1) | C 0x0800A870 |
| Parser accepts `len` ≤ 118 (0x76) | longer frames are dropped | C 0x08004454 |
| ACK at most 58 u16 data words | a longer ACK is not sent (length 0) | C 0x08006AA0 (`count < 0x3B`) |
| Flash: every command 0x70–0x78 erases 7 pages | flash wear; the number of cycles for the PY32F030 is not in these sources (N, check in the datasheet) | C 0x0800529C |
| For 3 s after power-on the module does not initialize the UART | for the first 3 s the module does not answer and sends nothing | C 0x0800BAD8 (`delay_ms(3000)` before `uart2_init`) |
| Errors are printed with `printf` on the same UART | the host can receive ASCII text (8.1) | C 0x0800DE80 (`fputc` → USART2) |
| The HardFault handler is empty | after a hard fault the MCU stops | C 0x0800AB38 |

## 3. Communication

### 3.1. UART

| Item | Value | Source |
|---|---|---|
| Baud rate | 115 200 bit/s (0x1C200) | C 0x0800D374; D |
| Format | 8 bits, no parity, 1 stop bit (WordLength 0, StopBits 0, Parity 0), no flow control | C 0x0800D374; D |
| Byte order | little-endian | C (all frame builders); D |
| End of a receive block | ≈ 10 ms of silence (more than 10 SysTick ticks) | C 0x0800D3AC |

### 3.2. Command frame and ACK

**Request (host → module):**

| Offset | Field | Size | Value |
|---|---|---|---|
| 0 | header | 4 | `FD FC FB FA` |
| 4 | `len` | u16 | number of bytes from the command word to the tail (command word + payload); `len` ≤ 118 is accepted |
| 6 | command word | u16 | for example `FF 00` for 0x00FF |
| 8 | payload | `len − 2` | depends on the command |
| 6 + `len` | tail | 4 | `04 03 02 01` |

The parser 0x08004454 is a state machine that keeps its state between receive blocks (C). It checks the header byte
by byte, `len < 0x77`, writes `len` bytes to 0x20000860 and checks the tail; only a correct tail calls the
dispatcher. On a header mismatch it goes back to the start, but **does not check the current byte again** as `FD`
(the sequence `FD FD FC FB FA` is not recognized). It handles several frames in one block in order (C).

**ACK (module → host), normal form** (C 0x08006AA0, when 0xFF was sent with a value ≠ 0, which is the usual case):

| Offset | Field | Size | Value |
|---|---|---|---|
| 0 | header | 4 | `FD FC FB FA` |
| 4 | `len` | u16 | `4 + 2 × word_count` |
| 6 | ACK command word | u16 | `command | 0x0100` (for example `FF 01`) |
| 8 | status | u16 | 0 = success, 1 = error (3.3) |
| 10 | data | `2 × word_count` | depends on the command |
| … | tail | 4 | `04 03 02 01` |

**ACK, old form without status** (C 0x08006AA0): if the last 0xFF was without a value (`len` < 3) or with the value
0x0000, flag 0x20001620 is 0 and the ACK has no status word: `len = 2 + 2 × word_count`, and the data follows right
after the command word. The official version example of protocol V1.00 uses this form (4.4). The exceptions are 0x11
and the IAP commands, which always have a status (4.6, 4.19). The host should send 0xFF with the value `01 00`.

**After every ACK the dispatcher waits 100 ms** (`delay_ms(100)`, C 0x08004240), and only then handles the next
frame.

### 3.3. Status codes and errors

| Situation | Behavior | Source |
|---|---|---|
| Success | status 0 | C |
| A command that needs config mode, and config mode is not on | status 1, no data; nothing changes | C (all handlers except 0x00, 0xFF, 0xFE) |
| Unknown command word | **no ACK** (the dispatcher does not find it in the table) | C 0x08004240 |
| Bad header or tail, `len` > 118 | the frame is silently dropped, no ACK | C 0x08004454 |
| Payload too short (0x70–0x78 `len` < 8, 0x71–0x79 `len` < 4, 0x09 `len` ≠ 8, 0x7A first word ≠ 0) | status 1 | C 0x08003BC4, 0x0800468C, 0x08004D78 |
| Unknown parameter word in 0x70/0x71 | status 1, processing of the rest of the frame stops (4.9) | C |
| Gate ≥ 16 in 0x72–0x79 | silently skipped, status 0 | C |
| A request for an ACK longer than 58 words | the ACK is not built, 0 bytes are sent | C 0x08006AA0 |
| Config mode has timed out | nothing is sent; the next command gets status 1 (or a wake-up, 3.11) | C 0x0800A7CE |

Status 1 is the only error value in the application. The IAP commands return 1 when config mode is not on.

### 3.4. Report frames

The module sends a report by itself after every processed radar frame, except in config mode (C 0x08006014:
processing and sending only when 0x200010E0 = 0). The type is selected by 0x20000CD4 (command 0x7A, 4.7); after every
boot the type is 0 (C 0x0800AD44).

| Type | Total bytes | `len` | When |
|---|---|---|---|
| 0 minimal | 5 | – | default |
| 1 standard | 80 | 70 (0x46) | after 0x7A with 1 |
| 2 engineering | 99 | 89 (0x59) | after 0x7A with 2 (undocumented) |
| 3 progress | 13 | 3 | during calibration (0x09) |
| 4–255 | 80 | 70 | 0x7A with that value: format as type 1, the type byte holds that value (C 0x08006D20; no purpose) |

The builder is 0x08006D20, TX buffer 0x2000164B (128 B). In frames with the header `F4 F3 F2 F1`, `len` = number of
bytes from the type byte to the tail `F8 F7 F6 F5`.

### 3.5. Type 0 minimal report

| Offset | Field | Size | Content |
|---|---|---|---|
| 0 | header | 1 | `6E` |
| 1 | state | u8 | reported state & 0x0F: 0, 1 = nobody; 2, 3 = presence (5.5) |
| 2 | distance | u16 | averaged distance in cm (5.7); 0 in states 0 and 1 |
| 4 | tail | 1 | `62` |

Example (D: Operation Guide 2.2.1): `6E 02 23 00 62` = presence, 35 cm.

### 3.6. Type 1 standard report

| Offset | Field | Size | Content | Source |
|---|---|---|---|---|
| 0 | header | 4 | `F4 F3 F2 F1` | C |
| 4 | `len` | u16 | `46 00` (70) | C |
| 6 | type | u8 | `01` | C |
| 7 | state | u8 | reported state, **whole byte** (no mask): 0–3, or 0x10–0x13 when the state is locked by parameter p0 (4.11) | C 0x08006D20 |
| 8 | distance | u16 | averaged distance, cm | C |
| 10 | "Reserved" (PDF) | u16 | detection gate × 70 cm, without averaging; 0 both when there is no target and when the target is in gate 0 | C 0x080070E4 |
| 12 | energies | 16 × u32 | `E[g] × 100`, cut to an integer, for all 16 gates regardless of the min/max gate | C 0x08006D20 |
| 76 | tail | 4 | `F8 F7 F6 F5` | C |

In state 3 (countdown) the energies are a 16-frame average, not the current value (5.6). Example (D: Operation Guide
3.5.4, Hi-Link values):

```
F4 F3 F2 F1 46 00 01 02 69 00 46 00 BC 1B 00 00 66 3B 00 00 0E 0D 00 00 F4 01 00 00
9C 01 00 00 64 00 00 00 64 00 00 00 DF 00 00 00 3C 01 00 00 5C 03 00 00 9C 01 00 00
D8 02 00 00 90 01 00 00 3C 01 00 00 58 02 00 00 84 03 00 00 F8 F7 F6 F5
```

State 2, distance 105 cm, detection gate 1 (70 cm), gate 0: 7100 → E = 71.00 → 20·log10(71.001) = 37.0 dB.

### 3.7. Type 2 engineering report

Undocumented. It is turned on with `0x7A` and the value 2. C 0x08006D20:

| Offset | Field | Size | Content |
|---|---|---|---|
| 0 | header | 4 | `F4 F3 F2 F1` |
| 4 | `len` | u16 | `59 00` (89) |
| 6 | type | u8 | `02` |
| 7 | state | u8 | reported state (as in type 1) |
| 8 | internal state | u8 | `cfg[0]`: 0–3 or 0x10–0x13 (locked) |
| 9 | distance | u16 | averaged, cm |
| 11 | gate × 70 | u16 | as "Reserved" in type 1 |
| 13 | p5 | u8 | farthest gate |
| 14 | p10 | u8 | nearest gate |
| 15 | period p11 | u16 | period of state 0 in ticks of 1/256 s |
| 17 | period p12 | u16 | period from p12 |
| 19 | period p2 | u16 | period of state 2 |
| 21 | p6 | u16 | no-presence time, s |
| 23 | hold timer | u16 | remaining frames of the hold timer (0x20000C0A) |
| 25 | p7 | u16 | duration of state 3 in units of 4 frames |
| 27 | state 3 counter | u16 | 0x20000C0C |
| 29 | 0x20001623 | u8 | meaning unknown (N) |
| 30 | return flag | u8 | 0x20000C09: 1 = presence caught again from state 3 |
| 31 | energies | 16 × u32 | as in type 1 |
| 95 | tail | 4 | `F8 F7 F6 F5` |

Example (made-up energies, factory parameters, state 2):

```
F4 F3 F2 F1 59 00 02 02 02 69 00 46 00 0C 00 00 02 00 02 40 00 28 00 11 00 06 00 00 00
00 00 BC 1B 00 00 66 3B 00 00 0E 0D 00 00 F4 01 00 00 9C 01 00 00 64 00 00 00 64 00
00 00 DF 00 00 00 3C 01 00 00 5C 03 00 00 9C 01 00 00 D8 02 00 00 90 01 00 00 3C 01
00 00 58 02 00 00 84 03 00 00 F8 F7 F6 F5
```

This type is the best tool for testers: the hold timer and the state 3 counter can be seen live.

### 3.8. Type 3 calibration progress

| Offset | Field | Size | Content |
|---|---|---|---|
| 0 | header | 4 | `F4 F3 F2 F1` |
| 4 | `len` | u16 | `03 00` |
| 6 | type | u8 | `03` |
| 7 | progress | u16 | `(int)(frame_counter / (p13 × 4) × 100)`, percent 0–100 |
| 9 | tail | 4 | `F8 F7 F6 F5` |

C 0x08006D20. The PDF says "progress × 100", but the value is a percentage (D: Operation Guide 4.1.2 shows 00, 01,
02, …). Example: `F4 F3 F2 F1 03 00 03 2A 00 F8 F7 F6 F5` = 42 %.

### 3.9. Report rate

Between radar frames the MCU sleeps in STOP mode, and LPTIM wakes it after the period of the current state (C
0x080067B4, 0x080037C8). The period is in ticks of 1/256 s; the frequency parameters are converted through a table (C
0x0800C144, RW 0x20000130):

```
index = (u8)((v / 10 − 0.5) × 2)             v in units of 0.1 Hz
period = [512, 256, 170, 128, 102, 85, 73, 64, 56, 51, 47, 43, 39, 37, 35, 34][index]   (= 512 / (index + 1))
```

Valid for v = 5–80 (0.5–8 Hz in steps of 0.5 Hz). A value above 80 reads outside the table (bytes of the command
table), and a value below 5 gives index 0 (I, behavior of `__aeabi_d2uiz` for a negative number).

| State | Sleep period | Radar measurement | Report | Source |
|---|---|---|---|---|
| 0 empty | from p11 (factory 5 → 512 ticks = 2 s) | every period | every period | C 0x0800BED8, 0x0800C830 |
| 1 check | 0x3D = 61 ticks ≈ 0.238 s | every period | every period | C 0x0800C830 |
| 2 presence | from p2 (factory 40 → 64 ticks = 0.25 s) | every `p2 / p12` periods (factory 8 × 0.25 s = 2 s) | every period; between measurements **the last report is repeated** | C 0x080067B4; I (reading of the loop) |
| 3 countdown | 61 ticks ≈ 0.238 s | every period | every period | C 0x0800C830 |
| locked 0x12 | from p12 | every period | every period | C 0x0800BED8 |
| calibration | 61 ticks | every period | every period (type 3) | C 0x080039A8 |
| config mode | does not sleep | radar stopped | none | C 0x08006014 |

Detail of state 2 (C 0x080067B4): `ratio = p2 / p12` (integer division). After every wake-up a counter goes up; while
`counter mod ratio ≠ 0`, the MCU only sends the last report from the TX buffer again and goes back to sleep. The loop
stops when a byte arrives on the UART, the state is not 2, `p2 = p12`, the state is locked or the report type is 3.
Consequences (I):

- In state 2, with factory settings, 4 reports arrive per second, and 7 of every 8 are copies of the previous one;
  the distance and energies change every 2 s. The host should not treat a repeated frame as a new measurement.
- If `p12 > p2`, `ratio = 0` and the firmware divides by zero; the behavior has not been checked (N). Keep
  `p12 ≤ p2`.
- If `p2` is not an integer multiple of `p12`, the real measurement rate is `p2 / ⌊p2/p12⌋`, and the hold lasts
  shorter than p6 (5.5).

The real period is the sleep period plus the processing and sending time, so the frequencies are a little lower than
the nominal ones (N, measure).

### 3.10. Timing rules

| Rule | Value | Source |
|---|---|---|
| After power-on or reset | wait at least 3 s before the first command; only then does the module initialize the UART | C 0x0800BAD8 |
| One command in flight | send a frame, wait for the ACK | C (the dispatcher works in order; RX buffer 128 B) |
| After an ACK | wait **at least 110 ms** (after sending the ACK the dispatcher waits 100 ms; bytes that arrive in that time pile up in the same RX buffer) | C 0x08004240, I |
| Pause between frames | ≥ 10 ms of silence, so that frames are not joined into one RX block | C 0x0800D3AC |
| Longest run without a pause | ≤ 108 B (the longest valid frame); never > 128 B | C 0x0800A870 |
| Config mode | send the next command within 3 s of the previous ACK | C 0x0800D1B8; D (Operation Guide 2.2.2) |
| ACK timeout on the host | 300–500 ms is reasonable for ordinary commands; a flash write (0x70–0x78, 0x10) takes longer than a read (N, measure) | I |
| After 0x09 + 0xFE | type 3 reports for about `p13 × 0.95` s, then a restart (6.4) and again 3 s of silence | C, I |
| After 0x64 | restart without an ACK (4.22) | C |

### 3.11. Config mode, timeout and wake-up

**Turning on.** Flag 0x200010E0 is set by command 0xFF (C 0x08004E48) and by a wake-up from the UART (C 0x080065D4).
In config mode the radar is stopped (SPI1 deinit), detection and reports stop, and the MCU does not sleep.

**Timeout.** TIM14 is started on 0xFF and on a wake-up; it expires after 3 s (I: at a 48 MHz clock; D: the Operation
Guide says 3 s). Every handler that needs config mode resets the counter (`config_timeout_restart`, C 0x0800D1F0).
Exceptions: 0x60 and 0x61 do not reset it, and **0x65 stops it**, so after 0x65 config mode does not time out (C
0x080066EC). On timeout (C 0x0800A7CE) the firmware clears the flag and starts the radar again, **without an ACK and
without applying the new settings**: new thresholds and parameters take effect only when detection changes state
(5.4), and the detection state is not reset. The clean exit is always 0xFE.

**Wake-up (important for the host).** Outside config mode the MCU sleeps in STOP mode almost all the time, and the
UART is then turned off. Before sleep the RX pin PA3 is set up as EXTI on both edges (C 0x0800752C). When the host
sends anything:

1. The first edge wakes the MCU; the EXTI callback sets flag 0x20001648 and turns the UART on again (C 0x08007F88).
2. While the flag is set, the USART interrupt reads and **drops** the received bytes (C 0x0800D5B0). The frame that
   woke the module is therefore lost.
3. The main loop sees the flag and calls 0x080065D4: it clears the flag, turns on config mode, stops the radar,
   starts TIM14 and **sends an ACK for 0xFF by itself**: `FD FC FB FA 08 00 FF 01 00 00 03 00 80 00 04 03 02 01`.

Consequences (I):

- If the host sends 0xFF first, it gets an ACK that looks normal, although 0xFF was in fact not processed.
- If the host first sends another command (for example 0x73), it gets an ACK for **0xFF**, not for 0x73. The host
  must always start with 0xFF and send the other commands only after that ACK.
- Any noise on the RX line puts the module into config mode and stops the reports for at least 3 s.
- A wake-up sets flag 0x20001620 = 1, so the following ACKs are in the normal form with status.

## 4. Commands

### 4.1. Dispatcher overview

The table is in RAM at 0x20000150, records of 12 B, the end is `0xFFFF` at 0x20000270 (RW image). The dispatcher
0x08004240 looks for the command word in **one** table; IAP records (from 0x20000240) have the handler at +8, and the
others at +4.

| Command | Handler | Name (Hi-Link) | Status in the documents | Config mode | Flash write | Section |
|---|---|---|---|---|---|---|
| 0x00FF | 0x08004E48 | Enable configuration | documented | no | no | [4.2](#42-0x00ff-enable-configuration) |
| 0x00FE | 0x08004EC4 | End configuration | documented | no | no | [4.3](#43-0x00fe-end-configuration) |
| 0x0000 | 0x08004D08 | Read firmware version | documented | no | no | [4.4](#44-0x0000-read-firmware-version) |
| 0x0012 | 0x08004F24 | – | undocumented | yes | no | [4.18](#418-0x0012-engineering-parameters) |
| 0x0001 | 0x08005028 | – | undocumented | yes | no | [4.16](#416-0x0001-radar-register-write) |
| 0x0002 | 0x08004B78 | – | undocumented | yes | no | [4.17](#417-0x0002-radar-register-read) |
| 0x0010 | 0x08005148 | Write serial number | documented | yes | yes (SN page) | [4.5](#45-0x0010-write-serial-number) |
| 0x0011 | 0x08004C88 | Read serial number | documented | yes | no | [4.6](#46-0x0011-read-serial-number) |
| 0x007A | 0x08004D78 | Switch the module output mode | documented | yes | no | [4.7](#47-0x007a-switch-output-mode) |
| 0x0009 | 0x08004D78 | Automatically update the threshold | documented | yes | at the end of calibration | [4.8](#48-0x0009-automatically-update-threshold) |
| 0x0070 | 0x08003BC4 | Write generic parameter | documented (some of the parameters) | yes | yes | [4.9](#49-0x0070-write-generic-parameters) |
| 0x0072 | 0x08003BC4 | Write the trigger threshold | documented | yes | yes | [4.12](#412-0x0072-and-0x0073-trigger-thresholds) |
| 0x0074 | 0x08003BC4 | (User manual: "Write the SNR parameter") | not in V1.00, different in User manual V1.3 | yes | yes | [4.13](#413-0x0074-and-0x0075-state-1-thresholds) |
| 0x0076 | 0x08003BC4 | Write the hold threshold | documented | yes | yes | [4.14](#414-0x0076-and-0x0077-hold-thresholds) |
| 0x0078 | 0x08003BC4 | – | undocumented | yes | yes | [4.15](#415-0x0078-and-0x0079-state-3-thresholds) |
| 0x0071 | 0x0800468C | Read common parameter | documented | yes | no | [4.10](#410-0x0071-read-generic-parameters) |
| 0x0073 | 0x0800468C | Read trigger threshold | documented | yes | no | [4.12](#412-0x0072-and-0x0073-trigger-thresholds) |
| 0x0075 | 0x0800468C | (User manual: "Read the SNR parameter") | as 0x74 | yes | no | [4.13](#413-0x0074-and-0x0075-state-1-thresholds) |
| 0x0077 | 0x0800468C | Read the hold threshold | documented | yes | no | [4.14](#414-0x0076-and-0x0077-hold-thresholds) |
| 0x0079 | 0x0800468C | – | undocumented | yes | no | [4.15](#415-0x0078-and-0x0079-state-3-thresholds) |
| 0x0065 | 0x080066EC | (tool: "Get Firmware Information") | undocumented | yes | no | [4.20](#420-0x0065-iap-read-chip-id) |
| 0x0061 | 0x0800668C | – | undocumented | yes | no | [4.21](#421-0x0061-iap-read-flag) |
| 0x0060 | 0x08006640 | – | undocumented | yes | no | [4.19](#419-0x0060-iap-readiness-query) |
| 0x0064 | 0x08006744 | – | undocumented | yes | **erases** | [4.22](#422-0x0064-iap-erase-and-restart) |

No other commands exist in V1.1.1 (C: the table ends at 0x20000270). The record `{0x01, 0x04, 0}` at 0x2000027C is
after the end of the table and the dispatcher does not see it.

### 4.2. 0x00FF Enable configuration

Documented. Does not need config mode. C 0x08004E48.

Request:

| Field | Size | Value |
|---|---|---|
| command | u16 | `FF 00` |
| value | u16 | `01 00` (PDF: "Command value 0x0001") |

ACK (when `len` ≥ 3):

| Field | Size | Value |
|---|---|---|
| status | u16 | `00 00` (always) |
| protocol version | u16 | `03 00` (PDF: "protocol version") |
| buffer size | u16 | `80 00` (128, size of the RX buffer) |

What it does: sets config mode, restarts TIM14, stops the radar (SPI1 deinit) and initializes SPI2. The value from
the payload is stored in 0x20001620 and selects the ACK form for all following commands (3.2); the value 0 or a frame
without a value (`len` = 2) give the old form without status and an ACK with only the command word. The detection
state does not change.

Example:

```
→ FD FC FB FA 04 00 FF 00 01 00 04 03 02 01
← FD FC FB FA 08 00 FF 01 00 00 03 00 80 00 04 03 02 01
```

The same ACK also arrives when the module enters config mode by itself after a wake-up (3.11).

### 4.3. 0x00FE End configuration

Documented. Does not need config mode. C 0x08004EC4.

Request: only the command `FE 00`. ACK: status `00 00` (always).

What it does:

1. Clears config mode and stops TIM14.
2. If the report type is 3 (after 0x09 or 0x7A with 3): calls 0x0800BB38 and **starts calibration** (6.2).
3. Otherwise calls `apply_radar_mode_config(state, 1)` (C 0x0800BED8): if the state is not locked (p0), **detection
   goes back to state 0** (empty), loads the 0x72 thresholds, computes `maxGate`/`minGate`, clears the history, the
   MTI background, the distance and the hold timer, and writes the radar registers again.
4. Starts receiving from the radar again.

Consequence for the host (C, I): after every config session the report drops to "nobody" until detection goes through
states 0 → 1 → 2 again (typically 0.5–3 s with factory parameters). OT2 drops at the same time.

Example:

```
→ FD FC FB FA 02 00 FE 00 04 03 02 01
← FD FC FB FA 04 00 FE 01 00 00 04 03 02 01
```

### 4.4. 0x0000 Read firmware version

Documented. **Does not need config mode** (but outside it the module usually sleeps, 3.11). Restarts TIM14. C
0x08004D08, constant at 0x0800ED38.

ACK in the normal form (5 words):

| Field | Size | Value | Name in the User manual |
|---|---|---|---|
| status | u16 | `00 00` | – |
| device type | u16 | `00 80` (0x8000) | "Equipment type" |
| version type | u16 | `00 00` | "Version type" |
| major | u16 | `01 00` | "Major version" |
| minor | u16 | `01 00` | "Minor version" |
| patch | u16 | `01 00` | "Patch version" |

In the old form (0x20001620 = 0) the ACK carries only `major, minor, patch` without status (`len` = 8), as in the PDF
V1.00.

Example:

```
→ FD FC FB FA 02 00 00 00 04 03 02 01
← FD FC FB FA 0E 00 00 01 00 00 00 80 00 00 01 00 01 00 01 00 04 03 02 01
```

### 4.5. 0x0010 Write serial number

Documented. Needs config mode. C 0x08005148, 0x0800CC84, 0x08005254.

Request:

| Field | Size | Value |
|---|---|---|
| length | u16 | 1–32 (PDF: 8) |
| serial number | `length` | ASCII or any bytes |

Check: `length` ≤ 32, otherwise status 1. Length 0 does not change the SN in RAM, but the page is still rewritten with
the existing SN. The firmware does not check whether the payload really holds `length` bytes; a shorter payload
writes the leftover bytes from the receive buffer (I). After the write it erases page 0x0800FB80 and writes the
length and 32 B (8 words).

Factory SN when the page is empty: `ICL_LP` + two zero bytes, length 8 (C 0x080051E4). The Hi-Link tool and the User
manual give the default SN `12345678` (D); this is not a value from the firmware.

Example (made-up SN):

```
→ FD FC FB FA 0C 00 10 00 08 00 31 32 33 34 35 36 37 38 04 03 02 01
← FD FC FB FA 04 00 10 01 00 00 04 03 02 01
```

### 4.6. 0x0011 Read serial number

Documented. Needs config mode. C 0x08004C88, the ACK is built by 0x08006C0C (always with status, regardless of
0x20001620).

ACK:

| Field | Size | Value |
|---|---|---|
| status | u16 | 0 or 1 |
| length | u16 | SN length |
| serial number | `length` | bytes |

ACK `len` = `6 + length`. Outside config mode the ACK is `04 00 11 01 01 00` (status 1, no length).

Example (made-up SN):

```
→ FD FC FB FA 02 00 11 00 04 03 02 01
← FD FC FB FA 0E 00 11 01 00 00 08 00 31 32 33 34 35 36 37 38 04 03 02 01
```

### 4.7. 0x007A Switch output mode

Documented (values 0 and 1). Needs config mode. C 0x08004D78.

Request:

| Field | Size | Value |
|---|---|---|
| word 1 | u16 | must be `00 00`, otherwise status 1 |
| type | u16 | 0 minimal, 1 standard, 2 engineering, 3 calibration on 0xFE; the low byte is used |
| word 3 | u16 | `00 00` (the PDF sends it; the firmware does not read it) |

Checks: the length is not checked; there is no range check of the type (values 4–255 give the standard format with
that value in the type byte, 3.4). The type applies at once to the following reports (which arrive only after leaving
config mode). **The type is not stored in flash**: after every boot, restart after calibration or 0x64 the module
sends the minimal report (C 0x0800AD44).

Type 3 through 0x7A starts calibration on 0xFE with the stored factors p3, p8 and p13 (I, the same path as 0x09).

Example (standard report):

```
→ FD FC FB FA 08 00 7A 00 00 00 01 00 00 00 04 03 02 01
← FD FC FB FA 04 00 7A 01 00 00 04 03 02 01
```

### 4.8. 0x0009 Automatically update threshold

Documented. Needs config mode. C 0x08004D78.

Request (`len` must be exactly 8, otherwise status 1):

| Field | Size | Written to | Factory |
|---|---|---|---|
| trigger factor | u16 (the low byte is used) | p3 (0x200014F0) | 2 |
| retention factor | u16 (low byte) | p8 (0x200014F2) | 1 |
| scan time | u16, seconds | p13 (0x200014F4) | 120 |

It also sets the report type to 3. **Calibration does not start at once**, but on 0xFE (4.3). The ACK is a plain
status, not progress (the PDF says "Return value: 2 bytes (progress ×100)"; the capture in Operation Guide 4.1.2 shows
a plain ACK). The factors are written to RAM; they go to flash only at the end of calibration together with the
thresholds. There is no range check; p13 = 0 gives a division by zero in the progress calculation and ends
calibration on the first frame (I, N).

The details of the process are in [section 6](#6-calibration-0x09).

Example:

```
→ FD FC FB FA 08 00 09 00 02 00 01 00 78 00 04 03 02 01
← FD FC FB FA 04 00 09 01 00 00 04 03 02 01
→ FD FC FB FA 02 00 FE 00 04 03 02 01
← FD FC FB FA 04 00 FE 01 00 00 04 03 02 01
← F4 F3 F2 F1 03 00 03 00 00 F8 F7 F6 F5   … up to 100 %, then restart
```

### 4.9. 0x0070 Write generic parameters

Documented (p2, p5, p6, p10, p11, p12). Needs config mode and `len` ≥ 8. C 0x08003BC4.

Request: `{ parameter word u16 | value u32 } × N`, `N = (len − 2) / 6`.

Processing (C):

- The records are processed in order. For each one the RAM is changed at once.
- Unknown parameter word (> 0x0D): status 1 at once, **without saving to flash**; the records before it are already
  changed in RAM and will be saved only on the next successful write. After an error, read the state with 0x71.
- After a successful loop the whole working structure (0x2000149C, 92 B) is saved to flash: 7 pages are erased, even
  when the value does not change.
- The new settings take effect on detection after 0xFE (or on the next state change, 5.4).
- The ranges and checks per parameter are in [4.11](#411-parameters-p0-to-p13).

The order of p10 and p5 matters: every write of p5 or p10 is checked against the **current** value of the other one
(4.11). So always write **p10 before p5**. The official example writes p5 and then p10, which gives a wrong result
when the range is made smaller.

Example (factory values of p10, p5, p6, p2, p12, p11; order p10 before p5):

```
→ FD FC FB FA 26 00 70 00 0A 00 00 00 00 00 05 00 0C 00 00 00 06 00 28 00 00 00
  02 00 28 00 00 00 0C 00 05 00 00 00 0B 00 05 00 00 00 04 03 02 01
← FD FC FB FA 04 00 70 01 00 00 04 03 02 01
```

### 4.10. 0x0071 Read generic parameters

Documented. Needs config mode and `len` ≥ 4. C 0x0800468C.

Request: `{ parameter word u16 } × N`, `N = (len − 2) / 2`. ACK: status + `{ value u32 } × N`.

- The values are read **from flash** (a copy on the stack), not from RAM; since every write is saved at once, the
  difference cannot be seen, except after a 0x70 stopped by an error or after 0x09 before the end of calibration (I).
- p0 returns the **current detection state** `cfg[0]` (0–3 or 0x10–0x13), not the written value.
- p2 is read as u32 from a u16 field; the upper 2 bytes are padding (0 in practice, I).
- Unknown word: status 1, no data.
- **At most 16 words per request.** The local buffer has 40 u16 words; a request with 22 or more words overwrites a
  counter on the stack (C disasm 0x0800468C: buffer sp+0x28, 0x50 B, counter sp+0x7C). Above 29 words the ACK is not
  sent at all (3.3).

Example (all 14 parameters, factory values, state 0):

```
→ FD FC FB FA 1E 00 71 00 00 00 01 00 02 00 03 00 04 00 05 00 06 00 07 00 08 00 09 00
  0A 00 0B 00 0C 00 0D 00 04 03 02 01
← FD FC FB FA 3C 00 71 01 00 00 00 00 00 00 04 00 00 00 28 00 00 00 02 00 00 00 02 00
  00 00 0C 00 00 00 28 00 00 00 06 00 00 00 01 00 00 00 01 00 00 00 00 00 00 00 05 00
  00 00 05 00 00 00 78 00 00 00 04 03 02 01
```

### 4.11. Parameters p0 to p13

`pN` is the parameter word of command 0x70/0x71. All fields are in the working structure 0x2000149C (except p0) and
are stored in flash. C 0x08003BC4 (write), 0x0800468C (read), 0x0800AD44 (factory values).

| p | Word | Name (Hi-Link) | Meaning from the code | Field | Written as | Factory | Validation in the firmware | Recommended range |
|---|---|---|---|---|---|---|---|---|
| p0 | 0x00 | – | State lock (test). 0x10–0x13: detection stays in state 0–3, the state machine does not run. A value with upper nibble 0: normal operation. A read returns the current state. | `cfg[0]` 0x200000D8 (RAM only) | u8 | 0 | upper nibble 0 → 0; anything else is written; on 0xFE everything except 0x11/0x12/0x13 becomes 0x10 | 0 or 0x10–0x13 |
| p1 | 0x01 | – | Range extension in state 0: `maxGate = p5 + p1` (at most 16); for p5 < 3 it is `p5 + 1` | +0x43 | u8 | 4 | none | 0–16 |
| p2 | 0x02 | Frequency of status reporting | report rate in state 2, 0.1 Hz | +0x50 (u16) | low byte | 40 (4 Hz) | none; only the low byte | 5–80, ≥ p12 |
| p3 | 0x03 | (tool: trigger coefficient) | dB that calibration adds for array 0x72 | +0x54 | u8 | 2 | none | 0–10 |
| p4 | 0x04 | – | dB that calibration adds for array 0x74 | +0x55 | u8 | 2 | none | 0–10 |
| p5 | 0x05 | Detect the farthest distance gate | farthest gate (exclusive: gates `< p5`) | +0x42 | u8 | 12 | if p5 ≤ p10: p10 = 0 → p5 = 1; p10 = 16 → p10 = 15, p5 = 16; otherwise p5 = p10 + 1. **No upper limit** | 1–16 |
| p6 | 0x06 | Unmanned delay time | no-presence time, s (hold timer, 5.5) | +0x40 | u8 | 40 | none (document: 10–120) | 10–120 |
| p7 | 0x07 | – | duration of state 3 in units of 4 frames | +0x41 | u8 | 6 | none | 3–30 (I) |
| p8 | 0x08 | (tool: hold coefficient) | dB that calibration adds for array 0x76 | +0x56 | u8 | 1 | none | 0–10 |
| p9 | 0x09 | – | dB that calibration adds for array 0x78 | +0x57 | u8 | 1 | none | 0–10 |
| p10 | 0x0A | Detect the nearest distance gate | nearest gate | +0x44 | u8 | 0 | the same correction as for p5; **no upper limit** | 0–15, < p5 |
| p11 | 0x0B | Response speed (5 Normal / 10 Fast); User manual also "Trigger refresh rate" | measurement rate in state 0, 0.1 Hz | +0x48 | u32 | 5 (0.5 Hz) | none | 5–80 |
| p12 | 0x0C | Frequency of distance reporting | measurement rate in state 2 and base of the hold timer, 0.1 Hz | +0x4C | u32 | 5 (0.5 Hz) | none | 5–80, ≤ p2, divisor of p2 |
| p13 | 0x0D | (tool: scan time) | calibration duration, s | +0x58 | u16 | 120 | none | 10–600 (I) |

Notes (C, I):

- `maxGate` > 16 (p5 > 16 in states 1–3, or p10 > 15 which raises p5) reads energies and thresholds outside the
  arrays of 16 elements. The host must validate `0 ≤ p10 < p5 ≤ 16`.
- p11, p12 and p2 outside 5–80 give a wrong period (3.9).
- p12 = 0: the hold timer becomes 1 frame (C 0x0800E154) and the state 2 loop divides by zero (N).
- p6 = 0: the hold timer is 0, so state 2 goes to 3 on the first frame without a target (C 0x0800C9DC). The Operation
  Guide says that the minimum is 10 s; the firmware does not enforce it.
- p0 is not stored in flash; after a restart it is 0.

### 4.12. 0x0072 and 0x0073 trigger thresholds

Documented. Need config mode. Write C 0x08003BC4 (`len` ≥ 8), read C 0x0800468C (`len` ≥ 4).

Array 0x72 (0x2000149C, 16 × u8, dB) is active in **state 0** (empty, waiting for the first motion).

Write: `{ gate u16 | threshold u32 } × N`, `N = (len − 2) / 6`. Only the low byte of the threshold is written (0–255
dB, no range check; the tool allows 10–95). Gate ≥ 16 is silently skipped. After the loop it is saved to flash, even
when no gate was valid. Read: `{ gate u16 } × N`; ACK `{ threshold u32 } × N`, returns 0 for gate ≥ 16; at most 16
gates per request (4.10).

The longest valid frame of the protocol is a write of all 16 gates: 108 B.

Example of writing the factory values:

```
→ FD FC FB FA 62 00 72 00 00 00 30 00 00 00 01 00 2A 00 00 00 02 00 24 00 00 00 03 00
  22 00 00 00 04 00 20 00 00 00 05 00 1F 00 00 00 06 00 1F 00 00 00 07 00 1F 00 00 00
  08 00 1F 00 00 00 09 00 1F 00 00 00 0A 00 1F 00 00 00 0B 00 1F 00 00 00 0C 00 1F 00
  00 00 0D 00 1F 00 00 00 0E 00 1F 00 00 00 0F 00 1F 00 00 00 04 03 02 01
← FD FC FB FA 04 00 72 01 00 00 04 03 02 01
```

Example of reading:

```
→ FD FC FB FA 22 00 73 00 00 00 01 00 02 00 03 00 04 00 05 00 06 00 07 00 08 00 09 00
  0A 00 0B 00 0C 00 0D 00 0E 00 0F 00 04 03 02 01
← FD FC FB FA 44 00 73 01 00 00 30 00 00 00 2A 00 00 00 24 00 00 00 22 00 00 00 20 00
  00 00 1F 00 00 00 1F 00 00 00 1F 00 00 00 1F 00 00 00 1F 00 00 00 1F 00 00 00 1F 00
  00 00 1F 00 00 00 1F 00 00 00 1F 00 00 00 1F 00 00 00 04 03 02 01
```

### 4.13. 0x0074 and 0x0075 state 1 thresholds

Undocumented in protocol V1.00. User manual V1.3 (7.3.10) describes 0x74/0x75 as "SNR" thresholds of gates 8–15 of
the old firmware; in V1.1.1 it is a separate array (C). Format, checks and flash as for 0x72/0x73.

Array 0x74 (0x200014AC) is active in **state 1** (candidate check, 4 chirps, ≈ 5.7 s). Factory: `43 40 35 35 33 33
30 30 30 30 30 30 30 30 30 30` dB.

Example (factory values):

```
→ FD FC FB FA 62 00 74 00 00 00 2B 00 00 00 01 00 28 00 00 00 02 00 23 00 00 00 03 00
  23 00 00 00 04 00 21 00 00 00 05 00 21 00 00 00 06 00 1E 00 00 00 07 00 1E 00 00 00
  08 00 1E 00 00 00 09 00 1E 00 00 00 0A 00 1E 00 00 00 0B 00 1E 00 00 00 0C 00 1E 00
  00 00 0D 00 1E 00 00 00 0E 00 1E 00 00 00 0F 00 1E 00 00 00 04 03 02 01
← FD FC FB FA 04 00 74 01 00 00 04 03 02 01
→ FD FC FB FA 22 00 75 00 00 00 01 00 02 00 03 00 04 00 05 00 06 00 07 00 08 00 09 00
  0A 00 0B 00 0C 00 0D 00 0E 00 0F 00 04 03 02 01
← FD FC FB FA 44 00 75 01 00 00 2B 00 00 00 28 00 00 00 23 00 00 00 23 00 00 00 21 00
  00 00 21 00 00 00 1E 00 00 00 1E 00 00 00 1E 00 00 00 1E 00 00 00 1E 00 00 00 1E 00
  00 00 1E 00 00 00 1E 00 00 00 1E 00 00 00 1E 00 00 00 04 03 02 01
```

### 4.14. 0x0076 and 0x0077 hold thresholds

Documented. Format, checks and flash as for 0x72/0x73.

Array 0x76 (0x200014BC) is active in **state 2** (presence): every frame with a target above this array renews the
hold timer. In V1.1.1 the hold is an **absolute** threshold in dB, in the same format as trigger (the example in the
PDF with the values 15 and 9 matches the old, relative reading). Factory: `45 42 36 33 32 28 28 28 28 28 28 28 28
28 28 28` dB.

Example (factory values):

```
→ FD FC FB FA 62 00 76 00 00 00 2D 00 00 00 01 00 2A 00 00 00 02 00 24 00 00 00 03 00
  21 00 00 00 04 00 20 00 00 00 05 00 1C 00 00 00 06 00 1C 00 00 00 07 00 1C 00 00 00
  08 00 1C 00 00 00 09 00 1C 00 00 00 0A 00 1C 00 00 00 0B 00 1C 00 00 00 0C 00 1C 00
  00 00 0D 00 1C 00 00 00 0E 00 1C 00 00 00 0F 00 1C 00 00 00 04 03 02 01
← FD FC FB FA 04 00 76 01 00 00 04 03 02 01
→ FD FC FB FA 22 00 77 00 00 00 01 00 02 00 03 00 04 00 05 00 06 00 07 00 08 00 09 00
  0A 00 0B 00 0C 00 0D 00 0E 00 0F 00 04 03 02 01
← FD FC FB FA 44 00 77 01 00 00 2D 00 00 00 2A 00 00 00 24 00 00 00 21 00 00 00 20 00
  00 00 1C 00 00 00 1C 00 00 00 1C 00 00 00 1C 00 00 00 1C 00 00 00 1C 00 00 00 1C 00
  00 00 1C 00 00 00 1C 00 00 00 1C 00 00 00 1C 00 00 00 04 03 02 01
```

### 4.15. 0x0078 and 0x0079 state 3 thresholds

Undocumented. Format, checks and flash as for 0x72/0x73.

Array 0x78 (0x200014CC) is active in **state 3** (countdown to absence). It is compared with the energy averaged over
up to 16 frames, only on gates below 8 and with the condition `Ē ≥ 10` (5.6). It decides whether a still person
brings the sensor back to presence. Factory: `42 38 29 28 28 25 25 25 25 25 25 25 25 25 25 25` dB.

Example (factory values):

```
→ FD FC FB FA 62 00 78 00 00 00 2A 00 00 00 01 00 26 00 00 00 02 00 1D 00 00 00 03 00
  1C 00 00 00 04 00 1C 00 00 00 05 00 19 00 00 00 06 00 19 00 00 00 07 00 19 00 00 00
  08 00 19 00 00 00 09 00 19 00 00 00 0A 00 19 00 00 00 0B 00 19 00 00 00 0C 00 19 00
  00 00 0D 00 19 00 00 00 0E 00 19 00 00 00 0F 00 19 00 00 00 04 03 02 01
← FD FC FB FA 04 00 78 01 00 00 04 03 02 01
→ FD FC FB FA 22 00 79 00 00 00 01 00 02 00 03 00 04 00 05 00 06 00 07 00 08 00 09 00
  0A 00 0B 00 0C 00 0D 00 0E 00 0F 00 04 03 02 01
← FD FC FB FA 44 00 79 01 00 00 2A 00 00 00 26 00 00 00 1D 00 00 00 1C 00 00 00 1C 00
  00 00 19 00 00 00 19 00 00 00 19 00 00 00 19 00 00 00 19 00 00 00 19 00 00 00 19 00
  00 00 19 00 00 00 19 00 00 00 19 00 00 00 19 00 00 00 04 03 02 01
```

### 4.16. 0x0001 radar register write

Undocumented, engineering. Needs config mode. C 0x08005028 (disasm).

Request:

| Field | Size | Content |
|---|---|---|
| sel | u16 | shifted left by 1 and passed on as a "device address"; the SPI functions do not use it. For `sel << 1 = 0x40` the empty function 0x0800BDD0 is also called |
| records | `{ reg u8, padding u8, value u16 } × N` | `N = (len − 4) / 4` |

For each record: write `{reg, hi, lo}` over SPI2, a 10 ms pause, read of the register and comparison with the written
value. If any of them differs, the status is 1 (processing goes on). The ACK has no data.

Persistence (I): the registers from the radar init table (0x0800EDE0/0x0800EF48 + 0x0800F0B0/0x0800F0D0) are written
again on 0xFE, on a state change and after every wake-up (C 0x080067B4, 0x0800BED8). A write through 0x01 therefore
lasts only until the table is written again. An SPI transfer error stops the firmware in an endless loop and prints
`PY32_SPI_Write_Regs Error` (C 0x0800ABC0).

Do not use without the ICL1112 register map. Format example (made-up register and value):

```
→ FD FC FB FA 08 00 01 00 20 00 10 00 34 12 04 03 02 01
← FD FC FB FA 04 00 01 01 00 00 04 03 02 01
```

### 4.17. 0x0002 radar register read

Undocumented, engineering, **broken in V1.1.1**. Needs config mode. C 0x08004B78 (disasm).

Request:

| Field | Size | Content |
|---|---|---|
| sel | u16 | as for 0x01, not used |
| registers | `{ reg u8, padding u8 } × N` | `N = (len − 4) / 2`; check `N < 501` |

Intent: an ACK with `{ value u16 } × N`. Real behavior (C disasm 0x08004BFE–0x08004C46): the read values are written
at the address of the **variable** that holds the output buffer pointer (sp+0x28), not into the buffer. So:

- The ACK holds N words of leftover data from buffer 0x200010E4 (the rest of the previous ACK), not the register
  values.
- For N ≥ 3 local variables are overwritten, for N ≥ 5 the pointer to the input frame (the next indexes are read from
  a wrong address), and for N ≥ 11 also the return address: a HardFault and a lock-up are expected (I).

Do not use. Format example (N = 1; the ACK holds leftover bytes, made up here):

```
→ FD FC FB FA 06 00 02 00 20 00 10 00 04 03 02 01
← FD FC FB FA 06 00 02 01 00 00 34 12 04 03 02 01
```

### 4.18. 0x0012 engineering parameters

Undocumented. Needs config mode. C 0x08004F24.

Request: `{ id u16 | value u32 } × N`, `N = (len − 2) / 6`; the low 16 bits of the value are written to
`g_eng_params[id]` (0x200016F0, 3 × u16) for `id` 0, 1, 2. Any other `id` gives status 1, but processing goes on. Not
stored in flash. Nothing in the application reads these three words (C: the only references are in the handler), so
the command has no visible effect (I).

Example (made-up value):

```
→ FD FC FB FA 08 00 12 00 00 00 10 00 00 00 04 03 02 01
← FD FC FB FA 04 00 12 01 00 00 04 03 02 01
```

### 4.19. 0x0060 IAP readiness query

Undocumented; the first step of an update in the Hi-Link tool (D: User manual 4.7 and Operation Guide 3.4 describe
only the steps in the tool, and the command order is from the analysis, revision 4). Needs config mode, does not
restart TIM14. C 0x08006640.

The IAP ACK (C 0x0800AC20) always has a status and 4 B of data:

| Field | Size | Value |
|---|---|---|
| status | u16 | 0 in config mode, 1 outside it |
| value | u32 | 2 in config mode, 0 outside it |

The request payload is not read.

```
→ FD FC FB FA 02 00 60 00 04 03 02 01
← FD FC FB FA 08 00 60 01 00 00 02 00 00 00 04 03 02 01
```

### 4.20. 0x0065 IAP read chip ID

Undocumented; the "Get Firmware Information" step in the tool (I). Needs config mode. **Stops TIM14**, so config mode
does not time out by itself after it (C 0x080066EC). Returns the u32 word at 0x1FFF0E00 (C 0x080082E0); whether this
is a unique chip ID or a model ID has not been checked (N). The tool shows "Device ID", 0x41503430 in the capture (D:
Operation Guide 3.4).

Defect (C disasm 0x08006732): the handler does not write the ACK length to 0x20000DD8, so the dispatcher sends the new
ACK with **the length of the previous reply**. After 0xFF or 0x60 (both 18 B) the length matches by chance; after a
longer ACK the host gets extra leftover bytes, and after a shorter one a cut frame. Always send 0x65 right after 0x60
or 0xFF.

```
→ FD FC FB FA 02 00 65 00 04 03 02 01
← FD FC FB FA 08 00 65 01 00 00 78 56 34 12 04 03 02 01      (made-up ID)
```

### 4.21. 0x0061 IAP read flag

Undocumented. Needs config mode. C 0x0800668C, 0x0800751E.

It only reads the word at 0x0800F400 and returns bit 0 as u32. The application never writes this word; only 0x64
erases it (after an erase it is 0xFFFFFFFF, so bit 0 = 1). The bootloader probably sets it; the meaning (for example
"App0/App1" from the tool) has not been found (N).

```
→ FD FC FB FA 02 00 61 00 04 03 02 01
← FD FC FB FA 08 00 61 01 00 00 01 00 00 00 04 03 02 01      (example value)
```

### 4.22. 0x0064 IAP erase and restart

Undocumented; the last step before sending a new image in the Hi-Link tool (I). C 0x08006744, 0x0800B4BC.

- In config mode: erases 0x0800F400 (1 page) and **the whole parameter flash** 0x0800F800–0x0800FB7F (7 pages), then
  does SYSRESETREQ (AIRCR = 0x05FA0004). **No ACK arrives.**
- Outside config mode: ACK with status 1, no data.

The serial number (0x0800FB80) stays. If the application starts after the restart, `load_default_thresholds` finds
empty flash, loads the factory thresholds and parameters and saves them at once (C 0x0800AD44). **Whether the
bootloader starts the application or waits for new firmware after the flag 0x0800F400 is erased has not been
checked** (N, the bootloader is not in the .bin file); see 7.5.

```
→ FD FC FB FA 02 00 64 00 04 03 02 01
   (in config mode: no reply; restart)
← FD FC FB FA 04 00 64 01 01 00 04 03 02 01      (outside config mode)
```

## 5. Gates and detection

### 5.1. Gate and distance

- The radar gives 16 range bins per chirp; the firmware calls them gates 0–15 (C 0x0800D230).
- Gate g matches the distance `g × 70 cm` (C 0x080070E4). Gate 0 is 0 cm, gate 12 is 840 cm.
- The display in the tool "maximum distance 8.4 m" = p5 = 12 (D: Operation Guide 3.2.2, "only multiples of 0.7 m").

### 5.2. Energy and dB

Processing chain (C, details in the analysis, sections 3 and 14): ICL1112 → 16 complex bins (I/Q int16, big-endian)
per chirp → MTI removal of the static background (`bg = x/2^k + bg·(2^k − 1)/2^k`, k = 3 in states 0–2, k = 6 in
state 3) → coherent averaging of the chirps → amplitude `E = sqrt(re² + im²)`.

| Quantity | Formula | Source |
|---|---|---|
| Energy in the report | `v = (uint32)(E × 100)` | C 0x08006D20 |
| Energy on the host | `E = v / 100` | – |
| dB for comparison with the threshold | `dB = 20 · log10(E + 0.001)` | C 0x0800B4EC, 0x0800CDBC |
| Target condition in a gate | `dB ≥ threshold[g]` (threshold u8, dB) | C |
| Lowest value | `v = 0` → −60 dB; `v ≤ 100` → ≤ 0 dB | – |

A host that computes `20·log10(v/100 + 0.001)` gets **the same** quantity that the firmware compares with the
thresholds. The first frame after every state change has all energies 0 in states 0 and 2 (MTI reset, one chirp), and
weakened energies in states 1 and 3 (analysis 14.2); such a frame should not be treated as a measurement.

### 5.3. Nearest and farthest gate

`cfg` (0x200000D8) holds `minGate` (+8) and `maxGate` (+6, exclusive). C 0x0800BED8, 0x0800C830:

| State | `minGate` | `maxGate` |
|---|---|---|
| 0 | p10 | `p5 + p1`, at most 16; for p5 < 3: `p5 + 1` |
| 1, 2, 3 | p10 | p5 (state 3 also at most 8) |

State 1 still looks at **all 16 gates** (5.6), but goes to state 2 only if the target is at a gate `< p5`.

Short range (p5 < 3): in the locked states 0x11, 0x12 and 0x13 the thresholds of gates 0–5 are lowered by 6 dB
(state 1) or 5 dB (states 2 and 3), and special values are written to the radar registers 0x77, 0x70, 0x6D and 0x2F
(C 0x0800E000, 0x080055E0). In normal operation 0xFE always returns state 0, and a state change copies the array
without the correction, so the threshold correction in practice applies only in the locked states (C, I).

### 5.4. Four threshold arrays

| Array | Command | RAM | Active in state | Energy it is compared with | Calibration |
|---|---|---|---|---|---|
| trigger | 0x72 / 0x73 | 0x2000149C | 0 empty | current, 1 chirp, k = 3 | max + p3 |
| (state 1) | 0x74 / 0x75 | 0x200014AC | 1 check | average of chirps 1–3, k = 3 | max + p4 |
| hold | 0x76 / 0x77 | 0x200014BC | 2 presence | current, 1 chirp, k = 3 | max + p8 |
| (state 3) | 0x78 / 0x79 | 0x200014CC | 3 countdown | 16-frame average, k = 6 | max + p9 |

Detection reads only the copy of the active array at 0x20000D3C. Copying (C 0x0800C830, 0x0800E000):

- on every state change, from the array of the new state;
- on 0xFE and at boot, from the array of state 0 (or of the locked state).

So a threshold write takes effect only after 0xFE or when detection enters that state the next time; a config mode
timeout (3.11) copies nothing.

### 5.5. State machine

C 0x0800C9DC (transitions) and 0x0800C830 (parameters of the new state).

```
               target (any gate)              target at gate < p5, while counter < 24
 ┌──────────┐ ─────────────────────▶ ┌──────────┐ ─────────────────────────────▶ ┌────────────┐
 │0 EMPTY   │                        │1 CHECK   │                                │2 PRESENCE  │◀┐ target:
 │N=1, p11  │ ◀───────────────────── │N=4, 61 t │                                │N=1, p2/p12 │─┘ T = p6·p12/10
 └──────────┘ counter = 24 and (no   └──────────┘                                └────────────┘
      ▲       target or gate ≥ p5)                                                      │ T = 0
      │                                                                                 ▼
      │            p7·4 frames, no target            ┌──────────────────┐   target (after 8 frames)
      └───────────────────────────────────────────── │3 COUNTDOWN       │ ─────────▶ 2 (flag 0x20000C09 = 1)
                                                     │N=4, 61 t, k = 6  │
                                                     └──────────────────┘
```

| State | Report | OT2 | Entry | Exit |
|---|---|---|---|---|
| 0 | 0 | low | boot, 0xFE, from 1 or 3 | target → 1 |
| 1 | 1 | low | from 0 | the counter goes up to 24; target at gate < p5 while the counter is < 24 → 2; on the 24th frame without a target or with a target ≥ p5 → 0; a target after the 24th frame keeps state 1 |
| 2 | 2 or 3 | high | from 1, from 3 | target → T = `p6 × p12 / 10` frames (at least 1, 0 for p6 = 0); no target T − 1, at 0 → 3 |
| 3 | 2 or 3 | high | from 2 | target (with the conditions of 5.6) → 2 and flag = 1; `p7 × 4` frames without a target → 0 |

- Reported state (C 0x080070E4): internal 2 or 3 → 3 is reported if flag 0x20000C09 = 1, otherwise 2. The flag is set
  on the return 3 → 2, and cleared on the first target in state 2 or on entry to state 0. **The countdown (state 3)
  cannot be seen in the report.**
- Locked state (p0 = 0x1X): the machine does not run, `0x1X` is reported (the minimal frame masks it to 0–3).
- Factory durations (I, from 3.9): state 1 at most 24 × 0.238 s ≈ 5.7 s; hold T = 40 × 0.5 = 20 frames of state 2,
  and a state 2 frame lasts `p2/p12 = 8` periods of 0.25 s, so the hold lasts ≈ 40 s = p6; state 3 is 24 frames
  ≈ 5.7 s. From the last motion to the report "nobody" about p6 + 5.7 s pass. **Not measured** (N; report type 2
  shows T and the state 3 counter).
- An unknown state (not 0–3 and not locked) prints `========= Error State =========` on the UART and stops the
  firmware (C 0x0800C9DC, 0x0800CDBC).

### 5.6. Detection rules per state

C 0x0800CDBC (`detect_target`) and 0x0800B4EC. The result is `{detected, gate}`; the **first** gate that meets the
condition is taken (the nearest), not the strongest.

| State | Gates | Condition |
|---|---|---|
| 0 and 2 | `minGate … maxGate − 1` | `dB(E[g]) ≥ threshold[g]` and local maximum: `E[g] ≥ E[g−1]` and `E[g] ≥ E[g+1]`; at `minGate` only the right neighbor, at `maxGate − 1` only the left one |
| 1 | all 16 | `dB(E[g]) ≥ threshold[g]`, without neighbors and without the min/max gate |
| 3 | `minGate … min(maxGate, 8) − 1` | no detection in the first 8 frames after entry; then `Ē = Σ(last ≤ 16 frames) / 16`, `dB(Ē[g]) ≥ threshold[g]`, local maximum as above and `Ē[g] ≥ 10` (20 dB) |

In state 3 the division is by 16 even when there are fewer than 16 frames, so the average grows step by step after
the warm-up. The edge of the right neighbor is checked against `maxGate − 1`, not against 7, so for `maxGate` > 8
gate 7 also looks at gate 8 (C).

### 5.7. Distance calculation

C 0x080070E4, 0x0800AE20, 0x0800B1F0.

- "Reserved"/raw field: `detection gate × 70`.
- States 0 and 1: distance 0, the history is cleared.
- First frame of state 2 after state 1: `gate × 70` goes into the history, without interpolation.
- Otherwise, when there is a target, parabolic peak interpolation over the output energies `y₋ = E[g−1]`,
  `y₀ = E[g]`, `y₊ = E[g+1]`:

  ```
  δ = (y₊ − y₋) / (2 · (2·y₀ − y₋ − y₊))
  d = (g + δ) × 70 cm          (cut to an integer)
  ```

  At `minGate` `y₋ = y₀`, at `maxGate − 1` `y₊ = y₀`; a target at gate 0 on the edge gives 35 cm. In state 3 the
  averaged energies are used.
- The value goes into a history of 10 × u16 (shift, 0x20001484). `distance_average` is reported: for n < 5 a plain
  average; for n ≥ 5 sorting and the average of the middle 3–4 values (n < 9) or 5–6 (n ≥ 9).
- State 2 or 3 without a target: the history does not change, the last averaged distance is repeated.
- Locked states: 0x10 and 0x13 give 0; 0x11 and 0x12 `gate × 70` without interpolation, and without a target the last
  value is repeated.
- If the history is empty in state 2 or 3, the firmware prints a Chinese text ("no valid data for averaging the
  distance") and stops (C, string at 0x0800F179).

### 5.8. Setting the gates from the host

Recommendations (I, from 5.3–5.6):

1. Range: set p10 and then p5 (4.9). `p5 = ceil(range_cm / 70)`, at most 16. Factory 12 (8.4 m); the User manual
   says that the real range is about 8 m.
2. p1 (factory 4) extends the "wake-up" in state 0 beyond p5. If false wake-ups come from far away, lower p1; the
   confirmation into state 2 needs a gate < p5 anyway.
3. Change the thresholds based on energies measured in an empty room: standard report (type 1), a few minutes, the
   maximum per gate in dB, then threshold = maximum + 2–3 dB for 0x72, + 1–2 dB for 0x76 (the same principle as
   calibration, 6.3). To follow state 3, use type 2 (the internal state can be seen).
4. Gates outside the range do not need to be touched (detection does not look at them, except state 1, which does not
   confirm a target ≥ p5 anyway).
5. After a write, always send 0xFE; expect a short "nobody" (4.3).
6. Do not write to flash periodically: every command 0x70–0x78 erases 7 pages. Read before writing (0x71/0x73/…) and
   write only real changes.
7. False alarms caused by a fan or a curtain: raise the thresholds of that gate in 0x72 and 0x74. Losing a still
   person: lower 0x76 and 0x78 for those gates or raise p6 (D: Operation Guide 4.2 gives the same direction).

## 6. Calibration 0x09

### 6.1. Calibration parameters

| Parameter | Source of the value | Factory | Effect |
|---|---|---|---|
| p3 trigger factor | 0x09 (word 1) or 0x70 | 2 | dB above the maximum for 0x72 |
| p8 retention factor | 0x09 (word 2) or 0x70 | 1 | dB above the maximum for 0x76 |
| p13 scan time | 0x09 (word 3) or 0x70 | 120 s | number of frames = `p13 × 4` |
| p4 | only 0x70 | 2 | dB above the maximum for 0x74 |
| p9 | only 0x70 | 1 | dB above the maximum for 0x78 |
| p7 | only 0x70 | 6 | reset period of the k = 6 background: `p7 × 4` frames |

### 6.2. Frame-by-frame flow

C 0x08004D78, 0x08004EC4, 0x0800BB38, 0x080039A8, 0x0800B80C, 0x08007588, 0x080052EC.

1. `0xFF` → `0x09` (ACK status 0): writes p3, p8, p13 to RAM and report type 3.
2. `0xFE`: the type is 3, so 0x0800BB38 clears the buffers, the frame counter 0x20000DDA and the backgrounds, loads
   the radar configuration for 4 chirps and starts the radar again. Detection and the state machine do not run while
   calibration lasts.
3. Every radar frame (period 61 ticks ≈ 0.238 s; the MCU sleeps between frames):
   - frame counter + 1;
   - three energies: `E_A` (chirp 0, MTI k = 3, as states 0/2), `E_C` (average of chirps 1–3, k = 3, as state 1),
     `E_B` (16-frame average of chirps 1–3, k = 6, as state 3; after 8 warm-up frames);
   - from the 24th frame (counter ≥ 24) the maximum per gate is kept: `max_A`, `max_C`, `max_B`;
   - a type 3 report with the progress is sent (3.8).
4. When the counter is ≥ `p13 × 4`: the thresholds are computed (6.3), then saving and restart (6.4).

The firmware counts 4 frames per second, but in reality there are ≈ 4.2, so the scan lasts ≈ 95 % of the set time
(120 s → ≈ 114 s) (I).

### 6.3. Threshold formula

C 0x080052EC:

```
dB(x) = (int)(20 · log10(x + 0.001) + 0.5)          rounding
if max ≤ 1.0 (raw ≤ 100):  max = 100 + rand() % 10     → ≈ 40–41 dB
0x72[g] = dB(max_A[g]) + p3
0x76[g] = dB(max_A[g]) + p8
0x74[g] = dB(max_C[g]) + p4
0x78[g] = dB(max_B[g]) + p9
```

The result is written as u8 without a range check (overflow above 255 is not prevented, I). A gate without any
energy gets ≈ 40–41 dB + factor, not a low value.

### 6.4. End, flash and restart

After the calculation: the maximums are cleared, the whole working structure (thresholds + p0–p13 without p0) is
saved to flash, a 10 ms pause and **SYSRESETREQ** (C 0x080084E8 → 0x0800B4D0). The last type 3 report carries 100 %.
After the restart: 3 s of silence, minimal report, config mode off, state 0.

Stopping calibration (I): `0xFF` (stops the radar) → `0x7A` with 0 or 1 → `0xFE`. The thresholds do not change,
because they are written only at the end. Turning off the power also stops calibration (type 3 is not stored). If
after 0x09 config mode is left to time out without 0xFE, calibration starts without the preparation from step 2 (the
counter and buffers are not cleared); the behavior has not been checked (N).

### 6.5. What the host does before and after

Before:

1. The room is empty, with no motion in range during the whole scan (D: User manual 4.5, Operation Guide 4.1.1).
2. Optionally write p4, p9, p7 through 0x70 (0x09 changes only p3, p8, p13).
3. If you want to compare the result, read all four arrays (0x73, 0x75, 0x77, 0x79).

During:

4. `0xFF` → `0x09` → `0xFE`; follow type 3; send nothing (every byte wakes the module and puts it into config mode,
   3.11).
5. Timeout: `p13 × 1.1 s` plus 5 s.

After:

6. Recognize the end by 100 % followed by a stop of the reports (restart), then minimal reports.
7. Wait ≥ 3 s, then `0xFF` → `0x7A` (set back the type the driver uses) → optionally read the new thresholds →
   `0xFE`.

## 7. Factory state

### 7.1. What is stored where

| Data | Location | Persistence | Goes back to factory |
|---|---|---|---|
| 4 threshold arrays (0x72/0x74/0x76/0x78) | flash 0x0800F804 (working copy 0x2000149C) | flash | 0x64, update, SWD erase, or explicit write |
| p1–p13 | flash 0x0800F844–0x0800F85F | flash | the same |
| Length header (0x5C) | flash 0x0800F800 | flash | 0xFFFFFFFF = empty → factory values at boot |
| p0 (state lock) | RAM 0x200000D8 | until restart | restart |
| Report type (0x7A) | RAM 0x20000CD4 | until restart | restart (0 = minimal) |
| Radar registers (0x01) | ICL1112 | until the table is written again | 0xFE, state change, wake-up |
| Engineering parameters (0x12) | RAM 0x200016F0 | until restart | restart |
| Serial number | flash 0x0800FB80 | flash | not restored, not even by 0x64 |
| IAP flag | flash 0x0800F400 | flash | erased by 0x64 |

C 0x0800AD44, 0x0800529C, 0x08005254, 0x08006744. **Turning off the power does not restore the factory thresholds.**

### 7.2. Factory values

Thresholds (dB), read from the RW image 0x200000F0 (the order of the rows in the table is not the order of the
arrays; C 0x0800AD44):

| Gate | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 0x72 trigger (row 3, 0x20000120) | 48 | 42 | 36 | 34 | 32 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 |
| 0x74 state 1 (row 0, 0x200000F0) | 43 | 40 | 35 | 35 | 33 | 33 | 30 | 30 | 30 | 30 | 30 | 30 | 30 | 30 | 30 | 30 |
| 0x76 hold (row 1, 0x20000100) | 45 | 42 | 36 | 33 | 32 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 |
| 0x78 state 3 (row 2, 0x20000110) | 42 | 38 | 29 | 28 | 28 | 25 | 25 | 25 | 25 | 25 | 25 | 25 | 25 | 25 | 25 | 25 |

Parameters (C 0x0800AD44):

| p0 | p1 | p2 | p3 | p4 | p5 | p6 | p7 | p8 | p9 | p10 | p11 | p12 | p13 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 0 (RAM) | 4 | 40 | 2 | 2 | 12 | 40 | 6 | 1 | 1 | 0 | 5 | 5 | 120 |

Other: report type 0, SN `ICL_LP\0\0` (only if the SN page is empty).

The 0x72 and 0x76 values match the capture of tool V1.3.0.1 in Operation Guide 3.3 (D).

### 7.3. Restore methods

From the safest:

| # | Method | What it restores | Risk |
|---|---|---|---|
| 1 | Update with the official `HLK-LD2410S(new_1.1.1).bin` through the Hi-Link tool (V1.3.0.1) | the tool itself sends 0x60 → 0x65 → 0x61 → 0x64 and writes the image; at the first boot the parameter flash is empty → all factory values; the SN stays | the lowest; needs the Windows tool and a UART adapter (I: command order from the analysis, D: procedure in the tool) |
| 2 | Explicit writes: `0xFF` → `0x70` (p1–p13) → `0x72`, `0x74`, `0x76`, `0x78` → `0xFE` | everything from flash except the header; p0 and the report type are restored by a restart | low; 5 flash erases; frames in 7.4 |
| 3 | `0xFF` → `0x64` | erases the parameters and the IAP flag, restart; if the application starts, factory values | **the bootloader may stay in update mode** (7.5) |
| 4 | SWD through J1: erase only 0x0800F800–0x0800FB7F (7 pages) | the same as 3, without touching the IAP flag and the SN | needs an SWD programmer with PY32 support; a wrong erase destroys the application or the bootloader |

Calibration (0x09) does not restore the factory state; it gives thresholds for the current surroundings.

### 7.4. Frames for method 2

After every command wait for an ACK with status 0 and ≥ 110 ms, but in total less than 3 s between commands (3.10).

1. Enable configuration (ACK `FD FC FB FA 08 00 FF 01 00 00 03 00 80 00 04 03 02 01`):

   ```
   FD FC FB FA 04 00 FF 00 01 00 04 03 02 01
   ```

2. Parameters p10, p5, p1, p2, p3, p4, p6, p7, p8, p9, p11, p12, p13 (90 B; p10 before p5, 4.9):

   ```
   FD FC FB FA 50 00 70 00 0A 00 00 00 00 00 05 00 0C 00 00 00 01 00 04 00 00 00 02 00
   28 00 00 00 03 00 02 00 00 00 04 00 02 00 00 00 06 00 28 00 00 00 07 00 06 00 00 00
   08 00 01 00 00 00 09 00 01 00 00 00 0B 00 05 00 00 00 0C 00 05 00 00 00 0D 00 78 00
   00 00 04 03 02 01
   ```

   ACK: `FD FC FB FA 04 00 70 01 00 00 04 03 02 01`

3. Array 0x72: the frame from [4.12](#412-0x0072-and-0x0073-trigger-thresholds).
4. Array 0x74: the frame from [4.13](#413-0x0074-and-0x0075-state-1-thresholds).
5. Array 0x76: the frame from [4.14](#414-0x0076-and-0x0077-hold-thresholds).
6. Array 0x78: the frame from [4.15](#415-0x0078-and-0x0079-state-3-thresholds).
7. Check: 0x71 (all 14) and 0x73/0x75/0x77/0x79 (ACKs from 4.10 and 4.12–4.15; p0 returns the current state).
8. End configuration: `FD FC FB FA 02 00 FE 00 04 03 02 01`.
9. If the module was in a locked state (p0) or in report type ≠ 0, turn off the power or send
   `0xFF` → `0x70` with p0 = 0 and `0x7A` with the wanted type → `0xFE`.

### 7.5. Risks

- **0x64 and the bootloader (N).** 0x64 erases the IAP flag 0x0800F400, which the application only reads. The
  bootloader is not in the .bin file, so it is not known whether, after the flag is erased, it starts the application
  or waits for a new image. If it waits, the module sends no reports until firmware is loaded with the Hi-Link tool.
  Check: after `0xFF` → `0x64` wait 5 s and watch whether minimal reports `6E … 62` arrive (or `F4 F3 F2 F1` if the
  type had been changed, which should not happen after a restart); then `0xFF` → `0x73`. Do not do this on your only
  unit without the Hi-Link tool at hand.
- **Flash wear.** Method 2 erases the parameter flash 5 times. Do not run it automatically on every host start.
- **Partial write.** If config mode is interrupted (timeout, wake-up, power loss) in the middle of method 2, a mix
  stays in flash; repeat the whole procedure. A power loss during an erase can leave an empty header (factory values
  at boot) or damaged data (N).
- **Frames longer than 100 B** (0x70 with 13 parameters is 90 B, arrays 108 B): send them in one piece, with no other
  bytes before and after, with a pause (8.1).

## 8. Known defects and recommendations for the host

### 8.1. Firmware defects

| # | Defect | Consequence | Source | Workaround |
|---|---|---|---|---|
| D1 | The RX ISR writes into a 128 B buffer without a bounds check; the write index is right after the buffer | a run > 128 B without a 10 ms pause overwrites the index and the RX state; the module ignores commands until the power is turned off (no watchdog) | C 0x0800A870 (analysis 10) | one command in flight, pauses ≥ 10 ms, never > 108 B without a pause; recovery only by turning off the power |
| D2 | Bytes that arrive while the dispatcher waits 100 ms after an ACK pile up in the same RX buffer | two long frames sent quickly can go over 128 B (D1) | C 0x08004240, I | after an ACK wait ≥ 110 ms |
| D3 | A wake-up from the UART drops the frame and only turns on config mode with an ACK for 0xFF | the first command after idle is lost; any noise stops the reports for ≥ 3 s | C 0x08007F88, 0x0800D5B0, 0x080065D4 | always start with 0xFF and wait for the ACK; keep the RX line steadily high |
| D4 | Config mode times out after 3 s without notice and without applying the settings | the host thinks it is in config mode, but gets status 1 or a wake-up; written thresholds do not take effect until a state change | C 0x0800A7CE | commands < 3 s apart; always end with 0xFE; after status 1 repeat 0xFF |
| D5 | 0x65 stops the config mode timer and sends an ACK with the length of the previous reply | config mode stays on forever (the radar is stopped) until 0xFE arrives; ACK of wrong length | C disasm 0x080066EC | send 0x65 only after 0x60 or 0xFF and always end with 0xFE |
| D6 | 0x02 writes the results to the stack instead of the buffer | wrong data, for N ≥ 5 stack corruption, for N ≥ 11 probably a HardFault | C disasm 0x08004B78 | do not use 0x02 |
| D7 | 0x71–0x79 with ≥ 22 words overwrites a counter on the stack | wrong ACK or stack corruption | C disasm 0x0800468C | at most 16 words per request |
| D8 | Every write 0x70–0x78 erases 7 flash pages, even when nothing changes | flash wear | C 0x0800529C | write only changes; do not write on every host boot |
| D9 | No range check for p2, p5, p10, p11, p12, p13 and the thresholds | reads outside the arrays (p5 > 16), wrong periods, division by zero (p12 > p2, p13 = 0) | C 0x08003BC4, I | validation on the host (4.11) |
| D10 | Frame with `len` = 0 | the parser writes up to the next 118 bytes as payload, and the 119th byte lands on its own state variable | C disasm 0x08004454 (u16 counter at 0x200008D8, state at 0x200008D6), I | never send `len` = 0 |
| D11 | `printf` errors go to the same UART: `========= Error State =========`, `PY32_SPI_Read_Regs Error`, `PY32_SPI_Write_Regs Error`, `hspi->ErrorCode = %d`, `Error: unsupport dataType`, `Error: dataLen is too long` and the Chinese message about distance | the host receives ASCII; after most of these messages the firmware stays in an endless loop | C 0x0800DE80 and the call sites | the host parser must skip bytes outside frames; after such text turn off the power |
| D12 | 0xFE always returns detection to state 0 | a short "nobody" after every config session | C 0x0800BED8 | avoid needless config sessions; in the host logic ignore a presence drop right after 0xFE |
| D13 | In state 2 the same report is repeated between measurements | 7 of 8 reports are copies (factory) | C 0x080067B4, I | do not compute movement speed from consecutive state 2 reports |
| D14 | No watchdog, the HardFault handler is empty | every lock-up is permanent until the power is turned off | C 0x0800AB38 | module power through a switch that the host controls |

### 8.2. Recommendations for the host driver

1. **Start:** after power-on wait ≥ 3 s. Do not send commands until the first report is seen or 3.5 s have passed.
2. **Entering config:** send 0xFF with the value `01 00`, wait for the ACK `FF 01`. If an ACK for 0xFF arrives instead
   of one for another command, it is a wake-up (3.11): repeat the command. Accept a 0xFF ACK also when the host sent
   nothing (noise).
3. **Sequence:** one command, ACK, pause ≥ 110 ms, next command, in total < 3 s between two commands. Always end with
   0xFE, also after an error.
4. **Timeout and retry:** with no ACK within 500 ms repeat 0xFF and then the command; after three failures conclude
   that the module is locked up (D1) and turn off the power if possible.
5. **Report parser:** sync on `F4 F3 F2 F1` or `6E`, check `len` (3, 70 or 89) and the tail; skip ASCII text and
   ACK frames; accept states 0x10–0x13 in the standard frame.
6. **Energies:** `dB = 20·log10(v/100 + 0.001)`; ignore a frame with all energies 0 after a state change.
7. **Writing settings:** read, compare, write only the differences; p10 before p5; validate the ranges from 4.11;
   after 0xFE expect a presence drop.
8. **Report type:** after every module restart (detected by minimal frames or by 3 s of silence) set 0x7A again if
   the driver uses the standard or engineering report.
9. **Calibration:** the procedure from 6.5; send nothing during calibration.
10. **Do not use** 0x01, 0x02, 0x12 and the IAP commands in a production driver.

## 9. Differences between the documentation and the firmware

| # | Document | What it says | What firmware V1.1.1 does | Source |
|---|---|---|---|---|
| R1 | Protocol V1.00, 2.2.3 | "Every other command works only after 0xFF" | 0x0000 and 0xFE also work without config mode | C 0x08004D08, 0x08004EC4 |
| R2 | Protocol V1.00, 2.2.2 | version ACK `08 00 00 01` + 3 words, without status | this is the old form (after 0xFF with value 0); after the documented 0xFF with `01 00` the ACK is `0E 00` with status, type 0x8000, version type 0 and 1.1.1 (as User manual 7.3.1, except the patch number) | C 0x08004D08, 0x08006AA0 |
| R3 | Protocol V1.00, 2.2.1 and 2.2.9 | values in the text `00 00 00 01 00 00`, `00 02`, `00 01`, `00 78` | the text is byte-reversed; the bytes in the frame table are correct (`00 00 01 00 00 00`, `02 00 01 00 78 00`) | C |
| R4 | Protocol V1.00, 2.2.9 | the 0x09 ACK is "progress ×100" | the ACK is a plain status; progress arrives in type 3 reports, as a percentage 0–100, not ×100; calibration starts only on 0xFE | C 0x08004D78, 0x08006D20; D (Operation Guide 4.1.2) |
| R5 | Protocol V1.00, 2.1 | "Reserved Bits" 2 B in the standard report | detection gate × 70 cm | C 0x080070E4 |
| R6 | Protocol V1.00, 2.1 | three report types | type 2 also exists (engineering, 89 B) | C 0x08006D20 |
| R7 | Protocol V1.00, 2.2.10 and 2.2.11 | threshold list `[50, 46, 34, 32, …]` | the bytes of the same example do not match the list (gate 2 is 0x2E = 46, gate 10 is 0x20 = 32, gates 11–15 are 0x1E = 30); both differ from the factory values | D (the conversion notes the difference), C (factory 7.2) |
| R8 | Protocol V1.00, 2.2.12 | hold example 15 and 9 dB | hold is an absolute threshold, 28–45 dB at the factory; 15/9 matches the old relative reading | C 0x0800AD44 |
| R9 | Protocol V1.00, 2.2.7, table 2-2 | p6 10–120 s, p5 1–16, p10 0–16, frequencies 0.5–8 Hz | the firmware does not check the range (except the p5/p10 relation) | C 0x08003BC4 |
| R10 | Protocol V1.00, 2.2.7 | the example writes p5 and then p10 | the order matters; p10 should be written first (4.9) | C |
| R11 | Protocol V1.00, 2.2.7 | example "status reporting frequency 0.5 Hz" | factory p2 is 40 (4 Hz); D: Operation Guide 2.3.1 shows 4.0 Hz | C 0x0800AD44 |
| R12 | Protocol V1.00 | no 0x74/0x75, 0x78/0x79, 0x01, 0x02, 0x12, 0x60–0x65, p0, p1, p3, p4, p7, p8, p9, p13 | they exist | C (table 0x20000150) |
| R13 | User manual V1.3, table 5-2 | parameter word 0x0B listed twice ("Trigger refresh rate" 0.5–8 Hz and "Response speed" 5/10), 0x0C as "Maintain refresh rate" | 0x0B is one parameter: measurement rate in state 0 in 0.1 Hz (5 and 10 are just two values); 0x0C is p12 | C 0x08003BC4, 0x0800C830 |
| R14 | User manual V1.3, 7.3.8 and 7.3.10 | 0x72: words 0–7 trigger, 8–15 hold for gates 0–7; 0x74: "SNR" for gates 8–15 | in V1.1.1 the word is the gate number 0–15, and 0x72/0x74/0x76/0x78 are four arrays, one per state (the old description applies to firmware V1.0.1/V1.1.0, D: Operation Guide 3.1) | C 0x08003BC4 |
| R15 | User manual V1.3, 7.2 | report with 34 B "Reserved" | V1.1.1 has the minimal and standard report (protocol V1.00) | C |
| R16 | User manual V1.3, 7.3.3 and 7.3.6 | 0xFE: request and ACK swapped; command word "0x7000", "0x7100" | correct is 0x00FE / 0x0070 / 0x0071 (bytes `FE 00`, `70 00`, `71 00`) | C |
| R17 | User manual V1.3, 4.2 | default SN 12345678 | the firmware writes `ICL_LP\0\0` when the SN page is empty; 12345678 is probably written at the factory or a value from the tool (N) | C 0x080051E4 |
| R18 | User manual V1.3, table 2-1 and ch. 1 | motion range 10 m (table) and 8 m (text) | the firmware has 16 gates (11.2 m), factory p5 = 12 (8.4 m) | C |
| R19 | Operation Guide 3.5.4 | threshold in dB = `10·log10(M)`, M = raw u32 value | the firmware compares `20·log10(M/100 + 0.001)`; for example M = 7100: document 38.5 dB, firmware 37.0 dB; M = 65536: 48.2 against 56.3 dB | C 0x0800B4EC |
| R20 | Operation Guide 3.2.4 | "15 gates of 0.7 m, 10.5 m in total" | 16 gates (0–15) | C |
| R21 | Operation Guide 2.3.1 | hold in the capture: `45 42 33 32 28 …` | the factory hold is `45 42 36 33 32 28 …` (the same document shows the correct values in 3.3) | C, D |
| R22 | Operation Guide 3.3.4 | "at least 10 s, limited by the algorithm" | p6 can be 0–255; 0 shortens the hold to one frame | C 0x0800E154 |
| R23 | Operation Guide 2.2.2 | after 0xFF the reports stop | correct; in addition, any byte (not only 0xFF) puts the module into config mode from sleep | C 0x080065D4 |
| R24 | Protocol V1.00, 2.2.3 | 0xFF ACK: "buffer size 0x80" | correct: the RX buffer is 128 B, but without a bounds check (D1) | C |
| R25 | User manual 4.3, Operation Guide | trigger "detects motion", hold "static energy" | all four arrays are compared with the same energy; they differ by the state in which they apply and by the way of averaging (5.4) | C |

## 10. Open questions and checks on a device

| # | Question | How to check |
|---|---|---|
| O1 | Does the bootloader start the application after 0x64 | `0xFF` → `0x64`, wait 5 s, watch the reports; or read the bootloader over SWD (0x08000000–0x08002BFF) and analyze it |
| O2 | Real frequencies (48 MHz clock, LSI 32 kHz) and config mode duration (3 s) | logic analyzer on OT1: spacing of the reports in state 0 (expected ≈ 2 s), time from the 0xFF ACK until the reports start again without 0xFE |
| O3 | Repetition of reports in state 2 and hold duration | type 2, a person stands and then leaves; count identical frames and measure the time to state 0 (expected ≈ p6 + 5.7 s) |
| O4 | Behavior with `p12 > p2` (division by zero) | write p2 = 5, p12 = 10 on a test module and watch state 2 |
| O5 | Loss of the first command on wake-up | send 0x73 from idle; an ACK for 0xFF is expected |
| O6 | Lock-up hypothesis (D1) | send 200 B without a pause, then 0xFF; no reply is expected until the power is turned off |
| O7 | Persistence of thresholds | 0x72 → turn off the power → 0x73 (the changed value is expected) |
| O8 | Calibration | after 100 % a restart and a minimal report; empty gates ≈ 41–42 dB in 0x72 |
| O9 | What 0x20001623 in type 2 is and what flag 0x0800F400 means | follow type 2 through all states; read 0x61 before and after an update |
| O10 | Meaning of the radar registers (tables 0x0800EDE0, 0x0800EF48, 0x0800F0B0, 0x0800F0D0) and role of PA12 | ICL1112 register map from Iclegend; measure the ICL1112 current together with PA12 |
| O11 | Is the word at 0x1FFF0E00 unique per chip | 0x65 on two modules |
| O12 | Behavior when config mode times out after 0x09 without 0xFE | test module, type 2 and 3 reports |
| O13 | Electrical properties of the TX pin (open-drain with pull-up) | oscilloscope on OT1, edges at 115200 |
| O14 | Number of flash erase cycles of the PY32F030 | Puya datasheet |
