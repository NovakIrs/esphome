# HLK-LD2410S Low Power Human Presence Sensor Module — User manual

| | |
|---|---|
| Vendor | Shenzhen Hi-Link Electronic Co., Ltd. |
| Version (as printed) | V1.2 |
| Revised date (as printed) | 2023-10-31 |
| Copyright (as printed) | Copyright by @ Hi-Link Electronic Co., Ltd. |
| Source file name | `HLK-LD2410S User manual-V1.3.pdf` (37 PDF pages) |
| Source | [HLK-LD2410S_User_manual-en-V1.3.pdf](../raw/HLK-LD2410S_User_manual-en-V1.3.pdf); downloaded from the public Google Drive folder <https://drive.google.com/drive/folders/1wC8KC-DaNavNbpeVouZ1HdiBzZ9YrAcg> |

> Note (converter): the source file is named "V1.3", but the document itself says "Version: V1.2, Revised date:
> 2023-10-31", and its own version history (section 12) ends at 1.2. The content describes the older firmware
> protocol (firmware 1.1.0 in the tool screenshots): separate SNR commands 0x7400/0x7500 and trigger/hold
> thresholds for distance gates 0-7 only.

Converted to Markdown from the vendor PDF; content unchanged except formatting. Anything not in English was
translated to English and marked [translated]. Page headers and footers ("HLK-LD2410S", "Shenzhen Hi-Link
Electronic Co., Ltd", "User manual", "Page N 32 pages in total") were removed. Each figure is shown as an image,
followed by a short italic description. Lines starting with "> Note (converter):" were added by the converter and are not part of the
vendor document.

## Table of contents

- [Content (vendor table of contents, as printed)](#content-vendor-table-of-contents-as-printed)
- [1. Introduction of HLK-LD2410S](#1-introduction-of-hlk-ld2410s)
- [2. System description](#2-system-description)
- [3. Hardware description](#3-hardware-description)
  - [3.1. Hardware LD2410S](#31-hardware-ld2410s)
- [4. Software description](#4-software-description)
  - [4.1. Firmware Configuration](#41-firmware-configuration)
  - [4.2. Upper computer tool description](#42-upper-computer-tool-description)
  - [4.3. View/set parameters](#43-viewset-parameters)
  - [4.4. Parameter configuration operations](#44-parameter-configuration-operations)
  - [4.5. Generate an automatic threshold](#45-generate-an-automatic-threshold)
  - [4.6. Target information](#46-target-information)
  - [4.7. Update the firmware](#47-update-the-firmware)
- [5. Installation and testing range](#5-installation-and-testing-range)
- [6. Mechanical dimensions](#6-mechanical-dimensions)
- [7. Communication protocol](#7-communication-protocol)
  - [7.1. Use commands to set parameters](#71-use-commands-to-set-parameters)
  - [7.2. Format of reported data](#72-format-of-reported-data)
  - [7.3. Send commands and ACK](#73-send-commands-and-ack)
    - [7.3.1. Read the firmware version command](#731-read-the-firmware-version-command)
    - [7.3.2. Enable configuration command](#732-enable-configuration-command)
    - [7.3.3. End configuration command](#733-end-configuration-command)
    - [7.3.4. Write Serial number command](#734-write-serial-number-command)
    - [7.3.5. Read serial number command](#735-read-serial-number-command)
    - [7.3.6. Write generic parameter commands](#736-write-generic-parameter-commands)
    - [7.3.7. Read common parameter commands](#737-read-common-parameter-commands)
    - [7.3.8. Write threshold parameter command](#738-write-threshold-parameter-command)
    - [7.3.9. Read threshold parameter command](#739-read-threshold-parameter-command)
    - [7.3.10. Write the SNR parameter command](#7310-write-the-snr-parameter-command)
    - [7.3.11. Read the SNR parameter command](#7311-read-the-snr-parameter-command)
- [8. Installation and detection range](#8-installation-and-detection-range)
- [9. Mechanical dimensions](#9-mechanical-dimensions)
- [10. Installation instructions](#10-installation-instructions)
- [11. Precautions](#11-precautions)
- [12. Version history](#12-version-history)
- [Statement](#statement)
- [Technical support and contact way](#technical-support-and-contact-way)

---

![HLK-LD2410S module](img/user_manual/product_photo.png)

*Cover: Hi-Link logo; photo of the HLK-LD2410S module (blue PCB with two gold patch antennas, a radar chip in the
middle and a 5-pin header labelled 3V3, GND, OT1, RX, OT2).*

## Content (vendor table of contents, as printed)

> Note (converter): the printed table of contents does not match the body of the document. It lists 4.4 "Target
> information" and 4.5 "Update the firmware" (the body has 4.4 to 4.7), lists sections 5-7 twice with different
> titles, numbers the last sections 6-10 (the body uses 8-12), contains the typos "rangel" / "dimensionsl", and gives
> page "200" for 7.3.5. It is kept here as printed; use the converter's table of contents above for navigation.

```text
1. Introduction of HLK-LD2410S ............................. 1
2. System description ...................................... 3
3. Hardware description .................................... 5
   3.1. Hardware LD2410S ................................... 5
4. Software description .................................... 6
   4.1. Firmware Configuration ............................. 6
   4.2. Upper computer tool description .................... 7
   4.3. View/set parameters ................................ 8
   4.4. Target information ................................. 10
   4.5. Update the firmware ................................ 15
5. Installation and testing rangel ......................... 16
6.Mechanical dimensionsl ................................... 16
7.Communication protocol ................................... 17
   7.1. Use commands to set parameters ..................... 18
   7.2. Format of reported data ............................ 18
   7.3. Send commands and ACK .............................. 18
      7.3.1. Read the firmware version command ............. 18
      7.3.2. Enable configuration command .................. 19
      7.3.3. End configuration command ..................... 19
      7.3.4. Write Serial number command ................... 19
      7.3.5. Read serial number command .................... 200
      7.3.6. Write generic parameter commands .............. 21
      7.3.7. Read common parameter commands ................ 22
      7.3.8. Write threshold parameter command ............. 22
      7.3.9. Read threshold parameter command .............. 24
      7.3.10. Write the SNR parameter command .............. 25
      7.3.11. Read the SNR parameter command ............... 26
6. Installation and detection range ........................ 28
7. Mechanical dimensions ................................... 30
8. Installation instructions ............................... 31
9. Precautions ............................................. 32
10. Version history ........................................ 33
Statement .................................................. 33
```

## 1. Introduction of HLK-LD2410S

HLK-LD2410S is LD2410S series of battery-powered ultra-low power human presence millimeter wave sensor developed
by Hi-Link, including extremely simplified 24 GHz millimeter wave sensor hardware LD2410S and **low power** human
presence sensing intelligent algorithm firmware.

The hardware LD2410S is equipped with AIoT millimeter wave sensor, high performance 24 GHz one-and-receive antenna
and peripheral circuit; The low power intelligent human body sensing algorithm uses millimeter wave sensor distance
measurement technology and ICL1112 chip advanced proprietary radar signal processing and low power control
technology to achieve accurate perception of moving, micromotion and standing human body. The low-power human
presence sensing algorithm firmware is mainly used in indoor scenarios. It detects whether there is a moving or
fretting human body in the area in low-power mode and refreshes the detection results in real time.

The maximum sensing distance of HLK-LD2410S to the moving human body is **10 m**, and the triggering and holding
thresholds of different intervals, the human presence state, the reporting frequency of the target human distance,
and the reporting time of no one. HLK-LD2410S supports GPIO and UART interfaces, plug and play, flexibly applied to
different intelligent scenarios and end products.

> Note (converter): the maximum moving-target distance is given as 10 m here and in Table 2-1, but as 8 m in the
> feature list below, in section 8 and in section 11.

HLK-LD2410S main features are as follows:

- Equipped with single-chip smart millimeter wave sensor SoC and intelligent algorithm firmware
- Ultra-small sensor size:20 mm × 20 mm
- Loads the default sensing configuration, plug and play
- 24 GHz ISM frequency band, can be certified by FCC, CE, and non-commission spectrum regulations
- 3.3 V power supply, Supports a wide voltage range of 3.0 V to 3.6 V
- Average working current 0.1 mA@1 Hz Reporting frequency
- Detection targets are moving, micromoving and stationary human bodies
- Report detection results in real time
- Provides visualization tools for configuring detection range intervals and target disappearance delay
- Support induction range division, completely shield any interference outside the range
- Close range 0.2m sensing, no detection blind area
- The maximum sensing distance of the moving human body is 8 m
- The detection angle is large, and the horizontal covering angle is ±60° when mounting the wall
- Supports wall mounting
- Support API online upgrades

HLK-LD2410S battery-powered ultra-low power consumption human body millimeter wave sensors can detect and identify
moving, micro-moving and stationary human bodies, widely used in various AIoT scenarios, covering the following
types:

- **Smart home**

  Sensing the presence and distance of moving objects such as human body, and reporting the detection result, so
  that the main control module can intelligently control the operation of household appliances.

- **Smart Business**

  Identify the proximity or distance of the human body within the set distance interval; Light the screen in time
  to keep the device bright when the human body is present.

- **Smart security**

  Intelligent door lock, induction access control, building intercom, digital door viewer, etc.

- **Intelligent lighting**

  Recognition and perception of the human body, accurate position detection, can be used in public lighting
  equipment (induction lights, bulb lights, etc.).

## 2. System description

HLK-LD2410S is a battery-powered ultra-low-power millimeter-wave sensor based on Hi-Link's millimeter-wave sensor
chip. The sensor uses FMCW FM continuous wave, radar signal processing and built-in intelligent low-power body
sensing algorithm to detect the human body target in the set space and update the detection results in real time.
With this millimeter-wave sensor reference solution, users can quickly develop their own precise, low-power body
sensing products.

The hardware LD2410S is mainly composed of a fully integrated intelligent millimeter wave sensor SoC, a 24 GHz
antenna and a main control MCU. The software part is combined with the low-power human presence sensing algorithm
firmware and visual configuration tool released by Hi-Link to realize the human body sensing function that can
flexibly configure sensing distance, trigger and hold thresholds, unreported time and data refresh rate.

Table 2-1 lists the specifications of HLK-LD2410S:

**Table 2-1 HLK-LD2410S specification**

| Parameter | Min | Typ | Max | Unit | Remark |
|---|---|---|---|---|---|
| ***HLK-LD2410S Hardware specifications*** | | | | | |
| Supported frequency band | 24 | - | 24.25 | GHz | Comply with FCC, CE, no committee Certification standard |
| Maximum scanning bandwidth supported | - | 0.25 | - | GHz | - |
| Maximum equivalent omnidirectional radiated power | - | 10 | - | dBm | - |
| Power supply | 3.0 | 3.3 | 3.6 | V | - |
| Size | - | 20 × 20 | - | mm² | - |
| Ambient temperature | -40 | - | 85 | °C | - |
| ***HLK-LD2410S System performance*** | | | | | |
| Range detection range (Wall hanging, 1.5 meters high) | - | 10 | - | m | Moving human object detection |
| Range detection range (Wall hanging, 1.5 meters high) | - | 4 | - | m | Stationary human target detection |
| Average working current | 0.04 | 0.12 | 0.6 | mA | Office scene |
| Data refresh cycle | 1 | 40 | 60 | s | Configurable |

> Note (converter): in the PDF, "Range detection range (Wall hanging, 1.5 meters high)" is one merged cell that
> spans the two rows (moving and stationary).

**Power consumption of each parameter**

![Medium refresh rate power consumption: average 349 uA](img/user_manual/power_medium_refresh_rate.png)

![Maximum refresh rate power consumption: average 446 uA](img/user_manual/power_max_refresh_rate.png)

![Minimum refresh rate power consumption: average 45 uA](img/user_manual/power_min_refresh_rate.png)

*Figure: three screenshots of the HLK-LD2410S_TOOL (v1.2.0.14) "Parameter view/settings" page [translated], each next
to a power-meter panel. In all three the tool shows serial port COM59, baud rate 921600, "Version: v0.9.3",
"SN:12345678", minimum detection distance 0 m, maximum detection distance 0.7 m, no-one reporting time 1 s, trigger
threshold (10~95dB) for gates 00-07: 48, 42, 36, 34, 32, 31, 31, 31; trigger SNR threshold (5~63dB) for gates
08-15: all 11; hold threshold (10~95dB) for gates 00-07: 45, 42, 36, 33, 32, 28, 28, 28; hold SNR threshold
(5~63dB) for gates 08-15: all 10. Footnote in the tool: "SNR: the factor by which the target must be higher than
the noise" [translated]. Buttons: "Read sensor settings", "Write sensor settings", "Reset" [translated]. The
power-meter panel labels are: Current display: instantaneous value; Voltage; Current; Power; Average voltage;
Average current; Average power; Total energy used; Total sampling time; Maximum current [translated].*

| Screenshot (caption as printed) | Status reporting frequency (Hz) [translated] | Distance reporting frequency (Hz) [translated] | Response speed [translated] | Average voltage | Average current | Average power | Total energy used | Total sampling time | Maximum current |
|---|---|---|---|---|---|---|---|---|---|
| Medium refresh rate power consumption: average 349 uA | 4.0 | 4.0 | Fast | 3.3370 V | 349.7082 µA | 1.1592 mW | 20.94 µWh | 00:01:05 | 118.4823 mA |
| Maximum refresh rate power consumption: average 446 uA | 8.0 | 8.0 | Fast | 3.3368 V | 446.3414 µA | 1.4796 mW | 14.50 µWh | 00:00:35 | 118.4823 mA |
| Minimum refresh rate power consumption: average 45 uA | 0.5 | 0.5 | Normal | 3.3374 V | 45.0036 µA | 149.4242 µW | 1.92 µWh | 00:00:46 | 113.5964 mA |

> Note (converter): the table above was read from the screenshots by the converter; it is not a table in the PDF.

## 3. Hardware description

### 3.1. Hardware LD2410S

Figure 3-1 shows both sides of the hardware LD2410S. The hardware LD2410S reserve five pin holes (factory supplied
pins) called J2 for power supply and communication. J1 is the SWD interface for burning and debugging MCU programs.

| (a) Front | (b) Back |
|---|---|
| ![(a) Front](img/user_manual/fig3-1a_front.png) | ![(b) Back](img/user_manual/fig3-1b_back.png) |

*Figure 3-1 Front and rear of the hardware LD2410S: (a) Front — the antenna side with the radar chip; J2 is marked
on the edge with pins 1-5 labelled 3V3, GND, OT1, RX, OT2. (b) Back — the MCU side (PUYA-marked MCU); J1 is marked on
the edge with pins 1-4 (pin 3 labelled CLK, pin 4 labelled 3V3).*

For details about the pins of J1 and J2, see Table 3-1 and Table 3-2.

**Table 3-1 J1 pin description**

| J#PIN# | Name | Function | Remark |
|---|---|---|---|
| J1Pin1 | GND | Grounding | - |
| J1Pin2 | DIO | SWDInterface data cable | 0~3.3V |
| J1Pin3 | CLK | SWDInterface clock line | 0~3.3V |
| J1Pin4 | 3V3 | Power input | 3.0V~3.6V, Typ. 3.3V |

**Table 3-2 J2 pin description**

| J#PIN# | Name | Function | Remark |
|---|---|---|---|
| J1Pin1 | 3V3 | Power input | 3.0V~3.6V, Typ. 3.3V |
| J1Pin2 | GND | Grounding | - |
| J1Pin3 | OT1 | UART_TX | 0~3.3V |
| J1Pin4 | RX | UART_RX | 0~3.3V |
| J1Pin5 | OT2 | IO, which is used to report the detection status: the high level is manned, and the low level is unmanned | 0~3.3V |

> Note (converter): Table 3-2 describes connector J2, but its pin column says "J1Pin1" to "J1Pin5" (as printed).

## 4. Software description

This chapter introduces the firmware debugging of HLK-LD2410S and the use of upper computer tools. When
commissioning or using a millimeter wave sensor, the upper computer can be powered by the USB serial port adapter.
At the same time, TX, RX, and GND of the millimeter wave sensor can be connected to the corresponding ports on the
USB serial port adapter board. (For details about the pin connection between the sensor and the USB serial port
adapter, see Table 4-1.) The user can also use the panel power supply, and connect the TX, RX and GND of the panel to
the corresponding interface of the USB serial port adapter board (the TX, RX and GND of the panel are connected to
the corresponding pins of the sensor with the same name). Because the connection modes of the two power supply
modes are similar, this chapter only describes the method of using the upper computer power supply.

HLK-LD2410S factory has burned low-power human presence sensor algorithm firmware, firmware version see the sensor
packaging. Hi-Link provides visual upper computer configuration tool software for hardware LD2410S, which is
convenient for developers to configure parameters of HLK-LD2410S according to the use scenario and optimize the
induction effect.

### 4.1. Firmware Configuration

This section describes the way to debug the sensor HLK-LD2410S firmware using a third-party serial port tool.

Step 1. Connect the host computer to the millimeter wave sensor through the USB-to-TTL serial port adapter board.
Table 4-1 and Figure 4-1 show the pin connections;

**Table 4-1 Pins mapping between a millimeter wave sensor and a USB serial port adapter**

| Millimeter wave sensor | Serial adapter board |
|---|---|
| RX | TXD |
| OT1 | RXD |
| GND | GND |
| 3V3 | VCCIO |

![Figure 4-1 Connection between the hardware LD2410S and the USB serial port board](img/user_manual/fig4-1_usb_serial_connection.png)

*Figure 4-1 Connection between the hardware LD2410S and the USB serial port board: photo of the LD2410S front side
with wires from its 3V3, GND, OT1 and RX pins to the pin header of a USB-to-TTL adapter board.*

Step 2. Open the device manager of the upper computer and obtain the serial port number of the serial port where
the millimeter wave sensor is located;

Step 3. Open the third-party serial port tool, select the serial port number of the millimeter wave sensor, set the
serial port baud rate to 115200, and then click "Open Serial port".

(or the same function) button to view the detection result of the current sensor at the output end of the tool
interface.

> Note (converter): the sentence fragment above is printed this way; the beginning of the sentence is missing in
> the PDF.

### 4.2. Upper computer tool description

This section describes the use of the upper computer tool for HLK-LD2410S to help users understand the meaning of
related parameters and how to obtain related parameters.

*Note: Host tools and third-party serial tools cannot be used at the same time!*

Before using the functions of the upper computer tool, the user should first connect HLK-LD2410S with the upper
computer tool, the steps are as follows:

Step 1. Obtain the upper computer tool "HLK-LD2410S_TOOL" supporting HLK-LD2410S from the official website of
Hi-Link;

Step 2. Connect the mmwave sensor to the host using the serial port adapter, as shown in Figure 4-1.

Step 3. Open the host tool, click Refresh button, select the serial port number of the MMwave sensor from the Serial
Port drop-down list, and confirm that Baud rate is 115200. Then click Connect Device to connect the host computer to
the sensor.

![(a) Before device connection](img/user_manual/fig4-2a_tool_before_connection.png)

![(b) After device connection](img/user_manual/fig4-2b_tool_after_connection.png)

*Figure 4-2 HLK-LD2410S_TOOL: (a) Before device connection — screenshot of HLK-LD2410S_TOOL (v1.2.0.15) with three
red boxes: zone 1 (bottom left: serial port COM58, baud rate 115200, "Refresh" and "Disconnect device" buttons,
"Version: v1.1.0", "SN:12345678"), zone 2 (top left: "Parameter view/settings", "Target information", "Update
firmware" buttons) and zone 3 (the parameter page). Zone 3 fields [translated]: Minimum detection distance (m): 0;
Maximum detection distance (m): 0.7; Status reporting frequency (Hz): 8.0; Distance reporting frequency (Hz): 8.0;
Response speed: Normal / Fast (Fast selected); No-one reporting time (s): 10; Trigger threshold (10~95dB) gates
00-07: 48, 42, 36, 34, 32, 31, 31, 31; Trigger SNR threshold (5~63dB) gates 08-15: all 11; Hold threshold
(10~95dB) gates 00-07: 45, 42, 36, 33, 32, 28, 28, 28; Hold SNR threshold (5~63dB) gates 08-15: all 10; footnote
"SNR: the factor by which the target must be higher than the noise"; buttons "Read sensor settings", "Write sensor
settings", "Reset". (b) After device connection — same page with values read from the sensor [translated]: Minimum
detection distance (m): 0; Maximum detection distance (m): 11.20; Status reporting frequency (Hz): 4.0; Distance
reporting frequency (Hz): 0.5; Response speed: Normal; No-one reporting time (s): 40; Trigger threshold gates 00-07:
50, 46, 34, 32, 32, 32, 32, 32; Trigger SNR threshold gates 08-15: all 15; Hold threshold gates 00-07: 50, 41, 31,
29, 29, 29, 29, 29; Hold SNR threshold gates 08-15: all 9; "Version: v1.1.0", "SN:12345678".*

As shown in Figure 4-2(a), the upper computer tool interface can be divided into three areas: Device operation area
(Zone1), function button area (Zone2), and function page area (Zone3).

After the host tool is successfully connected to the MMwave sensor, the sensor firmware version and sensor Serial
Number (serial number) are displayed in the Zone1 area of the interface. The default SN of the sensor is 12345678.
The current parameter values of the millimeter wave sensor are displayed in the View/Set Parameters area, as shown in
Figure 4-2(b).

### 4.3. View/set parameters

On the page shown in Figure 4-3, you can view the current parameters of the MMwave sensor and modify the parameters
to meet the requirements of specific application scenarios.

The steps to read the parameters of the millimeter wave sensor using the upper computer tool are as follows:

- After connecting HLK-LD2410S to the upper computer tool, click the "Read sensor Settings" button in the
  "Parameter view/Setting" function page, the page will pop up the "Read parameters successfully" prompt window, and
  display all the current parameter values of the millimeter wave sensor, click "OK" to close the prompt window.

![Figure 4-3 Page for reading sensor parameters on the host](img/user_manual/fig4-3_read_parameters.png)

*Figure 4-3 Page for reading sensor parameters on the host: the same tool page as Figure 4-2(b) with a pop-up window
titled "Success" saying "Parameters read successfully" and an "OK" button [translated].*

The steps to change one or more sensor parameters using the host tool are as follows:

Step 1: After connecting HLK-LD2410S with the host computer tool, enter new parameter values for all parameters that
need to be changed in the "Parameter view/Setting" function page;

Step 2. Click the "Write sensor Settings" button on the current page, and the upper computer will write the
parameter values in the current interface to the sensor. After success, a "Write parameter successfully" prompt
window will pop up on the page, and click "OK" to complete the parameter setting.

If you need to restore the parameter Settings of the sensor to the default Settings, click "Reset" on the
"Parameter View/Setting" function page. The upper computer tool will send the default parameters to the sensor and
update the parameters on the "Parameter View/Setting" function page.

Table 4-2 describes the parameters on the Parameter View/Set page of the host tool.

**Table 4-2 Describes the parameters on the host tool page**

| Name of parameter | Function of parameter | Range of parameter | Unit |
|---|---|---|---|
| Minimum detection distance | Minimum effective detection distance of the sensor | 0~8.4 | m |
| Maximum detection distance | Maximum effective detection distance of the sensor | 0~8.4 | m |
| Status reporting frequency | Frequency at which the sensor reports a manned/unoccupied state | 0.5~8 | Hz |
| Range reporting frequency | The frequency at which the sensor reports the distance to the target when it's manned | 0.5~8 | Hz |
| Response speed | The sensor detects the response speed of an unoccupied area | Normal/Fast | - |
| Report time when no one was there | The delay time required for the target state reported by the sensor to change from human to non-human | 10~120 | s |
| Trigger threshold | Absolute threshold of energy value of 0-7 distance gate when no one to man state | 10~95 | dB |
| Holding threshold | Absolute threshold of energy value of 0~7 distance gates for detecting human micromotion and maintaining human state | 10~95 | dB |

> Note (converter): Table 4-2 does not list the trigger/hold SNR thresholds for gates 8-15 (range 5~63 dB) that the
> tool screenshots show. The maximum detection distance range is 0~8.4 m here, but the screenshot in Figure 4-2(b)
> shows 11.20 m. The "Report time when no one was there" range is 10~120 s, but the Figure 4-2(a) and power
> screenshots show 10 and 1 s.

### 4.4. Parameter configuration operations

Parameter configuration operations include "read sensor settings", "write sensor settings", "reset", and "save
current configuration", The operation steps are introduced as follows.

**Read sensor settings**

After connecting HLK-LD2410S to the upper computer tool, click on "Read Sensor" on the "Parameter View/Settings"
function page Click the "Device Settings" button, and a "Parameter Reading Successful" prompt window will pop up on
the page. Click "OK" to close the prompt window and proceed to the upper level The machine tool will display the
latest parameters.

**Write sensor settings**

Step 1: After connecting HLK-LD2410S to the upper computer tool, go to the "Parameter View/Settings" function page
to view all parameters Enter new parameter values for the parameters that need to be changed;

Step 2: Click the "Write Sensor Settings" button, and the upper computer tool will write the parameter values in the
current interface to the transmission Sensor, after successful completion, the page will pop up a "parameter writing
successful" prompt window. Click "OK" to complete the parameter settings.

Reset parameter configuration

Step 1: After connecting HLK-LD2410S to the upper computer tool, click "Reset" on the "Parameter View/Settings"
function page Set "button, the upper computer tool will reset various configuration parameters with default values;

Step 2: Click the "Write Sensor Settings" button to complete the parameter reset. After success, the page will pop
up with the message "Write Parameters" Click "OK" to complete the parameter settings in the "Number Successful"
prompt window, and the upper computer tool will display the latest parameters.

> Note (converter): the text of section 4.4 is printed with broken sentences (for example "Read Sensor" ...
> "Device Settings" for the "Read Sensor Device Settings" button). It is kept as printed.

**Save current configuration**

Step 1: After connecting HLK-LD2410S to the upper computer tool, click "Save" on the "Parameter View/Settings"
function page Save current configuration "button, the upper computer tool will save the current parameter
configuration to the same directory as the application file In the appConfig. xml file;

Step 2: When closing the upper computer tool and opening it again, the upper computer tool will read the
configuration information in the XML file and Displayed on the "Parameter View/Settings" function page.

### 4.5. Generate an automatic threshold

The steps to generate an automatic threshold using the upper computer tool are as follows:

Step 1: After connecting HLK-LD2410S to the upper computer tool, on the "Parameter View/Settings" function page,
click "Generate" Press the "Auto Threshold" button, and the page will pop up the "Threshold Generation" window as
shown in Figure 4-3;

Step 2: Enter the trigger/hold threshold generation coefficient and scanning time, and click the "Start/Stop" switch
button to proceed Threshold generation, the progress bar below the window will display the generation progress in
real time. During the entire process of threshold generation, please ensure that No one is within the detection
range;

Step 3: After the threshold generation is completed, a text prompt "Threshold Generation Successful" will be
displayed in the lower left corner of the window; Close the door After the "Limit Generation" window, the generated
automatic threshold can be viewed in the trigger/hold threshold area of the "Parameter View/Settings" function page.

![Pic 4-4 the window of threshold generating](img/user_manual/pic4-4_threshold_generation_window.png)

*Pic 4-4 the window of threshold generating: a small window titled "Threshold generation" with the fields "Trigger
threshold generation coefficient (dB): 2", "Hold threshold generation coefficient (dB): 1", "Scan time (s): 120", a
progress bar, "Generation progress: 5%" and a "Stop" button [translated].*

> Note (converter): the text refers to this window as "Figure 4-3", but its caption is "Pic 4-4" (Figure 4-3 is the
> read-parameters page).

### 4.6. Target information

The "Target Information" page of the upper computer tool shows the human body sensor detection results and
real-time data, and provides related operations to save the detection data of the millimeter wave sensor.

As shown in Figure 4-4, the function page of the "Target Information" page can be divided into four areas:

- a Target result display area;
- b Function button area;
- c Real-time energy value display area
- d Real-time distance/status information display area;
- e Data save operation area.

> Note (converter): the text says "four areas" but lists five (a-e). The figure and Table 4-3 use only a-d, and
> their meaning of c and d differs from this list (Table 4-3: c = "Distance VS time", d = "Save data"). The text
> refers to "Figure 4-4", but the figure caption is "Figure 4-5".

![Figure 4-5 Target Information page of the host](img/user_manual/fig4-5_target_information_page.png)

*Figure 4-5 Target Information page of the host: screenshot of HLK-LD2410S_TOOL (v1.2.0.15) on the "Target
information" page with red boxes a-d. Box a: a red lamp icon and the text "Target status: someone present" and
"Target distance: 1.22 m" [translated]. Box b: "Playback" (greyed) and "Stop" buttons [translated]. Box c: a chart
titled "Distance VS time" [translated] with y axis "Distance (m)" 0.0-11.2 and x axis "Time (s)" T0-60 to T0, a
tooltip "39.5 s, distance: 0.0 m" [translated], a green/red bar at the top right and a red distance curve at the
bottom. Box d: a "Save data" check box, the path "D:\HLK_Project\HLK-LD2410S\HLK-LD2410S_TOOL\SaveData" and a "Select
path" button [translated]. Left side: serial port COM58, baud rate 115200, "Version: v1.1.0", "SN:12345678".*

Table 4-3 describes the areas on the "Target Information" page.

**Table 4-3 describes the functions of each area on the Target Information page**

| Page area | | Function | Description |
|---|---|---|---|
| a | Lantern icon | The color of the light indicates the movement/micro-movement/absence of the human target in the detection area | Green means no one;<br>Red means someone;<br>Blue means there is a person and the body is at rest. |
| a | Target information text box | Displays the detected target information | Displays whether there is a human target and its motion state, and between the human body and the sensor Straight line distance (m). |
| b | "Playback/Stop" toggle button | Plays back/stops displaying the specified detection data | "Start/Stop" switch button when "Start" is displayed, this button can be clicked, otherwise this button is gray and cannot be clicked. |
| b | "Start/Stop" toggle button | Turn on/pause the sensor for human presence sensing detection | - |
| (blank) | Real time detection data display of "power vs. distance gate" | Real time display of energy values and threshold information for each distance gate within the detection range | - |
| c | "Distance VS time" real-time detection data display | Real-time display of unmanned information detected by the sensor in the last 60 seconds and the distance information of the detected human target | The color progress bar above the coordinates displays the presence/absence of people in the detection area in real time: green indicates no one, red indicates someone; Blue means there is a person and the body is at rest.<br>The red curve at the bottom of the coordinate chart shows the historical straight-line distance between the target and the sensor in the last 60 s. |
| d | Save data | You can choose whether to save the detection data and set the path for saving the detection data | This area can only be operated when the text of the "Start/Stop" button in Zone b displays "Start";<br>After checking the "Data save" option, you can select the saving path of detection data by clicking the "Select path" button. If no path is selected, the detection data is saved in the directory where the host software resides. |

> Note (converter): in the PDF the "power vs. distance gate" row has an empty page-area cell, and this area is not
> shown in Figure 4-5.

The steps for viewing the target information detected by the millimeter wave sensor using the upper computer tool
are as follows:

**Checking testing date**

Step 1. After connecting HLK-LD2410S with the upper computer tool, click the "Target Information" button to switch
to the functional page. At this time, the upper computer tool automatically starts the detection function of the
millimeter wave sensor, the "Start/Stop" switch button in section b of the page displays "Stop", and the
corresponding target information begins to be displayed in real time in areas a and c of the page.

Step 2. Click the "Start/Stop" switch button again to pause the detection of the millimeter wave sensor.

**Saving the test data**

Step 1. After connecting HLK-LD2410S with the upper computer tool, click the "Target Information" button to switch
to the function page, and then the upper computer tool automatically opens the detection function of the
millimeter wave sensor;

Step 2. Click the "Start/Stop" switch button to stop the detection function of the sensor. The text of the button
switches to "Start", and the function control of saving data in d area becomes operational;

Step 3. Click the check box before "Save data" to enable the function of saving data;

Step 4 (Optional). Click the "Select Path" button to select a path to save the detection data.

**Play back the test data**:

Step 1. After connecting HLK-LD2410S with the upper computer tool, click the "target information" button to switch
to the function page, and the upper computer tool will automatically open the detection function of the sensor;

Step 2. Click the "Start/Stop" switch button to stop the sensor detection function. The text of the button changes
to "Start", and the "Playback/Stop" button becomes clickable;

Step 3. Click the "Playback/Stop" button and select the path where the test data to be played is located. After the
completion, the function page of the upper computer tool will start to play the test data, and the text of the
"Playback/Stop" button will be changed to "Stop";

Step 4 (Optional). Click the "Playback/Stop" switch button to stop data playback; Users can also wait for the
playback process to complete before proceeding with other operations.

### 4.7. Update the firmware

Figure 4-5 shows the Firmware Update page for the host. The steps to update the firmware of the MMwave sensor using
the upper computer tool are as follows:

Step 1. After connecting HLK-LD2410S with the host computer tool, click the "Update Firmware" function button to
switch to the function page;

Step 2. Click the "Get Firmware Information" button. The ID and firmware information of the current device will be
displayed below and to the right of the button.

Step 3. Click the "Select bin file path" button to select the required.bin file;

Step 4. Click the "Burn" button to update the firmware. The prompt box on the right will display the download result
in real time, and the bin file information and the current download progress will be displayed at the bottom.

![Figure 4-5 Firmware upgrade page for the host](img/user_manual/fig4-5_firmware_upgrade_page.png)

*Figure 4-5 Firmware upgrade page for the host: screenshot of HLK-LD2410S_TOOL (v1.2.0.15) on the "Update firmware"
page [translated]. Left panel: "Get firmware information" button, "Currently running firmware: App0", "Device ID:
0x41503430", "Select bin file path" and "Burn" buttons, and a (blurred) file path. Right panel: "Clear messages"
button and a log: "Start getting firmware information", "Device ID: 0x41503430", "Start getting firmware
information", "Device ID: 0x41503430", "Downloading..."; below it "bin file size: 47672 byte", "Checksum:
0x004377ed", "Download progress: 18.53%" with a progress bar [translated].*

> Note (converter): the caption number "Figure 4-5" is used twice (Target Information page and Firmware upgrade
> page).

After the firmware is successfully upgraded, the message "Download succeeded!" is displayed. When the firmware
upgrade fails, an error message is displayed in the information box.

## 5. Installation and testing range

The recommended installation method for HLK-LD2410S is wall mounted installation. When installing on the wall, the
orientation of the millimeter wave sensor is shown in Figure 5-1 As shown. Among them, the X-axis direction is 0 °,
the Z-axis direction is 90 °, and the Y-axis is perpendicular to the X-Z plane (also known as the normal
direction).

![Pic 5-1 Schematic diagram of sensor orientation](img/user_manual/sensor_orientation.png)

*Pic 5-1 Schematic diagram of sensor orientation: the module standing upright, pin header on top, with the X axis
pointing left along the board, the Z axis pointing up and the Y axis pointing out of the board (normal direction),
origin O at the radar chip.*

The recommended wall mounted installation height is 1.5~2m. At this time, the maximum motion sensing range of
HLK-LD2410S in default configuration is A conical space with an angle of ± 60 ° between the horizontal and pitch
directions, as shown in Figure 5-2.

![Pic 5-2 HLK-LD2410S detection range schematic diagram (wall mounted)](img/user_manual/detection_range_wall_mounted.png)

*Pic 5-2 HLK-LD2410S detection range schematic diagram (wall mounted): side view of a "Wall" [translated] with the
"Millimeter wave sensor" [translated] mounted at "Height 1.5 ~ 2 m" [translated] and a cone-shaped beam towards a
walking person, floor length marked 8 m.*

When the wall mounted installation height is 1.5m, HLK-LD2410S detects stationary, micro motion, and moving human
bodies in all directions. The scope is shown in Figure 5-3.

![Pic 5-3 Wall installation sensing range](img/user_manual/sensing_range_wall_mounting_polar.png)

*Pic 5-3 Wall installation sensing range: polar chart (0° straight ahead, -180° to 180°, rings 0-8 m) with three
curves: "Stationary" [translated] (blue, about 4 m, roughly -60° to 60°), "Micro-motion" [translated] (orange,
about 6-7 m, roughly -60° to 60°) and "Moving" [translated] (grey, about 8 m, roughly -60° to 60°).*

## 6. Mechanical dimensions

Tolerance ± 10%Figure 6-1 shows the mechanical dimensions of hardware LD2410S, all in millimeters. The board
thickness of LD2410S is 1.2mm,Tolerance ± 10%

![Pic 6-1 Dimension of HLK-LD2410S](img/user_manual/mechanical_dimensions.png)

*Pic 6-1 Dimension of HLK-LD2410S: top-layer and bottom-layer PCB drawings ("TOP layer", "Bottom layer"
[translated]), board 20.00 × 20.00; the five header holes on the top layer are spaced 2.54 apart with the first hole
1.62 from the edge; four holes on the bottom layer are spaced 2.54 apart with the first 1.54 from the edge.*

> Note (converter): sections 5 and 6 are repeated, with slightly different wording, as sections 8 and 9.

## 7. Communication protocol

This communication protocol is mainly used by users who need to do secondary development without visual tools.
HLK-LD2410S battery-powered Ultra-low power consumption The human body has a millimeter-wave sensor to communicate
with the outside world through a serial port (TTL level). Sensor data output and parameter configuration commands
are carried out under this protocol. The default baud rate of the serial port on the sensor is 115200. The port has
1 stop bit and no parity bit.

### 7.1. Use commands to set parameters

Basic procedure:

1. Enter the command mode.
2. Set parameter commands or obtain parameter commands.
3. Exit the command mode.

HLK-LD2410S data communication uses a small-endian format, and all data in the following table is hexadecimal.

> Note (converter): "small-endian" means little-endian. Table numbers in section 7 are printed as 5-1 to 5-4.

### 7.2. Format of reported data

Table 5-1 describes the formats of the data reported by sensors.

**Table 5-1 Reported data formats**

| Frame head | Intra-frame data length | Target state | Object distance | Reserved Bits | Frame end |
|---|---|---|---|---|---|
| F4F3F2F1 | 2 bytes | 1 byte (0/1 indicates no one; 2/3 Indicate someone) | 2 bytes (unit: cm) | 34 bytes | F8F7F6F5 |

### 7.3. Send commands and ACK

#### 7.3.1. Read the firmware version command

This command reads the sensor firmware version.

Command word: 0x0000

Command value: None

Returned value: 2 bytes major version number + 2 bytes minor version number + 2 bytes patch version number

Send data:

| Frame head | Intra-frame data length | Command word | Frame end |
|---|---|---|---|
| FDFCFBFA | 0200 | 0000 | 04030201 |

```text
FD FC FB FA  02 00  00 00  04 03 02 01
```

ACK (Success) :

| Frame head | Intra-frame data length | Command word | Equipment type | Version type | Major version | Minor version | Patch version | Frame end |
|---|---|---|---|---|---|---|---|---|
| FD FC FB FA | 0E 00 | 00 01 | 00 00 00 80 | 00 00 | 01 00 | 01 00 | 00 00 | 04 03 02 01 |

```text
FD FC FB FA  0E 00  00 01  00 00 00 80  00 00  01 00  01 00  00 00  04 03 02 01
```

#### 7.3.2. Enable configuration command

Any other command sent to the sensor can be executed only after this command is sent. Otherwise, it is invalid.

Command word: 0x00FF

Command value: 0x0001

Return value: 2-byte protocol version (0x0001)

| Frame head | Intra-frame data length | Command word | Command value | Frame end |
|---|---|---|---|---|
| FD FC FB FA | 0400 | FF00 | 0100 | 04030201 |

```text
FD FC FB FA  04 00  FF 00  01 00  04 03 02 01
```

Send data:

ACK (Success):

| Frame head | Intra-frame data length | Command word | Enable | Protocol version number | buffer size | Frame end |
|---|---|---|---|---|---|---|
| FD FC FB FA | 0800 | FF01 | 0000 | 0300 | 8000 | 04030201 |

```text
FD FC FB FA  08 00  FF 01  00 00  03 00  80 00  04 03 02 01
```

> Note (converter): in the PDF the send-data table is printed above the "Send data:" label (kept in this order).
> The return value is described as protocol version 0x0001, but the ACK example contains protocol version bytes
> `03 00` (0x0003) and an extra "buffer size" field `80 00` that the text does not mention.

#### 7.3.3. End configuration command

This command enables the sensor to stop the parameter configuration mode and resume the working mode. If you want
to run other commands again, you need to send the enable configuration command first.

Command word: 0x00FE

Command value: None

Return value: 2-byte ACK status (0 succeeded, 1 failed)

Send data:

| Frame head | Intra-frame data length | Command word | ACK | Frame end |
|---|---|---|---|---|
| FDFCFBFA | 0400 | FE01 | 0000 | 04030201 |

```text
FD FC FB FA  04 00  FE 01  00 00  04 03 02 01
```

ACK(Success):

| Frame head | Intra-frame data length | Command word | Frame end |
|---|---|---|---|
| FDFCFBFA | 0200 | FE00 | 04030201 |

```text
FD FC FB FA  02 00  FE 00  04 03 02 01
```

> Note (converter): the two frames look swapped. The frame under "Send data" has command word `FE 01` and an ACK
> field (an ACK frame), and the frame under "ACK(Success)" has command word `FE 00` with no value (a command frame).
> Kept as printed.

#### 7.3.4. Write Serial number command

This command writes the sensor serial number.

Command word: 0x0010

Command value: 2 bytes serial number length + 8 bytes serial number

Return value: 2-byte ACK status (0 succeeded, 1 failed)

Send data: (for example: SN is 12345678)

| Frame head | Intra-frame data length | Command word | Serial number length | Serial number | Frame end |
|---|---|---|---|---|---|
| FD FC FB FA | 0C00 | 10 00 | 0800 | 31 32 33 34 35 36 37 38 | 04 03 02 01 |

```text
FD FC FB FA  0C 00  10 00  08 00  31 32 33 34 35 36 37 38  04 03 02 01
```

ACK(Success):

| Frame head | Intra-frame data length | Command word | ACK | Frame end |
|---|---|---|---|---|
| FD FC FB FA | 0400 | 1001 | 0000 | 04030201 |

```text
FD FC FB FA  04 00  10 01  00 00  04 03 02 01
```

#### 7.3.5. Read serial number command

This command reads the sensor serial number.

Command word: 0x0011

Command value: None

Return value: 2-byte ACK status (0 succeeded, 1 failed) + 2-byte serial number length + 8-byte serial number

Send data:

| Frame head | Intra-frame data length | Command word | Frame end |
|---|---|---|---|
| FDFCFBFA | 0200 | 1100 | 04030201 |

```text
FD FC FB FA  02 00  11 00  04 03 02 01
```

Sensor ACK: (Success, serial number: 12345678)

| Frame head | Intra-frame data length | Command word | ACK | Serial number length | Serial number | Frame end |
|---|---|---|---|---|---|---|
| FDFCFBFA | 0E00 | 1101 | 0000 | 0800 | 3132333435363738 | 04030201 |

```text
FD FC FB FA  0E 00  11 01  00 00  08 00  31 32 33 34 35 36 37 38  04 03 02 01
```

#### 7.3.6. Write generic parameter commands

This command is used to set the general parameters of a sensor.

Command word: 0x7000

Command value: (2-byte parameter word + 4-byte parameter value)*N

Return value: 2-byte ACK status (0 succeeded, 1 failed)

Send data: (For example: "Detect farthest distance gate" =12; "Detect nearest distance gate" = 0; "No one delay
time (seconds)" = 40; "Status reporting Frequency" = 0.5 Hz. "Distance reporting frequency" = 0.5Hz; "Response
Speed" = Normal)

| Field | Bytes (as printed) |
|---|---|
| Frame head | FDFCFBFA |
| Intra-frame data length | 2600 |
| Command word | 7000 |
| Detect the farthest distance gate | 05000C000000 |
| Detect the nearest distance gate | 0A0000000000 |
| Unattended delay time (s) | 060028000000 |
| Frequency of status reporting | 020005000000 |
| Frequency of distances reporting | 0C0005000000 |
| Respond speed | 0B0005000000 |
| Frame end | 04030201 |

```text
FD FC FB FA  26 00  70 00
05 00  0C 00 00 00
0A 00  00 00 00 00
06 00  28 00 00 00
02 00  05 00 00 00
0C 00  05 00 00 00
0B 00  05 00 00 00
04 03 02 01
```

ACK (Success):

| Frame head | Intra-frame data length | Command word | ACK | Frame end |
|---|---|---|---|---|
| FD FC FB FA | 04 00 | 70 01 | 00 00 | 04 03 02 01 |

```text
FD FC FB FA  04 00  70 01  00 00  04 03 02 01
```

Table 5-2 describes the parameters and value ranges of common parameters.

**Table 5-2 The definition of Parameter word and value range of the common parameter**

| Name of parameter | Parameter word | Range of value | Unit |
|---|---|---|---|
| Detect the farthest distance gate | 05 | 1~16 | - |
| Detect the nearest distance gate | 0A | 0~16 | - |
| Unmanned delay time | 06 | 10~120 | s |
| Trigger refresh rate | 0B | 0.5~8 (0.5 step) | Hz |
| Maintain the refresh rate | 0C | 0.5~8 (0.5 step) | Hz |
| Response speed | 0B | 5(Normal)/10(Fast) | - |

> Note (converter): Table 5-2 gives parameter word 0B twice ("Trigger refresh rate" and "Response speed") and does
> not list parameter word 02. In the example frames, 02 is "Frequency of status reporting", 0C is "Frequency of
> distances reporting" and 0B is "Respond speed". In the example, 0.5 Hz is sent as value 5 (0x05), which suggests
> the frequency value is in units of 0.1 Hz; the document does not say this.

#### 7.3.7. Read common parameter commands

This command reads the configuration parameters of the sensor.

Command word: 0x7100

Command value: (2 bytes parameter word)*N

Return value: (4bytes parameter word)*N

Send data:

| Field | Bytes (as printed) |
|---|---|
| Frame head | FD FC FB FA |
| Intra-frame data length | 0E 00 |
| Command word | 71 00 |
| Detect the farthest distance gate | 05 00 |
| Detect the nearest distance gate | 0A 00 |
| Unattended delay time (s) | 06 00 |
| Frequency of status reporting | 02 00 |
| Frequency of distances reporting | 0C 00 |
| Respond speed | 0B 00 |
| Frame end | 04 03 02 01 |

```text
FD FC FB FA  0E 00  71 00  05 00  0A 00  06 00  02 00  0C 00  0B 00  04 03 02 01
```

ACK: (Successful example:

"Detect farthest distance gate" = 12; "Detect nearest distance gate" = 0; "No one delay time (seconds)" = 40;
"Status reporting Frequency" = 0.5 Hz. "Distance reporting frequency" = 0.5Hz; "Response Speed" = Normal)

| Field | Bytes (as printed) |
|---|---|
| Frame header | FD FC FB FA |
| Intra-frame data length | 1A 00 |
| Command word | 71 01 |
| ACK | 00 00 |
| Detects the farthest distance gate | 0C 00 00 00 |
| Detects the nearest distance gate | 00 00 00 00 |
| Unattended delay time (s) | 28 00 00 00 |
| Frequency of status reporting | 05 00 00 00 |
| Frequency of distances reporting | 05 00 00 00 |
| Respond speed | 05 00 00 00 |
| Frame end | 04 03 02 01 |

```text
FD FC FB FA  1A 00  71 01  00 00
0C 00 00 00  00 00 00 00  28 00 00 00  05 00 00 00  05 00 00 00  05 00 00 00
04 03 02 01
```

> Note (converter): the ACK data length is printed as `1A 00` (26), but the bytes between the length field and the
> frame end add up to 28 (2 command word + 2 ACK + 6 × 4 values = 0x1C). Kept as printed. The return value is
> described as "(4bytes parameter word)*N", but the example returns 4-byte parameter values only, in request order.

#### 7.3.8. Write threshold parameter command

This command is used to set trigger and hold threshold parameters for the distance gate 0 to 7 of a sensor.

Command word: 0x7200

Command value: (2-byte parameter word+ 4-byte parameter value)*N

Return value: 2-byte ACK status (0 succeeded, 1 failed)

Send data: (For example:

0 Distance gate trigger threshold = 50; 1 Distance gate trigger threshold = 46;
2 Distance gate trigger threshold = 34; 3 Distance gate trigger threshold = 32;

4 Distance gate trigger threshold = 32; 5 Distance gate trigger threshold = 32;
6 Distance gate trigger threshold = 32; 7 Distance gate trigger threshold = 32;

0 Distance gate keeping threshold=50; 1 Distance gate keeping threshold=46;
2 Distance gate keeping threshold=32; 3 Distance gate keeping threshold=30;

4 Distance gate keeping threshold=30; 5 Distance gate keeping threshold=30;
6 Distance gate keeping threshold=30; 7 Distance gate keeping threshold=30)

| Field | Bytes (as printed) |
|---|---|
| Frame head | FDFCFBFA |
| Intra-frame data length | 6200 |
| Command word | 7200 |
| 0 distance gate Trigger threshold | 000032 000000 |
| 1 distance gate Trigger threshold | 01002E 000000 |
| 2 distance gate Trigger threshold | 02002E 000000 |
| 3 distance gate Trigger threshold | 030020 000000 |
| 4 distance gate Trigger threshold | 040020 000000 |
| 5 distance gate Trigger threshold | 050020 000000 |
| 6 distance gate Trigger threshold | 060020 000000 |
| 7 distance gate Trigger threshold | 070020 000000 |
| 0 distance gate Holding threshold | 080032 000000 |
| 1 distance gate Holding threshold | 09002E 000000 |
| 2 distance gate Holding threshold | 0A0020 000000 |
| 3 distance gate Holding threshold | 0B001E 000000 |
| 4 distance gate Holding threshold | 0C001E 000000 |
| 5 distance gate Holding threshold | 0D001E 000000 |
| 6 distance gate Holding threshold | 0E001E 000000 |
| 7 distance gate Holding threshold | 0F001E 000000 |
| Frame end | 04030201 |

```text
FD FC FB FA  62 00  72 00
00 00  32 00 00 00
01 00  2E 00 00 00
02 00  2E 00 00 00
03 00  20 00 00 00
04 00  20 00 00 00
05 00  20 00 00 00
06 00  20 00 00 00
07 00  20 00 00 00
08 00  32 00 00 00
09 00  2E 00 00 00
0A 00  20 00 00 00
0B 00  1E 00 00 00
0C 00  1E 00 00 00
0D 00  1E 00 00 00
0E 00  1E 00 00 00
0F 00  1E 00 00 00
04 03 02 01
```

> Note (converter): the example text says gate 2 trigger threshold = 34 (0x22), but the frame sends `2E` (46) for
> gate 2. The read example in 7.3.9 returns `22` (34) for gate 2. Kept as printed.

ACK(Success):

| Frame head | Intra-frame data length | Command word | ACK | Frame end |
|---|---|---|---|---|
| FDFCFBFA | 0400 | 7201 | 0000 | 04030201 |

```text
FD FC FB FA  04 00  72 01  00 00  04 03 02 01
```

Table 5-3 describes the trigger and hold threshold parameters word for the distance gate 0 to 7 of the sensor.

**Table 5-3 the definition of trigger and hold threshold parameters word**

| Parameter name | Parameter word |
|---|---|
| Trigger threshold (0~7 distance gate) | 0~7 |
| Holding threshold (0~7 distance gate) | 8~15 |

#### 7.3.9. Read threshold parameter command

This command is used to read the trigger and hold thresholds of the distance gate 0 to 7 of the sensor.

Command word: 0x7300

Command value: (2-byte parameter word) * N

Ruturn value: (4-byte parameter value) * N

Send data:

| Field | Bytes (as printed) |
|---|---|
| Frame head | FDFCFBFA |
| Intra-frame data length | 2200 |
| Command word | 7300 |
| 0 distance gate Trigger threshold | 0000 |
| 1 distance gate Trigger threshold | 0100 |
| 2 distance gate Trigger threshold | 0200 |
| 3 distance gate Trigger threshold | 0300 |
| 4 distance gate Trigger threshold | 0400 |
| 5 distance gate Trigger threshold | 0500 |
| 6 distance gate Trigger threshold | 0600 |
| 7 distance gate Trigger threshold | 0700 |
| 0 distance gate Holding threshold | 0800 |
| 1 distance gate Holding threshold | 0900 |
| 2 distance gate Holding threshold | 0A00 |
| 3 distance gate Holding threshold | 0B00 |
| 4 distance gate Holding threshold | 0C00 |
| 5 distance gate Holding threshold | 0D00 |
| 6 distance gate Holding threshold | 0E00 |
| 7 distance gate Holding threshold | 0F00 |
| Frame end | 04030201 |

```text
FD FC FB FA  22 00  73 00
00 00  01 00  02 00  03 00  04 00  05 00  06 00  07 00
08 00  09 00  0A 00  0B 00  0C 00  0D 00  0E 00  0F 00
04 03 02 01
```

ACK(Success): (For example:

0 Distance gate trigger threshold =50; 1Distance gate trigger threshold=46; 2 Distance gate trigger threshold=34;
3 Distance gate trigger threshold=32;
4 Distance gate trigger threshold=32; 5 Distance gate trigger threshold=32; 6 Distance gate trigger threshold=32;
7 Distance gate trigger threshold=32;
0 Distance gate holding threshold=50; 1 Distance gate holding threshold=46; 2 Distance gate holding threshold=32;
3 Distance gate holding threshold=30;
4 Distance gate holding threshold=30; 5 Distance gate holding threshold=30; 6 Distance gate holding threshold=30;
7 Distance gate holding threshold=30;)

| Field | Bytes (as printed) |
|---|---|
| Frame head | FDFCFBFA |
| Intra-frame data length | 4400 |
| Command word | 7301 |
| ACK | 0000 |
| 0 distance gate Trigger threshold | 32000000 |
| 1 distance gate Trigger threshold | 2E000000 |
| 2 distance gate Trigger threshold | 22000000 |
| 3 distance gate Trigger threshold | 20000000 |
| 4 distance gate Trigger threshold | 20000000 |
| 5 distance gate Trigger threshold | 20000000 |
| 6 distance gate Trigger threshold | 20000000 |
| 7 distance gate Trigger threshold | 20000000 |
| 0 distance gate Holding threshold | 32000000 |
| 1 distance gate Holding threshold | 2E000000 |
| 2 distance gate Holding threshold | 20000000 |
| 3 distance gate Holding threshold | 1E000000 |
| 4 distance gate Holding threshold | 1E000000 |
| 5 distance gate Holding threshold | 1E000000 |
| 6 distance gate Holding threshold | 1E000000 |
| 7 distance gate Holding threshold | 1E000000 |
| Frame end | 04030201 |

```text
FD FC FB FA  44 00  73 01  00 00
32 00 00 00  2E 00 00 00  22 00 00 00  20 00 00 00
20 00 00 00  20 00 00 00  20 00 00 00  20 00 00 00
32 00 00 00  2E 00 00 00  20 00 00 00  1E 00 00 00
1E 00 00 00  1E 00 00 00  1E 00 00 00  1E 00 00 00
04 03 02 01
```

#### 7.3.10. Write the SNR parameter command

This command is used to set the trigger and hold SNR parameters of the sensor.

Command word: 0x7400

Command value: (2-byte parameter word + 4-byte parameter value) * N

Return value: 2-byte ACK status (0 succeeded, 1 failed)

Send data: (example:

08 Distance gate trigger SNR =15; 09 Distance gate trigger SNR = 15; 10 Distance gate trigger SNR = 15;

11 Distance gate trigger SNR = 15: 12 Distance gate trigger SNR = 15; 13 Distance gate trigger SNR = 15;

14 Distance gate trigger SNR = 15; 15 Distance gate trigger SNR = 15;

08 Distance gate hold SNR = 09; 09 Distance gate hold SNR = 09; 10 Distance gate hold SNR = 09;

11 Distance gate hold SNR = 09; 12 Distance gate hold SNR = 09; 13 Distance gate hold SNR = 09;

14 Distance gate hold SNR = 09; 15 Distance gate hold SNR = 09)

| Field | Bytes (as printed) |
|---|---|
| Frame head | FDFCFBFA |
| Intra-frame data length | 6200 |
| Command word | 7400 |
| 8 Distance gate trigger SNR | 00000F 000000 |
| 9 Distance gate trigger SNR | 01000F 000000 |
| 10 Distance gate trigger SNR | 02000F 000000 |
| 11 Distance gate trigger SNR | 03000F 000000 |
| 12 Distance gate trigger SNR | 04000F 000000 |
| 13 Distance gate trigger SNR | 05000F 000000 |
| 14 Distance gate trigger SNR | 06000F 000000 |
| 15 Distance gate trigger SNR | 07000F 000000 |
| 8 Distance gate hold SNR | 080009 000000 |
| 9 Distance gate hold SNR | 090009 000000 |
| 10 Distance gate hold SNR | 0A0009 000000 |
| 11 Distance gate hold SNR | 0B0009 000000 |
| 12 Distance gate hold SNR | 0C0009 000000 |
| 13 Distance gate hold SNR | 0D0009 000000 |
| 14 Distance gate hold SNR | 0E0009 000000 |
| 15 Distance gate hold SNR | 0F0009 000000 |
| Frame end | 04030201 |

```text
FD FC FB FA  62 00  74 00
00 00  0F 00 00 00
01 00  0F 00 00 00
02 00  0F 00 00 00
03 00  0F 00 00 00
04 00  0F 00 00 00
05 00  0F 00 00 00
06 00  0F 00 00 00
07 00  0F 00 00 00
08 00  09 00 00 00
09 00  09 00 00 00
0A 00  09 00 00 00
0B 00  09 00 00 00
0C 00  09 00 00 00
0D 00  09 00 00 00
0E 00  09 00 00 00
0F 00  09 00 00 00
04 03 02 01
```

ACK(Success):

| Frame head | Intra-frame data length | Command word | ACK | Frame end |
|---|---|---|---|---|
| FDFCFBFA | 0400 | 7401 | 0000 | 04030201 |

```text
FD FC FB FA  04 00  74 01  00 00  04 03 02 01
```

Table 5-4 describe the definition of 8 to 15 range gate trigger and hold SNR parameter name.

**Table 5-4 Definition of trigger and hold SNR parameter word**

| Parameter name | Parameter word |
|---|---|
| Trigger SNR (8~15 distance gate) | 0~7 |
| Hold SNR (8~15 distance gate) | 8~15 |

> Note (converter): for the SNR commands, parameter words 0-7 address distance gates 8-15 (trigger) and parameter
> words 8-15 address distance gates 8-15 (hold). The same parameter words address gates 0-7 in the threshold
> commands 0x7200/0x7300.

#### 7.3.11. Read the SNR parameter command

This command is used to read the trigger and hold SNR parameters of the sensor.

Command word: 0x7500

Command value: (2-byte parameter word) * N

Return value: (4-byte parameter value) * N

Send data:

| Field | Bytes (as printed) |
|---|---|
| Frame head | FDFCFBFA |
| Intra-frame data length | 2200 |
| Command word | 7500 |
| 8 Distance gate trigger SNR | 0000 |
| 9 Distance gate trigger SNR | 0100 |
| 10 Distance gate trigger SNR | 0200 |
| 11 Distance gate trigger SNR | 0300 |
| 12 Distance gate trigger SNR | 0400 |
| 13 Distance gate trigger SNR | 0500 |
| 14 Distance gate trigger SNR | 0600 |
| 15 Distance gate trigger SNR | 0700 |
| 8 Distance gate hold SNR | 0800 |
| 9 Distance gate hold SNR | 0900 |
| 10 Distance gate hold SNR | 0A00 |
| 11 Distance gate hold SNR | 0B00 |
| 12 Distance gate hold SNR | 0C00 |
| 13 Distance gate hold SNR | 0D00 |
| 14 Distance gate hold SNR | 0E00 |
| 15 Distance gate hold SNR | 0F00 |
| Frame end | 04030201 |

```text
FD FC FB FA  22 00  75 00
00 00  01 00  02 00  03 00  04 00  05 00  06 00  07 00
08 00  09 00  0A 00  0B 00  0C 00  0D 00  0E 00  0F 00
04 03 02 01
```

ACK(Success): (Example:

08 Distance gate trigger SNR =15; 09 Distance gate trigger SNR = 15; 10 Distance gate trigger SNR = 15;

11 Distance gate trigger SNR = 15: 12 Distance gate trigger SNR = 15; 13 Distance gate trigger SNR = 15;

14 Distance gate trigger SNR = 15; 15 Distance gate trigger SNR = 15; 08 Distance gate hold SNR = 09;

09 Distance gate hold SNR = 09; 10 Distance gate hold SNR = 09; 11 Distance gate hold SNR = 09;

12 Distance gate hold SNR = 09; 13 Distance gate hold SNR = 09; 14 Distance gate hold SNR = 09;

15 Distance gate hold SNR = 09)

| Field | Bytes (as printed) |
|---|---|
| Frame head | FDFCFBFA |
| Intra-frame data length | 4400 |
| Command word | 7501 |
| ACK | 0000 |
| 8 distance gate Trigger threshold | 0F000000 |
| 9 distance gate Trigger threshold | 0F000000 |
| 10 distance gate Trigger threshold | 0F000000 |
| 11 distance gate Trigger threshold | 0F000000 |
| 12 distance gate Trigger threshold | 0F000000 |
| 13 distance gate Trigger threshold | 0F000000 |
| 14 distance gate Trigger threshold | 0F000000 |
| 15 distance gate Trigger threshold | 0F000000 |
| 8 distance gate Holding threshold | 09000000 |
| 9 distance gate Holding threshold | 09000000 |
| 10 distance gate Holding threshold | 09000000 |
| 11 distance gate Holding threshold | 09000000 |
| 12 distance gate Holding threshold | 09000000 |
| 13 distance gate Holding threshold | 09000000 |
| 14 distance gate Holding threshold | 09000000 |
| 15 distance gate Holding threshold | 09000000 |
| Frame end | 04030201 |

```text
FD FC FB FA  44 00  75 01  00 00
0F 00 00 00  0F 00 00 00  0F 00 00 00  0F 00 00 00
0F 00 00 00  0F 00 00 00  0F 00 00 00  0F 00 00 00
09 00 00 00  09 00 00 00  09 00 00 00  09 00 00 00
09 00 00 00  09 00 00 00  09 00 00 00  09 00 00 00
04 03 02 01
```

> Note (converter): the ACK field names in the PDF say "Trigger threshold" / "Holding threshold" although the
> values are the trigger/hold SNR values (kept as printed).

## 8. Installation and detection range

The recommended installation method of HLK-LD2410S is wall mounting. Figure 6-1 shows the position of the millimeter
wave sensor when it is mounted on a wall. Where the X-axis direction is 0°, the Z-axis direction is 90°, and the
Y-axis is perpendicular to the X-Z plane (also called the normal line direction).

![Figure 6-1 Sensor orientation diagram](img/user_manual/sensor_orientation.png)

*Figure 6-1 Sensor orientation diagram: same drawing as Pic 5-1 (module upright with X axis to the left, Z axis up,
Y axis out of the board, origin O at the radar chip).*

The recommended wall mounting height is 1.5 to 2 m. In this case, the maximum motion sensing range of the
HLK-LD2410S in the default configuration is a conical space with a normal direction of 8 m and an Angle of ±60°
between the horizontal and pitching directions, as shown in Figure 6-2.

![Figure 6-2 Schematic diagram of HLK-LD2410S detection range (wall hanging)](img/user_manual/detection_range_wall_mounted.png)

*Figure 6-2 Schematic diagram of HLK-LD2410S detection range (wall hanging): same drawing as Pic 5-2 ("Wall",
"Millimeter wave sensor", "Height 1.5 ~ 2 m" [translated], beam towards a walking person, 8 m floor length).*

When the mounting height is 1.5 m, Figure 6-3 shows the detection range of the HLK-LD2410S for the stationary,
micro-moving, and moving human body in all directions.

![Figure 6-3 Sensing range for wall mounting](img/user_manual/sensing_range_wall_mounting_polar.png)

*Figure 6-3 Sensing range for wall mounting: same polar chart as Pic 5-3 ("Stationary" blue about 4 m,
"Micro-motion" orange about 6-7 m, "Moving" grey about 8 m, within roughly ±60° [translated]).*

> Note (converter): sections 8 and 9 use figure numbers 6-x and 7-x, which are also used in sections 6 and 9.

## 9. Mechanical dimensions

Figure 7-1 shows the mechanical dimensions of the hardware LD2410S. All units are mm. The LD2410S has a plate
thickness of 1.2mm with a tolerance of ±10%.

![Figure 7-1 Hardware LD2410S Mechanical dimensions](img/user_manual/mechanical_dimensions.png)

*Figure 7-1 Hardware LD2410S Mechanical dimensions: same drawing as Pic 6-1 ("TOP layer" and "Bottom layer",
20.00 × 20.00, header pitch 2.54, first hole 1.62 / 1.54 from the edge) with the note "Unit: millimeter"
[translated].*

## 10. Installation instructions

**Millimeter wave sensor housing requirements**

If the millimeter wave sensor needs to be installed with a housing, the housing must have good transmittance in the
24 GHz band and must not contain metals or materials that shield electromagnetic waves. For more precautions, please
refer to "MMWAVE Sensor Radome Design Guide_Hi-Link".

**Installation environment requirements**

- This product needs to be installed in a suitable environment, if used in the following environments, the
  detection effect will be affected;
- There are non-human objects in continuous motion in the sensing area, such as animals, curtains that continue to
  swing and large green plants facing the tuyere;
- There is a large area of strong reflection plane in the sensing area, and the strong reflection will cause
  interference to the sensor antenna;
- When mounting on the wall, it is necessary to consider external interference factors such as air conditioners and
  electric fans on the top of the room.

**Precautions during installation**

- Try to ensure that the radar antenna is facing the area to be detected, and that the antenna is open around it.
- To ensure that the installation position of the millimeter wave sensor is firm and stable, the shaking of the
  sensor itself will affect the detection effect.
- Ensure that there is no movement or vibration on the back of the millimeter wave sensor. Due to the penetrating
  nature of millimeter waves, the antenna back lobe may detect moving objects on the back of the sensor. A metal
  shield or a metal backplane can be used to shield the antenna back flap to reduce the impact of objects on the
  back of the sensor.
- When there are multiple millimeter wave sensors in the 24 GHz band, do not beam correctly and install them as far
  away as possible to avoid possible mutual interference.

**Power supply precautions**

The input voltage range of the power supply is 3.0V ~ 3.6V, and the power supply ripple has no obvious spectral peak
within 100 kHz. This scheme is a reference design, users need to consider the corresponding ESD and lightning surge
electromagnetic compatibility design.

## 11. Precautions

**Maximum detectable range**

The maximum detection range of the sensor HLK-LD2410S is 8 m radial distance. Within the detection range, the
sensor reports the straight-line distance between the target and the sensor.

**Maximum distance and accuracy**

Theoretically, the measuring error of the sensor in this reference scheme is ± 0.35m; Due to the different body
type, state and RCS of the human target, the ranging accuracy will fluctuate, and the farthest detection distance
will also fluctuate.

**Target disappearance delay time**

When the millimeter wave sensor detects that there is no human body in the target area, it will not immediately
report the "no one" state in the area, but a delay. The delayed reporting mechanism is as follows: once no human
target is detected within the test range, the sensor will turn on the timing, which is the duration of no one. If no
one is detected continuously during the timing, the state of "no one" will be reported after the end of the timing.
If someone is detected during this time period, the timer ends immediately, updates the timer, and reports the
target information.

## 12. Version history

| Version | Time | Modification |
|---|---|---|
| 1.00 | 2023/10/12 | First edition |
| 1.1 | 2023/10/21 | Modify some parameter descriptions |
| 1.2 | 2023/10/31 | Modify the connection graph error description |

## Statement

Technical and reliability data (including data sheets), design resources (including reference designs), application
or other design recommendations, network tools, security information and other resources (" these Resources ") are
provided "as is" by Hi-Link without warranty of any kind, express or implied, and without warranty of any kind.
Including, but not limited to, express or implied warranties of fitness, fitness for a particular purpose, or
non-infringement of any third party intellectual property rights. It specifically disclaims liability for any
necessary or incidental damages, including but not limited to, arising from the application or the use of any of
our products and circuits.

Hi-Link reserves the right to publish information in this document (including but not limited to metrics and product
descriptions) and any changes to the Company's products involved without notice, and this document automatically
supersedes and replaces all information provided in previous versions of the same document number file.

These resources are available to skilled developers who design with Hi-Link products. You will be solely responsible
for: (1) selecting the appropriate Hi-Link products for your application, (2) designing, validating, and operating
your application and products throughout its life cycle, and (3) ensuring that your application meets all
applicable standards, regulations, and laws, as well as any other functional safety, information security,
regulatory, or other requirements.

Hi-Link grants you the right to use these resources only for the development of the application of Hi-Link products
described in this resource. Without the permission of Hi-Link, no unit or individual may arbitrarily extract, copy
part or all of these resources, and may not be transmitted in any form. You are not entitled to use any other
Hi-Link intellectual property or any third party intellectual property. You shall indemnify the Company and its
representatives in full for any claims, damages, costs, losses and liabilities arising out of the use of these
resources, for which the Company shall not be liable.

The products offered by Hi-Link are subject to Hi-Link's Terms of Sale or other applicable terms that accompany
Hi-Link products. The provision of these resources does not extend or otherwise alter the applicable warranties or
warranty disclaimers issued by Hi-Link with respect to Hi-Link products.

## Technical support and contact way

*Hi-Link logo.*

**Shenzhen Hi-Link Electronic Co., Ltd**

Address: 17F Building E, Xinghe WORLD, Minzhi Street, Long Hua district, Shenzhen 518131

Phone: 0755-23152658/83575155

Email: sales@hlktech.com

Website: <https://www.hlktech.net/>
