# HLK-LD2410S Serial Communication Protocol V1.00

**HLK-LD2410S — Low Power Human Presence Sensor Module — Serial Communication Protocol**

| Item | Value |
| --- | --- |
| Vendor | Shenzhen Hi-Link Electronic Co., Ltd. |
| Version | V1.00 |
| Revised date | 2024-8-23 |
| Copyright | Copyright by @ Hi-Link Electronic Co., Ltd. |
| Source | [HLK-LD2410S_serial_communication_protocol-en-V1.00.pdf](../raw/HLK-LD2410S_serial_communication_protocol-en-V1.00.pdf); downloaded from the public Google Drive folder <https://drive.google.com/drive/folders/1wC8KC-DaNavNbpeVouZ1HdiBzZ9YrAcg> as "HLK-LD2410S serial communication protocol-V1.00.pdf" |

> Converted to Markdown from the vendor PDF; content unchanged except formatting. Anything not in English was translated
> to English and marked [translated].

*Cover figure: Hi-Link logo and a photo of the HLK-LD2410S module (blue PCB with two patch antennas, a QFN chip and a
5-pin header labelled 3V3, GND, OT1, RX, OT2). No non-English text.*

## Contents

- [1. Hardware description](#1-hardware-description)
  - [1.1. Hardware LD2410S](#11-hardware-ld2410s)
- [2. Communication protocol](#2-communication-protocol)
  - [2.1. Format of reported data](#21-format-of-reported-data)
  - [2.2. Send commands and ACK](#22-send-commands-and-ack)
    - [2.2.1. Switch the module output mode](#221-switch-the-module-output-mode)
    - [2.2.2. Read the firmware version command](#222-read-the-firmware-version-command)
    - [2.2.3. Enable configuration command](#223-enable-configuration-command)
    - [2.2.4. End configuration command](#224-end-configuration-command)
    - [2.2.5. Write Serial number command](#225-write-serial-number-command)
    - [2.2.6. Read serial number command](#226-read-serial-number-command)
    - [2.2.7. Write generic parameter commands](#227-write-generic-parameter-commands)
    - [2.2.8. Read common parameter commands](#228-read-common-parameter-commands)
    - [2.2.9. Automatically update the threshold command](#229-automatically-update-the-threshold-command)
    - [2.2.10. Write the trigger threshold parameter command](#2210-write-the-trigger-threshold-parameter-command)
    - [2.2.11. Read trigger threshold parameter command](#2211-read-trigger-threshold-parameter-command)
    - [2.2.12. Write the hold threshold command](#2212-write-the-hold-threshold-command)
    - [2.2.13. Read the hold threshold parameter command](#2213-read-the-hold-threshold-parameter-command)
- [3. Version history](#3-version-history)
- [Technical support and contact information](#technical-support-and-contact-information)

# 1. Hardware description

## 1.1. Hardware LD2410S

Figure 1-1 shows both sides of the hardware LD2410S. The hardware LD2410S reserve five pin holes (factory supplied pins)
called J2 for power supply and communication. J1 is the SWD interface for burning and debugging MCU programs.

| (a) Front | (b) Back |
| --- | --- |
| ![Figure 1-1 (a) Front of the hardware LD2410S, J2 pins 1-5](img/serial_protocol/fig1-1a_ld2410s_front.png) | ![Figure 1-1 (b) Back of the hardware LD2410S, J1 pins 1-4](img/serial_protocol/fig1-1b_ld2410s_back_j1.png) |

*Figure 1-1 Front and rear of the hardware LD2410S: (a) Front — antenna side with the "HLK-LD2410S" silkscreen and the
J2 header outlined in red, pins 1 to 5 labelled 3V3, GND, OT1, RX, OT2; (b) Back — component side with the MCU and the
J1 pads outlined in red, pins 1 to 4 labelled GND, DIO, CLK, 3V3.*

For details about the pins of J1 and J2, see Table 1-1 and Table 1-2.

**Table 1-1 J1 pin description**

| J#PIN# | Name | Function | Remark |
| --- | --- | --- | --- |
| J1Pin1 | GND | Grounding | - |
| J1Pin2 | DIO | SWDInterface data cable | 0~3.3V |
| J1Pin3 | CLK | SWDInterface clock line | 0~3.3V |
| J1Pin4 | 3V3 | Power input | 3.0V~3.6V, Typ. 3.3V |

**Table 1-2 J2 pin description**

| J#PIN# | Name | Function | Remark |
| --- | --- | --- | --- |
| J1Pin1 | 3V3 | Power input | 3.0V~3.6V, Typ. 3.3V |
| J1Pin2 | GND | Grounding | - |
| J1Pin3 | OT1 | UART_TX | 0~3.3V |
| J1Pin4 | RX | UART_RX | 0~3.3V |
| J1Pin5 | OT2 | IO, which is used to report the detection status: the high level is manned, and the low level is unmanned | 0~3.3V |

> Note (converter): Table 1-2 describes the J2 header, but its pin column is labelled "J1Pin1" to "J1Pin5" as printed.

# 2. Communication protocol

This communication protocol is mainly used by users who need to do secondary development without visual tools.
HLK-LD2410S battery-powered Ultra-low power consumption The human body has a millimeter-wave sensor to communicate with
the outside world through a serial port (TTL level). Sensor data output and parameter configuration commands are carried
out under this protocol. The default baud rate of the serial port on the sensor is 115200. The port has 1 stop bit and
no parity bit.

The basic process for parameter configuration using commands is as follows:

1. Enter the command mode.
2. Set parameter commands or obtain parameter commands.
3. Exit the command mode.

**HLK-LD2410S data communication uses a small-endian format, and all data in the following table is hexadecimal.**

## 2.1. Format of reported data

Table 2-1 Reported data formats describes the formats of the data reported by sensors. There are three types of
HLK-LD2410S report data, namely, minimal data report format, standard data report format, and automatic threshold
progress report data format. By default, the sensor reports the minimalist data format. Standard data reporting format
is used to match the upper computer tools; The automatic threshold progress reporting data format is used only when
automatic thresholds are generated.

**Table 2-1 Reported data formats**

Minimal data:

| Frame head | Target state | Object distance | Frame end |
| --- | --- | --- | --- |
| 6E | 1 byte (0/1 indicates no one; 2/3 Indicate someone) | 2 bytes (unit: cm) | 62 |

Standard data:

| Frame head | Intra-frame data length | Data type | Target state | Object distance | Reserved Bits | Energy values for each distance gate | Frame end |
| --- | --- | --- | --- | --- | --- | --- | --- |
| F4 F3 F2 F1 | 2 bytes | 0x01 | 1 byte (0/1 indicates no one; 2/3 Indicates someone) | 2 bytes (unit: cm) | 2 bytes | 64 bytes | F8 F7 F6 F5 |

Automatic threshold progress data:

| Frame head | Intra-frame data length | Data type | Threshold generation progress | Frame end |
| --- | --- | --- | --- | --- |
| F4 F3 F2 F1 | 2 bytes | 0x03 | 2 bytes (progress \*100) | F8 F7 F6 F5 |

## 2.2. Send commands and ACK

### 2.2.1. Switch the module output mode

This command is used to switch the module output mode.

- Command word: 0x007A
- Command value:
  - 00 00 00 01 00 00 Standard data output mode
  - 00 00 00 00 00 00 Minimal data output mode
- Returned value: 00 00 successfully set

Send data:

| Frame head | Intra-frame data length | Command word | Parameter values | Frame end |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 08 00 | 7A 00 | 00 00 01 00 00 00 | 04 03 02 01 |

```text
FD FC FB FA 08 00 7A 00 00 00 01 00 00 00 04 03 02 01
```

> Note (converter): the "Command value" text gives standard mode as `00 00 00 01 00 00`, but the send frame carries
> `00 00 01 00 00 00`. Both are kept as printed.

ACK (Success):

| Frame head | Intra-frame data length | Command word | Parameter values | Frame end |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 04 00 | 7A 01 | 00 00 | 04 03 02 01 |

```text
FD FC FB FA 04 00 7A 01 00 00 04 03 02 01
```

### 2.2.2. Read the firmware version command

This command reads the sensor firmware version.

- Command word: 0x0000
- Command value: None
- Returned value: 2 bytes major version number + 2 bytes minor version number + 2 bytes patch version number

Send data:

| Frame head | Intra-frame data length | Command word | Frame end |
| --- | --- | --- | --- |
| FDFCFBFA | 0200 | 0000 | 04030201 |

```text
FD FC FB FA 02 00 00 00 04 03 02 01
```

ACK (Success):

| Frame head | Intra-frame data length | Command word | Major version | Minor version | Patch version | Frame end |
| --- | --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 08 00 | 00 01 | 0x100 | 0x 00 | 0x 00 | 04 03 02 01 |

Footnote 1: In this table, x represents the version number

```text
FD FC FB FA 08 00 00 01 [0x100] [0x 00] [0x 00] 04 03 02 01
```

> Note (converter): the version fields are printed as placeholders ("0x100", "0x 00", "x represents the version
> number"), not as concrete bytes; they are shown in brackets above exactly as printed. Unlike most other ACKs, this one
> has no 2-byte ACK status field.

### 2.2.3. Enable configuration command

Any other command sent to the sensor can be executed only after this command is sent. Otherwise, it is invalid.

- Command word: 0x00FF
- Command value: 0x0001
- Return value: 2-byte protocol version (0x0001)

Send data:

| Frame head | Intra-frame data length | Command word | Command value | Frame end |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 0400 | FF00 | 0100 | 04030201 |

```text
FD FC FB FA 04 00 FF 00 01 00 04 03 02 01
```

ACK (Success):

| Frame head | Intra-frame data length | Command word | Enable | Protocol version number | buffer size | Frame end |
| --- | --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 0800 | FF01 | 0000 | 0300 | 8000 | 04030201 |

```text
FD FC FB FA 08 00 FF 01 00 00 03 00 80 00 04 03 02 01
```

> Note (converter): the text says the return value is a 2-byte protocol version 0x0001, but the example ACK carries
> protocol version `03 00` (0x0003) and also an "Enable" field and a "buffer size" field that the text does not mention.

### 2.2.4. End configuration command

This command enables the sensor to stop the parameter configuration mode and resume the working mode. If you want to run
other commands again, you need to send the enable configuration command first.

- Command word: 0x00FE
- Command value: None
- Return value: 2-byte ACK status (0 succeeded, 1 failed)

Send data:

| Frame head | Intra-frame data length | Command word | Frame end |
| --- | --- | --- | --- |
| FDFCFBFA | 0200 | FE00 | 04030201 |

```text
FD FC FB FA 02 00 FE 00 04 03 02 01
```

ACK (Success):

| Frame head | Intra-frame data length | Command word | ACK | Frame end |
| --- | --- | --- | --- | --- |
| FDFCFBFA | 0400 | FE01 | 00 00 | 04030201 |

```text
FD FC FB FA 04 00 FE 01 00 00 04 03 02 01
```

### 2.2.5. Write Serial number command

This command writes the sensor serial number.

- Command word: 0x0010
- Command value: 2 bytes serial number length + 8 bytes serial number
- Return value: 2-byte ACK status (0 succeeded, 1 failed)

Send data: (for example: SN is 12345678)

| Frame head | Intra-frame data length | Command word | Serial number length | Serial number | Frame end |
| --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 0C00 | 10 00 | 0800 | 31 32 33 34 35 36 37 38 | 04 03 02 01 |

```text
FD FC FB FA 0C 00 10 00 08 00 31 32 33 34 35 36 37 38 04 03 02 01
```

ACK (Success):

| Frame head | Intra-frame data length | Command word | ACK | Frame end |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 0400 | 1001 | 0000 | 04030201 |

```text
FD FC FB FA 04 00 10 01 00 00 04 03 02 01
```

### 2.2.6. Read serial number command

This command reads the sensor serial number.

- Command word: 0x0011
- Command value: None
- Return value: 2-byte ACK status (0 succeeded, 1 failed) + 2-byte serial number length + 8-byte serial number

Send data:

| Frame head | Intra-frame data length | Command word | Frame end |
| --- | --- | --- | --- |
| FDFCFBFA | 0200 | 1100 | 04030201 |

```text
FD FC FB FA 02 00 11 00 04 03 02 01
```

Sensor ACK: (Success, serial number: 12345678)

| Frame head | Intra-frame data length | Command word | ACK | Serial number length | Serial number | Frame end |
| --- | --- | --- | --- | --- | --- | --- |
| FDFCFBFA | 0E00 | 1101 | 0000 | 0800 | 3132333435363738 | 04030201 |

```text
FD FC FB FA 0E 00 11 01 00 00 08 00 31 32 33 34 35 36 37 38 04 03 02 01
```

### 2.2.7. Write generic parameter commands

This command is used to set the general parameters of a sensor.

- Command word: 0x0070
- Command value: (2-byte parameter word + 4-byte parameter value)\*N
- Return value: 2-byte ACK status (0 succeeded, 1 failed)

Send data: (For example: "Detect farthest distance gate" =12; "Detect nearest distance gate" = 0; "No one delay time
(seconds)" = 40; "Status reporting Frequency" = 0.5 Hz. "Distance reporting frequency" = 0.5Hz; "Response Speed" =
Normal)

| Frame head | Intra-frame data length | Command word | Detect the farthest distance gate | Detect the nearest distance gate |
| --- | --- | --- | --- | --- |
| FDFCFBFA | 2600 | 7000 | 05000C000000 | 0A0000000000 |

| Unattended delay time (s) | Frequency of status reporting | Frequency of distances reporting | Respond speed | Frame end |
| --- | --- | --- | --- | --- |
| 060028000000 | 020005000000 | 0C0005000000 | 0B0005000000 | 04030201 |

```text
FD FC FB FA 26 00 70 00 05 00 0C 00 00 00 0A 00 00 00 00 00 06 00 28 00 00 00 02 00 05 00 00 00
0C 00 05 00 00 00 0B 00 05 00 00 00 04 03 02 01
```

> Note (converter): the example sets both frequencies to 0.5 Hz but sends the value `05`, so the frequency appears to be
> encoded as Hz x 10; the document does not state this encoding (Table 2-2 gives the range in Hz).

ACK (Success):

| Frame head | Intra-frame data length | Command word | ACK | Frame end |
| --- | --- | --- | --- | --- |
| FDFCFBFA | 0400 | 7001 | 0000 | 04030201 |

```text
FD FC FB FA 04 00 70 01 00 00 04 03 02 01
```

Table 2-2 describes the parameters and value ranges of common parameters.

**Table 2-2 The definition of Parameter word and value range of the common parameter**

| Name of parameter | Parameter word | Range of value | Unit |
| --- | --- | --- | --- |
| Detect the farthest distance gate | 05 | 1~16 | - |
| Detect the nearest distance gate | 0A | 0~16 | - |
| Unmanned delay time | 06 | 10~120 | s |
| Frequency of status reporting | 02 | 0.5~8 (0.5 step) | Hz |
| Frequency of distance reporting | 0C | 0.5~8 (0.5 step) | Hz |
| Response speed | 0B | 5(Normal)/ 10(Fast) | - |

> Note (converter): the distance gate ranges (1~16 and 0~16) allow the value 16, while sections 2.2.10 to 2.2.13
> describe distance gates 0 to 15.

> Note (converter, not part of the vendor document): firmware V1.1.1 accepts parameter words 0x00 to 0x0D in 0x0070
> and 0x0071, not only the six in Table 2-2. Our firmware analysis names them p0 to p13 after the word
> ([LD2410S-protocol-v1.1.1.md §4.11](../../LD2410S-protocol-v1.1.1.md#411-parameters-p0-to-p13), static analysis,
> not checked on a device except where that file says so). Values are in the units the firmware stores.
>
> | p | Word | Meaning | Factory | In Table 2-2 |
> | --- | --- | --- | --- | --- |
> | p0 | 00 | state lock for testing (0x10-0x13 hold detection in state 0-3); a read returns the current state | 0 | no |
> | p1 | 01 | range extension in state 0: the module wakes up to gate p5 + p1 | 4 | no |
> | p2 | 02 | Frequency of status reporting: report rate while a target is present, 0.1 Hz | 40 (4 Hz) | yes |
> | p3 | 03 | dB that calibration (0x0009) adds for the trigger thresholds (0x0072) | 2 | no (trigger factor of 0x0009) |
> | p4 | 04 | dB that calibration adds for the thresholds of state 1, "check" (undocumented 0x0074) | 2 | no |
> | p5 | 05 | Detect the farthest distance gate: gates below p5 are used | 12 (8.4 m) | yes |
> | p6 | 06 | Unmanned delay time, s | 40 | yes |
> | p7 | 07 | length of state 3, "countdown", in units of 4 frames | 6 | no |
> | p8 | 08 | dB that calibration adds for the hold thresholds (0x0076) | 1 | no (retention factor of 0x0009) |
> | p9 | 09 | dB that calibration adds for the thresholds of state 3 (undocumented 0x0078) | 1 | no |
> | p10 | 0A | Detect the nearest distance gate | 0 | yes |
> | p11 | 0B | Response speed: measurement rate with no target, 0.1 Hz (5 Normal, 10 Fast) | 5 | yes |
> | p12 | 0C | Frequency of distance reporting: measurement rate while a target is present, 0.1 Hz | 5 (0.5 Hz) | yes |
> | p13 | 0D | calibration time, s | 120 | no (scan time of 0x0009) |
>
> The firmware checks only that p5 stays above p10, against the value already stored, so write 0A before 05. It
> does not check the other ranges in Table 2-2.

### 2.2.8. Read common parameter commands

This command reads the configuration parameters of the sensor.

- Command word: 0x0071
- Command value: (2 bytes parameter word)\*N
- Return value: (4bytes parameter word)\*N

Send data:

| Frame head | Intra-frame data length | Command word | Detect the farthest distance gate | Detect the nearest distance gate |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 0E 00 | 71 00 | 05 00 | 0A 00 |

| Unattended delay time (s) | Frequency of status reporting | Frequency of distances reporting | Respond speed | Frame end |
| --- | --- | --- | --- | --- |
| 06 00 | 02 00 | 0C 00 | 0B 00 | 04 03 02 01 |

```text
FD FC FB FA 0E 00 71 00 05 00 0A 00 06 00 02 00 0C 00 0B 00 04 03 02 01
```

ACK: (Successful example:

"Detect farthest distance gate" = 12; "Detect nearest distance gate" = 0; "No one delay time (seconds)" = 40; "Status
reporting Frequency" = 0.5 Hz. "Distance reporting frequency" = 0.5Hz; "Response Speed" = Normal)

| Frame header | Intra-frame data length | Command word | ACK | Detects the farthest distance gate | Detects the nearest distance gate |
| --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 1A 00 | 71 01 | 00 00 | 0C 00 00 00 | 00 00 00 00 |

| Unattended delay time (s) | Frequency of status reporting | Frequency of distances reporting | Respond speed | Frame end |
| --- | --- | --- | --- | --- |
| 28 00 00 00 | 05 00 00 00 | 05 00 00 00 | 05 00 00 00 | 04 03 02 01 |

```text
FD FC FB FA 1A 00 71 01 00 00 0C 00 00 00 00 00 00 00 28 00 00 00 05 00 00 00 05 00 00 00 05 00 00 00
04 03 02 01
```

> Note (converter): the ACK length field is `1A 00` (26), but the data between the length field and the frame end is
> 28 bytes (2 command word + 2 ACK + 6 x 4 values), which would be `1C 00`.
>
> Note (converter): the "Return value" text says "4bytes parameter word" and does not mention the 2-byte ACK status;
> the example returns a 2-byte ACK status followed by 4-byte parameter values.

### 2.2.9. Automatically update the threshold command

This command is used to automatically update the threshold.

- Command word: 0x0009
- Command value:
  - 00 02 Trigger factor
  - 00 01 Retention factor
  - 00 78 Scanning time
- Return value: 2 bytes (progress \*100)

Send data:

| Frame header | Intra-frame data length | Command word | Trigger factor | Retention factor | Scanning time | Frame end |
| --- | --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 08 00 | 09 00 | 02 00 | 01 00 | 78 00 | 04 03 02 01 |

```text
FD FC FB FA 08 00 09 00 02 00 01 00 78 00 04 03 02 01
```

> Note (converter): the "Command value" text writes the values as `00 02`, `00 01`, `00 78` (most significant byte
> first), while the send frame carries them little-endian as `02 00`, `01 00`, `78 00`. The unit of "Scanning time" is
> not given.

ACK (Success)

| | Frame head | Intra-frame data length | Data type | Threshold generation progress | Frame end |
| --- | --- | --- | --- | --- | --- |
| Automatic threshold progress data | F4 F3 F2 F1 | 2bytes | 0x03 | 2 bytes (progress \*100) | F8 F7 F6 F5 |

> Note (converter): under "ACK (Success)" the document shows only the automatic threshold progress report frame
> (`F4 F3 F2 F1` ... `F8 F7 F6 F5`) and no command ACK frame (`FD FC FB FA` ... `04 03 02 01`, command word `09 01`).

### 2.2.10. Write the trigger threshold parameter command

This command is used to set the triggering threshold for the distance gate from 0 to 15 of a sensor.

- Command word: 0x0072
- Command value: (2-byte parameter word+ 4-byte parameter value)\*N
- Return value: 2-byte ACK status (0 succeeded, 1 failed)

Send data: (For example: Trigger threshold= [50, 46, 34, 32, 32, 32, 32, 32, 50, 46, 34, 32, 32, 32, 32, 32])

| Frame head | Intra-frame data length | Command word | 0 distance gate Trigger threshold | 1 distance gate Trigger threshold | 2 distance gate Trigger threshold | 3 distance gate Trigger threshold |
| --- | --- | --- | --- | --- | --- | --- |
| FDFCFBFA | 6200 | 7200 | 000032 000000 | 01002E 000000 | 02002E 000000 | 030020 000000 |

| 4 distance gate Trigger threshold | 5 distance gate Trigger threshold | 6 distance gate Trigger threshold | 7 distance gate Trigger threshold | 8 distance gate Trigger threshold | 9 distance gate Trigger threshold | 10 distance gate Trigger threshold |
| --- | --- | --- | --- | --- | --- | --- |
| 040020 000000 | 050020 000000 | 060020 000000 | 070020 000000 | 080032 000000 | 09002E 000000 | 0A0020 000000 |

| 11 distance gate Trigger threshold | 12 distance gate Trigger threshold | 13 distance gate Trigger threshold | 14 distance gate Trigger threshold | 15 distance gate Trigger threshold | Frame end |
| --- | --- | --- | --- | --- | --- |
| 0B001E 000000 | 0C001E 000000 | 0D001E 000000 | 0E001E 000000 | 0F001E 000000 | 04030201 |

```text
FD FC FB FA 62 00 72 00
00 00 32 00 00 00  01 00 2E 00 00 00  02 00 2E 00 00 00  03 00 20 00 00 00
04 00 20 00 00 00  05 00 20 00 00 00  06 00 20 00 00 00  07 00 20 00 00 00
08 00 32 00 00 00  09 00 2E 00 00 00  0A 00 20 00 00 00  0B 00 1E 00 00 00
0C 00 1E 00 00 00  0D 00 1E 00 00 00  0E 00 1E 00 00 00  0F 00 1E 00 00 00
04 03 02 01
```

> Note (converter): the frame bytes do not match the example list. The list gives gate 2 = 34 (0x22), gate 10 = 34
> (0x22) and gates 11-15 = 32 (0x20); the frame sends gate 2 = 0x2E (46), gate 10 = 0x20 (32) and gates 11-15 = 0x1E
> (30).

ACK (Success):

| Frame head | Intra-frame data length | Command word | ACK | Frame end |
| --- | --- | --- | --- | --- |
| FDFCFBFA | 0400 | 7201 | 0000 | 04030201 |

```text
FD FC FB FA 04 00 72 01 00 00 04 03 02 01
```

### 2.2.11. Read trigger threshold parameter command

This command is used to read the trigger threshold parameters of the distance gate from 0 to 15 of a sensor.

- Command word: 0x0073
- Command value: (2-byte parameter word) \* N
- Ruturn value: (4-byte parameter value) \* N

Send data:

| Frame head | Intra-frame data length | Command word | 0 distance gate Trigger threshold | 1 distance gate Trigger threshold | 2 distance gate Trigger threshold | 3 distance gate Trigger threshold |
| --- | --- | --- | --- | --- | --- | --- |
| FDFCFBFA | 2200 | 7300 | 0000 | 0100 | 0200 | 0300 |

| 4 distance gate Trigger threshold | 5 distance gate Trigger threshold | 6 distance gate Trigger threshold | 7 distance gate Trigger threshold | 8 distance gate Trigger threshold | 9 distance gate Trigger threshold | 10 distance gate Trigger threshold |
| --- | --- | --- | --- | --- | --- | --- |
| 0400 | 0500 | 0600 | 0700 | 0800 | 0900 | 0A00 |

| 11 distance gate Trigger threshold | 12 distance gate Trigger threshold | 13 distance gate Trigger threshold | 14 distance gate Trigger threshold | 15 distance gate Trigger threshold | Frame end |
| --- | --- | --- | --- | --- | --- |
| 0B00 | 0C00 | 0D00 | 0E00 | 0F00 | 04030201 |

```text
FD FC FB FA 22 00 73 00
00 00 01 00 02 00 03 00 04 00 05 00 06 00 07 00
08 00 09 00 0A 00 0B 00 0C 00 0D 00 0E 00 0F 00
04 03 02 01
```

ACK (Success): (For example:Trigger threshold= [50, 46, 34, 32, 32, 32, 32, 32, 50, 46, 34, 32, 32, 32, 32, 32])

| Frame head | Intra-frame data length | Command word | ACK | 0 distance gate Trigger threshold | 1 distance gate Trigger threshold | 2 distance gate Trigger threshold |
| --- | --- | --- | --- | --- | --- | --- |
| FDFCFBFA | 4400 | 7301 | 0000 | 32000000 | 2E000000 | 22000000 |

| 3 distance gate Trigger threshold | 4 distance gate Trigger threshold | 5 distance gate Trigger threshold | 6 distance gate Trigger threshold | 7 distance gate Trigger threshold | 8 distance gate Trigger threshold | 9 distance gate Trigger threshold |
| --- | --- | --- | --- | --- | --- | --- |
| 20000000 | 20000000 | 20000000 | 20000000 | 20000000 | 32000000 | 2E000000 |

| 10 distance gate Trigger threshold | 11 distance gate Trigger threshold | 12 distance gate Trigger threshold | 13 distance gate Trigger threshold | 14 distance gate Trigger threshold | 15 distance gate Trigger threshold | Frame end |
| --- | --- | --- | --- | --- | --- | --- |
| 20000000 | 1E000000 | 1E000000 | 1E000000 | 1E000000 | 1E000000 | 04030201 |

```text
FD FC FB FA 44 00 73 01 00 00
32 00 00 00  2E 00 00 00  22 00 00 00  20 00 00 00
20 00 00 00  20 00 00 00  20 00 00 00  20 00 00 00
32 00 00 00  2E 00 00 00  20 00 00 00  1E 00 00 00
1E 00 00 00  1E 00 00 00  1E 00 00 00  1E 00 00 00
04 03 02 01
```

> Note (converter): the ACK bytes do not fully match the example list: gate 10 is 0x20 (32) instead of 34 (0x22), and
> gates 11-15 are 0x1E (30) instead of 32 (0x20). The ACK also does not match the example frame of section 2.2.10
> (gate 2 is 0x22 here, 0x2E there).
>
> Note (converter): the "Return value" text does not mention the 2-byte ACK status that the example ACK carries before
> the values.

### 2.2.12. Write the hold threshold command

This command is used to write the hold threshold of the distance gate from 0 to 15 of a sensor.

- Command word: 0x0076
- Command value: (2-byte parameter word + 4-byte parameter value) \* N
- Return value: 2-byte ACK status (0 succeeded, 1 failed)

Send data: (example:Holding threshold= [15, 15, 15, 15, 15, 15, 15, 15, 09, 09, 09, 09, 09, 09, 09, 09] )

| Frame head | Intra-frame data length | Command word | 0 distance gate holding threshold | 1 distance gate holding threshold | 2 distance gate holding threshold | 3 distance gate holding threshold |
| --- | --- | --- | --- | --- | --- | --- |
| FDFCFBFA | 6200 | 7600 | 00000F 000000 | 01000F 000000 | 02000F 000000 | 03000F 000000 |

| 4 distance gate holding threshold | 5 distance gate holding threshold | 6 distance gate holding threshold | 7 distance gate holding threshold | 8 distance gate holding threshold | 9 distance gate holding threshold | 10 distance gate holding threshold |
| --- | --- | --- | --- | --- | --- | --- |
| 04000F 000000 | 05000F 000000 | 06000F 000000 | 07000F 000000 | 080009 000000 | 090009 000000 | 0A0009 000000 |

| 11 distance gate holding threshold | 12 distance gate holding threshold | 13 distance gate holding threshold | 14 distance gate holding threshold | 15 distance gate holding threshold | Frame end |
| --- | --- | --- | --- | --- | --- |
| 0B0009 000000 | 0C0009 000000 | 0D0009 000000 | 0E0009 000000 | 0F0009 000000 | 04030201 |

```text
FD FC FB FA 62 00 76 00
00 00 0F 00 00 00  01 00 0F 00 00 00  02 00 0F 00 00 00  03 00 0F 00 00 00
04 00 0F 00 00 00  05 00 0F 00 00 00  06 00 0F 00 00 00  07 00 0F 00 00 00
08 00 09 00 00 00  09 00 09 00 00 00  0A 00 09 00 00 00  0B 00 09 00 00 00
0C 00 09 00 00 00  0D 00 09 00 00 00  0E 00 09 00 00 00  0F 00 09 00 00 00
04 03 02 01
```

ACK (Success):

| Frame head | Intra-frame data length | Command word | ACK | Frame end |
| --- | --- | --- | --- | --- |
| FDFCFBFA | 0400 | 7601 | 0000 | 04030201 |

```text
FD FC FB FA 04 00 76 01 00 00 04 03 02 01
```

### 2.2.13. Read the hold threshold parameter command

This command is used to read the hold threshold parameters of the distance gate from 0 to 15 of a sensor.

- Command word: 0x0077
- Command value: (2-byte parameter word) \* N
- Return value: (4-byte parameter value) \* N

Send data:

| Frame head | Intra-frame data length | Command word | 0 distance gate holding threshold | 1 distance gate holding threshold | 2 distance gate holding threshold | 3 distance gate holding threshold |
| --- | --- | --- | --- | --- | --- | --- |
| FDFCFBFA | 2200 | 7700 | 0000 | 0100 | 0200 | 0300 |

| 4 distance gate holding threshold | 5 distance gate holding threshold | 6 distance gate holding threshold | 7 distance gate holding threshold | 8 distance gate holding threshold | 9 distance gate holding threshold | 10 distance gate holding threshold |
| --- | --- | --- | --- | --- | --- | --- |
| 0400 | 0500 | 0600 | 0700 | 0800 | 0900 | 0A00 |

| 11 distance gate holding threshold | 12 distance gate holding threshold | 13 distance gate holding threshold | 14 distance gate holding threshold | 15 distance gate holding threshold | Frame end |
| --- | --- | --- | --- | --- | --- |
| 0B00 | 0C00 | 0D00 | 0E00 | 0F00 | 04030201 |

```text
FD FC FB FA 22 00 77 00
00 00 01 00 02 00 03 00 04 00 05 00 06 00 07 00
08 00 09 00 0A 00 0B 00 0C 00 0D 00 0E 00 0F 00
04 03 02 01
```

ACK (Success): (Example:Holding threshold= [15, 15, 15, 15, 15, 15, 15, 15, 09, 09, 09, 09, 09, 09, 09, 09])

| Frame head | Intra-frame data length | Command word | ACK | 0 distance gate holding threshold | 1 distance gate holding threshold | 2 distance gate holding threshold |
| --- | --- | --- | --- | --- | --- | --- |
| FDFCFBFA | 4400 | 7701 | 0000 | 0F000000 | 0F000000 | 0F000000 |

| 3 distance gate holding threshold | 4 distance gate holding threshold | 5 distance gate holding threshold | 6 distance gate holding threshold | 7 distance gate holding threshold | 8 distance gate holding threshold | 9 distance gate holding threshold |
| --- | --- | --- | --- | --- | --- | --- |
| 0F000000 | 0F000000 | 0F000000 | 0F000000 | 0F000000 | 09000000 | 09000000 |

| 10 distance gate holding threshold | 11 distance gate holding threshold | 12 distance gate holding threshold | 13 distance gate holding threshold | 14 distance gate holding threshold | 15 distance gate holding threshold | Frame end |
| --- | --- | --- | --- | --- | --- | --- |
| 09000000 | 09000000 | 09000000 | 09000000 | 09000000 | 09000000 | 04030201 |

```text
FD FC FB FA 44 00 77 01 00 00
0F 00 00 00  0F 00 00 00  0F 00 00 00  0F 00 00 00
0F 00 00 00  0F 00 00 00  0F 00 00 00  0F 00 00 00
09 00 00 00  09 00 00 00  09 00 00 00  09 00 00 00
09 00 00 00  09 00 00 00  09 00 00 00  09 00 00 00
04 03 02 01
```

> Note (converter): the "Return value" text does not mention the 2-byte ACK status that the example ACK carries before
> the values.

# 3. Version history

| Version | Time | Modification |
| --- | --- | --- |
| 1.00 | 2024/8/23 | First edition |

# Technical support and contact information

*Figure: Hi-Link company logo.*

**Shenzhen Hi-Link Electronic Co., Ltd**

- Address: 17F Building E, Xinghe WORLD, Minzhi Street, Long Hua district, Shenzhen 518131
- Phone: 0755-23152658/83575155
- Email: <sales@hlktech.com>
- Website: <https://www.hlktech.net/>
