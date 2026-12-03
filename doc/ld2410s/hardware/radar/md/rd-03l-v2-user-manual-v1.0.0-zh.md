# Ai-Thinker Rd-03L_V2 - User manual (V1.0.0, Chinese edition)

| | |
| --- | --- |
| Vendor | Shenzhen Ai-Thinker Technology Co., Ltd. |
| Title (as printed) | `Rd-03L_V2 版_用户使用手册` ("Rd-03L_V2 version - user manual") |
| Version (as printed) | V1.0.0 |
| Date (as printed) | 2025/9/30 (document history table); cover: "版权 ©2025" ("Copyright ©2025") |
| Copyright (as printed) | "Copyright © 2023 Shenzhen Ai-Thinker Technology Co., Ltd All Rights Reserved" (page footer) |
| Source file | [Rd-03L_V2_User_Manual-zh-V1.0.0.pdf](../raw/Rd-03L_V2_User_Manual-zh-V1.0.0.pdf) (20 PDF pages) |
| Downloaded | 2026-12-03 from <https://aithinker-static.oss-cn-shenzhen.aliyuncs.com/docs/Public%20Document%20Center/Radar/rd-03/Rd-03L_V2/Support/Rd-03L_V2%E7%89%88_%E7%94%A8%E6%88%B7%E4%BD%BF%E7%94%A8%E6%89%8B%E5%86%8C_V_1.0.0.pdf> (product page <https://docs.ai-thinker.com/en/Rd-03L_V2/>) |
| File sha256 | `d79cca183a4d080b9a8820b623d6fc890a4cceea3e62b28fa37d0459356866dd` |
| Content of this file | Full English translation of the Chinese user manual: pinout and UART wiring, the ICL_XenD106L_Tool host tool (parameters, target information, automatic threshold generation, firmware update), mounting and detection range, installation notes |

The whole body of this file is the converter's English translation of the Chinese text. Labels of the host tool are
Chinese in the tool; they are given as `中文` ("English") at first use and in English afterwards. Page headers
("Rd-03L_V2 版_用户使用手册 V1.0.0" and the Ai-Thinker logo), page footers ("Copyright © 2023 ...",
"第 N 页 共 20 页" = "page N of 20") and the cover logo were removed. Lines starting with "> Note (converter):" were
added by the converter. Uncertain translations are marked [uncertain].

> Note (converter): the cover says "©2025" and the footer of every page "Copyright © 2023"; both are printed as is.
> "上位机" is translated as "host tool" (the PC configuration software).

## Contents

- [Document history](#document-history)
- [1. Introduction](#1-introduction)
- [2. Hardware wiring](#2-hardware-wiring)
- [3. Use and configuration of the visual tool](#3-use-and-configuration-of-the-visual-tool)
  - [3.1. View/set parameters](#31-viewset-parameters)
  - [3.2. Target information](#32-target-information)
  - [3.3. Automatic threshold generation](#33-automatic-threshold-generation)
  - [3.4. Update firmware](#34-update-firmware)
- [4. Radar mounting and detection range](#4-radar-mounting-and-detection-range)
  - [4.1. Radar mounting methods](#41-radar-mounting-methods)
  - [4.2. Radar detection range test](#42-radar-detection-range-test)
- [5. Radar installation instructions](#5-radar-installation-instructions)
  - [5.1. Requirements for the millimetre-wave sensor enclosure](#51-requirements-for-the-millimetre-wave-sensor-enclosure)
  - [5.2. Installation environment requirements](#52-installation-environment-requirements)
  - [5.3. Points to note during installation](#53-points-to-note-during-installation)
- [6. Precautions](#6-precautions)
- [7. Contact us](#7-contact-us)
- [Disclaimer and copyright notice](#disclaimer-and-copyright-notice)
- [Notice](#notice)
- [Important statement](#important-statement)

> Note (converter): the vendor table of contents (PDF page 3) gives these printed pages: 1 and 2 p. 4; 3 and 3.1
> p. 5; 3.2 p. 8; 3.3 p. 10; 3.4 p. 11; 4 and 4.1 p. 12; 4.2 p. 14; 5, 5.1-5.3 and 6 p. 15; 7 p. 18; Disclaimer and
> copyright notice p. 19; Notice p. 19; Important statement p. 20. Printed page numbers equal PDF page numbers.

## Document history

| Version | Date | Content created/revised | Created by | Approved by |
| --- | --- | --- | --- | --- |
| V1.0.0 | 2025/9/30 | First edition | 钱泽铠 (Qian Zekai) | 徐宏 (Xu Hong) |

> Note (converter): the printed table has 20 further empty rows, omitted here.

## 1. Introduction

This document mainly describes the basic use of the Ai-Thinker Rd-03L_V2, including hardware wiring, the use and
configuration of the visual configuration tool (host tool), installation instructions and precautions, to help
developers get started with the Rd-03L_V2 quickly and configure the parameters best suited to their application
scenario.

| Front | Back |
| --- | --- |
| ![Figure 1 front](img/rd-03l-v2-user-manual-v1.0.0-zh/Rd-03L_V2_User_Manual-zh-V1.0.0.pdf-3-0.png) | ![Figure 1 back](img/rd-03l-v2-user-manual-v1.0.0-zh/Rd-03L_V2_User_Manual-zh-V1.0.0.pdf-3-1.png) |

*Figure 1. Pin diagram. Front (`正面`): antenna side with two patch antennas, the Ai-Thinker logo, the radar chip
and the 5-pin edge labelled 3V3, GND, TXD, RXD, OUT. Back (`背面`): component side with the MCU, silkscreen
"Rd-03L_V2.0" and "A123", the 5-pin header labelled OUT, RXD, TXD, GND, 3V3, and four round pads labelled 3V3, CLK,
DIO, GND (the J1 SWD pads used in the firmware flashing guide).*

## 2. Hardware wiring

The Rd-03L_V2 module brings out 5 pins, as shown in the pin diagram; the pin function definition table gives the
interface definition.

**Table 1 Rd-03L_V2 to TTL (default interface order)**

| Rd-03L_V2 | USB to TTL |
| --- | --- |
| 3.3V | 3.3V |
| GND | GND |
| TX | RXD |
| RX | TXD |
| OUT | Outputs a high or low level according to the detection result; not connected |

> Note (converter): the text refers to a "pin function definition table" that does not exist in this manual; Table 1
> is the only pin table. The pins are labelled TXD/RXD in Figure 1 and TX/RX in Table 1.

## 3. Use and configuration of the visual tool

The Rd-03L_V2 module is shipped with the low-power human presence sensing algorithm firmware already flashed.
Ai-Thinker provides a visual host configuration tool for the Rd-03L_V2 module, so that developers can configure the
parameters of the module for their use scenario and optimise the sensing performance.

1. Get the visual host configuration tool from the Ai-Thinker website, radar module series, under Rd-03L_V2
   ([link in the PDF](https://aithinker-static.oss-cn-shenzhen.aliyuncs.com/docs/_media_old/icl_xend106ltool_v1.3.3.2.zip)).
2. Connect the Rd-03L_V2 with a serial-to-USB tool (TTL) as in Table 1. **Note: the visual configuration tool and a
   serial terminal tool cannot be used at the same time** (printed in red).
3. Run the visual configuration tool.
4. Click the `刷新` ("Refresh") button, select the matching serial port, set the baud rate to 256000 and click
   `连接设备` ("Connect device").

> Note (converter): the PDF also carries a hidden link (no underline) on the words "visual host configuration tool"
> in the first paragraph, pointing to <https://docs.ai-thinker.com/_media/xend101mms01hps02tool.7z>; the visible link
> in step 1 points to `icl_xend106ltool_v1.3.3.2.zip`, which matches the tool name "ICL_XenD106L_Tool(v1.3.3.2)" in
> the screenshots.

![Figure 2](img/rd-03l-v2-user-manual-v1.0.0-zh/Rd-03L_V2_User_Manual-zh-V1.0.0.pdf-4-0.png)

*Figure 2. Visual configuration tool window (after connecting). Window title "ICL_XenD106L_Tool(v1.3.3.2)"; three
areas outlined in red and numbered:*

- *1 (bottom left): `串口号` ("Serial port") COM7, `波特率` ("Baud rate") 256000, buttons Refresh and `断开设备`
  ("Disconnect device"); "Ver: v1.2.0", "SN: XenD106L".*
- *2 (top left): buttons `参数查看/设置` ("View/set parameters"), `目标信息` ("Target information"), `更新固件`
  ("Update firmware").*
- *3 (right): `最小检测距离(米)` ("Minimum detection distance (m)") 0, `最大检测距离(米)` ("Maximum detection distance
  (m)") 5.6, `状态上报频率(Hz)` ("Status reporting frequency (Hz)") 1.0, `距离上报频率(Hz)` ("Distance reporting
  frequency (Hz)") 1.0, `响应速度` ("Response speed") with `正常` ("Normal") and `快速` ("Fast", selected),
  `无人上报时间(秒)` ("No-one reporting time (s)") 10; `触发门限(10~95dB)` ("Trigger threshold (10~95 dB)") for gates
  00-15: 64, 64, 45, 40, 34, 30, 29, 27, 27, 26, 25, 24, 23, 22, 25, 25; `保持门限(10~95dB)` ("Hold threshold
  (10~95 dB)") for gates 00-15: 64, 64, 50, 41, 38, 35, 32, 29, 29, 27, 26, 27, 26, 27, 24, 24; buttons
  `读取传感器设置` ("Read sensor settings"), `写入传感器设置` ("Write sensor settings"), `生成自动门限` ("Generate
  automatic threshold"), `保存当前配置` ("Save current configuration"), `重置` ("Reset").*

The visual tool window is divided into three areas:

1. Device operation area (Zone1): shows the firmware version (Ver: xxxx) and the serial number (SN: XXXX) of the
   Rd-03L_V2.
2. Function button area (Zone2): shows three buttons that switch between function pages.
3. Function page area (Zone3): shows the functions of the selected page.

### 3.1. View/set parameters

The "View/set parameters" page of the host tool is shown in Figure 3. It lets the user view and change the radar's
current parameters to meet the needs of a specific application scenario, and generate the detection thresholds
automatically.

Steps to read the radar parameters with the host tool:

- After connecting the Rd-03L_V2 module to the visual configuration tool, click the "Read sensor settings" button on
  the function page. A `读取参数成功` ("Parameters read successfully") message box appears and all current parameter
  values of the radar are shown; click `确定` ("OK") to close the message box.

![Figure 3](img/rd-03l-v2-user-manual-v1.0.0-zh/Rd-03L_V2_User_Manual-zh-V1.0.0.pdf-5-0.png)

*Figure 3. Host tool reading the radar parameters. The same page as Figure 2 with a message box `成功` ("Success"),
"Parameters read successfully", OK button.*

Steps to change one or more radar parameters with the host tool:

- After connecting the Rd-03L_V2 module to the visual configuration tool, enter new values on the function page for
  all parameters to be changed.
- Click the "Write sensor settings" button on the function page. The host tool writes the parameter values shown on
  the page into the radar module, and a `写入参数成功` ("Parameters written successfully") message box appears; click
  "OK" to finish the setting.

The parameters of the "Parameter settings" page of the host tool are explained in Table 2.

**Table 2 Rd-03L_V2 configuration parameters**

| Parameter name | Function | Range | Unit |
| --- | --- | --- | --- |
| Minimum detection distance | Minimum effective detection distance of the sensor | 0~8.4 | m |
| Maximum detection distance | Maximum effective detection distance of the sensor | 0.7~8.4 | m |
| Status reporting frequency | Frequency at which the sensor reports the someone/no-one status | 1~8 | Hz |
| Distance reporting frequency | Frequency at which the sensor reports the target distance while someone is present | 1~8 | Hz |
| Response speed | Reaction speed of the sensor from no-one to someone in the detection area | Normal/Fast | - |
| No-one reporting time | Delay needed before the target status reported by the sensor changes from someone to no-one | 10~120 | s |
| Trigger threshold | Absolute energy threshold of distance gates 0~15 for the change from no-one to someone | 10~95 | dB |
| Hold threshold | Absolute energy threshold of distance gates 0~15 for detecting a stationary human body and keeping the someone status | 10~95 | dB |

The host tool can save the radar's parameter configuration:

- Click the "Save current configuration" button; the host tool saves the radar's current parameter configuration in
  the file `appConfig.xml` in the host tool's own directory.

![Figure 4](img/rd-03l-v2-user-manual-v1.0.0-zh/Rd-03L_V2_User_Manual-zh-V1.0.0.pdf-6-0.png)

*Figure 4. Parameters saved successfully. Message box `提示` ("Prompt"), `保存参数成功` ("Parameters saved
successfully"), OK button; the page behind shows maximum distance 6.3, no-one time 20 and thresholds 48/45 for the
first gates and 33-35 for the others.*

Steps to reset the radar parameters with the host tool:

- Click the "Reset" button; the host tool resets all configuration parameters to the default values.
- Click the "Write sensor settings" button to complete the reset. The host tool writes the parameter values shown on
  the page into the radar module, a "Parameters written successfully" message box appears, click "OK" to finish the
  setting, and the host tool shows the latest parameters.

![Figure 5](img/rd-03l-v2-user-manual-v1.0.0-zh/Rd-03L_V2_User_Manual-zh-V1.0.0.pdf-7-0.png)

*Figure 5. Reset radar parameters. Message box "Success", "Parameters written successfully"; the page behind shows
minimum distance 0, maximum distance 6.3, status and distance reporting frequency 1.0, no-one time 20, trigger
threshold gates 00 and 01 = 48 and hold threshold gates 00 and 01 = 45, all visible other gates 33 or 35.*

> Note (converter): Figures 4 and 5 show the same values; the manual does not list the default values that "Reset"
> loads.

### 3.2. Target information

The "Target information" page of the host tool is shown in Figure 6. The page is mainly divided into the target
information area a, the function button area b, the real-time energy display area c, the real-time distance/status
display area d and the data saving area e, described in Table 3.

![Figure 6](img/rd-03l-v2-user-manual-v1.0.0-zh/Rd-03L_V2_User_Manual-zh-V1.0.0.pdf-7-1.png)

*Figure 6. Target information page. Area a: red lamp and text `目标状态: 有人` ("Target status: someone"),
`目标距离: 0.46米` ("Target distance: 0.46 m"), `预估平均工作电流(当前配置): 0.05569 mA` ("Estimated average
operating current (current configuration): 0.05569 mA"), `MCU传输上位机数据会增加功耗` ("MCU transmitting data to the
host tool increases power consumption"). Area b: buttons `回放` ("Playback", greyed) and `停止` ("Stop"). Area c:
chart `功率VS距离门` ("Power vs distance gate"), y axis 0-100 dB, x axis gates 0-15, legend `能量值` ("energy value"),
`触发门限` ("trigger threshold"), `保持门限` ("hold threshold"), x-axis note `0.7米/距离门` ("0.7 m per distance
gate"); gates beyond about 9 are shaded grey. Area d: chart `距离VS时间` ("Distance vs time"), y axis `距离(米)`
("distance (m)") 0-6.3, x axis `时间(秒)` ("time (s)") T0-60 to T0. Area e: checkbox `保存数据` ("Save data"), path
"C:\" and button `选择路径` ("Select path").*

> Note (converter): the manual does not explain the grey shading in area c. The "0.7 m per distance gate" label does
> not match the 0~8.4 m range for 16 gates (16 x 0.7 = 11.2 m); the manual does not explain this either.

**Table 3 Function of each area of the "Target information" page**

| Area | Element | Function | Description |
| --- | --- | --- | --- |
| a | Coloured lamp icon | The colour of the lamp shows whether the human target in the detection area is moving, micro-moving or absent | Green means no one; red means someone; blue means the human body is stationary, and a "red heart" icon appears at the same time |
| a | Target information text box | Shows the distance of the detected target | Shows whether a human target is present and its motion state, the straight-line distance between the body and the sensor (metres) and the estimated average operating current in the current state (mA) |
| b | "Playback/Stop" toggle button | Plays back / stops the display of specified detection data | This button can be clicked when the "Start/Stop" toggle button shows "Start"; otherwise it is grey and cannot be clicked. |
| b | "Start/Stop" toggle button | Starts/pauses the human presence detection of the sensor | - |
| c | "Power VS distance gate" real-time detection data display | Shows in real time the energy value and threshold of each distance gate in the detection range | - |
| d | "Distance VS time" real-time detection data display | Shows the someone/no-one information detected by the sensor and the distance of the detected human target over the last 60 seconds | The coloured bar above the chart shows in real time whether someone is in the detection area: green means no one, red means someone; blue means someone is present and the body is stationary. The red curve in the chart shows the history of the straight-line distance between the target and the sensor over the last 60 s. |
| e | Save data | Lets the user choose whether to save detection data and set the path where it is saved | This area can only be used when the "Start/Stop" button in area b shows "Start". After ticking the "Save data" option, the user can choose the save path with the "Select path" button; if no path is chosen, the detection data is saved in the directory of the host tool. |

> Note (converter): in the PDF the first column header "页面区域" ("Page area") spans the area letter and the element
> name columns.

Steps to view detection data with the host tool:

Step 1: after connecting the Rd-03L_V2 to the host tool, click the "Target information" button to switch to that
page. The host tool then starts the detection of the millimetre-wave sensor automatically, the "Start/Pause" toggle
button shows "Pause", and areas a, c and d of the page start to show the target information.

Step 2: click the "Start/Pause" toggle button to pause the detection of the millimetre-wave sensor.

Steps to save detection data with the host tool:

Step 1: after connecting the Rd-03L_V2 to the host tool, click the "Target information" button to switch to that
page; the host tool then starts the detection of the millimetre-wave sensor automatically.

Step 2: click the "Start/Pause" toggle button to stop the detection of the millimetre-wave sensor; the save-data
controls of area e then become usable.

Step 3: click the check box in front of "Save data" to enable data saving.

Step 4 (optional): click the "Select path" button and choose a path for saving the detection data.

Step 5: click the "Start/Stop" toggle button to restart the detection of the sensor. When the detection ends, the
user can find the saved detection data under the path set in step 4; if no path was set, the detection data is saved
by default under `SaveData` in the directory of the application.

> Note (converter): the manual calls the same button "Start/Stop" and "Start/Pause"; Figure 6 shows it as "Stop"
> (`停止`). Step 3 is printed with a stray empty pair of quotation marks: `点击“”“保存数据”前的复选框`.

### 3.3. Automatic threshold generation

Steps to generate the sensor detection thresholds with the host tool:

Step 1: after connecting the Rd-03L_V2 to the host tool, click the "Generate automatic threshold" button on the
"View/set parameters" page; the `门限生成` ("Threshold generation") window shown in Figure 7 appears.

Step 2: enter the trigger/hold threshold generation factors and the scan time. The scan time can be 30 seconds or
120 seconds: if the scanned environment is complex and cannot be kept free of people for long, choose the 30-second
scan; otherwise choose the 120-second scan. Click the "Start/Stop" toggle button to generate the thresholds; the
progress bar at the bottom of the window shows the progress in real time. During the whole threshold generation,
make sure that there is no

Step 3: when the threshold generation is complete, the text `门限生成成功` ("Threshold generation succeeded") appears
in the lower left corner of the window. After closing the "Threshold generation" window, the generated automatic
thresholds can be seen in the trigger/hold threshold areas of the "View/set parameters" page.

> Note (converter): the last sentence of step 2 is cut off in the PDF after "无" ("no"); the warning in Figure 7 shows
> the intended meaning ("keep the detection area free of people").

![Figure 7](img/rd-03l-v2-user-manual-v1.0.0-zh/Rd-03L_V2_User_Manual-zh-V1.0.0.pdf-9-0.png)

*Figure 7. Threshold generation window. `触发门限生成系数(dB)` ("Trigger threshold generation factor (dB)") 2,
`保持门限生成系数(dB)` ("Hold threshold generation factor (dB)") 1; radio buttons `复杂环境(30秒)` ("Complex
environment (30 s)") and `纯净环境(120秒)` ("Clean environment (120 s)", selected); empty progress bar; red warning
`生成门限期间请保持检测区域内无人!` ("Keep the detection area free of people while the thresholds are generated!");
button `开始` ("Start").*

### 3.4. Update firmware

The "Update firmware" page of the host tool is shown in Figure 8. Steps to update the millimetre-wave sensor firmware
with the host tool:

1. After connecting the Rd-03L_V2 to the host tool, click the "Update firmware" function button to switch to that
   page.
2. On the function page, click the `获取固件信息` ("Get firmware information") button; the message box on the right
   shows the ID information of the current device.
3. Click the `选择bin文件路径` ("Select bin file path") button and select the required `.bin` file; click the
   `下载` ("Download") button to start upgrading the firmware. The message box on the right shows the download result
   in real time, and the bin file information and the current download progress are shown below.
4. Click the `烧录` ("Flash") button to start updating the firmware. The message box on the right shows the download
   result in real time, and the bin file information and the current download progress are shown below.

![Figure 8](img/rd-03l-v2-user-manual-v1.0.0-zh/Rd-03L_V2_User_Manual-zh-V1.0.0.pdf-10-0.png)

*Figure 8. Host tool firmware upgrade. Buttons "Get firmware information", `清空提示信息` ("Clear messages"), "Select
bin file path" and "Flash"; `当前运行固件: Unknown` ("Currently running firmware: Unknown"), `设备ID: Unknown`
("Device ID: Unknown"); selected file
`D:\File\ProjectCode_From_AE_SVN\XenD106L\TRUNK\XenD106L_IAP_Firmware\Project\Output\Debug\XenD106L_APP.bin`. The
device is not connected in the screenshot (the button reads "Connect device").*

After a successful firmware upgrade, the message box on the page shows `下载成功!` ("Download succeeded!"). If the
upgrade fails, the message box shows the corresponding error information.

> Note (converter): steps 3 and 4 both say they start the update; the screenshot has no "Download" button, only
> "Flash". "Error information" translates the misprint "出差信息" (should be "出错信息").

## 4. Radar mounting and detection range

The Rd-03L_V2 wide-coverage human micro-motion millimetre-wave sensor supports ceiling mounting and wall mounting;
ceiling mounting is recommended. The direction definition of the Rd-03L_V2 millimetre-wave sensor is shown in Figure
9: the X axis direction is 0°, the Z axis direction is 90°, and the Y axis is perpendicular to the X-Z plane (also
called the normal direction).

![Figure 9](img/rd-03l-v2-user-manual-v1.0.0-zh/Rd-03L_V2_User_Manual-zh-V1.0.0.pdf-11-0.png)

*Figure 9. Direction definition. The module seen from the antenna side, pins OUT, RXD, TXD, GND, 3V3 on the right
edge; X axis (red) pointing left along the line between the two antennas, Z axis (green) pointing up, Y axis (magenta)
pointing out of the antenna side; the X-Z plane (green) and the X-Y plane (magenta) are shaded.*

### 4.1. Radar mounting methods

- Ceiling mounting

![Figure 10](img/rd-03l-v2-user-manual-v1.0.0-zh/Rd-03L_V2_User_Manual-zh-V1.0.0.pdf-11-1.png)

*Figure 10. Detection range for ceiling mounting. The radar (labelled "Rd-03") under the ceiling (`天花板`), mounting
height 2.7~3 m, cone down to a circle of radius 5 m on the floor.*

> Note (converter): the radius label in Figure 10 is very small; it reads "r5m" or "5m" [uncertain].

Note that as the mounting height decreases, the maximum sensing range gradually shrinks, as shown in Figure 11.

![Figure 11](img/rd-03l-v2-user-manual-v1.0.0-zh/Rd-03L_V2_User_Manual-zh-V1.0.0.pdf-12-0.png)

*Figure 11. Relation between ceiling mounting height and detection range. A triangle under the ceiling with
horizontal lines at 2.5 m, 2.7 m and 3.0 m (distance below the ceiling); the lower the line, the wider the covered
area; an arrow labelled `运动目标` ("moving target") along the floor.*

The motion and micro-motion detection range of this reference design for a ceiling mounting height of 1.5 m is shown
in Figure 12.

![Figure 12](img/rd-03l-v2-user-manual-v1.0.0-zh/Rd-03L_V2_User_Manual-zh-V1.0.0.pdf-12-1.png)

*Figure 12. Sensing range for ceiling mounting. Polar chart from -90° to 90°, rings 1 to 6 (m); green line `运动/微动`
("motion/micro-motion") reaches about 6 m at 0° and about 5 m at ±60°; blue line `静坐/静卧` ("sitting still / lying
still") reaches about 4 m at 0° and about 3.5 m at ±60°.*

> Note (converter): a ceiling mounting height of 1.5 m is printed as is; Figure 10 shows 2.7~3 m. The values in the
> caption of Figure 12 are read from the chart by the converter.

- Wall mounting

The recommended wall mounting height is 1.5~2 m. When wall mounted, the X axis (reference) of the millimetre-wave
sensor points horizontally, the Z axis points up and the Y axis points to the detection area. With the default
configuration, the maximum motion sensing range of a wall-mounted Rd-03L_V2 is a cone-shaped space along the sensor
normal up to 8 m, within ±60' of horizontal and vertical angle, as shown in Figure 13.

> Note (converter): "±60'" is printed with a minute sign; ±60° (degrees) is meant.

The detection range of this reference design for a wall mounting height of 1.5 m is shown in Figure 14.

![Figure 13](img/rd-03l-v2-user-manual-v1.0.0-zh/Rd-03L_V2_User_Manual-zh-V1.0.0.pdf-13-0.png)

*Figure 13. Detection range for wall mounting. Radar (`雷达`) on the wall (`墙壁`) at height (`高度`) 1.5~2 m, a
cone towards a walking person, floor length 10 m.*

![Figure 14](img/rd-03l-v2-user-manual-v1.0.0-zh/Rd-03L_V2_User_Manual-zh-V1.0.0.pdf-13-1.png)

*Figure 14. Sensing range for wall mounting. Polar chart from -90° to 90°, rings 1 to 9 (m), "1.5m 高" ("1.5 m
high"), title `挂壁检测示意图` ("wall-mounted detection diagram"); green line `微动/运动` ("micro-motion/motion")
reaches about 9 m at 0° and about 6 m at ±60°; blue line `静卧` ("lying still") reaches about 7 m at 0° and about
4-5 m at ±60°.*

> Note (converter): Figure 14 shows motion detection up to about 9 m, while the text gives 8 m. The values in the
> caption are read from the chart by the converter.

### 4.2. Radar detection range test

The test methods for the trigger and hold detection ranges of the millimetre-wave sensor are as follows:

Trigger range: while the millimetre-wave sensor reports no one, the target person approaches the sensor from far away
and stops when the sensor starts to report someone; this position is the boundary of the trigger detection range. The
area enclosed by the detection boundaries in all directions is the trigger detection range of the sensor.

Hold range: while the millimetre-wave sensor reports someone, the target person keeps making small movements at the
position under test, such as shrugging or raising a hand. If the sensor keeps reporting someone for 60 s, the position
is inside the hold detection range; otherwise the position is outside the hold detection range.

## 5. Radar installation instructions

### 5.1. Requirements for the millimetre-wave sensor enclosure

If the radar needs an enclosure, the enclosure must have good transmission characteristics at 24 GHz and must not
contain metal or materials that shield electromagnetic waves. See the
[millimetre-wave sensor radome design guide](https://aithinker-static.oss-cn-shenzhen.aliyuncs.com/docs/_media_old/rd-03_radome_design_guide.pdf).

### 5.2. Installation environment requirements

The product must be installed in a suitable environment. In the following environments the detection performance is
affected:

- Non-human objects that move continuously in the sensing area, such as animals, curtains that keep swaying and large
  plants facing an air vent.
- Large strongly reflecting surfaces in the sensing area; a strong reflector facing the antenna causes interference.
- With wall mounting, external interference such as air conditioners and electric fans on the ceiling must be
  considered.

### 5.3. Points to note during installation

- Make sure as far as possible that the antenna faces the area to be detected and that the space around the antenna
  is open and unobstructed.
- Make sure the sensor is mounted firmly and stably; movement of the sensor itself affects detection.
- Make sure no object moves or vibrates behind the millimetre-wave sensor. Because millimetre waves penetrate
  materials, the back lobe of the antenna may detect moving objects behind the sensor. A metal shield or a metal back
  plate can be used to shield the back lobe and reduce the effect of objects behind the sensor.
- When several 24 GHz millimetre-wave sensors are present, do not point their beams at each other, and mount them as
  far apart as possible to avoid possible mutual interference.

## 6. Precautions

- Power supply

The input voltage range is 3.0V~3.6V, and the power supply ripple must have no obvious spectral peak within 100 kHz.
This design is a reference design; the user must take care of the EMC design, such as ESD and lightning surge
protection.

- Maximum detection distance

The maximum range at which the radar detects a target is a radial distance of 8 m. Within the detection range, the
radar reports the straight-line distance between the target and the radar.

- Maximum distance and accuracy

In theory the ranging accuracy of the radar in this reference design is ±0.15 m. Because human targets differ in
build, state, RCS and so on, the ranging accuracy varies, and the maximum detection distance also varies somewhat.

- Target disappearance delay

When the radar module detects that no human body is present in the target area, it does not report the "no one" state
at once, but with a delay. The delayed reporting works as follows: as soon as no human target is detected in the test
range, the radar module starts a timer whose length is the no-one duration. If no one is detected during the whole
time, the "no one" state is reported when the timer ends; if someone is detected during this time, the timer is ended
and restarted at once and the target information is reported.

- Detection range for micro-motion

The detection range of the millimetre-wave sensor for human micro-motion is inversely proportional to the angle
between the normal of the human body and the normal of the sensor. In micro-motion detection scenarios it is therefore
recommended to adjust the position and angle of the sensor so that the angle between its normal and the normal of the
detected body is as small as possible, to improve detection accuracy and range.

- Optimisation of the automatic threshold generation function

This optimisation of the automatic threshold generation function improves the overall performance of the Rd-03L_V2
and gives users a better experience. The optimisations are:

- Less on-site commissioning work

  With automatic threshold generation, the system calculates and sets suitable threshold values by itself, which
  greatly reduces on-site commissioning. It avoids the drawback of traditional deployment, where engineers had to
  adjust the thresholds of every millimetre-wave sensor by hand, and makes large deployments more efficient and
  convenient. It improves deployment efficiency and reduces the risk of human error.

- Better detection accuracy

  Automatic threshold generation calculates the threshold values best suited to the current environment through
  precise sensing of the environment and data analysis. This removes the human factor of manual adjustment and keeps
  the sensor at its best detection accuracy in all kinds of complex environments. Whether for stable detection of
  stationary targets or fast response to moving targets, the Rd-03L_V2 gives accurate and reliable results and an
  excellent user experience.

- Simpler installation

  Automatic threshold generation simplifies the installation of the sensor. The user only completes the basic
  installation steps, and the sensor optimises its thresholds by itself, without complicated manual commissioning.

- Lower maintenance cost

  The sensor can adjust its thresholds automatically to changes in the environment in real time, which reduces the
  periodic manual adjustments needed because of such changes. This lightens the work of maintenance staff, improves
  the efficiency and stability of the system and saves the user maintenance costs.

- Flexible triggering

  To meet the needs of different users and application scenarios, we provide two flexible ways to trigger automatic
  threshold generation: external triggering, and the sensor judging the start condition by itself.

  External triggering: the user can trigger automatic threshold generation with an external signal. This lets the
  user control by hand when the thresholds are generated, according to the needs of the application scenario.

  Sensor judges the start condition by itself: for users who need a higher degree of automation, we provide a function
  with which the sensor decides when to start. It is based on an intelligent algorithm built into the sensor that
  decides automatically when to start generating thresholds. Note that this function may need customised firmware.
  Users can choose flexibly according to their actual needs and application scenario.

> Note (converter): the manual does not say what the "external signal" for external triggering is (pin or serial
> command), and it does not describe any real-time automatic adjustment of thresholds elsewhere; the "Lower maintenance
> cost" paragraph is printed as is.

## 7. Contact us

Links printed on the page: [Ai-Thinker official website](https://www.ai-thinker.com),
[Official forum](http://bbs.ai-thinker.com), [Development DOCS](https://docs.ai-thinker.com),
[Ai-Thinker LinkedIn](https://www.linkedin.com/company/ai-thinker), [Tmall flagship store](https://aithinker.tmall.com),
[Taobao shop](https://anxinke.taobao.com/), [Alibaba international site](https://ai-thinker.en.alibaba.com).

- Technical support e-mail: <support@aithinker.com>
- Domestic business cooperation: <sales@aithinker.com>
- Overseas business cooperation: <overseas@aithinker.com>
- Company address: Room 403, 408-410, Building C, Huafeng Smart Innovation Port, Gushu, Xixiang, Bao'an District,
  Shenzhen
- Telephone: 0755-29162996

> Note (converter): the page ends with two QR codes, "问问安信可" ("Ask Ai-Thinker", a WeChat mini program) and
> "安信可公众号" ("Ai-Thinker official WeChat account"); the images were not kept.

## Disclaimer and copyright notice

The information in this document, including URL addresses for reference, is subject to change without notice.

The document is provided "as is" without any warranty, including any warranty of merchantability, fitness for a
particular purpose or non-infringement, and any warranty otherwise mentioned in any proposal, specification or sample.
This document accepts no liability, including liability for infringement of any patent rights arising from the use of
the information in this document. No licence to any intellectual property right, express or implied, by estoppel or
otherwise, is granted herein.

All test data in this document were obtained in Ai-Thinker's laboratory; actual results may differ slightly.

All trade names, trademarks and registered trademarks mentioned in this document are the property of their respective
owners, and are hereby acknowledged.

The final right of interpretation belongs to Shenzhen Ai-Thinker Technology Co., Ltd.

## Notice

The content of this manual may change because of product version upgrades or other reasons.

Shenzhen Ai-Thinker Technology Co., Ltd. reserves the right to modify the content of this manual without any notice or
prompt.

This manual is only a guide for use. Shenzhen Ai-Thinker Technology Co., Ltd. makes every effort to provide accurate
information in this manual, but does not guarantee that the content is entirely free of errors; all statements,
information and recommendations in this manual do not constitute any warranty, express or implied.

## Important statement

Ai-Thinker provides technical and reliability data (including data sheets), design resources (including reference
designs), application or other design advice, network tools, safety information and other resources (hereinafter
"these resources") "as is", without warranty that they are free of defects and without any express or implied
warranty, including but not limited to express or implied warranties of suitability, fitness for a particular purpose
or non-infringement of any third-party intellectual property rights. It specifically disclaims liability for any
consequential or incidental loss, including but not limited to loss arising from the application or from the use of
any of the company's products and circuits.

Ai-Thinker reserves the right to change the information published in this document (including but not limited to
specifications and product descriptions) and any of the company's products concerned without notice; this document
automatically supersedes and replaces all information provided in previous versions of documents with the same
document number.

These resources are intended for skilled developers designing with Ai-Thinker products. You are solely responsible
for: (1) selecting the appropriate Ai-Thinker product for your application; (2) designing, validating and running your
application and product over its whole life cycle; (3) ensuring that your application meets all applicable standards,
specifications and laws, and any other functional safety, information security, regulatory or other requirements.

Ai-Thinker authorises you to use these resources only for developing applications of the Ai-Thinker products described
in them. Without Ai-Thinker's permission, no organisation or individual may excerpt or copy part or all of these
resources, or distribute them in any form. You have no right to use any other Ai-Thinker intellectual property or any
third-party intellectual property. You shall fully indemnify Ai-Thinker and its representatives against any claims,
damages, costs, losses and liabilities arising from your use of these resources, and Ai-Thinker accepts no liability
for them.

Products provided by Ai-Thinker are subject to Ai-Thinker's terms of sale or other applicable terms accompanying
Ai-Thinker products. Ai-Thinker's provision of these resources does not expand or otherwise change the warranties or
warranty disclaimers applicable to the product release.
