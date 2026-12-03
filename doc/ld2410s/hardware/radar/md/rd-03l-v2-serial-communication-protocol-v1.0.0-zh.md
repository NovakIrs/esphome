# Ai-Thinker Rd-03L_V2 - Serial communication protocol (V1.0.0, Chinese edition)

| | |
| --- | --- |
| Vendor | Shenzhen Ai-Thinker Technology Co., Ltd. |
| Title (as printed) | `Rd-03L_V2串口通讯协议` ("Rd-03L_V2 serial communication protocol") |
| Version (as printed) | V1.0.0 |
| Date (as printed) | 2025/07/01 (document history table, "首次制定" = "first issue", created by 韦婕 (Wei Jie), approver empty); cover: "版权 ©2025" ("Copyright ©2025") |
| Copyright (as printed) | "版权 ©2025" on the cover; no page footer |
| Source file | [Rd-03L_V2_Serial_Communication_Protocol-zh-V1.0.0.pdf](../raw/Rd-03L_V2_Serial_Communication_Protocol-zh-V1.0.0.pdf) (18 PDF pages) |
| Downloaded | 2026-12-03 from <https://aithinker-static.oss-cn-shenzhen.aliyuncs.com/docs/Public%20Document%20Center/Radar/rd-03/Rd-03L_V2/Support/Rd-03L_V2_v1.0.0_serial_communication_protocol_cn.pdf> (product page <https://docs.ai-thinker.com/en/Rd-03L_V2/>) |
| File sha256 | `7d707b69d118b5df134669a55139235bac71c3d1a2a9669bc255088306263ab0` |
| English edition | [rd-03l-v2-serial-communication-protocol-v1.0.0.md](rd-03l-v2-serial-communication-protocol-v1.0.0.md), converted from [Rd-03L_V2_Serial_Communication_Protocol-en-V1.0.0.pdf](../raw/Rd-03L_V2_Serial_Communication_Protocol-en-V1.0.0.pdf) (18 PDF pages, sha256 `260b1000fb9383c2abbfbd49039a363217f16edaecbcb1168fc9442870e48ecc`) |
| Content of this file | No full translation: the Chinese edition is the same document as the English edition. This file lists every content difference against the English PDF (compared page by page against the PDF, not against its conversion), and the errors that both editions share |

Use the [English conversion](rd-03l-v2-serial-communication-protocol-v1.0.0.md) for the protocol itself. Chinese text
quoted below is followed by the converter's English translation in parentheses. "CN p. N" and "EN p. N" are PDF page
numbers; neither PDF prints page numbers in a footer. Lines starting with "> Note (converter):" were added by the
converter.

## Contents

- [Summary](#summary)
- [Section and page map](#section-and-page-map)
- [Differences](#differences)
  - [D1. Command codes of 0x0070-0x0077 printed byte-swapped](#d1-command-codes-of-0x0070-0x0077-printed-byte-swapped)
  - [D2. Sections 2.2.12 and 2.2.13 exist only in the English edition](#d2-sections-2212-and-2213-exist-only-in-the-english-edition)
  - [D3. Table 2: threshold description "0~15 distance gates" vs "0-15 m range"](#d3-table-2-threshold-description-015-distance-gates-vs-0-15-m-range)
  - [D4. Table 2: header and Response speed row](#d4-table-2-header-and-response-speed-row)
  - [D5. Parameter names: distance gate vs distance threshold or zone](#d5-parameter-names-distance-gate-vs-distance-threshold-or-zone)
  - [D6. Section 2.2.7: column label of the sent frame](#d6-section-227-column-label-of-the-sent-frame)
  - [D7. Section 2.3.2 note 1: "start command" vs "a command"](#d7-section-232-note-1-start-command-vs-a-command)
  - [D8. Table of contents page numbers](#d8-table-of-contents-page-numbers)
  - [D9. Figure 1 photos and captions](#d9-figure-1-photos-and-captions)
  - [D10. Minor wording, typos and back matter](#d10-minor-wording-typos-and-back-matter)
- [Errors shared by both editions](#errors-shared-by-both-editions)

## Summary

Both editions have version V1.0.0, document history date 2025/07/01 and the same author, the same chapter structure
(1, 1.1, 1.2, 2, 2.1, 2.1.1, 2.1.2, 2.2, 2.2.1 to 2.2.11, 2.3, 2.3.1, 2.3.2, 3, disclaimer, notice, important
statement), the same tables (Table 1, Table 2, Table 5-1, Table 5-2) and the same frame bytes in every command and ACK
table of sections 2.2.1 to 2.2.11. Parameter codes, ranges, units, defaults in the examples and the notes of 2.3 are the
same.

The content differences are:

- the Chinese text gives the command codes of the general-parameter and threshold commands as `0x7000`, `0x7100`,
  `0x7200`, `0x7300`, `0x7600`, `0x7700`; the English text gives `0x0070` ... `0x0077`. The frame bytes (`70 00`,
  `71 00`, ...) are the same in both, and the English values are the correct little-endian reading
  ([D1](#d1-command-codes-of-0x0070-0x0077-printed-byte-swapped));
- the English edition has two more commands, 2.2.12 "Automatic Threshold Generation Command" (`0x0009`) and 2.2.13
  "Query Automatic Threshold Generation Progress Command" (`0x00FE`); the Chinese edition has neither
  ([D2](#d2-sections-2212-and-2213-exist-only-in-the-english-edition));
- Table 2 describes the thresholds for "0~15 distance gates" in Chinese and "within 0-15m range" in English
  ([D3](#d3-table-2-threshold-description-015-distance-gates-vs-0-15-m-range));
- smaller label and wording differences ([D4](#d4-table-2-header-and-response-speed-row) to
  [D10](#d10-minor-wording-typos-and-back-matter)).

PDF metadata (not printed in the document): the Chinese PDF was created 2025-07-10 with WPS; the English PDF was
created 2026-05-14 with WPS. Both have 18 pages.

## Section and page map

| Section | CN page | EN page |
| --- | --- | --- |
| Cover | 1 | 1 |
| Document history | 2 | 2 |
| Table of contents | 3 | 3 |
| 1, 1.1 (Figure 1, Table 1), 1.2 (start) | 4 | 4 |
| Table 2 | 5 | 5 |
| 2, 2.1, 2.1.1, 2.1.2 (Table 5-1) | 6 | 6 |
| 2.2, 2.2.1, 2.2.2 | 7 | 7 |
| 2.2.3, 2.2.4, 2.2.5 (start) | 8 | 8 |
| 2.2.5 (end), 2.2.6 | 9 | 9 |
| 2.2.6 notes, Table 5-2, 2.2.7 | 10 | 10 |
| 2.2.7 (end), 2.2.8, 2.2.9 (start) | 11 | 11 |
| 2.2.9 (end), 2.2.10 (start) | 12 | 12 |
| 2.2.10 (end), 2.2.11 | 13 | 13 |
| 2.2.11 (end of the ACK table) | 14 (rest of the page empty) | 14 |
| 2.2.12, 2.2.13 | (none) | 14-15 |
| 2.3, 2.3.1, 2.3.2 | 15 | 15 |
| 3. Contact | 16 | 16 |
| Disclaimer and copyright notice, Notice | 17 | 17 |
| Important statement | 18 | 18 |

## Differences

### D1. Command codes of 0x0070-0x0077 printed byte-swapped

CN p. 9-13, sections 2.2.6 to 2.2.11, line "命令字" ("command word") - EN p. 9-13, line "Command Code".

| Section | CN text (as printed) | EN text (as printed) | Command word bytes in the frame (both editions) |
| --- | --- | --- | --- |
| 2.2.6 Write general parameters | `0x7000` | `0x0070` | `70 00`, ACK `70 01` |
| 2.2.7 Read general parameters | `0x7100` | `0x0071` | `71 00`, ACK `71 01` |
| 2.2.8 Write trigger thresholds | `0x7200` | `0x0072` | `72 00`, ACK `72 01` |
| 2.2.9 Read trigger thresholds | `0x7300` | `0x0073` | `73 00`, ACK `73 01` |
| 2.2.10 Write hold thresholds | `0x7600` | `0x0076` | `76 00`, ACK `76 01` |
| 2.2.11 Read hold thresholds | `0x7700` | `0x0077` | `77 00`, ACK `77 01` |

The protocol is little-endian (section 2.1.1 in both editions), and the other commands are written as 16-bit values
in both editions (`0x0000`, `0x00FF`, `0x00FE`, `0x0010`, `0x0011`, matching the bytes `00 00`, `FF 00`, `FE 00`,
`10 00`, `11 00`). The bytes `70 00` therefore mean `0x0070`; the Chinese text values are the bytes read in the wrong
order. The frames themselves are identical, so a sender that copies the frame bytes works with either edition.

### D2. Sections 2.2.12 and 2.2.13 exist only in the English edition

EN p. 14-15; there is nothing in their place in the Chinese edition (CN p. 14 ends after the last row of the 2.2.11
ACK table, and the Chinese table of contents ends section 2.2 at 2.2.11).

The English edition adds:

- **2.2.12 Automatic Threshold Generation Command**: command code `0x0009`; command data three 2-byte values (motion
  trigger threshold generation coefficient, hold threshold generation coefficient, scan duration); return value
  "4 bytes parameter value". Example (2 dB, 1 dB, 120 s): sent `FDFCFBFA 08 00 09 00 02 00 01 00 78 00 04 03 02 01`,
  ACK `FDFCFBFA 04 00 09 01 00 00 04 03 02 01`.
- **2.2.13 Query Automatic Threshold Generation Progress Command**: command code `0x00FE`; return value "4-byte
  parameter value". Sent `FDFCFBFA 02 00 FE 00 04 03 02 01`, ACK `FDFCFBFA 04 00 FE 01 00 00 04 03 02 01`.

> Note (converter): the 2.2.13 frame and its ACK are byte for byte the same as the "End configuration" command of
> section 2.2.3 (`0x00FE`, sent `02 00 FE 00`, ACK `04 00 FE 01 00 00`), which both editions document. The English
> edition does not explain how the two are told apart. Neither
> edition lists 0x0009 or a progress query anywhere else; the Chinese edition only mentions automatic threshold
> generation as the "automatic threshold progress" upload format (data type `0x03`) in Table 5-1, which is in both
> editions.

### D3. Table 2: threshold description "0~15 distance gates" vs "0-15 m range"

CN p. 5, Table 2, rows 触发门限 ("Trigger threshold") and 保持门限 ("Hold threshold") - EN p. 5, Table 2, same rows.

| Row | CN (translated) | EN (as printed) |
| --- | --- | --- |
| Trigger threshold | "Absolute energy threshold of distance gates 0~15 for the change from no-one to someone" | "Absolute energy threshold for detecting movement from unoccupied to occupied status within 0–15m range" |
| Hold threshold | "Absolute energy threshold of distance gates 0~15 for detecting a stationary human body and keeping the someone status" | "Absolute energy threshold for detecting stationary human body and maintaining occupied status within 0–15m range" |

The Chinese text means distance gates 0 to 15 (16 gates), which matches sections 2.2.8 to 2.2.11; "0-15m" in the
English edition is a translation error.

### D4. Table 2: header and Response speed row

CN p. 5 - EN p. 5, Table 2.

| Item | CN (as printed) | EN (as printed) |
| --- | --- | --- |
| Header of the 4th column | empty | "Unit" |
| Response speed, range | `无` ("none") | "/" |
| Response speed, unit | empty | "/" |

### D5. Parameter names: distance gate vs distance threshold or zone

CN p. 9-13 - EN p. 9-13. The Chinese edition uses one term, `距离门` ("distance gate"), throughout; the English
edition uses two different ones:

| CN (as printed) | Translation | EN (as printed) |
| --- | --- | --- |
| `探测最远距离门` (2.2.6, 2.2.7, Table 5-2) | "farthest detection distance gate" | "Maximum Detection Distance Threshold" |
| `探测最近距离门` | "nearest detection distance gate" | "Minimum Detection Distance Threshold" |
| `一个距离门单位对应 0.7 m` (2.2.6 note 1) | "one distance gate unit corresponds to 0.7 m" | "One distance threshold unit corresponds to 0.7m." |
| `N 距离门触发门限` / `N 距离门保持门限` (2.2.8 to 2.2.11) | "distance gate N trigger threshold" / "... hold threshold" | "Distance Zone N Trigger Threshold" / "Distance Zone N Hold Threshold" |
| `各距离门能量值` (Table 5-1) | "energy value of each distance gate" | "Door Energy Value at Each Distance" |
| `无人延迟时间(秒)` / `无人上报时间` | "no-one delay time (s)" / "no-one reporting time" | "No Person Delay Time (seconds)" / "No-person Upload Delay Time" |

Parameter 0x05 and 0x0A are gate numbers (range 1~16 and 0~16, no unit, Table 5-2 in both editions), not thresholds;
the Chinese names are the accurate ones.

### D6. Section 2.2.7: column label of the sent frame

CN p. 10 - EN p. 10, 2.2.7 "Sent Data" table, second column.

- CN: `帧内数据长度` ("frame data length"), value `0E 00`.
- EN: "Frame Header" (the first column is also "Frame header"), value `0E 00`.

The English label is wrong; the bytes are the same.

### D7. Section 2.3.2 note 1: "start command" vs "a command"

CN p. 15 - EN p. 15, 2.3.2 note 1.

- CN (translated): "... when the host sends the **start command**, the result returned by the slave contains the
  buffer size for command communication ..."
- EN: "... when the host sends **a command**, the response from the slave device includes the serial communication
  buffer size ..."

The Chinese text points to one command (the "Enable configuration" ACK of 2.2.2 is the only frame that carries
`接收缓冲大小`, "receive buffer size"); the English text suggests every response contains it.

### D8. Table of contents page numbers

CN p. 3 - EN p. 3.

| Entry | CN TOC | CN actual page | EN TOC | EN actual page |
| --- | --- | --- | --- | --- |
| 2.3, 2.3.1, 2.3.2 | 14 | 15 | 15 | 15 |
| 3. Contact us | 15 | 16 | 16 | 16 |
| Disclaimer and copyright notice | 16 | 17 | 17 | 17 |
| Notice | 16 | 17 | 17 | 17 |
| Important statement | 17 | 18 | 18 | 18 |

The Chinese table of contents is one page short from section 2.3 on (the last ACK row of 2.2.11 pushes 2.3 to a new
page). All earlier entries agree in both editions.

### D9. Figure 1 photos and captions

CN p. 4 - EN p. 4, "图 1 管脚示意图" ("Figure 1 Pin diagram") / "Figure 1 Pin Diagram".

| Front | Back |
| --- | --- |
| ![CN Figure 1 front](img/rd-03l-v2-serial-communication-protocol-v1.0.0-zh/Rd-03L_V2_Serial_Communication_Protocol-zh-V1.0.0.pdf-3-0.png) | ![CN Figure 1 back](img/rd-03l-v2-serial-communication-protocol-v1.0.0-zh/Rd-03L_V2_Serial_Communication_Protocol-zh-V1.0.0.pdf-3-1.png) |

*Figure 1 of the Chinese edition. Front (`正面`): antenna side, pins labelled 3V3, GND, TXD, RXD, OUT. Back (`背面`):
component side, silkscreen "F511", "Rd-03L", "A123", SWD pads labelled 3V3, CLK, DIO, GND; the 5-pin header is not
labelled on this side.*

- Captions: CN `正面` / `背面` ("front" / "back"); EN "Top View" / "Bottom View".
- The back photo differs slightly: in the Chinese edition the silkscreen reads "Rd-03L" / "A123" and the pad labels
  read 3V3, CLK, DIO, GND from top to bottom; in the English edition the silkscreen reads "Rd-03L_A" / "123" and the
  pad labels are printed as one rotated line "GND DIO CLK 3V3". Same board, same pins; no content difference.

### D10. Minor wording, typos and back matter

| Place | CN (as printed) | EN (as printed) | Remark |
| --- | --- | --- | --- |
| Cover title | `Rd-03L_V2串口通讯协议` (title wraps, "协" / "议" split over two lines) | "Rd-03L_V2 Serial Communication Protocol" | layout only |
| Document history, columns | `制定` / `核准` ("created by" / "approved by") | "Authored by" / "Approved by" | same |
| Document history, content | `首次制定` ("first issue") | "First edition" | same |
| 1.1 text | "如管脚示意图，管脚功能定义表是接口定义" | "as shown in the pin diagram below. The pin function definition table provides the detailed interface specifications." | same meaning; both refer to a "pin function definition table" that is Table 1 |
| 2.1.2 | `上位机工具` ("host tool") | "upper-level software tools" | same meaning |
| 2.2.1 | "Rd-03L_V2" | "Rd-03L V2" | typo in EN |
| 2.2.10 title | `写入保持门限命令` ("Write hold threshold command") | "Write Hold Threshold Parameter Command" | EN adds "Parameter" |
| 2.2.11 | "发送数据:" printed twice | "Sent Data:" once | typo in CN |
| Table 5-2 title | `通用参的参数字与取值范围定义` (character "数" missing in "通用参数") | "Definition of General Parameter Codes and Value Ranges" | typo in CN |
| 2.3.2 note 3 | `打开命令模式` / `关闭命令模式` ("open/close command mode") | "Enter Command Mode" / "Exit Command Mode" | same meaning |
| 3. Contact | `3. 联系我们` ("Contact us"); link labels in Chinese; address without province | "3.Contact Information"; link labels in English; address ends "Shenzhen, Guangdong, China"; QR captions "WeChat Mini Program" / "WeChat Official Account" (CN `问问安信可` "Ask Ai-Thinker" / `安信可公众号` "Ai-Thinker official account") | same contacts |
| Last page title | `重要声明` ("Important statement") | "Statement" | EN text says Ai-Thinker "may provide" and "may authorize"; CN says "provides" and "authorises" |

> Note (converter): the cover logo and the two QR codes of the contact page (CN p. 16) were not kept as images.

## Errors shared by both editions

These are printed the same way in both editions; the English conversion is expected to flag them as well.

| Place | What is printed | Problem |
| --- | --- | --- |
| 2.2.1 ACK | major/minor/patch version fields shown as `0x00`, `0x00`, `0x00` | the text says each is 2 bytes; a frame length of `08 00` (2-byte command word + 6 bytes) fits 2-byte fields, but the table shows single bytes and no ACK status field |
| 2.2.2 | "返回值: 2 字节协议版本(0x0001)" / "Return Value: 2-byte protocol version (0x0001)" | the ACK table shows return result `00 00`, protocol version `03 00`, receive buffer size `80 00` (6 bytes, not 2), and the protocol version is 0x0003, not 0x0001 |
| 2.2.7 | return value "(4 字节参数字)*N" / "(4 bytes parameter code) × N" | should be 4-byte parameter **values**; the ACK also starts with a 2-byte ACK status that the text does not mention |
| 2.2.7 ACK | frame data length `1A 00` (26) | the frame holds a 2-byte command word, 2-byte ACK and 6 x 4-byte values = 28 bytes (`1C 00`) |
| 2.2.8 example | thresholds `[50, 46, 34, 32, 32, 32, 32, 32, 50, 46, 34, 32, 32, 32, 32, 32]` | the frame does not match the list: gate 2 is `2E` (46) instead of `22` (34), gate 10 is `20` (32) instead of `22` (34), gates 11-15 are `1E` (30) instead of `20` (32) |
| 2.2.9 ACK example | same list as 2.2.8 | the ACK gives gate 2 = `22` (34, matches the list) but gate 10 = `20` (32) and gates 11-15 = `1E` (30); it does not match the list or the 2.2.8 frame |
| 2.2.6 note 1 and Table 2 | one gate = 0.7 m; Table 5-2 gate range 1~16; Table 2 distance range 0.7~8.4 m | 16 gates x 0.7 m = 11.2 m, not 8.4 m (8.4 m = 12 gates) |
| 2.3.2 note 1 | single command at most 64 bytes | the threshold write frames of 2.2.8 and 2.2.10 carry 98 bytes of frame data (`62 00`), and the 2.2.2 ACK reports a receive buffer of `0x0080` (128) |
| 2.3.2 note 3 | "Enter/Exit command mode" (`打开/关闭命令模式`) | no command of that name exists; the commands are "Enable configuration" (2.2.2) and "End configuration" (2.2.3) |
| 2.3.2 note 3 | the serial port outputs "radar waveform data" (`雷达波形数据`) by default | section 2.1.2 says the default output is the minimal data format (`6E ... 62`) |
