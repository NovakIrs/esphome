# Iclegend Micro - Product Brochure (2026.10), ICL1112 extract

| | |
|---|---|
| Vendor | ICLEGEND MICRO (矽典微, Iclegend Micro) |
| Title (as printed) | PRODUCT BROCHURE |
| Version (as printed) | none printed; the vendor web page lists it as "ICL Product Brochure2026.10", V1.0 |
| Date (as printed) | none printed; published 2026-07-14 according to the vendor web page (PDF creation date 2026-07-14) |
| Copyright (as printed) | none printed |
| Source file | [Iclegend_Product_Brochure-en-2026.10.pdf](../raw/Iclegend_Product_Brochure-en-2026.10.pdf) (33 pages) |
| Downloaded | 2026-12-03 from <https://www.iclegend.com/en/resource/ICL1112/06967c2be1a64f77a83c419f3ab1cf52> (listed on <https://www.iclegend.com/en/product/ICL1112/>) |
| File sha256 | `47f53e4a7ad81d27629eaedde3a2c218605c9057da56d5880976722e9143e19b` |
| Content of this file | The ICL1112 page in full, every selection-table entry for the ICL1112, and the modules and development kits built on it; the other products only as a list |

This is a partial conversion. The brochure covers all Iclegend chips, modules and development kits; this repository
only needs the ICL1112 (the radar SoC of the HLK-LD2410S and of the Ai-Thinker Rd-03L_V2). Pages about the ICL1112
are converted in full; the other products are listed by name with one line each in
[Other products in the brochure](#other-products-in-the-brochure). Lines starting with "> Note (converter):" were
added by the converter and are not part of the vendor document. Brochure page numbers below are the numbers printed
on the pages (PDF page = printed page + 2).

## Contents

- [Brochure overview](#brochure-overview)
- [ICL1112 1T1R - 24GHz 1T1R mmWave Sensor SoC](#icl1112-1t1r---24ghz-1t1r-mmwave-sensor-soc)
  - [Key parameters](#key-parameters)
  - [Features](#features)
  - [Block diagram](#block-diagram)
  - [Applications](#applications)
- [Sensor SoC series selection table](#sensor-soc-series-selection-table)
- [Module: XenD106L ultra-low-power human presence detection](#module-xend106l-ultra-low-power-human-presence-detection)
- [EZ-XENSOR product selection table: XenD106L row](#ez-xensor-product-selection-table-xend106l-row)
- [Development kit selection tables](#development-kit-selection-tables)
- [DEV101 | 1T1R](#dev101--1t1r)
- [DEV103 | 1T1R](#dev103--1t1r)
- [DEV102 | 1T1R](#dev102--1t1r)
- [DEV111 series | 2T2R](#dev111-series--2t2r)
- [ONELAB development tool screenshots](#onelab-development-tool-screenshots)
- [Other products in the brochure](#other-products-in-the-brochure)
- [Contact](#contact)

## Brochure overview

> Note (converter): summary of PDF pages 1-3 (cover, company page with contents, "IC Series & Multiple
> Application"), not converted in full.

ICLEGEND MICRO ("WE MAKE RF SMART"; offices in Nanjing, Shanghai, Suzhou and Shenzhen) develops wireless SoCs, mainly
millimeter-wave sensors. The chip families are S3 series 24 GHz (1T1R, "Lightweight and Easy to use"), S5 series
24 GHz (1TnR), S7 series 24 GHz and S7 series 60 GHz (nTnR). The ICL1112 page carries the footer "SoC | S3 Series".

## ICL1112 1T1R - 24GHz 1T1R mmWave Sensor SoC

> Note (converter): brochure page 4 (PDF page 6), converted in full.

![ICL1112 chip](img/iclegend-product-brochure-2026.10/Iclegend_Product_Brochure-en-2026.10.pdf-5-1.png)

*Figure 1. Page header: ICL1112 1T1R, 24GHz 1T1R mmWave Sensor SoC, with a photo of the QFN32 chip marked "ICLEGEND
MICRO ICL1112".*

The ICL1112 stands as an industry-leading μA-level 24 GHz mmWave sensor SoC, boasting an impressive combination of
ultra-low power consumption (a mere 55 μA in a typical working scenario) and remarkable long-range detection
capability (extending beyond 150 meters). This chip presents a fully integrated mmWave sensing solution, with all
transceiver and signal processing paths consolidated onto a single, robust CMOS chip. With fewer external peripherals
and enhanced user-friendliness, it ushers in a new era of convenience. The latest enhancements not only cater to
battery-powered applications but also empower extended-range monitoring in consumer scenarios. This innovative
solution offers an ideal fit for a wide spectrum of sensor applications, facilitating the detection of human movement
and even life presence. The ICL1112 is set to redefine sensor technology.

### Key parameters

| Key Parameters | ICL1112 |
|---|---|
| RF Channel | 1T1R |
| Operating Frequency Range | 24 ~ 25 GHz |
| Max. TX Output Power | 12 dBm |
| FMCW Ramp Rate | Max. 20 MHz/µs |
| Frequency Modulation Error | 0.045% @250 MHz, FCC/CE compliant |
| RX Noise Figure | 10 dB |
| PLL Phase Noise | -97 dBc @1 MHz |
| ADC | 2.5 MHz/16 bit |
| DSP | Super-Resolution/Filter/CFAR Detection etc. |
| CFAR | Support |
| Interface | I2C/SPI/UART |
| Supply Voltage | 3.0 ~ 3.6 V |
| Average Current Consumption | 55 µA @0.3% duty cycle |
| High-precision TX Power Control/Detection | Support |
| Temperature | QFN32/4 mm x 4 mm |

> Note (converter): the last row is labelled "Temperature" but gives the package (QFN32, 4 mm × 4 mm); the same
> mistake is on the ICL1122 page.

### Features

- Single-chip SoC solution, with integration of 1 Tx, 1 Rx, ADC, PLL, DSP, PMIC. Powerful on-chip algorithms such as
  super-resolution, filtering and CFAR object detection for real-time detection of target's distance and velocity.
- Capable of µA-level battery-powered operation with the integration of power management and multiple low-power mode
  and suitable for ultra-low power consumption AIoT applications.
- Extremely low-frequency modulation error, large dynamic range and excellent RF performance. Capable of high precision
  and wide range detection, suitable for human presence detection.

### Block diagram

![ICL1112 SoC block diagram](img/iclegend-product-brochure-2026.10/Iclegend_Product_Brochure-en-2026.10.pdf-5-2.png)

*Figure 2. ICL1112 SoC block diagram. TX: PLL → ×3 → Drv → PA (with Power Detector) → TX antenna. RX: RX antenna →
LNA → mixer → IF & PGA → two ADCs → Digital Logic with DSP Accelerator. Pattern Generator (drives the PLL),
Temperature Sensor, Osc (external crystal), Power Management (DCDC, LDOs; pins DCDC_SW and V_T, V_R, V_A, V_D).
Interfaces: SPI/UART "DSP Data / DS RAW Data Output", I²C/SPI/UART "Chip Configuration".*

### Applications

![ICL1112 applications](img/iclegend-product-brochure-2026.10/Iclegend_Product_Brochure-en-2026.10.pdf-5-4.png)

*Figure 3. Application sketches: Low Energy Smart Homes Devices and Smart Lock (person at a door, a screen showing
检测到有人! "person detected!"); Human Presence Sensor Smart Appliances (person in front of a TV); Distance and Velocity
Detection Radar for Two-wheelers.*

## Sensor SoC series selection table

> Note (converter): brochure page 2 (PDF page 4), a rotated raster image. Cells that span several chips in the PDF are
> repeated in each column here.

![Sensor SoC series selection table](img/iclegend-product-brochure-2026.10/Iclegend_Product_Brochure-en-2026.10.pdf-3-0.png)

*Figure 4. Sensor SoC series | Selection Table (page image, rotated 90°).*

| Category | Parameter Indicator | ICL111A | ICL1112 | ICL1122 | S5KM312CL |
|---|---|---|---|---|---|
| Chip Architecture | Transceiver channels | 1T1R AiP | 1T1R | 1T2R | 1T2R |
| Chip Architecture | AiP Antenna | Support | / | / | / |
| Chip Architecture | Low Power Mode | Support, 55 µA @0.3% duty cycle | Support, 55 µA @0.3% duty cycle | Support, 70 uA @0.3% duty cycle | / |
| Chip Architecture | Cascading Extension (includes RF and synchronization signals) | No | Support | Support | Support |
| Receiver | Noise figure | 10 dB (E.I.N.F) | 10 dB | 10 dB | 10.5 dB |
| Transmitter | Power control range | 1~9 dBm (E.I.R.P.) | 0~12 dBm | 0~12 dBm | 9~12dBm |
| Transmitter | High precision power control | 1dB | MIN. 0.25dB | MIN. 0.25dB | MIN. 1dB |
| Transmitter | Transmission power detection | Support | Support | Support | / |
| Frequency Synthesizer | Frequency modulation bandwidth | 24~25 GHz | 24~25 GHz | 24~25 GHz | 23~27 GHz |
| Frequency Synthesizer | Phase noise (includes fractional division) | -97 dBc/Hz | -97 dBc/Hz | -97 dBc/Hz | -91dBc/Hz |
| Frequency Synthesizer | rms frequency modulation error 250MHz @24GHz FCC/CE | <0.045% | <0.045% | <0.045% | <0.5% |
| DSP/ADC | Zero-padding super resolution | Support | Support | Support | / |
| DSP/ADC | Maximum 1D/2D FFT points | 256/1024 | 256/1024 | 256/1024 | 256/1024 |
| DSP/ADC | On-chip target detection mechanism | CFAR | CFAR | CFAR | 2D FFT peak value |
| DSP/ADC | 16-bit ADC sampling rate | 312.5K~2.5MHz programmable | 312.5K~2.5MHz programmable | 312.5K~2.5MHz programmable | 2.5MHz |
| Data Interface | SPI interface type | Slave/Master | Slave/Master | Slave/Master | Slave |
| Data Interface | SPI transmission rate | 2 x 25 Mbps | 2 x 25 Mbps | 2 x 25 Mbps | 2 x 16.67 Mbps |
| Chip Appearance | Package type and size | FCCSP 5.5 x 5.5 mm | QFN32 4 mm x 4 mm | QFN32 4 mm x 4 mm | QFN32 4 mm x 4 mm |

> Note (converter): the ICL1112 page gives "Max. TX Output Power 12 dBm" and this table "Power control range
> 0~12 dBm".

## Module: XenD106L ultra-low-power human presence detection

> Note (converter): brochure page 10 (PDF page 12), "Reference Design | D Series", converted in full. The XenD106L is
> Iclegend's reference module with the ICL1112.

![XenD106L module](img/iclegend-product-brochure-2026.10/Iclegend_Product_Brochure-en-2026.10.pdf-11-1.png)

*Figure 5. XenD106L module, 20 mm × 20 mm: blue PCB with two patch antennas, the ICL1112 in the middle, silkscreen
"XEN106_6", and a 5-pin row labelled 3V3, GND, OT1, RX, OT2.*

> Note (converter): the pin labels 3V3, GND, OT1, RX, OT2 and the 20 mm × 20 mm two-patch layout are the same as on
> the HLK-LD2410S module photo in the Hi-Link user manual. The brochure does not mention Hi-Link or Ai-Thinker.

**XenD106L** Ultra-Low-Power Human Presence Detection

Battery-Powered Human Presence Detection mmWave Sensor

**Features**

| | |
|---|---|
| **Ultra-Low Power**: µA-level current for long battery life | **Human Life Detection**: Moving, micro-moving, stationary sitting and stationery lying human status distinguishable |
| **Wider Coverage**: Broad detection for stable sensing within the target zone | **Flexible Usage**: Battery-powered, compact size for easy integration |
| **Effortless Deployment**: Auto-generated parameter configuration for quick adaptation to diverse scenarios | **Worry-free Manufacturing**: Easy-to-use supporting resources for quick mass production |

**Specifications**

| | |
|---|---|
| Detection Range | 0 ~ 6 m motion and micro-motion<br>0 ~ 4 m stationary sitting and lying<br>detection range configurable |
| Operating Frequency | 24 ~ 24.25 GHz, FCC/CE/SRRC compliant |
| Operating Voltage | 3.3 V |
| Typical Operating Current | 56 µA |
| Detection Delay Time | 250 ms |
| Sensor SoC | ICL1112 (1T1R SoC) |
| Hardware Size | 20 mm x 20 mm |
| Detection Angle | 60° x 60° |
| Interface | UART, GPIO |
| IAP Function | In-application programming (IAP) using UART |

Note:The detection range is affected by the environment and the user's RCS, so the actual performance is subject to
the test results in the application environment.

![Illustration of Detection Range](img/iclegend-product-brochure-2026.10/Iclegend_Product_Brochure-en-2026.10.pdf-11-5.png)

*Figure 6. Illustration of Detection Range: polar plot, 0-6 m, -90° to 90°; blue = stationary sitting/stationary
lying (about 4 m), green = motion/micro-motion (about 6 m), over about ±60°.*

![Visualization tool](img/iclegend-product-brochure-2026.10/Iclegend_Product_Brochure-en-2026.10.pdf-11-6.png)

*Figure 7. Visualization Tool for Ultra-Low Power Human Presence Detection: ICL_XenD106L_Tool(v1.3.3.4), page
"Target Info."; status text "Target Status: Presence, Target Distance: 0.55m, Estimated average operating current
(current configuration): 0.07524 mA"; plots "FP VS RG" (fraction power in dB over range 0-10.5 m, energy value and
thresholds) and "Range VS Time"; Port No. COM4, BaudRate 115200; buttons View/Set Param., Target Info., Update FW,
User Manual.*

> Note (converter): the tool is the same "ICL_XenD106L_Tool" (here v1.3.3.4) that the Ai-Thinker Rd-03L_V2
> specification shows as v1.3.3.2, and it is connected at 115200 baud.

Powered by ICLEGEND MICRO mmWave sensor SoC ICL1112, together with highly accuracy human presence detection algorithm,
the XenD106L provides the ability of detecting moving/micro moving or stationary sitting / stationary lying human
within reconfigurable detection area and reports the real-time human target position under µA-level operating
current. The ultra-low energy operation can be powered by button batteries over years. It is suitable for standalone
human presence sensor, smart small appliances, and doorbell & door lock alarm system.

Applications (photos, not kept): Standalone Human Presence Sensor; Smart Small Appliances; Doorbell & Door Lock Human
Presence Alarm System.

## EZ-XENSOR product selection table: XenD106L row

> Note (converter): brochure page 7 (PDF page 9). The table does not name the SoC of each module; only the XenD106L
> row is taken, because its own page names the ICL1112.

| Category | Product ID | Full Name | Field of View | Hardware Size | Operating Voltage | Average Current | Applications |
|---|---|---|---|---|---|---|---|
| Ultra-Low Energy Human Presence Detection (XenD Series) | XenD106L | Battery-Operated Ultra-Low Power Human Presence Detection | 60° x 60° | 20 x 20 mm | 3.3 V | 56 µA | Human Presence Sensor, Smart Appliances, Doorbell & Door Lock Aalarms |

## Development kit selection tables

> Note (converter): brochure pages 21 and 22 (PDF pages 23 and 24), "Development Kit series | Optional Selection
> Table" of the ONELAB DEV series; both are rotated raster images. All rows are transcribed; the ICL1112 kits are
> DEV101, DEV101Pro, DEV103, DEV103Pro, DEV102, DEV111E, DEV111V and DEV111P.

![Development kit selection table 1](img/iclegend-product-brochure-2026.10/Iclegend_Product_Brochure-en-2026.10.pdf-22-0.png)

*Figure 8. Development kit selection table, page 21 (1T1R and AiP 1T1R kits, with board photos).*

![Development kit selection table 2](img/iclegend-product-brochure-2026.10/Iclegend_Product_Brochure-en-2026.10.pdf-23-0.png)

*Figure 9. Development kit selection table, page 22 (1T2R, 2T2R and 2T4R kits, with board photos).*

| Kit | Type | MCU (as printed on the axis) | Antenna gain, size | Description | Sensor SoC |
|---|---|---|---|---|---|
| DEV101Pro | 1T1R | M4 MCU, 64KB·144MHz, Enhanced Memory/Clock Speed | 1 dBi, 20 x 20 mm | Ultimate Cost-Efficiency | ICL1112 |
| DEV101 | 1T1R | M0 MCU, 8KB·24MHz, High Cost-Effectiveness | 1 dBi, 20 x 20 mm | Ultimate Cost-Efficiency | ICL1112 |
| DEV103Pro | 1T1R | M4 MCU | 5.5 dBi, 35 x 7 mm | Ultra-Narrow Bezel | ICL1112 |
| DEV103 | 1T1R | M0 MCU | 5.5 dBi, 35 x 7 mm | Ultra-Narrow Bezel | ICL1112 |
| DEV102 | 1T1R | M4 MCU | 14 dBi, 25 x 25 mm | High precision | ICL1112 |
| DEV101A Pro | AiP 1T1R | M4 MCU | 4 dBi, 15 x 15 mm | Ultra-Mini | ICL111A |
| DEV101A | AiP 1T1R | M0 MCU | 4 dBi, 12 x 12mm | Ultra-Mini | ICL111A |
| DEV103A Pro | AiP 1T1R | M4 MCU | 4 dBi, 35 x 6mm | Ultra-Mini + Ultra-Narrow Bezel | ICL111A |
| DEV103A | AiP 1T1R | M0 MCU | 4 dBi, 23 x 6mm | Ultra-Mini + Ultra-Narrow Bezel | ICL111A |
| DEV202H | 1T2R | M4 MCU, 64KB·144MHz Enhanced Memory/Clock Speed | 14 dBi, 34 x 15 mm | Horizontal Installation Optimized | ICL1122 |
| DEV202S | 1T2R | M4 MCU | 7 dBi, 30 x 7 mm | Ultra-Thin Long-Distance Detection | ICL1122 |
| DEV202E | 1T2R | M4 MCU | 15 dBi, 15 x 40 mm | Long-Distance Ranging for Large Spaces | ICL1122 |
| DEV202V | 1T2R | M4 MCU | 6 dBi, 15 x 25 mm | Small Size + Vertical Installation | ICL1122 |
| DEV111E | 2T2R | M4 MCU | 15 dBi, 20 x 44 mm | Large Space + High Angle Accuracy | ICL1112 |
| DEV111V | 2T2R | M4 MCU | 7 dBi, 20 x 30 mm | Small Size + High Angle Accuracy | ICL1112 |
| DEV111P | 2T2R | M4 MCU | 10 dBi, 15 x 35 mm | Small Size + 4D Performance | ICL1112 |
| DEV112P | 2T4R | M4 MCU, 96+128KB·240MHz, Enhanced Memory/Main Frequency | 6.5 dBi, 50 x 23 mm | Large Space + 4D Performance | ICL1122 |

## DEV101 | 1T1R

> Note (converter): brochure page 23 (PDF page 25), converted in full.

ONELAB | 24G mmWave Sensor Development Kit

DEV101/101Pro development kits are equipped with ICL1112 (1T1R) mmWave sensor SoC. Users can select between the M0
MCU Standard Edition or the M4 MCU High-Performance Edition. The module adopts a compact 20 mm x 20 mm hardware design.

![DEV101](img/iclegend-product-brochure-2026.10/Iclegend_Product_Brochure-en-2026.10.pdf-24-2.png) ![DEV101Pro](img/iclegend-product-brochure-2026.10/Iclegend_Product_Brochure-en-2026.10.pdf-24-3.png)

*Figure 10. DEV101 and DEV101Pro boards with the X/Y axes used for the beamwidth (page also shows a 1-yuan coin for
size comparison, not kept).*

> Note (converter): the two board images look alike; the left/right order DEV101, DEV101Pro is assumed from the
> page layout.

| Specifications | DEV101 (1T1R) | DEV101Pro (1T1R) |
|---|---|---|
| MCU | M0 MCU, Standard Edition | M4 MCU, High-Performance Edition |
| Sensor SoC | ICL1112 | ICL1112 |
| Beamwidth (6 dB) | X: -70°~70° Y: -70°~70° | X: -70°~70° Y: -70°~70° |
| Antenna Gain | 1 dBi | 1 dBi |
| Data Interface | UART, GPIO | UART, GPIO |
| Power Interface | Compatible with 2.54 mm and 2 mm pitch headers | Compatible with 2.54 mm and 2 mm pitch headers |
| Hardware Size | 20 mm x 20 mm | 20 mm x 20 mm |

\* The above specifications are for reference only. Performance and features may be updated according to specific
project requirements.

Tool Demonstration Interface and Configuration Interface: see
[ONELAB development tool screenshots](#onelab-development-tool-screenshots).

## DEV103 | 1T1R

> Note (converter): brochure page 24 (PDF page 26), converted in full. The board photos on this page are not
> available as separate image files; see the selection table image (Figure 8).

ONELAB | 24G mmWave Sensor Development Kit

DEV103/103Pro development kits are equipped with ICL1112 (1T1R) mmWave sensor SoC. Users can select between the M0
MCU Standard Edition or the M4 MCU High-Performance Edition. The module features a 35 mm x 7 mm narrow-bezel compact
design.

| Specifications | DEV103 (1T1R) | DEV103Pro (1T1R) |
|---|---|---|
| MCU | M0 MCU, Standard Edition | M4 MCU, High-Performance Edition |
| Sensor SoC | ICL1112 | ICL1112 |
| Beamwidth (6 dB) | X: -35 °~35 ° Y: -50 °~50 ° | X: -35 °~35 ° Y: -50 °~50 ° |
| Antenna Gain | 5.5 dBi | 5.5 dBi |
| Data Interface | UART, GPIO | UART, GPIO |
| Power Interface | 1.27 mm pin headers | 1.27 mm pin headers |
| Hardware Size | 35 mm x 7 mm | 35 mm x 7 mm |

\* The above specifications are for reference only. Performance and features may be updated according to specific
project requirements.

## DEV102 | 1T1R

> Note (converter): brochure page 27 (PDF page 29), converted in full.

ONELAB | 24G mmWave Sensor Development Kit

DEV102 development kit is based on ICL1112 1T1R mmWave sensor SoC, offering M4 MCU High-Performance configurations.
It comes in 25 mm x 25 mm layout options.

![DEV102](img/iclegend-product-brochure-2026.10/Iclegend_Product_Brochure-en-2026.10.pdf-28-2.png)

*Figure 11. DEV102 board (two 3-patch antenna arrays per side, pins O_T2, RX, O_T1, GND, 5V) with X/Y axes.*

| Specifications | DEV102 (1T1R) |
|---|---|
| MCU | M4 MCU High-Performance Edition |
| Sensor SoC | ICL1112 |
| Beamwidth (6 dB) | X: -42°~42° Y: -17°~17° |
| Antenna Gain | 14 dBi |
| Data Interface | UART |
| Power Interface | 2.54 mm pin headers |
| Hardware Size | 25 mm x 25 mm |

\*The above specifications are for reference only. Performance and features may be updated according to specific
project

> Note (converter): the footnote is cut off after "specific project" in the PDF.

## DEV111 series | 2T2R

> Note (converter): brochure page 28 (PDF page 30), converted in full.

ONELAB | 24G mmWave Sensor Development Kit

DEV111 series development kits are based on two ICL1112 1T1R mmWave sensor SoCs, offering M4 MCU High-Performance
configurations. They come in 20mm x 44mm / 20mm x 30mm / 15mm×35mm layout options.

![DEV111E](img/iclegend-product-brochure-2026.10/Iclegend_Product_Brochure-en-2026.10.pdf-29-6.png) ![DEV111V](img/iclegend-product-brochure-2026.10/Iclegend_Product_Brochure-en-2026.10.pdf-29-7.png) ![DEV111P](img/iclegend-product-brochure-2026.10/Iclegend_Product_Brochure-en-2026.10.pdf-29-5.png)

*Figure 12. DEV111E, DEV111V and DEV111P boards, each with two ICL1112 chips, with X/Y axes.*

| Specifications | DEV111E (2T2R) | DEV111V (2T2R) | DEV111P (2T2R) |
|---|---|---|---|
| MCU | M4 MCU High-Performance Edition | M4 MCU High-Performance Edition | M4 MCU High-Performance Edition |
| Sensor SoC | ICL1112 | ICL1112 | ICL1112 |
| Beamwidth (6 dB) | X: -55°~55° Y: -20°~20° | X: -60°~60° Y: -30°~30° | X: -50°~50° Y: -40°~40° |
| Antenna Gain | 15 dBi | 7 dBi | 10 dBi |
| Data Interface | UART | UART | UART |
| Power Interface | 1.5 mm (ZH1.5) connectors | 1.27 mm pin headers | 1.27 mm pin headers |
| Hardware Size | 20 mm x 44 mm | 20 mm x 30 mm | 15 mm x 35 mm |

\* The above specifications are for reference only. Performance and features may be updated according to specific
project requirements.

## ONELAB development tool screenshots

> Note (converter): the same two screenshots are printed on every DEV kit page (DEV101, DEV103, DEV102, DEV111 and
> the others); they are kept once.

![Tool Demonstration Interface](img/iclegend-product-brochure-2026.10/Iclegend_Product_Brochure-en-2026.10.pdf-24-4.png)

*Figure 13. Tool Demonstration Interface: "ICL mmWave Sensor(Development Tool)(v1.5.1.0)", range/energy plot (Frame:
75), heat maps (1DFFT, 2DFFT) and object information (range, angle, speed, SNR).*

![Configuration Interface](img/iclegend-product-brochure-2026.10/Iclegend_Product_Brochure-en-2026.10.pdf-24-5.png)

*Figure 14. Configuration Interface: "ICL mmWave Sensor(Register Configuration)(v1.5.1.0)": DSP output, wave,
firmware and antenna settings, chirp timing diagram and a register list (address/value).*

## Other products in the brochure

> Note (converter): not converted; one line each from the brochure.

SoCs:

- ICL111A (page 3): 24 GHz 1T1R mmWave sensor SoC with antenna in package (AiP), 55 µA @0.3% duty cycle, FCCSP
  5.5 × 5.5 mm.
- ICL1122 (page 5): 24 GHz 1T2R mmWave sensor SoC, 70 µA @0.3% duty cycle, multi-chip cascading, QFN32 4 × 4 mm.
- S5KM312CL (page 6): S5 series 1T2R mmWave sensor SoC, 22.5-27.5 GHz with 4 GHz bandwidth, cascading.

Modules (EZ-XENSOR reference designs):

- XenD101 series (XenD101H, XenD101HW, XenD101HS; page 8): human presence detection, 20 × 20 / 12 × 12 mm, "S1
  Series 1T1R" SoC or ICL111A (XenD101HS).
- XenD103 series (XenD103H, XenD103HW, XenD103HS; page 9): narrow-edge human presence detection, 35 × 7 / 23 × 6 mm,
  "S1 Series 1T1R" SoC or ICL111A (XenD103HS).
- XenG202G (page 11): hand wave gesture recognition (2D) and proximity wake-up, 30 × 7 mm.
- XenG101G (page 12): hand wave gesture recognition (counting) and proximity wake-up, 20 × 20 mm.
- XenP108Y (page 13): liquid level and position detection with the S5KM312CL, 44 × 36 mm.
- XenP202T series (XenP202TE, TH, TS, TV; page 14): multi-person trajectory detection with the ICL1122.
- XenP112TT (page 15): wide-area multi-person trajectory detection with two ICL1122, 50 × 23 mm.

Tools, evaluation boards and development kits:

- ONELAB development tool (page 16): PC tool for ICL development boards (waveform configuration, data export and
  analysis, open-source Python ranging/trajectory examples).
- EVB1122 (page 18), EVBKS5-E (page 19): ICL1122 evaluation boards (high-gain / wide-bandwidth antennas, STM32F429
  Cortex-M4 MCU).
- EVBKS5 (page 20): S5KM312CL evaluation board with wide-bandwidth antennas.
- DEV101A / DEV101A Pro (page 25), DEV103A / DEV103A Pro (page 26): development kits with the ICL111A AiP SoC.
- DEV202 series (DEV202H, S, E, V; page 29): development kits with the ICL1122.
- DEV112P (page 30): 2T4R development kit with two ICL1122.

> Note (converter): page 1 of the SoC overview mentions S7 series chips (24 GHz and 60 GHz, nTnR), but no S7 chip has
> its own page. The "S1 Series 1T1R" SoC of the XenD101/103 modules is not described anywhere in the brochure.

## Contact

ICLEGEND MICRO, info@iclegend.com, iclegend.com (WeChat and online-shop QR codes not kept).

- Nanjing: 1F, Building 3, Zhongke Innovation Plaza, 150 Pubin Road, Jiangbei, Nanjing, Jiangsu, China (211800)
- Shanghai: Office A301, Building 1, 95 Lane 85, Cailun Road, Pudong New Area, Shanghai, China (201203)
- Suzhou: Office 808, Building 1-A, 116 Chengyang Road, Xiangcheng District, Suzhou, China (215134)
- Shenzhen: Office 602, Block A, No.268 Chuangye 2nd road, Bao'an District, Shenzhen, China (518133)
