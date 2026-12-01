Converted from [HLK-LD2410S_Operation_Guide-1.0.pdf](../raw/HLK-LD2410S_Operation_Guide-1.0.pdf) (Hi-Link).

# HLK-LD2410S Operation Guide

Shenzhen Hi-Link Electronic Co., Ltd.

## 1. Wiring tutorial

Pin -> Corresponding wiring

| 2410S pin | CH340 (Serial Port Small Board) |
|---|---|
| 3V3 | 3.3V |
| GND | GND |
| OT1 (defined as TX) | RX |
| RX | TX |

OT2 is defined as the OUT output pin and can be left unconnected.

![Wiring of HLK-LD2410S to a CH340 USB-serial board](img/operation_guide/01_wiring_ld2410s_ch340.png)

## 2. Test whether the module is working properly

### 2.1 Install driver files

(1) Open the driver file, click install, and the driver installation will be completed after installation.

![CH340 driver installer (CH341SER.INF), "Install" button (translated)](img/operation_guide/02_ch340_driver_install.png)

![CH340 driver installer: "Driver installed successfully!" (translated)](img/operation_guide/03_ch340_driver_install_success.png)

(2) After the driver is installed, connect the cable and you can see the device management port as shown in the figure below.

![Device Manager: Ports (COM & LPT) shows "USB-SERIAL CH340 (COM27)" (translated)](img/operation_guide/04_device_manager_com_port.png)

### 2.2 View serial port data

#### 2.2.1 Default reported data

The 2410S serial port has a default baud rate of 115200, 1 stop bit, and no parity bit. The default reported data is shown in the figure below. The data is in little-endian format, with a distance of 0023, which is 35 in decimal.

```
[16:36:10.082] Received ←◆6E 02 23 00 62
```

Frame header: 6E Target status: 02 (Someone is there) Target distance: 23 00 (35cm) Frame tail: 62

```
[16:37:22.270] Receive ←◆6E 00 00 00 62
```

Frame header: 6E Target status: 00 (No one) Target distance: 23 00 (35cm) Frame tail: 62

> Note (converter): the PDF says "23 00 (35cm)" for the second frame as well, although the bytes shown are `00 00`.

![SSCOM serial tool showing the default minimal reports at 115200 baud, HEX display and HEX send enabled](img/operation_guide/05_sscom_default_report_data.png)

#### 2.2.2 Check if sending and receiving commands are normal

Send the enable configuration command (`FD FC FB FA 04 00 FF 00 01 00 04 03 02 01`) and check for a reply. Normally, data will stop being reported after the enable configuration command is replied to. You need to send parameter commands within 3 seconds. If no command is sent within 3 seconds, it will automatically exit the configuration mode.

Exchange shown in the screenshot (transcribed):

```
[16:57:53.655] Recv ←◆6E 00 00 00 62
[16:57:55.908] Send →◇FD FC FB FA 04 00 FF 00 01 00 04 03 02 01
[16:57:55.914] Recv ←◆FD FC FB FA 08 00 FF 01 00 00 03 00 80 00 04 03 02 01
[16:57:58.933] Recv ←◆6E 00 00 00 62
```

![SSCOM: enable configuration command and its ACK](img/operation_guide/06_sscom_enable_config_ack.png)

Normal sending and receiving indicates that the module is working properly.

### 2.3 Simple test

#### 2.3.1 Default parameters

![Host tool HLK-LD2410S_TOOL v1.3.0.1, default parameters (firmware v1.1.1)](img/operation_guide/07_host_v1301_default_parameters.png)

Values shown in the screenshot (labels translated):

| Parameter | Default |
|---|---|
| Minimum detection distance (m) | 0 |
| Maximum detection distance (m) | 8.4 |
| Status reporting frequency (Hz) | 4.0 |
| Distance reporting frequency (Hz) | 0.5 |
| Response speed | Normal (other option: Fast) |
| No-one reporting time (s) | 40 |

Trigger threshold (10~95dB):

| Gate | 00 | 01 | 02 | 03 | 04 | 05 | 06 | 07 | 08 | 09 | 10 | 11 | 12 | 13 | 14 | 15 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Trigger | 48 | 42 | 36 | 34 | 32 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 |

Hold threshold (10~95dB):

| Gate | 00 | 01 | 02 | 03 | 04 | 05 | 06 | 07 | 08 | 09 | 10 | 11 | 12 | 13 | 14 | 15 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Hold | 45 | 42 | 33 | 32 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 |

Other fields: serial port COM11, baud rate 115200, Version: v1.1.1, SN:12345678. Buttons (translated): Read sensor settings, Write sensor settings, Generate auto threshold, Save current configuration, Reset. Left menu (translated): Parameter view/settings, Target information, Update firmware.

#### 2.3.2 Simple test

To test the radar's functionality, set the maximum detection range to 0.7 meters, the target disappearance delay to 10 seconds, the frequency to 8 Hz, and the response speed to fast. After modifying the parameters, write them back to the sensor settings. To check if the writing was successful, you can read the settings again.

![Host tool v1.3.0.1: simple-test settings written, "Parameters written successfully" (translated)](img/operation_guide/08_host_v1301_simple_test_write.png)

Values in the screenshot (numbered steps 1-9 in the figure): minimum detection distance 0, maximum detection distance 0.7, status reporting frequency 8.0 Hz, distance reporting frequency 8.0 Hz, response speed Fast, no-one reporting time 10 s; then "Write sensor settings" (7), confirm dialog (8), "Read sensor settings" (9). Thresholds shown:

| Gate | 00 | 01 | 02 | 03 | 04 | 05 | 06 | 07 | 08 | 09 | 10 | 11 | 12 | 13 | 14 | 15 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Trigger | 48 | 42 | 36 | 34 | 32 | 31 | 31 | 31 | 31 | 31 | (hidden) | (hidden) | 31 | 31 | 31 | 31 |
| Hold | 52 | 49 | 26 | 25 | 25 | 21 | 22 | 24 | 23 | 22 | 21 | 21 | 20 | 21 | 21 | 20 |

At this point, enter the target information page and check the status changes. If a person is within the detection range of 0.7m, the status will be displayed in red.

![Target information page: status "Occupied", distance 0.35 m, estimated average current 0.55208 mA (translated)](img/operation_guide/09_host_v1301_target_occupied.png)

The status turns green after leaving the detection range.

![Target information page: status "Unoccupied", distance 0.00 m, estimated average current 0.07524 mA (translated)](img/operation_guide/10_host_v1301_target_unoccupied.png)

If the status changes, it means that the module is working normally.

## 3. Notes and Frequently Asked Questions

### 3.1 Firmware and host computer compatibility

The 2410S comes in two firmware versions: old firmware (V1.1.0 and V1.0.1) and new firmware (V1.1.1), corresponding to the old host computer (V1.2.0.15) and the new host computer (V1.3.0.1), respectively. If the corresponding host computer is not used, reading or writing parameters will fail. The corresponding relationships are shown in the table below:

| 2410S firmware | 2410S host computer |
|---|---|
| Versions 1.1.0 and 1.0.1 | V1.2.0.15 |
| V1.1.1 | V1.3.0.1 |

### 3.2 Detailed Explanation of Old Version Host Computer Parameters

![Old host tool HLK-LD2410S_TOOL v1.2.0.15](img/operation_guide/11_host_v12015_old_parameters.png)

Values shown in the screenshot (labels translated): minimum detection distance (m) 0, maximum detection distance (m) 2.80, status reporting frequency 8.0, distance reporting frequency 8.0, response speed Fast, no-one reporting time (s) 10.

| Group | Range | 00 | 01 | 02 | 03 | 04 | 05 | 06 | 07 |
|---|---|---|---|---|---|---|---|---|---|
| Trigger threshold | 10~95dB | 48 | 42 | 36 | 34 | 32 | 31 | 31 | 31 |
| Hold threshold | 10~95dB | 45 | 42 | 36 | 33 | 32 | 28 | 28 | 28 |

| Group | Range | 08 | 09 | 10 | 11 | 12 | 13 | 14 | 15 |
|---|---|---|---|---|---|---|---|---|---|
| Trigger SNR threshold | 5~63dB | 11 | 11 | 11 | 11 | 11 | 11 | 11 | 11 |
| Hold SNR threshold | 5~63dB | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 |

Note in the tool (translated): "SNR: how many times the target must be higher than the noise".

#### 3.2.1 Minimum detection distance and maximum detection distance

If the minimum detection distance is set to 1.4 and the maximum detection distance is set to 8.4, then the yellow shaded area is the detection area of the module.

![Detection area between the minimum (1.4 m, purple line) and maximum (8.4 m, red line) detection distance (labels translated)](img/operation_guide/12_min_max_detection_distance_diagram.png)

#### 3.2.2 Why can the module's detection range be set to 8.4 meters when it is 8 meters?

The distance parameter can only be set in multiples of 0.7. That is to say, if you need to detect a distance of 6 meters, then you need to set the maximum detection distance to 6.3. Of course, if you set it directly to 6 meters, after writing the parameter, it will be automatically saved as the closest number to your setting. That is to say, if you input 6, after writing the parameter, it will automatically become 6.3.

#### 3.2.3 Why is the minimum distance threshold set to 1.4 meters? Can a distance of 1.4 meters still be detected?

It is generally not recommended to set a minimum distance gate; the default value should be kept at 0 because the module's detection distance may have errors and cannot completely block the detection distance of the preceding components.

#### 3.2.4 What is a distance gate?

Simply put, it's a distance with a total of 15 distance gates. Each distance gate is 0.7 meters, for a total distance of 10.5 meters. However, the 2410S module actually only has a detection distance of 8 meters, meaning that only the first 12 distance gates are effective.

![Distance gate: "One distance gate is 0.7 m; this segment is called one distance gate" (translated)](img/operation_guide/13_distance_gate_diagram.png)

#### 3.2.5 What is the relationship between distance and threshold?

The resolution of a distance gate is 0.7 meters. This means that each distance gate has a corresponding threshold parameter. For example, there are 8 distance gates from 00 to 07. 00 corresponds to 0 meters, 01 corresponds to 0-0.7 meters, 02 corresponds to 0.7-1.4 meters, and so on. 07 corresponds to 4.2-4.9 meters.

![One distance gate: "This is one distance gate. A gate has two thresholds, trigger and hold; the trigger threshold generally detects motion energy, the hold threshold generally detects static energy." (translated)](img/operation_guide/14_gate_trigger_hold_diagram.png)

#### 3.2.6 Trigger threshold and trigger signal-to-noise ratio threshold? Hold threshold and hold signal-to-noise ratio threshold? What are they?

The trigger threshold and the trigger signal-to-noise ratio threshold are the same; both are threshold values. Initially, there were two interpretations because the parameter setting ranges for distance gates 00-07 and 08-15 were different. To distinguish them, these two interpretations have now been unified as the trigger threshold for easier understanding. The hold-hold threshold and the hold-signal-to-noise ratio threshold are similar.

#### 3.2.7 What are the status reporting frequency and distance reporting frequency?

Status reporting frequency: The frequency at which the sensor reports whether the object is occupied or unoccupied.

Distance reporting frequency: The frequency at which the sensor reports the distance to the target when there are people present.

0.5Hz means uploading once every 2 seconds, and 8Hz means uploading 8 times every 1 second.

### 3.3 New version of host computer parameter details

![New host tool HLK-LD2410S_TOOL v1.3.0.1](img/operation_guide/15_host_v1301_new_parameters.png)

Values shown in the screenshot (labels translated): minimum detection distance (m) 0, maximum detection distance (m) 5.6, status reporting frequency (Hz) 4.0, distance reporting frequency (Hz) 4.0, response speed Fast, no-one reporting time (s) 40.

| Gate | 00 | 01 | 02 | 03 | 04 | 05 | 06 | 07 | 08 | 09 | 10 | 11 | 12 | 13 | 14 | 15 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Trigger (10~95dB) | 48 | 42 | 36 | 34 | 32 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 |
| Hold (10~95dB) | 45 | 42 | 36 | 33 | 32 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 |

#### 3.3.1 What are trigger thresholds and hold thresholds?

The new version of the host computer's trigger threshold corresponds to the trigger threshold and trigger signal-to-noise ratio threshold of the old version. Similarly, the hold threshold corresponds to the hold threshold and hold signal-to-noise ratio threshold of the old version. Simply put, a threshold is a set limit; when the energy value exceeds this threshold, it triggers. Radar works similarly: if the detected object's energy value exceeds the set threshold, it triggers; otherwise, it doesn't.

#### 3.3.2 What are the read/write sensor settings?

Writing to the sensor means writing parameters, and reading from the sensor means reading parameters. After modifying the parameters, you can write the settings, and the set parameters will be written in. When you need to read the parameters, you use the "Read Sensor Settings" function.

#### 3.3.3 What is the purpose of generating automatic thresholds?

This is used to eliminate environmental interference. It is generally used to detect background noise in unmanned environments. It is usually applicable under default parameters. If a person is not in the detection range but someone is still detected, this function can be used.

To give an analogy, if the trigger threshold for 01 is 42 and the hold threshold for 01 is 42, but the environment is empty, it will still keep triggering "someone is here". After using this function to detect the background noise, the trigger threshold for 01 becomes 43 and the hold threshold for 01 becomes 43. When you detect it again, the state can change from "someone is here" to "no one is here", and it will not keep triggering "someone is here".

#### 3.3.4 What is the time period when no one reports it?

Each distance gate has two thresholds: a trigger threshold and a hold threshold. Only when the energy values of all distance gates fall below all thresholds, and this time limit is exceeded, will the system transition from a occupied state to an unoccupied state. The default minimum is 10 seconds, which is currently limited by the internal algorithm and cannot be further reduced.

### 3.4 How to upgrade firmware via OTA

Select the corresponding serial port and baud rate. Note that you should not click "Connect Device" at this time. Next, click "Get Firmware Information", then select the path to the bin file, and finally click "Burn".

![Update firmware page, step 1: "Select the matching serial port and baud rate" (translated)](img/operation_guide/16_ota_select_port.png)

![Step 1: "Click Get firmware information"; step 2: "The device ID is now shown here" - current running firmware App0, device ID 0x41503430 (translated)](img/operation_guide/17_ota_get_firmware_info.png)

![Step 1: select bin file path; step 2: Burn; step 3: progress - bin file size 50944 byte, checksum 0x0048f324, download progress 11.31% (translated)](img/operation_guide/18_ota_burn_progress.png)

![Message log: "Start getting firmware info / Device ID: 0x41503430 / Downloading... / Download successful!" (translated)](img/operation_guide/19_ota_download_success.png)

### 3.5 Frequently Asked Questions

#### 3.5.1 Serial port device failed to open?

![Error dialog: "Failed to open serial port device" (COM8, baud rate 256000) (translated)](img/operation_guide/20_error_serial_open_failed.png)

Solution:

(1) Check the serial port number and baud rate to ensure they are selected correctly. The default baud rate is 115200.

(2) Check if the wiring is incorrect, and whether TX and RX are reversed.

(3) Third-party serial port tools and host computers cannot be used simultaneously. When opening the host computer, the third-party serial port tool must be closed.

(4) The module wiring may be loose. You can try unplugging and replugging the serial port board and then restarting the host computer.

#### 3.5.2 Failed to write/read parameters?

![Error dialog "Failed to write parameters" in the HLK-LD2420_TOOL v1.2.0.0 (wrong tool for the 2410S) (translated)](img/operation_guide/21_error_write_failed_ld2420_tool.png)

Solution:

Incorrect use of the host computer tool. Many users confuse the host computer tools for the 2410S and the 2420. In this case, you need to first confirm which module you have. Generally, there will be silkscreen markings on the module to identify it.

#### 3.5.3 How to switch to standard data mode and parse standard data?

(1) Send enable configuration command:

```
FD FC FB FA 04 00 FF 00 01 00 04 03 02 01
```

(2) Send the standard data switching command:

```
FD FC FB FA 08 00 7A 00 00 00 01 00 00 00 04 03 02 01
```

Command exchange shown in the screenshot (transcribed; the following standard-data report frames are left in the image):

```
[16:21:22.204] Recv ←◆6E 02 74 00 62
[16:21:24.230] Recv ←◆6E 02 74 00 62
[16:21:26.140] Send →◇FD FC FB FA 04 00 FF 00 01 00 04 03 02 01
[16:21:26.145] Recv ←◆FD FC FB FA 08 00 FF 01 00 00 03 00 80 00 04 03 02 01
[16:21:27.411] Send →◇FD FC FB FA 08 00 7A 00 00 00 01 00 00 00 04 03 02 01
[16:21:27.427] Recv ←◆FD FC FB FA 04 00 7A 01 00 00 04 03 02 01
[16:21:30.439] Recv ←◆F4 F3 F2 F1 46 00 01 02 74 00 46 00 ... F8 F7 F6 F5
```

![SSCOM: switching to standard data mode, followed by standard report frames](img/operation_guide/22_sscom_switch_standard_mode.png)

#### 3.5.4 How to parse standard data?

![Threshold parameter explanation (Chinese)](img/operation_guide/23_threshold_conversion_formula.png)

Threshold parameter explanation (translated): Let N be the parameter configured in the host computer and M the parameter configured via the serial port. The conversion between host computer and serial-port parameters is N = (10 * log<sub>10</sub> M), M = 10<sup>N/10</sup>. For example, if the serial-port configured threshold of distance gate 0 is 65536, the host computer value is (10 * log<sub>10</sub> 65536) ≈ 48.16. For example, if the host computer parameter is 70, the serial-port parameter is 10<sup>70/10</sup> ≈ 10000000; converted to hexadecimal with little-endian byte order in the command: 0x80969800.

```
[10:40:07.176]Receive ←◆F4 F3 F2 F1 46 00 01 02 69 00 46 00 BC 1B 00 00
66 3B 00 00 0E 0D 00 00 F4 01 00 00 9C 01 00 00 64 00 00 00 64 00 00 00 DF 00 00
00 3C 01 00 00 5C 03 00 00 9C 01 00 00 D8 02 00 00 90 01 00 00 3C 01 00 00 58 02
00 00 84 03 00 00 F8 F7 F6 F5
```

- Frame header: F4 F3 F2 F1
- Intra-frame data length: 46 00
- Data type: 01
- Target status: 02
- Target distance: 69 00
- Reserved bits: 46 00
- Energy values of each distance gate
- Energy value of gate 0: BC 1B 00 00. Calculation method is as follows:

![Calculator (programmer mode): HEX 1BBC = DEC 7,100](img/operation_guide/24_calc_hex_to_dec.png)

![Calculator (scientific mode): log(7100) × 10 = 38.512583487190752860928294350354](img/operation_guide/25_calc_log10.png)

(From the screenshots: `1BBC` hex = 7100 decimal; 10 × log<sub>10</sub>(7100) ≈ 38.51.)

| Gate | Energy value |
|---|---|
| Gate 0 | BC 1B 00 00 |
| Gate 1 | 66 3B 00 00 |
| Gate 2 | 0E 0D 00 00 |
| Gate 3 | F4 01 00 00 |
| Gate 4 | 9C 01 00 00 |
| Gate 5 | 64 00 00 00 |
| Gate 6 | 64 00 00 00 |
| Gate 7 | DF 00 00 00 |
| Gate 8 | 3C 01 00 00 |
| Gate 9 | 5C 03 00 00 |
| Gate 10 | 9C 01 00 00 |
| Gate 11 | D8 02 00 00 |
| Gate 12 | 90 01 00 00 |
| Gate 13 | 3C 01 00 00 |
| Gate 14 | 58 02 00 00 |
| Gate 15 | 84 03 00 00 |

Frame end: F8 F7 F6 F5

## 4. Debug parameters

### 4.1 Use automatically generated threshold adjustment parameters

#### 4.1.1 Use the host computer to automatically generate thresholds

Keep the area within the detection range unattended, and begin generating an automatic threshold. The parameters for generating the threshold will not be modified by default, but will be automatically modified after 120 seconds.

![Host tool v1.3.0.1: "Generate auto threshold" (1) and the threshold generation dialog (2) (translated)](img/operation_guide/26_host_v1301_auto_threshold.png)

Threshold generation dialog values (translated): trigger threshold generation coefficient (dB) 2, hold threshold generation coefficient (dB) 1, scan time (s) 120; warning "Keep the detection area empty while thresholds are generated!"; generation progress 1%; button "Stop".

#### 4.1.2 Automatically generate thresholds using serial port commands

Send the following three commands in sequence. Note that after sending the enable configuration, you need to send the next command within 3 seconds, otherwise it will be invalid.

```
FD FC FB FA 04 00 FF 00 01 00 04 03 02 01              (Enable configuration instruction)
FD FC FB FA 08 00 09 00 02 00 01 00 78 00 04 03 02 01  (Generate automatic threshold instruction)
FD FC FB FA 02 00 FE 00 04 03 02 01                    (Disable enable configuration instructions)
```

Exchange shown in the screenshot (transcribed):

```
[16:13:37.153] Recv ←◆6E 00 00 00 62
[16:13:38.170] Recv ←◆6E 00 00 00 62
[16:13:38.959] Send →◇FD FC FB FA 04 00 FF 00 01 00 04 03 02 01
[16:13:38.965] Recv ←◆FD FC FB FA 08 00 FF 01 00 00 03 00 80 00 04 03 02 01
[16:13:39.993] Send →◇FD FC FB FA 08 00 09 00 02 00 01 00 78 00 04 03 02 01
[16:13:40.007] Recv ←◆FD FC FB FA 04 00 09 01 00 00 04 03 02 01
[16:13:42.807] Send →◇FD FC FB FA 02 00 FE 00 04 03 02 01
[16:13:42.823] Recv ←◆FD FC FB FA 04 00 FE 01 00 00 04 03 02 01
[16:13:43.196] Recv ←◆F4 F3 F2 F1 03 00 03 00 00 F8 F7 F6 F5
[16:13:43.973] Recv ←◆F4 F3 F2 F1 03 00 03 01 00 F8 F7 F6 F5
[16:13:45.268] Recv ←◆F4 F3 F2 F1 03 00 03 02 00 F8 F7 F6 F5
...
```

The `F4 F3 F2 F1 03 00 03 xx 00 F8 F7 F6 F5` frames are labelled in the screenshot as "Auto threshold generation progress" (translated); the progress byte rises over time (00, 01, 02, ... up to 07 visible).

![SSCOM: auto-threshold commands and progress frames](img/operation_guide/27_sscom_auto_threshold_commands.png)

### 4.2 Fine-tuning parameters

The fine-tuning parameters here are based on the automatically generated thresholds. According to the above understanding of the trigger threshold and hold threshold, the values of the trigger threshold and hold threshold are adjusted accordingly.

(1) Increase the trigger threshold value if accidental activation is likely.

(2) If it is difficult to trigger, lower the trigger threshold value.

(3) If the situation cannot be maintained, the time for no one to report can be appropriately extended and the value of the maintenance threshold can be lowered.

(4) When there are always people present, the value of the holding threshold can be appropriately increased.
