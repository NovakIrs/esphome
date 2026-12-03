# PY32F030 - Series datasheet, 32-bit ARM Cortex-M0+ microcontroller (Rev1.15, Chinese edition)

| | |
| --- | --- |
| Vendor | Puya Semiconductor (Shanghai) Co., Ltd. (普冉半导体(上海)股份有限公司) |
| Title (as printed) | "PY32F030 系列数据手册" ("PY32F030 series datasheet"), subtitle "32 位 ARM® Cortex®-M0+ 微控制器" ("32-bit ARM® Cortex®-M0+ microcontroller") |
| Version (as printed) | V1.15 (last entry of the version history); "Rev1.15" in the file name and the PDF title |
| Date (as printed) | 2023.11.29 (version history V1.15); the PDF metadata says created 2023-11-29 |
| Copyright (as printed) | "普冉半导体(上海)股份有限公司 - 保留所有权利" ("Puya Semiconductor (Shanghai) Co., Ltd. - All rights reserved"), last page |
| Source file | [PY32F030_Datasheet-zh-Rev1.15.pdf](../raw/PY32F030_Datasheet-zh-Rev1.15.pdf) (75 PDF pages; PDF title "PY32F030 系列数据手册_Rev1.15.pdf") |
| Downloaded | 2026-12-03 from <https://raw.githubusercontent.com/decaday/PY32_Docs/main/PY32F030_003_002A/Datasheet/PY32F030/PY32F030%20%E7%B3%BB%E5%88%97%E6%95%B0%E6%8D%AE%E6%89%8B%E5%86%8C_Rev1.15.pdf> (GitHub mirror <https://github.com/decaday/PY32_Docs> of Puya documents) |
| File sha256 | `f46756483a05dd51f0d5257c1f05553123a72c0ddcd95c7c8ba394ea340f3519` |
| Content of this file | Every content difference against the English datasheet Rev1.4 (2022.1.24), with page references in both PDFs, and a full English translation of every part that has no English counterpart. Content identical to the English edition is not translated; it is listed in [section 3](#3-sections-identical-to-the-english-edition). |

The English datasheet Rev1.4 is converted in [py32f030-datasheet-rev1.4.md](py32f030-datasheet-rev1.4.md) and is
called **EN** below; this Chinese Rev1.15 is called **CN**. Page references are PDF page numbers; in both PDFs they are
the same as the printed page numbers ("N/75" in CN, "N of 62" in EN). CN numbers its chapters one lower than EN (CN
has no number on the feature page), so CN section 2.x is EN section 3.x, CN 3 is EN 4, and so on; the full map is in
[section 2](#2-structure-compared). Section names like "CN 3.2" or "EN 4.2" are the printed section numbers of the PDFs;
plain "section N" links point to this file.

Everything in this file is the converter's English translation or summary of the Chinese text [translated]; this is
stated once here and not repeated on each line. Signal names, register names, part numbers and table values are as
printed. Chinese table and figure captions are given as `中文` ("English") at first use. Lines starting with
"> Note (converter):" are the converter's own remarks. Uncertain translations are marked [uncertain]; conclusions drawn
by the converter are marked [inference].

## Contents

- [1. What this edition describes](#1-what-this-edition-describes)
- [2. Structure compared](#2-structure-compared)
- [3. Sections identical to the English edition](#3-sections-identical-to-the-english-edition)
- [4. Differences by section](#4-differences-by-section)
  - [4.1. Cover, feature page, table of contents](#41-cover-feature-page-table-of-contents)
  - [4.2. CN 1 Introduction (EN 2)](#42-cn-1-introduction-en-2)
  - [4.3. CN 2 Functional overview (EN 3)](#43-cn-2-functional-overview-en-3)
  - [4.4. CN 3 Pin configuration (EN 4)](#44-cn-3-pin-configuration-en-4)
  - [4.5. CN 4 Memory mapping (EN 5)](#45-cn-4-memory-mapping-en-5)
  - [4.6. CN 5 Electrical characteristics (EN 6)](#46-cn-5-electrical-characteristics-en-6)
  - [4.7. CN 6 Package information (EN 7)](#47-cn-6-package-information-en-7)
  - [4.8. CN 7 Ordering information (EN 8)](#48-cn-7-ordering-information-en-8)
  - [4.9. CN 8 Version history (EN 9) and statement](#49-cn-8-version-history-en-9-and-statement)
- [5. Translation of the parts with no English counterpart](#5-translation-of-the-parts-with-no-english-counterpart)
  - [5.1. Product tables 1-1 to 1-6](#51-product-tables-1-1-to-1-6)
  - [5.2. CN 2.11 Comparator (COMP)](#52-cn-211-comparator-comp)
  - [5.3. New and changed pinouts](#53-new-and-changed-pinouts)
  - [5.4. Table 3-3 SSOP24/QFN24 pin definitions](#54-table-3-3-ssop24qfn24-pin-definitions)
  - [5.5. Table 3-4 QFN20/TSSOP20 pin definitions](#55-table-3-4-qfn20tssop20-pin-definitions)
  - [5.6. CN 5.3.18 Internal reference voltage characteristics](#56-cn-5318-internal-reference-voltage-characteristics)
  - [5.7. Changed electrical tables](#57-changed-electrical-tables)
  - [5.8. New and changed package drawings](#58-new-and-changed-package-drawings)
  - [5.9. CN 7 Ordering information](#59-cn-7-ordering-information)
  - [5.10. CN 8 Version history](#510-cn-8-version-history)
  - [5.11. Statement](#511-statement)
- [6. Summary for the PY32F030K28 in the HLK-LD2410S](#6-summary-for-the-py32f030k28-in-the-hlk-ld2410s)

## 1. What this edition describes

- **Edition.** CN is the Chinese datasheet "PY32F030 系列数据手册" ("PY32F030 series datasheet") V1.15 of 2023.11.29
  (CN p. 74-75). EN is the English Rev1.4 of 2022.1.24 (EN p. 62). The CN version history repeats the EN entries V1.0
  to V1.4 and adds V1.5 to V1.15 ([section 5.10](#510-cn-8-version-history)), so CN is the same document eleven
  revisions later.
- **Device family.** CN adds packages and pinouts that EN does not have: QFN32 4x4 mm, QFN24, SSOP24, a third QFN32
  pinout (K3), TSSOP20 pinouts 3 and 4, and "-E" part variants. It drops the QFN32 Pinout1 (K1xU) and lists no 8 Kbyte
  (x3) parts.
- **Pin and AF content.** The Port A/B/F alternate-function maps are unchanged. The pin definition tables drop the
  LPUART entries, fix a few names, and the 20-pin table drops the LED functions; see
  [section 4.4](#44-cn-3-pin-configuration-en-4).
- **Electrical content.** Most tables are unchanged. Changed: COM_L output low voltage, comparator propagation delay
  and hysteresis; new: internal reference voltage table; see
  [section 4.6](#46-cn-5-electrical-characteristics-en-6).
- **Typesetting.** CN writes I²C with a superscript, VCC/VSS with subscripts, and "-" in empty table cells. These are
  not listed as differences.

## 2. Structure compared

| CN section (CN pages) | EN section (EN pages) | Status |
| --- | --- | --- |
| Cover (p. 1) | - | New: cover page with title and vendor name (V1.13 "added cover") |
| 产品特性 ("Product features", p. 2) | 1. Features (p. 1) | Changed package line, [4.1](#41-cover-feature-page-table-of-contents) |
| 目录 ("Contents", p. 3-4) | Content (p. 2-3) | Follows the new structure |
| 1. 简介 ("Introduction", p. 5-9) | 2. Introduction (p. 4-5) | Text identical; Table 2-1 replaced by Tables 1-1 to 1-6, [5.1](#51-product-tables-1-1-to-1-6); Figure 1-1 = Figure 2-1 |
| 2.1-2.10 (p. 10-16) | 3.1-3.10 (p. 6-13) | Identical except one sentence in 2.5.4, [4.3](#43-cn-2-functional-overview-en-3) |
| 2.11 比较器(COMP) ("Comparator", p. 16-17) | - | New, [5.2](#52-cn-211-comparator-comp) |
| 2.12 定时器 ("Timer", p. 17-19) | 3.11 Timer (p. 14-16) | Identical (CN fixes "PY32F003" to "PY32F030") |
| 2.13 实时时钟 RTC (p. 19) | 3.12 Real-time clock (p. 16) | RTC clock source changed, [4.3](#43-cn-2-functional-overview-en-3) |
| 2.14-2.17 I2C, USART, SPI, SWD (p. 19-21) | 3.13-3.16 (p. 16-19) | Identical |
| 3. 引脚配置 ("Pin configuration"), Figures 3-1 to 3-14 (p. 22-27) | 4. Pin configuration, Figures 4-1 to 4-8 (p. 20-23) | Changed and new pinouts, [4.4](#44-cn-3-pin-configuration-en-4), [5.3](#53-new-and-changed-pinouts) |
| Table 3-1 (p. 27-28) | Table 4-1 (p. 23) | One definition changed |
| Table 3-2 LQFP32/QFN32 (p. 28-33) | Table 4-2 (p. 24-29) | Changed columns and entries |
| Table 3-3 SSOP24/QFN24 (p. 33-37) | - | New, [5.4](#54-table-3-3-ssop24qfn24-pin-definitions) |
| Table 3-4 QFN20/TSSOP20 (p. 38-42) | Table 4-3 (p. 29-34) | Changed, given in full in [5.5](#55-table-3-4-qfn20tssop20-pin-definitions) |
| Notes 1-3 (p. 42-43) | Notes (1)-(3) (p. 34) | Identical |
| 3.1-3.3 Port A/B/F AF maps, Tables 3-5 to 3-7 (p. 43-44) | 4.1-4.3, Tables 4-4 to 4-6 (p. 34-36) | Identical (one garbled name fixed) |
| 4. 存储器映射 ("Memory mapping"), Figure 4-1, Tables 4-1, 4-2 (p. 45-48) | 5. Memory mapping, Figure 5-1, Tables 5-1, 5-2 (p. 37-40) | Identical except footnote 3 |
| 5.1-5.3.17 (p. 49-61) | 6.1-6.3.17 (p. 41-52) | Identical except Tables 5-22 and 5-25 |
| 5.3.18 内置参考电压特性 ("Internal reference voltage characteristics", p. 61) | - | New, [5.6](#56-cn-5318-internal-reference-voltage-characteristics) |
| 5.3.19 定时器特性 ("Timer characteristics", p. 61-62) | 6.3.18 Timer features (p. 52-53) | Identical |
| 5.3.20 通讯口特性 ("Communication interface characteristics", p. 62-65) | 6.3.19 Communication interfaces (p. 53-56) | Identical |
| 6.1 LQFP32 (p. 66) | 7.1 LQFP32 (p. 57) | Drawing REV B, one row added |
| 6.2 QFN32(5*5) (p. 67) | 7.2 QFN32 (p. 58) | Identical |
| 6.3 QFN32(4*4) (p. 68) | - | New |
| 6.4 QFN24 (p. 69) | - | New |
| 6.5 SSOP24 (p. 70) | - | New |
| 6.6 QFN20 (p. 71) | 7.3 QFN20 (p. 59) | Identical |
| 6.7 TSSOP20 (p. 72) | 7.4 TSSOP20 (p. 60) | Drawing REV B, values changed |
| 7. 订购信息 ("Ordering information", p. 73) | 8. Ordering information (p. 61) | Changed, [5.9](#59-cn-7-ordering-information) |
| 8. 版本历史 ("Version history", p. 74-75) | 9. Version history (p. 62) | Extended, [5.10](#510-cn-8-version-history) |
| 声明 ("Statement", p. 75) | - | New, [5.11](#511-statement) |

## 3. Sections identical to the English edition

The following parts have the same content in CN and EN (same text in translation, same table values, same figures).
They are not translated here; use the [EN conversion](py32f030-datasheet-rev1.4.md).

- Feature list (CN p. 2, EN p. 1), except the package line.
- Introduction text (CN 1, p. 5; EN 2, p. 4) and the block diagram (CN Figure 1-1 功能模块 "Functional blocks", p. 9;
  EN Figure 2-1, p. 5).
- CN 2.1 Cortex-M0+ core, 2.2 memories (information area 4 KBytes; WRP unit 4 Kbytes), 2.3 Boot mode with Table 2-1
  (EN Table 3-1), 2.4 clock system with Figure 2-1 (EN Figure 3-1), 2.5.1-2.5.3 power block diagram, Table 2-2, POR/PDR,
  BOR, PVD and Figures 2-2 to 2-4, voltage regulator, 2.5.4 sleep mode, 2.6 reset, 2.7 GPIO, 2.8 DMA (3 channels; SPI,
  I2C, USART, TIMx except TIM14 and LPTIM, ADC), 2.9 NVIC and EXTI, 2.10 ADC (CN p. 10-16; EN 3.1-3.10, p. 6-13).
- CN 2.12 timers with Table 2-3 (EN 3.11 with Table 3-3), 2.14 I2C, 2.15 USART (up to 4.5 Mbit/s), 2.16 SPI (max
  fPCLK/4, 8/16-bit frames, 32-bit Rx/Tx FIFOs with DMA), 2.17 SWD (CN p. 17-21; EN p. 14-19).
- Table 3-1 except the "Notes" row; the notes 1-3 under the pin tables; Tables 3-5 to 3-7 (Port A/B/F alternate
  function maps, CN p. 43-44; EN Tables 4-4 to 4-6, p. 34-36).
- Figure 4-1 and Tables 4-1, 4-2 of the memory map with their note and footnotes 1-2 (CN p. 45-48; EN p. 37-40),
  including the main flash at 0x0800 0000-0x0800 FFFF, system memory (boot loader) at 0x1FFF 0000-0x1FFF 0DFF, UID at
  0x1FFF 0E00-0x1FFF 0E7F, option bytes at 0x1FFF 0E80-0x1FFF 0EFF, factory config at 0x1FFF 0F00-0x1FFF 0F7F, and the
  same end-address misprints (TIM16, USART1, IWDG, TIM14).
- CN 5.1-5.3.17 (EN 6.1-6.3.17): Tables 5-1 to 5-21, 5-23, 5-24 and 5-26 (EN 6-1 to 6-21, 6-23, 6-24, 6-26) and
  Figures 5-1, 5-2, including flash page program 1.0/1.5 ms, page/sector/mass erase 3.0/4.5 ms, 100 kcycles endurance,
  20 years retention (CN Tables 5-18, 5-19, p. 57).
- CN 5.3.19 timer characteristics and Tables 5-28 to 5-31 (EN 6.3.18, Tables 6-27 to 6-30); CN 5.3.20 I2C and SPI
  characteristics, Tables 5-32 to 5-34 and Figures 5-3 to 5-5 (EN 6.3.19, Tables 6-31 to 6-33, Figures 6-3 to 6-5),
  including SPI 12 MHz maximum in master and slave mode.
- CN 6.2 QFN32(5*5) and 6.6 QFN20 package drawings (EN 7.2, 7.3).
- Version history entries V1.0 to V1.4.

## 4. Differences by section

### 4.1. Cover, feature page, table of contents

- **Cover** (CN p. 1): new page with the Puya logo, the title "PY32F030 系列数据手册" ("PY32F030 series datasheet"),
  the subtitle "32 位 ARM® Cortex®-M0+ 微控制器" and "Puya Semiconductor (Shanghai) Co., Ltd". EN starts with the
  feature page (EN p. 1).
- **Package line** of the feature list: CN p. 2 "封装 LQFP32，QFN32(5*5)，QFN32(4*4)，QFN24，SSOP24，QFN20，TSSOP20"
  ("Package: LQFP32, QFN32(5*5), QFN32(4*4), QFN24, SSOP24, QFN20, TSSOP20"); EN p. 1 "Package: LQFP32, QFN32, TSSOP20,
  QFN 20".
- **Table of contents** (CN p. 3-4; EN p. 2-3): follows the structure in [section 2](#2-structure-compared).

### 4.2. CN 1 Introduction (EN 2)

- **Product table.** EN Table 2-1 (EN p. 4) is one table for the generic parts PY32F030Fx3/x4/x6/x7/x8 and
  PY32F030Kx3/x4/x6/x7/x8. CN replaces it with one table per package, Tables 1-1 to 1-6 (CN p. 5-8), with full part
  numbers; translated in full in [section 5.1](#51-product-tables-1-1-to-1-6). Differences in content:
  - **Part numbers.** CN lists only 64, 48, 32 and 16 Kbyte parts; the 8 Kbyte parts (Fx3, Kx3) of EN are gone, and the
    16 Kbyte F parts (Fx4) too. New parts: PY32F030K28T / -E (LQFP32), PY32F030K38U-E (QFN32 5x5), PY32F030K48U-E
    (QFN32 4x4), PY32F030E18M and E26M (SSOP24), PY32F030E18U-E (QFN24), PY32F030F28U / -E (QFN20), PY32F030F38P and
    F46P (TSSOP20).
  - **GPIO count** ("通用端口", "general-purpose ports"). EN: "30/28" for the K parts, "18" for the F parts. CN: 28 for
    LQFP32/QFN32 Pinout1 parts (K1x), 30 for Pinout2 parts (K2x) and for K38U-E, K48U-E; 22 for SSOP24, 23 for QFN24,
    18 for QFN20 and TSSOP20.
  - **ADC channels** (external + internal). EN: K parts "10+2/9+2", F parts "2+2/5+2". CN: 10+2 for all LQFP32,
    QFN32, SSOP24 and QFN24 parts; QFN20 5+2 (F1x) and 8+2 (F2x); TSSOP20 2+2 (F18P, F17P, F16P), 8+2 (F28P, F27P,
    F26P), 9+2 (F38P), 8+2 (F46P).
  - Flash/SRAM pairs are unchanged: 64/8, 48/6, 32/4, 16/2 Kbyte.
- The introduction text and the block diagram are identical.

### 4.3. CN 2 Functional overview (EN 3)

- **CN 2.5.4 Low power mode** (CN p. 14; EN 3.5.4, p. 11). Stop mode: CN "高速时钟 PLL、HSI 和 HSE 关闭" ("the
  high-speed clocks PLL, HSI and HSE are turned off"); EN "HSI and HSE are turned off". Sleep mode text is the same.
- **CN 2.11 Comparator (COMP)** (CN p. 16-17): new section, no EN counterpart; translated in
  [section 5.2](#52-cn-211-comparator-comp). By the version history it was added in V1.7 ("新增章节3.11", "added
  section 3.11", in the old numbering).
- **CN 2.12 Timer** (CN p. 17; EN 3.11, p. 14): EN says "timers of PY32F003", CN says "PY32F030". Table 2-3 has the
  same content as EN Table 3-3 (prescaler written "1~65536").
- **CN 2.13 RTC** (CN p. 19; EN 3.12, p. 16): CN "RTC 计数器时钟源可以为 LSE/LSI" ("the RTC counter clock source can
  be LSE/LSI"); EN "The RTC counter clock source can be LSI". CN also writes the prescaler as "最高为 220" (a
  superscript 2^20 in the text layer), same as EN.

### 4.4. CN 3 Pin configuration (EN 4)

**Pinout figures** (CN p. 22-27; EN p. 20-23):

| CN figure | Title (as printed) | EN figure | Difference |
| --- | --- | --- | --- |
| 3-1 | LQFP32 Pinout1 PY32F030K1xT | 4-1 | **Pin 1 is VCC** in CN, NC in EN. Pins 23/24 labelled PA13-SWD / PA14-SWC (EN: PA13 / PA14); PF0/PF1 labelled PF0-OSCIN / PF1-OSCOUT (EN: OSCIN-PF0 / OSCOUT-PF1). |
| 3-2 | LQFP32 Pinout2 PY32F030K2xT / -E | 4-2 | Title adds "/ -E"; same labels change as 3-1; pin assignment unchanged. |
| - | - | 4-3 QFN32 Pinout1 PY32F030K1xU | **Removed** (version history V1.8: "删除QFN32 PINOUT1信息", "deleted QFN32 PINOUT1 information"). |
| 3-3 | QFN32(5*5) Pinout2 PY32F030K2xU | 4-4 | Title adds "(5*5)"; same labels change; pin assignment unchanged. |
| 3-4 | QFN32(5*5) Pinout3 PY32F030K3xU-E | - | New, [5.3](#53-new-and-changed-pinouts). |
| 3-5 | QFN32(4*4) Pinout4 PY32F030K4xU-E | - | New, [5.3](#53-new-and-changed-pinouts). |
| 3-6, 3-7 | SSOP24 Pinout1 PY32F030E1xM, Pinout2 PY32F030E2xM | - | New, [5.3](#53-new-and-changed-pinouts). |
| 3-8 | QFN24 Pinout1 PY32F030E1xU-E | - | New, [5.3](#53-new-and-changed-pinouts). |
| 3-9 | QFN20 Pinout1 PY32F030F1xU | 4-5 | Identical. |
| 3-10 | QFN20 Pinout2 PY32F030F2xU / -E | 4-6 | Title adds "/ -E"; identical otherwise. |
| 3-11, 3-12 | TSSOP20 Pinout1 PY32F030F1xP, Pinout2 PY32F030F2xP | 4-7, 4-8 | Identical. |
| 3-13, 3-14 | TSSOP20 Pinout3 PY32F030F3xP, Pinout4 PY32F030F4xP | - | New, [5.3](#53-new-and-changed-pinouts). |

**Table 3-1 `引脚定义的术语和符号` ("Pin definition terms and symbols")** (CN p. 27-28; EN Table 4-1, p. 23): the
"Notes" row changed. CN "除非有其他说明，不然所有端口都被在复位之间和之后，作为模拟输入" ("unless otherwise noted, all
ports are analog inputs during and after reset"); EN "all ports are set as floating inputs during and after reset". The
other rows have the same meaning (CN COM: "正常 5 V 端口" "normal 5 V port").

**Table 3-2 `LQFP32/QFN32 引脚定义` ("LQFP32/QFN32 pin definitions")** (CN p. 28-33; EN Table 4-2, p. 24-29). Checked
row by row against the PDF pages; all rows not listed here have the same pins, port type, port structure, notes,
alternate functions (same order) and additional functions as EN:

- **Package columns.** CN: LQFP32 K1, LQFP32 K2, QFN32(5*5) K2, QFN32(5*5) K3, QFN32(4*4) K4. EN: LQFP32 K1, LQFP32 K2,
  QFN32 K1, QFN32 K2. The QFN32(5*5) K2 column equals EN's QFN32 K2 column. The K3 and K4 columns have the same pin
  numbers as the K2 columns, except the VSS and PB2 rows below.
- **NC row**: "-" in all columns (EN: LQFP32 K1 pin 1 = NC). **VCC row** (digital power supply): pin 1 in all five
  columns (EN: "-" for LQFP32 K1). This matches CN Figure 3-1.
- **PF1-OSC_OUT-(PF1)**: last alternate function TIM14_CH1 (EN: "TIM14_CH").
- **PA2**: LPUART_TX removed. CN list: SPI1_MOSI, USART1_TX, USART2_TX, LED_DATA_D, COMP2_OUT, SPI1_SCK, TIM3_CH1,
  I²C_SDA.
- **PA6**: EVENTOUT and LPUART_CTS removed. CN list: SPI1_MISO, TIM3_CH1, TIM1_BKIN, LED_DATA_DP, TIM16_CH1,
  COMP1_OUT, USART1_CK, RTC_OUT.
- **PB1**: LPUART_RTS removed. CN list: TIM14_CH1, TIM3_CH4, TIM1_CH3N, EVENTOUT.
- **PA11**: TIM1_CH4 listed once (EN lists it twice).
- **VSS (ground)**: pins 16, 16, 16, **17**, 16 (QFN32(5*5) K3 = 17); second VSS row pin 32 only in LQFP32 K1.
- **PB2**: pins -, 17, 17, **16**, 17 (QFN32(5*5) K3 = 16).
- **VCC (pin 17 row)**: LQFP32 K1 only (EN: LQFP32 K1 and QFN32 K1).
- **PB8**: pin 32 in LQFP32 K2, QFN32(5*5) K2, K3 and QFN32(4*4) K4.

> Note (converter): for QFN32(5*5) K3, Table 3-2 (pin 16 = PB2, pin 17 = VSS, VCC on pin 1 only) and Figure 3-4
> (pin 16 = PB2, pin 17 = VCC, VSS only on the exposed pad) disagree about pin 17. Both are as printed.

**Table 3-3 `SSOP24 引脚定义` ("SSOP24 pin definitions")** (CN p. 33-37): new, translated in full in
[section 5.4](#54-table-3-3-ssop24qfn24-pin-definitions). The caption says SSOP24; the table also has the QFN24 E1
column.

**Table 3-4 `QFN20/TSSOP20 引脚定义` ("QFN20/TSSOP20 pin definitions")** (CN p. 38-42; EN Table 4-3, p. 29-34), given
in full in [section 5.5](#55-table-3-4-qfn20tssop20-pin-definitions). Differences:

- New package columns TSSOP20 F3 and TSSOP20 F4.
- The NC row and the first VCC row of EN are gone (CN has only the VCC row below VSS).
- All LED functions are removed: LED_DATA_B (PA0), LED_DATA_C (PA1), LED_DATA_D (PA2), LED_DATA_E (PA3), LED_DATA_F
  (PA4), LED_DATA_G (PA5), LED_DATA_DP (PA6), LED_COM0 (PA15), LED_COM1 (PB3), LED_COM2 (PB4), LED_COM3 (PB5),
  LED_DATA_A (PB8).
- The LPUART entries are removed as in Table 3-2, and EVENTOUT is removed from PA6.
- PF1 still prints "TIM14_CH" here; PA11 lists TIM1_CH4 once.
- PA15, PB3, PB4, PB5: the port structure cell is empty (EN: COM_L).
- PA1, PA2, PA3 and PB1 list the ADC input first in the additional functions (for example "ADC_IN1, COMP1_INP"); EN
  lists the comparator input first. Same functions.
- The 20-pin numbers of the EN columns are unchanged.

> Note (converter): in Table 3-4, TSSOP20 F4 pin 13 is given to both PA15 and PB4, and PA5 has no F4 pin; Figure 3-14
> labels pin 13 "PA5/PB4". TSSOP20 F4 has no PF4-BOOT0 pin in the table and in the figure.

**Notes under the pin tables** (CN p. 42-43; EN p. 34): same content (PF2/NRST selected by option bytes; PA13/PA14 are
SWDIO (pull-up) / SWCLK (pull-down) after reset; PF4-BOOT0 is a digital input with pull-down by default).

**Alternate function maps** (CN Tables 3-5 to 3-7, p. 43-44; EN Tables 4-4 to 4-6, p. 34-36): identical. CN prints
PA10 AF4 correctly as "USART2_RX" (EN: garbled "USART 2_R X _ _").

### 4.5. CN 4 Memory mapping (EN 5)

- **Footnote 3 of Table 4-2 `外设寄存器地址` ("Peripheral register address")** (CN p. 48; EN p. 40), which applies to
  PWR and RTC: CN "不仅支持 32 位字访问，还支持半字和字节访问" ("supports not only 32-bit word access but also half-word
  and byte access", the same text as footnote 2); EN "also supports half word access".
- Everything else is identical, including the size column, the misprinted end addresses and the note under Table 4-1.

### 4.6. CN 5 Electrical characteristics (EN 6)

- **Table 5-22 `输出电压特性` ("Output voltage characteristics")** (CN p. 58-59; EN Table 6-22, p. 49-50):
  - COM_L IO output low level: maximum **0.7 V** at VCC ≥ 2.7 V (IOL = 20/40/60/80 mA) and **0.6 V** at VCC = 1.8 V
    (IOL = 10/20/30/40 mA). EN: 0.4 V and 0.5 V.
  - The eight COM_L IO output high level rows of EN (VCC-0.4 / VCC-0.5 V, mislabelled "VOL(3)") are removed; CN has
    only the two COM IO VOH rows.
  - COM IO rows and the footnotes are unchanged. CN table in [section 5.7](#57-changed-electrical-tables).
- **Table 5-25 `比较器特性` ("Comparator characteristics")** (CN p. 60; EN Table 6-25, p. 51-52):
  - IDD(SCALER): one row, typical 0.8, maximum 1 uA, no condition. EN: BRG_EN=0 200/300 nA and BRG_EN=1 0.8/1 uA.
  - tD propagation delay, 200 mV step, 100 mV overdrive: high-speed typ **40**, max **70** ns (EN 30/50 ns);
    medium-speed typ **0.9**, max **2.3** us (EN 0.3/0.6 us).
  - tD, >200 mV step, 100 mV overdrive: high-speed max **85 ns** (EN 10 us); medium-speed max **3.4 us** (EN 1.2 ns).
  - Vhys: "No hysteresis" 0 mV and "With hysteresis" 20 mV. EN: no 0, low 10, medium 20, high 30 mV.
  - The other rows (VIN, VBG, VSC, tSTART_SCALER, tSTART, Voffset, IDD) are unchanged. CN table in
    [section 5.7](#57-changed-electrical-tables). By the version history this is the V1.5 change "表6-25，修改参数"
    ("Table 6-25, modified parameters").
- **CN 5.3.18 `内置参考电压特性` ("Internal reference voltage characteristics")**, Table 5-27 (CN p. 61): new, no EN
  counterpart (V1.5 "新增章节6.3.18", "added section 6.3.18"); translated in
  [section 5.6](#56-cn-5318-internal-reference-voltage-characteristics). Its VREFINT is the value that the comparator
  table refers to.
- **Table 5-26 temperature sensor** (CN p. 61; EN Table 6-26, p. 52): same values; CN prints tSTART 70/120 us without
  the stray spaces of EN ("7 0", "1 20").
- **Table 5-28 timer characteristics** (CN p. 61; EN Table 6-27, p. 52-53): same values; CN gives the unit MHz for both
  fEXT rows (EN: the 24 row has no unit).
- Because of the new Table 5-27, the later CN table numbers are one higher than in EN: CN Tables 5-28 to 5-34 are EN
  Tables 6-27 to 6-33.

### 4.7. CN 6 Package information (EN 7)

- **6.1 LQFP32** (CN p. 66; EN 7.1, p. 57): drawing REV **B** (EN REV A); new row **c** = 0.130 min, 0.170 max (lead
  thickness); all other dimensions unchanged. V1.7: "升级LQFP32封装尺寸 REV B" ("upgraded LQFP32 package dimensions to
  REV B"). CN table in [section 5.8](#58-new-and-changed-package-drawings).
- **6.2 QFN32(5*5)** (CN p. 67; EN 7.2, p. 58): identical, title now with "(5*5)".
- **6.3 QFN32(4*4)**, **6.4 QFN24**, **6.5 SSOP24** (CN p. 68-70): new, [section 5.8](#58-new-and-changed-package-drawings).
- **6.6 QFN20** (CN p. 71; EN 7.3, p. 59): identical.
- **6.7 TSSOP20** (CN p. 72; EN 7.4, p. 60): drawing REV **B** (EN REV A) with changed values: A3 0.340/0.440/0.540
  (EN 0.390/0.440/0.490), c 0.100/0.190 (EN 0.130/0.170), E max 6.600 (EN 4.500), E1 max 4.500 (EN none), e 0.650BSC
  without a max (EN 0.750 in the max column), L 0.450/0.600/0.750 (EN 0.450/-/none). This removes the shifted max
  column of EN. V1.6: "升级TSSOP20封装尺寸 REV B" ("updated TSSOP20 package dimensions to REV B").

### 4.8. CN 7 Ordering information (EN 8)

CN p. 73; EN p. 61. Translated in full in [section 5.9](#59-cn-7-ordering-information). Differences:

- Example code "PY 32 F 030 K1 8 T 6 x - X" (EN: ends at "x"); new fields "Delimiter character" ("-") and "Version"
  ("X = Version X"). The "-E" suffix of the new part numbers is this version field [inference].
- Product family text "ARM® based 32-bit microcontroller" (EN "32bit MCU").
- Pin count: adds F2, F3, F4 (20 pins Pinout2-4), E2 (24 pins Pinout2), K3, K4 (32 pins Pinout 3-4); removes G1 (28
  pins Pinout1).
- Package: "M = SSOP" replaces "Y = WLCSP".
- "Temperature range" spelled correctly (EN "Temerature").

### 4.9. CN 8 Version history (EN 9) and statement

- CN p. 74-75 has entries V1.0 to V1.15; V1.0 to V1.4 are the EN entries (EN p. 62) in Chinese, with the same dates.
  CN has no "Note" column. Full translation in [section 5.10](#510-cn-8-version-history).
- The section numbers in the history entries are those of the older numbering (for example "章节 6.3.9" = CN 5.3.9).
- CN ends with a legal statement (CN p. 75), translated in [section 5.11](#511-statement); EN has none.

## 5. Translation of the parts with no English counterpart

### 5.1. Product tables 1-1 to 1-6

All six tables (CN p. 5-8) have the same rows for timers and interfaces: advanced timer 1 (16-bit), general-purpose
timers 4 (16-bit), low-power timer 1, SysTick 1, watchdog 2, SPI 2, I2C 1, USART 2, DMA 3 ch, RTC Yes, comparators 2,
maximum CPU frequency 48 MHz, operating voltage 1.7 to 5.5 V. Only the rows that differ between parts are repeated
below.

**Table 1-1 `PY32F030 系列 LQFP32 产品规划及特征` ("PY32F030 series LQFP32 product plan and features")** - package
LQFP32:

| Part | PY32F030K18T | K17T | K16T | K14T | PY32F030K28T / -E | K27T | K26T | K24T |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Flash memory (Kbyte) | 64 | 48 | 32 | 16 | 64 | 48 | 32 | 16 |
| SRAM (Kbyte) | 8 | 6 | 4 | 2 | 8 | 6 | 4 | 2 |
| General-purpose ports | 28 | 28 | 28 | 28 | 30 | 30 | 30 | 30 |
| ADC channels (external + internal) | 10+2 | 10+2 | 10+2 | 10+2 | 10+2 | 10+2 | 10+2 | 10+2 |

**Table 1-2 `PY32F030 系列 QFN32 产品规划及特征` ("... QFN32 product plan and features")**:

| Part | PY32F030K18U | K17U | K16U | K14U | K28U | K27U | K26U | K24U | K38U-E | K48U-E |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Flash memory (Kbyte) | 64 | 48 | 32 | 16 | 64 | 48 | 32 | 16 | 64 | 64 |
| SRAM (Kbyte) | 8 | 6 | 4 | 2 | 8 | 6 | 4 | 2 | 8 | 8 |
| General-purpose ports | 28 | 28 | 28 | 28 | 30 | 30 | 30 | 30 | 30 | 30 |
| ADC channels | 10+2 | 10+2 | 10+2 | 10+2 | 10+2 | 10+2 | 10+2 | 10+2 | 10+2 | 10+2 |
| Package | QFN32(5*5) | QFN32(5*5) | QFN32(5*5) | QFN32(5*5) | QFN32(5*5) | QFN32(5*5) | QFN32(5*5) | QFN32(5*5) | QFN32(5*5) | QFN32(4*4) |

**Table 1-3 `PY32F030 系列 SSOP24 产品规划及特征`** - package SSOP24:

| Part | PY32F030E18M | PY32F030E26M |
| --- | --- | --- |
| Flash memory (Kbyte) | 64 | 32 |
| SRAM (Kbyte) | 8 | 4 |
| General-purpose ports | 22 | 22 |
| ADC channels | 10+2 | 10+2 |

**Table 1-4 `PY32F030 系列 QFN24 产品规划及特征`** - package QFN24:

| Part | PY32F030E18U-E |
| --- | --- |
| Flash memory (Kbyte) | 64 |
| SRAM (Kbyte) | 8 |
| General-purpose ports | 23 |
| ADC channels | 10+2 |

**Table 1-5 `PY32F030 系列 QFN20 产品规划及特征`** - package QFN20:

| Part | PY32F030F18U | F17U | F16U | PY32F030F28U / -E | F27U | F26U |
| --- | --- | --- | --- | --- | --- | --- |
| Flash memory (Kbyte) | 64 | 48 | 32 | 64 | 48 | 32 |
| SRAM (Kbyte) | 8 | 6 | 4 | 8 | 6 | 4 |
| General-purpose ports | 18 | 18 | 18 | 18 | 18 | 18 |
| ADC channels | 5+2 | 5+2 | 5+2 | 8+2 | 8+2 | 8+2 |

**Table 1-6 `PY32F030 系列 TSSOP20 产品规划及特征`** - package TSSOP20:

| Part | PY32F030F18P | F17P | F16P | F28P | F27P | F26P | F38P | F46P |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Flash memory (Kbyte) | 64 | 48 | 32 | 64 | 48 | 32 | 64 | 32 |
| SRAM (Kbyte) | 8 | 6 | 4 | 8 | 6 | 4 | 8 | 4 |
| General-purpose ports | 18 | 18 | 18 | 18 | 18 | 18 | 18 | 18 |
| ADC channels | 2+2 | 2+2 | 2+2 | 8+2 | 8+2 | 8+2 | 9+2 | 8+2 |

> Note (converter): in the PDF the part numbers are printed wrapped (for example "PY32F0 30K18T"); short forms such as
> "K17T" stand for PY32F030K17T. Values that span several columns in the PDF are repeated in each column here.

### 5.2. CN 2.11 Comparator (COMP)

CN p. 16-17.

**2.11. 比较器(COMP) ("Comparator (COMP)")**

The chip integrates general purpose comparators (COMP), which can also be used together with the timers. The
comparators can be used as follows:

- triggered by an analog signal, to provide a wake-up from low-power modes;
- analog signal conditioning;
- a cycle-by-cycle current control loop, when connected to a PWM output of a timer.

**2.11.1. COMP 主要特性 ("COMP main features")**

- Each comparator has a configurable positive or negative input, for flexible voltage selection:
  - several I/O pins;
  - the supply VCC;
  - the output of the temperature sensor;
  - the internal reference voltage and 3 fractions of it provided by a divider (1/4, 1/2, 3/4).
- Configurable hysteresis.
- Programmable speed and power consumption.
- The output can be connected to an I/O or to a timer input as a trigger:
  - OCREF_CLR event (cycle-by-cycle current control);
  - brake, for fast PWM shutdown.

Each COMP can generate an interrupt, used to wake the chip from the low-power modes (sleep and stop mode) through EXTI.

### 5.3. New and changed pinouts

The figures are vector drawings with bitmap package outlines that carry only pin numbers; they are reproduced as
tables. Pin labels are as printed. QFN packages have an exposed pad labelled VSS.

**Figure 3-1 LQFP32 Pinout1 PY32F030K1xT (changed), Figure 3-4 QFN32(5\*5) Pinout3 PY32F030K3xU-E and Figure 3-5
QFN32(4\*4) Pinout4 PY32F030K4xU-E (new)** (CN p. 22-24):

| Pin | Fig. 3-1 LQFP32 K1 | Fig. 3-4 QFN32(5*5) K3 | Fig. 3-5 QFN32(4*4) K4 |
| --- | --- | --- | --- |
| 1 | VCC | VCC | VCC |
| 2 | PF0-OSCIN | PF0-OSCIN | PF0-OSCIN |
| 3 | PF1-OSCOUT | PF1-OSCOUT | PF1-OSCOUT |
| 4 | PF2-NRST | PF2-NRST | PF2-NRST |
| 5 | PF3 | PF3 | PF3 |
| 6 | PA0 | PA0 | PA0 |
| 7 | PA1 | PA1 | PA1 |
| 8 | PA2 | PA2 | PA2 |
| 9 | PA3 | PA3 | PA3 |
| 10 | PA4 | PA4 | PA4 |
| 11 | PA5 | PA5 | PA5 |
| 12 | PA6 | PA6 | PA6 |
| 13 | PA7 | PA7 | PA7 |
| 14 | PB0 | PB0 | PB0 |
| 15 | PB1 | PB1 | PB1 |
| 16 | VSS | PB2 | VSS |
| 17 | VCC | VCC | PB2 |
| 18 | PA8 | PA8 | PA8 |
| 19 | PA9-OSC32OUT | PA9-OSC32OUT | PA9-OSC32OUT |
| 20 | PA10-OSC32IN | PA10-OSC32IN | PA10-OSC32IN |
| 21 | PA11 | PA11 | PA11 |
| 22 | PA12 | PA12 | PA12 |
| 23 | PA13-SWD | PA13-SWD | PA13-SWD |
| 24 | PA14-SWC | PA14-SWC | PA14-SWC |
| 25 | PA15 | PA15 | PA15 |
| 26 | PB3 | PB3 | PB3 |
| 27 | PB4 | PB4 | PB4 |
| 28 | PB5 | PB5 | PB5 |
| 29 | PB6 | PB6 | PB6 |
| 30 | PB7 | PB7 | PB7 |
| 31 | PF4-BOOT0 | PF4-BOOT0 | PF4-BOOT0 |
| 32 | VSS | PB8 | PB8 |
| Exposed pad | - | VSS | VSS |

> Note (converter): Figure 3-5 (K4) has the same pin assignment as the Pinout2 figures 3-2/3-3 (K2). For Figure 3-4
> pin 17 see the note in [section 4.4](#44-cn-3-pin-configuration-en-4).

**Figure 3-6 SSOP24 Pinout1 PY32F030E1xM, Figure 3-7 SSOP24 Pinout2 PY32F030E2xM and Figure 3-8 QFN24 Pinout1
PY32F030E1xU-E** (new, CN p. 24-25):

| Pin | Fig. 3-6 SSOP24 E1 | Fig. 3-7 SSOP24 E2 | Fig. 3-8 QFN24 E1 |
| --- | --- | --- | --- |
| 1 | VCC | VCC | VCC |
| 2 | PF0-OSC_IN | PF0-OSC_IN | PF0-OSCIN |
| 3 | PF1-OSC_OUT | PF1-OSC_OUT | PF1-OSCOUT |
| 4 | PF2-NRST | PF2-NRST | PF2-NRST |
| 5 | PA0 | PA0 | PF3 |
| 6 | PA1 | PA1 | PA0 |
| 7 | PA2 | PA2 | PA1 |
| 8 | PA3 | PA3 | PA2 |
| 9 | PA4 | PA4 | PA3 |
| 10 | PA5 | PA5 | PA4 |
| 11 | PA6 | PA6 | PA5 |
| 12 | PA7 | PA7 | PA6 |
| 13 | PB0 | PB0 | PA7 |
| 14 | PB1 | PB1 | PB0 |
| 15 | PA12 | PB2 | PB1 |
| 16 | PA13 | PA13 | PB2 |
| 17 | PA14 | PA14 | PA10-OSC32IN |
| 18 | PA15 | PA15 | PA13-SWD |
| 19 | PB3 | PB3 | PA14-SWC |
| 20 | PB4 | PB4 | PA15 |
| 21 | PB5 | PB5 | PB3 |
| 22 | PF4-BOOT0 | PF4-BOOT0 | PB4 |
| 23 | PB8 | PB8 | PB5 |
| 24 | VSS | VSS | PB8 |
| Exposed pad | - | - | VSS |

**Figure 3-13 TSSOP20 Pinout3 PY32F030F3xP and Figure 3-14 TSSOP20 Pinout4 PY32F030F4xP** (new, CN p. 27):

| Pin | Fig. 3-13 TSSOP20 F3 | Fig. 3-14 TSSOP20 F4 |
| --- | --- | --- |
| 1 | PF4-BOOT0 | PA4 |
| 2 | PF0-OSC_IN | PA6 |
| 3 | PF1-OSC_OUT | PA7 |
| 4 | PF2-NRST | PB0 |
| 5 | PF3 | PB1 |
| 6 | PA0 | VSS |
| 7 | PA1 | VCC |
| 8 | PA2 | PA8 |
| 9 | PA3 | PA9 |
| 10 | PA4 | PA10 |
| 11 | PA5 | PA13-SWD |
| 12 | PA6 | PA14-SWC |
| 13 | PA7 | PA5/PB4 |
| 14 | PB1 | PF0-OSCIN |
| 15 | VSS | PF1-OSCOT |
| 16 | VCC | PF2-NRST |
| 17 | PA9 | PA0 |
| 18 | PA10 | PA1 |
| 19 | PA13 | PA2 |
| 20 | PA14 | PA3 |

> Note (converter): "PF1-OSCOT" (F4 pin 15) is printed so, for PF1-OSCOUT.

### 5.4. Table 3-3 SSOP24/QFN24 pin definitions

CN p. 33-37. Caption `表 3-3 SSOP24 引脚定义` ("Table 3-3 SSOP24 pin definitions"). Column headings: `封装类型`
("package type"), `复位` ("reset", the pin name after reset), `端口类型` ("port type"), `端口结构` ("port structure"),
Notes, `复用功能` ("alternate functions"), `附加功能` ("additional functions"). Alternate functions are comma-separated
in the printed order (top to bottom), as in the EN conversion.

| SSOP24 E1 | SSOP24 E2 | QFN24 E1 | Reset | Port type | Port structure | Notes | Alternate functions | Additional functions |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 1 | VCC | S | | | Digital power supply | |
| 2 | 2 | 2 | PF0-OSC_IN-(PF0) | I/O | COM | | SPI2_SCK, USART2_RX, TIM14_CH1, USART1_RX, USART2_TX, I²C_SDA | OSC_IN |
| 3 | 3 | 3 | PF1-OSC_OUT-(PF1) | I/O | COM | | SPI2_MISO, USART2_TX, USART1_TX, USART2_RX, I²C_SCL, SP1_NSS, TIM14_CH | OSC_OUT |
| 4 | 4 | 4 | PF2-NRST | I/O | RST | (1) | MCO, SPI2_MOSI, USART2_RX | NRST |
| - | - | 5 | PF3 | I/O | COM | | USART1_TX, USART2_TX, SPI2_MISO, SPI1_NSS, TIM3_CH3, RTC_OUT | COMP2_INP |
| 5 | 5 | 6 | PA0 | I/O | COM | | SPI2_SCK, USART1_CTS, LED_DATA_B, USART2_CTS, COMP1_OUT, TIM1_CH3, TIM1_CH1N, SPI1_MISO, USART2_TX, IR_OUT | ADC_IN0, COMP1_INM |
| 6 | 6 | 7 | PA1 | I/O | COM | | SPI1_SCK, USART1_RTS, USART2_RTS, LED_DATA_C, EVENTOUT, SPI1_MOSI, USART2_RX, TIM1_CH4, TIM1_CH2N, MCO | COMP1_INP, ADC_IN1 |
| 7 | 7 | 8 | PA2 | I/O | COM | | SPI1_MOSI, USART1_TX, USART2_TX, LED_DATA_D, COMP2_OUT, SPI1_SCK, TIM3_CH1, I²C_SDA | COMP2_INM, ADC_IN2 |
| 8 | 8 | 9 | PA3 | I/O | COM | | SPI2_MISO, USART1_RX, USART2_RX, LED_DATA_E, EVENTOUT, SPI1_MOSI, TIM1_CH1, I²C_SCL | COMP2_INP, ADC_IN3 |
| 9 | 9 | 10 | PA4 | I/O | COM | | SPI1_NSS, USART1_CK, SPI2_MOSI, LED_DATA_F, TIM14_CH1, USART2_CK, ENENTOUT, RTC_OUT, TIM3_CH3, USART2_TX | ADC_IN4 |
| 10 | 10 | 11 | PA5 | I/O | COM | | SPI1_SCK, LED_DATA_G, LPTIM_ETR, EVENTOUT, TIM3_CH2, USART2_RX, MCO | ADC_IN5 |
| 11 | 11 | 12 | PA6 | I/O | COM | | SPI1_MISO, TIM3_CH1, TIM1_BKIN, LED_DATA_DP, TIM16_CH1, COMP1_OUT, USART1_CK, RTC_OUT | ADC_IN6 |
| 12 | 12 | 13 | PA7 | I/O | COM | | SPI1_MOSI, TIM3_CH2, TIM1_CH1N, TIM14_CH1, TIM17_CH1, EVENTOUT, COMP2_OUT, USART1_TX, USART2_TX, I²C_SDA, SPI1_MISO | ADC_IN7 |
| 13 | 13 | 14 | PB0 | I/O | COM | | SPI1_NSS, TIM3_CH3, TIM1_CH2N, EVENTOUT, COMP1_OUT | ADC_IN8 |
| 14 | 14 | 15 | PB1 | I/O | COM | | TIM14_CH1, TIM3_CH4, TIM1_CH3N, EVENTOUT | COMP1_INM, ADC_IN9 |
| - | 15 | 16 | PB2 | I/O | COM | | USART1_RX, USART2_RX, SPI2_SCK | COMP1_INP |
| - | - | 17 | PA10 | I/O | COM | | SPI2_MOSI, USART1_RX, TIM1_CH3, TIM17_BKIN, USART2_RX, I2C_SDA, EVENTOUT, I2C_SCL, SPI1_NSS, USART1_TX, IR_OUT | OS32IN |
| 15 | - | - | PA12 | I/O | COM | | SPI1_MOSI, USART1_RTS, TIM1_ETR, USART2_RTS, EVENTOUT, I²C_SDA, COMP2_OUT | - |
| 16 | 16 | 18 | PA13(SWDIO) | I/O | COM | (2) | SWDIO, IR_OUT, EVENTOUT, SPI1_MISO, TIM1_CH2, USART1_RX, MCO | - |
| 17 | 17 | 19 | PA14(SWCLK) | I/O | COM | (2) | SWCLK, USART1_TX, USART2_TX, EVENTOUT, MCO | - |
| 18 | 18 | 20 | PA15 | I/O | COM_L | | SPI1_NSS, USART1_RX, USART2_RX, LED_COM0, EVENTOUT | - |
| 19 | 19 | 21 | PB3 | I/O | COM_L | | SPI1_SCK, TIM1_CH2, USART1_RTS, USART2_RTS, LED_COM1, EVENTOUT | COMP2_INM |
| 20 | 20 | 22 | PB4 | I/O | COM_L | | SPI1_MISO, TIM3_CH1, USART2_CTS, USART1_CTS, TIM17_BKIN, LED_COM2, EVENTOUT | COMP2_INP |
| 21 | 21 | 23 | PB5 | I/O | COM_L | | SPI1_MOSI, TIM3_CH2, TIM16_BKIN, USART2_CK, USART1_CK, LPTIM_IN1, LED_COM3, COMP1_OUT | - |
| 22 | 22 | - | PF4-BOOT0 | I/O | COM | (3) | - | BOOT0 |
| 23 | 23 | 24 | PB8 | I/O | COM | | SPI2_SCK, TIM16_CH1, I²C1_SCL, USART2_TX, EVENTOUT, LED_DATA_A, USART1_TX, SPI2_NSS, I²C_SDA, TIM17_CH1, IR_OUT | COMP1_INP |
| 24 | 24 | - | VSS | S | | | Ground | |

> Note (converter): as printed: "SP1_NSS" and "TIM14_CH" (PF1), "ENENTOUT" (PA4), "OS32IN" (PA10), "I²C1_SCL" (PB8),
> and PA10 with "I2C_" without superscript. QFN24 E1 has no PF4-BOOT0 and no VSS pin in the table (VSS is the exposed
> pad in Figure 3-8). The notes (1)-(3) are the notes under Table 3-4.

### 5.5. Table 3-4 QFN20/TSSOP20 pin definitions

CN p. 38-42, caption `表 3-4 QFN20/TSSOP20 引脚定义`. Given in full because of the new columns and the many removed
entries ([section 4.4](#44-cn-3-pin-configuration-en-4)).

| QFN20 F1 | QFN20 F2 | TSSOP20 F1 | TSSOP20 F2 | TSSOP20 F3 | TSSOP20 F4 | Reset | Port type | Port structure | Notes | Alternate functions | Additional functions |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 16 | 13 | 1 | 16 | 2 | 14 | PF0-OSC_IN-(PF0) | I/O | COM | | SPI2_SCK, USART2_RX, TIM14_CH1, USART1_RX, USART2_TX, I²C_SDA | OSC_IN |
| 17 | 14 | 2 | 17 | 3 | 15 | PF1-OSC_OUT-(PF1) | I/O | COM | | SPI2_MISO, USART2_TX, USART1_TX, USART2_RX, I²C_SCL, SP1_NSS, TIM14_CH | OSC_OUT |
| 18 | 15 | 3 | 18 | 4 | 16 | PF2-NRST | I/O | RST | (1) | MCO, SPI2_MOSI, USART2_RX | NRST |
| - | - | 4 | - | 5 | - | PF3 | I/O | COM | | USART1_TX, USART2_TX, SPI2_MISO, SPI1_NSS, TIM3_CH3, RTC_OUT | COMP2_INP |
| 19 | 16 | - | 19 | 6 | 17 | PA0 | I/O | COM | | SPI2_SCK, USART1_CTS, USART2_CTS, COMP1_OUT, TIM1_CH3, TIM1_CH1N, SPI1_MISO, USART2_TX, IR_OUT | ADC_IN0, COMP1_INM |
| 20 | 17 | - | 20 | 7 | 18 | PA1 | I/O | COM | | SPI1_SCK, USART1_RTS, USART2_RTS, EVENTOUT, SPI1_MOSI, USART2_RX, TIM1_CH4, TIM1_CH2N, MCO | ADC_IN1, COMP1_INP |
| 1 | 18 | 5 | 1 | 8 | 19 | PA2 | I/O | COM | | SPI1_MOSI, USART1_TX, USART2_TX, COMP2_OUT, SPI1_SCK, TIM3_CH1, I²C_SDA | ADC_IN2, COMP2_INM |
| 2 | 19 | 6 | 2 | 9 | 20 | PA3 | I/O | COM | | SPI2_MISO, USART1_RX, USART2_RX, EVENTOUT, SPI1_MOSI, TIM1_CH1, I²C_SCL | ADC_IN3, COMP2_INP |
| 3 | 20 | - | 3 | 10 | 1 | PA4 | I/O | COM | | SPI1_NSS, USART1_CK, SPI2_MOSI, TIM14_CH1, USART2_CK, ENENTOUT, RTC_OUT, TIM3_CH3, USART2_TX | ADC_IN4 |
| - | 1 | - | 4 | 11 | - | PA5 | I/O | COM | | SPI1_SCK, LPTIM_ETR, EVENTOUT, TIM3_CH2, USART2_RX, MCO | ADC_IN5 |
| - | 2 | - | 5 | 12 | 2 | PA6 | I/O | COM | | SPI1_MISO, TIM3_CH1, TIM1_BKIN, TIM16_CH1, COMP1_OUT, USART1_CK, RTC_OUT | ADC_IN6 |
| - | 3 | - | 6 | 13 | 3 | PA7 | I/O | COM | | SPI1_MOSI, TIM3_CH2, TIM1_CH1N, TIM14_CH1, TIM17_CH1, EVENTOUT, COMP2_OUT, USART1_TX, USART2_TX, I²C_SDA, SPI1_MISO | ADC_IN7 |
| - | - | - | - | - | 4 | PB0 | I/O | COM | | SPI1_NSS, TIM3_CH3, TIM1_CH2N, EVENTOUT, COMP1_OUT | ADC_IN8 |
| - | - | - | - | 14 | 5 | PB1 | I/O | COM | | TIM14_CH1, TIM3_CH4, TIM1_CH3N, EVENTOUT | ADC_IN9, COMP1_INM |
| 4 | 4 | 7 | 7 | 15 | 6 | VSS | S | | | Ground | |
| 5 | - | 8 | - | - | - | PB2 | I/O | COM | | USART1_RX, USART2_RX, SPI2_SCK | COMP1_INP |
| 6 | 6 | 9 | 9 | 16 | 7 | VCC | S | | | Digital power supply | |
| - | - | 10 | - | - | 8 | PA8 | I/O | COM | | SPI2_NSS, USART1_CK, TIM1_CH1, USART2_CK, MCO, EVENTOUT, USART1_RX, USART2_RX, SPI1_MOSI, I²C_SCL | - |
| 7 | - | 11 | - | 17 | 9 | PA9 | I/O | COM | | SPI2_MISO, USART1_TX, TIM1_CH2, MCO, I²C_SCL, EVENTOUT, I²C_SDA, TIM1_BK, SPI1_SCK, USART1_RX | OSC32OUT |
| 8 | - | 12 | - | 18 | 10 | PA10 | I/O | COM | | SPI2_MOSI, USART1_RX, TIM1_CH3, TIM17_BKIN, USART2_RX, I²C_SDA, EVENTOUT, I²C_SCL, SPI1_NSS, USART1_TX, IR_OUT | OS32IN |
| - | - | 13 | - | - | - | PA11 | I/O | COM | | SPI1_MISO, USART1_CTS, TIM1_CH4, EVENTOUT, USART2_CTS, I²C_SCL, COMP1_OUT | - |
| - | 5 | - | 8 | - | - | PA12 | I/O | COM | | SPI1_MOSI, USART1_RTS, TIM1_ETR, USART2_RTS, EVENTOUT, I²C_SDA, COMP2_OUT | - |
| 9 | 7 | 14 | 10 | 19 | 11 | PA13(SWDIO) | I/O | COM | (2) | SWDIO, IR_OUT, EVENTOUT, SPI1_MISO, TIM1_CH2, USART1_RX, MCO | - |
| 10 | 8 | 15 | 11 | 20 | 12 | PA14(SWCLK) | I/O | COM | (2) | SWCLK, USART1_TX, USART2_TX, EVENTOUT, MCO | - |
| - | - | - | - | - | 13 | PA15 | I/O | | | SPI1_NSS, USART1_RX, USART2_RX, EVENTOUT | - |
| - | - | - | - | - | - | PB3 | I/O | | | SPI1_SCK, TIM1_CH2, USART1_RTS, USART2_RTS, EVENTOUT | COMP2_INM |
| 11 | - | 16 | - | - | 13 | PB4 | I/O | | | SPI1_MISO, TIM3_CH1, USART2_CTS, USART1_CTS, TIM17_BKIN, EVENTOUT | COMP2_INP |
| 12 | 9 | 17 | 12 | - | - | PB5 | I/O | | | SPI1_MOSI, TIM3_CH2, TIM16_BKIN, USART2_CK, USART1_CK, LPTIM_IN1, COMP1_OUT | - |
| - | 10 | 18 | 13 | - | - | PB6 | I/O | COM | | USART1_TX, TIM1_CH3, TIM16_CH1N, USART2_TX, SPI2_MISO, I²C_SCL, LPTIM_ETR, EVENTOUT | COMP2_INP |
| 13 | 11 | 19 | 14 | - | - | PB7 | I/O | COM | | USART1_RX, SPI2_MOSI, TIM17_CH1N, USART2_RX, I²C_SDA, EVENTOUT | COMP2_INM, PVD_IN |
| 14 | 12 | 20 | 15 | 1 | - | PF4-BOOT0 | I/O | COM | (3) | - | BOOT0 |
| 15 | - | - | - | - | - | PB8 | I/O | COM | | SPI2_SCK, TIM16_CH1, I²C1_SCL, USART2_TX, EVENTOUT, USART1_TX, SPI2_NSS, I²C_SDA, TIM17_CH1, IR_OUT | COMP1_INP |
| - | - | - | - | - | - | VSS | S | | | Ground | |

Notes under the table (CN p. 42-43), the same content as EN:

1. `选择 PF2 或者 NRST 是通过 option bytes 进行配置。` ("PF2 or NRST is selected through the option bytes.")
2. After reset, PA13 and PA14 are configured as the SWDIO and SWCLK AF functions; the internal pull-up resistor of the
   former and the internal pull-down resistor of the latter are activated.
3. PF4-BOOT0 is in digital input mode by default, with the pull-down enabled.

### 5.6. CN 5.3.18 Internal reference voltage characteristics

CN p. 61. **5.3.18. 内置参考电压特性 ("Internal reference voltage characteristics")**

**Table 5-27 `内置参考电压特性` ("Internal reference voltage characteristics")**

| Symbol | Parameter | Minimum | Typical | Maximum | Unit |
| --- | --- | --- | --- | --- | --- |
| VREFINT | Internal reference voltage | 1.17 | 1.2 | 1.23 | V |
| Tstart_vrefint | Start time of internal reference voltage | - | 10 | 15 | us |
| Tcoeff | Temperature coefficient | - | - | 100(1) | ppm/℃ |
| Ivcc | Current consumption from VCC | - | 12 | 20 | uA |

1. Guaranteed by design, not tested in production.

### 5.7. Changed electrical tables

**Table 5-22 `输出电压特性` ("Output voltage characteristics")** (CN p. 58-59), complete:

| Symbol | Parameter(1) | Condition | Minimum | Maximum | Unit |
| --- | --- | --- | --- | --- | --- |
| VOL | COM IO output low level | IOL = 8 mA, VCC ≥ 2.7 V | - | 0.4 | V |
| VOL | COM IO output low level | IOL = 4 mA, VCC = 1.8 V | - | 0.5 | V |
| VOL(3) | COM_L IO(2) output low level | IOL = 20 mA, VCC ≥ 2.7 V | - | 0.7 | V |
| VOL(3) | COM_L IO(2) output low level | IOL = 10 mA, VCC = 1.8 V | - | 0.6 | V |
| VOL(3) | COM_L IO(2) output low level | IOL = 40 mA, VCC ≥ 2.7 V | - | 0.7 | V |
| VOL(3) | COM_L IO(2) output low level | IOL = 20 mA, VCC = 1.8 V | - | 0.6 | V |
| VOL(3) | COM_L IO(2) output low level | IOL = 60 mA, VCC ≥ 2.7 V | - | 0.7 | V |
| VOL(3) | COM_L IO(2) output low level | IOL = 30 mA, VCC = 1.8 V | - | 0.6 | V |
| VOL(3) | COM_L IO(2) output low level | IOL = 80 mA, VCC ≥ 2.7 V | - | 0.7 | V |
| VOL(3) | COM_L IO(2) output low level | IOL = 40 mA, VCC = 1.8 V | - | 0.6 | V |
| VOH | COM IO output high level | IOH = 8 mA, VCC ≥ 2.7 V | VCC–0.4 | - | V |
| VOH | COM IO output high level | IOH = 4 mA, VCC = 1.8 V | VCC–0.5 | - | V |

1. IO types: see the pin definition terms and symbols.
2. The COM_L IO current 80 mA / 60 mA / 40 mA / 20 mA can be set by software.
3. Data based on characterization results, not tested in production.

**Table 5-25 `比较器特性` ("Comparator characteristics")(1)** (CN p. 60), complete (the parameter texts are printed in
English):

| Symbol | Parameter | Condition | | Minimum | Typical | Maximum | Unit |
| --- | --- | --- | --- | --- | --- | --- | --- |
| VIN | Input voltage range | - | | 0 | - | VCC | V |
| VBG | Scale input voltage | - | | VREFINT | | | V |
| VSC | Scaler offset voltage | - | | - | ±5 | ±10 | mV |
| IDD(SCALER) | Scaler static consumption | - | | - | 0.8 | 1 | uA |
| tSTART_SCALER | Scaler startup time | - | | - | 100 | 200 | us |
| tSTART | Startup time to reach propagation delay specification | High-speed mode | | - | - | 5 | us |
| tSTART | Startup time to reach propagation delay specification | Medium-speed mode | | - | - | 15 | us |
| tD | Propagation delay | 200 mV step; 100 mV overdrive | High-speed mode | - | 40 | 70 | ns |
| tD | Propagation delay | 200 mV step; 100 mV overdrive | Medium-speed mode | - | 0.9 | 2.3 | us |
| tD | Propagation delay | >200 mV step; 100 mV overdrive | High-speed mode | - | - | 85 | ns |
| tD | Propagation delay | >200 mV step; 100 mV overdrive | Medium-speed mode | - | - | 3.4 | us |
| Voffset | Offset error | - | | - | ±5 | - | mV |
| Vhys | hysteresis | No hysteresis | | - | 0 | - | mV |
| Vhys | hysteresis | With hysteresis | | - | 20 | - | mV |
| IDD | consumption | Medium-speed mode; No deglitcher | Static | - | 5 | - | uA |
| IDD | consumption | Medium-speed mode; No deglitcher | With 50 kHz and ±100 mv overdrive square signal | - | 6 | - | uA |
| IDD | consumption | Medium-speed mode; With deglitcher | Static | - | 7 | - | uA |
| IDD | consumption | Medium-speed mode; With deglitcher | With 50 kHz and ±100 mv overdrive square signal | - | 8 | - | uA |
| IDD | consumption | High-speed mode; No deglitcher | Static | - | 250 | - | uA |
| IDD | consumption | High-speed mode; No deglitcher | With 50 kHz and ±100 mv overdrive square signal | - | 250 | - | uA |

1. Guaranteed by design, not tested in production.

> Note (converter): VREFINT for VBG spans the minimum, typical and maximum columns in the PDF.

### 5.8. New and changed package drawings

All dimensions in millimetres ("Common Dimensions (Unit of Measure=millimeters)"); "Note: 1. Dimensions are not to
scale" under each table.

**6.1 LQFP32 `封装尺寸` ("package dimensions")** (CN p. 66): drawing title LQFP32L(0707X1.4-0.8), drawing no. LQFP-32,
**REV B**. The drawing is the same as EN 7.1. Table (changed row in bold):

| Symbol | Min | Typ | Max |
| --- | --- | --- | --- |
| A | - | - | 1.600 |
| A1 | 0.050 | - | 0.150 |
| A2 | 1.350 | 1.400 | 1.450 |
| A3 | 0.590 | 0.640 | 0.690 |
| b | 0.330 | - | 0.410 |
| **c** | **0.130** | **-** | **0.170** |
| D | 8.800 | 9.000 | 9.200 |
| D1 | 6.900 | 7.000 | 7.100 |
| E | 8.800 | 9.000 | 9.200 |
| E1 | 6.900 | 7.000 | 7.100 |
| e | | 0.800BSC | |
| L | 0.450 | - | 0.750 |
| L1 | | 1.000REF | |
| θ | 0 | - | 7° |

**6.3 QFN32(4\*4) `封装尺寸` ("package dimensions")** (CN p. 68, new):

![QFN32(4*4) package drawing](img/py32f030-datasheet-rev1.15-zh/PY32F030_Datasheet-zh-Rev1.15.pdf-67-0.png)

*Figure (no number). QFN32 4x4 mm package drawing: top, side and bottom view, dimension table. Title "Puya QFN32L
4X4X0.75-0.4PITCH POD", drawing no. QRPD-0060, REV 1.0.*

| Symbol | Min | Typ | Max |
| --- | --- | --- | --- |
| A | 0.700 | 0.750 | 0.800 |
| A1 | 0.000 | 0.020 | 0.050 |
| b | 0.150 | 0.200 | 0.250 |
| c | 0.180 | 0.200 | 0.250 |
| D | 3.900 | 4.000 | 4.100 |
| D2 | 2.700 | 2.800 | 2.900 |
| E | 3.900 | 4.000 | 4.100 |
| E2 | 2.700 | 2.800 | 2.900 |
| e | | 0.400BSC | |
| Nd | | 2.800BSC | |
| Ne | | 2.800BSC | |
| b1 | | 0.140REF | |
| L | 0.250 | 0.300 | 0.350 |
| h | 0.300 | 0.350 | 0.400 |

**6.4 QFN24 `封装尺寸` ("package dimensions")** (CN p. 69, new):

![QFN24 package drawing](img/py32f030-datasheet-rev1.15-zh/render-p69-qfn24-package.png)

*Figure (no number). QFN24 3x3 mm package drawing (rendered from the vector drawing on CN p. 69): top view, side view,
bottom view with the exposed thermal pad zone, and two alternative lead shapes marked "Note 2". Title "Puya QFN24
3x3x0.55-0.35PITCH POD", drawing no. QRPD-0074, REV 1.0.*

| Symbol | Min | Typ | Max |
| --- | --- | --- | --- |
| A | 0.500 | 0.550 | 0.600 |
| A1 | 0.000 | 0.020 | 0.050 |
| b | 0.120 | 0.170 | 0.230 |
| c | | 0.152REF | |
| D | | 3.000BSC | |
| D2 | 1.600 | 1.700 | 1.800 |
| E | | 3.000BSC | |
| E2 | 1.600 | 1.700 | 1.800 |
| e | | 0.350BSC | |
| Nd | | 1.750BSC | |
| Ne | | 1.750BSC | |
| L | 0.250 | 0.300 | 0.350 |
| h | | 0.250BSC | |

Note: 1. Dimensions are not to scale. 2. Have two lead shape can be compatible with each other (as printed in English).

**6.5 SSOP24 `封装尺寸` ("package dimensions")** (CN p. 70, new):

![SSOP24 package drawing](img/py32f030-datasheet-rev1.15-zh/render-p70-ssop24-package.png)

*Figure (no number). SSOP24 package drawing (rendered from the vector drawing on CN p. 70): top view, side views with
lead detail, dimension table. Title "Puya SSOP24 POD", drawing no. QRPD-0045, REV 1.0.*

| Symbol | Min | Typ | Max |
| --- | --- | --- | --- |
| A | - | - | 1.750 |
| A1 | 0.100 | - | 0.250 |
| A2 | 1.300 | 1.400 | 1.500 |
| b | 0.230 | - | 0.310 |
| c | 0.200 | - | 0.240 |
| D | 8.550 | 8.650 | 8.750 |
| E | 5.800 | 6.000 | 6.200 |
| E1 | 3.800 | 3.900 | 4.000 |
| e | | 0.635BSC | |
| h | 0.300 | - | 0.500 |
| L | 0.500 | - | 0.800 |
| L1 | | 1.050REF | |
| θ | 0 | - | 8° |

**6.7 TSSOP20 `封装尺寸` ("package dimensions")** (CN p. 72, REV B, changed):

![TSSOP20 package drawing REV B](img/py32f030-datasheet-rev1.15-zh/PY32F030_Datasheet-zh-Rev1.15.pdf-71-0.png)

*Figure (no number). TSSOP20 package drawing, title TSSOP20, drawing no. TSSOP-20, REV B. Same views as EN 7.4.*

| Symbol | Min | Typ | Max |
| --- | --- | --- | --- |
| A | - | - | 1.200 |
| A1 | 0.050 | - | 0.150 |
| A2 | 0.800 | 1.000 | 1.050 |
| A3 | 0.340 | 0.440 | 0.540 |
| b | 0.200 | - | 0.280 |
| c | 0.100 | - | 0.190 |
| D | 6.400 | 6.500 | 6.600 |
| E | 6.200 | 6.400 | 6.600 |
| E1 | 4.300 | 4.400 | 4.500 |
| e | | 0.650BSC | |
| L | 0.450 | 0.600 | 0.750 |
| L1 | | 1.000REF | |
| θ | 0 | - | 8° |

### 5.9. CN 7 Ordering information

CN p. 73. The diagram is printed in English.

![Ordering information](img/py32f030-datasheet-rev1.15-zh/PY32F030_Datasheet-zh-Rev1.15.pdf-72-0.png)

*Figure (no number). Ordering code diagram; its content is reproduced below.*

Example: PY 32 F 030 K1 8 T 6 x - X

| Field | Example | Values |
| --- | --- | --- |
| Company | PY | |
| Product family | 32 | ARM® based 32-bit microcontroller |
| Product type | F | F = General purpose |
| Sub-family | 030 | 030 = PY32F030xx |
| Pin count | K1 | F1 = 20 pins Pinout1; F2 = 20 pins Pinout2; F3 = 20 pins Pinout3; F4 = 20 pins Pinout4; E1 = 24 pins Pinout1; E2 = 24 pins Pinout2; K1 = 32 pins Pinout1; K2 = 32 pins Pinout 2; K3 = 32 pins Pinout 3; K4 = 32 pins Pinout 4 |
| User code memory size | 8 | 3 = 8Kbytes; 4 = 16 Kbytes; 6 = 32 Kbytes; 7 = 48 Kbytes; 8 = 64 Kbytes |
| Package | T | P = TSSOP; U = QFN; T = LQFP; M = SSOP |
| Temperature range | 6 | 6 = -40℃ to +85℃ |
| Options | x | xxx = code ID of programmed parts(includes packing type); TR = tape and reel packing; TU = Tube Packing; blank = tray packing |
| Delimiter character | - | |
| Version | X | X = Version X |

### 5.10. CN 8 Version history

CN p. 74-75, `版本历史` ("Version history"). Columns `版本` ("version"), `日期` ("date"), `更新记录` ("change
record"). Section and table numbers in the entries are as printed (older numbering).

| Version | Date | Change record |
| --- | --- | --- |
| V1.0 | 2021.10.20 | Initial version |
| V1.1 | 2021.12.09 | 1. Deleted the SSOP24 package information 2. Added "TU= Tube Packing" to the ordering information 3. Section 6.3.9, modified parameters |
| V1.2 | 2021.12.28 | 1. Modified the format 2. Section 6.3.4, modified parameters 3. Section 6.3.16, modified parameters 4. Section 4, LQFP32 Pinout1 pin configuration modified |
| V1.3 | 2022.1.13 | 1. Added section 6.3.11 2. Modified section 3.15, modified parameters 3. Added the TSSOP20/QFN20 Pinout2 package |
| V1.4 | 2022.1.24 | 1. Table 6-18, modified parameters 2. Table 6-33, modified parameters 3. Section 8, modified parameters |
| V1.5 | 2022.3.24 | 1. Added F2 to the ordering information 2. Added section 6.3.18 3. Table 6-25, modified parameters |
| V1.6 | 2022.4.21 | 1. Added the TSSOP20 Pinout3 package 2. Upgraded the TSSOP20 package dimensions to REV B |
| V1.7 | 2022.6.9 | 1. Added section 3.11 2. Upgraded the LQFP32 package dimensions to REV B 3. Added the SSOP24 Pinout1 package |
| V1.8 | 2022.7.26 | 1. Modified the format 2. Deleted the QFN32 PINOUT1 information |
| V1.9 | 2022.9.29 | 1. Added the SSOP24 Pinout2 package |
| V1.10 | 2022.11.02 | 1. Added the TSSOP20 Pinout4 package |
| V1.11 | 2022.12.13 | 1. Corrected known errors |
| V1.12 | 2022.12.23 | 1. Updated the function descriptions |
| V1.13 | 2023.05.23 | 1. Added the cover 2. Modified the format |
| V1.14 | 2023.11.14 | 1. Added the LQFP32 Pinout2 - E package 2. Added the QFN32(5*5) Pinout3 - E package 3. Added the QFN24 Pinout1 - E package 4. Added the QFN20 Pinout2 - E package |
| V1.15 | 2023.11.29 | 1. Added the QFN32(4*4) Pinout4 - E package |

> Note (converter): V1.1 "deleted SSOP24" and V1.7/V1.9 "added SSOP24 Pinout1/Pinout2" are both as printed. The V1.1
> to V1.4 entries match EN section 9. The history does not mention the pin table changes (LPUART, LED functions,
> Table 3-1 note), the RTC clock source or the Table 5-22 change listed in [section 4](#4-differences-by-section); they
> may be part of V1.11 "corrected known errors" or V1.12 "updated the function descriptions" [inference].

### 5.11. Statement

CN p. 75, after the version history: a line "Puya Semiconductor Co., Ltd." and the heading `声明` ("Statement"):

Puya Semiconductor (Shanghai) Co., Ltd. (hereinafter "Puya") reserves the right to change, correct, enhance and modify
Puya products and/or this document without further notice. Users can obtain the latest relevant information about the
products before placing an order.

Puya products are sold under the terms and conditions of sale in force at the time of the order.

Users are fully responsible for the selection and use of Puya products; where they are used in the user's own products
or in products of a designated third party, Puya provides no service support and assumes no liability for such
products.

Puya grants no licence, express or implied, to any intellectual property right herein.

If Puya products are resold under terms that differ from those set out here, any warranty commitment by Puya for such
products is void.

Any graphics or words bearing Puya or the Puya logo are trademarks of Puya. All other product or service names are the
property of their respective owners.

The information in this document supersedes and replaces the information in previous versions.

普冉半导体(上海)股份有限公司 - 保留所有权利 ("Puya Semiconductor (Shanghai) Co., Ltd. - All rights reserved")

## 6. Summary for the PY32F030K28 in the HLK-LD2410S

- **Part.** K28 = 32 pins Pinout2, 64 Kbyte flash, 8 Kbyte SRAM, 30 general-purpose ports, 10+2 ADC channels (CN
  Tables 1-1, 1-2). CN lists PY32F030K28T (LQFP32) also as "-E" version and PY32F030K28U (QFN32 5x5).
- **Pinout.** The Pinout2 assignment (pin 1 VCC, 16 VSS, 17 PB2, 32 PB8) is unchanged from EN Figures 4-2/4-4; CN
  Table 3-2 differs from EN Table 4-2 only by the removed LPUART entries (PA2, PA6, PB1), EVENTOUT on PA6, the
  "TIM14_CH1" fix on PF1 and the single TIM1_CH4 on PA11. The SPI, USART and DMA descriptions and the AF maps are
  unchanged.
- **Memory, flash, option bytes, UID, bootloader, clocks.** Unchanged: memory map, flash program/erase times and
  endurance, option bytes at 0x1FFF 0E80, UID at 0x1FFF 0E00, USART boot loader in system memory, clock tree. The only
  memory-map change is the PWR/RTC access width footnote.
- **Electrical.** Changed: COM_L (PA15, PB3-PB5) output low voltage up to 0.7 V, comparator timing and hysteresis;
  new: VREFINT 1.17-1.23 V. Reset state of the ports: CN says analog input, EN floating input.
