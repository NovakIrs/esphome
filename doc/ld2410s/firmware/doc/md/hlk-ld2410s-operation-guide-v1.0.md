# HLK-LD2410S Operation Guide

| Field | Value |
| --- | --- |
| **Title** | HLK-LD2410S Operation Guide |
| **Vendor** | Shenzhen Hi-Link Electronic Co., Ltd. |
| **Version** | 1.0 (file name "HLK-LD2410S Operation Guide1.0 .pdf") |
| **Source** | [HLK-LD2410S_Operation_Guide-en-1.0.pdf](../raw/HLK-LD2410S_Operation_Guide-en-1.0.pdf); downloaded from the public Google Drive folder <https://drive.google.com/drive/folders/1wC8KC-DaNavNbpeVouZ1HdiBzZ9YrAcg> as "HLK-LD2410S Operation Guide1.0 .pdf" |

> Converted to Markdown from the vendor PDF; content unchanged except formatting. Anything not in English was
> translated to English and marked [translated].
>
> Each figure and screenshot is shown as an image, followed by a short italic description. Lines starting with
> "Note (converter):" are not part of the vendor document; they point out places where the source looks inconsistent.

## Table of contents

- [1. Wiring tutorial](#1-wiring-tutorial)
- [2. Test whether the module is working properly](#2-test-whether-the-module-is-working-properly)
  - [2.1 Install driver files](#21-install-driver-files)
  - [2.2 View serial port data](#22-view-serial-port-data)
    - [2.2.1 Default reported data](#221-default-reported-data)
    - [2.2.2 Check if sending and receiving commands are normal](#222-check-if-sending-and-receiving-commands-are-normal)
  - [2.3 Simple test](#23-simple-test)
    - [2.3.1 Default parameters](#231-default-parameters)
    - [2.3.2 Simple test](#232-simple-test)
- [3. Notes and Frequently Asked Questions](#3-notes-and-frequently-asked-questions)
  - [3.1 Firmware and host computer compatibility](#31-firmware-and-host-computer-compatibility)
  - [3.2 Detailed Explanation of Old Version Host Computer Parameters](#32-detailed-explanation-of-old-version-host-computer-parameters)
    - [3.2.1 Minimum detection distance and maximum detection distance](#321-minimum-detection-distance-and-maximum-detection-distance)
    - [3.2.2 Why can the module's detection range be set to 8.4 meters when it is 8 meters?](#322-why-can-the-modules-detection-range-be-set-to-84-meters-when-it-is-8-meters)
    - [3.2.3 Why is the minimum distance threshold set to 1.4 meters? Can a distance of 1.4 meters still be detected?](#323-why-is-the-minimum-distance-threshold-set-to-14-meters-can-a-distance-of-14-meters-still-be-detected)
    - [3.2.4 What is a distance gate?](#324-what-is-a-distance-gate)
    - [3.2.5 What is the relationship between distance and threshold?](#325-what-is-the-relationship-between-distance-and-threshold)
    - [3.2.6 Trigger threshold and trigger signal-to-noise ratio threshold? Hold threshold and hold signal-to-noise ratio threshold? What are they?](#326-trigger-threshold-and-trigger-signal-to-noise-ratio-threshold-hold-threshold-and-hold-signal-to-noise-ratio-threshold-what-are-they)
    - [3.2.7 What are the status reporting frequency and distance reporting frequency?](#327-what-are-the-status-reporting-frequency-and-distance-reporting-frequency)
  - [3.3 New version of host computer parameter details](#33-new-version-of-host-computer-parameter-details)
    - [3.3.1 What are trigger thresholds and hold thresholds?](#331-what-are-trigger-thresholds-and-hold-thresholds)
    - [3.3.2 What are the read/write sensor settings?](#332-what-are-the-readwrite-sensor-settings)
    - [3.3.3 What is the purpose of generating automatic thresholds?](#333-what-is-the-purpose-of-generating-automatic-thresholds)
    - [3.3.4 What is the time period when no one reports it?](#334-what-is-the-time-period-when-no-one-reports-it)
  - [3.4 How to upgrade firmware via OTA](#34-how-to-upgrade-firmware-via-ota)
  - [3.5 Frequently Asked Questions](#35-frequently-asked-questions)
    - [3.5.1 Serial port device failed to open?](#351-serial-port-device-failed-to-open)
    - [3.5.2 Failed to write/read parameters?](#352-failed-to-writeread-parameters)
    - [3.5.3 How to switch to standard data mode and parse standard data?](#353-how-to-switch-to-standard-data-mode-and-parse-standard-data)
    - [3.5.4 How to parse standard data?](#354-how-to-parse-standard-data)
- [4. Debug parameters](#4-debug-parameters)
  - [4.1 Use automatically generated threshold adjustment parameters](#41-use-automatically-generated-threshold-adjustment-parameters)
    - [4.1.1 Use the host computer to automatically generate thresholds](#411-use-the-host-computer-to-automatically-generate-thresholds)
    - [4.1.2 Automatically generate thresholds using serial port commands](#412-automatically-generate-thresholds-using-serial-port-commands)
  - [4.2 Fine-tuning parameters](#42-fine-tuning-parameters)

> Note (converter): the vendor's own table of contents uses slightly different titles than the body (for example
> "III. Notes and Common Issues (" with a stray bracket, "3.4 How to upgrade firmware", "3.2.3 Why is the minimum
> distance gate set to 1.4 meters, yet the target can still be detected within 1.4 meters?", "4.1.2 Automatically
> generate threshold", "IV. Debugging Parameter"). The headings below follow the body text.

## 1. Wiring tutorial

| 2410S pin | CH340 (Serial Port Small Board) |
| --- | --- |
| 3V3 | 3.3V |
| GND | GND |
| OT1 (defined as TX) | RX |
| RX | TX |

Table caption in the source: "Pin -> Corresponding wiring".

OT2 is defined as the OUT output pin and can be left unconnected.

![Wiring of HLK-LD2410S to a CH340 USB-serial board](img/operation_guide/01_wiring_ld2410s_ch340.png)

*Figure: photo of the HLK-LD2410S board (pins labelled OT2, RX, OT1, GND, 3V3) wired with jumper leads to a CH340
USB-to-serial adapter.*

## 2. Test whether the module is working properly

### 2.1 Install driver files

(1) Open the driver file, click install, and the driver installation will be completed after installation.

![CH340 driver installer (CH341SER.INF), "Install" button (translated)](img/operation_guide/02_ch340_driver_install.png)

![CH340 driver installer: "Driver installed successfully!" (translated)](img/operation_guide/03_ch340_driver_install_success.png)

*Figure: Windows file list showing `ch341ser.exe` (2024/8/1 9:15, application) and the "Driver install (X64)"
dialog [translated] with INF file `CH341SER.INF` (WCH.CN, USB-SERIAL CH340, 11/04/2011, 3.3.2011.11); an arrow
points at the "Install" button [translated]; a second dialog shows the message "Driver installed successfully!"
[translated].*

(2) After the driver is installed, connect the cable and you can see the device management port as shown in the
figure below.

![Device Manager: Ports (COM & LPT) shows "USB-SERIAL CH340 (COM27)" (translated)](img/operation_guide/04_device_manager_com_port.png)

*Figure: Windows Computer Management, Device Manager, "Ports (COM & LPT)" [translated] list: Silicon Labs CP210x USB
to UART Bridge (COM5), USB-SERIAL CH340 (COM25), USB-SERIAL CH340 (COM27) (highlighted by an arrow), Communications
Port (COM1) [translated].*

### 2.2 View serial port data

#### 2.2.1 Default reported data

> Note (converter): the source numbers this heading "2..2.1" (double dot).

The 2410S serial port has a default baud rate of 115200, 1 stop bit, and no parity bit. The default reported data is
shown in the figure below. The data is in little-endian format, with a distance of 0023, which is 35 in decimal.

```text
[16:36:10.082] Received ←◆6E 02 23 00 62
```

| Field | Bytes | Meaning |
| --- | --- | --- |
| Frame header | `6E` | |
| Target status | `02` | Someone is there |
| Target distance | `23 00` | 35 cm |
| Frame tail | `62` | |

```text
[16:37:22.270] Receive ←◆6E 00 00 00 62
```

| Field | Bytes | Meaning |
| --- | --- | --- |
| Frame header | `6E` | |
| Target status | `00` | No one |
| Target distance | `23 00` | 35 cm |
| Frame tail | `62` | |

> Note (converter): in the second example the received frame carries distance bytes `00 00`, but the vendor's field
> breakdown repeats "Target distance: 23 00 (35cm)" from the first example. Both are kept as printed.

![SSCOM serial tool showing the default minimal reports at 115200 baud, HEX display and HEX send enabled](img/operation_guide/05_sscom_default_report_data.png)

*Figure: SSCOM serial terminal log with repeated lines `6E 02 23 00 62` from 16:36:05 to 16:36:10.337, followed by
`6E 00 00 00 62` at 16:37:22.270 and 16:37:24.311 (highlighted). Arrows point at the "HEX display", "HEX send" and
"Add timestamp and packet display" options [translated] and the baud rate 115200; the status bar reads "COM27 closed
115200bps,8,1,None,None" [translated].*

#### 2.2.2 Check if sending and receiving commands are normal

Send the enable configuration command (`FD FC FB FA 04 00 FF 00 01 00 04 03 02 01`) and check for a reply. Normally,
data will stop being reported after the enable configuration command is replied to. You need to send parameter
commands within 3 seconds. If no command is sent within 3 seconds, it will automatically exit the configuration mode.

![SSCOM: enable configuration command and its ACK](img/operation_guide/06_sscom_enable_config_ack.png)

*Figure: SSCOM serial terminal log (transcribed below; the send/reply pair is highlighted in the screenshot).
SSCOM marks received lines with a Chinese "received" and sent lines with "sent"; shown here as RX and TX
[translated].*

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

Normal sending and receiving indicates that the module is working properly.

> Note (converter): in the screenshot, minimal `6E` frames resume about 3 seconds after the reply, which matches the
> automatic exit from configuration mode described above.

### 2.3 Simple test

#### 2.3.1 Default parameters

![Host tool HLK-LD2410S_TOOL v1.3.0.1, default parameters (firmware v1.1.1)](img/operation_guide/07_host_v1301_default_parameters.png)

*Figure: screenshot of HLK-LD2410S_TOOL v1.3.0.1, "Parameter view/settings" page [translated], connected on COM11 at
115200, showing "Version: v1.1.1, SN:12345678". Values shown (labels [translated]):*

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

*Buttons at the bottom [translated]: "Read sensor settings", "Write sensor settings", "Generate automatic
thresholds", "Save current configuration", "Reset". Left side: "Parameter view/settings", "Target information",
"Update firmware", "Serial port", "Baud rate", "Refresh", "Disconnect device".*

#### 2.3.2 Simple test

To test the radar's functionality, set the maximum detection range to 0.7 meters, the target disappearance delay to 10
seconds, the frequency to 8 Hz, and the response speed to fast. After modifying the parameters, write them back to the
sensor settings. To check if the writing was successful, you can read the settings again.

![Host tool v1.3.0.1: simple-test settings written, "Parameters written successfully" (translated)](img/operation_guide/08_host_v1301_simple_test_write.png)

*Figure: HLK-LD2410S_TOOL v1.3.0.1 on COM12 with numbered steps [translated]: (1) minimum detection distance 0,
(2) maximum detection distance 0.7, (3) status reporting frequency 8.0 Hz, (4) distance reporting frequency 8.0 Hz,
(5) response speed "Fast", (6) no-one reporting time 10 s, (7) "Write sensor settings", (8) the "Success" dialog
"Parameters written successfully" with "OK", (9) "Read sensor settings". Trigger thresholds are as in 2.3.1 (gates
02, 03, 10 and 11 are partly hidden by the dialog). Hold thresholds shown:*

| Gate | 00 | 01 | 02 | 03 | 04 | 05 | 06 | 07 | 08 | 09 | 10 | 11 | 12 | 13 | 14 | 15 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Hold threshold | 52 | 49 | 26 | 25 | 25 | 21 | 22 | 24 | 23 | 22 | 21 | 21 | 20 | 21 | 21 | 20 |

At this point, enter the target information page and check the status changes. If a person is within the detection
range of 0.7m, the status will be displayed in red.

![Target information page: status "Occupied", distance 0.35 m, estimated average current 0.55208 mA (translated)](img/operation_guide/09_host_v1301_target_occupied.png)

*Figure: "Target information" page [translated] with a red indicator: "Target status: occupied; Target distance:
0.35 m; Estimated average operating current (current configuration): 0.55208 mA" [translated]. Upper chart "Power vs
distance gate" [translated] (0-100 dB, lines for energy value, trigger threshold and hold threshold); lower chart
"Distance vs time" [translated] (0-0.7 m).*

The status turns green after leaving the detection range.

![Target information page: status "Unoccupied", distance 0.00 m, estimated average current 0.07524 mA (translated)](img/operation_guide/10_host_v1301_target_unoccupied.png)

*Figure: the same page with a green indicator: "Target status: unoccupied; Target distance: 0.00 m; Estimated average
operating current (current configuration): 0.07524 mA" [translated]; the distance-vs-time chart shows the red
(occupied) period between green (unoccupied) periods.*

If the status changes, it means that the module is working normally.

## 3. Notes and Frequently Asked Questions

### 3.1 Firmware and host computer compatibility

The 2410S comes in two firmware versions: old firmware (V1.1.0 and V1.0.1) and new firmware (V1.1.1), corresponding
to the old host computer (V1.2.0.15) and the new host computer (V1.3.0.1), respectively. If the corresponding host
computer is not used, reading or writing parameters will fail. The corresponding relationships are shown in the table
below:

| 2410S firmware | 2410S host computer |
| --- | --- |
| Versions 1.1.0 and 1.0.1 | V1.2.0.15 |
| V1.1.1 | V1.3.0.1 |

### 3.2 Detailed Explanation of Old Version Host Computer Parameters

![Old host tool HLK-LD2410S_TOOL v1.2.0.15](img/operation_guide/11_host_v12015_old_parameters.png)

*Figure: screenshot of HLK-LD2410S_TOOL v1.2.0.15 (old host tool) on COM1 at 115200. Values shown (labels
[translated]):*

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

*The tool also shows the hint "Signal-to-noise ratio: how many times higher than the noise the target must be"
[translated], and the buttons "Read sensor settings", "Write sensor settings", "Reset" [translated].*

#### 3.2.1 Minimum detection distance and maximum detection distance

If the minimum detection distance is set to 1.4 and the maximum detection distance is set to 8.4, then the yellow
shaded area is the detection area of the module.

![Detection area between the minimum (1.4 m, purple line) and maximum (8.4 m, red line) detection distance (labels translated)](img/operation_guide/12_min_max_detection_distance_diagram.png)

*Figure: sketch of the 2410S radiating a cone; a purple arc is labelled "This boundary line is the module's minimum
detection distance, 1.4 m" [translated] and a red arc "This boundary line is the module's farthest detection distance,
8.4 m" [translated]; the area between them is hatched yellow.*

#### 3.2.2 Why can the module's detection range be set to 8.4 meters when it is 8 meters?

The distance parameter can only be set in multiples of 0.7. That is to say, if you need to detect a distance of 6
meters, then you need to set the maximum detection distance to 6.3. Of course, if you set it directly to 6 meters,
after writing the parameter, it will be automatically saved as the closest number to your setting. That is to say, if
you input 6, after writing the parameter, it will automatically become 6.3.

#### 3.2.3 Why is the minimum distance threshold set to 1.4 meters? Can a distance of 1.4 meters still be detected?

It is generally not recommended to set a minimum distance gate; the default value should be kept at 0 because the
module's detection distance may have errors and cannot completely block the detection distance of the preceding
components.

#### 3.2.4 What is a distance gate?

Simply put, it's a distance with a total of 15 distance gates. Each distance gate is 0.7 meters, for a total distance
of 10.5 meters. However, the 2410S module actually only has a detection distance of 8 meters, meaning that only the
first 12 distance gates are effective.

![Distance gate: "One distance gate is 0.7 m; this segment is called one distance gate" (translated)](img/operation_guide/13_distance_gate_diagram.png)

*Figure: a horizontal arrow divided by small markers; the first segment is boxed and labelled "One distance gate is
0.7 m; we call this segment one distance gate" [translated].*

> Note (converter): the host tool and the standard data frame in 3.5.4 use 16 gates numbered 00-15, while this
> section says 15 gates (15 x 0.7 m = 10.5 m). Also, 12 gates x 0.7 m = 8.4 m, which is the maximum setting, while
> the stated detection distance is 8 m.

#### 3.2.5 What is the relationship between distance and threshold?

The resolution of a distance gate is 0.7 meters. This means that each distance gate has a corresponding threshold
parameter. For example, there are 8 distance gates from 00 to 07. 00 corresponds to 0 meters, 01 corresponds to 0-0.7
meters, 02 corresponds to 0.7-1.4 meters, and so on. 07 corresponds to 4.2-4.9 meters.

![One distance gate: "This is one distance gate. A gate has two thresholds, trigger and hold; the trigger threshold generally detects motion energy, the hold threshold generally detects static energy." (translated)](img/operation_guide/14_gate_trigger_hold_diagram.png)

*Figure: sketch of the radar cone with one band (arc segment) hatched green and labelled [translated]: "This is one
distance gate. A distance gate has two kinds of thresholds, a trigger threshold and a hold threshold. The trigger
threshold generally detects motion energy; the hold threshold generally detects static energy."*

#### 3.2.6 Trigger threshold and trigger signal-to-noise ratio threshold? Hold threshold and hold signal-to-noise ratio threshold? What are they?

The trigger threshold and the trigger signal-to-noise ratio threshold are the same; both are threshold values.
Initially, there were two interpretations because the parameter setting ranges for distance gates 00-07 and 08-15 were
different. To distinguish them, these two interpretations have now been unified as the trigger threshold for easier
understanding. The hold-hold threshold and the hold-signal-to-noise ratio threshold are similar.

#### 3.2.7 What are the status reporting frequency and distance reporting frequency?

Status reporting frequency: The frequency at which the sensor reports whether the object is occupied or unoccupied.

Distance reporting frequency: The frequency at which the sensor reports the distance to the target when there are
people present.

**0.5Hz means uploading once every 2 seconds, and 8Hz means uploading 8 times every 1 second.** *(shown in red in the
source)*

### 3.3 New version of host computer parameter details

![New host tool HLK-LD2410S_TOOL v1.3.0.1](img/operation_guide/15_host_v1301_new_parameters.png)

*Figure: screenshot of HLK-LD2410S_TOOL v1.3.0.1 (new host tool) on COM1 at 115200. Values shown (labels
[translated]):*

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

*Buttons [translated]: "Read sensor settings", "Write sensor settings", "Generate automatic thresholds", "Save current
configuration", "Reset", "Connect device".*

#### 3.3.1 What are trigger thresholds and hold thresholds?

The new version of the host computer's trigger threshold corresponds to the trigger threshold and trigger
signal-to-noise ratio threshold of the old version. Similarly, the hold threshold corresponds to the hold threshold
and hold signal-to-noise ratio threshold of the old version. Simply put, a threshold is a set limit; when the energy
value exceeds this threshold, it triggers. Radar works similarly: if the detected object's energy value exceeds the
set threshold, it triggers; otherwise, it doesn't.

#### 3.3.2 What are the read/write sensor settings?

Writing to the sensor means writing parameters, and reading from the sensor means reading parameters. After modifying
the parameters, you can write the settings, and the set parameters will be written in. When you need to read the
parameters, you use the "Read Sensor Settings" function.

#### 3.3.3 What is the purpose of generating automatic thresholds?

This is used to eliminate environmental interference. It is generally used to detect background noise in unmanned
environments. It is usually applicable under default parameters. If a person is not in the detection range but
someone is still detected, this function can be used.

To give an analogy, if the trigger threshold for 01 is 42 and the hold threshold for 01 is 42, but the environment is
empty, it will still keep triggering "someone is here". After using this function to detect the background noise, the
trigger threshold for 01 becomes 43 and the hold threshold for 01 becomes 43. When you detect it again, the state can
change from "someone is here" to "no one is here", and it will not keep triggering "someone is here".

#### 3.3.4 What is the time period when no one reports it?

Each distance gate has two thresholds: a trigger threshold and a hold threshold. Only when the energy values of all
distance gates fall below all thresholds, and this time limit is exceeded, will the system transition from a occupied
state to an unoccupied state. The default minimum is 10 seconds, which is currently limited by the internal algorithm
and cannot be further reduced.

### 3.4 How to upgrade firmware via OTA

Select the corresponding serial port and baud rate. Note that you should not click "Connect Device" at this time.
Next, click "Get Firmware Information", then select the path to the bin file, and finally click "Burn".

> Note (converter): despite "OTA" in the heading, the procedure shown is an upgrade over the serial port with the
> host tool.

![Update firmware page, step 1: "Select the matching serial port and baud rate" (translated)](img/operation_guide/16_ota_select_port.png)

*Figure 1: "Update firmware" page [translated] of HLK-LD2410S_TOOL on COM11 at 115200; step (1) "Select the matching
serial port and baud rate" [translated] (the "Connect device" button is greyed out). The page shows "Currently running
firmware: App0", "Device ID: 0x41503430" [translated], the buttons "Get firmware information", "Select bin file path",
"Burn", "Clear messages" [translated], and the file path
`E:\HLK documents collection\Radar module documents\2410S\HLK-LD2410S_(1.1.1)(2)\HLK-LD2410S_(1.1.1)\HLK-LD2410S(new_1.1.1)\HLK-LD2410S(new_1.1.1).bin`
(the first two folder names are Chinese in the screenshot; translated here).*

![Step 1: "Click Get firmware information"; step 2: "The device ID is now shown here" - current running firmware App0, device ID 0x41503430 (translated)](img/operation_guide/17_ota_get_firmware_info.png)

*Figure 2: step (1) "Click Get firmware information" and step (2) "At this point the message shows the device ID that
was obtained" [translated]; the message pane reads "Start getting firmware information / Device ID: 0x41503430"
[translated].*

![Step 1: select bin file path; step 2: Burn; step 3: progress - bin file size 50944 byte, checksum 0x0048f324, download progress 11.31% (translated)](img/operation_guide/18_ota_burn_progress.png)

*Figure 3: step (1) "Select bin file path", step (2) "Burn", step (3) progress bar; the message pane reads "Start
getting firmware information / Device ID: 0x41503430 / Downloading..." and below it "bin file size: 50944 byte,
Checksum: 0x0048f324, Download progress: 11.31%" [translated].*

![Message log: "Start getting firmware info / Device ID: 0x41503430 / Downloading... / Download successful!" (translated)](img/operation_guide/19_ota_download_success.png)

*Figure 4: the message pane (highlighted) ends with "Download successful!" [translated].*

### 3.5 Frequently Asked Questions

#### 3.5.1 Serial port device failed to open?

![Error dialog: "Failed to open serial port device" (COM8, baud rate 256000) (translated)](img/operation_guide/20_error_serial_open_failed.png)

*Figure: HLK-LD2410S_TOOL v1.3.0.1 with COM8 and baud rate 256000 selected, showing an "Error" dialog "Failed to open
serial port device" [translated] with an "OK" button.*

Solution:

1. Check the serial port number and baud rate to ensure they are selected correctly. The default baud rate is 115200.
2. Check if the wiring is incorrect, and whether TX and RX are reversed.
3. Third-party serial port tools and host computers cannot be used simultaneously. When opening the host computer, the
   third-party serial port tool must be closed.
4. The module wiring may be loose. You can try unplugging and replugging the serial port board and then restarting the
   host computer.

#### 3.5.2 Failed to write/read parameters?

![Error dialog "Failed to write parameters" in the HLK-LD2420_TOOL v1.2.0.0 (wrong tool for the 2410S) (translated)](img/operation_guide/21_error_write_failed_ld2420_tool.png)

*Figure: the wrong tool, HLK-LD2420_TOOL v1.2.0.0 (connected, "Version: v1.1.1"), showing an "Error" dialog "Failed to
write parameters" [translated]. This tool has a "Maximum distance gate" field (12), "Target disappearance delay time
(s)" (30) and decimal trigger/hold thresholds per gate (for example trigger 00 = 47.78, hold 00 = 46.02)
[translated].*

Solution:

Incorrect use of the host computer tool. Many users confuse the host computer tools for the 2410S and the 2420. In
this case, you need to first confirm which module you have. Generally, there will be silkscreen markings on the module
to identify it.

#### 3.5.3 How to switch to standard data mode and parse standard data?

(1) Send enable configuration command:

```text
FD FC FB FA 04 00 FF 00 01 00 04 03 02 01
```

(2) Send the standard data switching command:

```text
FD FC FB FA 08 00 7A 00 00 00 01 00 00 00 04 03 02 01
```

![SSCOM: switching to standard data mode, followed by standard report frames](img/operation_guide/22_sscom_switch_standard_mode.png)

*Figure: SSCOM serial terminal (COM17, 115200bps,8,1,None,None) with arrows at the "HEX display" and "HEX send" options
[translated]; the send box contains the switching command. The command part of the log reads:*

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

> Note (converter): the heading mentions parsing, but this section only shows switching; parsing is in 3.5.4. The
> section does not send an end-configuration command.

#### 3.5.4 How to parse standard data?

![Threshold parameter explanation (Chinese)](img/operation_guide/23_threshold_conversion_formula.png)

*Figure: text block in Chinese, translated [translated]:*

**Threshold parameter description:** Let N be the parameter configured in the host computer and M the parameter
configured over the serial port. The conversion between the host computer and serial port parameters is
`N = (10 * log10 M)`, `M = 10^(N/10)`. For example, if the serial port configures a threshold value of 65536 for
distance gate 0, the host computer shows `(10 * log10 65536) ≈ 48.16`. For example, if the host computer parameter
is set to 70, the corresponding serial port parameter is `10^(70/10) ≈ 10000000`; converting the command to
hexadecimal, with the little end first, gives: `0x80969800`.

> Note (converter): 10000000 is 0x00989680; "0x80969800" is the little-endian byte order `80 96 98 00` written as
> one hex number.

```text
[10:40:07.176]Receive ←◆F4 F3 F2 F1 46 00 01 02 69 00 46 00 BC 1B 00 00 66 3B 00 00 0E 0D 00 00 F4 01 00 00 9C 01 00 00 64 00 00 00 64 00 00 00 DF 00 00 00 3C 01 00 00 5C 03 00 00 9C 01 00 00 D8 02 00 00 90 01 00 00 3C 01 00 00 58 02 00 00 84 03 00 00 F8 F7 F6 F5
```

| Field | Bytes |
| --- | --- |
| Frame header | `F4 F3 F2 F1` |
| Intra-frame data length | `46 00` |
| Data type | `01` |
| Target status | `02` |
| Target distance | `69 00` |
| Reserved bits | `46 00` |
| Energy values of each distance gate | see table below |
| Frame end | `F8 F7 F6 F5` |

Energy value of gate 0: `BC 1B 00 00`. Calculation method is as follows:

![Calculator (programmer mode): HEX 1BBC = DEC 7,100](img/operation_guide/24_calc_hex_to_dec.png)

![Calculator (scientific mode): log(7100) × 10 = 38.512583487190752860928294350354](img/operation_guide/25_calc_log10.png)

*Figure: two Windows calculator screenshots [translated]: "Programmer" mode with HEX 1BBC = DEC 7,100 (highlighted),
and "Scientific" mode showing log(7100) × 10 = 38.5125834871907528609282943503540.*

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

> Note (converter): the source lists gates 9 and 10 as "door #9" and "door #10" (a translation slip for "gate").
> The length `46 00` (70) matches the payload: data type (1) + status (1) + distance (2) + reserved (2) + 16 gates x 4
> bytes. The reserved field also holds `46 00` in this example.

## 4. Debug parameters

### 4.1 Use automatically generated threshold adjustment parameters

#### 4.1.1 Use the host computer to automatically generate thresholds

Keep the area within the detection range unattended, and begin generating an automatic threshold. The parameters for
generating the threshold will not be modified by default, but will be automatically modified after 120 seconds.

![Host tool v1.3.0.1: "Generate auto threshold" (1) and the threshold generation dialog (2) (translated)](img/operation_guide/26_host_v1301_auto_threshold.png)

*Figure: HLK-LD2410S_TOOL v1.3.0.1 on COM8 ("Version: v1.1.1, SN:12345678"); step (1) click "Generate automatic
thresholds"; a "Threshold generation" dialog [translated] shows "Trigger threshold generation factor (dB): 2", "Hold
threshold generation factor (dB): 1", "Scan time (s): 120", the red warning "Keep the detection area unoccupied while
thresholds are generated!", "Generation progress: 1%" and step (2) a "Stop" button [translated]. Background settings:
min 0, max 0.7, 8.0 Hz / 8.0 Hz, Fast, 10 s.*

#### 4.1.2 Automatically generate thresholds using serial port commands

Send the following three commands in sequence. Note that after sending the enable configuration, you need to send the
next command within 3 seconds, otherwise it will be invalid.

```text
FD FC FB FA 04 00 FF 00 01 00 04 03 02 01                (Enable configuration instruction)
FD FC FB FA 08 00 09 00 02 00 01 00 78 00 04 03 02 01    (Generate automatic threshold instruction)
FD FC FB FA 02 00 FE 00 04 03 02 01                      (Disable enable configuration instructions)
```

> Note (converter): the parameters in the generate command (`02 00`, `01 00`, `78 00` = 120) match the dialog values
> in 4.1.1 (trigger factor 2, hold factor 1, scan time 120 s); the guide itself does not break the command down.

![SSCOM: auto-threshold commands and progress frames](img/operation_guide/27_sscom_auto_threshold_commands.png)

*Figure: SSCOM serial terminal (COM8, 115200bps,8,1,None,None) with the command exchange highlighted, followed by
progress frames labelled "Automatic threshold generation progress" [translated]. Transcription:*

```text
[16:13:37.153]RX←◆6E 00 00 00 62
[16:13:38.170]RX←◆6E 00 00 00 62
[16:13:38.959]TX→◇FD FC FB FA 04 00 FF 00 01 00 04 03 02 01
[16:13:38.965]RX←◆FD FC FB FA 08 00 FF 01 00 00 03 00 80 00 04 03 02 01
[16:13:39.993]TX→◇FD FC FB FA 08 00 09 00 02 00 01 00 78 00 04 03 02 01
[16:13:40.007]RX←◆FD FC FB FA 04 00 09 01 00 00 04 03 02 01
[16:13:42.807]TX→◇FD FC FB FA 02 00 FE 00 04 03 02 01
[16:13:42.823]RX←◆FD FC FB FA 04 00 FE 01 00 00 04 03 02 01
[16:13:42.938]RX←◆F4 F3 F2 F1 03 00 03 00 00 F8 F7 F6 F5   (partly hidden behind the highlight box)
[16:13:43.196]RX←◆F4 F3 F2 F1 03 00 03 00 00 F8 F7 F6 F5
[16:13:43.455]RX←◆F4 F3 F2 F1 03 00 03 00 00 F8 F7 F6 F5
[16:13:43.716]RX←◆F4 F3 F2 F1 03 00 03 00 00 F8 F7 F6 F5
[16:13:43.973]RX←◆F4 F3 F2 F1 03 00 03 01 00 F8 F7 F6 F5
[16:13:44.233]RX←◆F4 F3 F2 F1 03 00 03 01 00 F8 F7 F6 F5
[16:13:44.490]RX←◆F4 F3 F2 F1 03 00 03 01 00 F8 F7 F6 F5
[16:13:44.749]RX←◆F4 F3 F2 F1 03 00 03 01 00 F8 F7 F6 F5
[16:13:45.009]RX←◆F4 F3 F2 F1 03 00 03 01 00 F8 F7 F6 F5
[16:13:45.268]RX←◆F4 F3 F2 F1 03 00 03 02 00 F8 F7 F6 F5
[16:13:45.527]RX←◆F4 F3 F2 F1 03 00 03 02 00 F8 F7 F6 F5
[16:13:45.786]RX←◆F4 F3 F2 F1 03 00 03 02 00 F8 F7 F6 F5
[16:13:46.046]RX←◆F4 F3 F2 F1 03 00 03 02 00 F8 F7 F6 F5
[16:13:46.306]RX←◆F4 F3 F2 F1 03 00 03 02 00 F8 F7 F6 F5
[16:13:46.566]RX←◆F4 F3 F2 F1 03 00 03 03 00 F8 F7 F6 F5
[16:13:46.827]RX←◆F4 F3 F2 F1 03 00 03 03 00 F8 F7 F6 F5
[16:13:47.087]RX←◆F4 F3 F2 F1 03 00 03 03 00 F8 F7 F6 F5
[16:13:47.348]RX←◆F4 F3 F2 F1 03 00 03 03 00 F8 F7 F6 F5
[16:13:47.609]RX←◆F4 F3 F2 F1 03 00 03 03 00 F8 F7 F6 F5
[16:13:47.873]RX←◆F4 F3 F2 F1 03 00 03 04 00 F8 F7 F6 F5
[16:13:48.132]RX←◆F4 F3 F2 F1 03 00 03 04 00 F8 F7 F6 F5
[16:13:48.393]RX←◆F4 F3 F2 F1 03 00 03 04 00 F8 F7 F6 F5
[16:13:48.655]RX←◆F4 F3 F2 F1 03 00 03 04 00 F8 F7 F6 F5
[16:13:48.918]RX←◆F4 F3 F2 F1 03 00 03 05 00 F8 F7 F6 F5
[16:13:49.176]RX←◆F4 F3 F2 F1 03 00 03 05 00 F8 F7 F6 F5
[16:13:49.435]RX←◆F4 F3 F2 F1 03 00 03 05 00 F8 F7 F6 F5
[16:13:49.693]RX←◆F4 F3 F2 F1 03 00 03 05 00 F8 F7 F6 F5
[16:13:49.953]RX←◆F4 F3 F2 F1 03 00 03 05 00 F8 F7 F6 F5
[16:13:50.212]RX←◆F4 F3 F2 F1 03 00 03 06 00 F8 F7 F6 F5
[16:13:50.471]RX←◆F4 F3 F2 F1 03 00 03 06 00 F8 F7 F6 F5
[16:13:50.730]RX←◆F4 F3 F2 F1 03 00 03 06 00 F8 F7 F6 F5
[16:13:50.988]RX←◆F4 F3 F2 F1 03 00 03 06 00 F8 F7 F6 F5
[16:13:51.249]RX←◆F4 F3 F2 F1 03 00 03 06 00 F8 F7 F6 F5
[16:13:51.507]RX←◆F4 F3 F2 F1 03 00 03 07 00 F8 F7 F6 F5
[16:13:51.767]RX←◆F4 F3 F2 F1 03 00 03 07 00 F8 F7 F6 F5
```

> Note (converter): the guide does not explain the progress frame (`F4 F3 F2 F1 03 00 03 xx 00 F8 F7 F6 F5`). The
> byte that counts up (`00` to `07`) appears to be the progress value; this is not stated in the source. The
> standard-data heading `F4 F3 F2 F1` is reused here with data type `03`.

### 4.2 Fine-tuning parameters

The fine-tuning parameters here are based on the automatically generated thresholds. According to the above
understanding of the trigger threshold and hold threshold, the values of the trigger threshold and hold threshold are
adjusted accordingly.

1. Increase the trigger threshold value if accidental activation is likely.
2. If it is difficult to trigger, lower the trigger threshold value.
3. If the situation cannot be maintained, the time for no one to report can be appropriately extended and the value of
   the maintenance threshold can be lowered.
4. When there are always people present, the value of the holding threshold can be appropriately increased.

> Note (converter): "maintenance threshold" and "holding threshold" in items 3 and 4 refer to the hold threshold.
