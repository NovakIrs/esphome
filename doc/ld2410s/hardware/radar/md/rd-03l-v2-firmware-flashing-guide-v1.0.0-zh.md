# Ai-Thinker Rd-03L_V2 - Firmware flashing guide (V1.0.0, Chinese edition)

| | |
| --- | --- |
| Vendor | Shenzhen Ai-Thinker Technology Co., Ltd. |
| Title (as printed) | `Rd-03L_V2 版_固件烧录指导` ("Rd-03L_V2 version - firmware flashing guide") |
| Version (as printed) | V1.0.0 |
| Date (as printed) | 2025/10/25 (document history table); cover: "版权 ©2025" ("Copyright ©2025") |
| Copyright (as printed) | "Copyright © 2023 Shenzhen Ai-Thinker Technology Co., Ltd All Rights Reserved" (page footer) |
| Source file | [Rd-03L_V2_Firmware_Flashing_Guide-zh-V1.0.0.pdf](../raw/Rd-03L_V2_Firmware_Flashing_Guide-zh-V1.0.0.pdf) (10 PDF pages) |
| Downloaded | 2026-12-03 from <https://aithinker-static.oss-cn-shenzhen.aliyuncs.com/docs/Public%20Document%20Center/Radar/rd-03/Rd-03L_V2/Support/Rd-03L_V2%E7%89%88%E5%9B%BA%E4%BB%B6%E7%83%A7%E5%BD%95%E6%8C%87%E5%AF%BC%E6%96%87%E6%A1%A3.pdf> (product page <https://docs.ai-thinker.com/en/Rd-03L_V2/>) |
| File sha256 | `658c0ff4705f4325ead5b8a2efe639ba5fa6120475337084e2bbd85c0d14a86d` |
| Content of this file | Full English translation of the Chinese guide: wiring a DAP-Link (CMSIS-DAP) probe to the J1 SWD pads and flashing a `.hex` file into the module's PUYA PY32F030x8 MCU with Keil MDK 5 |

The whole body of this file is the converter's English translation of the Chinese text. Keil UI labels are English in
the tool and are kept as printed. Page headers ("Rd-03L_V2 版_固件烧录指导 V1.0.0" and the Ai-Thinker logo), page
footers ("Copyright © 2023 ...", "第 N 页 共 10 页" = "page N of 10") and the cover logo were removed. Lines starting
with "> Note (converter):" were added by the converter.

> Note (converter): the cover says "©2025" and the footer of every page "Copyright © 2023"; both are printed as is.

## Contents

- [Document history](#document-history)
- [1. Hardware wiring](#1-hardware-wiring)
- [2. Firmware flashing](#2-firmware-flashing)
- [3. Contact us](#3-contact-us)
- [Disclaimer and copyright notice](#disclaimer-and-copyright-notice)
- [Notice](#notice)
- [Important statement](#important-statement)

> Note (converter): the vendor table of contents (PDF page 3) lists: 1. Hardware wiring (p. 4), 2. Firmware flashing
> (p. 4), 3. Contact us (p. 8), Disclaimer and copyright notice (p. 9), Notice (p. 9), Important statement (p. 10).

## Document history

| Version | Date | Content created/revised | Created by | Approved by |
| --- | --- | --- | --- | --- |
| V1.0.0 | 2025/10/25 | First edition | 钱泽铠 (Qian Zekai) | 徐宏 (Xu Hong) |

> Note (converter): the printed table has 20 further empty rows, omitted here.

## 1. Hardware wiring

This example uses a DAP LINK programmer to flash the firmware; for the hardware wiring see Table 1.

**Table 1 DAP LINK wiring (J1 pin pads)**

| Rd-03L_V2 | DAP LINK |
| --- | --- |
| GND | GND |
| DIO | SWD |
| CLK | SCK |
| 3V3 | 3V3 |

> Note (converter): "SWD" and "SCK" are the vendor's names for the probe's SWDIO and SWCLK lines.

## 2. Firmware flashing

> Note (converter): the steps in this section are numbered 1.1 to 1.3 in the PDF (not 2.1 to 2.3); the later steps
> are not numbered. Kept as printed.

1.1 Install the Keil5 software; this guide does not include a software installation tutorial.

1.2 Click to download [Puya.PY32F0xx_DFP.1.2.8.pack](https://aithinker-static.oss-cn-shenzhen.aliyuncs.com/docs/media/Radar/tools/Puya.PY32F0xx_DFP.1.2.8.pack)
and install it.

1.3 Open the Keil5 software, choose Project -> New uVisionProject and create a new project; ***the project name must
be the same as the hex file name*** (emphasised in the PDF). In the Device window that opens, choose
Puya -> PY32F0Series -> PY32F030 -> PY32F030x8 and click "OK" to confirm; in the Manage Run-Time Environment window
that opens, click Cancel.

![Figure 1](img/rd-03l-v2-firmware-flashing-guide-v1.0.0-zh/Rd-03L_V2_Firmware_Flashing_Guide-zh-V1.0.0.pdf-3-0.png)

*Figure 1. hex file flashing step 1 - new project. Keil menu Project with "New µVision Project..." highlighted.*

![Figure 2](img/rd-03l-v2-firmware-flashing-guide-v1.0.0-zh/Rd-03L_V2_Firmware_Flashing_Guide-zh-V1.0.0.pdf-4-0.png)

*Figure 2. hex file flashing step 2 - select the chip. "Options for Target 'Project'", Device tab: Vendor Puya, Device
PY32F030x8, Toolset ARM, Software Pack "Puya.PY32F0xx_DFP.1.2.8"; PY32F030x8 selected in the device tree.*

Click Options for Target, choose Output in the window that opens, click Select Folder for Objects and select the hex
file to be flashed; enter the hex file name (including the extension) in Name of Executable, and click OK.

![Figure 3](img/rd-03l-v2-firmware-flashing-guide-v1.0.0-zh/Rd-03L_V2_Firmware_Flashing_Guide-zh-V1.0.0.pdf-4-2.png)

*Figure 3. hex file flashing step 3 - select the file. Red callouts: "1. 点击魔法棒" ("1. Click the magic wand", the
Options for Target toolbar button), "2. 点击Output" ("2. Click Output"), "3. 选择固件" ("3. Select the firmware", on
Select Folder for Objects...), "4. 固件名称粘贴到此处" ("4. Paste the firmware name here", on Name of Executable).
The example firmware name is "(3103) XenD106L_BootLoader_Merged_App"; Create Executable points to
"..\..\..\..\(3103) XenD106L_BootLoader_Merged_App.hex" and "Create HEX File" is checked.*

Click Project, choose Options for Target, choose Debug in the window that opens and select the debug adapter (DAP LINK
is the example here); click Settings, configure the adapter on the Debug tab with Port set to SW, and on the Flash
Download tab select Erase Full Chip; click OK.

![Figure 4](img/rd-03l-v2-firmware-flashing-guide-v1.0.0-zh/Rd-03L_V2_Firmware_Flashing_Guide-zh-V1.0.0.pdf-5-0.png)

*Figure 4. hex file flashing step 4 - select the programmer. Debug tab, "Use:" drop-down open with "CMSIS-DAP Debugger"
highlighted.*

![Figure 5](img/rd-03l-v2-firmware-flashing-guide-v1.0.0-zh/Rd-03L_V2_Firmware_Flashing_Guide-zh-V1.0.0.pdf-5-1.png)

*Figure 5. hex file flashing step 5 - configure the programmer. "CMSIS-DAP Cortex-M Target Driver Setup", Debug tab:
Port SW, Max Clock 10MHz, SW device IDCODE 0x0BC11477 "ARM CoreSight SW-DP", Connect Normal, Reset SYSRESETREQ,
"Reset after Connect" checked.*

![Figure 6](img/rd-03l-v2-firmware-flashing-guide-v1.0.0-zh/Rd-03L_V2_Firmware_Flashing_Guide-zh-V1.0.0.pdf-6-0.png)

*Figure 6. hex file flashing step 6 - select flash erase. Flash Download tab: Erase Full Chip, Program and Verify
checked; RAM for Algorithm start 0x20000000, size 0x00001000; programming algorithm "Cortex-M0+ 64kB Flash", 64k,
On-chip Flash, 08000000H - 0800FFFFH.*

Connect the Rd-03L_V2 radar module to the computer through the DAP-LINK programmer and, **within three seconds**
(printed in red), click Flash and choose Download; the hex file is then flashed into the Rd-03L_V2. (If nothing is
done within three seconds, the DAP cannot be recognised.)

![Figure 7](img/rd-03l-v2-firmware-flashing-guide-v1.0.0-zh/Rd-03L_V2_Firmware_Flashing_Guide-zh-V1.0.0.pdf-6-1.png)

*Figure 7. hex file flashing step 7 - Download. Keil menu Flash with "Download F8" highlighted.*

![Figure 8](img/rd-03l-v2-firmware-flashing-guide-v1.0.0-zh/Rd-03L_V2_Firmware_Flashing_Guide-zh-V1.0.0.pdf-6-2.png)

*Figure 8. hex file flashing step 8 - flashing succeeded. Build output window:*

```text
Load "..\\..\\..\\..\\(3103) XenD106L_BootLoader_Merged_App.hex"
Include "E:\\Keil5\\PACKAGE\\Puya\\PY32F0xx_DFP\\1.2.8\\CMSIS\\Flash\\PY32F0xx_64.FLM"
ELF...
^
*** error 10: Syntax error
Full Chip Erase Done.
Programming Done.
Verify OK.
Application running ...
RDDI-DAP Error
Flash Load finished at 15:34:46
```

> Note (converter): the log in Figure 8 contains "*** error 10: Syntax error" and "RDDI-DAP Error" although the
> caption calls it a successful flash; erase, programming and verify are reported OK. The third line shows unreadable
> characters (rendered as boxes) in the screenshot. The guide does not say why the three-second window exists.

## 3. Contact us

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
