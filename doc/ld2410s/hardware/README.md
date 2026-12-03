# HLK-LD2410S hardware: chip vendor documents

Vendor documents for the two chips on the HLK-LD2410S module, collected on 3 Dec 2026. Each folder keeps the original
files byte-for-byte in `raw/` (names `<title>-<lang>-<version>`, lang = en|zh) and a Markdown conversion of each in
`md/` (figures in `md/img/<document>/`). Chinese documents are translated to English, or list their differences
from the English edition. Each Markdown file starts with a table giving the source URL and sha256.

## Radar SoC: Iclegend ICL1112 (`radar/`)

[ICL1112-radar.md](radar/ICL1112-radar.md) is our own analysis of the chip from the LD2410S firmware (SPI links,
register tables, access through the LD2410S protocol). It was moved here from `firmware/` on 3 Dec 2026.

| Markdown | Original | Content |
| --- | --- | --- |
| [iclegend-product-brochure-2026.10.md](radar/md/iclegend-product-brochure-2026.10.md) | [Iclegend_Product_Brochure-en-2026.10.pdf](radar/raw/Iclegend_Product_Brochure-en-2026.10.pdf) | Iclegend product brochure V1.0 (2026-07-14); ICL1112 pages in full, other products summarised |
| [rd-03l-v2-specification-v2.0.0.md](radar/md/rd-03l-v2-specification-v2.0.0.md) | [Rd-03L_V2_Specification-en-V2.0.0.pdf](radar/raw/Rd-03L_V2_Specification-en-V2.0.0.pdf) | Ai-Thinker Rd-03L_V2 module (ICL1112) specification V2.0.0 |
| [rd-03l-v2-serial-communication-protocol-v1.0.0.md](radar/md/rd-03l-v2-serial-communication-protocol-v1.0.0.md) | [Rd-03L_V2_Serial_Communication_Protocol-en-V1.0.0.pdf](radar/raw/Rd-03L_V2_Serial_Communication_Protocol-en-V1.0.0.pdf) | Rd-03L_V2 UART protocol V1.0.0 |
| [rd-03l-v2-serial-communication-protocol-v1.0.0-zh.md](radar/md/rd-03l-v2-serial-communication-protocol-v1.0.0-zh.md) | [Rd-03L_V2_Serial_Communication_Protocol-zh-V1.0.0.pdf](radar/raw/Rd-03L_V2_Serial_Communication_Protocol-zh-V1.0.0.pdf) | Chinese edition: differences from the English one |
| [rd-03l-v2-user-manual-v1.0.0-zh.md](radar/md/rd-03l-v2-user-manual-v1.0.0-zh.md) | [Rd-03L_V2_User_Manual-zh-V1.0.0.pdf](radar/raw/Rd-03L_V2_User_Manual-zh-V1.0.0.pdf) | Rd-03L_V2 user manual V1.0.0 (translated) |
| [rd-03l-v2-firmware-flashing-guide-v1.0.0-zh.md](radar/md/rd-03l-v2-firmware-flashing-guide-v1.0.0-zh.md) | [Rd-03L_V2_Firmware_Flashing_Guide-zh-V1.0.0.pdf](radar/raw/Rd-03L_V2_Firmware_Flashing_Guide-zh-V1.0.0.pdf) | Rd-03L_V2 firmware flashing guide V1.0.0 (translated) |
| [rd-03l-v2-power-consumption-test-report.md](radar/md/rd-03l-v2-power-consumption-test-report.md) | [Rd-03L_V2_Power_Consumption_Test_Report-en-2026.04.28.pdf](radar/raw/Rd-03L_V2_Power_Consumption_Test_Report-en-2026.04.28.pdf) | Rd-03L_V2 power consumption test report |
| [rd-03l-v2-reliability-test-report.md](radar/md/rd-03l-v2-reliability-test-report.md) | [Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf](radar/raw/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf) | Rd-03L_V2 reliability test report |

Sources: Iclegend product page <https://www.iclegend.com/en/product/ICL1112/>, Ai-Thinker Rd-03L_V2 page
<https://docs.ai-thinker.com/en/Rd-03L_V2/>.

Not downloaded:

| Document | Where | Reason |
| --- | --- | --- |
| DS10011RN_ICL1112 datasheet Rev. 1.4 (2026-03-27, 1.6 MB) | Iclegend product page | sample request only |
| AN10036N ICL1112 Hardware Design Guide Rev. 1.0 (2026-06-24) | Iclegend product page | sample request only |
| AN10009N SoC Temperature Detection Module Rev. 1.3; AN10038N SoC ADC Saturation Detection Rev. 1.2 | Iclegend product page | sample request only |
| DataBrief_ICL1112 Rev. 1.2 (2025-03-06, 138 KB) | Iclegend product page | needs an iclegend.com account |
| Iclegend product presentation, Chinese (May 2025) | <https://file1.elecfans.com/web3/M00/19/CE/wKgZO2ghy4OAXGf-AIDHdtmUGt4904.pdf> | older Chinese edition of the brochure, text layer mostly lost; already cited in ICL1112-radar.md |
| Rd-03L_V2 firmware (.hex), PCB package (.zip), ICL XenD106L tool v1.3.3.2 (.zip) | Ai-Thinker Rd-03L_V2 page | not documents |
| Rd-03L (V1) serial protocol (zh) | Ai-Thinker Rd-03L_V2 page | the document does not say which radar chip the V1 module uses |

## MCU: Puya PY32F030K28 (`mcu/`)

| Markdown | Original | Content |
| --- | --- | --- |
| [py32f030-datasheet-rev1.4.md](mcu/md/py32f030-datasheet-rev1.4.md) | [PY32F030_Datasheet-en-Rev1.4.pdf](mcu/raw/PY32F030_Datasheet-en-Rev1.4.pdf) | PY32F030 datasheet, English Rev 1.4 (2022) |
| [py32f030-datasheet-rev1.15-zh.md](mcu/md/py32f030-datasheet-rev1.15-zh.md) | [PY32F030_Datasheet-zh-Rev1.15.pdf](mcu/raw/PY32F030_Datasheet-zh-Rev1.15.pdf) | Chinese Rev 1.15 (2023-11): differences from the English Rev 1.4 |
| [py32f030-reference-manual-v1.2-zh.md](mcu/md/py32f030-reference-manual-v1.2-zh.md) | [PY32F030_Reference_Manual-zh-v1.2.pdf](mcu/raw/PY32F030_Reference_Manual-zh-v1.2.pdf) | reference manual v1.2 (Chinese, 412 pages): memory/boot, flash, RCC, SYSCFG, DMA, SPI, USART translated in full, other chapters summarised |
| [an1014-py32f0-spi-application-notes-zh.md](mcu/md/an1014-py32f0-spi-application-notes-zh.md) | [AN1014_PY32F0_SPI_Application_Notes-zh.pdf](mcu/raw/AN1014_PY32F0_SPI_Application_Notes-zh.pdf) | AN1014: SPI application notes (translated) |
| [ansa-1001-py32f030-application-guide-v1.2-zh.md](mcu/md/ansa-1001-py32f030-application-guide-v1.2-zh.md) | [ANSA-1001_PY32F030_Application_Guide-zh-V1.2.pdf](mcu/raw/ANSA-1001_PY32F030_Application_Guide-zh-V1.2.pdf) | ANSA-1001: PY32F030 application guide (translated) |
| [ansa-1002-py32f030-interrupt-vector-remapping-v1.0-zh.md](mcu/md/ansa-1002-py32f030-interrupt-vector-remapping-v1.0-zh.md) | [ANSA-1002_PY32F030_Interrupt_Vector_Remapping-zh-V1.0.pdf](mcu/raw/ANSA-1002_PY32F030_Interrupt_Vector_Remapping-zh-V1.0.pdf) | ANSA-1002: interrupt vector remapping, as used by an IAP bootloader (translated) |
| [py32f030-py32f003-faq-v1.0-zh.md](mcu/md/py32f030-py32f003-faq-v1.0-zh.md) | [PY32F030_PY32F003_FAQ-zh-V1.0.pdf](mcu/raw/PY32F030_PY32F003_FAQ-zh-V1.0.pdf) | PY32F030/PY32F003 FAQ (translated) |

Sources: the Puya documents come from the GitHub mirror <https://github.com/decaday/PY32_Docs>. The official site
<https://py32.org/mcu/PY32F030xx.html> has newer English editions that could not be downloaded, because
`download.py32.org` sends an incomplete TLS certificate chain:

| Document | URL |
| --- | --- |
| PY32F030 datasheet V2.5 (en) | <https://download.py32.org/Datasheet/en/PY32F030_Datasheet_V2.5.pdf> |
| PY32F030 reference manual V1.7 (en) | <https://download.py32.org/ReferenceManual/en/PY32F030_Reference_Manual_V1.7.pdf> |

A web browser usually downloads them without problems. Once they are saved in `mcu/raw/`, they should replace the older
editions above.
