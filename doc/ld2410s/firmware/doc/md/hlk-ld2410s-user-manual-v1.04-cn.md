# HLK-LD2410S Low-Power Human Presence Sensing Module — User manual (V1.04, Chinese edition)

| | |
| --- | --- |
| Title (as printed) | HLK-LD2410S 低功耗人体存在感应模组用户手册 (HLK-LD2410S low-power human presence sensing module user manual) |
| Vendor | 深圳市海凌科电子有限公司 (Shenzhen Hi-Link Electronic Co., Ltd.) |
| Version (as printed) | V1.04 |
| Revised date (as printed) | 2024-8-23 |
| Copyright (as printed) | 版权所有@深圳市海凌科电子有限公司 (Copyright @ Shenzhen Hi-Link Electronic Co., Ltd.) |
| Source file name | `HLK-LD2410S-用户手册_V1.04  .pdf` (19 PDF pages: cover, table of contents and 17 numbered pages); stored as [HLK-LD2410S-用户手册_V1.04.pdf](../raw/HLK-LD2410S-用户手册_V1.04.pdf) |
| Downloaded | 2026-11-29 from <https://h.hlktech.com/download/HLK-LD2410S-24G/1/> |
| Product page | <https://www.hlktech.com/en/Goods-224.html> |
| sha256 | `3fc2d884ace04f86a8ea41e5c2da34f69efc0340612713b4c4f08712d792f174` (listed under the original name in [SHA256SUMS-hlktech.com-2026-11-29](../../hlk-tools/SHA256SUMS-hlktech.com-2026-11-29)) |

Translated from Chinese and converted to Markdown; content unchanged except translation and formatting. Everything in
this file is translated [translated] unless marked otherwise.

Page headers and footers ("Hi-Link", "HLK-LD2410S", "深圳市海凌科电子有限公司", "用户手册" (User manual), "第 N 页 共 17
页" (page N of 17)) were removed. Figures are replaced with a short italic description. Lines starting with
"> Note (converter):" were added by the converter and are not part of the vendor document. Terminology follows the
English conversion of manual V1.2 ([hlk-ld2410s-user-manual-v1.3.md](hlk-ld2410s-user-manual-v1.3.md)): 上位机 = host computer, 上位机工具 = host tool,
距离门 = distance gate, 触发门限 = trigger threshold, 保持门限 = hold threshold, 无人上报时间 = no-one reporting time.

> Note (converter): this V1.04 manual contains no communication protocol chapter (no serial frame formats and no
> command words). Its own version history says that V1.03 "added a description of the energy value output" and V1.04
> "added the update threshold command", but neither appears anywhere in the body of this document.

## Table of contents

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
  - [4.4. Parameter configuration operations](#44-parameter-configuration-operations)
  - [4.5. Generate automatic thresholds](#45-generate-automatic-thresholds)
  - [4.6. Target information](#46-target-information)
  - [4.7. Update firmware](#47-update-firmware)
- [5. Installation and detection range](#5-installation-and-detection-range)
- [6. Mechanical dimensions](#6-mechanical-dimensions)
- [7. Installation instructions](#7-installation-instructions)
- [8. Precautions](#8-precautions)
- [9. Version history](#9-version-history)
- [Important statement](#important-statement)
- [Differences from user manual V1.2 (converter)](#differences-from-user-manual-v12-converter)

---

*Cover: Hi-Link logo, company name "深圳市海凌科电子有限公司" (Shenzhen Hi-Link Electronic Co., Ltd.), title
"HLK-LD2410S 低功耗人体存在感应模组用户手册" (low-power human presence sensing module user manual), and a photo of the
module (blue PCB with two gold patch antennas, the radar chip in the middle and a 5-pin header labelled 3V3, GND, OT1,
RX, OT2). Bottom line: "Version: V1.04  Revised date: 2024-8-23  Copyright @ Shenzhen Hi-Link Electronic Co.,
Ltd."*

## Contents (vendor table of contents, as printed)

```text
1. HLK-LD2410S overview ...................................... 1
2. System description ........................................ 2
3. Hardware description ...................................... 4
   3.1. Hardware LD2410S ..................................... 4
4. Software description ...................................... 5
   4.1. Firmware configuration ............................... 5
   4.2. Host tool description ................................ 6
   4.3. View/set parameters .................................. 7
   4.4. Parameter configuration operations ................... 8
   4.5. Generate automatic thresholds ........................ 9
   4.6. Target information ................................... 9
   4.7. Update firmware ...................................... 11
5. Installation and detection range .......................... 12
6. Mechanical dimensions ..................................... 13
7. Installation instructions ................................. 14
8. Precautions ............................................... 15
9. Version history ........................................... 16
Important statement .......................................... 17
```

## 1. HLK-LD2410S overview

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
> the no-one reporting time" has no verb; manual V1.2 has the same wording). The farthest moving-target distance is
> 8 m here, but 10 m in Table 2-1.

The main features of HLK-LD2410S are:

- Carries a single-chip smart millimeter wave sensor SoC and intelligent algorithm firmware
- Ultra-small sensor size: 20 mm × 20 mm
- Loads a default sensing configuration, plug and play
- 24 GHz ISM band, can pass FCC, CE and SRRC (无委会, China radio regulatory committee) spectrum regulation certification
- 3.3 V power supply, supports a wide voltage range of 3.0 V ~ 3.6 V
- Average working current 0.1 mA @ 1 Hz reporting frequency
- Detection targets are moving, micro-moving and stationary human bodies
- Reports detection results in real time
- Provides a visual tool that supports configuring the detection distance interval and the target disappearance delay
  time
- Supports dividing the sensing range, fully shielding any interference outside the interval
- Close-range sensing from 0.2 m, no detection blind zone
- Farthest sensing distance for a moving human body is 8 m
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

## 2. System description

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
> spanning the two rows. "Data refresh period" is printed as "数据刷周期" (a character is missing from "数据刷新周期").
> The 10 m moving-target range differs from the 8 m given in section 1, section 5 and section 8.

### Power consumption of each parameter setting

> Note (converter): this table has a page title ("各个参数设置的功耗", power consumption of each parameter setting) but
> no table number. Distances and frequencies in the "Test content" column are printed without units (from Table 4-2
> they are m and Hz). In the PDF, the "Test item" cells are merged over rows 1-6 and rows 7-12, and the "Remark"
> column is empty.

| No. | Test item | Test content | Actual current (uA) | Remark |
| --- | --- | --- | --- | --- |
| 1 | Maximum detection distance parameter | Maximum detection distance 8.4, status and distance reporting frequency 8.0 | 635 | |
| 2 | Maximum detection distance parameter | Maximum detection distance 4.2, status and distance reporting frequency 8.0 | 634 | |
| 3 | Maximum detection distance parameter | Maximum detection distance 0.7, status and distance reporting frequency 8.0 | 644 | |
| 4 | Maximum detection distance parameter | Maximum detection distance 8.4, status and distance reporting frequency 4.0 | 370 | |
| 5 | Maximum detection distance parameter | Maximum detection distance 4.2, status and distance reporting frequency 4.0 | 368 | |
| 6 | Maximum detection distance parameter | Maximum detection distance 0.7, status and distance reporting frequency 4.0 | 354 | |
| 7 | Status & distance reporting frequency parameters | Distance reporting frequency 6, status reporting frequency 6, maximum detection distance 8.4 | 524 | |
| 8 | Status & distance reporting frequency parameters | Distance reporting frequency 3, status reporting frequency 6, maximum detection distance 8.4 | 329 | |
| 9 | Status & distance reporting frequency parameters | Distance reporting frequency 3, status reporting frequency 3, maximum detection distance 8.4 | 284 | |
| 10 | Status & distance reporting frequency parameters | Distance reporting frequency 0.5, status reporting frequency 0.5, maximum detection distance 8.4 | 68 | |
| 11 | Status & distance reporting frequency parameters | Distance reporting frequency 0.5, status reporting frequency 4, maximum detection distance 8.4 | 125 | |
| 12 | Status & distance reporting frequency parameters | Distance reporting frequency 0.5, status reporting frequency 8, maximum detection distance 8.4 | 182 | |

> Note (converter): the measured current barely depends on the maximum detection distance (rows 1-3 and 4-6), and row
> 3 (0.7) is higher than rows 1-2 (8.4, 4.2). Kept as printed.

## 3. Hardware description

### 3.1. Hardware LD2410S

Figure 3-1 shows photos of the front and back of the hardware LD2410S. The hardware LD2410S has 5 reserved pin holes
(pin header fitted at the factory), called J2, used for power supply and communication; J1 is the SWD interface, used
for flashing and debugging the MCU program.

*Figure 3-1 Front and back of the hardware LD2410S: (a) Front — the antenna side with two gold patch antennas and the
radar chip; J2 is outlined in red on the right edge with pins 1-5 labelled 3V3, GND, OT1, RX, OT2 (pin 1 at the
bottom). (b) Back — the MCU side (PUYA-marked MCU); J1 is outlined in red on the right edge with pins "Pin 1"-"4"
(silkscreen 3V3 at pin 4, CLK at pin 3, GND at pin 1).*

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

## 4. Software description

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

### 4.1. Firmware configuration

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

*Figure 4-1 Connection between the hardware LD2410S and the USB serial adapter board: photo of the LD2410S front side
with wires from its 3V3, GND, OT1 and RX pins to the pin header of a USB-to-TTL adapter board with a USB-A plug.*

Step 2. Open the Device Manager of the host computer and find the serial port number of the port the millimeter wave
sensor is on;

Step 3. Open the third-party serial port tool, select the serial port number of the millimeter wave sensor, set the
baud rate to 115200, then click the "Open serial port" (or equivalent) button; the current detection result of the
sensor can then be seen in the tool's output area.

### 4.2. Host tool description

This section describes the use of the host tool that comes with HLK-LD2410S, to help users understand the meaning of
the related parameters and how to obtain them.

*Note: the host tool and a third-party serial port tool cannot be used at the same time!*

Before using the functions of the host tool, the user should first connect HLK-LD2410S to the host tool, as follows:

Step 1. Get the host tool "HLK-LD2410S_TOOL" for HLK-LD2410S from the Hi-Link official website (link in the original);

Step 2. Connect the millimeter wave sensor and the host computer with the serial adapter board as shown in Figure 4-1;

Step 3. Open the host tool, click the "Refresh" button, select the serial port number of the millimeter wave sensor in
the "Serial port" drop-down box, confirm that "Baud rate" is 115200, then click the "Connect device" button to start
connecting the host computer and the sensor.

*Figure 4-2 HLK-LD2410S_TOOL: (a) Before device connection — screenshot of HLK-LD2410S_TOOL (v1.3.0.1) with three red
boxes: zone 1 (bottom left: Serial port COM12, Baud rate 115200, "Refresh" and "Connect device" buttons), zone 2 (top
left: "Parameter view/settings", "Target information", "Update firmware" buttons) and zone 3 (the parameter page).
Zone 3 fields: Minimum detection distance (m): 0; Maximum detection distance (m): 8.4; Status reporting frequency: 4.0;
Distance reporting frequency: 0.5; Response speed: Normal (selected) / Fast; No-one reporting time (s): 40; "Trigger
threshold (10~95dB)" gates 00-15: 48, 42, 36, 34, 32, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31; "Hold threshold
(10~95dB)" gates 00-15: 45, 42, 36, 33, 32, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28; buttons "Read sensor
settings", "Write sensor settings", "Generate automatic thresholds", "Save current configuration", "Reset". (b) After
device connection — the same page with the same values, the button now reads "Disconnect device", and zone 1 shows
"Version: v1.1.1" and "SN:12345678".*

As shown in Figure 4-2(a), the host tool window can be divided into 3 zones: the device operation zone (Zone1), the
function button zone (Zone2) and the function page zone (Zone3).

After the host tool has connected to the millimeter wave sensor, Zone1 shows the sensor's firmware version number and
its SN (Serial Number; the default serial number of the sensor is 12345678), and the "Parameter view/settings"
function page shows the current parameter values of the millimeter wave sensor, as shown in Figure 4-2(b).

### 4.3. View/set parameters

The "Parameter view/settings" page of the host tool is shown in Figure 4-3. It lets the user view the current
parameters of the millimeter wave sensor and change selected parameters to meet the needs of a specific application.

The steps to read the millimeter wave sensor parameters with the host tool are:

After connecting HLK-LD2410S to the host tool, click the "Read sensor settings" button on the "Parameter
view/settings" function page; a "Parameters read successfully" prompt window pops up and all current parameter values
of the millimeter wave sensor are shown; click "OK" to close the prompt window.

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

> Note (converter): here "Reset" sends the defaults to the sensor directly, but section 4.4 ("Reset parameter
> configuration") says "Reset" only fills in the defaults in the tool and "Write sensor settings" must then be
> clicked. Kept as printed.

The parameters of the host tool's "Parameter view/settings" page are explained in Table 4-2.

**Table 4-2 Parameters of the host tool page**

| Parameter name | Parameter function | Parameter range | Unit |
| --- | --- | --- | --- |
| Minimum detection distance | Minimum effective detection distance of the sensor | 0~8.4 | m |
| Maximum detection distance | Maximum effective detection distance of the sensor | 0~8.4 | m |
| Status reporting frequency | Frequency at which the sensor reports the someone/no-one state | 0.5~8 | Hz |
| Distance reporting frequency | Frequency at which the sensor reports the target distance while someone is present | 0.5~8 | Hz |
| Response speed | Reaction speed from no-one to someone in the sensor's detection area | Normal/Fast | - |
| No-one reporting time | Delay needed for the target state reported by the sensor to change from someone to no-one | 10~120 | s |
| Trigger threshold | Absolute threshold of the energy value of distance gates 0~15 for the change from no-one to someone | 10~95 | dB |
| Hold threshold | Absolute threshold of the energy value of distance gates 0~15 for detecting human micro-motion and keeping the someone state | 10~95 | dB |

### 4.4. Parameter configuration operations

The parameter configuration operations are "Read sensor settings", "Write sensor settings", "Reset" and "Save current
configuration"; their steps are described below.

**Read sensor settings**

After connecting HLK-LD2410S to the host tool, on the "Parameter view/settings" function page click the "Read sensor
settings" button; a "Parameters read successfully" prompt window pops up; click "OK" to close it, and the host tool
shows the latest parameters.

**Write sensor settings**

Step 1. After connecting HLK-LD2410S to the host tool, on the "Parameter view/settings" function page enter new values
for all parameters that need to be changed;

Step 2. Click the "Write sensor settings" button; the host tool writes the parameter values shown on the page to the
sensor; on success a "Parameters written successfully" prompt window pops up; click "OK" to finish the parameter
setting.

Reset parameter configuration

Step 1. After connecting HLK-LD2410S to the host tool, on the "Parameter view/settings" function page click the
"Reset" button; the host tool resets all configuration parameters to their default values;

Step 2. Click the "Write sensor settings" button to complete the parameter reset; on success a "Parameters written
successfully" prompt window pops up; click "OK" to finish the parameter setting, and the host tool shows the latest
parameters.

> Note (converter): "Reset parameter configuration" is printed in plain text, while the other three operation titles
> in this section are bold.

**Save current configuration**

Step 1. After connecting HLK-LD2410S to the host tool, on the "Parameter view/settings" function page click the "Save
current configuration" button; the host tool saves the current parameter configuration to the file appConfig.xml in
the same directory as the application file;

Step 2. When the host tool is closed and opened again, it reads the configuration from the xml file and shows it on the
"Parameter view/settings" function page.

### 4.5. Generate automatic thresholds

The steps to generate automatic thresholds with the host tool are:

Step 1. After connecting HLK-LD2410S to the host tool, on the "Parameter view/settings" function page click the
"Generate automatic thresholds" button; the "Threshold generation" window shown in Figure 4-3 pops up;

Step 2. Enter the trigger/hold threshold generation coefficients and the scan time, then click the "Start/Stop" toggle
button to generate the thresholds; the progress bar at the bottom of the window shows the generation progress in real
time. During the whole threshold generation, make sure that no one is in the detection range;

Step 3. When threshold generation is complete, the text "Threshold generation successful" is shown in the lower left
corner of the window; after closing the "Threshold generation" window, the generated automatic thresholds can be seen
in the trigger/hold threshold area of the "Parameter view/settings" function page.

*Figure 4-4 Threshold generation window: a small window titled "Threshold generation" with the fields "Trigger
threshold generation coefficient (dB): 2", "Hold threshold generation coefficient (dB): 1", "Scan time (s): 120", a
progress bar, "Generation progress: 5%" and a "Stop" button.*

> Note (converter): the text refers to this window as "Figure 4-3", but its caption is "Figure 4-4" (Figure 4-3 is
> the read-parameters page). The section does not say what the coefficients mean or how the thresholds are computed.

### 4.6. Target information

The "Target information" page of the host tool shows the human sensing detection result and real-time data, and
provides operations for saving the detection data of the millimeter wave sensor.

As shown in Figure 4-4, the function page of the "Target information" page can be divided into four zones:

- a Target result display zone;
- b Function button zone;
- c Real-time energy value display zone;
- d Real-time distance/state information display zone;
- e Data saving operation zone

> Note (converter): the text says "four zones" but lists five (a-e), and refers to "Figure 4-4", while the figure
> caption is "Figure 4-5". The list is printed in two columns (a, b, c on the left; d, e on the right).

*Figure 4-5 Host "Target information" page: screenshot of HLK-LD2410S_TOOL (v1.3.0.1) with red boxes a-e. Box a: a red
lamp icon and the text "Target state: someone present", "Target distance: 0.35 m", "Estimated average working current
(current configuration): 0.05535 mA". Box b: "Playback" (greyed) and "Stop" buttons. Box c: chart "Power VS distance
gate" with y axis "dB" 0-100 and x axis distance gates 0-15; a green curve (legend "Energy value"), a red curve
(legend "Trigger threshold") and a yellow curve (legend "Hold threshold"), legend note "0.7 m/distance gate"; the
energy curve stays at or below the thresholds after gate 2. Box d: chart "Distance VS time" with y axis "Distance (m)"
0.0, 2.1, 4.2, 6.3, 8.4 and x axis "Time (s)" T0-60 to T0, a green-then-red state bar at the top and a red distance
line near 0 at the bottom. Box e: "Save data" check box, the path
"D:\HLK_Project\HLK-LD2410S\上位机工具\HLK-LD2410S_TOOL_13..." (上位机工具 = host tool) and a "Select path" button. Left
side: Serial port COM12, Baud rate 115200, "Refresh" and "Disconnect device" buttons, "Version: v1.1.1",
"SN:12345678".*

> Note (converter): the legend says 0.7 m per distance gate. With 16 gates (0-15) this would reach 11.2 m, while the
> maximum detection distance range in Table 4-2 is 0~8.4 m (12 gates × 0.7 m). The document does not explain this.

The zones of the "Target information" function page are described in Table 4-3.

**Table 4-3 Functions of the zones of the "Target information" page**

| Page zone | | Function | Description |
| --- | --- | --- | --- |
| a | Colored lamp icon | The lamp color shows the moving/micro-moving/no-one situation of a human target in the detection area | Green means no one;<br>Red means someone present;<br>Blue means someone present and the body is stationary. |
| a | Target information text box | Shows the detected target information | Shows whether there is a human target and its motion state, the straight-line distance between the human and the sensor (m), and the estimated average working current (mA) in the current state. |
| b | "Playback/Stop" toggle button | Plays back / stops showing the specified detection data | This button can be clicked when the "Start/Stop" toggle button shows "Start"; otherwise it is grey and cannot be clicked. |
| b | "Start/Stop" toggle button | Starts/pauses the sensor's human presence sensing detection | - |
| c | "Power VS distance gate" real-time detection data display | Shows in real time the energy value and threshold information of each distance gate in the detection range | - |
| d | "Distance VS time" real-time detection data display | Shows the someone/no-one information detected by the sensor in the last 60 seconds and the distance information of the detected human target | The colored progress bar above the chart shows in real time whether someone is in the detection area: green means no one, red means someone present; blue means someone present and the body is stationary.<br>The red curve at the bottom of the chart shows the history of the straight-line distance between the target and the sensor over the last 60 s. |
| e | Save data | Lets the user choose whether to save the detection data and set the save path of the detection data | This zone can only be operated when the "Start/Stop" button in zone b shows "Start";<br>After ticking the "Data save" option, the save path of the detection data can be chosen with the "Select path" button; if no save path is chosen, the detection data is saved in the directory of the host software. |

> Note (converter): in the PDF, the "Page zone" letters a and b each span two merged rows. The description of zone e
> says "Data save" ("数据保存") while the check box in Figure 4-5 and in the steps below is "Save data" ("保存数据").

The "Target information" function page lets the user view, save and play back detection data; the steps are described
below.

**View detection data**

Step 1. After connecting HLK-LD2410S to the host tool, click the "Target information" button to switch to that
function page; the host tool then automatically starts the detection function of the millimeter wave sensor, the
"Start/Stop" toggle button in zone b of the page shows "Stop", and zones a and c of the page start showing the target
information in real time;

Step 2. Click the "Start/Stop" toggle button again to pause the detection of the millimeter wave sensor.

**Save detection data**

Step 1. After connecting HLK-LD2410S to the host tool, click the "Target information" button to switch to that
function page; the host tool then automatically starts the detection function of the millimeter wave sensor;

Step 2. Click the "Start/Stop" toggle button to stop the detection function of the sensor; the button text changes to
"Start", and the data saving controls in zone d become operable;

Step 3. Tick the check box in front of "Save data" to turn on data saving;

Step 4 (optional). Click the "Select path" button and choose a path for saving the detection data.

> Note (converter): step 2 calls the data saving controls "zone d", but in Figure 4-5 and Table 4-3 they are zone e.
> Kept as printed.

**Play back detection data**

Step 1. After connecting HLK-LD2410S to the host tool, click the "Target information" button to switch to that
function page; the host tool then automatically starts the detection function of the sensor;

Step 2. Click the "Start/Stop" toggle button to stop the detection function of the sensor; the button text changes to
"Start", and the "Playback/Stop" button becomes clickable;

Step 3. Click the "Playback/Stop" button and choose the path of the detection data to play back; the host tool's
function page then starts playing the detection data, and the text of the "Playback/Stop" button changes to "Stop";

Step 4 (optional). Click the "Playback/Stop" toggle button to stop the data playback; the user can also wait for the
playback to finish before doing other operations.

### 4.7. Update firmware

The host "Update firmware" page is shown in Figure 4-5. The steps to update the millimeter wave sensor firmware with
the host tool are:

Step 1. After connecting HLK-LD2410S to the host tool, click the "Update firmware" function button to switch to that
function page;

Step 2. Click the "Get firmware information" button; the ID information and firmware information of the current
device are shown below the button and on the right;

Step 3. Click the "Select bin file path" button and choose the required .bin file;

Step 4. Click the "Flash" button to start updating the firmware; the message box on the right shows the download
result in real time, and the bin file information and the current download progress are shown below it.

*Figure 4-6 Host firmware upgrade page: screenshot of HLK-LD2410S_TOOL (v1.3.0.1) on the "Update firmware" page. Left
panel: "Get firmware information" button, "Currently running firmware: App0", "Device ID: 0x41503430", "Select bin
file path" and "Flash" buttons, and a (blurred) file path box. Right panel: "Clear messages" button and the log "Start
getting firmware information", "Device ID: 0x41503430", "Downloading. . . ."; below it "bin file size: 50800 byte",
"Checksum: 0x00489bed", "Download progress: 27.72%" with a progress bar. Left side: Serial port COM12, Baud rate
115200, "Refresh" and (greyed) "Connect device" buttons.*

> Note (converter): the text refers to "Figure 4-5", but the caption of this figure is "Figure 4-6".

After a successful firmware upgrade, the page's message box shows "Download succeeded!". When the firmware upgrade
fails, the message box shows the corresponding error message.

## 5. Installation and detection range

The recommended installation method for HLK-LD2410S is wall mounting. When wall mounted, the orientation of the
millimeter wave sensor is as shown in Figure 5-1, where the X axis direction is 0°, the Z axis direction is 90°, and the
Y axis is perpendicular to the X-Z plane (also called the normal direction).

*Figure 5-1 Sensor orientation diagram: the module standing upright with the pin header on top, a green X-Z plane and a
pink X-Y plane drawn through it, the X axis pointing left along the board, the Z axis pointing up and the Y axis
pointing out of the board (normal direction), origin O at the radar chip.*

The recommended wall mounting height is 1.5~2 m. In this case the maximum motion sensing range of HLK-LD2410S with the
default configuration is a cone-shaped space of 8 m in the normal direction with an angle of ±60° in the horizontal and
pitch directions, as shown in Figure 5-2.

*Figure 5-2 HLK-LD2410S detection range diagram (wall mounted): side view of a "Wall" with the "Millimeter wave
sensor" mounted at "Height 1.5 ~ 2 m" and a cone-shaped beam towards a walking person; floor length marked 8 m.*

With a wall mounting height of 1.5 m, the detection range of HLK-LD2410S for stationary, micro-moving and moving human
bodies in each direction is shown in Figure 5-3.

*Figure 5-3 Wall mounting sensing range: polar chart (0° straight ahead, -180° to 180°, rings 0, 2, 4, 6, 8 m) with
three curves: "Stationary" (blue, about 3-4 m, roughly -60° to 60°), "Micro-motion" (orange, about 6-7 m, roughly -60°
to 60°) and "Moving" (grey, about 8 m, roughly -60° to 60°).*

## 6. Mechanical dimensions

Figure 6-1 shows the mechanical dimensions of the hardware LD2410S; all units are mm. The board thickness of LD2410S is
1.2 mm, tolerance ±10%.

*Figure 6-1 Hardware LD2410S mechanical dimensions: PCB drawings "TOP layer" and "Bottom layer", each 20.00 × 20.00.
On the top layer, five header holes along the right edge, the first 1.62 from the top edge and then spaced 2.54 apart;
on the bottom layer, four holes along the right edge, the first 1.54 from the top edge and then spaced 2.54 apart.
Note under the drawings: "Unit: millimeter".*

## 7. Installation instructions

**Millimeter wave sensor housing requirements**

If the millimeter wave sensor needs a housing, the housing must have good wave transmission in the 24 GHz band and must
not contain metal or materials that shield electromagnetic waves. For more precautions, see the "Millimeter wave sensor
radome design guide_Hi-Link" (《毫米波传感器天线罩设计指南_海凌科》, link in the original).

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

## 8. Precautions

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

## 9. Version history

| Version | Date | Changes |
| --- | --- | --- |
| 1.00 | 2023/10/12 | First edition |
| 1.01 | 2023/10/21 | Modified the description of some parameters |
| 1.02 | 2023/12/8 | Modified the incorrect description of the connection diagram, modified the description of the motion distance |
| 1.03 | 2024/01/18 | Added a description of the energy value output, updated the host computer pictures |
| 1.04 | 2024/08/23 | Added the update threshold command |

> Note (converter): the entries for 1.03 ("energy value output") and 1.04 ("update threshold command") have no
> matching content in this document (see the note at the top). Manual V1.2 lists "1.2, 2023/10/31, Modify the
> connection graph error description", while here the connection diagram fix is in 1.02 dated 2023/12/8.

## Important statement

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

## Differences from user manual V1.2 (converter)

Compared with the English user manual V1.2 (2023-10-31), converted in [hlk-ld2410s-user-manual-v1.3.md](hlk-ld2410s-user-manual-v1.3.md):

- **Communication protocol removed.** V1.2 has section 7 (frame formats and commands 0x0000, 0x00FF, 0x00FE, 0x0010,
  0x0011, 0x7000/0x7100 general parameters, 0x7200/0x7300 thresholds, 0x7400/0x7500 SNR). V1.04 has no protocol
  section at all. It therefore says nothing about the reported data frame, minimal/standard reports, output modes,
  energy value output frames, the automatic threshold command 0x0009 or any "update threshold" command, even though its
  version history claims the energy value output (1.03) and the update threshold command (1.04) were added.
- **Duplicated chapters removed.** V1.2 repeats installation/detection range and mechanical dimensions as sections 8
  and 9 and numbers the rest 10-12; V1.04 has one copy and numbers the chapters 1-9. The "Technical support and contact
  way" section of V1.2 is not present in V1.04.
- **Thresholds for all 16 gates in dB.** V1.2 Table 4-2 gives trigger/hold thresholds for distance gates 0-7 only, and
  its tool shows separate trigger/hold SNR thresholds (5~63 dB) for gates 8-15. V1.04 Table 4-2 gives trigger and hold
  thresholds for gates 0~15, all in the range 10~95 dB, and the tool (v1.3.0.1) shows 16 threshold fields of each kind
  with no SNR fields.
- **Default thresholds shown in the tool:** trigger 48, 42, 36, 34, 32, 31 and then 31 for gates 6-15; hold 45, 42,
  36, 33, 32, 28 and then 28 for gates 6-15. Gates 0-7 match the V1.2 Figure 4-2(a) values; gates 8-15 replace V1.2's
  SNR values 11 (trigger) / 10 (hold).
- **Energy values in the tool.** V1.04 Table 4-3 has zone c "Power VS distance gate" (energy value per gate against the
  trigger and hold threshold curves, 0.7 m per distance gate); in V1.2 this row had no zone letter and was not in the
  screenshot. The target information text box now also shows the estimated average working current (mA). The zone list
  and Table 4-3 now both use a-e (V1.2 mixed a-d and a-e).
- **Tool and firmware versions in screenshots:** HLK-LD2410S_TOOL v1.3.0.1 and firmware "v1.1.1" (V1.2: tool v1.2.0.15
  and firmware "v1.1.0"). Firmware update screenshot: bin file 50800 byte, checksum 0x00489bed (V1.2: 47672 byte,
  0x004377ed). Default parameters in the screenshot: maximum detection distance 8.4 m, status reporting 4.0, distance
  reporting 0.5, response speed Normal, no-one reporting time 40 s (V1.2 Figure 4-2(b) showed 11.20 m).
- **Power consumption section rewritten.** V1.2 shows three tool/power-meter screenshots (averages 45, 349 and 446 uA).
  V1.04 has a 12-row table of measured currents (68 to 644 uA) for different maximum detection distances and
  status/distance reporting frequencies.
- **Unchanged ranges:** minimum/maximum detection distance 0~8.4 m, status/distance reporting frequency 0.5~8 Hz,
  response speed Normal/Fast, no-one reporting time 10~120 s, threshold range 10~95 dB, Table 2-1 values (including
  10 m moving range and data refresh period 1/40/60 s).
- **Text corrections:** the farthest moving distance in section 1 is now 8 m (V1.2: 10 m; Table 2-1 still says 10 m);
  Table 3-2 pins are labelled J2Pin1-J2Pin5 (V1.2: J1Pin1-J1Pin5); the feature list says "IAP online upgrade" (V1.2:
  "API"); the step 3 sentence of section 4.1 is complete.
- **Factory reset:** both versions describe only the host tool's "Reset" button, with the same contradiction between
  section 4.3 (sends defaults directly) and section 4.4 (fills defaults, then "Write sensor settings" is needed). No
  factory reset command is described in V1.04.
- **Version history:** V1.04 lists 1.00-1.04 (1.02 = 2023/12/8); V1.2 lists 1.00, 1.1 and 1.2 (1.2 = 2023/10/31) for
  what appears to be the same connection diagram fix.
