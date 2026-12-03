# Rd-03L_V2 - Specification (V2.0.0)

| | |
|---|---|
| Vendor | Shenzhen Ai-Thinker Technology Co., Ltd. |
| Title (as printed) | Rd-03L_V2 Specification |
| Version (as printed) | V2.0.0 |
| Date (as printed) | 2025.04.22 (version history) |
| Copyright (as printed) | Copyright © 2025 Shenzhen Ai-Th inker Technology Co., Ltd All Rights Reserved |
| Source file | [Rd-03L_V2_Specification-en-V2.0.0.pdf](../raw/Rd-03L_V2_Specification-en-V2.0.0.pdf) (19 pages) |
| Downloaded | 2026-12-03 from <https://aithinker-static.oss-cn-shenzhen.aliyuncs.com/docs/Public%20Document%20Center/Radar/rd-03/Rd-03L_V2/Specification/Rd-03L_V2_V2.0.0%20Specification-20250422.pdf> (product page <https://docs.ai-thinker.com/en/Rd-03L_V2/>) |
| File sha256 | `f90c1ad3306dc77ffd1a9734537a414a61ec192c4fea285184d153b2a3ce13e6` |
| Content of this file | Datasheet of the Rd-03L_V2, a 24 GHz low-power human presence radar module built on the Iclegend ICL1112: parameters, power, dimensions, pins, schematic, design and installation guidance |

Converted to Markdown from the vendor PDF; content unchanged except formatting. The cover page (Ai-Thinker logo,
title, "Version V2.0.0 Copyright ©2025"), page headers ("Rd-03L_V2 Specification V2.0.0") and footers (copyright,
"Page N of 19") were removed. Lines starting with "> Note (converter):" were added by the converter and are not part
of the vendor document.

## Contents

- [Version history](#version-history)
- [Content (vendor table of contents)](#content-vendor-table-of-contents)
- [1. Product Overview](#1-product-overview)
  - [1.1. Characteristic](#11-characteristic)
- [2. Main parameters](#2-main-parameters)
  - [2.1. Static electricity requirements](#21-static-electricity-requirements)
  - [2.2. Electrical characteristics](#22-electrical-characteristics)
  - [2.3. Radar sensing range](#23-radar-sensing-range)
  - [2.4. Power](#24-power)
- [3. Appearance size](#3-appearance-size)
- [4. Pin definition](#4-pin-definition)
- [5. Schematic diagram](#5-schematic-diagram)
- [6. Design guidance](#6-design-guidance)
  - [6.1. Application guide circuit](#61-application-guide-circuit)
  - [6.2. Recommended PCB package size](#62-recommended-pcb-package-size)
  - [6.3. Precautions for radar installation](#63-precautions-for-radar-installation)
  - [6.4. Installation environment requirements](#64-installation-environment-requirements)
  - [6.5. Installation mode and induction range](#65-installation-mode-and-induction-range)
  - [6.6. Power Supply](#66-power-supply)
  - [6.7. GPIO](#67-gpio)
- [7. Storage conditions](#7-storage-conditions)
- [8. Reflow welding curve diagram](#8-reflow-welding-curve-diagram)
- [9. Product package information](#9-product-package-information)
- [10. Contact us](#10-contact-us)
- [Disclaimer and Copyright Notice](#disclaimer-and-copyright-notice)
- [Notice](#notice)
- [Important statement](#important-statement)

## Version history

> Note (converter): the table heading is printed in Chinese, 文件履历表 ("document history"); the table has 20
> further empty rows.

| Version | Date | Develop/revise content | Edition | Approv |
|---|---|---|---|---|
| V2.0.0 | 2025.04.22 | V2 First Edition | RongXin Qiao | Ning Guan |

## Content (vendor table of contents)

```text
1. Product Overview ............................................ 4
   1.1. Characteristic ......................................... 5
2. Main parameters ............................................. 6
   2.1. Static electricity requirements ........................ 6
   2.2. Electrical characteristics ............................. 6
   2.3. Radar sensing range .................................... 7
   2.4. Power .................................................. 7
3. Appearance size ............................................. 9
4. Pin definition .............................................. 10
5. Schematic diagram ........................................... 11
6. Design guidance ............................................. 12
   6.1. Application guide circuit .............................. 12
   6.2. Recommended PCB package size ........................... 12
   6.3. Precautions for radar installation ..................... 13
   6.4. Installation environment requirements .................. 13
   6.5. Installation mode and induction range .................. 14
   6.6. Power Supply ........................................... 15
   6.7. GPIO ................................................... 15
7. Storage conditions .......................................... 16
8. Reflow welding curve diagram ................................ 16
9. Product package information ................................. 17
10. Contact us ................................................. 17
Disclaimer and Copyright Notice ................................ 18
Notice ......................................................... 18
Important statement ............................................ 19
```

## 1. Product Overview

Rd-03L_V2 is a battery-powered ultra-low power radar module developed by Shenzhen Ai-Thinker Technology Co., LTD. This
module includes simplified 24GHz millimeter-wave sensor hardware and low-power human presence detection intelligent
algorithm firmware.

Rd-03L_V2 version is equipped with the AIoT millimeter-wave sensor SoC ICL1112, a high-performance 24GHz -
transmitting and receiving antenna and peripheral circuits. ICL1112 is an industry-leading μA-level 24G
single-transmit and single-receive millimeter-wave sensor chip, featuring ultra-low power consumption and outstanding
long-range exploration capabilities. It operates in the K-band at 24 GHz and uses the FMCW frequency-modulated
continuous wave to detect targets within the set space. Rd-03L_V2 version can achieve precise perception of moving,
slightly moving and standing human bodies. The low-power human presence detection algorithm firmware can be applied
in indoor scenarios to sense whether there are moving or slightly moving human bodies in the area in a low-power mode
and refresh the detection results in real time.

The maximum sensing distance ofthe Rd-03L_V2 version for the moving human body is 8 meters. The sensing distance
range, trigger and hold thresholds in different intervals, the reporting frequency of the human body existence state
and the target human body distance, as well as the time when no one reports can be easily configured. Rd-03L_V2
version supports GPIO and UART interface, plug and play, flexible application in the intelligence of different
scenarios and end products.

![Architecture diagram of ICL1112 chip](img/rd-03l-v2-specification-v2.0.0/Rd-03L_V2_Specification-en-V2.0.0.pdf-3-0.png)

*Figure 1 Architecture diagram of ICL1112 chip. TX path: PLL → ×3 multiplier → Drv → PA (with Power Detector) → TX
antenna; RX path: RX antenna → LNA → mixer → IF & PGA → two ADCs → Digital Logic with DSP Accelerator. Also Pattern
Generator (feeds the PLL), Temperature Sensor, Osc (external crystal), Power Management (DCDC with DCDC_SW pin, LDOs
fed from V_T, V_R, V_A, V_D). Interfaces: SPI/UART "DSP Data / DS RAW Data Output" and I²C/SPI/UART "Chip
Configuration".*

### 1.1. Characteristic

- DIP package, standard 2.54mm pin
- Ultra-small module size: 17.5*19mm, plug and play
- Radar supports the 24GHz ISM frequency band
- The radar antenna supports 1 reception and 1 transmission. The antenna beam is narrow, the resolution is high, the
  frequency band is wide, and the anti-interference ability is strong
- The maximum sensing distance of the radar can reach up to 8 meters
- The radar has a wide detection Angle and a coverage range of ±60 degrees
- The detection targets are moving, slightly moving and stationary human bodies
- Accurate identification within the radar range, supports the division of the sensing range, and shields
  interference outside the range
- The average operating current is less than the reported frequency of 80uA@1Hz
- Close-range 0.35m sensing, with no blind spots in detection
- Report the detection results in real time
- Provide visualization tools to support the configuration of detection distance intervals and target disappearance
  delay times
- The intelligent parameter adjustment of the radar can be achieved through the serial port, which is convenient and
  fast
- Support IAP online upgrade
- Supports wall-mounted installation
- Support UART
- Typical application scenarios
  - Human body sensor light control
  - Human body sensing wake-up for devices such as advertising screens
  - Life safety protection
  - Smart home appliances
  - Smart Security
  - Smart lighting
  - New energy charging/parking monitoring facilities

## 2. Main parameters

**Table 1 Main parameters**

| | |
|---|---|
| **Model** | Rd-03L_V2 |
| **Package** | DIP-5 |
| **Size** | 17.5*19.0(±0.2)mm |
| **Antenna** | On-board antenna |
| **Frequency** | 24G ~24.25GHz |
| **Operation temperature** | -40℃~ 85℃ |
| **Storage environment** | -40℃~ 125℃, < 90%RH |
| **Power supply** | The power supply voltage is 3.0V to 3.6V, and the power supply current is ≥200mA |
| **Interfaces** | UART |
| **UART rate** | Default 256000 bps |

> Note (converter): the UART rate is printed as 256000 bps here, but the tool in Figure 3 is connected at 115200
> baud. Check the serial communication protocol document and the device.

### 2.1. Static electricity requirements

Rd-03L_V2 is an electrostatic sensitive device and special preventive measures need to be taken during handling.

> Note (converter): Figure 2 "ESD anti-static diagram" is the standard yellow ESD warning symbol; the image was not
> kept.

### 2.2. Electrical characteristics

**Table 2 Electrical Characteristics Table**

| Parameter | | Conditio | Min. | Typical value | Max. | Unit |
|---|---|---|---|---|---|---|
| Power supply | | VDD | 3.0 | 3.3 | 3.6 | V |
| I/O | VIL | - | 0 | - | 0.3*VDD | V |
| I/O | VIH | - | 0.7*VDD | - | VDD | V |
| I/O | VOL | - | 0 | - | 0.5 | V |
| I/O | VOH | - | VDD -0.5 | - | - | V |

### 2.3. Radar sensing range

**Table 3 Radar induced range**

| Installation | Min. | Typical | Max. | Unit |
|---|---|---|---|---|
| Wall-mounted method (±60。 range) | - | 8 | - | m |

**Notice:**

- The above sensing distance is measured based on the open space ofAnxinke, for reference only.
- The radar sensing distance is greatly affected by surrounding walls, ceilings, large-sized objects, and
  installation methods. The actual measurement data ofthe installation environment shall prevail.

> Note (converter): "Anxinke" (安信可) is Ai-Thinker's Chinese name.

### 2.4. Power

The following power consumption data are based on a 3.3V power supply, an ambient temperature of 25 °C, and radar
parameters measured in Figure 3.

![Radar setting parameter diagram](img/rd-03l-v2-specification-v2.0.0/Rd-03L_V2_Specification-en-V2.0.0.pdf-6-0.png)

*Figure 3 Radar setting parameter diagram. Screenshot of ICL_XenD106L_Tool(v1.3.3.2), page 参数查看/设置 ("view/set
parameters"); other pages 目标信息 ("target information") and 更新固件 ("update firmware"). Settings shown: 最小检测距离
("minimum detection distance") 0 m, 最大检测距离 ("maximum detection distance") 8.3 m, 状态上报频率 ("status report
frequency") 8.0 Hz, 距离上报频率 ("distance report frequency") 8.0 Hz, 响应速度 ("response speed") 正常 ("normal")
selected (other option 快速 "fast"), 无人上报时间 ("no-one report time") 40 s. 触发门限 ("trigger threshold",
10~95dB) gates 00-15: 64 64 41 37 35 35 33 33 33 33 33 33 33 33 33 33. 保持门限 ("hold threshold", 10~95dB) gates
00-15: 64 64 41 39 35 35 33 33 33 33 33 33 33 33 33 33. 串口号 ("serial port") COM4, 波特率 ("baud rate") 115200.
Buttons: 刷新 ("refresh"), 连接设备 ("connect device"), 读取传感器设置 ("read sensor settings"), 写入传感器设置
("write sensor settings"), 生成自动门限 ("generate automatic threshold"), 保存当前配置 ("save current
configuration"), 重置 ("reset").*

**Table 4 Power Consumption Table**

| Work reporting frequency (unit: Hz) | Distance reported frequency (unit: Hz) | Test the average | Unit |
|---|---|---|---|
| 1 | 1 | 73.322 | uA |
| 2 | 2 | 144.708 | uA |
| 3 | 3 | 165.111 | uA |
| 4 | 4 | 271.132 | uA |
| 5 | 5 | 336.190 | uA |
| 6 | 6 | 395.625 | uA |
| 7 | 7 | 457.393 | uA |
| 8 | 8 | 491.944 | uA |

> Note (converter): the table has the group heading "Power current" over all columns. The separate Rd-03L_V2 power
> consumption test report (2026.04.28) gives slightly different averages (75.926 μA at 1 Hz, 205.816 μA at 3 Hz,
> 479.960 μA at 8 Hz).

## 3. Appearance size

![Front (with stitch plate)](img/rd-03l-v2-specification-v2.0.0/Rd-03L_V2_Specification-en-V2.0.0.pdf-8-0.png) ![Back (with stitch plate)](img/rd-03l-v2-specification-v2.0.0/Rd-03L_V2_Specification-en-V2.0.0.pdf-8-1.png)

![Front (without stitch plate)](img/rd-03l-v2-specification-v2.0.0/Rd-03L_V2_Specification-en-V2.0.0.pdf-8-2.png) ![Back (without stitch plate)](img/rd-03l-v2-specification-v2.0.0/Rd-03L_V2_Specification-en-V2.0.0.pdf-8-3.png)

*Figure 4 Appearance drawing (The rendering is for reference only. The actual product shall prevail.) Front (with
stitch plate), Back (with stitch plate), Front (without stitch plate), Back (without stitch plate). Front: two patch
antennas, the radar chip in the middle, pins labelled 3V3, GND, TXD, RXD, OUT. Back: the MCU, silkscreen "Rd-03L
A123" and "F511", and four round pads labelled 3V3, CLK, DIO, GND.*

> Note (converter): "stitch plate" means the soldered pin header; the second pair shows the bare holes. The back
> pads CLK/DIO are presumably the MCU's SWD debug port (not stated in the document).

![Dimension drawing](img/rd-03l-v2-specification-v2.0.0/Rd-03L_V2_Specification-en-V2.0.0.pdf-8-4.png)

*Figure 5 Dimension drawing (Front): 19±0.2 mm wide, 17.5±0.2 mm high; antenna spacing marks 6.0 mm and 5.8 mm;
4.2 mm from the last pin to the board edge.*

## 4. Pin definition

Rd-03L_V2 module has a total of 5 pins connected out. As shown in the pin diagram, the pin function definition table
is the interface definition.

![Pin diagram, front](img/rd-03l-v2-specification-v2.0.0/Rd-03L_V2_Specification-en-V2.0.0.pdf-9-0.png) ![Pin diagram, back](img/rd-03l-v2-specification-v2.0.0/Rd-03L_V2_Specification-en-V2.0.0.pdf-9-1.png)

*Figure 6 Pin diagram. Front and Back; front labels 3V3, GND, TXD, RXD, OUT; back labels OUT, RXD, TXD, GND, 3V3.*

**Table 5 Definition table ofpin functions**

| No. | Name | Function |
|---|---|---|
| 1 | 3V3 | Input power |
| 2 | GND | Ground |
| 3 | TX | UART_TX |
| 4 | RX | UART_RX |
| 5 | OT2 | The detection result output: a high level is output when sensing and a low level is output when not sensing |

> Note (converter): pin 5 is named OT2 in the table and OUT on the board silkscreen.

## 5. Schematic diagram

![Schematic diagram](img/rd-03l-v2-specification-v2.0.0/Rd-03L_V2_Specification-en-V2.0.0.pdf-10-0.png)

*Figure 7 Schematic diagram. Low-resolution image; the small text is not readable. Blocks (titles printed in
Chinese): ICL1112芯片电路 1T1R ("ICL1112 chip circuit, 1T1R"), PY32F030K28U6TR原理图 ("PY32F030K28U6TR schematic"),
DCDC芯片 3V3转化为1V6 默认不用 ("DCDC chip, 3V3 to 1V6, not used by default"), 兼容I2C_CFG&SPI_CFG设计 ("design
compatible with I2C_CFG and SPI_CFG"), 2.54mm间距排针孔 ("2.54 mm pitch pin header holes", 雷达板接口 "radar board
interface"), 电源 PMOS开关 ("power PMOS switch") and MCU烧录接口 ("MCU programming interface").*

> Note (converter): the block titles were read from the low-resolution image and are approximate.

## 6. Design guidance

### 6.1. Application guide circuit

![Application guidance circuit](img/rd-03l-v2-specification-v2.0.0/Rd-03L_V2_Specification-en-V2.0.0.pdf-11-0.png)

*Figure 8 Application guidance Circuit: module pins 3V3, GND, TX, RX, OT2; 3V3 to +3V3 with 100nF and 10uF to
ground; module TX to host RX and module RX to host TX, each line with a 10K pull-up to +3V3; OT2 not connected.*

### 6.2. Recommended PCB package size

![Recommended PCB package size](img/rd-03l-v2-specification-v2.0.0/Rd-03L_V2_Specification-en-V2.0.0.pdf-11-1.png)

*Figure 9 Recommended PCB package size: board 17.50±0.20 × 19.00±0.20 mm, five pin holes along one edge; the smaller
dimension labels are not readable.*

**Notice:**

- Rd-03L_V2 module adopts a standard pin header interface with a pitch of 5 pins -2.54mm

### 6.3. Precautions for radar installation

- The installation positions on the motherboard are recommended in the following ways:
  - Try to ensure that the radar antenna is directly facing the area to be detected and that the area around the
    antenna is open and unobstructed.
  - It is necessary to ensure that the radar is installed firmly and stably. The shaking of the radar itself will
    affect the detection effect.
  - It is necessary to ensure that there is no movement or vibration of objects on the back of the radar. Because
    radar waves are penetrating, the back lobe of the antenna signal may detect moving objects on the back of the
    radar. Metal shielding covers or metal backplates can be used to shield the radar backplate, reducing the impact
    caused by objects on the back of the radar.
  - Due to the differences in the target's size, state, RCS, etc., the distance accuracy of the target will
    fluctuate. Meanwhile, the farthest distance will also fluctuate slightly.
  - When there are multiple radars in the 24GHz band, please do not have their beams directly facing each other. Try
    to install them as far away as possible to avoid possible mutual interference.
- To meet the performance requirements of the onboard antenna, no metal parts are allowed to be placed around the
  antenna, and it should be kept away from high-frequency devices.
- The input voltage range of the power supply is 3.0V-3.6V. The power supply ripple should be within 100kHz without
  obvious frequency peaks. Users need to consider the corresponding ESD and lightning surge and other electromagnetic
  compatibility designs.

### 6.4. Installation environment requirements

This product needs to be installed in a suitable environment, ifused in the following environments, the detection
effect will be affected:

- There are continuously moving non-human objects in the sensing area, such as animals, constantly swinging curtains,
  large green plants directly facing the air outlet, etc.
- There are large areas of strong reflectors in the sensing area. Strong reflectors directly facing the radar antenna
  will cause interference.
- When wall-mounted, external interference factors such as air conditioners and electric fans on the indoor ceiling
  need to be taken into consideration.

### 6.5. Installation mode and induction range

- Wall-mounted installation method

![Wall-mounted installation](img/rd-03l-v2-specification-v2.0.0/Rd-03L_V2_Specification-en-V2.0.0.pdf-13-0.png)

*Figure 10 Schematic diagram of wall-mounted installation: 雷达 ("radar") on the 墙壁 ("wall") at 高度1.5米
("height 1.5 m"), covering a range of 8米 ("8 m") with a walking and a seated person.*

![Wall-hanging direction](img/rd-03l-v2-specification-v2.0.0/Rd-03L_V2_Specification-en-V2.0.0.pdf-13-1.png)

*Figure 11 Schematic diagram of the wall-hanging direction: X, Y and Z axes drawn over the module, with the pins
(OUT, RXD, TXD, GND, 3V3) on the right side.*

![Wall-mounted radar map](img/rd-03l-v2-specification-v2.0.0/Rd-03L_V2_Specification-en-V2.0.0.pdf-13-2.png)

*Figure 12 Wall-mounted radar map: polar plot of the detection range for 静止 ("stationary", up to about 4 m),
微动 ("micro-motion", about 6 m) and 运动 ("moving", about 8 m), over about ±60°.*

### 6.6. Power Supply

- Recommended voltage is 3.3V and the peak current is above 200mA.
- It is recommended to use LDO power supply; If DC-DC is used, it is recommended that the ripple be controlled within
  1000mV.
- It is recommended to reserve the position of the dynamic response capacitor in the DC-DC power supply circuit,
  which can optimize the output ripple when the load changes greatly.
- 3.3V power supply interface increases ESD device is recommended.

> Note (converter): "ripple within 1000mV" is as printed.

![DC-DC step-down circuit](img/rd-03l-v2-specification-v2.0.0/Rd-03L_V2_Specification-en-V2.0.0.pdf-14-0.png)

*Figure 13 DC-DC step-down circuit diagram: "12V--->3V3 2A" with an SY8120 buck converter (VCC_IN_12V to VCC_3V3),
4.7uH inductor; 预留位置 ("reserved position") marks the dynamic response capacitor CP2 (22pF).*

### 6.7. GPIO

- Some IO ports are led out from the periphery ofthe module. If you need to use them, it is recommended to connect a
  resistor of 10 to 100 ohms in series with the IO ports. This can suppress overshoot and make the levels on both
  sides more stable. It is helpful for both EMI and ESD.
- For the up and down pulling of special IO ports, please refer to the usage instructions in the specification sheet.
  This will affect the startup configuration of the module.
- The IO port ofthe module is 3.3V. If the level of the main control and the IO port of the module does not match, a
  level conversion circuit needs to be added.
- If the IO port is directly connected to the peripheral interface or pin headers and other terminals, it is
  recommended to reserve ESD devices near the IO port traces.

![Level conversion circuit](img/rd-03l-v2-specification-v2.0.0/Rd-03L_V2_Specification-en-V2.0.0.pdf-14-1.png)

*Figure 14 Level Conversion Circuit: two one-transistor (8050) level shifters, TXD 3.3V to RXD 5V (R1 2K to VCC_3.3V,
R2 4.7K to VCC_5V) and TXD 5V to RXD 3.3V (R3 2K, R4 4.7K, both rails labelled VCC_3.3V).*

## 7. Storage conditions

Products sealed in moisture-proofbags should be stored in a non-condensing atmosphere at <40℃/90%RH.

The module's moisture sensitivity level MSL is level 3.

After the vacuum bag is unwrapped, it must be used within 168 hours at 25±5℃/60%RH. Otherwise, it needs to be baked
before it can be put on line again.

## 8. Reflow welding curve diagram

![Reflow soldering curve](img/rd-03l-v2-specification-v2.0.0/Rd-03L_V2_Specification-en-V2.0.0.pdf-15-0.png)

*Figure 15 reflow soldering curve (labels in Chinese, translated): temperature (°C) over time (s). Ramp-up zone
25-150°C, 60-90 s, 1-3°C/s; preheat/soak zone 150-200°C, 60-120 s; reflow zone >217°C 60-90 s, peak temperature
235-250°C, 30-70 s (soldering time > 30 s); cooling zone peak to 180°C, -1 to -5°C/s; solder: tin-silver-copper
lead-free alloy (SAC305).*

## 9. Product package information

Rd-03L_V2 module is packaged in tape at 200 pcs /reel. As shown in the figure below:

![Packaging tape drawing](img/rd-03l-v2-specification-v2.0.0/Rd-03L_V2_Specification-en-V2.0.0.pdf-16-0.png)

*Figure 16 Packaging tape drawing: a blue tape reel.*

## 10. Contact us

- [Ai-Thinker official website](https://www.ai-thinker.com)
- [Office forum](http://bbs.ai-thinker.com)
- [Develop DOCS](https://docs.ai-thinker.com)
- [LinkedIn](https://www.linkedin.com/company/ai-thinker)
- [Tmall shop](https://aithinker.tmall.com)
- [Taobao shop](https://anxinke.taobao.com/)
- [Alibaba shop](https://ai-thinker.en.alibaba.com)
- Technical support email: support@aithinker.com
- Domestic business cooperation: sales@aithinker.com
- Overseas business cooperation: overseas@aithinker.com

Company Address: Room 403-405,408-410, Block C, Huafeng Smart Innovation Port, Gushu 2nd Road, Xixiang, Baoan
District, Shenzhen.

Tel: +86-0755-29162996

> Note (converter): the page also has two QR codes, "WeChat mini program" and "WeChat official account"; they were
> not kept.

## Disclaimer and Copyright Notice

The information in this document, including the URL address for reference, is subject to change without notice.

The document is provided "as is" without any warranty, including any warranty of merchantability, fitness for a
particular purpose or non-infringement, and any warranty mentioned elsewhere in any proposal, specification or
sample. This document does not assume any liability, including liability for infringement of any patent rights
arising from the use ofthe information in this document. This document does not grant any intellectual property
rights license, whether express or implied, by estoppel or otherwise.

The test data obtained in this article are all obtained by Ai-Thinker Laboratory, and the actual results may vary
slightly.

All trade names, trademarks and registered trademarks mentioned in this article are the property of their
respective owners and are hereby declared.

The final right of interpretation belongs to Shenzhen Ai-Thinker Technology Co., Ltd.

## Notice

The contents ofthis manual may be changed due to product version upgrades or other reasons.

Shenzhen Ai-Thinker Technology Co., Ltd. reserves the right to modify the contents ofthis manual without any notice
or reminder.

This manual is only used as a guide. Shenzhen Ai-Thinker Technology Co., Ltd. tries its best to provide accurate
information in this manual, but Shenzhen Ai-Thinker Technology Co., Ltd. does not ensure that the contents ofthe
manual are completely error-free, and all statements, information and suggestions in this manual do not constitute
any express or implied warranty.

## Important statement

Ai-Thinker may provide technical and reliability data "as is" (including data sheets), design resources (including
design for reference purposes), application or other design recommendations, network tools, security information and
other resources (the "these resources") and without warranty without express or implied warranty, including without
limitation, adaptability for a particular purpose or infringement of intellectual property rights of any third
party. And specifically declares that it is not liable for any inevitable or incidental losses arising from the
application or the use of any company products and circuits.

Ai-Thinker reserves the right to the information released in this document (including but not limited to the
indicators and product description) and any changes to the Company without notice to automatically replace and
replace all the information provided in the previous version ofthe same document number document.

These resources are available to skilled developers who design Essence products. You will assume all
responsibilities for the following: (1) select the appropriate optional products for your application; (2) design,
verify, and run your application and products during the full life cycle; and (3) ensure that your application
meets all corresponding standards, norms and laws, and any other functional.

Ai-Thinker authorizes you to use these resources only for the application of the Ai-Thinker products described in
this resource. Without the permission ofAi-Thinker, no unit or individual shall copy or copy part or all of these
resources without authorization, and shall not spread them in any form. You are not entitled to use any other
Principal or any third party intellectual property. You shall fully indemnify you for any claims, damages, costs,
losses and debts incurred by the result of the use ofthese resources.

The products available by Ai-Thinker are subject to the terms of sales or other applicable terms attached to the
products. Ai-Thinker may provide these resources does not extend or otherwise change the applicable warranty or
warranty disclaimer for the product release.
