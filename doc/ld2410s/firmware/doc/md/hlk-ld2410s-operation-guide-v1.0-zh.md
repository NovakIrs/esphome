# HLK-LD2410S Operation Guide 1.0 (Chinese edition): English translation and differences from the English edition

| | |
| --- | --- |
| Title (as printed) | "HLK-LD2410S usage tutorial" |
| Vendor | Not printed in the document (no logo, header or company name); Shenzhen Hi-Link Electronic Co., Ltd. by source |
| Version | 1.0 (from the file name only; no version or date is printed in the document) |
| Date | Not printed; PDF metadata: created 2024-08-20 with WPS |
| Source file name | `HLK-LD2410S使用教程1.0.pdf` ("HLK-LD2410S usage tutorial 1.0") (15 PDF pages: 2 pages of title and table of contents, 13 numbered pages) |
| Source | <https://h.hlktech.com/download/HLK-LD2410S-24G/2/> |
| Downloaded | 29. 11. 2026 |
| sha256 | `378bf78ddc441f5ec8a6ab5b022d02787be104605951fa9b8944a1d86dd3ed71` |
| Local copy | [../raw/HLK-LD2410S_Operation_Guide-zh-1.0.pdf](../raw/HLK-LD2410S_Operation_Guide-zh-1.0.pdf) |
| English edition | [hlk-ld2410s-operation-guide-v1.0.md](hlk-ld2410s-operation-guide-v1.0.md) (source `../raw/HLK-LD2410S_Operation_Guide-en-1.0.pdf`, 17 PDF pages) |
| Contents of this file | Full English translation of the Chinese edition, followed by the list of differences from the English edition |

The whole body of this file is the converter's English translation of the Chinese text (the original is in the PDF);
it is not marked [translated] line by line. A translation the converter is not sure of is marked [uncertain].

The [Translation](#translation) part follows the Chinese PDF in order, with its headings, numbering, tables, command
frames and log listings. It translates what the Chinese says, not what the English edition says. Where the two
editions differ, the translation links to the matching section of the
[Differences from the English edition](#differences-from-the-english-edition) part instead of repeating it. All 27
figures are the same images as in the English edition, so the figures link to the English conversion's files in
`img/operation_guide/`; their descriptions follow the English conversion, with the Chinese text in them translated.
SSCOM marks received and sent log lines with Chinese words; they are written here as RX and TX. Lines starting with
"Note (converter):" are not part of the vendor document.

"CN p. N" is the printed page number of the Chinese edition (PDF page N + 2); "EN p. N" is the printed page number of
the English edition (PDF page N + 3).

## Contents

- [Translation](#translation)
  - [Vendor table of contents (as printed)](#vendor-table-of-contents-as-printed)
  - [1. Wiring tutorial](#1-wiring-tutorial)
  - [2. Test whether the module works properly](#2-test-whether-the-module-works-properly)
  - [3. Notes and a collection of common problems](#3-notes-and-a-collection-of-common-problems)
  - [4. Debugging parameters](#4-debugging-parameters)
- [Differences from the English edition](#differences-from-the-english-edition)
  - [Summary](#summary)
  - [Section and page map](#section-and-page-map)
  - [Differences](#differences)
    - [D1. Document layout](#d1-document-layout)
    - [D2. Table of contents titles](#d2-table-of-contents-titles)
    - [D3. Section 2.3.2: both frequencies](#d3-section-232-both-frequencies)
    - [D4. Section 3.2.3: heading and answer](#d4-section-323-heading-and-answer)
    - [D5. Section 3.2.4: what a distance gate is](#d5-section-324-what-a-distance-gate-is)
    - [D6. Section 3.2.6: two names for one threshold](#d6-section-326-two-names-for-one-threshold)
    - [D7. Section 3.3.4: heading](#d7-section-334-heading)
    - [D8. Section 4.1.1: what happens after 120 s](#d8-section-411-what-happens-after-120-s)
    - [D9. Section 4.2: items 3 and 4](#d9-section-42-items-3-and-4)
    - [D10. Minor differences](#d10-minor-differences)
  - [Errors shared by both editions](#errors-shared-by-both-editions)
  - [Figures](#figures)

## Translation

### Vendor table of contents (as printed)

CN PDF p. 1-2. The title "HLK-LD2410S usage tutorial" is printed above it. Page numbers are the printed page numbers.

| Section | Title | Page |
| --- | --- | --- |
| 1 | Wiring tutorial | 1 |
| 2 | Test whether the module works properly | 1 |
| 2.1 | Install the driver file | 1 |
| 2.2 | View the serial port data | 2 |
| 2.2.1 | Default reported data | 2 |
| 2.2.2 | Check whether sending and receiving commands works | 3 |
| 2.3 | Simple test | 3 |
| 2.3.1 | Default parameters | 3 |
| 2.3.2 | Simple test | 4 |
| 3 | Notes and a collection of common problems | 5 |
| 3.1 | Matching firmware and host tool | 5 |
| 3.2 | Detailed explanation of the old host tool parameters | 5 |
| 3.2.1 | Minimum detection distance and maximum detection distance | 5 |
| 3.2.2 | Why is the module's detection range 8 m, yet it can be set to 8.4 m? | 6 |
| 3.2.3 | Why can a target within 1.4 m still be detected when the minimum distance gate is set to 1.4? | 6 |
| 3.2.4 | What is a distance gate? | 6 |
| 3.2.5 | What is the relationship between distance and threshold? | 6 |
| 3.2.6 | Trigger threshold and trigger signal-to-noise ratio threshold?? Hold threshold and hold signal-to-noise ratio threshold?? What are they all?? | 7 |
| 3.2.7 | What are the status reporting frequency and the distance reporting frequency? | 7 |
| 3.3 | Detailed explanation of the new host tool parameters | 7 |
| 3.3.1 | What are the trigger threshold and the hold threshold? | 7 |
| 3.3.2 | What is read/write sensor settings? | 7 |
| 3.3.3 | What is generating automatic thresholds for? | 8 |
| 3.3.4 | What is the no-one reporting time?? | 8 |
| 3.4 | How to upgrade the firmware by OTA | 8 |
| 3.5 | Collection of common problems | 9 |
| 3.5.1 | Serial port device fails to open? | 9 |
| 3.5.2 | Writing/reading parameters fails? | 10 |
| 3.5.3 | How to switch to standard data mode and parse standard data? | 10 |
| 3.5.4 | How to parse standard data? | 11 |
| 4 | Debugging parameters | 12 |
| 4.1 | Adjust parameters with automatically generated thresholds | 12 |
| 4.1.1 | Generate thresholds automatically with the host tool | 12 |
| 4.1.2 | Generate thresholds automatically with serial port commands | 12 |
| 4.2 | Fine-tuning parameters | 13 |

The chapters are numbered with Chinese numerals (one to four); they are written here as 1 to 4
([D1](#d1-document-layout)). For the titles of the English table of contents see [D2](#d2-table-of-contents-titles).

### 1. Wiring tutorial

CN p. 1.

| 2410S pin | CH340 (small serial port board) |
| --- | --- |
| 3V3 | 3.3V |
| GND | GND |
| OT1 (defined as TX) | RX |
| RX | TX |

Table caption in the source: "Pin -> corresponding wiring".

OT2 is defined as the OUT output pin and does not have to be connected.

![Wiring of HLK-LD2410S to a CH340 USB-serial board](img/operation_guide/01_wiring_ld2410s_ch340.png)

*Figure: photo of the HLK-LD2410S board (pins labelled OT2, RX, OT1, GND, 3V3) wired with jumper leads to a CH340
USB-to-serial adapter.*

### 2. Test whether the module works properly

#### 2.1. Install the driver file

CN p. 1.

(1) Open the driver file and click Install. When the installation is finished, a message says that the driver is
installed.

![CH340 driver installer (CH341SER.INF), "Install" button](img/operation_guide/02_ch340_driver_install.png)

![CH340 driver installer: "Driver installed successfully!"](img/operation_guide/03_ch340_driver_install_success.png)

*Figure: Windows file list showing `ch341ser.exe` (2024/8/1 9:15, application) and the "Driver install (X64)" dialog
with INF file `CH341SER.INF` (WCH.CN, USB-SERIAL CH340, 11/04/2011, 3.3.2011.11); an arrow points at the "Install"
button; a second dialog shows the message "Driver installed successfully!".*

(2) After the driver is installed, connect the cable. The port is then shown in Device Manager as in the figure below.

![Device Manager: Ports (COM & LPT) shows "USB-SERIAL CH340 (COM27)"](img/operation_guide/04_device_manager_com_port.png)

*Figure (CN p. 2): Windows Computer Management, Device Manager, "Ports (COM & LPT)" list: Silicon Labs CP210x USB to
UART Bridge (COM5), USB-SERIAL CH340 (COM25), USB-SERIAL CH340 (COM27) (highlighted by an arrow), Communications Port
(COM1).*

#### 2.2. View the serial port data

##### 2.2.1. Default reported data

CN p. 2.

The default serial port settings of the 2410S are a baud rate of 115200, 1 stop bit and no parity bit. The default
reported data is shown in the figure below. The data is in little-endian format. The distance is 0023, which is 35 in
decimal.

```text
[16:36:10.082]RX←◆6E 02 23 00 62
```

| Field | Bytes | Meaning |
| --- | --- | --- |
| Frame header | `6E` | |
| Target status | `02` | Occupied |
| Target distance | `23 00` | 35 cm |
| Frame tail | `62` | |

```text
[16:37:22.270]RX←◆6E 00 00 00 62
```

| Field | Bytes | Meaning |
| --- | --- | --- |
| Frame header | `6E` | |
| Target status | `00` | Unoccupied |
| Target distance | `23 00` | 35 cm |
| Frame tail | `62` | |

In the source the field names "target status" and "target distance" are printed in red and their values in blue.
The second breakdown repeats the distance of the first one; see
[Errors shared by both editions](#errors-shared-by-both-editions).

![SSCOM serial tool showing the default minimal reports at 115200 baud, HEX display and HEX send enabled](img/operation_guide/05_sscom_default_report_data.png)

*Figure: SSCOM serial terminal log with repeated lines `6E 02 23 00 62` from 16:36:05 to 16:36:10.337, followed by
`6E 00 00 00 62` at 16:37:22.270 and 16:37:24.311 (highlighted). Arrows point at the "HEX display", "HEX send" and
"Add timestamp and packet display" options and the baud rate 115200; the status bar reads "COM27 closed
115200bps,8,1,None,None".*

##### 2.2.2. Check whether sending and receiving commands works

CN p. 3.

Send the enable configuration command (`FD FC FB FA 04 00 FF 00 01 00 04 03 02 01`) and check whether there is a
reply. Normally, after the enable configuration command has been answered, the data reports stop. A parameter command
must be sent within 3 s. When no command is sent within 3 s, the module leaves configuration mode automatically.

![SSCOM: enable configuration command and its ACK](img/operation_guide/06_sscom_enable_config_ack.png)

*Figure: SSCOM serial terminal log (transcribed below; the send/reply pair is highlighted in the screenshot). SSCOM
marks received lines with a Chinese "received" and sent lines with "sent"; shown here as RX and TX.*

```text
[16:57:49.528]RX←◆6E 00 00 00 62
[16:57:51.898]RX←◆6E 00 00 00 62
[16:57:53.613]RX←◆6E 00 00 00 62
[16:57:55.655]RX←◆6E 00 00 00 62
[16:57:55.908]TX→◇FD FC FB FA 04 00 FF 00 01 00 04 03 02 01
[16:57:55.914]RX←◆FD FC FB FA 08 00 FF 01 00 00 03 00 80 00 04 03 02 01
[16:57:58.933]RX←◆6E 00 00 00 62
[16:58:00.975]RX←◆6E 00 00 00 62
[16:58:03.017]RX←◆6E 00 00 00 62
```

If sending and receiving work, the module works properly.

#### 2.3. Simple test

##### 2.3.1. Default parameters

CN p. 3.

![Host tool HLK-LD2410S_TOOL v1.3.0.1, default parameters (firmware v1.1.1)](img/operation_guide/07_host_v1301_default_parameters.png)

*Figure: screenshot of HLK-LD2410S_TOOL v1.3.0.1, "Parameter view/settings" page, connected on COM11 at 115200,
showing "Version: v1.1.1, SN:12345678". Values shown:*

| Parameter | Value |
| --- | --- |
| Minimum detection distance (m) | 0 |
| Maximum detection distance (m) | 8.4 |
| Status reporting frequency (Hz) | 4.0 |
| Distance reporting frequency (Hz) | 0.5 |
| Response speed | Normal (other option: Fast) |
| No-one reporting time (s) | 40 |

| Gate | 00 | 01 | 02 | 03 | 04 | 05 | 06 | 07 | 08 | 09 | 10 | 11 | 12 | 13 | 14 | 15 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Trigger threshold (10~95 dB) | 48 | 42 | 36 | 34 | 32 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 |
| Hold threshold (10~95 dB) | 45 | 42 | 33 | 32 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 |

*Buttons at the bottom: "Read sensor settings", "Write sensor settings", "Generate automatic thresholds", "Save
current configuration", "Reset". Left side: "Parameter view/settings", "Target information", "Update firmware",
"Serial port", "Baud rate", "Refresh", "Disconnect device".*

##### 2.3.2. Simple test

CN p. 4.

For a simple test of whether the radar works properly, you can set the maximum detection distance to 0.7 m, the
target disappearance delay time to 10 s, both frequencies to 8 Hz and the response speed to fast, and then test. After
changing the parameters, write the sensor settings. If you want to see whether the write succeeded, you can read the
settings again. (See [D3](#d3-section-232-both-frequencies).)

![Host tool v1.3.0.1: simple-test settings written, "Parameters written successfully"](img/operation_guide/08_host_v1301_simple_test_write.png)

*Figure: HLK-LD2410S_TOOL v1.3.0.1 on COM12 with numbered steps: (1) minimum detection distance 0, (2) maximum
detection distance 0.7, (3) status reporting frequency 8.0 Hz, (4) distance reporting frequency 8.0 Hz, (5) response
speed "Fast", (6) no-one reporting time 10 s, (7) "Write sensor settings", (8) the "Success" dialog "Parameters written
successfully" with "OK", (9) "Read sensor settings". Trigger thresholds are as in 2.3.1 (gates 02, 03, 10 and 11 are
partly hidden by the dialog). Hold thresholds shown:*

| Gate | 00 | 01 | 02 | 03 | 04 | 05 | 06 | 07 | 08 | 09 | 10 | 11 | 12 | 13 | 14 | 15 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Hold threshold | 52 | 49 | 26 | 25 | 25 | 21 | 22 | 24 | 23 | 22 | 21 | 21 | 20 | 21 | 21 | 20 |

Now go to the target information page and watch the status change. When a person is within the 0.7 m detection
range, the status is shown in red.

![Target information page: status "Occupied", distance 0.35 m, estimated average current 0.55208 mA](img/operation_guide/09_host_v1301_target_occupied.png)

*Figure: "Target information" page with a red indicator: "Target status: occupied; Target distance: 0.35 m; Estimated
average operating current (current configuration): 0.55208 mA". Upper chart "Power vs distance gate" (0-100 dB, lines
for energy value, trigger threshold and hold threshold); lower chart "Distance vs time" (0-0.7 m).*

After the person leaves the detection range, the status turns green.

![Target information page: status "Unoccupied", distance 0.00 m, estimated average current 0.07524 mA](img/operation_guide/10_host_v1301_target_unoccupied.png)

*Figure: the same page with a green indicator: "Target status: unoccupied; Target distance: 0.00 m; Estimated average
operating current (current configuration): 0.07524 mA"; the distance-vs-time chart shows the red (occupied) period
between green (unoccupied) periods.*

If the status changes, the module works properly.

### 3. Notes and a collection of common problems

#### 3.1. Matching firmware and host tool

CN p. 5.

The 2410S has old firmware (V1.1.0 and V1.0.1) and new firmware (V1.1.1). They match the old host tool (V1.2.0.15)
and the new host tool (V1.3.0.1). If the matching host tool is not used, reading and writing parameters fails. The
matching is shown in the table below:

| 2410S firmware | 2410S host tool |
| --- | --- |
| V1.1.0 and V1.0.1 | V1.2.0.15 |
| V1.1.1 | V1.3.0.1 |

#### 3.2. Detailed explanation of the old host tool parameters

CN p. 5.

![Old host tool HLK-LD2410S_TOOL v1.2.0.15](img/operation_guide/11_host_v12015_old_parameters.png)

*Figure: screenshot of HLK-LD2410S_TOOL v1.2.0.15 (old host tool) on COM1 at 115200. Values shown:*

| Parameter | Value |
| --- | --- |
| Minimum detection distance (m) | 0 |
| Maximum detection distance (m) | 2.80 |
| Status reporting frequency | 8.0 |
| Distance reporting frequency | 8.0 |
| Response speed | Fast (other option: Normal) |
| No-one reporting time (s) | 10 |

| Gates 00-07 | 00 | 01 | 02 | 03 | 04 | 05 | 06 | 07 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Trigger threshold (10~95 dB) | 48 | 42 | 36 | 34 | 32 | 31 | 31 | 31 |
| Hold threshold (10~95 dB) | 45 | 42 | 36 | 33 | 32 | 28 | 28 | 28 |

| Gates 08-15 | 08 | 09 | 10 | 11 | 12 | 13 | 14 | 15 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Trigger signal-to-noise ratio threshold (5~63 dB) | 11 | 11 | 11 | 11 | 11 | 11 | 11 | 11 |
| Hold signal-to-noise ratio threshold (5~63 dB) | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 |

*The tool also shows the hint "Signal-to-noise ratio: how many times higher than the noise the target must be", and
the buttons "Read sensor settings", "Write sensor settings", "Reset".*

##### 3.2.1. Minimum detection distance and maximum detection distance

CN p. 5.

If, for example, the minimum detection distance is set to 1.4 and the maximum detection distance to 8.4, the yellow
shaded part is the detection area of the module.

![Detection area between the minimum (1.4 m, purple line) and maximum (8.4 m, red line) detection distance](img/operation_guide/12_min_max_detection_distance_diagram.png)

*Figure: sketch of the 2410S radiating a cone; a purple arc is labelled "This boundary line is the module's minimum
detection distance, 1.4 m" and a red arc "This boundary line is the module's farthest detection distance, 8.4 m"; the
area between them is hatched yellow.*

##### 3.2.2. Why is the module's detection range 8 m, yet it can be set to 8.4 m?

CN p. 6.

The distance parameter can only be set in multiples of 0.7. That is, if you need to detect a distance of 6 m, you must
set the maximum detection distance to 6.3. Of course, if you set it directly to 6 m, after the parameter is written it
is saved automatically as the number closest to your setting. That is, if you enter 6, it becomes 6.3 automatically
after the parameter is written.

##### 3.2.3. Why can a target within 1.4 m still be detected when the minimum distance gate is set to 1.4?

CN p. 6.

Setting a minimum distance gate is generally not recommended; keep the default of 0. The reason is that the module's
distance measurement can have errors and cannot completely mask the detection range in front of it. (See
[D4](#d4-section-323-heading-and-answer).)

##### 3.2.4. What is a distance gate?

CN p. 6.

Simply put, it is a segment of distance. There are 15 distance gates in total, one distance gate is 0.7 m, 10.5 m in
total. But the 2410S module really has a detection distance of only 8 m, which means that only the first 12 distance
gates are effective distance gates. (See [D5](#d5-section-324-what-a-distance-gate-is) and
[Errors shared by both editions](#errors-shared-by-both-editions).)

![Distance gate: "One distance gate is 0.7 m; this segment is called one distance gate"](img/operation_guide/13_distance_gate_diagram.png)

*Figure: a horizontal arrow divided by small markers; the first segment is boxed and labelled "One distance gate is
0.7 m; we call this segment one distance gate".*

##### 3.2.5. What is the relationship between distance and threshold?

CN p. 6.

The resolution of one distance gate is 0.7 m, and each distance gate has its own threshold parameter. For example, for
the 8 distance gates 00-07: 00 corresponds to the module itself, that is 0 m; 01 corresponds to 0-0.7 m; 02 to
0.7-1.4 m; and so on; 07 corresponds to 4.2-4.9 m.

![One distance gate: "This is one distance gate. A gate has two thresholds, trigger and hold; the trigger threshold generally detects motion energy, the hold threshold generally detects static energy."](img/operation_guide/14_gate_trigger_hold_diagram.png)

*Figure: sketch of the radar cone with one band (arc segment) hatched green and labelled: "This is one distance gate. A
distance gate has two kinds of thresholds, a trigger threshold and a hold threshold. The trigger threshold generally
detects motion energy; the hold threshold generally detects static energy."*

##### 3.2.6. Trigger threshold and trigger signal-to-noise ratio threshold?? Hold threshold and hold signal-to-noise ratio threshold?? What are they all??

CN p. 7.

The trigger threshold and the trigger signal-to-noise ratio threshold are the same thing; both are thresholds.
Earlier, because distance gates 00-07 and gates 08-15 had different parameter setting ranges, there were two
explanations [uncertain: meant as "two names"] to tell them apart. Later, for easier understanding, the two
explanations were unified as "trigger threshold". The same applies to the hold hold threshold and the hold
signal-to-noise ratio threshold. (See [D6](#d6-section-326-two-names-for-one-threshold).)

##### 3.2.7. What are the status reporting frequency and the distance reporting frequency?

CN p. 7.

Status reporting frequency: how often the sensor reports the occupied/unoccupied state.

Distance reporting frequency: how often the sensor reports the target distance while in the occupied state.

**0.5Hz means one upload every 2 s, and 8Hz means 8 uploads in 1 s.** *(shown in red in the source)*

#### 3.3. Detailed explanation of the new host tool parameters

CN p. 7.

![New host tool HLK-LD2410S_TOOL v1.3.0.1](img/operation_guide/15_host_v1301_new_parameters.png)

*Figure: screenshot of HLK-LD2410S_TOOL v1.3.0.1 (new host tool) on COM1 at 115200. Values shown:*

| Parameter | Value |
| --- | --- |
| Minimum detection distance (m) | 0 |
| Maximum detection distance (m) | 5.6 |
| Status reporting frequency (Hz) | 4.0 |
| Distance reporting frequency (Hz) | 4.0 |
| Response speed | Fast (other option: Normal) |
| No-one reporting time (s) | 40 |

| Gate | 00 | 01 | 02 | 03 | 04 | 05 | 06 | 07 | 08 | 09 | 10 | 11 | 12 | 13 | 14 | 15 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Trigger threshold (10~95 dB) | 48 | 42 | 36 | 34 | 32 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 |
| Hold threshold (10~95 dB) | 45 | 42 | 36 | 33 | 32 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 |

*Buttons: "Read sensor settings", "Write sensor settings", "Generate automatic thresholds", "Save current
configuration", "Reset", "Connect device".*

##### 3.3.1. What are the trigger threshold and the hold threshold?

CN p. 7.

The trigger threshold of the new host tool corresponds to the trigger threshold and the trigger signal-to-noise ratio
threshold of the old host tool. The hold threshold corresponds to the hold threshold and the hold signal-to-noise ratio
threshold of the old host tool. Simply put, a threshold is a limit value: when the energy value is higher than the set
limit, it triggers. The radar works the same way: when the energy value of a detected object is greater than the set
limit, it triggers; otherwise it does not trigger.

In the source, "trigger threshold" and "hold threshold" of the new host tool are printed in red, and the terms of the
old host tool in blue.

##### 3.3.2. What is read/write sensor settings?

CN p. 7.

Writing the sensor means writing parameters, and reading the sensor means reading parameters. After you change the
parameters, you can write the settings, and the parameters you set are written in. When you need to read the
parameters, use "Read sensor settings".

##### 3.3.3. What is generating automatic thresholds for?

CN p. 8.

This is used to exclude interference from the environment. It generally measures the background noise in an
environment where no one is present. It is generally used when, with the default parameters, someone is still detected
while no person is in the detection range. In that case you can use this function.

As an example: the trigger threshold of 01 is 42 and the hold threshold of 01 is 42, but no one is in the environment
and it keeps triggering "occupied". After this function has measured the background noise, the trigger threshold of
01 becomes 43 and the hold threshold of 01 becomes 43. When you test again, the state can change from occupied to
unoccupied, and it does not keep triggering "occupied".

##### 3.3.4. What is the no-one reporting time??

CN p. 8.

Each distance gate has two thresholds, a trigger threshold and a hold threshold. Only when all energy values of all
distance gates are below all thresholds, and this time has passed, does the state change from occupied to unoccupied.
The default minimum is 10 s. Because of a limit of the internal algorithm, it cannot be made smaller at present. (See
[D7](#d7-section-334-heading).)

#### 3.4. How to upgrade the firmware by OTA

CN p. 8.

Select the matching serial port and baud rate. Note: do not click "Connect device" at this point. Next click "Get
firmware information", then select the path of the bin file, and finally click "Burn". (See
[Errors shared by both editions](#errors-shared-by-both-editions).)

![Update firmware page, step 1: "Select the matching serial port and baud rate"](img/operation_guide/16_ota_select_port.png)

*Figure: "Update firmware" page of HLK-LD2410S_TOOL on COM11 at 115200; step (1) "Select the matching serial port and
baud rate" (the "Connect device" button is greyed out). The page shows "Currently running firmware: App0", "Device ID:
0x41503430", the buttons "Get firmware information", "Select bin file path", "Burn", "Clear messages", and the file
path
`E:\HLK documents collection\Radar module documents\2410S\HLK-LD2410S_(1.1.1)(2)\HLK-LD2410S_(1.1.1)\HLK-LD2410S(new_1.1.1)\HLK-LD2410S(new_1.1.1).bin`
(the first two folder names are Chinese in the screenshot; translated here).*

![Step 1: "Click Get firmware information"; step 2: "The device ID is now shown here" - current running firmware App0, device ID 0x41503430](img/operation_guide/17_ota_get_firmware_info.png)

*Figure: step (1) "Click Get firmware information" and step (2) "At this point the message shows the device ID that
was obtained"; the message pane reads "Start getting firmware information / Device ID: 0x41503430".*

![Step 1: select bin file path; step 2: Burn; step 3: progress - bin file size 50944 byte, checksum 0x0048f324, download progress 11.31%](img/operation_guide/18_ota_burn_progress.png)

*Figure (CN p. 9): step (1) "Select bin file path", step (2) "Burn", step (3) progress bar; the message pane reads
"Start getting firmware information / Device ID: 0x41503430 / Downloading..." and below it "bin file size: 50944 byte,
Checksum: 0x0048f324, Download progress: 11.31%".*

![Message log: "Start getting firmware info / Device ID: 0x41503430 / Downloading... / Download successful!"](img/operation_guide/19_ota_download_success.png)

*Figure: the message pane (highlighted) ends with "Download successful!".*

#### 3.5. Collection of common problems

##### 3.5.1. Serial port device fails to open?

CN p. 9.

![Error dialog: "Failed to open serial port device" (COM8, baud rate 256000)](img/operation_guide/20_error_serial_open_failed.png)

*Figure: HLK-LD2410S_TOOL v1.3.0.1 with COM8 and baud rate 256000 selected, showing an "Error" dialog "Failed to open
serial port device" with an "OK" button.*

Solution:

1. Check that the serial port number and the baud rate are selected correctly. The default baud rate is 115200.
2. Check whether the wiring is wrong, and whether TX and RX are swapped.
3. A third-party serial port tool and the host tool cannot be used at the same time. When you open the host tool, close
   the third-party serial port tool.
4. The module wiring may be loose. Unplug the small serial port board and plug it in again, then open the host tool
   again.

##### 3.5.2. Writing/reading parameters fails?

CN p. 10.

![Error dialog "Failed to write parameters" in the HLK-LD2420_TOOL v1.2.0.0 (wrong tool for the 2410S)](img/operation_guide/21_error_write_failed_ld2420_tool.png)

*Figure: the wrong tool, HLK-LD2420_TOOL v1.2.0.0 (connected, "Version: v1.1.1"), showing an "Error" dialog "Failed to
write parameters". This tool has a "Maximum distance gate" field (12), "Target disappearance delay time (s)" (30) and
decimal trigger/hold thresholds per gate (for example trigger 00 = 47.78, hold 00 = 46.02).*

Solution:

The wrong host tool is used. Many users confuse the 2410S host tool with the 2420 host tool. In this case, first
confirm which module you have; there is generally a silkscreen marking on the module that shows it.

##### 3.5.3. How to switch to standard data mode and parse standard data?

CN p. 10.

(1) Send the enable configuration command:

```text
FD FC FB FA 04 00 FF 00 01 00 04 03 02 01
```

(2) Send the command that switches to standard data:

```text
FD FC FB FA 08 00 7A 00 00 00 01 00 00 00 04 03 02 01
```

![SSCOM: switching to standard data mode, followed by standard report frames](img/operation_guide/22_sscom_switch_standard_mode.png)

*Figure: SSCOM serial terminal (COM17, 115200bps,8,1,None,None) with arrows at the "HEX display" and "HEX send" options;
the send box contains the switching command. The command part of the log reads:*

```text
[16:21:22.204]RX←◆6E 02 74 00 62
[16:21:24.230]RX←◆6E 02 74 00 62
[16:21:26.140]TX→◇FD FC FB FA 04 00 FF 00 01 00 04 03 02 01
[16:21:26.145]RX←◆FD FC FB FA 08 00 FF 01 00 00 03 00 80 00 04 03 02 01
[16:21:27.411]TX→◇FD FC FB FA 08 00 7A 00 00 00 01 00 00 00 04 03 02 01
[16:21:27.427]RX←◆FD FC FB FA 04 00 7A 01 00 00 04 03 02 01
```

*It is followed by several long standard data frames starting with `F4 F3 F2 F1 46 00 01 02` and ending with
`F8 F7 F6 F5` (wrapped and partly cut off at the right edge of the screenshot, not transcribed).*

The heading mentions parsing, but parsing is in 3.5.4 (see
[Errors shared by both editions](#errors-shared-by-both-editions)).

##### 3.5.4. How to parse standard data?

CN p. 11.

![Threshold parameter description (Chinese text as an image)](img/operation_guide/23_threshold_conversion_formula.png)

*Figure: a text block in Chinese (an image in the PDF), translated:*

**Threshold parameter description:** let N be the parameter set in the host tool and M the parameter set over the
serial port. The conversion between the host tool and serial port parameters is `N = (10 * log10 M)`,
`M = 10^(N/10)`. For example, if the serial port sets the threshold of distance gate 0 to 65536, the host tool shows
`(10 * log10 65536)`, approximately 48.16. For example, if the host tool parameter is set to 70, the serial port
parameter is `10^(70/10)`, approximately 10000000. Converted to hexadecimal for the command, with the low byte first,
this is `0x80969800`.

> Note (converter): 10000000 is 0x00989680; "0x80969800" is the little-endian byte order `80 96 98 00` written as one
> hex number. The heading "Threshold parameter description" and the example sentences are in red in the image.

```text
[10:40:07.176]RX←◆F4 F3 F2 F1 46 00 01 02 69 00 46 00 BC 1B 00 00 66 3B 00 00 0E 0D 00 00 F4 01 00 00 9C 01 00 00 64 00 00 00 64 00 00 00 DF 00 00 00 3C 01 00 00 5C 03 00 00 9C 01 00 00 D8 02 00 00 90 01 00 00 3C 01 00 00 58 02 00 00 84 03 00 00 F8 F7 F6 F5
```

| Field | Bytes |
| --- | --- |
| Frame header | `F4 F3 F2 F1` |
| Data length in the frame | `46 00` |
| Data type | `01` |
| Target status | `02` |
| Target distance | `69 00` |
| Reserved | `46 00` |
| Energy value of each distance gate | see the table below |
| Frame tail | `F8 F7 F6 F5` |

Energy value of gate 0: `BC 1B 00 00`. The calculation is as follows:

![Calculator (programmer mode): HEX 1BBC = DEC 7,100](img/operation_guide/24_calc_hex_to_dec.png)

![Calculator (scientific mode): log(7100) x 10 = 38.512583487190752860928294350354](img/operation_guide/25_calc_log10.png)

*Figure: two Windows calculator screenshots: "Programmer" mode with HEX 1BBC = DEC 7,100 (highlighted), and
"Scientific" mode showing log(7100) x 10 = 38.5125834871907528609282943503540.*

| Gate | Energy value bytes |
| --- | --- |
| 0 | `BC 1B 00 00` |
| 1 | `66 3B 00 00` |
| 2 | `0E 0D 00 00` |
| 3 | `F4 01 00 00` |
| 4 | `9C 01 00 00` |
| 5 | `64 00 00 00` |
| 6 | `64 00 00 00` |
| 7 | `DF 00 00 00` |
| 8 | `3C 01 00 00` |
| 9 | `5C 03 00 00` |
| 10 | `9C 01 00 00` |
| 11 | `D8 02 00 00` |
| 12 | `90 01 00 00` |
| 13 | `3C 01 00 00` |
| 14 | `58 02 00 00` |
| 15 | `84 03 00 00` |

The source prints each line as "Energy value of gate N: ...", two gates per line from gate 1 on.

### 4. Debugging parameters

#### 4.1. Adjust parameters with automatically generated thresholds

##### 4.1.1. Generate thresholds automatically with the host tool

CN p. 12.

Keep the detection range free of people and start generating the automatic thresholds. The threshold generation
parameters are not changed by default; after 120 s the parameters are generated and changed automatically [uncertain].
(See [D8](#d8-section-411-what-happens-after-120-s).)

![Host tool v1.3.0.1: "Generate automatic thresholds" (1) and the threshold generation dialog (2)](img/operation_guide/26_host_v1301_auto_threshold.png)

*Figure: HLK-LD2410S_TOOL v1.3.0.1 on COM8 ("Version: v1.1.1, SN:12345678"); step (1) click "Generate automatic
thresholds"; a "Threshold generation" dialog shows "Trigger threshold generation factor (dB): 2", "Hold threshold
generation factor (dB): 1", "Scan time (s): 120", the red warning "Keep the detection area unoccupied while thresholds
are generated!", "Generation progress: 1%" and step (2) a "Stop" button. Background settings: min 0, max 0.7,
8.0 Hz / 8.0 Hz, Fast, 10 s.*

##### 4.1.2. Generate thresholds automatically with serial port commands

CN p. 12.

Send the three commands below in order. Note: after sending enable configuration, the next command must be sent within
3 s, otherwise it has no effect.

```text
FD FC FB FA 04 00 FF 00 01 00 04 03 02 01                (enable configuration command)
FD FC FB FA 08 00 09 00 02 00 01 00 78 00 04 03 02 01    (generate automatic thresholds command)
FD FC FB FA 02 00 FE 00 04 03 02 01                      (close enable configuration command)
```

![SSCOM: automatic threshold commands and progress frames](img/operation_guide/27_sscom_auto_threshold_commands.png)

*Figure: SSCOM serial terminal (COM8, 115200bps,8,1,None,None) with the command exchange highlighted, followed by
progress frames labelled in red "Automatic threshold generation progress". The screenshot is the same as in the English
edition; its full log is transcribed in the English conversion, section
[4.1.2](hlk-ld2410s-operation-guide-v1.0.md#412-automatically-generate-thresholds-using-serial-port-commands). The
command part reads:*

```text
[16:13:37.153]RX←◆6E 00 00 00 62
[16:13:38.170]RX←◆6E 00 00 00 62
[16:13:38.959]TX→◇FD FC FB FA 04 00 FF 00 01 00 04 03 02 01
[16:13:38.965]RX←◆FD FC FB FA 08 00 FF 01 00 00 03 00 80 00 04 03 02 01
[16:13:39.993]TX→◇FD FC FB FA 08 00 09 00 02 00 01 00 78 00 04 03 02 01
[16:13:40.007]RX←◆FD FC FB FA 04 00 09 01 00 00 04 03 02 01
[16:13:42.807]TX→◇FD FC FB FA 02 00 FE 00 04 03 02 01
[16:13:42.823]RX←◆FD FC FB FA 04 00 FE 01 00 00 04 03 02 01
[16:13:42.938]RX←◆F4 F3 F2 F1 03 00 03 00 00 F8 F7 F6 F5
```

*The progress frames `F4 F3 F2 F1 03 00 03 xx 00 F8 F7 F6 F5` repeat about every 0.26 s, with `xx` counting from `00`
to `07` up to 16:13:51.767.*

#### 4.2. Fine-tuning parameters

CN p. 13.

The fine-tuning here is done on top of the automatically generated thresholds. Based on the understanding of the
trigger threshold and the hold threshold above, adjust the values of the trigger threshold and the hold threshold
accordingly.

1. When it triggers falsely easily, raise the trigger threshold value.
2. When it is hard to trigger, lower the trigger threshold value.
3. When it cannot hold [the occupied state], you can lengthen the no-one reporting time as needed and lower the hold
   threshold value.
4. When it keeps holding "occupied" all the time, you can raise the hold threshold value as needed.

(See [D9](#d9-section-42-items-3-and-4).)

## Differences from the English edition

### Summary

The two editions are the same document. They have the same chapters and sections (1, 2.1 to 2.3.2, 3.1 to 3.5.4, 4.1.1
to 4.2), the same steps, commands, values, tables and examples, and the **same 27 figures**: every embedded image in the
Chinese PDF is byte-for-byte identical to one in the English PDF (compared by MD5 of the extracted JPEG data). The
screenshots in both editions therefore show the same tool versions (HLK-LD2410S_TOOL v1.2.0.15 and v1.3.0.1,
HLK-LD2420_TOOL v1.2.0.0, SSCOM V5.13.1) and the same values. No command, value, default or step exists in only one
edition.

Neither edition prints a version or a date. The Chinese PDF was created 2024-08-20, the English PDF 2026-04-24 (PDF
metadata).

The differences are layout ([D1](#d1-document-layout)) and places where the English translation changes or loses the
meaning of the Chinese text. The ones that matter for using the sensor are:

- 2.3.2: the Chinese says to set **both** reporting frequencies to 8 Hz ([D3](#d3-section-232-both-frequencies));
- 3.2.3: the question is why targets **inside** 1.4 m are still detected when the minimum gate is set to 1.4; the
  answer is that the minimum distance setting cannot fully mask the near range
  ([D4](#d4-section-323-heading-and-answer));
- 4.1.1: the generation parameters can stay at their defaults, and after 120 s the generated thresholds are applied
  automatically ([D8](#d8-section-411-what-happens-after-120-s));
- 4.2: items 3 and 4 are about the sensor **dropping** presence while someone is there, and **staying** occupied after
  everyone has left ([D9](#d9-section-42-items-3-and-4)).

### Section and page map

| Section | CN page | EN page |
| --- | --- | --- |
| Title / cover | PDF p. 1 (title above the table of contents) | PDF p. 1 (separate cover) |
| Table of contents | PDF p. 1-2 | PDF p. 2-3 |
| 1 Wiring, 2.1 | 1 | 1 |
| 2.2, 2.2.1 | 2 | 2 |
| 2.2.2, 2.3, 2.3.1 | 3 | 3 |
| 2.3.2 | 4 | 4 |
| 3, 3.1, 3.2, 3.2.1 | 5 | 5 |
| 3.2.2, 3.2.3, 3.2.4 | 6 | 6 |
| 3.2.5 | 6 | 7 |
| 3.2.6, 3.2.7, 3.3 | 7 | 7 |
| 3.3.1, 3.3.2 | 7 | 8 |
| 3.3.3 | 8 | 8-9 |
| 3.3.4, 3.4 | 8 | 9 |
| 3.5, 3.5.1 | 9 | 10 |
| 3.5.2, 3.5.3 | 10 | 11 |
| 3.5.4 | 11 | 12 |
| 4, 4.1, 4.1.1, 4.1.2 | 12 | 13 |
| 4.2 | 13 | 14 |

### Differences

#### D1. Document layout

| Item | Chinese edition | English edition |
| --- | --- | --- |
| Cover | None; the title "HLK-LD2410S usage tutorial" [translated] is printed at the top of the table of contents page | Separate cover page with the Hi-Link logo, "Shenzhen Hi-Link Electronic Co., Ltd." and "HLK-LD2410S Operation Guide" |
| Chapter numbering | Chinese numerals for one to four: "1. Wiring tutorial", "2. Test whether the module works properly", "3. Notes and a collection of common problems", "4. Debugging parameters" [translated] | "1." to "4." in the body, "I." to "IV." in the table of contents |
| Page numbers | 1 to 13 | 1 to 14 (section 3.3.3 is split over two pages) |
| Section 2.2.1 number | "2.2.1." | "2..2.1" (double dot) |
| Section 3.3.1 | The terms "trigger threshold" and "hold threshold" of the new tool are printed in red, and the old tool's terms in blue | No colour highlighting |

#### D2. Table of contents titles

CN PDF p. 1-2 / EN PDF p. 2-3. The Chinese table of contents uses the same titles as the Chinese body. The English table
of contents differs from the English body in these places (the English conversion already notes some of them):

| Section | Chinese edition (translated) | English table of contents |
| --- | --- | --- |
| 3 | Notes and a collection of common problems | "Notes and Common Issues (" (stray bracket) |
| 3.2.2 | Why is the module's detection range 8 m, yet it can be set to 8.4 m? | "... be set to 8.4 meters when it is set to 8 meters?" ("set to" is not in the Chinese) |
| 3.4 | How to upgrade the firmware by OTA | "How to upgrade firmware" ("OTA" dropped; the body heading keeps it) |
| 4.1.2 | Generate thresholds automatically with serial port commands | "Automatically generate threshold" ("with serial port commands" dropped; the body heading keeps it) |

#### D3. Section 2.3.2: both frequencies

CN p. 4 / EN p. 4, section [2.3.2](#232-simple-test).

- Chinese edition (translated): "For a simple test of whether the radar works, you can set the maximum detection
  distance to 0.7 m, the target disappearance delay time to 10 s, **both frequencies** to 8 Hz and the response speed
  to fast, and then test."
- English edition: "... the frequency to 8 Hz ..."

The Chinese wording means "the frequencies, all of them": the status reporting frequency and the distance reporting
frequency. The screenshot (identical in both editions) shows both set to 8.0 Hz.

#### D4. Section 3.2.3: heading and answer

CN p. 6 / EN p. 6, section
[3.2.3](#323-why-can-a-target-within-14-m-still-be-detected-when-the-minimum-distance-gate-is-set-to-14).

Heading:

- Chinese edition (translated): "Why can a target within 1.4 m still be detected when the minimum distance gate is set
  to 1.4?"
- English edition body heading: "Why is the minimum distance threshold set to 1.4 meters? Can a distance of 1.4 meters
  still be detected?" (the English table of contents has a correct version, see the English conversion)

Answer:

- Chinese edition (translated): "Setting a minimum distance gate is generally not recommended; keep the default of 0,
  because the module's distance measurement can have errors and **cannot completely mask the near detection range**
  (the range in front of the minimum distance)."
- English edition: "... and cannot completely block the detection distance of the preceding components."

The Chinese phrase means the detection range in front (closer than the minimum distance); there are no "components" in
the Chinese.

#### D5. Section 3.2.4: what a distance gate is

CN p. 6 / EN p. 6, section [3.2.4](#324-what-is-a-distance-gate).

- Chinese edition (translated): "Simply put, a distance gate is **a segment of distance**. There are 15 distance gates
  in total, each 0.7 m, 10.5 m in total."
- English edition: "Simply put, it's a distance with a total of 15 distance gates."

The English sentence reads as if one distance contains 15 gates. The numbers (15 gates, 0.7 m, 10.5 m, 8 m, first 12
gates effective) are the same in both editions.

#### D6. Section 3.2.6: two names for one threshold

CN p. 7 / EN p. 7, section
[3.2.6](#326-trigger-threshold-and-trigger-signal-to-noise-ratio-threshold-hold-threshold-and-hold-signal-to-noise-ratio-threshold-what-are-they-all).

- Chinese edition (translated): "The trigger threshold and the trigger signal-to-noise ratio threshold are the same
  thing; both are thresholds. Earlier, because distance gates 00-07 and gates 08-15 had different setting ranges, two
  names [uncertain: the Chinese word literally means "explanations"] were used to tell them apart; **later**, for
  easier understanding, the two were unified as "trigger threshold". The same applies to the hold threshold and the
  hold signal-to-noise ratio threshold."
- English edition: "... Initially, there were two interpretations because the parameter setting ranges for distance
  gates 00-07 and 08-15 were different. To distinguish them, these two interpretations have now been unified as the
  trigger threshold for easier understanding. The hold-hold threshold and ..."

The English joins "to distinguish them" to the unification, which says the opposite of the Chinese: the two names
existed to distinguish the gate groups, and were later merged. The Chinese also prints "hold hold threshold", with the
word duplicated.

#### D7. Section 3.3.4: heading

CN p. 8 / EN p. 9, section [3.3.4](#334-what-is-the-no-one-reporting-time).

- Chinese edition (translated): "What is the no-one reporting time?" (the "no-one reporting time" field of the host
  tool, the time after which the sensor reports that no one is present)
- English edition: "What is the time period when no one reports it?"

The body text is translated correctly in the English edition.

#### D8. Section 4.1.1: what happens after 120 s

CN p. 12 / EN p. 13, section [4.1.1](#411-generate-thresholds-automatically-with-the-host-tool).

- Chinese edition (translated) [uncertain in detail]: "Keep the detection range free of people and start generating
  the automatic thresholds. The threshold generation parameters are left at their defaults (not changed); after 120 s
  the parameters are generated and are changed automatically."
- English edition: "The parameters for generating the threshold will not be modified by default, but will be
  automatically modified after 120 seconds."

The Chinese reads as two separate statements: (1) the user does not need to change the generation parameters (trigger
factor 2 dB, hold factor 1 dB, scan time 120 s, see the dialog in the screenshot); (2) when the 120 s scan ends, the
thresholds are generated and written automatically. The English joins them into one sentence that suggests the
generation parameters themselves change after 120 s.

#### D9. Section 4.2: items 3 and 4

CN p. 13 / EN p. 14, section [4.2](#42-fine-tuning-parameters).

| Item | Chinese edition (translated) | English edition |
| --- | --- | --- |
| (1) | When it triggers falsely easily, raise the trigger threshold. | "Increase the trigger threshold value if accidental activation is likely." (same meaning) |
| (2) | When it is hard to trigger, lower the trigger threshold. | same meaning |
| (3) | When it **cannot hold the presence state** (drops to no-one while a person is still there), lengthen the no-one reporting time and lower the hold threshold as needed. | "If the situation cannot be maintained, the time for no one to report can be appropriately extended and the value of the maintenance threshold can be lowered." |
| (4) | When it **keeps reporting someone present** all the time (does not return to no-one), raise the hold threshold as needed. | "When there are always people present, the value of the holding threshold can be appropriately increased." |

In (3) and (4) the English edition loses the condition: (3) is about presence being lost too early, (4) is about the
sensor staying in the occupied state, not about people really being present. "Maintenance threshold" and "holding
threshold" are both the same Chinese term, "hold threshold".

#### D10. Minor differences

None of these change the meaning.

| Place | Chinese edition | English edition |
| --- | --- | --- |
| CN p. 2 / EN p. 2, 2.2.1 log lines | "[16:36:10.082]RX←◆..." (a Chinese "received" marker, shown here as RX [translated]) | "[16:36:10.082] Received ←◆..." and "[16:37:22.270] Receive ←◆..." |
| CN p. 5 / EN p. 5, 3.1 table | "V1.1.0 and V1.0.1" [translated] | "Versions 1.1.0 and 1.0.1" |
| CN p. 5 / EN p. 5, 3.2 heading | "Detailed explanation of the old host tool parameters" [translated] | body: "Detailed Explanation of Old Version Host Computer Parameters"; table of contents: "... Older Host Computer Parameters" |
| CN p. 7 / EN p. 7, 3.3 heading | "Detailed explanation of the new host tool parameters" [translated] | body: "New version of host computer parameter details"; table of contents: "Detailed Explanation of New Host Computer Parameters" |
| CN p. 11 / EN p. 12, 3.5.4 gate list | "Energy value of gate 9", "Energy value of gate 10" [translated], same wording as the other gates | "Energy value of door #9", "door #10" |
| CN p. 12 / EN p. 13, 4.1.2 | "(close-the-enable-configuration command)" [translated], that is, end configuration | "(Disable enable configuration instructions)" |

### Errors shared by both editions

These are printed the same way in the Chinese edition, so the Chinese edition does not resolve them. Each is described
by a "Note (converter)" in the English conversion.

| Section (CN page / EN page) | Shared error |
| --- | --- |
| 2.2.1 (2 / 2) | The second example frame is `6E 00 00 00 62`, but the breakdown says "target distance: 23 00 (35cm)" [translated]. |
| 3.2.4 (6 / 6) | "15 distance gates in total" [translated], while the tool and the standard frame use 16 gates (00-15). |
| 3.4 (8 / 9) | Heading says "OTA", but the procedure is a serial upgrade with the host tool. |
| 3.5.3 (10 / 11) | Heading "How to switch to standard data mode and parse standard data?" [translated], but the section only switches; parsing is in 3.5.4. |

### Figures

All 27 figures of the Chinese edition are identical (same JPEG data) to figures of the English edition, which the
English conversion already has in `img/operation_guide/`. No figure exists only in the Chinese edition, so none was
extracted; the [Translation](#translation) part uses the English edition's files. The only image in the English PDF that
the Chinese PDF lacks is the Hi-Link logo on the English cover.
