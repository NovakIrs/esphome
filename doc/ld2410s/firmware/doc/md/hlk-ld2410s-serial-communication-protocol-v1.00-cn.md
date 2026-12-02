# HLK-LD2410S Serial Communication Protocol V1.00 (Chinese edition) — differences from the English edition

| | |
| --- | --- |
| Title (as printed) | HLK-LD2410S 低功耗人体存在感应模组 串口通信协议 (HLK-LD2410S low-power human presence sensing module, serial communication protocol) |
| Vendor | 深圳市海凌科电子有限公司 (Shenzhen Hi-Link Electronic Co., Ltd.) |
| Version (as printed) | V1.00 |
| Revised date (as printed) | 2024-8-23 |
| Copyright (as printed) | 版权所有@深圳市海凌科电子有限公司 (Copyright @ Shenzhen Hi-Link Electronic Co., Ltd.) |
| Source file name | `HLK-LD2410S-串口通信协议-V1.00 .pdf` (13 PDF pages: cover, table of contents and 11 numbered pages) |
| Source | <https://h.hlktech.com/download/HLK-LD2410S-24G/2/> |
| Downloaded | 29. 11. 2026 |
| sha256 | `9ca30b5f8ecb1f33764885930f8cdef4704e3dda8fa2fa2f5442b606fb3b4d1c` |
| Local copy | [../raw/HLK-LD2410S-串口通信协议-V1.00.pdf](<../raw/HLK-LD2410S-串口通信协议-V1.00.pdf>) (stored without the space before `.pdf`; same sha256) |
| English edition | [hlk-ld2410s-serial-communication-protocol-v1.00.md](hlk-ld2410s-serial-communication-protocol-v1.00.md) (source `../raw/HLK-LD2410S_serial_communication_protocol-V1.00.pdf`, 15 PDF pages) |

This is **not** a full translation. It lists only where the Chinese edition differs from the English edition. Content
that is the same in both editions is in the English conversion linked above. Chinese text is quoted as printed,
followed by an English translation by the converter. "CN p. N" is the printed page number of the Chinese edition
(PDF page N + 2); "EN p. N" is the printed page number of the English edition (equal to its PDF page number).

## Contents

- [Summary](#summary)
- [Section and page map](#section-and-page-map)
- [Differences](#differences)
  - [D1. Document layout and front/back matter](#d1-document-layout-and-frontback-matter)
  - [D2. Table 1-2: J2 pin labels](#d2-table-1-2-j2-pin-labels)
  - [D3. Table 1-2: meaning of the OT2 levels](#d3-table-1-2-meaning-of-the-ot2-levels)
  - [D4. Section 2: description of the sensor](#d4-section-2-description-of-the-sensor)
  - [D5. Section 2.2.9: name of the second factor](#d5-section-229-name-of-the-second-factor)
  - [D6. Minor wording and typos](#d6-minor-wording-and-typos)
- [Errors shared by both editions](#errors-shared-by-both-editions)
- [Figures](#figures)

## Summary

The two editions are the same document. Version (V1.00), revised date (2024-8-23), version history (1.00, 2024/8/23,
"初版" = first edition), chapter and section structure (1, 1.1, 2, 2.1, 2.2, 2.2.1 to 2.2.13, 3) and every command
word, command value, frame byte, example, table value and range are identical. No command, field, default or step
exists in only one edition.

The differences are:

- layout: the Chinese edition has no "Technical support and contact information" page, and its pages are numbered
  1 to 11 instead of 3 to 14 ([D1](#d1-document-layout-and-frontback-matter));
- Table 1-2 labels the J2 pins correctly as `J2Pin1` to `J2Pin5`; the English edition prints `J1Pin1` to `J1Pin5`
  ([D2](#d2-table-1-2-j2-pin-labels));
- a few places where the English translation is garbled or uses odd words (sensor description, OT2 levels, "Retention
  factor") ([D3](#d3-table-1-2-meaning-of-the-ot2-levels), [D4](#d4-section-2-description-of-the-sensor),
  [D5](#d5-section-229-name-of-the-second-factor)).

The inconsistencies that the English conversion marks with "Note (converter)" (for example the 0x007A command value,
the 0x0071 ACK length, the trigger threshold example) are printed the same way in the Chinese edition; see
[Errors shared by both editions](#errors-shared-by-both-editions).

PDF metadata (not printed in the document): the Chinese PDF was created 2024-08-23 with WPS, and its metadata title is
"HLK-LD2410S用户手册" (HLK-LD2410S user manual); the English PDF was created 2024-09-21 with WPS.

## Section and page map

| Section | CN page | EN page |
| --- | --- | --- |
| Cover | PDF p. 1 | p. 1 |
| Table of contents | PDF p. 2 | p. 2 |
| 1. Hardware description, 1.1 Hardware LD2410S | 1 | 3 |
| 2. Communication protocol, 2.1 Format of reported data | 2 | 4-5 |
| 2.2.1, 2.2.2 | 3 | 5 |
| 2.2.3, 2.2.4 | 4 | 6 |
| 2.2.5 | 4-5 | 7 |
| 2.2.6 | 5 | 7 |
| 2.2.7 (and Table 2-2) | 5-6 | 8 |
| 2.2.8 | 6 | 9 |
| 2.2.9 | 6-7 | 9 |
| 2.2.10 | 7 | 10 |
| 2.2.11 | 8 | 11 |
| 2.2.12 | 9 | 12 |
| 2.2.13 | 10 | 12-13 |
| 3. Version history | 11 | 14 |
| Technical support and contact information | (none) | 15 |

## Differences

### D1. Document layout and front/back matter

| Item | Chinese edition | English edition |
| --- | --- | --- |
| Page count | 13 PDF pages; numbered pages "第 1 页 共 11 页" (page 1 of 11) to "第 11 页 共 11 页" | 15 PDF pages; numbered "Page 3 … 15 pages in total" to "Page 15 15 pages in total" (page 3 reads "32 pages in total") |
| Page header | "串口通信协议" (serial communication protocol) on every page | "Serial Communication Protocol"; the table of contents page (EN p. 2) has the header "User manual" |
| Last page | Section 3 "版本历史" (version history), CN p. 11 | Section 3 on EN p. 14, then a "Technical support and contact information" page (EN p. 15) with the Hi-Link logo, address, phone, e-mail and website; this page and its table of contents entry do not exist in the Chinese edition |
| Cover photo | Module photo, larger and cropped closer | Same module photo, smaller; no other difference (no text in either photo) |

### D2. Table 1-2: J2 pin labels

CN p. 1, section 1.1, "表 1-2 J2 引脚说明" (Table 1-2 J2 pin description) — EN p. 3, section 1.1, Table 1-2.

| Chinese edition (as printed) | English edition (as printed) |
| --- | --- |
| `J2Pin1` … `J2Pin5` | `J1Pin1` … `J1Pin5` |

The Chinese edition labels the five J2 header pins `J2Pin1` (3V3) to `J2Pin5` (OT2). The English edition repeats the
J1 prefix from Table 1-1, which is wrong for a table titled "J2 pin description". Names, functions and voltage ranges
are the same in both.

### D3. Table 1-2: meaning of the OT2 levels

CN p. 1, Table 1-2, row J2Pin5 — EN p. 3, Table 1-2, row "J1Pin5".

- Chinese: "IO，用于上报检测状态：高电平为有人，低电平为无人"
- Translation: "IO, used to report the detection state: high level means someone is present, low level means no one is
  present."
- English edition: "IO, which is used to report the detection status: the high level is manned, and the low level is
  unmanned"

Same meaning; "有人/无人" (someone present / no one present) is translated as "manned/unmanned" in the English
edition. The same word pair is translated "Unmanned delay time" / "Unattended delay time" for "无人延迟时间" (no-one
delay time) in Table 2-2 and sections 2.2.7 and 2.2.8 (CN p. 5-6, EN p. 8-9).

### D4. Section 2: description of the sensor

CN p. 2, section 2 "通信协议" (communication protocol), first paragraph — EN p. 4, section 2.

- Chinese: "HLK-LD2410S电池供电超低功耗人体存在毫米波传感器通过串口（TTL 电平）与外界通信。"
- Translation: "The HLK-LD2410S battery-powered, ultra-low-power human presence millimeter-wave sensor communicates
  with the outside world through a serial port (TTL level)."
- English edition: "HLK-LD2410S battery-powered Ultra-low power consumption The human body has a millimeter-wave
  sensor to communicate with the outside world through a serial port (TTL level)."

The English sentence is a garbled machine translation of "人体存在" (human presence); the Chinese says only that the
sensor is a battery-powered, ultra-low-power human presence mmWave sensor that talks over a TTL serial port.

### D5. Section 2.2.9: name of the second factor

CN p. 6-7, section 2.2.9 "自动更新门限命令" (automatically update threshold command) — EN p. 9, section 2.2.9.

| Chinese (as printed) | Translation | English edition |
| --- | --- | --- |
| 00 02 触发系数 | 00 02 trigger factor | 00 02 Trigger factor |
| 00 01 保持系数 | 00 01 hold factor | 00 01 Retention factor |
| 00 78 扫描时间 | 00 78 scan time | 00 78 Scanning time |

"保持" is the same word as in "保持门限" (hold threshold, commands 0x0076/0x0077), so the second parameter is the
**hold** factor; the English "Retention factor" hides that link. The values are the same. Neither edition gives the
unit of the scan time.

### D6. Minor wording and typos

None of these change the meaning.

| Place | Chinese edition | English edition |
| --- | --- | --- |
| CN p. 3 / EN p. 5, section 2.2.2, footnote 1 | "此表格中，X 表示版本号。" (In this table, X represents the version number.) — capital X | "In this table, x represents the version number" — lower-case x |
| CN p. 6 / EN p. 8, Table 2-2 title | "通用参的参数字与取值范围定义" — a character is missing ("通用参" for "通用参数", common parameter) | "The definition of Parameter word and value range of the common parameter" |
| CN p. 5-6 / EN p. 8-9, sections 2.2.7 and 2.2.8 headings | "写入通用参数命令" / "读取通用参数命令" (write / read **common** parameter command) — the same term in both | "Write generic parameter commands" / "Read common parameter commands" — two different words for the same term |
| CN p. 2 / EN p. 4, section 2.1 | "极简数据" (minimal data), used throughout | "minimal data" and once "minimalist data format" |

## Errors shared by both editions

The following are printed identically in the Chinese edition, so the Chinese edition does not resolve them. Each is
described by a "Note (converter)" in the English conversion.

| Section (CN page / EN page) | Shared error |
| --- | --- |
| 2.2.1 (3 / 5) | Command value text "00 00 00 01 00 00 标准数据输出模式" (standard data output mode) differs from the send frame `00 00 01 00 00 00`. |
| 2.2.2 (3 / 5) | ACK version fields printed as placeholders `0x100`, `0x 00`, `0x 00`. |
| 2.2.3 (4 / 6) | Text "返回值: 2 字节协议版本（0x0001）" (return value: 2-byte protocol version 0x0001), but the ACK carries `使能成功` (enable success) `00 00`, `协议版本号` (protocol version) `03 00` and `缓冲区大小` (buffer size) `80 00`. |
| 2.2.8 (6 / 9) | Return value "(4 字节参数字) * N" ((4-byte parameter word) × N); ACK length `1A 00` although the data is 28 bytes. |
| 2.2.9 (6-7 / 9) | Command values written `00 02`, `00 01`, `00 78` but sent as `02 00`, `01 00`, `78 00`; "ACK（成功）" (ACK, success) shows only the progress report frame. |
| 2.2.10 (7 / 10) | Example list `[50, 46, 34, 32, 32, 32, 32, 32, 50, 46, 34, 32, 32, 32, 32, 32]` does not match the frame bytes (gate 2 `2E`, gate 10 `20`, gates 11-15 `1E`). |
| 2.2.11 (8 / 11) | Same example list; ACK bytes gate 2 `22`, gate 10 `20`, gates 11-15 `1E`. |
| 2.2.11, 2.2.13 (8, 10 / 11, 12-13) | Return value text does not mention the 2-byte ACK status that the example ACK carries. |
| Table 2-2 (6 / 8) | Distance gate ranges `1~16` and `0~16` while the gate commands cover gates 0-15. |

## Figures

No figure carries information that exists only in the Chinese edition, so none was extracted.

- Figure 1-1 (a) front and (b) back (CN p. 1, EN p. 3): the same photos with the same red outlines and pin numbers;
  the back photo is cropped slightly differently (564 × 556 px in the Chinese PDF, 536 × 536 px in the English PDF).
  The captions are "（a）正面" (front), "（b）反面" (back) and "图 1-1 硬件 LD2410S 正面与反面实物图" (Figure 1-1 photos of
  the front and back of the hardware LD2410S). The English conversion already has these photos in
  `img/serial_protocol/`.
- Cover photo: see [D1](#d1-document-layout-and-frontback-matter).
