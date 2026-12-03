# Iclegend ICL1112: the radar chip inside the HLK-LD2410S

What the LD2410S firmware V1.1.1 tells us about the Iclegend **ICL1112** 24 GHz radar SoC, its link to the MCU, its
registers and how a host can reach it through the LD2410S UART protocol. Public information about the chip is added and
marked as such.

- Firmware: `HLK-LD2410S(new_1.1.1).bin`, MCU Puya PY32F030K28 (Cortex-M0+), image base 0x08002C00.
- Code sources: `decompiled/c/ld2410s_fw_v1.1.1.c`, `decompiled/c/py32f0xx_hal_*.c`,
  `decompiled/fw_disasm_functions.txt`, and the raw image (tables dumped with a small Python script).
- File paths in backticks are relative to [`doc/ld2410s/firmware/`](../../firmware/).
- Companion documents: [LD2410S-protocol-v1.1.1.md](../../firmware/LD2410S-protocol-v1.1.1.md) (UART protocol),
  [LD2410S-firmware-analysis.md](../../firmware/LD2410S-firmware-analysis.md) (signal chain, detection), [CLAUDE.md](../../firmware/CLAUDE.md).
- Written 2 Dec 2026. No ICL1112 datasheet or register map is publicly available (searched 2 Dec 2026), so all
  register names below are guesses unless marked otherwise.
- 3 Dec 2026: Iclegend lists a datasheet (Rev. 1.4) and application notes, but only through a sample request; the
  public vendor documents found (Iclegend brochure, Ai-Thinker Rd-03L_V2 module documents) are in [md/](md/), indexed
  in [../README.md](../README.md).

## Contents

- [1. Certainty markers](#1-certainty-markers)
- [2. Summary](#2-summary)
- [3. Chip identity and role](#3-chip-identity-and-role)
  - [3.1. What the ICL1112 does and what the MCU does](#31-what-the-icl1112-does-and-what-the-mcu-does)
  - [3.2. Public specifications](#32-public-specifications)
  - [3.3. Other products with the ICL1112](#33-other-products-with-the-icl1112)
- [4. Hardware interface](#4-hardware-interface)
  - [4.1. Two SPI links](#41-two-spi-links)
  - [4.2. Control link: SPI2 master](#42-control-link-spi2-master)
  - [4.3. Data link: SPI1 slave with DMA](#43-data-link-spi1-slave-with-dma)
  - [4.4. Other signals: PA12, interrupts, timers](#44-other-signals-pa12-interrupts-timers)
- [5. SPI transaction format](#5-spi-transaction-format)
  - [5.1. Register write and read](#51-register-write-and-read)
  - [5.2. Data packets on the data link](#52-data-packets-on-the-data-link)
  - [5.3. Stream format registers](#53-stream-format-registers)
- [6. Start-up, measurement cycle and sleep](#6-start-up-measurement-cycle-and-sleep)
  - [6.1. Boot](#61-boot)
  - [6.2. One measurement](#62-one-measurement)
  - [6.3. When the register tables are written](#63-when-the-register-tables-are-written)
- [7. Register tables](#7-register-tables)
  - [7.1. How the tables are stored and selected](#71-how-the-tables-are-stored-and-selected)
  - [7.2. Full table](#72-full-table)
  - [7.3. What the differences tell us](#73-what-the-differences-tell-us)
  - [7.4. Register guesses](#74-register-guesses)
- [8. Data readout and range gates](#8-data-readout-and-range-gates)
- [9. Talking to the ICL1112 through the LD2410S UART protocol](#9-talking-to-the-icl1112-through-the-ld2410s-uart-protocol)
  - [9.1. Overview](#91-overview)
  - [9.2. Enter and leave config mode](#92-enter-and-leave-config-mode)
  - [9.3. 0x0001 register write with verify](#93-0x0001-register-write-with-verify)
  - [9.4. 0x0002 bulk register read (broken)](#94-0x0002-bulk-register-read-broken)
  - [9.5. 0x0012 engineering parameters](#95-0x0012-engineering-parameters)
  - [9.6. Report type 2](#96-report-type-2)
  - [9.7. Limits and timing](#97-limits-and-timing)
  - [9.8. Worked example](#98-worked-example)
  - [9.9. Risks and a safe procedure](#99-risks-and-a-safe-procedure)
- [10. Error strings and failure behaviour](#10-error-strings-and-failure-behaviour)
- [11. Open questions and checks on a device](#11-open-questions-and-checks-on-a-device)
- [12. Sources](#12-sources)

## 1. Certainty markers

| Marker | Meaning |
|---|---|
| **HW** | Verified on hardware (a module with firmware 1.1.1). |
| **SA** | Static analysis: seen in the pseudo-C or the disassembly; the firmware address follows. |
| **INF** | Inference: derived from several code places, from PY32 HAL conventions or from arithmetic; not seen in one line. |
| **WEB** | Public online source (listed in [12](#12-sources)); not checked against this module. |
| **DOC** | Hi-Link documentation in `doc/md/`. |

Nothing about the ICL1112 itself has been measured on a device yet. Only the UART-side facts listed in
[CLAUDE.md](../../firmware/CLAUDE.md#verified-on-hardware) are **HW**.

## 2. Summary

- The ICL1112 is a 24 GHz 1T1R (one transmit, one receive) FMCW radar SoC. It does the RF part, the ADC and the range
  FFT, and sends **16 complex range bins per chirp** to the MCU. The MCU does no FFT. (SA 0x0800D230, WEB)
- The MCU talks to it over **two separate SPI links** (SA 0x08005E30, 0x080093B0):
  - **SPI2, MCU is master**: register access, 3-byte frames `{reg, hi, lo}` for a write and `{reg|0x80, 0, 0}` for a
    read, 16-bit big-endian values, SPI mode 0, about 3 MHz.
  - **SPI1, MCU is slave**: the ICL1112 pushes data packets `AA … 55` of 72 bytes (16 × I/Q int16 big-endian), received
    by circular DMA into a ping-pong buffer.
- **PA12** probably switches the radar off between measurements: high while the MCU sleeps, low 1.6 ms before the
  registers are written again (SA 0x080067B4, INF purpose).
- The firmware holds **82 register writes** in two table pairs: one for the 1-chirp states (0 and 2), one for the
  4-chirp states (1 and 3). They differ only in registers **0x44, 0x0D and 0x33** (chirp count). Four registers
  (0x77, 0x70, 0x6D, 0x2F) get other values when the farthest gate p5 < 3. (SA 0x080055E0, tables at 0x0800EDE0,
  0x0800EF48, 0x0800F0B0, 0x0800F0D0)
- The whole table is sent to the chip **after every wake-up**, that is before every measurement, and also on 0xFE
  (End configuration). A register written by the host lasts at most until then. (SA 0x080067B4, 0x08004EC4)
- From the host: **0x01** writes registers and reports whether each read-back matches; **0x02** (read) is broken in
  V1.1.1 and returns old buffer contents, not register values. There is **no working way to read a register** over
  UART in V1.1.1; 0x01 gives one bit (match or no match) per register. (SA 0x08005028, 0x08004B78)
- The default serial number `ICL_LP` (SA 0x080051E4) and the list of host parameters match Iclegend's XenD106L low-power
  reference design. The LD2410S firmware is very likely based on Iclegend's reference code. (INF, WEB)

## 3. Chip identity and role

### 3.1. What the ICL1112 does and what the MCU does

| Task | Done by | Certainty |
|---|---|---|
| 24 GHz chirp generation, TX, RX, mixing | ICL1112 | WEB, DOC (User manual: "FMCW") |
| ADC sampling and range FFT | ICL1112 | INF: the MCU receives complex range bins and has no FFT code (SA 0x0800D230; the CMSIS code in the image is only `arm_cmplx_mag_f32`) |
| Packets of 16 complex bins per chirp, over SPI | ICL1112 | SA 0x08006094, 0x0800D230 |
| Chirp count, timing and RF settings | ICL1112, set by the MCU through registers | SA 0x080055E0, INF (meaning) |
| Background removal (MTI), coherent average, magnitude | MCU | SA 0x0800D8A8, 0x0800AF80, 0x0800B80C |
| Thresholds per gate, state machine, distance | MCU | SA 0x0800CDBC, 0x0800C9DC, 0x080070E4 |
| Power gating, sleep timing (LPTIM), UART protocol | MCU | SA 0x080067B4, 0x080037C8 |

The ICL1112 public material also lists an on-chip DSP with CFAR (constant false alarm rate detection) and I2C/SPI/UART
interfaces (WEB). The LD2410S does not use the on-chip detection: it uses only the range bins.

The signal chain after the bins is described in [LD2410S-firmware-analysis.md, section 3](../../firmware/LD2410S-firmware-analysis.md#3-signal-processing-chain-from-radar-to-energy).

### 3.2. Public specifications

From an Iclegend product presentation (PDF on elecfans.com, May 2025, slide "ICL1112") and from iclegend.com. These
values are for the chip, not measured on this module. (WEB)

| Item | Value | Source |
|---|---|---|
| Architecture | 24 GHz, 1T1R, fully integrated CMOS SoC: 1 TX, 1 RX, ADC, PLL, DSP, PMIC (power management) | slides, iclegend.com |
| RF band | 24–25 GHz (chip); the LD2410S uses 24–24.25 GHz, sweep bandwidth 0.25 GHz (DOC: User manual table 2-1) | slides, DOC |
| TX output power | 12 dBm | slides |
| Chirp slope | up to 20 MHz/µs (as read from the slide; the slide text is partly lost) | slides |
| PLL phase noise | −97 dBc @ 1 MHz offset | slides |
| ADC | 2.5 MHz, 16 bit | slides |
| On-chip processing | DSP, CFAR | slides |
| Host interfaces | I2C, SPI, UART | slides |
| Supply | 3.0–3.6 V | slides |
| Current | 55 µA at 0.3 % duty cycle (slides); "about 50 µA typical, 60 µA for the whole module" (XenD106L news) | slides, iclegend.com |
| Package | QFN32, 4 mm × 4 mm | slides |
| Related chips | ICL1122 (24 GHz 1T2R, 70 µA); S3KM111L (24 GHz FMCW SoC, up to 1 GHz bandwidth, QFN32) | slides, zeptobars |

The slide also shows "0.045 … @250 MHz", ">150" and "10 dB" next to the ICL1112, but the text around these numbers is
lost in the PDF, so their meaning is unknown (WEB, not usable).

### 3.3. Other products with the ICL1112

| Product | Notes | Source |
|---|---|---|
| Iclegend XenD106L | Battery-powered human presence reference design, 20 × 20 mm board, 4 m static and 6 m motion range, trigger within 250 ms, "minimal" protocol (state + distance) and "standard" protocol (with energy), configurable range, report rate and trigger thresholds | WEB (iclegend.com news 48) |
| Iclegend DEV102 | Development board, ICL1112 with a Cortex-M4 MCU, 25 × 25 mm | WEB (iclegend.com) |
| Ai-Thinker Rd-03L, Rd-03L_V2 | 24 GHz low-power presence modules; the V2 guide lists the same host parameters as the LD2410S: distance report rate 1–8 Hz, status rate a multiple of it, response speed Normal/Fast, no-presence delay 10–120 s, threshold scan 120–240 s | WEB (DigiKey, Ai-Thinker, Hackaday) |
| Hi-Link HLK-LD2410S | This module | DOC (User manual ch. 1) |

INF: the LD2410S, the Rd-03L_V2 and the XenD106L very likely share Iclegend's reference firmware. The default serial
number `ICL_LP` written on a blank module (literal at 0x08005224, SA 0x080051E4) supports this. If the Rd-03L firmware
or the XenD106L protocol document can be found, it may explain the registers.

## 4. Hardware interface

### 4.1. Two SPI links

```
          ICL1112                                  PY32F030K28
   ┌──────────────────┐   control: SPI2, MCU = master   ┌───────────────────┐
   │ register port    │◄──── PB2, PA8, PA9, PA10 ───────│ SPI2 0x40003800   │
   │                  │                                  │                   │
   │ data port        │───── PA5, PA6, PA7, PB0 ────────►│ SPI1 0x40013000   │
   │ (pushes packets) │   data: SPI1, MCU = slave, DMA   │ + DMA1 channel 2  │
   └────────┬─────────┘                                  │                   │
            │ power / enable (INF)  ◄──── PA12 ──────────│ GPIO              │
            ▼                                            └───────────────────┘
```

SA: SPI2 pins 0x08005E30, SPI1 pins and DMA 0x080093B0, PA12 0x0800B6E8. The data link has the MCU as **slave**, so
the ICL1112 drives the clock and chip select of that link (INF from SPI1 mode = slave, 0x0800C4A8).

### 4.2. Control link: SPI2 master

SA 0x0800C514 (`spi2_master_init`), register setup in `spi_init` 0x08005D18, MSP 0x08005E30. Handle (driver context) at
0x200015D0.

| Setting | Raw value | Meaning | Certainty |
|---|---|---|---|
| Peripheral | 0x40003800 | SPI2 | SA |
| Mode | 0x104 | master (MSTR + SSI) | SA |
| Direction | 0 | 2 lines, full duplex | SA |
| Data size | 0x700 | 8 bit | SA |
| CPOL / CPHA | 0 / 0 | SPI mode 0: clock idle low, data sampled on the rising edge | SA |
| NSS | 0x40000 | hardware NSS output (SSOE) | SA (value), INF (STM32F0-style HAL constant) |
| Baud prescaler | 0x18 | PCLK / 16 → **about 3 MHz** if PCLK is 48 MHz | SA (value), INF (clock: 48 MHz is consistent with the TIM14 3 s timeout, see [protocol 2.4](../../firmware/LD2410S-protocol-v1.1.1.md#24-mcu-gpio-and-peripherals)) |
| First bit | 0 | MSB first | SA |
| Transfer | blocking `HAL_SPI_Transmit` / `HAL_SPI_TransmitReceive`, timeout 5000 ms, no DMA | | SA 0x0800ABC0, 0x0800AB64, 0x0800E1B0 |
| Pins | PB2: AF1, pull-up, very high speed. PA8, PA9, PA10: AF0, pull-up, very high speed | | SA 0x08005E30 |

Which pin is SCK, MOSI, MISO and NSS is not visible in the firmware. By the PY32F030 alternate-function table, PB2 AF1
is probably SPI2_SCK and PA8/PA9/PA10 AF0 the NSS/MISO/MOSI group; not checked against the datasheet (INF).

Chip select (INF): with hardware NSS output on this HAL family, NSS goes low when the SPI is enabled and stays low
until it is disabled; the HAL does not disable SPI2 between transfers. The ICL1112 therefore probably frames the
3-byte records by byte count, not by NSS edges. NSS is released when SPI2 is de-initialized before sleep
(0x080067B4). Check with a logic analyser ([11](#11-open-questions-and-checks-on-a-device), Q3).

### 4.3. Data link: SPI1 slave with DMA

SA 0x0800C4A8 (`spi1_slave_init_start_dma`), MSP 0x080093B0. Handle at 0x20000CD8.

| Setting | Raw value | Meaning | Certainty |
|---|---|---|---|
| Peripheral | 0x40013000 | SPI1 | SA |
| Mode | 0 | **slave** | SA |
| Direction, size, CPOL/CPHA | 0, 0x700, 0/0 | full duplex, 8 bit, SPI mode 0 | SA |
| NSS | 0 | hardware NSS input | SA (value), INF (constant) |
| Extra CR2 bit | 0x8000 | PY32 "slave fast mode" (SLVFM) | SA (value), INF (name) |
| Pins | PA5, PA6, PA7, PB0: AF0, pull-down, very high speed | probably SCK, MISO, MOSI, NSS | SA (pins), INF (roles) |
| DMA | DMA1 channel 2 (0x4002001C), peripheral → memory, memory increment, byte size, **circular**, priority raised to very high (CCR bits 12–13) | | SA 0x080093B0 |
| DMA request | `SYSCFG CFGR3 |= 0x200` before the start: maps channel 2 to request 2, probably SPI1_RX | | SA 0x0800C4A8 (value), INF (meaning) |
| Interrupt | IRQ 10 (DMA channel 2/3), priority 0 | | SA 0x080093B0, 0x08005EF4 |
| Buffer | 0x200014F8, length `2 × frame_len` (ping-pong); half-complete sets flag 0x200015C8, complete sets 0x200015C9 | | SA 0x08009A58, 0x08009A40, 0x0800BBCC |
| Clock speed | set by the ICL1112; unknown | | – |

The MCU never sends anything useful on this link. It only receives.

### 4.4. Other signals: PA12, interrupts, timers

| Signal | Use | Certainty |
|---|---|---|
| **PA12** | Push-pull output. Low at boot (0x0800B6E8). Set **high** when a complete radar frame has been collected (0x0800C804, called from 0x08003A00 and 0x080039A8), stays high during processing and STOP-mode sleep, set **low** right after wake-up (0x0800C81E), then 1.6 ms delay, then the register table is written (0x080067B4). | SA |
| PA12 purpose | Very likely the ICL1112 power or enable control, active low (high = radar off). It may drive an LDO or load switch; the schematic is not available. | INF |
| Data-ready pin | **None found.** The only EXTI interrupt is on PA3 (UART RX wake-up, IRQ6 0x080067A8). "Data ready" is the DMA half or full transfer interrupt. | SA |
| Reset pin | None besides PA12. | SA (no other GPIO is set up) |
| LPTIM1 | Sleep timer: LSI clock, prescaler 0xE00 (/128, 1/256 s ticks), ARR = period of the current state (`cfg+2`, 0x200000DA). It sets the measurement rate. | SA 0x080037A0, 0x080037C8; INF (tick) |
| TIM14 | Config mode timeout (3 s), not related to the radar | SA 0x0800D1B8 |
| Radar frame timing | Chirp timing inside a measurement is set by the ICL1112 registers; no MCU timer is involved | INF |

## 5. SPI transaction format

### 5.1. Register write and read

Both helpers take `(dev, reg, value)`. The `dev` argument (always 0x40 in the firmware) is **not used** by the SPI code
(SA 0x0800ABC0, 0x0800AB64). It looks like a leftover of an I2C variant of the same driver (0x40 = 7-bit address 0x20;
the ICL1112 also has I2C, WEB) (INF).

| Access | Bytes on MOSI | Bytes on MISO | Result | Certainty |
|---|---|---|---|---|
| Write (0x0800ABC0) | `reg`, `value >> 8`, `value & 0xFF` | ignored | 16-bit register, big-endian | SA |
| Read (0x0800AB64) | `reg | 0x80`, `00`, `00` | `xx`, `hi`, `lo` | `(hi << 8) | lo` | SA (`HAL_SPI_Receive` in master full-duplex mode calls `HAL_SPI_TransmitReceive` on the same buffer, 0x08009550) |
| Table write (0x0800E1B0) | all records back to back, `count × 3` bytes in **one** transmit (246 bytes for 82 records) | ignored | | SA |

So the register address space is 7 bits (0x00–0x7F) and bit 7 of the first byte selects a read (INF). The functions
are reached through a pointer pair: flash descriptor 0x0800ED58 = `{0x0800ABC1 write, 0x0800AB65 read}`, copied to RAM
0x20001640/0x20001644 by 0x0800BE4C (SA).

### 5.2. Data packets on the data link

Parser 0x08006094 (byte state machine, state in 0x20000C76), packet copy in 0x20000C0E (SA).

| Offset | Size | Content | Certainty |
|---|---|---|---|
| 0 | 1 | `AA` start byte | SA 0x08006094 |
| 1 | 1 | high nibble = packet type (see below), low nibble = index bits 7–4 | SA 0x08006370 |
| 2 | 1 | high nibble = index bits 3–0, bit 3 = index bit 8 | SA 0x08006480 |
| 3 | 1 | stored, not checked; for data type 1 it is added to the index | SA 0x080064FC |
| 4 | `frame_len − 8` | payload: for type 0, 16 bins × {I int16 big-endian, Q int16 big-endian} = 64 bytes | SA 0x08005F54, 0x0800D230 |
| 68 | 2 | stored, **not checked** (maybe a checksum or status) | SA (states 5, 6) |
| 70 | 1 | stored, not checked | SA 0x08006558 |
| 71 | 1 | `55` end byte; a wrong byte drops the packet | SA 0x08006580 |

The high nibble of byte 1 that the parser accepts depends on the stream "data type" read from the chip
([5.3](#53-stream-format-registers)): type 0 → `3x` or `Bx`, type 1 → `4x` or `Cx`, type 2 → `8x`, type 3 → `2x` or
`Ax` (SA 0x08006370). Bit 7 of the type nibble may be a "first" or "last" flag (INF, unknown).

The index is a chirp counter. 0x0800AE90 expects index 0, 1, … N−1 in order (N = 1 or 4, from the state); a gap resets
the counter and the packet is dropped. When index N−1 arrives, the frame is complete. (SA)

One packet is one chirp: 16 range bins (SA 0x0800D230).

### 5.3. Stream format registers

At every stream start (boot, 0xFE, config timeout: 0x08006210 and 0x08006250), 0x080076BC reads the stream format
from the chip (SA):

| Read | Use | Value from the tables |
|---|---|---|
| reg **0x01** | data type: bit 12 → type 1; else bit 2 → type 0; else bit 4 → type 2; else bit 1 → type 3; else 4 (0x0800BC38). Only types 0 and 3 are accepted ("Error: unsupport dataType") | 0x8D64 → bit 2 → **type 0** |
| reg **0x05** (type 0) | bin count per packet; `frame_len = bins × 4 + 8` (0x0800BD50) | 0x0010 → **16 bins, 72 bytes** |
| reg **0x04** bits 10–8 (type 3) | index into {64, 128, 256, 512, 1024} at 0x0800F114 (0x0800BD74) | 0x020C → 2 → 256 (not used, type is 0) |
| reg **0x32** | if `(value & 0x32) == 0` read reg 0x0D, else reg 0x33; stores 0 or 0x21 as a "header mode" (0x0800BCBC) | 0x0000 → reads 0x0D, mode 0 |

`frame_len` must be ≤ 104 (`< 0x69`), else "Error: dataLen is too long" (SA). INF: type 3 is probably raw ADC samples
(64–1024 per chirp, which fits an FFT size) and type 0 is range-FFT output; only type 0 fits the 104-byte limit.

## 6. Start-up, measurement cycle and sleep

### 6.1. Boot

SA 0x0800DEAC (`app_main`), 0x0800BAD8 (`board_init`):

1. HAL and clock init, LPTIM1 init, **3 s delay**.
2. PA12 output, low (radar on, INF). OT2 pin PA2 init. 10 ms delay. UART, TIM14 init.
3. SPI2 init and register access pointers (0x0800AB3C).
4. Config load from flash (0x080043F4 → 0x0800AD44 → 0x0800BED8 with the boot state 0x20001480, which is 0 because
   nothing else writes it).
5. Build the register table for state 0 and send it (0x080055E0, 0x0800E1B0).
6. Read the stream format ([5.3](#53-stream-format-registers)) and start SPI1 DMA (0x08006210).
7. Main loop: process ready DMA halves, poll UART, sleep (0x0800BBCC, 0x0800440C, 0x080067B4).

### 6.2. One measurement

SA 0x080067B4, 0x08003A00, 0x0800AE90 (timing values INF):

| Step | What happens | Address |
|---|---|---|
| 1 | LPTIM wakes the MCU from STOP mode after the state period (for example 61 ticks ≈ 0.238 s in states 1 and 3) | 0x080037C8 |
| 2 | Clock back to PLL, UART on | 0x0800380C |
| 3 | **PA12 low**, SPI2 init, **1.6 ms delay** (`delay_us(0x640)`) | 0x0800C81E |
| 4 | **Write all 82 registers** (table built for the current state), about 0.7 ms of SPI traffic at 3 MHz | 0x0800E1B0 |
| 5 | Chirp count N = 1 or 4 stored in 0x20000C84; SPI1 slave + DMA started | 0x0800C4A8 |
| 6 | The ICL1112 sends N packets; the main loop parses them | 0x08006294 |
| 7 | When chirp N−1 arrives: **PA12 high**, MTI, average, detection, state machine, next table built, report sent | 0x08003A00 |
| 8 | UART RX pin set up as wake-up source, SPI1 and SPI2 de-initialized, STOP mode | 0x080067B4 |

In state 2 the MCU may wake several times without starting the radar (`p2 / p12` decimation); it only resends the last
report then ([protocol 3.9](../../firmware/LD2410S-protocol-v1.1.1.md#39-report-rate)).

Power (INF): the radar is on only for steps 3–7 of each measurement. This matches the low average current of the
module (45 µA at the lowest rate, DOC: User manual) and the "55 µA at 0.3 % duty" figure for the chip (WEB).

### 6.3. When the register tables are written

| Event | Table written | Address | Certainty |
|---|---|---|---|
| Boot | state-0 table | 0x0800DEAC | SA |
| **Every wake-up before a measurement** | table for the current state (rebuilt after every processed frame) | 0x080067B4, 0x08003A00 | SA |
| UART wake-up (host sends a byte while the module sleeps) | the wake-up path leaves the sleep loop and also writes the table, before config mode starts | 0x080067B4 | SA, INF (order) |
| 0xFE End configuration, report type ≠ 3 | state-0 table (`apply_radar_mode_config(state, 1)`; the state goes back to 0 unless locked by p0) | 0x08004EC4, 0x0800BED8 | SA |
| 0xFE with report type 3 (calibration start) | **state-3 table** (4 chirps) | 0x0800BB38 | SA |
| 0xFF Enable configuration | **no write**; SPI1 stopped, SPI2 re-initialized | 0x08004E48 | SA |
| Config mode timeout (3 s) | **no write**; only the stream format is read again and SPI1 restarted | 0x0800A7CE | SA |
| In config mode | no write (the MCU does not sleep, so there is no wake-up) | 0x08006014 | SA |

Consequence: a register written with 0x01 stays only until the end of the config session (0xFE) or, after a timeout,
until the next measurement. Registers that are **not** in the table keep a written value until the chip loses power;
if PA12 really cuts the power, that is the next measurement too (INF).

## 7. Register tables

### 7.1. How the tables are stored and selected

- Format in flash: records of 4 bytes `{u16 reg, u16 value}`, little-endian, ending with `{0x00FF, 0xFFFF}` (SA
  0x080055E0). The main tables have room for 90 records (0x168 bytes, zero padding after the end mark), the tail tables
  for 8.
- The builder 0x080055E0 copies a main table and then a tail table into RAM 0x200006CC as `{reg, hi, lo}` records and
  stores the count (82) in 0x2000164A (SA).
- Selection by the low nibble of the state byte `cfg[0]` (0x200000D8), so locked states 0x10–0x13 behave like 0–3 (SA):

| State (low nibble) | Chirps per frame (0x0800AE90) | Main table | Tail table |
|---|---|---|---|
| 0 empty, 2 presence | 1 | 0x0800EDE0 (77 records) | 0x0800F0B0 (5 records) |
| 1 check, 3 countdown, calibration | 4 (chirp 0 only feeds the MTI background, 0x0800B80C) | 0x0800EF48 (77 records) | 0x0800F0D0 (5 records, same as 0x0800F0B0) |

- **Short-range rule** (SA 0x080055E0): if the farthest gate **p5 < 3** (0x200014DE ≤ 2), records with index ≥ 11 for
  registers 0x77, 0x70, 0x6D and 0x2F get other values (last column of [7.2](#72-full-table)). The earlier 0x77 at
  index 8 is not changed. In the 1-chirp branch the code checks 0x2F against the 4-chirp table (0x0800EF48 instead of
  0x0800EDE0); both tables have 0x2F at the same index, so this bug has no effect.

### 7.2. Full table

Values are hexadecimal 16-bit. "1-chirp" is 0x0800EDE0 + 0x0800F0B0, "4-chirp" is 0x0800EF48 + 0x0800F0D0. Records are
written in this order (SA, dumped from the image).

| # | Flash (1-chirp table) | Reg | 1-chirp | 4-chirp | p5 < 3 |
|---|---|---|---|---|---|
| 0 | 0x0800EDE0 | `40` | `4207` | `4207` |  |
| 1 | 0x0800EDE4 | `41` | `0000` | `0000` |  |
| 2 | 0x0800EDE8 | `09` | `E901` | `E901` |  |
| 3 | 0x0800EDEC | `01` | `0000` | `0000` |  |
| 4 | 0x0800EDF0 | `67` | `0000` | `0000` |  |
| 5 | 0x0800EDF4 | `76` | `0025` | `0025` |  |
| 6 | 0x0800EDF8 | `72` | `0650` | `0650` |  |
| 7 | 0x0800EDFC | `3A` | `8410` | `8410` |  |
| 8 | 0x0800EE00 | `77` | `3200` | `3200` |  |
| 9 | 0x0800EE04 | `42` | `0000` | `0000` |  |
| 10 | 0x0800EE08 | `43` | `0FA0` | `0FA0` |  |
| 11 | 0x0800EE0C | `44` | `7C01` | `7C04` **differs** |  |
| 12 | 0x0800EE10 | `45` | `0000` | `0000` |  |
| 13 | 0x0800EE14 | `46` | `01F4` | `01F4` |  |
| 14 | 0x0800EE18 | `47` | `1000` | `1000` |  |
| 15 | 0x0800EE1C | `48` | `0A28` | `0A28` |  |
| 16 | 0x0800EE20 | `49` | `2000` | `2000` |  |
| 17 | 0x0800EE24 | `4A` | `02A3` | `02A3` |  |
| 18 | 0x0800EE28 | `4B` | `0000` | `0000` |  |
| 19 | 0x0800EE2C | `4C` | `00E1` | `00E1` |  |
| 20 | 0x0800EE30 | `4D` | `0000` | `0000` |  |
| 21 | 0x0800EE34 | `4E` | `0001` | `0001` |  |
| 22 | 0x0800EE38 | `4F` | `0000` | `0000` |  |
| 23 | 0x0800EE3C | `50` | `07D0` | `07D0` |  |
| 24 | 0x0800EE40 | `51` | `0000` | `0000` |  |
| 25 | 0x0800EE44 | `52` | `C349` | `C349` |  |
| 26 | 0x0800EE48 | `53` | `5015` | `5015` |  |
| 27 | 0x0800EE4C | `54` | `5556` | `5556` |  |
| 28 | 0x0800EE50 | `55` | `0000` | `0000` |  |
| 29 | 0x0800EE54 | `56` | `1212` | `1212` |  |
| 30 | 0x0800EE58 | `57` | `FFFF` | `FFFF` |  |
| 31 | 0x0800EE5C | `58` | `BA51` | `BA51` |  |
| 32 | 0x0800EE60 | `59` | `0000` | `0000` |  |
| 33 | 0x0800EE64 | `5A` | `0000` | `0000` |  |
| 34 | 0x0800EE68 | `5B` | `0022` | `0022` |  |
| 35 | 0x0800EE6C | `5C` | `0022` | `0022` |  |
| 36 | 0x0800EE70 | `5D` | `05A0` | `05A0` |  |
| 37 | 0x0800EE74 | `5E` | `FF31` | `FF31` |  |
| 38 | 0x0800EE78 | `5F` | `2D16` | `2D16` |  |
| 39 | 0x0800EE7C | `61` | `0108` | `0108` |  |
| 40 | 0x0800EE80 | `62` | `0088` | `0088` |  |
| 41 | 0x0800EE84 | `63` | `0108` | `0108` |  |
| 42 | 0x0800EE88 | `64` | `0088` | `0088` |  |
| 43 | 0x0800EE8C | `65` | `0000` | `0000` |  |
| 44 | 0x0800EE90 | `66` | `0000` | `0000` |  |
| 45 | 0x0800EE94 | `67` | `0000` | `0000` |  |
| 46 | 0x0800EE98 | `6C` | `C660` | `C660` |  |
| 47 | 0x0800EE9C | `6D` | `EEC0` | `EEC0` | `E8C0` |
| 48 | 0x0800EEA0 | `6E` | `03D8` | `03D8` |  |
| 49 | 0x0800EEA4 | `6F` | `5503` | `5503` |  |
| 50 | 0x0800EEA8 | `70` | `3EA0` | `3EA0` | `1AA0` |
| 51 | 0x0800EEAC | `76` | `0001` | `0001` |  |
| 52 | 0x0800EEB0 | `77` | `060F` | `060F` | `360F` |
| 53 | 0x0800EEB4 | `06` | `0134` | `0134` |  |
| 54 | 0x0800EEB8 | `31` | `0000` | `0000` |  |
| 55 | 0x0800EEBC | `07` | `01B2` | `01B2` |  |
| 56 | 0x0800EEC0 | `08` | `001C` | `001C` |  |
| 57 | 0x0800EEC4 | `02` | `0032` | `0032` |  |
| 58 | 0x0800EEC8 | `04` | `020C` | `020C` |  |
| 59 | 0x0800EECC | `09` | `6901` | `6901` |  |
| 60 | 0x0800EED0 | `35` | `0000` | `0000` |  |
| 61 | 0x0800EED4 | `0B` | `0C32` | `0C32` |  |
| 62 | 0x0800EED8 | `05` | `0010` | `0010` |  |
| 63 | 0x0800EEDC | `0E` | `0000` | `0000` |  |
| 64 | 0x0800EEE0 | `0D` | `4001` | `4004` **differs** |  |
| 65 | 0x0800EEE4 | `33` | `0000` | `0300` **differs** |  |
| 66 | 0x0800EEE8 | `34` | `0F00` | `0F00` |  |
| 67 | 0x0800EEEC | `32` | `0000` | `0000` |  |
| 68 | 0x0800EEF0 | `3C` | `0004` | `0004` |  |
| 69 | 0x0800EEF4 | `3B` | `0801` | `0801` |  |
| 70 | 0x0800EEF8 | `3E` | `1011` | `1011` |  |
| 71 | 0x0800EEFC | `3F` | `0570` | `0570` |  |
| 72 | 0x0800EF00 | `3A` | `8648` | `8648` |  |
| 73 | 0x0800EF04 | `36` | `00A3` | `00A3` |  |
| 74 | 0x0800EF08 | `37` | `0406` | `0406` |  |
| 75 | 0x0800EF0C | `3C` | `1008` | `1008` |  |
| 76 | 0x0800EF10 | `2F` | `4400` | `4400` | `4300` |
| 77 | 0x0800F0B0 | `72` | `02D0` | `02D0` |  |
| 78 | 0x0800F0B4 | `41` | `4004` | `4004` |  |
| 79 | 0x0800F0B8 | `00` | `2000` | `2000` |  |
| 80 | 0x0800F0BC | `01` | `8D64` | `8D64` |  |
| 81 | 0x0800F0C0 | `40` | `0207` | `0207` |  |

The 4-chirp table has the same layout at 0x0800EF48 + 4·#, and its tail at 0x0800F0D0 + 4·(# − 77).

Registers written twice, with the value that stays (SA): 0x40 `4207` → `0207`, 0x41 `0000` → `4004`, 0x09 `E901` →
`6901`, 0x01 `0000` → `8D64`, 0x72 `0650` → `02D0`, 0x3A `8410` → `8648`, 0x3C `0004` → `1008`, 0x76 `0025` → `0001`,
0x77 `3200` → `060F`, 0x67 `0000` → `0000`. 72 different registers are touched in total.

### 7.3. What the differences tell us

| Observation | Interpretation | Certainty |
|---|---|---|
| 1-chirp and 4-chirp tables differ only in 0x44 (`7C01`/`7C04`), 0x0D (`4001`/`4004`) and 0x33 (`0000`/`0300`) | The low nibble of **0x44** and **0x0D** is the **number of chirps per frame** (1 or 4); the MCU expects exactly that many packets (0x0800AE90). 0x33 is a related chirp or frame setting used only with 4 chirps. | INF (strong for 0x44/0x0D) |
| 0x0D and 0x33 are the registers 0x0800BCBC reads for the "header mode" | They describe the packet framing or chirp sequence | INF |
| Sequence starts with 0x40 = `4207` and ends with 0x40 = `0207`, after 0x41 = `4004`, 0x00 = `2000`, 0x01 = `8D64` | Bit 14 of **0x40** probably holds the chip in a configuration or standby state; clearing it at the end starts the chirp sequence. 0x00/0x01/0x41 written at the end look like "enable" and "output format" settings. | INF (medium) |
| 0x01 = `8D64` is read back as the stream data type (bit 2 → type 0) | **0x01** controls the data output format (range bins vs. other types) | SA (read), INF (write side) |
| 0x05 = `0010` is read back as the bin count | **0x05** = number of range bins per packet (16) | SA (read), INF |
| 0x04 bits 10–8 = 2 is read for data type 3 | **0x04** bits 10–8 = sample count / FFT size code (2 → 256) | SA (read), INF |
| 0x09 written as `E901` early and `6901` later | bit 15 of **0x09** is a one-shot trigger (for example calibration or a reset strobe) | INF (low) |
| Short range (p5 < 3) changes 0x70 `3EA0` → `1AA0`, 0x6D `EEC0` → `E8C0`, 0x77 `060F` → `360F`, 0x2F `4400` → `4300` | Settings that reduce sensitivity close to the sensor, for example RX gain or a high-pass filter; the vendor uses them so that a short range does not see far targets | INF (low) |
| Several values are round decimal numbers: 0x43 = 4000, 0x46 = 500, 0x50 = 2000, 0x5D = 1440, 0x6E = 984, 0x72 = 1616 → 720 | Probably timing values (chirp time, idle time, settle time) in clock cycles or µs | INF (low) |
| 0x61/0x63 = `0108` and 0x62/0x64 = `0088` (pairs) | Two identical settings, for example for two ramp segments or I and Q | INF (low) |

### 7.4. Register guesses

Only the rows below have any support. Everything else in [7.2](#72-full-table) is unknown.

| Reg | Value | Guess | Certainty |
|---|---|---|---|
| 0x01 | `8D64` | Data output format; bits 1, 2, 4, 12 select the data type | SA (read side), INF |
| 0x04 | `020C` | Bits 10–8: sample or FFT size code {64…1024} | SA (read side), INF |
| 0x05 | `0010` | Number of range bins per packet | SA (read side), INF |
| 0x0D | `4001` / `4004` | Chirps per frame (low nibble) | INF |
| 0x44 | `7C01` / `7C04` | Chirps per frame (low nibble) | INF |
| 0x32 | `0000` | Bits 1, 4, 5 select which of 0x0D/0x33 the MCU checks | SA (read side) |
| 0x33 | `0000` / `0300` | Used with 4 chirps only | INF |
| 0x40 | `4207` → `0207` | Main control; bit 14 = hold or configure | INF |

## 8. Data readout and range gates

| Item | Value | Certainty |
|---|---|---|
| Packets per measurement | 1 (states 0, 2) or 4 (states 1, 3, calibration) | SA 0x0800AE90 |
| Packet | 72 bytes: 4 header, 64 payload, 3 trailer, `55` | SA |
| Raw buffer | **0x2000099C**, 4 rows of 64 bytes (row = chirp index), each row 16 × {I int16, Q int16}, converted from big-endian to the MCU's little-endian (0x0800D230) | SA |
| Bin to gate | bin *k* = gate *k*, *k* = 0…15; the MCU uses the bins directly as gates | SA 0x080070E4 (`gate × 70 cm`) |
| Distance per gate | 0.7 m, so 16 gates cover 0–11.2 m | SA 0x080070E4 (`gate × 0x46`, 0x46 = 70 cm), DOC |

Range resolution (INF): an FMCW radar has a bin spacing of `c / (2 · B)`. With the documented sweep bandwidth of
0.25 GHz this is 0.6 m, not 0.7 m. A 0.7 m gate fits a used bandwidth of about 214 MHz, or a bin spacing that is
changed by the ADC sample count and FFT size. Hi-Link may also simply call the bins "0.7 m" by rounding. The real
sweep must be measured (for example with a 24 GHz spectrum analyser) or read from the register map
([11](#11-open-questions-and-checks-on-a-device), Q5).

## 9. Talking to the ICL1112 through the LD2410S UART protocol

### 9.1. Overview

| Command | What it does with the ICL1112 | Works in V1.1.1 | Protocol reference |
|---|---|---|---|
| 0x00FF Enable configuration | Stops the data link (SPI1), re-initializes SPI2; the chip stays powered (INF) | yes | [4.2](../../firmware/LD2410S-protocol-v1.1.1.md#42-0x00ff-enable-configuration) |
| 0x0001 | Writes registers, reads each one back and compares | yes | [4.16](../../firmware/LD2410S-protocol-v1.1.1.md#416-0x0001-radar-register-write) |
| 0x0002 | Reads registers, but the values never reach the ACK | **no** | [4.17](../../firmware/LD2410S-protocol-v1.1.1.md#417-0x0002-radar-register-read) |
| 0x0012 | Stores 3 words that nothing uses | no effect | [4.18](../../firmware/LD2410S-protocol-v1.1.1.md#418-0x0012-engineering-parameters) |
| 0x007A value 2 | Engineering report (state, periods, energies; no raw radar data) | yes | [3.7](../../firmware/LD2410S-protocol-v1.1.1.md#37-type-2-engineering-report) |
| 0x00FE End configuration | Rewrites the whole register table, restarts the data link | yes | [4.3](../../firmware/LD2410S-protocol-v1.1.1.md#43-0x00fe-end-configuration) |

Frame format, ACK forms and status codes: [protocol 3.2](../../firmware/LD2410S-protocol-v1.1.1.md#32-command-frame-and-ack) and
[3.3](../../firmware/LD2410S-protocol-v1.1.1.md#33-status-codes-and-errors). All numbers in UART frames are **little-endian**; the
ICL1112 register values are big-endian only on the SPI wire.

### 9.2. Enter and leave config mode

- **Enter** (SA 0x08004E48, HW for the ACK): `FD FC FB FA 04 00 FF 00 01 00 04 03 02 01` →
  `FD FC FB FA 08 00 FF 01 00 00 03 00 80 00 04 03 02 01`. Send the value `01 00`: it makes all later ACKs carry a
  status word. The module is usually asleep; the first edge only wakes it, the frame is lost, and the module sends this
  same ACK by itself ([protocol 3.11](../../firmware/LD2410S-protocol-v1.1.1.md#311-config-mode-timeout-and-wake-up)). Send 0xFF,
  wait for the ACK, and only then send register commands. (SA, HW for the ACK bytes)
- **State of the chip in config mode** (INF): the wake-up path powers the chip (PA12 low) and writes the table for the
  current state before config mode starts; 0xFF then only stops the data link. So the chip is powered and holds the
  table of the state the detection was in.
- **Stay in config mode**: every register command restarts the 3 s timeout (SA 0x0800D1F0). Send the next command
  within 3 s.
- **Leave with 0xFE** (SA 0x08004EC4): `FD FC FB FA 02 00 FE 00 04 03 02 01` → `FD FC FB FA 04 00 FE 01 00 00 04 03 02
  01`. 0xFE **rewrites the whole state-0 table** (or the state-3 table if report type 3 was selected) and restarts the
  stream; this undoes every 0x01 write to a table register.
- **Timeout instead of 0xFE** (SA 0x0800A7CE): the stream restarts **without** a table write, and the stream format
  registers ([5.3](#53-stream-format-registers)) are read again from the chip **as they are now**. The table is written
  again only at the next wake-up.

### 9.3. 0x0001 register write with verify

SA 0x08005028 (disassembly checked: the read-back is compared with the written value at 0x08005100–0x08005110).

**Request:**

| Offset | Field | Size | Value |
|---|---|---|---|
| 0 | header | 4 | `FD FC FB FA` |
| 4 | `len` | u16 | `4 + 4 × N` (command word + sel + records) |
| 6 | command | u16 | `01 00` |
| 8 | sel | u16 | any value works; use `20 00` (0x0020). `sel << 1` is passed as `dev`, which the SPI code ignores; with 0x0020 it is 0x40, the same as the firmware's own calls, and an empty hook 0x0800BDD0 is called |
| 10 + 4·i | reg | u8 | ICL1112 register 0x00–0x7F |
| 11 + 4·i | padding | u8 | `00` (ignored) |
| 12 + 4·i | value | u16 LE | register value, for example `10 00` for 0x0010 |
| 6 + `len` | tail | 4 | `04 03 02 01` |

**Per record** (SA): SPI write `{reg, hi, lo}` → 10 ms delay → SPI read `{reg|0x80, 0, 0}` → if the read value ≠ the
written value, the status becomes 1. All records are processed in any case.

**ACK** (normal form, after 0xFF with value 1): `FD FC FB FA 04 00 01 01 | status u16 | 04 03 02 01`, no data.

| Status | Meaning |
|---|---|
| `00 00` | every register reads back exactly the written value |
| `01 00` | config mode is off (nothing was written), **or** at least one register read back a different value (all were still written) |

The two causes of status 1 cannot be told apart from the ACK. Make sure 0xFF was acknowledged first.

INF: status 1 with config mode on means the register is read-only, has bits that read differently (status flags,
self-clearing bits such as 0x09 bit 15), or does not exist. This makes 0x01 a one-bit probe of a register.

### 9.4. 0x0002 bulk register read (broken)

SA 0x08004B78, disassembly 0x08004BFE–0x08004C46 (checked again for this document).

**Request:** `FD FC FB FA | len = 4 + 2 × N | 02 00 | sel u16 | {reg u8, 00} × N | 04 03 02 01`. The handler accepts
`N < 501`.

**What happens:** each register **is read over SPI**, but the 16-bit result is stored at `sp + 0x28 + 2·i`, on the
stack, instead of in the ACK buffer: the code loads the address of the variable that holds the buffer pointer (`add r0,
sp, #0x28` at 0x08004BFE) instead of the pointer itself.

**ACK:** `FD FC FB FA | len = 4 + 2 × N | 02 01 | 00 00 | N × u16 | 04 03 02 01`. The N data words are **old contents
of the ACK buffer** 0x200010E4 (left over from an earlier ACK), not register values. Status is 0.

| N | Effect (from the stack layout, [analysis 9.2](../../firmware/LD2410S-firmware-analysis.md)) |
|---|---|
| 1–2 | Only the stored buffer pointer is overwritten; that slot is not used again. Harmless, but useless. |
| 3–4 | Other local variables are overwritten. |
| ≥ 5 | The pointer to the input frame is overwritten: later register numbers are read from a wrong address. |
| ≥ 11 | The return address is overwritten: a HardFault and a lock-up until power-off are expected (INF). |

Conclusion: in V1.1.1 **no command returns an ICL1112 register value**. Use 0x01 as a probe ([9.3](#93-0x0001-register-write-with-verify)) or
read the SPI2 bus with a logic analyser.

### 9.5. 0x0012 engineering parameters

SA 0x08004F24. Request `{id u16, value u32} × N`; the low 16 bits go to 0x200016F0[id] for id 0–2; other ids give status
1. Nothing in the firmware reads 0x200016F0, and nothing is sent to the ICL1112. No effect on the radar. Details:
[protocol 4.18](../../firmware/LD2410S-protocol-v1.1.1.md#418-0x0012-engineering-parameters).

### 9.6. Report type 2

Turned on with 0x7A value 2 ([protocol 4.7](../../firmware/LD2410S-protocol-v1.1.1.md#47-0x007a-switch-output-mode), field list in
[3.7](../../firmware/LD2410S-protocol-v1.1.1.md#37-type-2-engineering-report)). Fields that relate to the radar (SA 0x08006D20):

| Field | Radar meaning |
|---|---|
| internal state `cfg[0]` | selects the register table: 0/2 → 1-chirp, 1/3 → 4-chirp ([7.1](#71-how-the-tables-are-stored-and-selected)) |
| periods p11, p12, p2 (ticks of 1/256 s) | time between radar measurements |
| 16 × u32 energies | `E × 100`, where E is the magnitude of the averaged, background-removed bin *k* |
| p5 | farthest gate; p5 < 3 switches the short-range register values |

The report carries **no raw I/Q data** and no register values. There is no report in config mode.

### 9.7. Limits and timing

| Limit | Value | Certainty |
|---|---|---|
| Accepted `len` | ≤ 118 → 0x01: N ≤ 28 records; 0x02: N ≤ 57 | SA 0x08004454 |
| RX buffer | 128 B, no bounds check; never send more than about 100 B without a pause | SA 0x0800A870, HW (buffer size from the 0xFF ACK) |
| ACK size | at most 58 data words | SA 0x08006AA0 |
| 0x01 duration | about 10 ms per record plus SPI time; 28 records ≈ 0.3 s | SA (10 ms delay), INF |
| After each ACK | the module waits 100 ms before it handles the next frame; wait ≥ 110 ms | SA 0x08004240 |
| Config mode timeout | 3 s after the last register command | SA 0x0800D1F0, DOC |
| Recommended | ≤ 8 records per 0x01 frame, one frame at a time, wait for each ACK | INF |

Timing rules in general: [protocol 3.10](../../firmware/LD2410S-protocol-v1.1.1.md#310-timing-rules).

### 9.8. Worked example

The register and values below come from the firmware's own table, so writing them changes nothing: register 0x05 (bin
count) holds 0x0010 in both tables. (Frames built by hand from the format in the code; not sent to a device yet.)

1. Enter config mode (send twice if the module sleeps; the first frame only wakes it):

   ```
   → FD FC FB FA 04 00 FF 00 01 00 04 03 02 01
   ← FD FC FB FA 08 00 FF 01 00 00 03 00 80 00 04 03 02 01
   ```

2. Probe register 0x05 with its table value 0x0010 (N = 1, `len` = 8):

   ```
   → FD FC FB FA 08 00 01 00 20 00 05 00 10 00 04 03 02 01
   ← FD FC FB FA 04 00 01 01 00 00 04 03 02 01        status 0: reads back 0x0010
   ```

3. Probe two registers at once, 0x05 = 0x0010 and 0x34 = 0x0F00 (N = 2, `len` = 12):

   ```
   → FD FC FB FA 0C 00 01 00 20 00 05 00 10 00 34 00 00 0F 04 03 02 01
   ← FD FC FB FA 04 00 01 01 00 00 04 03 02 01        status 0 expected if both read back
   ```

4. The 0x02 read of registers 0x01 and 0x05 (N = 2, `len` = 8; do not use N ≥ 3, see [9.4](#94-0x0002-bulk-register-read-broken)).
   The ACK has the right length, but the two words are left-over data, shown here as `xx`:

   ```
   → FD FC FB FA 08 00 02 00 20 00 01 00 05 00 04 03 02 01
   ← FD FC FB FA 08 00 02 01 00 00 xx xx xx xx 04 03 02 01
   ```

5. Leave config mode; this rewrites the whole table:

   ```
   → FD FC FB FA 02 00 FE 00 04 03 02 01
   ← FD FC FB FA 04 00 FE 01 00 00 04 03 02 01
   ```

### 9.9. Risks and a safe procedure

Risks (SA unless marked):

- **Stream format registers**: writing 0x01, 0x04, 0x05, 0x32, 0x0D or 0x33 and then letting config mode **time out**
  makes the firmware read the changed format (0x0800A7CE → 0x080076BC):
  - a bin count above 24 (frame > 104 bytes): the length is stored **before** the check, so the DMA buffer of 2 × 104
    bytes at 0x200014F8 overflows into the ping-pong flags and the SPI2 handle at 0x200015D0 (INF from the memory
    layout); a crash is likely;
  - an unsupported data type: frame length 0, no frames, no reports and no sleep until the next 0xFE (INF).
  Always leave with 0xFE, which rewrites the table **before** it reads the format.
- **SPI timeout**: an SPI2 error prints `PY32_SPI_Write_Regs Error` or `PY32_SPI_Read_Regs Error` on the UART and stops
  the MCU in an endless loop. There is no watchdog; only a power cycle helps ([10](#10-error-strings-and-failure-behaviour)).
- **Lost or partial writes**: a value written to a table register disappears at 0xFE or at the next measurement. A
  value written to a register **outside** the table may stay until the chip loses power (INF).
- **0x02 with N ≥ 5** can lock up the module.
- **RF settings**: wrong PLL, power or chirp values may move the signal outside the approved band (24–24.25 GHz,
  EIRP limit), or change detection in ways that are hard to see. Use a test module only.
- 0x01 is not documented by Hi-Link; a future firmware may change or remove it.

Safe procedure:

1. Use a test module with a host-controlled power switch.
2. Send 0xFF (value 1) and wait for its ACK and ≥ 110 ms.
3. Because registers cannot be read: before you write a register, decide on its **restore value**. For a table register
   that is the table value from [7.2](#72-full-table) for the current state (both tables are the same except 0x44, 0x0D,
   0x33). For a register outside the table there is no known restore value; do not write it.
4. Probe first: write the table value and check status 0. This shows the register reads back what is written.
5. Write the new value (one record per frame), check the status, and finish all work within 3 s per command.
6. Leave with **0xFE**, never by timeout. 0xFE restores all table registers.
7. Watch the reports for a few seconds (detection restarts in state 0, [protocol 4.3](../../firmware/LD2410S-protocol-v1.1.1.md#43-0x00fe-end-configuration)).
   If something is wrong, power-cycle.

Note: because the table is written before every measurement, a changed value is in effect **only while the module is in
config mode**, where no measurements run. To study a register's effect on the data you have to watch the SPI1 data link
with a logic analyser during config mode, or change the firmware. INF.

## 10. Error strings and failure behaviour

| String (flash address) | Printed by | What follows | Certainty |
|---|---|---|---|
| `PY32_SPI_Read_Regs Error\r\n` (0x0800F1BA) | 0x0800AB64, when `HAL_SPI_TransmitReceive` on SPI2 fails (timeout 5000 ms) | endless loop; the MCU hangs until power-off (no watchdog) | SA |
| `PY32_SPI_Write_Regs Error\r\n` (0x0800F1D5) | 0x0800ABC0, when `HAL_SPI_Transmit` fails | endless loop | SA |
| `hspi->ErrorCode = %d ` (0x0800F1F1) | 0x08009288, SPI1 DMA error callback | prints and continues; the data stream may stop | SA, INF (effect) |
| `Error: unsupport dataType\r\n` (0x0800F11E) | 0x080076BC, data type from reg 0x01 is not 0 or 3 | frame length stays 0, DMA started with length 0 | SA, INF (effect) |
| `Error: dataLen is too long\r\n` (0x0800F13A) | 0x080076BC, frame length > 104 | the long length is already stored and used ([9.9](#99-risks-and-a-safe-procedure)) | SA |
| `========= Error State =========` | 0x0800C9DC, 0x0800CDBC, bad state value | endless loop | SA |

`printf` goes to the same UART as the protocol (SA 0x0800DE80), so a host can see these texts as ASCII between
frames. The radar result frame `0x2000099C` is not checked for plausibility; a packet with a wrong index or end byte is
dropped silently (SA 0x0800AE90, 0x08006580).

A blocking SPI2 transfer in master mode does not wait for the slave, so the two SPI2 errors are unlikely in practice
(INF). A dead or unpowered ICL1112 instead shows up as no data packets on SPI1: the MCU then never completes a frame,
never sleeps and sends no reports (INF from 0x080067B4: sleep only after a processed frame).

## 11. Open questions and checks on a device

| # | Question | How to check |
|---|---|---|
| Q1 | ICL1112 register map and datasheet | Ask Iclegend or Hi-Link; look for Rd-03L / XenD106L SDK code |
| Q2 | Is PA12 the radar power switch (high = off)? | Measure the module current and the ICL1112 supply together with PA12 |
| Q3 | SPI2 pin roles, NSS behaviour (one low period for all 82 records?), real SCK frequency | Logic analyser on PB2, PA8, PA9, PA10 during wake-up |
| Q4 | SPI1 clock, packet timing, chirp period, the 3 unchecked trailer bytes | Logic analyser on PA5, PA6, PA7, PB0; compare trailers with a CRC of the payload |
| Q5 | Real sweep bandwidth and chirp time (0.6 m vs 0.7 m per bin) | 24 GHz spectrum analyser, or a corner reflector at known distances in type 2 reports |
| Q6 | Do registers read back as written? Which are read-only? | 0x01 probe with table values ([9.8](#98-worked-example)), one register per frame |
| Q7 | Does the chip keep non-table registers through a measurement cycle? | Write a non-table register with 0x01, wait for one cycle (timeout path), probe again |
| Q8 | Meaning of 0x44/0x0D/0x33 (chirp count) | Logic analyser: count SPI1 packets per wake-up in states 0 and 1 |
| Q9 | Effect of the short-range values (p5 < 3) | Set p5 = 2 and compare type 2 energies on a fixed target |
| Q10 | Is the LD2410S firmware the Iclegend reference firmware? | Compare with Rd-03L_V2 firmware (UART at 256000 baud) if a dump is available |

## 12. Sources

Local ([`doc/ld2410s/firmware/`](../../firmware/)):

- `HLK-LD2410S(new_1.1.1).bin`, `decompiled/c/ld2410s_fw_v1.1.1.c`, `decompiled/c/py32f0xx_hal_spi.c`,
  `decompiled/c/py32f0xx_hal_msp.c`, `decompiled/c/py32f0xx_hal_gpio.c`, `decompiled/c/py32f0xx_hal_dma.c`,
  `decompiled/fw_disasm_functions.txt`.
- [LD2410S-protocol-v1.1.1.md](../../firmware/LD2410S-protocol-v1.1.1.md), [LD2410S-firmware-analysis.md](../../firmware/LD2410S-firmware-analysis.md),
  [CLAUDE.md](../../firmware/CLAUDE.md).
- `doc/md/hlk-ld2410s-user-manual-v1.3.md` (chapter 1 names the ICL1112; table 2-1: 24–24.25 GHz, 0.25 GHz bandwidth).

Online (read 2 Dec 2026):

- Iclegend product presentation (PDF, slides "ICL1112" and "ICL1122"):
  <https://file1.elecfans.com/web3/M00/19/CE/wKgZO2ghy4OAXGf-AIDHdtmUGt4904.pdf>
- Iclegend home page (ICL1112, DEV102): <https://www.iclegend.com>
- Iclegend news on the XenD106L reference design: <https://www.iclegend.com/zh-hans/news/48/>
- Ai-Thinker Rd-03L on DigiKey ("24GHZ RADAR, LOW POWER, ICL1112"): <https://www.digikey.ca/en/products/detail/ai-thinker/RD-03L/24614837>
- Rd-03L_V2 user guide (Hackaday): <https://hackaday.io/project/203246-rd-03lv2-user-guide>
- Rd-03L_V2 documentation (Ai-Thinker): <https://docs.ai-thinker.com/en/Rd-03L_V2/>
- Zeptobars die shot of the related Iclegend S3KM111L: <https://zeptobars.com/en/read/ICLEGEND-S3KM111L-24G-FMCW-radar-K-band>

No public ICL1112 datasheet, register map or community reverse engineering of the chip was found. Vendor documents
downloaded on 3 Dec 2026 are listed in [../README.md](../README.md).
