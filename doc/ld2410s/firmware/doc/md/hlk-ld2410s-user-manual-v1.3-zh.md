# HLK-LD2410S Low-Power Human Presence Sensing Module - User manual (V1.3, Chinese edition)

| | |
| --- | --- |
| Title (as printed) | "HLK-LD2410S low-power human presence sensing module user manual" |
| Vendor | Shenzhen Hi-Link Electronic Co., Ltd. |
| Version (as printed) | V1.3 |
| Revised date (as printed) | 2023-11-29 |
| Copyright (as printed) | "Copyright @ Shenzhen Hi-Link Electronic Co., Ltd." |
| Source file name | `HLK-LD2410S历史版本资料/HLK-LD2410S-用户手册-V1.3.pdf` ("HLK-LD2410S historical version material/HLK-LD2410S user manual V1.3"; 27 PDF pages: cover, 2 pages of table of contents, 23 numbered pages and the "Important statement" page, printed as page 24) inside the archive `HLK-LD2410S历史版本资料.zip` ("HLK-LD2410S historical version material"); stored as [HLK-LD2410S_User_manual-zh-V1.3.pdf](../raw/HLK-LD2410S_User_manual-zh-V1.3.pdf) |
| Downloaded | 2026-11-29 from <https://h.hlktech.com/download/HLK-LD2410S-24G/2/> |
| Archive sha256 | `82cb83756d2b46e08a3ccad831fad016bb2769ec4a709e6bf8b628e9402cc60b` (`HLK-LD2410S_historical_versions.zip`, listed in [SHA256SUMS-hlktech.com-2026-11-29](../../hlk-tools/SHA256SUMS-hlktech.com-2026-11-29)) |
| File sha256 | `6d94485165a54a8307e9de95e365ea0e18c1c55ef7930740449529d3793e11da` |
| Content of this file | Full English translation of the PDF ([part 1](#part-1-translation)), followed by every content difference against the English edition and the Chinese V1.04 ([part 2](#part-2-differences-from-the-english-edition-and-v104)) |

This file has two parts:

- [Part 1](#part-1-translation) is a **full translation** of the Chinese V1.3 manual, in the order of the PDF, with its
  section numbers, tables, protocol frames (bytes exactly as printed, vendor mistakes included), version history and
  important statement.
- [Part 2](#part-2-differences-from-the-english-edition-and-v104) records what edition and firmware the Chinese V1.3
  manual describes, and every content difference against:
  - the English user manual (file named V1.3, printed V1.2, 2023-10-31), converted in
    [hlk-ld2410s-user-manual-v1.3.md](hlk-ld2410s-user-manual-v1.3.md), called **EN** below;
  - the Chinese user manual V1.04 (2024-8-23), converted in
    [hlk-ld2410s-user-manual-v1.04-zh.md](hlk-ld2410s-user-manual-v1.04-zh.md), called **V1.04** below.

The whole body of this file is the converter's English translation of the Chinese text [translated]; this is stated
once here and not repeated on each line. Page headers and footers ("Shenzhen Hi-Link Electronic Co., Ltd.",
"HLK-LD2410S", "User manual", "Page N of 23") were removed. Each figure is shown as an image, followed by a short italic
description with the Chinese text in the image translated. Lines starting with "> Note (converter):" were added by the
converter and are not part of the vendor document; where the text differs from EN or V1.04, such a note links to the
matching section of part 2 instead of repeating the comparison. Terminology follows the V1.04 conversion (host
computer, host tool, distance gate, trigger threshold, hold threshold, SNR, no-one reporting time). Uncertain
translations are marked [uncertain].

## Table of contents

- [Part 1. Translation](#part-1-translation)
  - [Contents (vendor table of contents, as printed)](#contents-vendor-table-of-contents-as-printed)
  - [1. HLK-LD2410S overview](#1-hlk-ld2410s-overview)
  - [2. System description](#2-system-description)
    - [Power consumption of each parameter setting](#power-consumption-of-each-parameter-setting)
  - [3. Hardware description](#3-hardware-description)
    - [3.1. Hardware LD2410S](#31-hardware-ld2410s)
  - [4. Software description](#4-software-description)
    - [4.1. Firmware configuration](#41-firmware-configuration)
    - [4.2. Host tool description](#42-host-tool-description)
    - [4.3. View/set parameters](#43-viewset-parameters)
    - [4.4. Target information](#44-target-information)
    - [4.5. Update firmware](#45-update-firmware)
  - [5. Communication protocol](#5-communication-protocol)
    - [5.2. Format of reported data](#52-format-of-reported-data)
    - [5.3. Send commands and ACK](#53-send-commands-and-ack)
      - [5.3.1. Read firmware version command](#531-read-firmware-version-command)
      - [5.3.2. Enable configuration command](#532-enable-configuration-command)
      - [5.3.3. End configuration command](#533-end-configuration-command)
      - [5.3.4. Write serial number command](#534-write-serial-number-command)
      - [5.3.5. Read serial number command](#535-read-serial-number-command)
      - [5.3.6. Write general parameters command](#536-write-general-parameters-command)
      - [5.3.7. Read general parameters command](#537-read-general-parameters-command)
      - [5.3.8. Write threshold parameters command](#538-write-threshold-parameters-command)
      - [5.3.9. Read threshold parameters command](#539-read-threshold-parameters-command)
      - [5.3.10. Write SNR parameters command](#5310-write-snr-parameters-command)
      - [5.3.11. Read SNR parameters command](#5311-read-snr-parameters-command)
  - [6. Installation and detection range](#6-installation-and-detection-range)
  - [7. Mechanical dimensions](#7-mechanical-dimensions)
  - [8. Installation instructions](#8-installation-instructions)
  - [9. Precautions](#9-precautions)
  - [10. Version history](#10-version-history)
  - [Important statement](#important-statement)
- [Part 2. Differences from the English edition and V1.04](#part-2-differences-from-the-english-edition-and-v104)
  - [1. What this edition describes](#1-what-this-edition-describes)
  - [2. Structure compared](#2-structure-compared)
  - [3. Differences by section](#3-differences-by-section)
    - [3.1. Cover, table of contents, page footers](#31-cover-table-of-contents-page-footers)
    - [3.2. Section 1 (overview)](#32-section-1-overview)
    - [3.3. Section 2 (system description, power consumption)](#33-section-2-system-description-power-consumption)
    - [3.4. Section 3 (hardware)](#34-section-3-hardware)
    - [3.5. Section 4 (software, host tool)](#35-section-4-software-host-tool)
    - [3.6. Section 5 (communication protocol)](#36-section-5-communication-protocol)
    - [3.7. Sections 6-9 (installation, dimensions, precautions)](#37-sections-6-9-installation-dimensions-precautions)
    - [3.8. Section 10 (version history)](#38-section-10-version-history)
    - [3.9. Important statement and contact page](#39-important-statement-and-contact-page)
  - [4. Figures compared](#4-figures-compared)
  - [5. Summary](#5-summary)

## Part 1. Translation

![Cover photo of the HLK-LD2410S module](img/user_manual_v1.3_zh/cover_product_photo.png)

*Cover: Hi-Link logo, company name "Shenzhen Hi-Link Electronic Co., Ltd.", title "HLK-LD2410S low-power human
presence sensing module user manual", and a photo of the module (blue PCB with two gold patch antennas, the radar chip
in the middle, the print "HLK-LD2410S" and a 5-pin header labelled 3V3, GND, OT1, RX, OT2). Bottom line: "Version: V1.3
Revised date: 2023-11-29 Copyright @ Shenzhen Hi-Link Electronic Co., Ltd." The logo image is not reproduced here.*

### Contents (vendor table of contents, as printed)

```text
1. HLK-LD2410S overview ...................................... 1
2. System description ........................................ 2
3. Hardware description ...................................... 4
   3.1. Hardware LD2410S ..................................... 4
4. Software description ...................................... 5
   4.1. Firmware configuration ............................... 5
   4.2. Host tool description ................................ 6
   4.3. View/set parameters .................................. 7
   4.4. Target information ................................... 8
   4.5. Update firmware ...................................... 10
5. Communication protocol .................................... 11
   5.2. Format of reported data .............................. 11
   5.3. Send commands and ACK ................................ 11
        5.3.1. Read firmware version command ................. 11
        5.3.2. Enable configuration command .................. 12
        5.3.3. End configuration command ..................... 12
        5.3.4. Write serial number command ................... 12
        5.3.5. Read serial number command .................... 13
        5.3.6. Write general parameters command .............. 13
        5.3.7. Read general parameters command ............... 14
        5.3.8. Write threshold parameters command ............ 14
        5.3.9. Read threshold parameters command ............. 15
        5.3.10. Write SNR parameters command ................. 16
        5.3.11. Read SNR parameters command .................. 17
6. Installation and detection range .......................... 19
7. Mechanical dimensions ..................................... 20
8. Installation instructions ................................. 21
9. Precautions ............................................... 22
10. Version history .......................................... 23
Important statement .......................................... 24
```

> Note (converter): there is no entry 5.1, and the body has no 5.1 heading either; see
> [part 2, section 3.1](#31-cover-table-of-contents-page-footers) and
> [section 3.6](#36-section-5-communication-protocol).

### 1. HLK-LD2410S overview

HLK-LD2410S is a battery-powered, ultra-low-power human presence millimeter wave sensor of Hi-Link's LD2410S series. It
consists of the extremely simplified 24 GHz millimeter wave sensor hardware LD2410S and a low-power human presence
sensing intelligent algorithm firmware.

The hardware LD2410S carries an AIoT millimeter wave sensor, a high-performance 24 GHz one-transmit one-receive antenna
and peripheral circuits. The low-power intelligent human sensing algorithm uses millimeter wave sensor distance
measurement technology and the advanced proprietary radar signal processing and low-power control technology of the
ICL1112 chip to accurately sense moving, micro-moving and standing human bodies. The low-power human presence sensing
algorithm firmware is mainly used in indoor scenes. In low-power mode it senses whether there is a moving or
micro-moving human body in the area and refreshes the detection result in real time.

The farthest sensing distance of HLK-LD2410S for a moving human body is 8 m, the trigger and hold thresholds of
different intervals, the human presence state and target distance reporting frequencies, and the no-one reporting
time. HLK-LD2410S supports GPIO and UART interfaces, is plug and play, and can be flexibly used in different smart
scenarios and end products.

> Note (converter): the sentence above is incomplete in the original (the list "the trigger and hold thresholds ...
> the no-one reporting time" has no verb). The moving-target distance is 8 m here but 10 m in the feature list below;
> see [part 2, section 3.2](#32-section-1-overview).

The main features of HLK-LD2410S are:

- Carries a single-chip smart millimeter wave sensor SoC and intelligent algorithm firmware
- Ultra-small sensor size: 20 mm × 20 mm
- Loads a default sensing configuration, plug and play
- 24 GHz ISM band, can pass FCC, CE and SRRC (China radio regulatory committee) spectrum regulation certification
- 3.3 V power supply, supports a wide voltage range of 3.0 V ~ 3.6 V
- Average working current 0.1 mA @ 1 Hz reporting frequency
- Detection targets are moving, micro-moving and stationary human bodies
- Reports detection results in real time
- Provides a visual tool that supports configuring the detection distance interval and the target disappearance delay
  time
- Supports dividing the sensing range, fully shielding any interference outside the interval
- Close-range sensing from 0.2 m, no detection blind zone
- Farthest sensing distance for a moving human body is 10 m
- Large detection angle, horizontal coverage angle ±60° when wall mounted
- Supports wall mounting
- Supports IAP online upgrade

The HLK-LD2410S battery-powered ultra-low-power human presence millimeter wave sensor can detect and identify moving,
micro-moving and stationary human bodies, and is widely used in all kinds of AIoT scenarios, covering the following
types:

- **Smart home**

  Senses the presence and distance of moving objects such as human bodies and reports the detection result, so that
  the main control module can intelligently control the operation of household appliances.

- **Smart business**

  Recognizes a human body approaching or moving away within a set distance interval; lights up the screen in time and
  keeps the device lit while a human is present.

- **Smart security**

  Smart door locks, sensing access control, building intercoms, electronic door viewers, etc.

- **Smart lighting**

  Recognizes and senses human bodies with accurate position detection; can be used for lighting equipment in public
  places (sensor lights, bulb lights, etc.).

> Note (converter): in the PDF the feature list and the four application areas are printed in two columns.

### 2. System description

HLK-LD2410S is a battery-powered, ultra-low-power human presence millimeter wave sensor developed on Hi-Link's
millimeter wave sensor chip. The sensor uses FMCW (frequency-modulated continuous wave), combined with radar signal
processing and a built-in intelligent low-power human sensing algorithm, to detect human targets in a set space and
update the detection result in real time. With this millimeter wave sensor reference solution, users can quickly
develop their own accurate low-power human sensing products.

The hardware LD2410S mainly consists of a fully integrated smart millimeter wave sensor SoC, a 24 GHz one-transmit
one-receive antenna and a main control MCU. The software part pairs the low-power human presence sensing algorithm
firmware released by Hi-Link with a visual configuration tool, giving a human sensing function with flexibly
configurable sensing distance, trigger and hold thresholds, no-one reporting time and data refresh rate.

The HLK-LD2410S specifications are shown in Table 2-1.

**Table 2-1 HLK-LD2410S specifications**

| Parameter | Min | Typical | Max | Unit | Remark |
| --- | --- | --- | --- | --- | --- |
| ***HLK-LD2410S hardware specifications*** | | | | | |
| Supported frequency band | 24 | - | 24.25 | GHz | Complies with FCC, CE and SRRC certification standards |
| Maximum supported sweep bandwidth | - | 0.25 | - | GHz | - |
| Maximum equivalent isotropic radiated power | - | 10 | - | dBm | - |
| Supply voltage | 3.0 | 3.3 | 3.6 | V | - |
| Size | - | 20 × 20 | - | mm² | - |
| Ambient temperature | -40 | - | 85 | °C | - |
| ***HLK-LD2410S system performance*** | | | | | |
| Distance detection range (wall mounted, mounting height 1.5 m) | - | 10 | - | m | Moving human target detection |
| Distance detection range (wall mounted, mounting height 1.5 m) | - | 4 | - | m | Stationary human target detection |
| Average working current | 0.04 | 0.12 | 0.6 | mA | Office scene |
| Data refresh period | 1 | 40 | 60 | s | Configurable |

> Note (converter): in the PDF, "Distance detection range (wall mounted, mounting height 1.5 m)" is one merged cell
> spanning the two rows. "Data refresh period" is printed with one character missing; see
> [part 2, section 3.3](#33-section-2-system-description-power-consumption).

#### Power consumption of each parameter setting

![Medium refresh rate power consumption: average 349 uA](img/user_manual/power_medium_refresh_rate.png)

*Medium refresh rate power consumption: average 349 uA*

![Highest refresh rate power consumption: average 446 uA](img/user_manual/power_max_refresh_rate.png)

*Highest refresh rate power consumption: average 446 uA*

![Lowest refresh rate power consumption: average 45 uA](img/user_manual/power_min_refresh_rate.png)

*Lowest refresh rate power consumption: average 45 uA*

*Figure: three screenshots of the HLK-LD2410S_TOOL (v1.2.0.14) "Parameter view/settings" page, each next to a
power-meter panel. In all three the tool shows serial port COM59, baud rate 921600, "Version: v0.9.3", "SN:12345678",
minimum detection distance 0 m, maximum detection distance 0.7 m, no-one reporting time 1 s, trigger threshold
(10~95dB) for gates 00-07: 48, 42, 36, 34, 32, 31, 31, 31; trigger SNR threshold (5~63dB) for gates 08-15: all 11;
hold threshold (10~95dB) for gates 00-07: 45, 42, 36, 33, 32, 28, 28, 28; hold SNR threshold (5~63dB) for gates 08-15:
all 10. Footnote in the tool: "SNR: the factor by which the target must be higher than the noise". Buttons: "Read
sensor settings", "Write sensor settings", "Reset". Power-meter panel: "Current display: instantaneous value", Voltage,
Current, Power, Average voltage, Average current, Average power, Total energy used, Total sampling time, Maximum
current. The values read from the screenshots are in the table below.*

| Screenshot (caption as printed) | Status reporting frequency (Hz) | Distance reporting frequency (Hz) | Response speed | Average voltage | Average current | Average power | Total energy used | Total sampling time | Maximum current |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Medium refresh rate power consumption: average 349 uA | 4.0 | 4.0 | Fast | 3.3370 V | 349.7082 µA | 1.1592 mW | 20.94 µWh | 00:01:05 | 118.4823 mA |
| Highest refresh rate power consumption: average 446 uA | 8.0 | 8.0 | Fast | 3.3368 V | 446.3414 µA | 1.4796 mW | 14.50 µWh | 00:00:35 | 118.4823 mA |
| Lowest refresh rate power consumption: average 45 uA | 0.5 | 0.5 | Normal | 3.3374 V | 45.0036 µA | 149.4242 µW | 1.92 µWh | 00:00:46 | 113.5964 mA |

> Note (converter): the table above was read from the screenshots (values as in the EN conversion); it is not a table
> in the PDF. The section title has no table or figure number. See [part 2, section 3.3](#33-section-2-system-description-power-consumption).

### 3. Hardware description

#### 3.1. Hardware LD2410S

Figure 3-1 shows photos of the front and back of the hardware LD2410S. The hardware LD2410S has 5 reserved pin holes
(pin header fitted at the factory), called J2, used for power supply and communication; J1 is the SWD interface, used
for flashing and debugging the MCU program.

| (a) Front | (b) Back |
| --- | --- |
| ![(a) Front](img/user_manual/fig3-1a_front.png) | ![(b) Back](img/user_manual_v1.3_zh/fig3-1b_back.png) |

*Figure 3-1 Front and back of the hardware LD2410S: (a) Front - the antenna side with two gold patch antennas and the
radar chip; J2 is outlined in red on the edge with pins 1-5 labelled 3V3, GND, OT1, RX, OT2. (b) Back - the MCU side
(MCU marked "PUYA F030K28"); J1 is outlined in red on the right edge with the pins numbered 4, 3, 2, 1 from the top and
the label "Pin" (silkscreen 3V3 at pin 4, CLK at pin 3, GND at pin 1); the five J2 holes are on the left edge.*

For the pin descriptions of J1 and J2, see Table 3-1 and Table 3-2 respectively.

**Table 3-1 J1 pin description**

| J#PIN# | Name | Function | Description |
| --- | --- | --- | --- |
| J1Pin1 | GND | Ground | - |
| J1Pin2 | DIO | SWD interface data line | 0 ~ 3.3 V |
| J1Pin3 | CLK | SWD interface clock line | 0 ~ 3.3 V |
| J1Pin4 | 3V3 | Power input | 3.0 V ~ 3.6 V, Typ. 3.3 V |

**Table 3-2 J2 pin description**

| J#PIN# | Name | Function | Description |
| --- | --- | --- | --- |
| J2Pin1 | 3V3 | Power input | 3.0 V ~ 3.6 V, Typ. 3.3 V |
| J2Pin2 | GND | Ground | - |
| J2Pin3 | OT1 | UART_TX | 0 ~ 3.3 V |
| J2Pin4 | RX | UART_RX | 0 ~ 3.3 V |
| J2Pin5 | OT2 | IO, used to report the detection state: high level means someone present, low level means no one | 0 ~ 3.3 V |

> Note (converter): see [part 2, section 3.4](#34-section-3-hardware) for the differences in these tables and photos.

### 4. Software description

This chapter describes firmware debugging of HLK-LD2410S and the use of the host tool. When debugging or using the
millimeter wave sensor, it can be powered from the host computer through a USB serial adapter board, with the
sensor's TX, RX and GND connected to the corresponding pins of the USB serial adapter board (for the pin mapping
between the sensor and the USB serial adapter board, see Table 4-1). The user can also power it from a battery board,
with the battery board's TX, RX and GND connected to the corresponding pins of the USB serial adapter board (the
battery board's TX, RX and GND are connected through to the sensor pins of the same name). Because the connections
for the two power supply methods are similar, this chapter only describes use with power from the host computer.

HLK-LD2410S is shipped with the low-power human presence sensing algorithm firmware already flashed; for the firmware
version see the sensor's outer packaging. Hi-Link provides a visual host configuration tool for the hardware LD2410S,
which lets developers configure the parameters of HLK-LD2410S for their use case and optimize the sensing result.

#### 4.1. Firmware configuration

This section describes how to debug the firmware of the sensor HLK-LD2410S with a third-party serial port tool.

Step 1. Connect the host computer and the millimeter wave sensor through a USB-to-TTL serial adapter board; the pin
connections are shown in Table 4-1 and Figure 4-1;

**Table 4-1 Pin mapping when connecting the millimeter wave sensor to a USB serial adapter board**

| Millimeter wave sensor | Serial adapter board |
| --- | --- |
| RX | TXD |
| OT1 | RXD |
| GND | GND |
| 3V3 | VCCIO |

![Figure 4-1 Connection between the hardware LD2410S and the USB serial adapter board](img/user_manual/fig4-1_usb_serial_connection.png)

*Figure 4-1 Connection between the hardware LD2410S and the USB serial adapter board: photo of the LD2410S front side
with wires from its 3V3, GND, OT1 and RX pins to the pin header of a USB-to-TTL adapter board with a USB-A plug.*

Step 2. Open the Device Manager of the host computer and find the serial port number of the port the millimeter wave
sensor is on;

Step 3. Open the third-party serial port tool, select the serial port number of the millimeter wave sensor, set the
baud rate to 115200, then click the "Open serial port" (or equivalent) button; the current detection result of the
sensor can then be seen in the tool's output area.

#### 4.2. Host tool description

This section describes the use of the host tool that comes with HLK-LD2410S, to help users understand the meaning of
the related parameters and how to obtain them.

*Note: the host tool and a third-party serial port tool cannot be used at the same time!*

Before using the functions of the host tool, the user should first connect HLK-LD2410S to the host tool, as follows:

Step 1. Get the host tool "HLK-LD2410S_TOOL" for HLK-LD2410S from the Hi-Link official website;

Step 2. Connect the millimeter wave sensor and the host computer with the serial adapter board as shown in Figure 4-1;

Step 3. Open the host tool, click the "Refresh" button, select the serial port number of the millimeter wave sensor in
the "Serial port" drop-down box, confirm that "Baud rate" is 115200, then click the "Connect device" button to start
connecting the host computer and the sensor.

![(a) Before device connection](img/user_manual/fig4-2a_tool_before_connection.png)

![(b) After device connection](img/user_manual/fig4-2b_tool_after_connection.png)

*Figure 4-2 HLK-LD2410S_TOOL: (a) Before device connection - screenshot of HLK-LD2410S_TOOL (v1.2.0.15) with three red
boxes: zone 1 (bottom left: serial port COM58, baud rate 115200, "Refresh" and "Disconnect device" buttons, "Version:
v1.1.0", "SN:12345678"), zone 2 (top left: "Parameter view/settings", "Target information", "Update firmware" buttons)
and zone 3 (the parameter page). Zone 3 fields: Minimum detection distance (m): 0; Maximum detection distance (m): 0.7;
Status reporting frequency (Hz): 8.0; Distance reporting frequency (Hz): 8.0; Response speed: Normal / Fast (Fast
selected); No-one reporting time (s): 10; Trigger threshold (10~95dB) gates 00-07: 48, 42, 36, 34, 32, 31, 31, 31;
Trigger SNR threshold (5~63dB) gates 08-15: all 11; Hold threshold (10~95dB) gates 00-07: 45, 42, 36, 33, 32, 28, 28,
28; Hold SNR threshold (5~63dB) gates 08-15: all 10; footnote "SNR: the factor by which the target must be higher than
the noise"; buttons "Read sensor settings", "Write sensor settings", "Reset". (b) After device connection - the same
page with values read from the sensor: Minimum detection distance (m): 0; Maximum detection distance (m): 11.20; Status
reporting frequency (Hz): 4.0; Distance reporting frequency (Hz): 0.5; Response speed: Normal; No-one reporting time
(s): 40; Trigger threshold gates 00-07: 50, 46, 34, 32, 32, 32, 32, 32; Trigger SNR threshold gates 08-15: all 15; Hold
threshold gates 00-07: 50, 41, 31, 29, 29, 29, 29, 29; Hold SNR threshold gates 08-15: all 9; "Version: v1.1.0",
"SN:12345678".*

As shown in Figure 4-2(a), the host tool window can be divided into 3 zones: the device operation zone (Zone1), the
function button zone (Zone2) and the function page zone (Zone3).

After the host tool has connected to the millimeter wave sensor, Zone1 shows the sensor's firmware version number and
its SN (Serial Number; the default serial number of the sensor is 12345678), and the "Parameter view/settings"
function page shows the current parameter values of the millimeter wave sensor, as shown in Figure 4-2(b).

#### 4.3. View/set parameters

The "Parameter view/settings" page of the host tool is shown in Figure 4-3. It lets the user view the current
parameters of the millimeter wave sensor and change selected parameters to meet the needs of a specific application.

The steps to read the millimeter wave sensor parameters with the host tool are:

- After connecting HLK-LD2410S to the host tool, click the "Read sensor settings" button on the "Parameter
  view/settings" function page; a "Parameters read successfully" prompt window pops up and all current parameter
  values of the millimeter wave sensor are shown; click "OK" to close the prompt window.

![Figure 4-3 Host page for reading sensor parameters](img/user_manual/fig4-3_read_parameters.png)

*Figure 4-3 Host page for reading sensor parameters: the same tool page as Figure 4-2(b) with a pop-up window titled
"Success" saying "Parameters read successfully" and an "OK" button.*

The steps to change one or more sensor parameters with the host tool are:

Step 1. After connecting HLK-LD2410S to the host tool, enter new values for all parameters that need to be changed on
the "Parameter view/settings" function page;

Step 2. Click the "Write sensor settings" button on the current page; the host computer writes the parameter values
shown on the page to the sensor; on success a "Parameters written successfully" prompt window pops up; click "OK" to
finish the parameter setting.

To restore the sensor's parameter configuration to the default configuration, click the "Reset" button on the
"Parameter view/settings" function page; the host tool sends the default parameters to the sensor and updates the
display on the "Parameter view/settings" function page.

The parameters of the host tool's "Parameter view/settings" page are explained in Table 4-2.

**Table 4-2 Parameters of the host tool page**

| Parameter name | Parameter function | Parameter range | Unit |
| --- | --- | --- | --- |
| Minimum detection distance | Minimum effective detection distance of the sensor | 0~11.20 | m |
| Maximum detection distance | Maximum effective detection distance of the sensor | 0~11.20 | m |
| Status reporting frequency | Frequency at which the sensor reports the someone/no-one state | 0.5~8 | Hz |
| Distance reporting frequency | Frequency at which the sensor reports the target distance while someone is present | 0.5~8 | Hz |
| Response speed | Reaction speed from no-one to someone in the sensor's detection area | Normal/Fast | - |
| No-one reporting time | Delay needed for the target state reported by the sensor to change from someone to no-one | 0~120 | s |
| Trigger threshold | Absolute threshold of the energy value of distance gates 0~7 for the change from no-one to someone | 10~95 | dB |
| Trigger SNR threshold | Relative SNR threshold of distance gates 8~15 for the change from no-one to someone | 5~63 | dB |
| Hold threshold | Absolute threshold of the energy value of distance gates 0~7 for detecting human micro-motion and keeping the someone state | 10~95 | dB |
| Hold SNR threshold | Relative SNR threshold of distance gates 8~15 for detecting human micro-motion and keeping the someone state | 5~63 | dB |

> Note (converter): the ranges and the two SNR rows differ from EN and V1.04, and this edition has no sections on
> parameter configuration operations or automatic thresholds; see
> [part 2, section 3.5](#35-section-4-software-host-tool).

#### 4.4. Target information

The "Target information" page of the host tool shows the human sensing detection result and real-time data, and
provides operations for saving the detection data of the millimeter wave sensor.

As shown in Figure 4-4, the function page of the "Target information" page can be divided into four zones:

- a Target result display zone;
- b Function button zone;
- c Real-time data display zone;
- d Data saving operation zone.

> Note (converter): the list is printed in two columns (a, b on the left; c, d on the right).

![Figure 4-4 Host "Target information" page](img/user_manual/fig4-5_target_information_page.png)

*Figure 4-4 Host "Target information" page: screenshot of HLK-LD2410S_TOOL (v1.2.0.15) on the "Target information"
page with red boxes a-d. Box a: a red lamp icon and the text "Target state: someone present" and "Target distance:
1.22 m". Box b: "Playback" (greyed) and "Stop" buttons. Box c: a chart titled "Distance VS time" with y axis "Distance
(m)" 0.0-11.2 and x axis "Time (s)" T0-60 to T0, a tooltip "39.5 s, distance: 0.0 m", a green/red bar at the top right
and a red distance curve at the bottom. Box d: a "Save data" check box, the path
"D:\HLK_Project\HLK-LD2410S\HLK-LD2410S_TOOL\SaveData" and a "Select path" button. Left side: serial port COM58, baud
rate 115200, "Version: v1.1.0", "SN:12345678".*

The zones of the "Target information" function page are described in Table 4-3.

**Table 4-3 Functions of the zones of the "Target information" page**

| Page zone | | Function | Description |
| --- | --- | --- | --- |
| a | Colored lamp icon | The lamp color shows the moving/micro-moving/no-one situation of a human target in the detection area | Green means no one;<br>Red means someone present;<br>Blue means someone present and the body is stationary. |
| a | Target information text box | Shows the detected target information | Shows whether there is a human target and its motion state, and the straight-line distance between the human and the sensor (m). |
| b | "Playback/Stop" toggle button | Plays back / stops showing the specified detection data | This button can be clicked when the "Start/Stop" toggle button shows "Start"; otherwise it is grey and cannot be clicked. |
| b | "Start/Stop" toggle button | Starts/pauses the sensor's human presence sensing detection | - |
| c | "Distance VS time" real-time detection data display | Shows the someone/no-one information detected by the sensor in the last 60 seconds and the distance information of the detected human target | The colored progress bar above the chart shows in real time whether someone is in the detection area: green means no one, red means someone present; blue means someone present and the body is stationary.<br>The red curve at the bottom of the chart shows the history of the straight-line distance between the target and the sensor over the last 60 s. |
| d | Save data | Lets the user choose whether to save the detection data and set the save path of the detection data | This zone can only be operated when the "Start/Stop" button in zone b shows "Start";<br>After ticking the "Data save" option, the save path of the detection data can be chosen with the "Select path" button; if no save path is chosen, the detection data is saved in the directory of the host software. |

> Note (converter): in the PDF, the "Page zone" letters a and b each span two merged rows. The description of zone d
> says "Data save" while the check box and the steps below say "Save data" (the same two Chinese words in reverse
> order). This edition has no energy (power VS distance gate) row; see
> [part 2, section 3.5](#35-section-4-software-host-tool).

The steps to view the detection target information of the millimeter wave sensor with the host tool are:

Step 1. After connecting HLK-LD2410S to the host tool, click the "Target information" button to switch to that
function page; the host tool then automatically starts the detection function of the millimeter wave sensor, the
"Start/Stop" toggle button in zone b of the page shows "Stop", and zones a and c of the page start showing the target
information in real time;

Step 2. Click the "Start/Stop" toggle button again to pause the detection of the millimeter wave sensor.

The steps to save detection data with the host tool are:

Step 1. After connecting HLK-LD2410S to the host tool, click the "Target information" button to switch to that
function page; the host tool then automatically starts the detection function of the millimeter wave sensor;

Step 2. Click the "Start/Stop" toggle button to stop the detection function of the sensor; the button text changes to
"Start", and the data saving controls in zone d become operable;

Step 3. Tick the check box in front of "Save data" to turn on data saving;

Step 4 (optional). Click the "Select path" button and choose a path for saving the detection data.

The steps to play back detection data with the host tool are:

Step 1. After connecting HLK-LD2410S to the host tool, click the "Target information" button to switch to that
function page; the host tool then automatically starts the detection function of the sensor;

Step 2. Click the "Start/Stop" toggle button to stop the detection function of the sensor; the button text changes to
"Start", and the "Playback/Stop" button becomes clickable;

Step 3. Click the "Playback/Stop" button and choose the path of the detection data to play back; the host tool's
function page then starts playing the detection data, and the text of the "Playback/Stop" button changes to "Stop";

Step 4 (optional). Click the "Playback/Stop" toggle button to stop the data playback; the user can also wait for the
playback to finish before doing other operations.

#### 4.5. Update firmware

The host "Update firmware" page is shown in Figure 4-5. The steps to update the millimeter wave sensor firmware with
the host tool are:

Step 1. After connecting HLK-LD2410S to the host tool, click the "Update firmware" function button to switch to that
function page;

Step 2. Click the "Get firmware information" button; the ID information and firmware information of the current
device are shown below the button and on the right;

Step 3. Click the "Select bin file path" button and choose the required .bin file;

Step 4. Click the "Flash" button to start updating the firmware; the message box on the right shows the download
result in real time, and the bin file information and the current download progress are shown below it.

![Figure 4-5 Host firmware upgrade page](img/user_manual/fig4-5_firmware_upgrade_page.png)

*Figure 4-5 Host firmware upgrade page: screenshot of HLK-LD2410S_TOOL (v1.2.0.15) on the "Update firmware" page. Left
panel: "Get firmware information" button, "Currently running firmware: App0", "Device ID: 0x41503430", "Select bin file
path" and "Flash" buttons, and a (blurred) file path. Right panel: "Clear messages" button and a log: "Start getting
firmware information", "Device ID: 0x41503430", "Start getting firmware information", "Device ID: 0x41503430",
"Downloading..."; below it "bin file size: 47672 byte", "Checksum: 0x004377ed", "Download progress: 18.53%" with a
progress bar.*

After a successful firmware upgrade, the page's message box shows "Download succeeded!". When the firmware upgrade
fails, the message box shows the corresponding error message.

### 5. Communication protocol

This communication protocol is mainly for users who need to do secondary development without the visual tool. The
HLK-LD2410S battery-powered ultra-low-power human presence millimeter wave sensor communicates with the outside through
a serial port (TTL level). The data output of the sensor and its parameter configuration commands all use this
protocol. The default baud rate of the sensor serial port is 115200, 1 stop bit, no parity bit.

The basic procedure for configuring parameters with commands is:

1. Enter command mode;
2. Configure-parameter commands / get-parameter commands;

5.1. 3. Exit command mode.

> Note (converter): printed exactly like this: the heading number "5.1." is attached to item 3 and there is no 5.1
> title; see [part 2, section 3.6](#36-section-5-communication-protocol).

HLK-LD2410S data communication uses little-endian format, and all data in the following tables is hexadecimal.

#### 5.2. Format of reported data

Table 5-1 shows the format of the data reported by the sensor.

**Table 5-1 Format of reported data**

| Frame header | Data length in frame | Target state | Target distance | Reserved | Frame tail |
| --- | --- | --- | --- | --- | --- |
| F4 F3 F2 F1 | 2 bytes | 1 byte (0/1 means no one; 2/3 means someone) | 2 bytes (unit: cm) | 34 bytes | F8 F7 F6 F5 |

#### 5.3. Send commands and ACK

##### 5.3.1. Read firmware version command

This command reads the firmware version information of the sensor.

Command word: 0x0000

Command value: none

Return value: 2-byte major version number + 2-byte minor version number + 2-byte patch version number

Send data:

| Frame header | Data length in frame | Command word | Frame tail |
| --- | --- | --- | --- |
| FD FC FB FA | 02 00 | 00 00 | 04 03 02 01 |

ACK (success):

| Frame header | Data length in frame | Command word | Device model | Version model | Major version | Minor version | Patch version | Frame tail |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 0E 00 | 00 01 | 00 00 00 80 | 00 00 | 01 00 | 01 00 | 00 00 | 04 03 02 01 |

##### 5.3.2. Enable configuration command

Any other command sent to the sensor can only be executed after this command has been sent; otherwise it is invalid.

Command word: 0x00FF

Command value: 0x0001

Return value: 2-byte protocol version (0x0001)

Send data:

| Frame header | Data length in frame | Command word | Command value | Frame tail |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 04 00 | FF 00 | 01 00 | 04 03 02 01 |

ACK (success):

| Frame header | Data length in frame | Command word | Enable succeeded | Protocol version number | Buffer size | Frame tail |
| --- | --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 08 00 | FF 01 | 00 00 | 03 00 | 80 00 | 04 03 02 01 |

> Note (converter): the return value is described as protocol version 0x0001, but the ACK carries `03 00` and a
> buffer size field the text does not mention; see [part 2, section 3.6](#36-section-5-communication-protocol).

##### 5.3.3. End configuration command

This command makes the sensor end the parameter configuration mode and return to the working mode. To send other
commands again, the enable configuration command must be sent first.

Command word: 0x00FE

Command value: none

Return value: 2-byte ACK status (0 success, 1 failure)

Send data:

| Frame header | Data length in frame | Command word | Frame tail |
| --- | --- | --- | --- |
| FD FC FB FA | 02 00 | FE 00 | 04 03 02 01 |

ACK (success):

| Frame header | Data length in frame | Command word | ACK | Frame tail |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 04 00 | FE 01 | 00 00 | 04 03 02 01 |

##### 5.3.4. Write serial number command

This command writes the serial number of the sensor.

Command word: 0x0010

Command value: 2-byte serial number length + 8-byte serial number

Return value: 2-byte ACK status (0 success, 1 failure)

Send data: (example: SN is 12345678)

| Frame header | Data length in frame | Command word | Serial number length | Serial number | Frame tail |
| --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 0C 00 | 10 00 | 08 00 | 31 32 33 34 35 36 37 38 | 04 03 02 01 |

ACK (success):

| Frame header | Data length in frame | Command word | ACK | Frame tail |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 04 00 | 10 01 | 00 00 | 04 03 02 01 |

##### 5.3.5. Read serial number command

This command reads the serial number of the sensor.

Command word: 0x0011

Command value: none

Return value: 2-byte ACK status (0 success, 1 failure) + 2-byte serial number length + 8-byte serial number

Send data:

| Frame header | Data length in frame | Command word | Frame tail |
| --- | --- | --- | --- |
| FD FC FB FA | 02 00 | 11 00 | 04 03 02 01 |

Sensor ACK: (success, serial number: 12345678)

| Frame header | Data length in frame | Command word | ACK | Serial number length | Serial number | Frame tail |
| --- | --- | --- | --- | --- | --- | --- |
| FD FC FB FA | 0E 00 | 11 01 | 00 00 | 08 00 | 31 32 33 34 35 36 37 38 | 04 03 02 01 |

##### 5.3.6. Write general parameters command

This command sets the general parameters of the sensor.

Command word: 0x7000

Command value: (2-byte parameter word + 4-byte parameter value) * N

Return value: 2-byte ACK status (0 success, 1 failure)

Send data: (example: "farthest detection distance gate" = 12; "nearest detection distance gate" = 0; "no-one delay
time (s)" = 40; "status reporting frequency" = 0.5 Hz; "distance reporting frequency" = 0.5 Hz; "response speed" =
normal)

| Field | Bytes (as printed) |
| --- | --- |
| Frame header | FD FC FB FA |
| Data length in frame | 26 00 |
| Command word | 70 00 |
| Farthest detection distance gate | 05 00 0C 00 00 00 |
| Nearest detection distance gate | 0A 00 00 00 00 00 |
| No-one delay time (s) | 06 00 28 00 00 00 |
| Status reporting frequency | 02 00 05 00 00 00 |
| Distance reporting frequency | 0C 00 05 00 00 00 |
| Response speed | 0B 00 05 00 00 00 |
| Frame tail | 04 03 02 01 |

ACK (success):

| Frame header | Data length in frame | Command word | ACK | Frame tail |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 04 00 | 70 01 | 00 00 | 04 03 02 01 |

The parameter words and value ranges of the general parameters are defined in Table 5-2.

**Table 5-2 Definition of general parameter words and value ranges**

| Parameter name | Parameter word | Value range | Unit |
| --- | --- | --- | --- |
| Farthest detection distance gate | 05 | 1~16 | - |
| Nearest detection distance gate | 0A | 0~16 | - |
| No-one delay time | 06 | 10 ~ 120 | s |
| Trigger refresh rate | 0B | 0.5 ~ 8 (0.5 step) | Hz |
| Hold refresh rate | 0C | 0.5 ~ 8 (0.5 step) | Hz |
| Response speed | 0B | 5 (normal) / 10 (fast) | - |

> Note (converter): kept as printed: parameter word 0B appears twice and 02 is missing, and the no-one delay range
> (10 ~ 120 s) differs from Table 4-2 (0~120 s). The table title is printed with one character missing. See
> [part 2, section 3.6](#36-section-5-communication-protocol).

##### 5.3.7. Read general parameters command

This command reads the configuration parameters of the sensor.

Command word: 0x7100

Command value: (2-byte parameter word) * N

Return value: (4-byte parameter word) * N

Send data:

| Field | Bytes (as printed) |
| --- | --- |
| Frame header | FD FC FB FA |
| Data length in frame | 0E 00 |
| Command word | 71 00 |
| Farthest detection distance gate | 05 00 |
| Nearest detection distance gate | 0A 00 |
| No-one delay time (s) | 06 00 |
| Status reporting frequency | 02 00 |
| Distance reporting frequency | 0C 00 |
| Response speed | 0B 00 |
| Frame tail | 04 03 02 01 |

ACK: (success example:

"farthest detection distance gate" = 12; "nearest detection distance gate" = 0; "no-one delay time (s)" = 40;

"status reporting frequency" = 0.5 Hz; "distance reporting frequency" = 0.5 Hz; "response speed" = normal)

| Field | Bytes (as printed) |
| --- | --- |
| Frame header | FD FC FB FA |
| Data length in frame | 1A 00 |
| Command word | 71 01 |
| ACK | 00 00 |
| Farthest detection distance gate | 0C 00 00 00 |
| Nearest detection distance gate | 00 00 00 00 |
| No-one delay time (s) | 28 00 00 00 |
| Status reporting frequency | 05 00 00 00 |
| Distance reporting frequency | 05 00 00 00 |
| Response speed | 05 00 00 00 |
| Frame tail | 04 03 02 01 |

> Note (converter): the closing parenthesis of "ACK: (success example:" is printed after the example values. The
> length `1A 00` and "parameter word" in the return value are kept as printed; see
> [part 2, section 3.6](#36-section-5-communication-protocol).

##### 5.3.8. Write threshold parameters command

This command configures the trigger and hold threshold parameters of distance gates 0~7 of the sensor.

Command word: 0x7200

Command value: (2-byte parameter word + 4-byte parameter value) * N

Return value: 2-byte ACK status (0 success, 1 failure)

Send data: (example:

distance gate 0 trigger threshold = 50; distance gate 1 trigger threshold = 46; distance gate 2 trigger threshold = 34;
distance gate 3 trigger threshold = 32;

distance gate 4 trigger threshold = 32; distance gate 5 trigger threshold = 32; distance gate 6 trigger threshold = 32;
distance gate 7 trigger threshold = 32;

distance gate 0 hold threshold = 50; distance gate 1 hold threshold = 46; distance gate 2 hold threshold = 32; distance
gate 3 hold threshold = 30;

distance gate 4 hold threshold = 30; distance gate 5 hold threshold = 30; distance gate 6 hold threshold = 30; distance
gate 7 hold threshold = 30)

| Field | Bytes (as printed) |
| --- | --- |
| Frame header | FD FC FB FA |
| Data length in frame | 62 00 |
| Command word | 72 00 |
| Distance gate 0 trigger threshold | 00 00 32 00 00 00 |
| Distance gate 1 trigger threshold | 01 00 2E 00 00 00 |
| Distance gate 2 trigger threshold | 02 00 2E 00 00 00 |
| Distance gate 3 trigger threshold | 03 00 20 00 00 00 |
| Distance gate 4 trigger threshold | 04 00 20 00 00 00 |
| Distance gate 5 trigger threshold | 05 00 20 00 00 00 |
| Distance gate 6 trigger threshold | 06 00 20 00 00 00 |
| Distance gate 7 trigger threshold | 07 00 20 00 00 00 |
| Distance gate 0 hold threshold | 08 00 32 00 00 00 |
| Distance gate 1 hold threshold | 09 00 2E 00 00 00 |
| Distance gate 2 hold threshold | 0A 00 20 00 00 00 |
| Distance gate 3 hold threshold | 0B 00 1E 00 00 00 |
| Distance gate 4 hold threshold | 0C 00 1E 00 00 00 |
| Distance gate 5 hold threshold | 0D 00 1E 00 00 00 |
| Distance gate 6 hold threshold | 0E 00 1E 00 00 00 |
| Distance gate 7 hold threshold | 0F 00 1E 00 00 00 |
| Frame tail | 04 03 02 01 |

> Note (converter): in the PDF each parameter cell is printed on two lines ("00 00 32" above "00 00 00"); the six bytes
> are joined here. The example text says gate 2 trigger threshold = 34, but the frame sends `2E` (46); see
> [part 2, section 3.6](#36-section-5-communication-protocol).

ACK (success):

| Frame header | Data length in frame | Command word | ACK | Frame tail |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 04 00 | 72 01 | 00 00 | 04 03 02 01 |

The parameter words of the trigger and hold thresholds of distance gates 0~7 of the sensor are defined in Table 5-3.

**Table 5-3 Definition of the trigger and hold threshold parameter words**

| Parameter name | Parameter word |
| --- | --- |
| Trigger threshold (distance gates 0~7) | 0~7 |
| Hold threshold (distance gates 0~7) | 8~15 |

##### 5.3.9. Read threshold parameters command

This command reads the trigger and hold threshold parameters of distance gates 0~7 of the sensor.

Command word: 0x7300

Command value: (2-byte parameter word) * N

Return value: (4-byte parameter value) * N

Send data:

| Field | Bytes (as printed) |
| --- | --- |
| Frame header | FD FC FB FA |
| Data length in frame | 22 00 |
| Command word | 73 00 |
| Distance gate 0 trigger threshold | 00 00 |
| Distance gate 1 trigger threshold | 01 00 |
| Distance gate 2 trigger threshold | 02 00 |
| Distance gate 3 trigger threshold | 03 00 |
| Distance gate 4 trigger threshold | 04 00 |
| Distance gate 5 trigger threshold | 05 00 |
| Distance gate 6 trigger threshold | 06 00 |
| Distance gate 7 trigger threshold | 07 00 |
| Distance gate 0 hold threshold | 08 00 |
| Distance gate 1 hold threshold | 09 00 |
| Distance gate 2 hold threshold | 0A 00 |
| Distance gate 3 hold threshold | 0B 00 |
| Distance gate 4 hold threshold | 0C 00 |
| Distance gate 5 hold threshold | 0D 00 |
| Distance gate 6 hold threshold | 0E 00 |
| Distance gate 7 hold threshold | 0F 00 |
| Frame tail | 04 03 02 01 |

ACK (success): (example:

distance gate 0 trigger threshold = 50; distance gate 1 trigger threshold = 46; distance gate 2 trigger threshold = 34;
distance gate 3 trigger threshold = 32;

distance gate 4 trigger threshold = 32; distance gate 5 trigger threshold = 32; distance gate 6 trigger threshold = 32;
distance gate 7 trigger threshold = 32;

distance gate 0 hold threshold = 50; distance gate 1 hold threshold = 46; distance gate 2 hold threshold = 32; distance
gate 3 hold threshold = 30;

distance gate 4 hold threshold = 30; distance gate 5 hold threshold = 30; distance gate 6 hold threshold = 30; distance
gate 7 hold threshold = 30)

| Field | Bytes (as printed) |
| --- | --- |
| Frame header | FD FC FB FA |
| Data length in frame | 44 00 |
| Command word | 73 01 |
| ACK | 00 00 |
| Distance gate 0 trigger threshold | 32 00 00 00 |
| Distance gate 1 trigger threshold | 2E 00 00 00 |
| Distance gate 2 trigger threshold | 22 00 00 00 |
| Distance gate 3 trigger threshold | 20 00 00 00 |
| Distance gate 4 trigger threshold | 20 00 00 00 |
| Distance gate 5 trigger threshold | 20 00 00 00 |
| Distance gate 6 trigger threshold | 20 00 00 00 |
| Distance gate 7 trigger threshold | 20 00 00 00 |
| Distance gate 0 hold threshold | 32 00 00 00 |
| Distance gate 1 hold threshold | 2E 00 00 00 |
| Distance gate 2 hold threshold | 20 00 00 00 |
| Distance gate 3 hold threshold | 1E 00 00 00 |
| Distance gate 4 hold threshold | 1E 00 00 00 |
| Distance gate 5 hold threshold | 1E 00 00 00 |
| Distance gate 6 hold threshold | 1E 00 00 00 |
| Distance gate 7 hold threshold | 1E 00 00 00 |
| Frame tail | 04 03 02 01 |

##### 5.3.10. Write SNR parameters command

This command configures the trigger and hold SNR parameters of the sensor.

Command word: 0x7400

Command value: (2-byte parameter word + 4-byte parameter value) * N

Return value: 2-byte ACK status (0 success, 1 failure)

Send data: (example:

distance gate 08 trigger SNR = 15; distance gate 09 trigger SNR = 15; distance gate 10 trigger SNR = 15;

distance gate 11 trigger SNR = 15; distance gate 12 trigger SNR = 15; distance gate 13 trigger SNR = 15;

distance gate 14 trigger SNR = 15; distance gate 15 trigger SNR = 15;

distance gate 08 hold SNR = 09; distance gate 09 hold SNR = 09; distance gate 10 hold SNR = 09;

distance gate 11 hold SNR = 09; distance gate 12 hold SNR = 09; distance gate 13 hold SNR = 09;

distance gate 14 hold SNR = 09; distance gate 15 hold SNR = 09)

| Field | Bytes (as printed) |
| --- | --- |
| Frame header | FD FC FB FA |
| Data length in frame | 62 00 |
| Command word | 74 00 |
| Distance gate 8 trigger SNR | 00 00 0F 00 00 00 |
| Distance gate 9 trigger SNR | 01 00 0F 00 00 00 |
| Distance gate 10 trigger SNR | 02 00 0F 00 00 00 |
| Distance gate 11 trigger SNR | 03 00 0F 00 00 00 |
| Distance gate 12 trigger SNR | 04 00 0F 00 00 00 |
| Distance gate 13 trigger SNR | 05 00 0F 00 00 00 |
| Distance gate 14 trigger SNR | 06 00 0F 00 00 00 |
| Distance gate 15 trigger SNR | 07 00 0F 00 00 00 |
| Distance gate 8 hold SNR | 08 00 09 00 00 00 |
| Distance gate 9 hold SNR | 09 00 09 00 00 00 |
| Distance gate 10 hold SNR | 0A 00 09 00 00 00 |
| Distance gate 11 hold SNR | 0B 00 09 00 00 00 |
| Distance gate 12 hold SNR | 0C 00 09 00 00 00 |
| Distance gate 13 hold SNR | 0D 00 09 00 00 00 |
| Distance gate 14 hold SNR | 0E 00 09 00 00 00 |
| Distance gate 15 hold SNR | 0F 00 09 00 00 00 |
| Frame tail | 04 03 02 01 |

> Note (converter): as in 5.3.8, each parameter cell is printed on two lines and the six bytes are joined here.

ACK (success):

| Frame header | Data length in frame | Command word | ACK | Frame tail |
| --- | --- | --- | --- | --- |
| FD FC FB FA | 04 00 | 74 01 | 00 00 | 04 03 02 01 |

The parameter words of the trigger and hold SNR of distance gates 8~15 are defined in Table 5-4.

**Table 5-4 Definition of the trigger and hold SNR parameter words**

| Parameter name | Parameter word |
| --- | --- |
| Trigger SNR (distance gates 8~15) | 0~7 |
| Hold SNR (distance gates 8~15) | 8~15 |

##### 5.3.11. Read SNR parameters command

This command reads the trigger and hold SNR parameters of the sensor.

Command word: 0x7500

Command value: (2-byte parameter word) * N

Return value: (4-byte parameter value) * N

Send data:

| Field | Bytes (as printed) |
| --- | --- |
| Frame header | FD FC FB FA |
| Data length in frame | 22 00 |
| Command word | 75 00 |
| Distance gate 8 trigger SNR | 00 00 |
| Distance gate 9 trigger SNR | 01 00 |
| Distance gate 10 trigger SNR | 02 00 |
| Distance gate 11 trigger SNR | 03 00 |
| Distance gate 12 trigger SNR | 04 00 |
| Distance gate 13 trigger SNR | 05 00 |
| Distance gate 14 trigger SNR | 06 00 |
| Distance gate 15 trigger SNR | 07 00 |
| Distance gate 8 hold SNR | 08 00 |
| Distance gate 9 hold SNR | 09 00 |
| Distance gate 10 hold SNR | 0A 00 |
| Distance gate 11 hold SNR | 0B 00 |
| Distance gate 12 hold SNR | 0C 00 |
| Distance gate 13 hold SNR | 0D 00 |
| Distance gate 14 hold SNR | 0E 00 |
| Distance gate 15 hold SNR | 0F 00 |
| Frame tail | 04 03 02 01 |

ACK (success): (example:

distance gate 08 trigger SNR = 15; distance gate 09 trigger SNR = 15; distance gate 10 trigger SNR = 15;

distance gate 11 trigger SNR = 15; distance gate 12 trigger SNR = 15; distance gate 13 trigger SNR = 15;

distance gate 14 trigger SNR = 15; distance gate 15 trigger SNR = 15; distance gate 08 hold SNR = 09;

distance gate 09 hold SNR = 09; distance gate 10 hold SNR = 09; distance gate 11 hold SNR = 09;

distance gate 12 hold SNR = 09; distance gate 13 hold SNR = 09; distance gate 14 hold SNR = 09;

distance gate 15 hold SNR = 09)

| Field | Bytes (as printed) |
| --- | --- |
| Frame header | FD FC FB FA |
| Data length in frame | 44 00 |
| Command word | 75 01 |
| ACK | 00 00 |
| Distance gate 8 trigger SNR | 0F 00 00 00 |
| Distance gate 9 trigger SNR | 0F 00 00 00 |
| Distance gate 10 trigger SNR | 0F 00 00 00 |
| Distance gate 11 trigger SNR | 0F 00 00 00 |
| Distance gate 12 trigger SNR (printed with a stray "No." before "trigger SNR") | 0F 00 00 00 |
| Distance gate 13 trigger SNR | 0F 00 00 00 |
| Distance gate 14 trigger SNR | 0F 00 00 00 |
| Distance gate 15 trigger SNR | 0F 00 00 00 |
| Distance gate 8 hold SNR | 09 00 00 00 |
| Distance gate 9 hold SNR | 09 00 00 00 |
| Distance gate 10 hold SNR | 09 00 00 00 |
| Distance gate 11 hold SNR | 09 00 00 00 |
| Distance gate 12 hold SNR | 09 00 00 00 |
| Distance gate 13 hold SNR | 09 00 00 00 |
| Distance gate 14 hold SNR | 09 00 00 00 |
| Distance gate 15 hold SNR | 09 00 00 00 |
| Frame tail | 04 03 02 01 |

### 6. Installation and detection range

The recommended installation method for HLK-LD2410S is wall mounting. When wall mounted, the orientation of the
millimeter wave sensor is as shown in Figure 6-1, where the X axis direction is 0°, the Z axis direction is 90°, and the
Y axis is perpendicular to the X-Z plane (also called the normal direction).

![Figure 6-1 Sensor orientation diagram](img/user_manual_v1.3_zh/fig6-1_sensor_orientation.png)

*Figure 6-1 Sensor orientation diagram: the module standing upright with the pin header (OT2, RX, OT1, GND, 3V3) on
top, a grey X-Z plane and a grey X-Y plane drawn through it, the X axis pointing left along the board, the Z axis
pointing up and the Y axis pointing out of the board (normal direction), origin O at the radar chip.*

The recommended wall mounting height is 1.5~2 m. In this case the maximum motion sensing range of HLK-LD2410S with the
default configuration is a cone-shaped space of 8 m in the normal direction with an angle of ±60° in the horizontal and
pitch directions, as shown in Figure 6-2.

![Figure 6-2 HLK-LD2410S detection range diagram (wall mounted)](img/user_manual_v1.3_zh/fig6-2_detection_range_wall_mounted.png)

*Figure 6-2 HLK-LD2410S detection range diagram (wall mounted): side view of a "Wall" with the "Millimeter wave sensor"
mounted at "Height 1.5 ~ 2 m" and a grey cone-shaped beam towards a walking person; floor length marked 8 m.*

With a wall mounting height of 1.5 m, the detection range of HLK-LD2410S for stationary, micro-moving and moving human
bodies in each direction is shown in Figure 6-3.

![Figure 6-3 Wall mounting sensing range](img/user_manual/sensing_range_wall_mounting_polar.png)

*Figure 6-3 Wall mounting sensing range: polar chart (0° straight ahead, -180° to 180°, rings 0, 2, 4, 6, 8 m) with
three curves: "Stationary" (blue, about 3-4 m), "Micro-motion" (orange, about 6-7 m) and "Moving" (grey, about 8 m),
each within roughly -60° to 60°.*

### 7. Mechanical dimensions

Figure 7-1 shows the mechanical dimensions of the hardware LD2410S; all units are mm. The board thickness of LD2410S is
1.2 mm, tolerance ±10%.

![Figure 7-1 Hardware LD2410S mechanical dimensions](img/user_manual_v1.3_zh/fig7-1_mechanical_dimensions.png)

*Figure 7-1 Hardware LD2410S mechanical dimensions: PCB drawings "TOP layer" and "Bottom layer", each 20.00 × 20.00.
On the top layer, five header holes along the right edge, the first 1.62 from the top edge and then spaced 2.54 apart;
on the bottom layer, four holes along the right edge, the first 1.54 from the top edge and then spaced 2.54 apart. Note
under the drawings: "Unit: millimeter".*

### 8. Installation instructions

**Millimeter wave sensor housing requirements**

If the millimeter wave sensor needs a housing, the housing must have good wave transmission in the 24 GHz band and must
not contain metal or materials that shield electromagnetic waves. For more precautions, see the "Millimeter wave sensor
radome design guide_Hi-Link".

**Installation environment requirements**

This product needs to be installed in a suitable environment; if it is used in the following environments, the
detection result will be affected:

- There are continuously moving non-human objects in the sensing area, such as animals, continuously swaying curtains,
  and large green plants facing an air vent, etc.
- There are large strongly reflecting flat surfaces in the sensing area; a strong reflector facing the sensor antenna
  causes interference.
- When wall mounted, external interference such as air conditioners and electric fans at the top of the room must be
  considered.

**Precautions during installation**

- Make sure as far as possible that the radar antenna faces the area to be detected and that the space around the
  antenna is open and unobstructed.
- Make sure the mounting position of the millimeter wave sensor is firm and stable; shaking of the sensor itself
  affects the detection result.
- Make sure there are no moving or vibrating objects behind the millimeter wave sensor. Because millimeter waves
  penetrate, the antenna back lobe may detect moving objects behind the sensor. A metal shield or metal back plate can
  be used to shield the antenna back lobe and reduce the influence of objects behind the sensor.
- When there are several 24 GHz band millimeter wave sensors, do not point their beams directly at each other, and
  install them as far apart as possible to avoid possible mutual interference.

**Power supply precautions**

The power supply input voltage range is 3.0 V~3.6 V, and the supply ripple must have no obvious spectral peak within
100 kHz. This solution is a reference design; the user needs to consider the corresponding electromagnetic
compatibility design such as ESD and lightning surge.

### 9. Precautions

**Maximum detection distance**

The maximum range at which the sensor HLK-LD2410S detects targets is a radial distance of 8 m. Within the detection
range, the sensor reports the straight-line distance from the target to the sensor.

**Farthest distance and accuracy**

In theory, the ranging error of the sensor in this reference solution is ±0.35 m; because human targets differ in
body shape, state, RCS, etc., the ranging accuracy fluctuates, and the farthest detection distance also fluctuates to
some extent.

**Target disappearance delay time**

When the millimeter wave sensor detects that there is no human in the target area, it does not report the "no one"
state for the area immediately, but with a delay. The delayed reporting mechanism is: as soon as no human target is
detected in the test range, the sensor starts a timer whose length is the no-one duration; if no one is detected
throughout the timer, the "no one" state is reported when the timer ends; if someone is detected during this period,
the timer is ended and renewed immediately and the target information is reported.

### 10. Version history

| Version | Date | Changes |
| --- | --- | --- |
| 1.00 | 2023/10/12 | First edition |
| 1.1 | 2023/10/21 | Modified the description of some parameters |
| 1.2 | 2023/10/31 | Modified the incorrect description of the connection diagram |
| 1.3 | 2023/11/29 | Modified the motion distance description |

> Note (converter): EN and V1.04 number this history differently; see
> [part 2, section 3.8](#38-section-10-version-history).

### Important statement

Hi-Link provides technical and reliability data (including data sheets), design resources (including reference
designs), application or other design advice, network tools, safety information and other resources (hereinafter
"these resources") "as is", does not guarantee that they are free of defects, and makes no express or implied
warranty, including but not limited to express or implied warranties of fitness, suitability for a particular purpose
or non-infringement of any third-party intellectual property rights. It specifically disclaims liability for any
necessary or incidental loss, including but not limited to loss arising from the application or use of any of the
company's products and circuits.

Hi-Link reserves the right to change the information published in this document (including but not limited to
specifications and product descriptions) and any of the company's products involved without further notice. This
document automatically supersedes and replaces all information provided in earlier versions of the document with the
same document number.

These resources are intended for skilled developers designing with Hi-Link products. You are solely responsible for:
(1) selecting the appropriate Hi-Link product for your application, (2) designing, validating and operating your
application and product over its whole life cycle, and (3) making sure your application meets all applicable
standards, specifications and laws, as well as any other functional safety, information security, regulatory or other
requirements.

Hi-Link authorizes you to use these resources only for developing applications of the Hi-Link products described in
these resources. Without Hi-Link's permission, no organization or individual may excerpt or copy part or all of these
resources, or distribute them in any form. You have no right to use any other Hi-Link intellectual property or any
third-party intellectual property. You shall fully indemnify Hi-Link and its representatives against any claims,
damages, costs, losses and liabilities arising from the use of these resources, for which Hi-Link accepts no
responsibility.

Products provided by Hi-Link are subject to Hi-Link's terms of sale or other applicable terms accompanying Hi-Link
products. Hi-Link's provision of these resources does not expand or otherwise change the applicable warranties or
warranty disclaimers issued by Hi-Link for Hi-Link products.

## Part 2. Differences from the English edition and V1.04

The Chinese V1.3 is called **CN 1.3** in this part. Quotes are the converter's English translations of the PDF text
layer. Page references are "p. N" = the printed page number; the PDF page is N + 3 (PDF page 1 is the cover, PDF pages
2-3 the table of contents). Links named "section N" point to the sections of this part;
printed sections are named with the edition (for example "EN 4.4").

### 1. What this edition describes

- **Edition.** Cover (PDF page 1): "Version: V1.3, revised date: 2023-11-29". This
  is the real V1.3 edition: its version history (p. 23) ends with "1.3, 2023/11/29,
  modified the motion distance description". The English file is named V1.3 but is the V1.2 text (2023-10-31) plus
  extra sections (see [section 2](#2-structure-compared)).
- **Firmware and protocol.** CN 1.3 describes the **old firmware protocol** (the same one as EN): trigger/hold
  thresholds for distance gates 0-7 (commands 0x7200/0x7300), separate trigger/hold SNR values for gates 8-15
  (0x7400/0x7500), general parameters 0x7000/0x7100, and a single report frame with state + distance + 34 reserved
  bytes. It has no automatic threshold command, no output-mode switch and no energy frames.
- **Tool screenshots.** All host tool screenshots are HLK-LD2410S_TOOL v1.2.0.15 connected to a sensor showing
  "Version: v1.1.0", except the three power screenshots, which show tool v1.2.0.14 and "Version: v0.9.3". These are the
  same image files as in EN. By the tool notice ([hlk-ld2410s-tool-notice-zh.md](hlk-ld2410s-tool-notice-zh.md)), tool
  v1.2.0.15 is for firmware 1.1.0 and 1.0.1. Nothing in CN 1.3 describes firmware 1.1.1 or tool v1.3.0.1.
- **Position between the other two.** By date CN 1.3 (2023-11-29) follows EN's V1.2 (2023-10-31). V1.04 (2024-8-23)
  renumbered the history (V1.04's "1.02, 2023/12/8" merges the V1.2 and V1.3 changes; see
  [section 3.8](#38-section-10-version-history)) and describes firmware 1.1.1 with tool v1.3.0.1.

### 2. Structure compared

| CN 1.3 (printed section, page) | EN (section) | V1.04 (section) |
| --- | --- | --- |
| 1 HLK-LD2410S overview, p. 1 | 1 | 1 |
| 2 System description, p. 2-3 | 2 | 2 |
| 3 / 3.1 Hardware description / Hardware LD2410S, p. 4 | 3 / 3.1 | 3 / 3.1 |
| 4 Software description, 4.1 Firmware configuration, p. 5 | 4, 4.1 | 4, 4.1 |
| 4.2 Host tool description, p. 6 | 4.2 | 4.2 |
| 4.3 View/set parameters, p. 7-8 | 4.3 | 4.3 |
| - (no such section) | 4.4 Parameter configuration operations | 4.4 |
| - (no such section) | 4.5 Generate an automatic threshold | 4.5 |
| 4.4 Target information, p. 8-10 | 4.6 | 4.6 |
| 4.5 Update firmware, p. 10 | 4.7 | 4.7 |
| - | 5 Installation and testing range (duplicate) | - |
| - | 6 Mechanical dimensions (duplicate) | - |
| 5 Communication protocol, p. 11-18; heading 5.1 missing, 5.2, 5.3, 5.3.1-5.3.11 | 7, 7.1, 7.2, 7.3, 7.3.1-7.3.11 | - (no protocol chapter) |
| 6 Installation and detection range, p. 19 | 8 | 5 |
| 7 Mechanical dimensions, p. 20 | 9 | 6 |
| 8 Installation instructions, p. 21 | 10 | 7 |
| 9 Precautions, p. 22 | 11 | 8 |
| 10 Version history, p. 23 | 12 | 9 |
| Important statement, p. 24 | Statement | Important statement |
| - | Technical support and contact way | - |

The CN 1.3 printed table of contents matches its body, except that it has no entry 5.1 (the body has no 5.1 heading
either, see [section 3.6](#36-section-5-communication-protocol)). The EN printed table of contents has the CN 1.3
layout (4.4 "Target information", 4.5 "Update the firmware", no 4.6/4.7), which does not match the EN body; EN's body
looks like CN 1.3 with sections 4.4-4.5 and the duplicate sections 5-6 added [inference].

### 3. Differences by section

#### 3.1. Cover, table of contents, page footers

- **Cover** (PDF page 1): same cover layout and module photo as V1.04 (identical image), printed "Version: V1.3, revised
  date: 2023-11-29"; V1.04 prints "V1.04, 2024-8-23", EN "V1.2, 2023-10-31".
- **Page count in the footer.** p. 1 says "page 1 of 27"; p. 2 to p. 23 say "of 23"; the "Important statement"
  page says "page 24 of 23". EN says "32 pages in total"; V1.04 says "of 17" consistently.
- **Table of contents** (PDF pages 2-3) lists 5.2 "Format of reported data" (p. 11) right after 5 "Communication
  protocol" (p. 11), with no 5.1 entry; "Important statement" is listed on p. 24.

#### 3.2. Section 1 (overview)

- **Moving-target maximum distance, swapped between paragraph and feature list.**
  - CN 1.3 overview paragraph (p. 1): "the farthest sensing distance of HLK-LD2410S for a
    moving human body is 8 m". EN says **10 m** here; V1.04 says 8 m.
  - CN 1.3 feature list (p. 1): "farthest sensing distance for a moving human body 10 m".
    EN says **8 m** here; V1.04 says **8 m**.
  - So CN 1.3 has 8 m / 10 m, EN 10 m / 8 m, V1.04 8 m / 8 m. The CN 1.3 history entry "modified the
    motion distance description" refers to this change [inference].
- **Online upgrade feature.** CN 1.3: "supports IAP online upgrade", as in V1.04; EN prints
  "Support API online upgrades" (EN typo, not a content difference).
- The rest of section 1 (application areas, other features, the incomplete sentence about thresholds and reporting
  frequencies) has the same content in all three.

#### 3.3. Section 2 (system description, power consumption)

- **Table 2-1** (p. 2) is the same in CN 1.3, EN and V1.04: 24-24.25 GHz, 0.25 GHz bandwidth, 10 dBm EIRP, 3.0/3.3/3.6
  V, 20 × 20 mm², -40-85 °C, detection range 10 m moving / 4 m stationary (wall mounted at 1.5 m), average current
  0.04/0.12/0.6 mA "office scene", data refresh period 1/40/60 s "configurable". CN 1.3 has the same typo as V1.04:
  "data refresh period" is misprinted in the Chinese (one character of "refresh" is missing).
- **Power consumption of each parameter setting** (p. 2-3): CN 1.3 has the same three tool +
  power-meter screenshots as EN (tool v1.2.0.14, "Version: v0.9.3"), captioned "medium refresh rate power
  consumption: average 349 uA", "highest refresh rate power consumption: average 446 uA", "lowest refresh rate power
  consumption: average 45 uA". V1.04 replaces them with a 12-row table
  of measured currents (68-644 uA) for different maximum distances and reporting frequencies.

#### 3.4. Section 3 (hardware)

- **Tables 3-1 and 3-2** (p. 4): same content in all three. CN 1.3 labels the J2 pins "J2Pin1"-"J2Pin5", as V1.04;
  EN prints "J1Pin1"-"J1Pin5" in Table 3-2 (EN typo).
- **Figure 3-1**: the front photo is the same image in all three; the back photo (b) in CN 1.3 is the same image as in
  V1.04 and a different image file from EN (EN shows the same view; differences in the photo were not examined).

#### 3.5. Section 4 (software, host tool)

- **Introduction** (p. 5): "the user can also power it from a battery board". EN translates "battery board" as
  "panel"; same content. V1.04 same.
- **4.1 Step 3** (p. 5): CN 1.3 is a complete sentence ("...then click the 'Open serial port' (or equivalent) button to
  see the current detection result of the sensor in the tool's output area"). In EN the sentence is split into a
  fragment; same content. V1.04 same.
- **4.2** (p. 6-7): same text as EN and V1.04 (default SN 12345678, three zones). The figures are the EN figures (tool
  v1.2.0.15, firmware v1.1.0, see [section 4](#4-figures-compared)); V1.04 shows tool v1.3.0.1, firmware v1.1.1.
- **4.3 Table 4-2** (p. 8), "explanation of the host tool interface parameters". CN 1.3 has 10 rows:

  | Parameter (CN 1.3) | Range CN 1.3 | Range EN | Range V1.04 |
  | --- | --- | --- | --- |
  | minimum detection distance | **0~11.20 m** | 0~8.4 m | 0~8.4 m |
  | maximum detection distance | **0~11.20 m** | 0~8.4 m | 0~8.4 m |
  | status reporting frequency | 0.5~8 Hz | 0.5~8 Hz | 0.5~8 Hz |
  | distance reporting frequency | 0.5~8 Hz | 0.5~8 Hz | 0.5~8 Hz |
  | response speed | normal/fast | Normal/Fast | Normal/Fast |
  | no-one reporting time | **0~120 s** | 10~120 s | 10~120 s |
  | trigger threshold | 10~95 dB, "distance gates 0~7" | 10~95 dB, gates 0-7 | 10~95 dB, gates 0~15 |
  | trigger SNR threshold | **5~63 dB, "distance gates 8~15"** | not listed | not listed (no SNR) |
  | hold threshold | 10~95 dB, gates 0~7 | 10~95 dB, gates 0-7 | 10~95 dB, gates 0~15 |
  | hold SNR threshold | **5~63 dB, gates 8~15** | not listed | not listed (no SNR) |

  The SNR rows read: "relative SNR threshold of distance gates 8~15 for the change from no-one to someone" and "relative
  SNR threshold of distance gates 8~15 for detecting human micro-motion and keeping the someone state". CN 1.3's 0~11.20
  m matches the 11.20 shown in the Figure 4-2(b) screenshot (16 gates × 0.7 m); EN's and V1.04's 0~8.4 m do not. The
  response speed function reads "reaction speed from no-one to someone in the detection area of the sensor", as in
  V1.04.
- **4.3 "Reset" button** (p. 7): "click the 'Reset' button and the host tool sends the default
  parameters to the sensor". Same as EN 4.3 and V1.04 4.3. CN 1.3 has no second, conflicting "Reset"
  description, because it has no section "Parameter configuration operations".
- **No "Parameter configuration operations" section and no "Generate automatic threshold" section.** EN 4.4/4.5 and
  V1.04 4.4/4.5 describe "Read/Write sensor settings", "Reset", "Save current configuration" (to appConfig.xml) and the
  automatic threshold window (trigger/hold generation coefficients, scan time). None of this is in CN 1.3, and its tool
  screenshots have no "Generate automatic thresholds" or "Save current configuration" buttons.
- **4.4 Target information** (p. 8-10; EN 4.6, V1.04 4.6):
  - Zones: "can be divided into four zones ... a target result display zone; b function button zone; c real-time data
    display zone; d data saving operation zone". Four zones, consistent with the figure and Table 4-3. EN and V1.04 say
    "four" but list five (adding "real-time energy value display" and splitting distance/state).
  - Figure reference: text says "as shown in Figure 4-4" and the caption is "Figure 4-4 host
    'Target information' page", consistent. EN and V1.04 cite 4-4 but caption it 4-5.
  - **Table 4-3** (p. 9) has zones a-d only: a = "coloured lamp icon" and "target information text box", b =
    "Playback/Stop" and "Start/Stop" toggle buttons, c = "Distance VS time" chart, d = "save data". It has **no "power
    vs distance gate" (energy per gate) row**, which EN has (with an empty zone cell) and V1.04 has as zone c. The text
    box description is "shows whether there is a human target and its motion state, and the straight-line distance
    between the human and the sensor (m)"; V1.04 adds "the estimated average working current (mA)".
  - Lamp colours (all three): green no one, red someone, blue someone present and stationary ("blue means someone is
    present and the body is stationary").
  - Step lists (p. 9-10): same steps as EN and V1.04. CN 1.3 introduces each list with a sentence ("the steps to view
    ... with the host tool are") instead of EN's/V1.04's bold sub-headings. "Save data" step 2 says "the data saving
    controls in zone d", which is consistent in CN 1.3 (zone d = save data); in V1.04 the same "zone d" wording
    conflicts with its zone e.
- **4.5 Update firmware** (p. 10; EN 4.7, V1.04 4.7): same four steps and closing sentence. The button is "flash"
  (EN "Burn"). Figure "Figure 4-5 host firmware upgrade page" is the EN image (tool v1.2.0.15, "bin file size: 47672
  byte", "checksum: 0x004377ed", "download progress: 18.53%"); the text reference "Figure 4-5" matches
  the caption. V1.04 shows tool v1.3.0.1 with 50800 bytes, 0x00489bed, 27.72% (captioned 4-6). See also
  [hlk-ld2410s-firmware-update-zh.md](hlk-ld2410s-firmware-update-zh.md).

#### 3.6. Section 5 (communication protocol)

V1.04 has no protocol chapter; everything below is compared with EN section 7 only. CN 1.3 tables are numbered 5-1 to
5-4, which matches its chapter 5 (EN uses the same numbers in chapter 7).

- **Missing heading 5.1** (p. 11). The procedure list is printed as "1. enter command mode; 2. configure-parameter /
  get-parameter commands; 5.1. 3. exit command mode": the heading number 5.1 is attached to item 3 and there is no 5.1
  title. EN has "7.1. Use commands to set parameters" as a heading with the three items under it.
- **Intro** (p. 11): "the default baud rate of the sensor serial port is 115200, 1 stop bit, no parity bit"; "data
  communication uses little-endian format". Same as EN.
- **Table 5-1 report format** (p. 11): "F4 F3 F2 F1 | 2 bytes | 1 byte (0/1 means no one; 2/3 means someone) | 2 bytes
  (unit: cm) | 34 bytes | F8 F7 F6 F5" (header, 2-byte length, 1-byte target state, 2-byte distance, 34 reserved bytes,
  tail). Same as EN.
- **5.3.1 read firmware version 0x0000** (p. 11): same frames as EN, ACK `FD FC FB FA 0E 00 00 01 00 00 00 80 00 00 01
  00 01 00 00 00 04 03 02 01` (device type, printed "device model", 00 00 00 80, version type, printed "version model",
  00 00, major 01 00, minor 01 00, patch 00 00).
- **5.3.2 enable configuration 0x00FF** (p. 12): same frames as EN (ACK protocol version `03 00`, buffer size `80 00`,
  while the text says "2-byte protocol version (0x0001)"). Differences: the ACK status column
  is named "enable succeeded" (EN "Enable"), and the "Send data:" label is printed above the
  send table (EN prints the table above the label).
- **5.3.3 end configuration 0x00FE** (p. 12): **the frames are in the right order in CN 1.3.** Send: `FD FC FB FA 02 00
  FE 00 04 03 02 01`; ACK: `FD FC FB FA 04 00 FE 01 00 00 04 03 02 01`. EN has the two frames swapped (send frame with
  `FE 01` and an ACK field, ACK frame with `FE 00`).
- **5.3.4 write serial number 0x0010, 5.3.5 read serial number 0x0011** (p. 12-13): same frames as EN (SN example
  12345678 = `31 32 33 34 35 36 37 38`).
- **5.3.6 write general parameters 0x7000** (p. 13): same example frame as EN (length `26 00`; words 05 = 12, 0A = 0,
  06 = 40, 02 = 5, 0C = 5, 0B = 5). Field names: "farthest detection distance gate", "nearest detection distance
  gate", "no-one delay time (s)", "status reporting frequency", "distance reporting frequency", "response speed".
- **Table 5-2** (p. 14), titled "definition of general parameter words and value ranges" (in the Chinese,
  one character of "parameter" is missing): same content as EN, including the same errors: "trigger refresh rate 0B"
  and "response speed 0B", no word 02; "hold refresh rate 0C"; ranges 05 1~16, 0A 0~16, "no-one delay time 06 10 ~
  120 s" (while CN 1.3 Table 4-2 gives 0~120 s), refresh rates "0.5 ~ 8 (0.5 step)", response speed "5 (normal) / 10
  (fast)".
- **5.3.7 read general parameters 0x7100** (p. 14): same as EN, including "return value: (4-byte parameter word) * N"
  (should be "parameter value") and the ACK length `1A 00`.
- **5.3.8 write thresholds 0x7200** (p. 14-15): "this command configures the trigger and hold threshold parameters of
  distance gates 0~7 of the sensor". Same frame as EN (length `62 00`), including the same inconsistency: the example
  text says gate 2 trigger = 34 ("distance gate 2 trigger threshold = 34") but the frame sends `02 00 2E` (46). Table
  5-3: words 0~7 trigger, 8~15 hold, same as EN.
- **5.3.9 read thresholds 0x7300** (p. 15-16): same frames as EN (ACK length `44 00`, gate 2 trigger `22` = 34).
- **5.3.10 write SNR 0x7400** (p. 16-17): "this command configures the trigger and hold SNR parameters of the sensor".
  Same frame as EN (trigger SNR 15 = `0F`, hold SNR 9 = `09` for gates 8-15). Table 5-4: "trigger SNR (distance gates
  8~15) 0~7", "hold SNR (distance gates 8~15) 8~15", same as EN.
- **5.3.11 read SNR 0x7500** (p. 17-18): same frames as EN. In the ACK header row CN 1.3 prints a stray ordinal
  character (meaning "No.") before "trigger SNR" for gate 12, and names the ACK columns "trigger SNR"/"hold SNR"; EN's
  ACK field names say "Trigger threshold"/"Holding threshold".

#### 3.7. Sections 6-9 (installation, dimensions, precautions)

- **6 Installation and detection range** (p. 19; EN 8, V1.04 5): same text as EN 8 and V1.04 5 ("a cone of 8 m in the
  normal direction and ±60° horizontally and vertically"; height 1.5~2 m). Figure numbers 6-1, 6-2, 6-3 (V1.04 5-1 to
  5-3). Figures 6-1 and 6-2 are the V1.04 images (identical files; EN uses different files of the same drawings);
  Figure 6-3 is the same image as in EN.
- **7 Mechanical dimensions** (p. 20; EN 9, V1.04 6): "board thickness 1.2 mm, tolerance ±10%". Same as both. Figure 7-1
  is the V1.04 image.
- **8 Installation instructions** (p. 21; EN 10, V1.04 7) and **9 Precautions** (p. 22; EN 11, V1.04 8): same content as
  both (radome guide "Millimeter-wave sensor radome design guide_Hi-Link", supply 3.0 V~3.6 V and no ripple peak within
  100 kHz, maximum radial distance 8 m, ranging error ±0.35 m, target disappearance delay).

#### 3.8. Section 10 (version history)

CN 1.3 (p. 23):

| Version | Date | Change |
| --- | --- | --- |
| 1.00 | 2023/10/12 | First edition |
| 1.1 | 2023/10/21 | Modified the description of some parameters |
| 1.2 | 2023/10/31 | Modified the incorrect description of the connection diagram |
| 1.3 | 2023/11/29 | Modified the motion distance description |

- EN has the first three rows (same dates and changes) and no 1.3 row.
- V1.04 numbers the same history differently: 1.00 (2023/10/12), **1.01** (2023/10/21, same change as CN 1.3's 1.1),
  **1.02 (2023/12/8)** "modified the incorrect description of the connection diagram, modified the description of the
  motion distance" (the CN 1.3 entries 1.2 and 1.3 merged, with a later date), then 1.03 (2024/01/18) and 1.04
  (2024/08/23). CN 1.3's 1.2 (2023/10/31) and 1.3 (2023/11/29) dates do not appear in V1.04.

#### 3.9. Important statement and contact page

- **Important statement** (p. 24): same text as the EN "Statement" and the V1.04 "Important statement".
- CN 1.3 has **no "Technical support and contact way" page** (EN has one, V1.04 does not).

### 4. Figures compared

Images were compared by extracting them from the three PDFs; "same" means the same embedded image (identical or
near-identical pixels), not only the same subject.

| CN 1.3 figure (page) | Content | Same image as |
| --- | --- | --- |
| Cover (PDF p. 1) | Hi-Link logo, module photo | V1.04 cover (EN uses a different image) |
| Power screenshots (p. 2-3) | tool v1.2.0.14, firmware v0.9.3, 349 / 446 / 45 uA | EN (V1.04 has a table instead) |
| 3-1 (a), (b) (p. 4) | module front and back photos | (a) EN and V1.04; (b) V1.04 |
| 4-1 (p. 5) | wiring to USB-TTL adapter | EN and V1.04 |
| 4-2 (a), (b) (p. 6) | tool v1.2.0.15, firmware v1.1.0; (a) defaults 48/42/36/34/32/31/31/31 trigger, SNR 11, hold 45/42/36/33/32/28/28/28, SNR 10; (b) read values 50/46/34/32×5, SNR 15, hold 50/41/31/29×5, SNR 9, max distance 11.20 m | EN (V1.04: tool v1.3.0.1, 16 thresholds, no SNR) |
| 4-3 (p. 7) | "parameters read successfully" pop-up | EN |
| 4-4 (p. 8) | target information page, zones a-d, tool v1.2.0.15 | EN Figure 4-5 (V1.04 Figure 4-5 has zones a-e and a "Power VS distance gate" chart) |
| 4-5 (p. 10) | firmware upgrade page, tool v1.2.0.15, 47672 byte, 0x004377ed, 18.53% | EN Figure 4-5 (V1.04 Figure 4-6: tool v1.3.0.1, 50800 byte, 0x00489bed, 27.72%) |
| 6-1, 6-2, 6-3 (p. 19) | orientation, wall-mount range (8 m), polar range chart | V1.04 5-1 to 5-3 |
| 7-1 (p. 20) | mechanical dimensions | V1.04 6-1 |

CN 1.3 has no threshold generation window (EN "Pic 4-4", V1.04 Figure 4-4).

### 5. Summary

- CN 1.3 is the Chinese V1.3 of 2023-11-29 for the **old firmware (1.0.x/1.1.0) protocol**: thresholds for gates
  0-7, SNR for gates 8-15, commands 0x7000-0x7500, no automatic threshold, no energy output. Of the Chinese user
  manuals in this folder, it is the only one with a protocol chapter.
- Compared with EN (printed V1.2): CN 1.3 has the V1.3 history row; swaps the 8 m / 10 m moving distance between
  overview and feature list; gives 0~11.20 m distance ranges, 0~120 s no-one time and the two SNR rows in Table 4-2;
  lacks EN 4.4 (configuration operations), 4.5 (automatic threshold), the duplicate sections 5-6 and the contact page;
  has a consistent four-zone target information page without the energy row; has the 0x00FE frames in the right order;
  misses the 5.1 heading. The protocol bytes are otherwise identical, including EN's errors (Table 5-2 word 0B twice,
  0x7100 length 1A, gate 2 value 34 vs 2E).
- Compared with V1.04: V1.04 drops the protocol chapter and the SNR thresholds, uses thresholds for all 16 gates,
  limits distances to 0~8.4 m, replaces the power screenshots with a table, adds configuration operations and
  automatic thresholds, adds the energy chart and estimated current to the target information page, shows tool
  v1.3.0.1 / firmware v1.1.1, and renumbers the version history (CN 1.3's 1.1-1.3 become 1.01-1.02).
