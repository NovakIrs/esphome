# Puya PY32F030 - ANSA-1001 PY32F030 series application guide (V1.2, Chinese edition)

| | |
| --- | --- |
| Vendor | Puya Semiconductor (Shanghai) Co., Ltd. |
| Title (as printed) | "应用指南 PY32F030系列应用指南" ("Application guide - PY32F030 series application guide") |
| Version (as printed) | V1.2 (last row of the version history; the document number ANSA-1001 is only in the file name) |
| Date (as printed) | 2021.1.15 (version history) |
| Copyright (as printed) | "Puya Semiconductor Co., Ltd." (no copyright line; important notice on the last page) |
| Source file | [ANSA-1001_PY32F030_Application_Guide-zh-V1.2.pdf](../raw/ANSA-1001_PY32F030_Application_Guide-zh-V1.2.pdf), 5 pages |
| Downloaded | 2026-12-03 from <https://raw.githubusercontent.com/decaday/PY32_Docs/main/PY32F030_003_002A/ApplicationNote/ANSA-1001%20PY32F030%E7%B3%BB%E5%88%97%E5%BA%94%E7%94%A8%E6%8C%87%E5%8D%97%20V1.2.pdf> (GitHub mirror of the Puya documents) |
| File sha256 | `467e29853b38eb92310ca705e8db346e47cc6d0bf4f6fff7d0dadcf8ae9aead1` |
| Content of this file | Full English translation of the PDF |

The whole body is the converter's English translation of the Chinese text. Page headers ("应用指南", "Application
guide"), footers ("Puya Semiconductor Page N of 5") and the "PUYA CONFIDENTIAL" watermark were removed. The PDF has no
figures; its images (logo and watermark) were not kept. Lines starting with "> Note (converter):" were added by the
converter.

> Note (converter): the date of V1.2 is printed as "2021.1.15", earlier than V1.1 (2021.12.28); the PDF was created on
> 2022-01-17, so 2022.1.15 is probably meant.

## Contents

- [1 Application notes](#1-application-notes)
  - [1.1 ADC](#11-adc)
  - [1.2 RCC](#12-rcc)
  - [1.3 LPTIM](#13-lptim)
  - [1.4 COMP](#14-comp)
  - [1.5 RTC](#15-rtc)
  - [1.6 SPI](#16-spi)
- [2 Version history](#2-version-history)
- [Important notice](#important-notice)

## 1 Application notes

The following are application notes. Where a parameter differs from the datasheet or the reference manual, this
document prevails.

### 1.1 ADC

#### 1.1.1 Disabling the ADC

After a conversion, if the ADC module must be disabled, reset it by setting ADCRST in the RCC_APBRSTR2 register to 1,
then clear ADCRST to 0.

#### 1.1.2 ADC reset

The ADC module is reset only by a power reset and by setting ADCRST in the RCC_APBRSTR2 register to 1. A system reset
does not reset the ADC module.

#### 1.1.3 ADC calibration

A software calibration sequence must be added before the ADC module is used for the first time or before the
environment changes. See the reference manual for details.

#### 1.1.4 ADC channel 0 scan sequence

In continuous and discontinuous mode, when only channel 0 is selected, the scan sequence must be set to downward;
upward scan is not supported.

#### 1.1.5 ADC single mode

In single mode, after a single conversion the ADC module must be enabled again (ADC_EN=1) before the next conversion
can start.

### 1.2 RCC

#### 1.2.1 MCO output clock

When the MCO output clock is supplied to other modules, wait until the RDY flag of the selected clock is set before
supplying the MCO clock to the other modules.

#### 1.2.2 Tsu(HSE)

Tsu(HSE), the HSE start-up time, is at most 200 ms; wait until the HSE clock RDY flag is set before continuing in
software.

#### 1.2.3 LSE_DRIVER level

When the LSE is used, set the LSE_DRIVER register value to 0x11 to select the strongest drive level.

### 1.3 LPTIM

#### 1.3.1 LPTIM clock source

The LPTIM internal clock source cannot be the LSE.

#### 1.3.2 Starting LPTIM several times

After a single count of LPTIM has ended, to restart LPTIM counting, wait until LPTIM_CNT reads 0 twice in a row, then
set SNGSTRT to start LPTIM counting again.

### 1.4 COMP

#### 1.4.1 Output delay Td

The comparator output delay Td is 50 ns plus 2 clock periods of the clock of the COMP module (PCLK, LSI, LSE).

### 1.5 RTC

#### 1.5.1 Register synchronisation

RTC register synchronisation methods:

1. Clear RTC_CRL.RSF and wait until hardware sets RTC_CRL.RSF; synchronisation takes about 1 s.
2. Clear RTC_CRL.RSF; software can then read RTC_CNT and RTC_DIV three times in a row. If the three values are the
   same, the RTC registers are synchronised and there is no need to wait for hardware to set RTC_CRL.RSF.

### 1.6 SPI

#### 1.6.1 SPI transmit and receive with DMA

When the SPI sends and receives data by DMA, it is recommended to give the DMA receive channel a higher priority than
the DMA transmit channel. By default the DMA channel priority follows the channel number from high to low, that is
CH1 > CH2 > CH3.

> Note (converter): the same advice is in [AN1014 section 7](an1014-py32f0-spi-application-notes-zh.md#7-spi-transmit-and-receive-with-dma).

## 2 Version history

| Version | Date | Changes | Author |
| --- | --- | --- | --- |
| V1.0 | 2021.10.20 | First edition | LSQ |
| V1.1 | 2021.12.28 | 1. Section 1.4.2 deleted<br>2. Section 1.1.5 added | LSQ |
| V1.2 | 2021.1.15 | 1. Section 1.6 added | LSQ |

## Important notice

Puya Semiconductor Co., Ltd.

IMPORTANT NOTICE
Puya Semiconductor reserves the right to make changes without further notice to any products or specifications herein.
Puya Semiconductor does not assume any responsibility for use of any its products for any particular purpose, nor does
Puya Semiconductor assume any liability arising out of the application or use of any its products or circuits. Puya
Semiconductor does not convey any license under its patent rights or other rights nor the rights of others.

> Note (converter): the important notice is printed in English in the PDF and is reproduced as printed.
