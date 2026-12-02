# HLK-LD2410S Serial Communication Protocol V1.00 (Chinese edition)

| | |
| --- | --- |
| Title (as printed) | "HLK-LD2410S low-power human presence sensing module, serial communication protocol" [translated] |
| Vendor | Shenzhen Hi-Link Electronic Co., Ltd. [translated] |
| Version (as printed) | V1.00 |
| Revised date (as printed) | 2024-8-23 |
| Copyright (as printed) | "Copyright @ Shenzhen Hi-Link Electronic Co., Ltd." [translated] |
| Source file name | `HLK-LD2410S-串口通信协议-V1.00 .pdf` ("HLK-LD2410S serial communication protocol V1.00") (13 PDF pages: cover, table of contents and 11 numbered pages) |
| Source | <https://h.hlktech.com/download/HLK-LD2410S-24G/2/> |
| Downloaded | 29. 11. 2026 |
| sha256 | `9ca30b5f8ecb1f33764885930f8cdef4704e3dda8fa2fa2f5442b606fb3b4d1c` |
| Local copy | [../raw/HLK-LD2410S_serial_communication_protocol-zh-V1.00.pdf](../raw/HLK-LD2410S_serial_communication_protocol-zh-V1.00.pdf) (stored under an English name; same sha256) |
| English edition | [hlk-ld2410s-serial-communication-protocol-v1.00.md](hlk-ld2410s-serial-communication-protocol-v1.00.md) (source `../raw/HLK-LD2410S_serial_communication_protocol-en-V1.00.pdf`, 15 PDF pages) |
| Content of this file | Full English translation of the Chinese edition, followed by the list of differences from the English edition |

This file has two parts:

- [Translation](#translation): the complete text of the Chinese edition, in the order of the PDF, with its headings,
  numbering, tables, command and ACK frames and version history. **The whole body of this part is the converter's
  English translation of the Chinese text**; it is not marked [translated] line by line. Hex bytes, numbers and
  examples are given exactly as printed, including the vendor's mistakes.
- [Differences from the English edition](#differences-from-the-english-edition): where the Chinese edition differs from
  the English edition, and the errors that both editions share.

Where the Chinese text differs from the English edition, the translation links to the matching difference section
instead of repeating it. Lines starting with "> Note (converter):" and the `text` blocks that show a whole frame on
one line were added by the converter; they are not in the PDF. Page headers ("HLK-LD2410S", "Shenzhen Hi-Link
Electronic Co., Ltd.", "Serial communication protocol") and footers ("Page N of 11") were removed. "CN p. N" is the
printed page number of the Chinese edition (PDF page N + 2); "EN p. N" is the printed page number of the English
edition (equal to its PDF page number).

## Contents

- [Translation](#translation)
  - [Cover](#cover)
  - [1. Hardware description](#1-hardware-description)
    - [1.1. Hardware LD2410S](#11-hardware-ld2410s)
  - [2. Communication protocol](#2-communication-protocol)
    - [2.1. Format of reported data](#21-format-of-reported-data)
    - [2.2. Send commands and ACK](#22-send-commands-and-ack)
      - [2.2.1. Switch the module output mode](#221-switch-the-module-output-mode)
      - [2.2.2. Read firmware version command](#222-read-firmware-version-command)
      - [2.2.3. Enable configuration command](#223-enable-configuration-command)
      - [2.2.4. End configuration command](#224-end-configuration-command)
      - [2.2.5. Write serial number command](#225-write-serial-number-command)
      - [2.2.6. Read serial number command](#226-read-serial-number-command)
      - [2.2.7. Write common parameter command](#227-write-common-parameter-command)
      - [2.2.8. Read common parameter command](#228-read-common-parameter-command)
      - [2.2.9. Automatically update threshold command](#229-automatically-update-threshold-command)
      - [2.2.10. Write trigger threshold parameter command](#2210-write-trigger-threshold-parameter-command)
      - [2.2.11. Read trigger threshold parameter command](#2211-read-trigger-threshold-parameter-command)
      - [2.2.12. Write hold threshold command](#2212-write-hold-threshold-command)
      - [2.2.13. Read hold threshold parameter command](#2213-read-hold-threshold-parameter-command)
  - [3. Version history](#3-version-history)
- [Differences from the English edition](#differences-from-the-english-edition)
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

## Translation

### Cover

![Cover photo of the HLK-LD2410S module](img/serial_protocol_zh/cover_ld2410s_module_photo.png)

*Cover: Hi-Link logo with the company name "Shenzhen Hi-Link Electronic Co., Ltd.", the title "HLK-LD2410S /
Low-power human presence sensing module / Serial communication protocol", and a photo of the module (blue PCB with
two patch antennas, a QFN chip and a 5-pin header labelled 3V3, GND, OT1, RX, OT2). The photo is larger and cropped
closer than in the English edition ([D1](#d1-document-layout-and-frontback-matter)). Bottom line: "Version: V1.00
Revised date: 2024-8-23 Copyright @ Shenzhen Hi-Link Electronic Co., Ltd."*

The second PDF page is the table of contents. It lists the sections below with their page numbers (see
[Section and page map](#section-and-page-map)).

### 1. Hardware description

#### 1.1. Hardware LD2410S

Figure 1-1 shows photos of the front and back of the hardware LD2410S. The hardware LD2410S has 5 reserved pin holes
(pins fitted at the factory), called J2, for power supply and communication; J1 is the SWD interface, used to burn and
debug the MCU program.

| (a) Front | (b) Back |
| --- | --- |
| ![Figure 1-1 (a) Front of the hardware LD2410S, J2 pins 1-5](img/serial_protocol/fig1-1a_ld2410s_front.png) | ![Figure 1-1 (b) Back of the hardware LD2410S, J1 pins 1-4](img/serial_protocol/fig1-1b_ld2410s_back_j1.png) |

*Figure 1-1 Photos of the front and back of the hardware LD2410S: (a) front, antenna side with the "HLK-LD2410S"
silkscreen and the J2 header outlined in red, pins 1 to 5 labelled 3V3, GND, OT1, RX, OT2; (b) back, component side
with the MCU and the J1 pads outlined in red, pins 1 to 4 labelled GND, DIO, CLK, 3V3. The same photos as in the
English edition; the back photo in the Chinese PDF has a slightly wider crop (see [Figures](#figures)).*

For the pins of J1 and J2, see Table 1-1 and Table 1-2.

**Table 1-1 J1 pin description**

| J#PIN# | Name | Function | Remark |
| --- | --- | --- | --- |
| J1Pin1 | GND | Ground | - |
| J1Pin2 | DIO | SWD interface data line | 0 ~ 3.3 V |
| J1Pin3 | CLK | SWD interface clock line | 0 ~ 3.3 V |
| J1Pin4 | 3V3 | Power input | 3.0 V ~ 3.6 V, Typ. 3.3 V |

**Table 1-2 J2 pin description**

| J#PIN# | Name | Function | Remark |
| --- | --- | --- | --- |
| J2Pin1 | 3V3 | Power input | 3.0 V ~ 3.6 V, Typ. 3.3 V |
| J2Pin2 | GND | Ground | - |
| J2Pin3 | OT1 | UART_TX | 0 ~ 3.3 V |
| J2Pin4 | RX | UART_RX | 0 ~ 3.3 V |
| J2Pin5 | OT2 | IO, used to report the detection state: high level means someone is present, low level means no one is present | 0 ~ 3.3 V |

> Note (converter): the pin labels and the OT2 text differ from the English edition; see
> [D2](#d2-table-1-2-j2-pin-labels) and [D3](#d3-table-1-2-meaning-of-the-ot2-levels).

### 2. Communication protocol

This communication protocol is mainly for users who need to do secondary development without the visual tools. The
HLK-LD2410S battery-powered, ultra-low-power human presence millimeter-wave sensor communicates with the outside world
through a serial port (TTL level) ([D4](#d4-section-2-description-of-the-sensor)). The sensor's data output and
parameter configuration commands are all carried out under this protocol. The default baud rate of the sensor serial
port is 115200, 1 stop bit, no parity bit.

The basic process for parameter configuration with commands is:

1. Enter command mode;
2. Send parameter configuration commands / parameter read commands;
3. Exit command mode.

**HLK-LD2410S data communication uses the little-endian format. All data in the tables below is hexadecimal.**

#### 2.1. Format of reported data

Table 2-1 Format of reported data shows the format of the data reported by the sensor. The HLK-LD2410S reports three
types of data: the minimal data report format, the standard data report format and the automatic threshold progress
report data format. By default the sensor reports the minimal data format; the standard data report format is used
together with the host computer tool; the automatic threshold progress report data format is used only while automatic
thresholds are being generated.

**Table 2-1 Format of reported data**

| | Frame head | Target state | Target distance | Frame end |
| --- | --- | --- | --- | --- |
| Minimal data | 6E | 1 byte (0/1 means no one; 2/3 means someone) | 2 bytes (unit: cm) | 62 |

| | Frame head | Intra-frame data length | Data type | Target state | Target distance | Reserved bits | Energy value of each distance gate | Frame end |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Standard data | F4 F3 F2 F1 | 2 bytes | 0x01 | 1 byte (0/1 means no one; 2/3 means someone) | 2 bytes (unit: cm) | 2 bytes | 64 bytes | F8 F7 F6 F5 |

| | Frame head | Intra-frame data length | Data type | Threshold generation progress | Frame end |
| --- | --- | --- | --- | --- | --- |
| Automatic threshold progress data | F4 F3 F2 F1 | 2 bytes | 0x03 | 2 bytes (progress\*100) | F8 F7 F6 F5 |

#### 2.2. Send commands and ACK

##### 2.2.1. Switch the module output mode

This command switches the module output mode.

- Command word: 0x007A
- Command value:
  - 00 00 00 01 00 00 standard data output mode
  - 00 00 00 00 00 00 minimal data output mode
- Return value: 00 00 set successfully

Send data:

| Frame head | Intra-frame data length | Command word | Parameter value | Frame end |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 08 00 | 7A 00 | 00 00 01 00 00 00 | 04 03 02 01 |

```text
FD FC FB FA 08 00 7A 00 00 00 01 00 00 00 04 03 02 01
```

> Note (converter): the command value text and the send frame do not match; see
> [Errors shared by both editions](#errors-shared-by-both-editions).

ACK (success):

| Frame head | Intra-frame data length | Command word | Parameter value | Frame end |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 04 00 | 7A 01 | 00 00 | 04 03 02 01 |

```text
FD FC FB FA 04 00 7A 01 00 00 04 03 02 01
```

##### 2.2.2. Read firmware version command

This command reads the sensor firmware version information.

- Command word: 0x0000
- Command value: none
- Return value: 2-byte major version number + 2-byte minor version number + 2-byte patch version number

Send data:

| Frame head | Intra-frame data length | Command word | Frame end |
| --- | --- | --- | --- |
| FD FC FB FA | 02 00 | 00 00 | 04 03 02 01 |

```text
FD FC FB FA 02 00 00 00 04 03 02 01
```

ACK (success):

| Frame head | Intra-frame data length | Command word | Major version number | Minor version number | Patch version number | Frame end |
| --- | --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 08 00 | 00 01 | 0x100 | 0x 00 | 0x 00 | 04 03 02 01 |

Footnote 1: In this table, X represents the version number.

```text
FD FC FB FA 08 00 00 01 [0x100] [0x 00] [0x 00] 04 03 02 01
```

> Note (converter): the version fields are placeholders as printed (shown in brackets above); see
> [Errors shared by both editions](#errors-shared-by-both-editions). The footnote "1" is printed at the bottom of CN
> p. 3; no footnote mark is visible in the table itself.

##### 2.2.3. Enable configuration command

Any other command sent to the sensor can be executed only after this command has been sent; otherwise it is invalid.

- Command word: 0x00FF
- Command value: 0x0001
- Return value: 2-byte protocol version (0x0001)

Send data:

| Frame head | Intra-frame data length | Command word | Command value | Frame end |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 04 00 | FF 00 | 01 00 | 04 03 02 01 |

```text
FD FC FB FA 04 00 FF 00 01 00 04 03 02 01
```

ACK (success):

| Frame head | Intra-frame data length | Command word | Enable success | Protocol version number | Buffer size | Frame end |
| --- | --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 08 00 | FF 01 | 00 00 | 03 00 | 80 00 | 04 03 02 01 |

```text
FD FC FB FA 08 00 FF 01 00 00 03 00 80 00 04 03 02 01
```

> Note (converter): the return value text does not match the ACK; see
> [Errors shared by both editions](#errors-shared-by-both-editions).

##### 2.2.4. End configuration command

This command makes the sensor end the parameter configuration mode and return to the working mode. To send other
commands again, first send the enable configuration command.

- Command word: 0x00FE
- Command value: none
- Return value: 2-byte ACK status (0 success, 1 failure)

Send data:

| Frame head | Intra-frame data length | Command word | Frame end |
| --- | --- | --- | --- |
| FD FC FB FA | 02 00 | FE 00 | 04 03 02 01 |

```text
FD FC FB FA 02 00 FE 00 04 03 02 01
```

ACK (success):

| Frame head | Intra-frame data length | Command word | ACK | Frame end |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 04 00 | FE 01 | 00 00 | 04 03 02 01 |

```text
FD FC FB FA 04 00 FE 01 00 00 04 03 02 01
```

##### 2.2.5. Write serial number command

This command writes the sensor serial number.

- Command word: 0x0010
- Command value: 2-byte serial number length + 8-byte serial number
- Return value: 2-byte ACK status (0 success, 1 failure)

Send data: (example: SN is 12345678)

| Frame head | Intra-frame data length | Command word | Serial number length | Serial number | Frame end |
| --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 0C 00 | 10 00 | 08 00 | 31 32 33 34 35 36 37 38 | 04 03 02 01 |

```text
FD FC FB FA 0C 00 10 00 08 00 31 32 33 34 35 36 37 38 04 03 02 01
```

ACK (success):

| Frame head | Intra-frame data length | Command word | ACK | Frame end |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 04 00 | 10 01 | 00 00 | 04 03 02 01 |

```text
FD FC FB FA 04 00 10 01 00 00 04 03 02 01
```

##### 2.2.6. Read serial number command

This command reads the sensor serial number.

- Command word: 0x0011
- Command value: none
- Return value: 2-byte ACK status (0 success, 1 failure) + 2-byte serial number length + 8-byte serial number

Send data:

| Frame head | Intra-frame data length | Command word | Frame end |
| --- | --- | --- | --- |
| FD FC FB FA | 02 00 | 11 00 | 04 03 02 01 |

```text
FD FC FB FA 02 00 11 00 04 03 02 01
```

Sensor ACK: (success, serial number: 12345678)

| Frame head | Intra-frame data length | Command word | ACK | Serial number length | Serial number | Frame end |
| --- | --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 0E 00 | 11 01 | 00 00 | 08 00 | 31 32 33 34 35 36 37 38 | 04 03 02 01 |

```text
FD FC FB FA 0E 00 11 01 00 00 08 00 31 32 33 34 35 36 37 38 04 03 02 01
```

##### 2.2.7. Write common parameter command

This command sets the common parameters of the sensor.

- Command word: 0x0070
- Command value: (2-byte parameter word + 4-byte parameter value) \* N
- Return value: 2-byte ACK status (0 success, 1 failure)

Send data: (example: "farthest detection distance gate" = 12; "nearest detection distance gate" = 0; "no-one delay
time (seconds)" = 40; "status reporting frequency" = 0.5 Hz; "distance reporting frequency" = 0.5 Hz; "response
speed" = normal)

| Frame head | Intra-frame data length | Command word | Farthest detection distance gate | Nearest detection distance gate |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 26 00 | 70 00 | 05 00 0C 00 00 00 | 0A 00 00 00 00 00 |

| No-one delay time (seconds) | Status reporting frequency | Distance reporting frequency | Response speed | Frame end |
| --- | --- | --- | --- | --- |
| 06 00 28 00 00 00 | 02 00 05 00 00 00 | 0C 00 05 00 00 00 | 0B 00 05 00 00 00 | 04 03 02 01 |

```text
FD FC FB FA 26 00 70 00 05 00 0C 00 00 00 0A 00 00 00 00 00 06 00 28 00 00 00 02 00 05 00 00 00
0C 00 05 00 00 00 0B 00 05 00 00 00 04 03 02 01
```

> Note (converter): the example sets both frequencies to 0.5 Hz but sends the value `05`, so the frequency appears to
> be sent as Hz x 10; the document does not state this (Table 2-2 gives the range in Hz).

ACK (success):

| Frame head | Intra-frame data length | Command word | ACK | Frame end |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 04 00 | 70 01 | 00 00 | 04 03 02 01 |

```text
FD FC FB FA 04 00 70 01 00 00 04 03 02 01
```

The parameter words and value ranges of the common parameters are defined in Table 2-2.

**Table 2-2 Definition of the parameter words and value ranges of the common parameter**

| Parameter name | Parameter word | Value range | Unit |
| --- | --- | --- | --- |
| Farthest detection distance gate | 05 | 1~16 | - |
| Nearest detection distance gate | 0A | 0~16 | - |
| No-one delay time | 06 | 10 ~ 120 | s |
| Status reporting frequency | 02 | 0.5 ~ 8 (0.5 step) | Hz |
| Distance reporting frequency | 0C | 0.5 ~ 8 (0.5 step) | Hz |
| Response speed | 0B | 5 (normal)/10 (fast) | - |

> Note (converter): the table title has a missing character in the Chinese text ([D6](#d6-minor-wording-and-typos)),
> and the distance gate ranges allow 16 while the gate commands cover gates 0-15
> ([Errors shared by both editions](#errors-shared-by-both-editions)).

##### 2.2.8. Read common parameter command

This command reads the configuration parameters of the sensor.

- Command word: 0x0071
- Command value: (2-byte parameter word) \* N
- Return value: (4-byte parameter word) \* N

Send data:

| Frame head | Intra-frame data length | Command word | Farthest detection distance gate | Nearest detection distance gate |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 0E 00 | 71 00 | 05 00 | 0A 00 |

| No-one delay time | Status reporting frequency | Distance reporting frequency | Response speed | Frame end |
| --- | --- | --- | --- | --- |
| 06 00 | 02 00 | 0C 00 | 0B 00 | 04 03 02 01 |

```text
FD FC FB FA 0E 00 71 00 05 00 0A 00 06 00 02 00 0C 00 0B 00 04 03 02 01
```

ACK: (success example: "farthest detection distance gate" = 12; "nearest detection distance gate" = 0; "no-one delay
time (seconds)" = 40; "status reporting frequency" = 0.5 Hz; "distance reporting frequency" = 0.5 Hz; "response
speed" = normal)

| Frame head | Intra-frame data length | Command word | ACK | Farthest detection distance gate | Nearest detection distance gate |
| --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 1A 00 | 71 01 | 00 00 | 0C 00 00 00 | 00 00 00 00 |

| No-one delay time | Status reporting frequency | Distance reporting frequency | Response speed | Frame end |
| --- | --- | --- | --- | --- |
| 28 00 00 00 | 05 00 00 00 | 05 00 00 00 | 05 00 00 00 | 04 03 02 01 |

```text
FD FC FB FA 1A 00 71 01 00 00 0C 00 00 00 00 00 00 00 28 00 00 00 05 00 00 00 05 00 00 00 05 00 00 00
04 03 02 01
```

> Note (converter): the return value text and the ACK length `1A 00` do not match the ACK data; see
> [Errors shared by both editions](#errors-shared-by-both-editions).

##### 2.2.9. Automatically update threshold command

This command updates the thresholds automatically.

- Command word: 0x0009
- Command value:
  - 00 02 trigger factor
  - 00 01 hold factor
  - 00 78 scan time
- Return value: 2 bytes (progress\*100)

Send data:

| Frame head | Intra-frame data length | Command word | Trigger factor | Hold factor | Scan time | Frame end |
| --- | --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 08 00 | 09 00 | 02 00 | 01 00 | 78 00 | 04 03 02 01 |

```text
FD FC FB FA 08 00 09 00 02 00 01 00 78 00 04 03 02 01
```

ACK (success)

| | Frame head | Intra-frame data length | Data type | Threshold generation progress | Frame end |
| --- | --- | --- | --- | --- | --- |
| Automatic threshold progress data | F4 F3 F2 F1 | 2 bytes | 0x03 | 2 bytes (progress\*100) | F8 F7 F6 F5 |

> Note (converter): the English edition calls the second factor "Retention factor"
> ([D5](#d5-section-229-name-of-the-second-factor)). The byte order of the command values and the missing command ACK
> frame are described in [Errors shared by both editions](#errors-shared-by-both-editions).

##### 2.2.10. Write trigger threshold parameter command

This command sets the trigger threshold parameters of distance gates 0~15 of the sensor.

- Command word: 0x0072
- Command value: (2-byte parameter word + 4-byte parameter value) \* N
- Return value: 2-byte ACK status (0 success, 1 failure)

(Example: trigger threshold = [50, 46, 34, 32, 32, 32, 32, 32, 50, 46, 34, 32, 32, 32, 32, 32])

Send data:

| Frame head | Intra-frame data length | Command word | Distance gate 0 trigger threshold | Distance gate 1 trigger threshold | Distance gate 2 trigger threshold | Distance gate 3 trigger threshold |
| --- | --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 62 00 | 72 00 | 00 00 32 00 00 00 | 01 00 2E 00 00 00 | 02 00 2E 00 00 00 | 03 00 20 00 00 00 |

| Distance gate 4 trigger threshold | Distance gate 5 trigger threshold | Distance gate 6 trigger threshold | Distance gate 7 trigger threshold | Distance gate 8 trigger threshold | Distance gate 9 trigger threshold | Distance gate 10 trigger threshold |
| --- | --- | --- | --- | --- | --- | --- |
| 04 00 20 00 00 00 | 05 00 20 00 00 00 | 06 00 20 00 00 00 | 07 00 20 00 00 00 | 08 00 32 00 00 00 | 09 00 2E 00 00 00 | 0A 00 20 00 00 00 |

| Distance gate 11 trigger threshold | Distance gate 12 trigger threshold | Distance gate 13 trigger threshold | Distance gate 14 trigger threshold | Distance gate 15 trigger threshold | Frame end |
| --- | --- | --- | --- | --- | --- |
| 0B 00 1E 00 00 00 | 0C 00 1E 00 00 00 | 0D 00 1E 00 00 00 | 0E 00 1E 00 00 00 | 0F 00 1E 00 00 00 | 04 03 02 01 |

```text
FD FC FB FA 62 00 72 00
00 00 32 00 00 00  01 00 2E 00 00 00  02 00 2E 00 00 00  03 00 20 00 00 00
04 00 20 00 00 00  05 00 20 00 00 00  06 00 20 00 00 00  07 00 20 00 00 00
08 00 32 00 00 00  09 00 2E 00 00 00  0A 00 20 00 00 00  0B 00 1E 00 00 00
0C 00 1E 00 00 00  0D 00 1E 00 00 00  0E 00 1E 00 00 00  0F 00 1E 00 00 00
04 03 02 01
```

> Note (converter): the frame bytes do not match the example list; see
> [Errors shared by both editions](#errors-shared-by-both-editions).

ACK (success):

| Frame head | Intra-frame data length | Command word | ACK | Frame end |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 04 00 | 72 01 | 00 00 | 04 03 02 01 |

```text
FD FC FB FA 04 00 72 01 00 00 04 03 02 01
```

##### 2.2.11. Read trigger threshold parameter command

This command reads the trigger threshold parameters of distance gates 0~15 of the sensor.

- Command word: 0x0073
- Command value: (2-byte parameter word) \* N
- Return value: (4-byte parameter value) \* N

Send data:

| Frame head | Intra-frame data length | Command word | Distance gate 0 trigger threshold | Distance gate 1 trigger threshold | Distance gate 2 trigger threshold | Distance gate 3 trigger threshold |
| --- | --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 22 00 | 73 00 | 00 00 | 01 00 | 02 00 | 03 00 |

| Distance gate 4 trigger threshold | Distance gate 5 trigger threshold | Distance gate 6 trigger threshold | Distance gate 7 trigger threshold | Distance gate 8 trigger threshold | Distance gate 9 trigger threshold | Distance gate 10 trigger threshold |
| --- | --- | --- | --- | --- | --- | --- |
| 04 00 | 05 00 | 06 00 | 07 00 | 08 00 | 09 00 | 0A 00 |

| Distance gate 11 trigger threshold | Distance gate 12 trigger threshold | Distance gate 13 trigger threshold | Distance gate 14 trigger threshold | Distance gate 15 trigger threshold | Frame end |
| --- | --- | --- | --- | --- | --- |
| 0B 00 | 0C 00 | 0D 00 | 0E 00 | 0F 00 | 04 03 02 01 |

```text
FD FC FB FA 22 00 73 00
00 00 01 00 02 00 03 00 04 00 05 00 06 00 07 00
08 00 09 00 0A 00 0B 00 0C 00 0D 00 0E 00 0F 00
04 03 02 01
```

ACK (success): (example: trigger threshold = [50, 46, 34, 32, 32, 32, 32, 32, 50, 46, 34, 32, 32, 32, 32, 32])

| Frame head | Intra-frame data length | Command word | ACK | Distance gate 0 trigger threshold | Distance gate 1 trigger threshold | Distance gate 2 trigger threshold |
| --- | --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 44 00 | 73 01 | 00 00 | 32 00 00 00 | 2E 00 00 00 | 22 00 00 00 |

| Distance gate 3 trigger threshold | Distance gate 4 trigger threshold | Distance gate 5 trigger threshold | Distance gate 6 trigger threshold | Distance gate 7 trigger threshold | Distance gate 8 trigger threshold | Distance gate 9 trigger threshold |
| --- | --- | --- | --- | --- | --- | --- |
| 20 00 00 00 | 20 00 00 00 | 20 00 00 00 | 20 00 00 00 | 20 00 00 00 | 32 00 00 00 | 2E 00 00 00 |

| Distance gate 10 trigger threshold | Distance gate 11 trigger threshold | Distance gate 12 trigger threshold | Distance gate 13 trigger threshold | Distance gate 14 trigger threshold | Distance gate 15 trigger threshold | Frame end |
| --- | --- | --- | --- | --- | --- | --- |
| 20 00 00 00 | 1E 00 00 00 | 1E 00 00 00 | 1E 00 00 00 | 1E 00 00 00 | 1E 00 00 00 | 04 03 02 01 |

```text
FD FC FB FA 44 00 73 01 00 00
32 00 00 00  2E 00 00 00  22 00 00 00  20 00 00 00
20 00 00 00  20 00 00 00  20 00 00 00  20 00 00 00
32 00 00 00  2E 00 00 00  20 00 00 00  1E 00 00 00
1E 00 00 00  1E 00 00 00  1E 00 00 00  1E 00 00 00
04 03 02 01
```

> Note (converter): the ACK bytes do not match the example list, and the return value text does not mention the
> 2-byte ACK status; see [Errors shared by both editions](#errors-shared-by-both-editions).

##### 2.2.12. Write hold threshold command

This command writes the hold threshold parameters of distance gates 0~15 of the sensor.

- Command word: 0x0076
- Command value: (2-byte parameter word + 4-byte parameter value) \* N
- Return value: 2-byte ACK status (0 success, 1 failure)

Send data: (example: hold threshold = [15, 15, 15, 15, 15, 15, 15, 15, 09, 09, 09, 09, 09, 09, 09, 09] )

| Frame head | Intra-frame data length | Command word | Distance gate 0 hold threshold | Distance gate 1 hold threshold | Distance gate 2 hold threshold | Distance gate 3 hold threshold |
| --- | --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 62 00 | 76 00 | 00 00 0F 00 00 00 | 01 00 0F 00 00 00 | 02 00 0F 00 00 00 | 03 00 0F 00 00 00 |

| Distance gate 4 hold threshold | Distance gate 5 hold threshold | Distance gate 6 hold threshold | Distance gate 7 hold threshold | Distance gate 8 hold threshold | Distance gate 9 hold threshold | Distance gate 10 hold threshold |
| --- | --- | --- | --- | --- | --- | --- |
| 04 00 0F 00 00 00 | 05 00 0F 00 00 00 | 06 00 0F 00 00 00 | 07 00 0F 00 00 00 | 08 00 09 00 00 00 | 09 00 09 00 00 00 | 0A 00 09 00 00 00 |

| Distance gate 11 hold threshold | Distance gate 12 hold threshold | Distance gate 13 hold threshold | Distance gate 14 hold threshold | Distance gate 15 hold threshold | Frame end |
| --- | --- | --- | --- | --- | --- |
| 0B 00 09 00 00 00 | 0C 00 09 00 00 00 | 0D 00 09 00 00 00 | 0E 00 09 00 00 00 | 0F 00 09 00 00 00 | 04 03 02 01 |

```text
FD FC FB FA 62 00 76 00
00 00 0F 00 00 00  01 00 0F 00 00 00  02 00 0F 00 00 00  03 00 0F 00 00 00
04 00 0F 00 00 00  05 00 0F 00 00 00  06 00 0F 00 00 00  07 00 0F 00 00 00
08 00 09 00 00 00  09 00 09 00 00 00  0A 00 09 00 00 00  0B 00 09 00 00 00
0C 00 09 00 00 00  0D 00 09 00 00 00  0E 00 09 00 00 00  0F 00 09 00 00 00
04 03 02 01
```

ACK (success):

| Frame head | Intra-frame data length | Command word | ACK | Frame end |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 04 00 | 76 01 | 00 00 | 04 03 02 01 |

```text
FD FC FB FA 04 00 76 01 00 00 04 03 02 01
```

##### 2.2.13. Read hold threshold parameter command

This command reads the hold threshold parameters of distance gates 0~15 of the sensor.

- Command word: 0x0077
- Command value: (2-byte parameter word) \* N
- Return value: (4-byte parameter value) \* N

Send data:

| Frame head | Intra-frame data length | Command word | Distance gate 0 hold threshold | Distance gate 1 hold threshold | Distance gate 2 hold threshold | Distance gate 3 hold threshold |
| --- | --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 22 00 | 77 00 | 00 00 | 01 00 | 02 00 | 03 00 |

| Distance gate 4 hold threshold | Distance gate 5 hold threshold | Distance gate 6 hold threshold | Distance gate 7 hold threshold | Distance gate 8 hold threshold | Distance gate 9 hold threshold | Distance gate 10 hold threshold |
| --- | --- | --- | --- | --- | --- | --- |
| 04 00 | 05 00 | 06 00 | 07 00 | 08 00 | 09 00 | 0A 00 |

| Distance gate 11 hold threshold | Distance gate 12 hold threshold | Distance gate 13 hold threshold | Distance gate 14 hold threshold | Distance gate 15 hold threshold | Frame end |
| --- | --- | --- | --- | --- | --- |
| 0B 00 | 0C 00 | 0D 00 | 0E 00 | 0F 00 | 04 03 02 01 |

```text
FD FC FB FA 22 00 77 00
00 00 01 00 02 00 03 00 04 00 05 00 06 00 07 00
08 00 09 00 0A 00 0B 00 0C 00 0D 00 0E 00 0F 00
04 03 02 01
```

ACK (success): (example: hold threshold = [15, 15, 15, 15, 15, 15, 15, 15, 09, 09, 09, 09, 09, 09, 09, 09])

| Frame head | Intra-frame data length | Command word | ACK | Distance gate 0 hold threshold | Distance gate 1 hold threshold | Distance gate 2 hold threshold |
| --- | --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 44 00 | 77 01 | 00 00 | 0F 00 00 00 | 0F 00 00 00 | 0F 00 00 00 |

| Distance gate 3 hold threshold | Distance gate 4 hold threshold | Distance gate 5 hold threshold | Distance gate 6 hold threshold | Distance gate 7 hold threshold | Distance gate 8 hold threshold | Distance gate 9 hold threshold |
| --- | --- | --- | --- | --- | --- | --- |
| 0F 00 00 00 | 0F 00 00 00 | 0F 00 00 00 | 0F 00 00 00 | 0F 00 00 00 | 09 00 00 00 | 09 00 00 00 |

| Distance gate 10 hold threshold | Distance gate 11 hold threshold | Distance gate 12 hold threshold | Distance gate 13 hold threshold | Distance gate 14 hold threshold | Distance gate 15 hold threshold | Frame end |
| --- | --- | --- | --- | --- | --- | --- |
| 09 00 00 00 | 09 00 00 00 | 09 00 00 00 | 09 00 00 00 | 09 00 00 00 | 09 00 00 00 | 04 03 02 01 |

```text
FD FC FB FA 44 00 77 01 00 00
0F 00 00 00  0F 00 00 00  0F 00 00 00  0F 00 00 00
0F 00 00 00  0F 00 00 00  0F 00 00 00  0F 00 00 00
09 00 00 00  09 00 00 00  09 00 00 00  09 00 00 00
09 00 00 00  09 00 00 00  09 00 00 00  09 00 00 00
04 03 02 01
```

> Note (converter): the return value text does not mention the 2-byte ACK status; see
> [Errors shared by both editions](#errors-shared-by-both-editions).

### 3. Version history

| Version | Time | Changes |
| --- | --- | --- |
| 1.00 | 2024/8/23 | First edition |

The Chinese edition ends here; it has no "Technical support and contact information" page
([D1](#d1-document-layout-and-frontback-matter)).

## Differences from the English edition

### Summary

The two editions are the same document. Version (V1.00), revised date (2024-8-23), version history (1.00, 2024/8/23,
"first edition" [translated]), chapter and section structure (1, 1.1, 2, 2.1, 2.2, 2.2.1 to 2.2.13, 3) and every command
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
"HLK-LD2410S user manual" [translated]; the English PDF was created 2024-09-21 with WPS.

### Section and page map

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

### Differences

#### D1. Document layout and front/back matter

| Item | Chinese edition | English edition |
| --- | --- | --- |
| Page count | 13 PDF pages; numbered pages "page 1 of 11" to "page 11 of 11" [translated] | 15 PDF pages; numbered "Page 3 ... 15 pages in total" to "Page 15 15 pages in total" (page 3 reads "32 pages in total") |
| Page header | "Serial communication protocol" [translated] on every page | "Serial Communication Protocol"; the table of contents page (EN p. 2) has the header "User manual" |
| Last page | Section 3 "Version history" [translated], CN p. 11 | Section 3 on EN p. 14, then a "Technical support and contact information" page (EN p. 15) with the Hi-Link logo, address, phone, e-mail and website; this page and its table of contents entry do not exist in the Chinese edition |
| Cover photo | Module photo, larger and cropped closer | Same module photo, smaller; no other difference (no text in either photo) |

#### D2. Table 1-2: J2 pin labels

CN p. 1, section 1.1, "Table 1-2 J2 pin description" [translated] - EN p. 3, section 1.1, Table 1-2.

| Chinese edition (as printed) | English edition (as printed) |
| --- | --- |
| `J2Pin1` ... `J2Pin5` | `J1Pin1` ... `J1Pin5` |

The Chinese edition labels the five J2 header pins `J2Pin1` (3V3) to `J2Pin5` (OT2). The English edition repeats the
J1 prefix from Table 1-1, which is wrong for a table titled "J2 pin description". Names, functions and voltage ranges
are the same in both.

#### D3. Table 1-2: meaning of the OT2 levels

CN p. 1, Table 1-2, row J2Pin5 - EN p. 3, Table 1-2, row "J1Pin5".

- Chinese edition (translated): "IO, used to report the detection state: high level means someone is present, low
  level means no one is present."
- English edition: "IO, which is used to report the detection status: the high level is manned, and the low level is
  unmanned"

Same meaning; the Chinese pair "someone present / no one present" is translated as "manned/unmanned" in the English
edition. The same word pair is translated "Unmanned delay time" / "Unattended delay time" for the Chinese "no-one
delay time" in Table 2-2 and sections 2.2.7 and 2.2.8 (CN p. 5-6, EN p. 8-9).

#### D4. Section 2: description of the sensor

CN p. 2, section 2 "Communication protocol" [translated], first paragraph - EN p. 4, section 2.

- Chinese edition (translated): "The HLK-LD2410S battery-powered, ultra-low-power human presence millimeter-wave
  sensor communicates with the outside world through a serial port (TTL level)."
- English edition: "HLK-LD2410S battery-powered Ultra-low power consumption The human body has a millimeter-wave
  sensor to communicate with the outside world through a serial port (TTL level)."

The English sentence is a garbled machine translation of the Chinese term for "human presence"; the Chinese says only
that the sensor is a battery-powered, ultra-low-power human presence mmWave sensor that talks over a TTL serial port.

#### D5. Section 2.2.9: name of the second factor

CN p. 6-7, section 2.2.9 "Automatically update threshold command" [translated] - EN p. 9, section 2.2.9.

| Chinese edition (translated) | English edition |
| --- | --- |
| 00 02 trigger factor | 00 02 Trigger factor |
| 00 01 hold factor | 00 01 Retention factor |
| 00 78 scan time | 00 78 Scanning time |

The Chinese word for "hold" is the same as in "hold threshold" (commands 0x0076/0x0077), so the second parameter is the
**hold** factor; the English "Retention factor" hides that link. The values are the same. Neither edition gives the
unit of the scan time.

#### D6. Minor wording and typos

None of these change the meaning.

| Place | Chinese edition | English edition |
| --- | --- | --- |
| CN p. 3 / EN p. 5, section 2.2.2, footnote 1 | "In this table, X represents the version number." [translated] - capital X | "In this table, x represents the version number" - lower-case x |
| CN p. 6 / EN p. 8, Table 2-2 title | "Definition of the parameter words and value ranges of the common parameter" [translated] - one character of the Chinese word for "parameter" is missing in "common parameter" | "The definition of Parameter word and value range of the common parameter" |
| CN p. 5-6 / EN p. 8-9, sections 2.2.7 and 2.2.8 headings | "Write / read **common** parameter command" [translated] - the same term in both | "Write generic parameter commands" / "Read common parameter commands" - two different words for the same term |
| CN p. 2 / EN p. 4, section 2.1 | "minimal data" [translated], used throughout | "minimal data" and once "minimalist data format" |

### Errors shared by both editions

The following are printed identically in the Chinese edition, so the Chinese edition does not resolve them. Each is
described by a "Note (converter)" in the English conversion.

| Section (CN page / EN page) | Shared error |
| --- | --- |
| 2.2.1 (3 / 5) | Command value text "00 00 00 01 00 00 standard data output mode" [translated] differs from the send frame `00 00 01 00 00 00`. |
| 2.2.2 (3 / 5) | ACK version fields printed as placeholders `0x100`, `0x 00`, `0x 00`. |
| 2.2.3 (4 / 6) | Text "return value: 2-byte protocol version (0x0001)" [translated], but the ACK carries "enable success" `00 00`, "protocol version" `03 00` and "buffer size" `80 00` [translated]. |
| 2.2.8 (6 / 9) | Return value "(4-byte parameter word) * N" [translated]; ACK length `1A 00` although the data is 28 bytes. |
| 2.2.9 (6-7 / 9) | Command values written `00 02`, `00 01`, `00 78` but sent as `02 00`, `01 00`, `78 00`; "ACK (success)" [translated] shows only the progress report frame. |
| 2.2.10 (7 / 10) | Example list `[50, 46, 34, 32, 32, 32, 32, 32, 50, 46, 34, 32, 32, 32, 32, 32]` does not match the frame bytes (gate 2 `2E`, gate 10 `20`, gates 11-15 `1E`). |
| 2.2.11 (8 / 11) | Same example list; ACK bytes gate 2 `22`, gate 10 `20`, gates 11-15 `1E`. |
| 2.2.11, 2.2.13 (8, 10 / 11, 12-13) | Return value text does not mention the 2-byte ACK status that the example ACK carries. |
| Table 2-2 (6 / 8) | Distance gate ranges `1~16` and `0~16` while the gate commands cover gates 0-15. |

### Figures

- Cover photo: differs from the English edition (larger and cropped closer, see
  [D1](#d1-document-layout-and-frontback-matter)), so it was extracted from the Chinese PDF to
  `img/serial_protocol_zh/cover_ld2410s_module_photo.png` and is shown in the [Cover](#cover) section. The photo has no
  text.
- Figure 1-1 (a) front and (b) back (CN p. 1, EN p. 3): the same photos with the same red outlines and pin numbers;
  the back photo is cropped slightly differently (564 x 556 px in the Chinese PDF, 536 x 536 px in the English PDF).
  Because the content is the same, the translation uses the English conversion's files in `img/serial_protocol/`.
  The captions are "(a) front", "(b) back" and "Figure 1-1 photos of the front and back of the hardware LD2410S"
  [translated].
