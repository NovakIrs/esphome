# Puya PY32F030 - Reference manual (V1.2, Chinese edition)

| | |
| --- | --- |
| Vendor | Puya Semiconductor (Shanghai) Co., Ltd. |
| Title (as printed) | "PY32F030 系列 32 位 ARM® Cortex®-M0+ 微控制器 参考手册" ("PY32F030 series 32-bit ARM® Cortex®-M0+ microcontroller reference manual") |
| Version (as printed) | V1.2 (page header "PY32F030 参考手册 V1.2" and version history) |
| Date (as printed) | 2022.07.26 (version history) |
| Copyright (as printed) | none printed |
| Source file | [PY32F030_Reference_Manual-zh-v1.2.pdf](../raw/PY32F030_Reference_Manual-zh-v1.2.pdf), 412 pages |
| Downloaded | 2026-12-03 from <https://raw.githubusercontent.com/decaday/PY32_Docs/main/PY32F030_003_002A/ReferenceManual/PY32F030%20Reference%20manual%20v1.2.pdf> (GitHub mirror of the Puya documents) |
| File sha256 | `81d4a2d58e573614ebf7568a242e7cf0e83a2c03ce529d9e4b080c17589b04cd` |
| Content of this file | Partial translation: full English table of contents; full translation of chapters 1, 3, 4, 7, 8, 10, 11, 27, 28 and 30; a short English summary with PDF page range for every other chapter |

> Note (converter): an English edition of this manual exists (Reference Manual V1.7, en) at
> <https://download.py32.org/ReferenceManual/en/PY32F030_Reference_Manual_V1.7.pdf>. It could not be downloaded on
> 2026-12-03 (the server sends an incomplete TLS certificate chain). When it is obtained it should replace this file.

This file covers the 412-page manual only in part. The chapters needed to understand the HLK-LD2410S firmware are
translated in full: the memory map and boot modes, the embedded flash (page erase, programming, option bytes,
protection, UID), the reset sources, the clocks and RCC registers, SYSCFG (memory remap), DMA, USART and SPI. Every
other chapter has its heading, its section list, its PDF page range and a short summary, marked "Summary (converter)".

The translated chapters are the converter's English translation of the Chinese text. Register descriptions keep every
bit field of the bit tables (name, access, reset value, function); the 32-column bit-layout grids printed above each
bit table repeat the same information and are not reproduced, except where a converter note says they differ. Page
headers ("PY32F030 参考手册 V1.2") and page numbers ("N/412") were removed. Vendor mistakes are kept and flagged;
lines starting with "> Note (converter):" were added by the converter; unclear translations are marked [uncertain].

Context: the HLK-LD2410S module uses a PY32F030K28. Its firmware ([../../../firmware/](../../../firmware/)) has an IAP
bootloader at 0x0800 0000 and the application at 0x0800 2C00, uses SPI1 (slave, DMA), SPI2 (master), USART2, flash
page erase, and reads the UID at 0x1FFF 0E00. Relevant sections: [3.3 memory map](#33-memory-organisation-overview),
[3.6 boot modes](#36-boot-modes), [4.3 UID](#43-unique-device-id-uid), [4.2 flash program and erase](#42-flash-functional-description),
[10 SYSCFG](#10-system-configuration-controller-syscfg), [11 DMA](#11-dma), [27 USART](#27-universal-synchronous-asynchronous-receiver-transmitter-usart),
[28 SPI](#28-serial-peripheral-interface-spi). Related Puya application notes:
[AN1014 SPI](an1014-py32f0-spi-application-notes-zh.md),
[ANSA-1001](ansa-1001-py32f030-application-guide-v1.2-zh.md),
[ANSA-1002 vector remapping](ansa-1002-py32f030-interrupt-vector-remapping-v1.0-zh.md),
[FAQ](py32f030-py32f003-faq-v1.0-zh.md).

## Contents

- [1. List of abbreviations used in register descriptions](#1-list-of-abbreviations-used-in-register-descriptions) (PDF page 18)
- [2. System architecture block diagram](#2-system-architecture-block-diagram) (PDF page 19)
- [3. Memory and bus architecture](#3-memory-and-bus-architecture) (PDF pages 20-25)
  - [3.1. System architecture](#31-system-architecture)
  - [3.2. Memory organisation](#32-memory-organisation)
  - [3.3. Memory organisation overview](#33-memory-organisation-overview)
  - [3.4. Embedded SRAM](#34-embedded-sram)
  - [3.5. Flash memory](#35-flash-memory)
  - [3.6. Boot modes](#36-boot-modes)
    - [3.6.1. Physical remap](#361-physical-remap)
    - [3.6.2. Embedded boot loader](#362-embedded-boot-loader)
- [4. Embedded flash](#4-embedded-flash) (PDF pages 26-48)
  - [4.1. Main flash features](#41-main-flash-features)
  - [4.2. Flash functional description](#42-flash-functional-description)
    - [4.2.1. Flash organisation](#421-flash-organisation)
    - [4.2.2. Flash read and access latency](#422-flash-read-and-access-latency)
    - [4.2.3. Flash program and erase](#423-flash-program-and-erase)
  - [4.3. Unique device ID (UID)](#43-unique-device-id-uid)
  - [4.4. Flash option bytes](#44-flash-option-bytes)
    - [4.4.1. Flash option words](#441-flash-option-words)
    - [4.4.2. Writing the flash option bytes](#442-writing-the-flash-option-bytes)
  - [4.5. Flash configuration bytes](#45-flash-configuration-bytes)
    - [4.5.1. HSI_TRIMMING_FOR_USER](#451-hsi_trimming_for_user)
    - [4.5.2. Temperature sensor calibration values](#452-temperature-sensor-calibration-values)
    - [4.5.3. HSI_4M/8M/16M/22.12M/24M_EPPARA0](#453-hsi_4m8m16m2212m24m_eppara0)
    - [4.5.4. HSI_4M/8M/16M/22.12M/24M_EPPARA1](#454-hsi_4m8m16m2212m24m_eppara1)
    - [4.5.5. HSI_4M/8M/16M/22.12M/24M_EPPARA2](#455-hsi_4m8m16m2212m24m_eppara2)
    - [4.5.6. HSI_4M/8M/16M/22.12M/24M_EPPARA3](#456-hsi_4m8m16m2212m24m_eppara3)
    - [4.5.7. HSI_4M/8M/16M/22.12M/24M_EPPARA4](#457-hsi_4m8m16m2212m24m_eppara4)
  - [4.6. Flash protection](#46-flash-protection)
    - [4.6.1. Flash software development kit (SDK) area protection](#461-flash-software-development-kit-sdk-area-protection)
    - [4.6.2. Flash read protection](#462-flash-read-protection)
    - [4.6.3. Flash write protection](#463-flash-write-protection)
    - [4.6.4. Option byte write protection](#464-option-byte-write-protection)
  - [4.7. Flash interrupts](#47-flash-interrupts)
  - [4.8. Flash registers](#48-flash-registers)
    - [4.8.1. FLASH access control register (FLASH_ACR)](#481-flash-access-control-register-flash_acr)
    - [4.8.2. FLASH key register (FLASH_KEYR)](#482-flash-key-register-flash_keyr)
    - [4.8.3. FLASH option key register (FLASH_OPTKEYR)](#483-flash-option-key-register-flash_optkeyr)
    - [4.8.4. FLASH status register (FLASH_SR)](#484-flash-status-register-flash_sr)
    - [4.8.5. FLASH control register (FLASH_CR)](#485-flash-control-register-flash_cr)
    - [4.8.6. FLASH option register (FLASH_OPTR)](#486-flash-option-register-flash_optr)
    - [4.8.7. FLASH SDK address register (FLASH_SDKR)](#487-flash-sdk-address-register-flash_sdkr)
    - [4.8.8. FLASH WRP address register (FLASH_WRPR)](#488-flash-wrp-address-register-flash_wrpr)
    - [4.8.9. FLASH sleep time configuration register (FLASH_STCR)](#489-flash-sleep-time-configuration-register-flash_stcr)
    - [4.8.10. FLASH TS0 register (FLASH_TS0)](#4810-flash-ts0-register-flash_ts0)
    - [4.8.11. FLASH TS1 register (FLASH_TS1)](#4811-flash-ts1-register-flash_ts1)
    - [4.8.12. FLASH TS2P register (FLASH_TS2P)](#4812-flash-ts2p-register-flash_ts2p)
    - [4.8.13. FLASH TPS3 register (FLASH_TPS3)](#4813-flash-tps3-register-flash_tps3)
    - [4.8.14. FLASH TS3 register (FLASH_TS3)](#4814-flash-ts3-register-flash_ts3)
    - [4.8.15. FLASH page erase TPE register (FLASH_PERTPE)](#4815-flash-page-erase-tpe-register-flash_pertpe)
    - [4.8.16. FLASH sector/mass erase TPE register (FLASH_SMERTPE)](#4816-flash-sectormass-erase-tpe-register-flash_smertpe)
    - [4.8.17. FLASH program TPE register (FLASH_PRGTPE)](#4817-flash-program-tpe-register-flash_prgtpe)
    - [4.8.18. FLASH pre-program TPE register (FLASH_PRETPE)](#4818-flash-pre-program-tpe-register-flash_pretpe)
    - [4.8.19. FLASH register map](#4819-flash-register-map)
- [5. Power control](#5-power-control) (PDF pages 49-51)
  - 5.1. Power supply (5.1.1. Power supply block diagram)
  - 5.2. Voltage regulator
  - 5.3. Dynamic voltage management
  - 5.4. Power supervision (5.4.1. Power-on reset (POR)/power-down reset (PDR)/brown-out reset (BOR), 5.4.2. Programmable voltage detector (PVD))
- [6. Low-power control](#6-low-power-control) (PDF pages 52-58)
  - 6.1. Low-power modes
  - 6.2. Sleep mode
  - 6.3. Stop mode
  - 6.4. Reducing the system clock frequency
  - 6.5. Peripheral clock gating
  - 6.6. Power management registers (PWR_CR1, PWR_CR2, PWR_SR and register map)
- [7. Reset](#7-reset) (PDF pages 59-60)
  - [7.1. Reset sources](#71-reset-sources)
    - [7.1.1. Power reset](#711-power-reset)
    - [7.1.2. System reset](#712-system-reset)
    - [7.1.3. NRST pin (external reset)](#713-nrst-pin-external-reset)
    - [7.1.4. Watchdog reset](#714-watchdog-reset)
    - [7.1.5. Software reset](#715-software-reset)
    - [7.1.6. Option byte reload reset](#716-option-byte-reload-reset)
- [8. Clocks](#8-clocks) (PDF pages 61-81)
  - [8.1. Clock sources](#81-clock-sources)
    - [8.1.1. High-speed external clock HSE](#811-high-speed-external-clock-hse)
    - [8.1.2. Low-speed external clock LSE](#812-low-speed-external-clock-lse)
    - [8.1.3. High-speed internal clock HSI](#813-high-speed-internal-clock-hsi)
    - [8.1.4. Low-speed internal clock LSI](#814-low-speed-internal-clock-lsi)
    - [8.1.5. PLL](#815-pll)
  - [8.2. Clock tree](#82-clock-tree)
  - [8.3. Clock security system (CSS)](#83-clock-security-system-css)
  - [8.4. Clock output capability](#84-clock-output-capability)
  - [8.5. TIM14 internal and external clock calibration](#85-tim14-internal-and-external-clock-calibration)
    - [8.5.1. HSI calibration](#851-hsi-calibration)
    - [8.5.2. LSI calibration](#852-lsi-calibration)
  - [8.6. Reset/clock registers](#86-resetclock-registers)
    - [8.6.1. Clock control register (RCC_CR)](#861-clock-control-register-rcc_cr)
    - [8.6.2. Internal clock source calibration register (RCC_ICSCR)](#862-internal-clock-source-calibration-register-rcc_icscr)
    - [8.6.3. Clock configuration register (RCC_CFGR)](#863-clock-configuration-register-rcc_cfgr)
    - [8.6.4. PLL configuration register (RCC_PLLCFGR)](#864-pll-configuration-register-rcc_pllcfgr)
    - [8.6.5. External clock source control register (RCC_ECSCR)](#865-external-clock-source-control-register-rcc_ecscr)
    - [8.6.6. Clock interrupt enable register (RCC_CIER)](#866-clock-interrupt-enable-register-rcc_cier)
    - [8.6.7. Clock interrupt flag register (RCC_CIFR)](#867-clock-interrupt-flag-register-rcc_cifr)
    - [8.6.8. Clock interrupt clear register (RCC_CICR)](#868-clock-interrupt-clear-register-rcc_cicr)
    - [8.6.9. I/O port reset register (RCC_IOPRSTR)](#869-io-port-reset-register-rcc_ioprstr)
    - [8.6.10. AHB peripheral reset register (RCC_AHBRSTR)](#8610-ahb-peripheral-reset-register-rcc_ahbrstr)
    - [8.6.11. APB peripheral reset register 1 (RCC_APBRSTR1)](#8611-apb-peripheral-reset-register-1-rcc_apbrstr1)
    - [8.6.12. APB peripheral reset register 2 (RCC_APBRSTR2)](#8612-apb-peripheral-reset-register-2-rcc_apbrstr2)
    - [8.6.13. I/O port clock enable register (RCC_IOPENR)](#8613-io-port-clock-enable-register-rcc_iopenr)
    - [8.6.14. AHB peripheral clock enable register (RCC_AHBENR)](#8614-ahb-peripheral-clock-enable-register-rcc_ahbenr)
    - [8.6.15. APB peripheral clock enable register 1 (RCC_APBENR1)](#8615-apb-peripheral-clock-enable-register-1-rcc_apbenr1)
    - [8.6.16. APB peripheral clock enable register 2 (RCC_APBENR2)](#8616-apb-peripheral-clock-enable-register-2-rcc_apbenr2)
    - [8.6.17. Peripheral independent clock configuration register (RCC_CCIPR)](#8617-peripheral-independent-clock-configuration-register-rcc_ccipr)
    - [8.6.18. RTC domain control register (RCC_BDCR)](#8618-rtc-domain-control-register-rcc_bdcr)
    - [8.6.19. Control/status register (RCC_CSR)](#8619-controlstatus-register-rcc_csr)
    - [8.6.20. RCC register map](#8620-rcc-register-map)
- [9. General-purpose I/O (GPIO)](#9-general-purpose-io-gpio) (PDF pages 82-93)
  - 9.1. GPIO introduction
  - 9.2. GPIO functional description
  - 9.3. GPIO functional description (printed twice)
  - 9.4. GPIO registers (GPIOx_MODER, OTYPER, OSPEEDR, PUPDR, IDR, ODR, BSRR, LCKR, AFRL, AFRH, BRR for x = A, B, F, and the register map)
- [10. System configuration controller (SYSCFG)](#10-system-configuration-controller-syscfg) (PDF pages 94-98)
  - [10.1. System configuration registers](#101-system-configuration-registers)
    - [10.1.1. SYSCFG configuration register 1 (SYSCFG_CFGR1)](#1011-syscfg-configuration-register-1-syscfg_cfgr1)
    - [10.1.2. SYSCFG configuration register 2 (SYSCFG_CFGR2)](#1012-syscfg-configuration-register-2-syscfg_cfgr2)
    - [10.1.3. SYSCFG configuration register 3 (SYSCFG_CFGR3)](#1013-syscfg-configuration-register-3-syscfg_cfgr3)
    - [10.1.4. SYSCFG register map](#1014-syscfg-register-map)
- [11. DMA](#11-dma) (PDF pages 99-113)
  - [11.1. Introduction](#111-introduction)
  - [11.2. DMA main features](#112-dma-main-features)
  - [11.3. DMA functional description](#113-dma-functional-description)
    - [11.3.1. DMA transactions](#1131-dma-transactions)
    - [11.3.2. Arbiter](#1132-arbiter)
    - [11.3.3. DMA channels](#1133-dma-channels)
    - [11.3.4. Programmable data width, data alignment and endianness](#1134-programmable-data-width-data-alignment-and-endianness)
    - [11.3.5. Error management](#1135-error-management)
    - [11.3.6. DMA interrupts](#1136-dma-interrupts)
    - [11.3.7. DMA request mapping](#1137-dma-request-mapping)
  - [11.4. DMA registers](#114-dma-registers)
    - [11.4.1. DMA interrupt status register (DMA_ISR)](#1141-dma-interrupt-status-register-dma_isr)
    - [11.4.2. DMA interrupt flag clear register (DMA_IFCR)](#1142-dma-interrupt-flag-clear-register-dma_ifcr)
    - [11.4.3. DMA channel 1 configuration register (DMA_CCR1)](#1143-dma-channel-1-configuration-register-dma_ccr1)
    - [11.4.4. DMA channel 1 number of data register (DMA_CNDTR1)](#1144-dma-channel-1-number-of-data-register-dma_cndtr1)
    - [11.4.5. DMA channel 1 peripheral address register (DMA_CPAR1)](#1145-dma-channel-1-peripheral-address-register-dma_cpar1)
    - [11.4.6. DMA channel 1 memory address register (DMA_CMAR1)](#1146-dma-channel-1-memory-address-register-dma_cmar1)
    - [11.4.7. DMA channel 2 configuration register (DMA_CCR2)](#1147-dma-channel-2-configuration-register-dma_ccr2)
    - [11.4.8. DMA channel 2 number of data register (DMA_CNDTR2)](#1148-dma-channel-2-number-of-data-register-dma_cndtr2)
    - [11.4.9. DMA channel 2 peripheral address register (DMA_CPAR2)](#1149-dma-channel-2-peripheral-address-register-dma_cpar2)
    - [11.4.10. DMA channel 2 memory address register (DMA_CMAR2)](#11410-dma-channel-2-memory-address-register-dma_cmar2)
    - [11.4.11. DMA channel 3 configuration register (DMA_CCR3)](#11411-dma-channel-3-configuration-register-dma_ccr3)
    - [11.4.12. DMA channel 3 number of data register (DMA_CNDTR3)](#11412-dma-channel-3-number-of-data-register-dma_cndtr3)
    - [11.4.13. DMA channel 3 peripheral address register (DMA_CPAR3)](#11413-dma-channel-3-peripheral-address-register-dma_cpar3)
    - [11.4.14. DMA channel 3 memory address register (DMA_CMAR3)](#11414-dma-channel-3-memory-address-register-dma_cmar3)
    - [11.4.15. DMA register map](#11415-dma-register-map)
- [12. Interrupts and events](#12-interrupts-and-events) (PDF pages 114-129)
  - 12.1. Nested vectored interrupt controller (NVIC) (12.1.1. Main features, 12.1.2. SysTick calibration value register, 12.1.3. Interrupt and exception vectors)
  - 12.2. Extended interrupt/event controller (EXTI)
  - 12.3. EXTI registers (EXTI_RTSR, EXTI_FTSR, EXTI_SWIER, EXTI_PR, EXTI_EXTICR1 to 3, EXTI_IMR, EXTI_EMR, register map)
- [13. Cyclic redundancy check (CRC)](#13-cyclic-redundancy-check-crc) (PDF pages 130-132)
  - 13.1. Introduction
  - 13.2. CRC main features
  - 13.3. CRC functional description
  - 13.4. CRC registers (CRC_DR, CRC_IDR, CRC_CR, register map)
- [14. Analog-to-digital converter (ADC)](#14-analog-to-digital-converter-adc) (PDF pages 133-158)
  - 14.1. Introduction
  - 14.2. ADC main features
  - 14.3. ADC functional description
  - 14.4. External trigger conversion and trigger polarity (EXTSEL, EXTEN)
  - 14.5. Data management
  - 14.6. Low-power features
  - 14.7. Analog watchdog
  - 14.8. Temperature sensor and internal reference voltage
  - 14.9. ADC interrupts
  - 14.10. ADC registers (ADC_ISR, ADC_IER, ADC_CR, ADC_CFGR1, ADC_CFGR2, ADC_SMPR, ADC_TR, ADC_CHSELR, ADC_DR, ADC_CCSR, ADC_CCR, register map)
- [15. Comparator (COMP)](#15-comparator-comp) (PDF pages 159-166)
  - 15.1. Introduction
  - 15.2. COMP main features
  - 15.3. COMP functional description
  - 15.4. COMP registers (COMP1_CSR, COMP1_FR, COMP2_CSR, COMP2_FR, register map)
- [16. LED controller](#16-led-controller) (PDF pages 167-172)
  - 16.1. LED introduction
  - 16.2. LED functional description
  - 16.3. LED registers (LED_CR, LED_PR, LED_TR, LED_DR0 to LED_DR3, LED_IR, register map)
- [17. Advanced-control timer (TIM1)](#17-advanced-control-timer-tim1) (PDF pages 173-224)
  - 17.1. TIM1 introduction
  - 17.2. TIM1 main features
  - 17.3. TIM1 functional description
  - 17.4. TIM1 register description
- [18. General-purpose timer (TIM3)](#18-general-purpose-timer-tim3) (PDF pages 225-268)
  - 18.1. TIM3 introduction
  - 18.2. TIM3 main features
  - 18.3. TIM3 functional description
  - 18.4. TIM3 registers
- [19. General-purpose timer (TIM14)](#19-general-purpose-timer-tim14) (PDF pages 269-285)
  - 19.1. TIM14 introduction
  - 19.2. TIM14 main features
  - 19.3. TIM14 functional description
  - 19.4. TIM14 registers
- [20. General-purpose timers (TIM16/17)](#20-general-purpose-timers-tim1617) (PDF pages 286-313)
  - 20.1. TIM16/TIM17 main features
  - 20.2. TIM16/TIM17 functional description
  - 20.3. TIM16/TIM17 registers
- [21. Infrared interface (IRTIM)](#21-infrared-interface-irtim) (PDF page 314)
- [22. Low-power timer (LPTIM)](#22-low-power-timer-lptim) (PDF pages 315-321)
  - 22.1. Introduction
  - 22.2. LPTIM main features
  - 22.3. LPTIM functional description
  - 22.4. LPTIM low-power modes
  - 22.5. LPTIM interrupts
  - 22.6. LPTIM registers (LPTIM_ISR, LPTIM_ICR, LPTIM_IER, LPTIM_CFGR, LPTIM_CR, LPTIM_ARR, LPTIM_CNT, register map)
- [23. Independent watchdog (IWDG)](#23-independent-watchdog-iwdg) (PDF pages 322-325)
  - 23.1. Introduction
  - 23.2. IWDG main features
  - 23.3. IWDG functional description
  - 23.4. IWDG registers (IWDG_KR, IWDG_PR, IWDG_RLR, IWDG_SR, register map)
- [24. Window watchdog (WWDG)](#24-window-watchdog-wwdg) (PDF pages 326-330)
  - 24.1. Introduction
  - 24.2. WWDG main features
  - 24.3. WWDG functional description
  - 24.4. WWDG registers (WWDG_CR, WWDG_CFR, WWDG_SR, register map)
- [25. Real-time clock (RTC)](#25-real-time-clock-rtc) (PDF pages 331-341)
  - 25.1. Introduction
  - 25.2. RTC main features
  - 25.3. RTC functional description
  - 25.4. RTC registers (RTC_CRH, RTC_CRL, RTC_PRLH, RTC_PRLL, RTC_DIVH, RTC_DIVL, RTC_CNTH, RTC_CNTL, RTC_ALRH, RTC_ALRL, BKP_RTCCR, register map)
- [26. I2C interface](#26-i2c-interface) (PDF pages 342-360)
  - 26.1. Introduction
  - 26.2. I2C main features
  - 26.3. I2C functional description
  - 26.4. I2C interrupts
  - 26.5. I2C registers (I2C_CR1, I2C_CR2, I2C_OAR1, I2C_DR, I2C_SR1, I2C_SR2, I2C_CCR, I2C_TRISE, register map)
- [27. Universal synchronous asynchronous receiver transmitter (USART)](#27-universal-synchronous-asynchronous-receiver-transmitter-usart) (PDF pages 361-385)
  - [27.1. Introduction](#271-introduction)
  - [27.2. USART main features](#272-usart-main-features)
  - [27.3. USART functional description](#273-usart-functional-description)
    - [27.3.1. USART characteristics](#2731-usart-characteristics)
    - [27.3.2. Transmitter](#2732-transmitter)
    - [27.3.3. Receiver](#2733-receiver)
    - [27.3.4. Fractional baud rate generation](#2734-fractional-baud-rate-generation)
    - [27.3.5. USART receiver tolerance](#2735-usart-receiver-tolerance)
    - [27.3.6. USART automatic baud rate detection](#2736-usart-automatic-baud-rate-detection)
    - [27.3.7. Multiprocessor communication](#2737-multiprocessor-communication)
    - [27.3.8. USART synchronous mode](#2738-usart-synchronous-mode)
    - [27.3.9. Single-wire half-duplex communication](#2739-single-wire-half-duplex-communication)
    - [27.3.10. Continuous communication using DMA](#27310-continuous-communication-using-dma)
    - [27.3.11. Hardware flow control](#27311-hardware-flow-control)
  - [27.4. USART interrupt requests](#274-usart-interrupt-requests)
  - [27.5. USART registers](#275-usart-registers)
    - [27.5.1. Status register (USART_SR)](#2751-status-register-usart_sr)
    - [27.5.2. Data register (USART_DR)](#2752-data-register-usart_dr)
    - [27.5.3. Baud rate register (USART_BRR)](#2753-baud-rate-register-usart_brr)
    - [27.5.4. Control register 1 (USART_CR1)](#2754-control-register-1-usart_cr1)
    - [27.5.5. Control register 2 (USART_CR2)](#2755-control-register-2-usart_cr2)
    - [27.5.6. Control register 3 (USART_CR3)](#2756-control-register-3-usart_cr3)
    - [27.5.7. USART register map](#2757-usart-register-map)
- [28. Serial peripheral interface (SPI)](#28-serial-peripheral-interface-spi) (PDF pages 386-403)
  - [28.1. Introduction](#281-introduction)
  - [28.2. SPI main features](#282-spi-main-features)
  - [28.3. SPI functional description](#283-spi-functional-description)
    - [28.3.1. Overview](#2831-overview)
    - [28.3.2. Single master and single slave communication](#2832-single-master-and-single-slave-communication)
    - [28.3.3. Multi-slave communication](#2833-multi-slave-communication)
    - [28.3.4. Multi-master communication](#2834-multi-master-communication)
    - [28.3.5. Slave select (NSS) pin management](#2835-slave-select-nss-pin-management)
    - [28.3.6. Communication formats](#2836-communication-formats)
    - [28.3.7. SPI configuration](#2837-spi-configuration)
    - [28.3.8. SPI enable procedure](#2838-spi-enable-procedure)
    - [28.3.9. Data transmit and receive procedures](#2839-data-transmit-and-receive-procedures)
    - [28.3.10. Status flags](#28310-status-flags)
    - [28.3.11. Error flags](#28311-error-flags)
    - [28.3.12. SPI interrupts](#28312-spi-interrupts)
  - [28.4. SPI registers](#284-spi-registers)
    - [28.4.1. SPI control register 1 (SPI_CR1)](#2841-spi-control-register-1-spi_cr1)
    - [28.4.2. SPI control register 2 (SPI_CR2)](#2842-spi-control-register-2-spi_cr2)
    - [28.4.3. SPI status register (SPI_SR)](#2843-spi-status-register-spi_sr)
    - [28.4.4. SPI data register (SPI_DR)](#2844-spi-data-register-spi_dr)
    - [28.4.5. SPI register map](#2845-spi-register-map)
- [29. Debug support](#29-debug-support) (PDF pages 404-411)
  - 29.1. Overview
  - 29.2. Pin assignment and debug port pins
  - 29.3. ID code and locking mechanism
  - 29.4. SWD debug port
  - 29.5. Core debug
  - 29.6. BPU break point unit
  - 29.7. DWT data watchpoint
  - 29.8. MCU debug module (DBGMCU)
  - 29.9. DBG registers (DBG_IDCODE, DBGMCU_CR, DBG_APB_FZ1, DBG_APB_FZ2, register map)
- [30. Version history](#30-version-history) (PDF page 412)

## 1. List of abbreviations used in register descriptions

PDF page 18. Translated in full.

| Abbreviation | Description |
| --- | --- |
| read/write (rw) | Software can read and write this bit |
| read-only (r) | Software can only read this bit |
| write-only (w) | Software can only write this bit; reading it returns the reset value |
| read/clear write0 (rc_w0) | Software can read this bit and clear it by writing 0; writing 1 has no effect |
| read/clear write1 (rc_w1) | Software can read this bit and clear it by writing 1; writing 0 has no effect |
| read/clear write (rc_w) | Software can read and clear this bit by writing the register; the value written to the bit does not matter |
| read/clear by read (rc_r) | Software can read this bit. Reading it clears it to 0 automatically; writing it does not change the bit |
| read/set by read (rs_r) | Software can read this bit. Reading it clears it to 0 automatically; writing it does not change the bit |
| read/set (rs) | Software can read this bit and set it to 1; writing 0 has no effect |
| toggle (t) | Software can toggle this bit by writing 1; writing 0 has no effect |
| Reserved (Res) | Reserved bit, must be kept at the reset value |

> Note (converter): the description of rs_r is printed identical to rc_r ("clears it to 0"); for a read/set bit
> "sets it to 1" would be expected.

## 2. System architecture block diagram

PDF page 19. Summary (converter).

Figure 2-1 (a vector drawing, not reproduced) shows the whole chip: the Cortex-M0+ CPU (fmax = 48 MHz) with NVIC,
SWD (SWCLK, SWDIO) and IOPORT, the DMA and the bus matrix with flash memory and SRAM; RCC with HSI (RC 24 MHz), LSI
(RC 32 kHz), HSI_10M (10 MHz), HSE (crystal 4-48 MHz), LSE (32 kHz crystal) and PLL; the voltage regulator and supply
supervision (POR/BOR, PVD); GPIO ports A (PA[15:0]), B (PB[8:0]) and F (PF[4:0]); and on AHB/APB the CRC, EXTI, ADC
(10 external inputs, temperature sensor), COMP1/2, LED, TIM1, TIM3, TIM14, TIM16/17, LPTIM, RTC, IWDG, WWDG, PWR,
SYSCFG, DBGMCU, USART1, USART2, SPI1, SPI2 and I2C1. Power domains: VCCA (analog), VCC and VCCIO.

> Note (converter): the HSE range is printed 4-48 MHz here but 4-32 MHz in [8.1.1](#811-high-speed-external-clock-hse).

## 3. Memory and bus architecture

### 3.1. System architecture

The system consists of:

- Two masters:
  - Cortex-M0+
  - General-purpose DMA
- Three slaves:
  - Internal SRAM
  - Internal flash
  - AHB with AHB-to-APB bridge

![System architecture](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-19-2.png)

*Figure 3-1. System architecture: the ARM Cortex-M0+ core (system bus, and IOPORT to GPIO ports A, B, F) and DMA
channels 1 to 3 (DMA bus) connect to the bus matrix; the bus matrix connects to the flash memory interface (flash
memory), SRAM and, over AHB, to CRC, EXTI, RCC and the AHB-to-APB bridge. The APB side carries SYSCFG, ADC, COMP1,
COMP2, TIM1, TIM3, TIM14, TIM16, TIM17, LPTIM, IWDG, WWDG, RTC, PWR, I2C, USART1, USART2, SPI1/SPI2, LED CTRL and
DBGMCU, with DMA request lines back to the DMA channels.*

- System bus

  This bus connects the system bus of the Cortex-M0+ to the bus matrix, which manages the arbitration between the CPU
  and the DMA.

- DMA bus

  This bus connects the AHB master interface of the DMA to the bus matrix, which manages the access of the CPU and the
  DMA to SRAM, flash memory and the AHB/APB peripherals.

- Bus matrix

  The bus matrix manages the arbitration between the CPU bus and the DMA bus. The arbitration uses a round-robin
  algorithm. The bus matrix consists of the masters (CPU, DMA) and the slaves (flash memory, SRAM and AHB-to-APB
  bridge).

- AHB-to-APB bridge (APB)

  The AHB-to-APB bridge provides synchronous connections between the AHB and the APB bus, for the address map of the
  peripherals connected to the bridge.

### 3.2. Memory organisation

> Note (converter): heading 3.2 has no text of its own in the PDF; the content follows under 3.3.

### 3.3. Memory organisation overview

Program memory, data memory, registers and I/O ports are organised in one linear 4-Gbyte address space. Addresses are
little-endian (in a word the lowest byte is at the lowest address).

The whole address space is divided into 8 blocks of 512 Mbytes.

![Memory map](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-20-0.png)

*Figure 3-2. Memory map: blocks 0 to 7 of 512 Mbytes (Code at 0x0000 0000, RAM at 0x2000 0000, peripherals at
0x4000 0000, ARM Cortex M0+ internal peripherals at 0xE000 0000). Peripheral detail: APB 0x4000 0000-0x4000 A7FF, APB
0x4001 0000-0x4001 5BFF, AHB 0x4002 0000-0x4002 63FF, IOPORT 0x5000 0000-0x5001 1FFF. Code detail: main
flash/system flash/RAM alias 0x0000 0000-0x0000 FFFF, main flash 0x0800 0000-0x0800 FFFF, system memory from
0x1FFF 0000, UID from 0x1FFF 0E00, option bytes from 0x1FFF 0E80, factory config. bytes from 0x1FFF 0F00, reserved
from 0x1FFF 0F80 and 0x1FFF 1000 to 0x1FFF FFFF.*

*Table 3-1. Memory addresses*

| Type | Boundary address | Size | Memory area | Description |
| --- | --- | --- | --- | --- |
| SRAM | 0x2000 2000-0x3FFF FFFF | 512MBytes | Reserved | |
| SRAM | 0x2000 0000-0x2000 1FFF | 8KBytes | SRAM | Depending on the hardware, SRAM is at most 8kBytes |
| Code | 0x1FFF 1000-0x1FFF FFFF | 4KBytes | Reserved | |
| Code | 0x1FFF 0F80-0x1FFF 0FFF | 128Bytes | Reserved | |
| Code | 0x1FFF 0F00-0x1FFF 0F7F | 128Bytes | Factory config | Holds HSI trimming data and flash program/erase timing parameters |
| Code | 0x1FFF 0E80-0x1FFF 0EFF | 128Bytes | Option bytes | Option bytes |
| Code | 0x1FFF 0E00-0x1FFF 0E7F | 128Bytes | UID | Unique ID |
| Code | 0x1FFF 0000-0x1FFF 0DFF | 3.5KBytes | System memory | Holds the boot loader |
| Code | 0x0801 0000-0x1FFF FFFF | 384MBytes | Reserved | |
| Code | 0x0800 0000-0x0800 FFFF | 64KBytes | Main flash memory | |
| Code | 0x0001 0000-0x07FF FFFF | 8MBytes | Reserved | |
| Code | 0x0000 0000-0x0000 FFFF | 64KBytes | Selected by the boot configuration:<br>1) Main flash memory<br>2) System memory<br>3) SRAM | |

Note:

Apart from 0x1FFF 0E00-0x1FFF 0E7F, the areas marked reserved above cannot be written, read as 0, and produce a
response error.

> Note (converter): the HLK-LD2410S firmware reads its UID from 0x1FFF 0E00 (see [4.3](#43-unique-device-id-uid)).

*Table 3-2. Peripheral register addresses*

| Bus | Boundary address | Size | Peripheral |
| --- | --- | --- | --- |
| | 0xE000 0000-0xE00F FFFF | 1Mbytes | M0+ |
| IOPORT | 0x5000 1800-0x5FFF FFFF | 256MBytes | Reserved (1) |
| IOPORT | 0x5000 1400-0x5000 17FF | 1KBytes | GPIOF |
| IOPORT | 0x5000 1000-0x5000 13FF | 1KBytes | Reserved |
| IOPORT | 0x5000 0C00-0x5000 0FFF | 1Kbytes | Reserved |
| IOPORT | 0x5000 0800-0x5000 0BFF | 1Kbytes | Reserved |
| IOPORT | 0x5000 0400-0x5000 07FF | 1Kbytes | GPIOB |
| IOPORT | 0x5000 0000-0x5000 03FF | 1Kbytes | GPIOA |
| AHB | 0x4002 3400-0x4FFF FFFF | | Reserved |
| AHB | 0x4002 300C-0x4002 33FF | 1Kbytes (both rows) | Reserved |
| AHB | 0x4002 3000-0x4002 3008 | | CRC |
| AHB | 0x4002 2400-0x4002 2FFF | | Reserved |
| AHB | 0x4002 2124-0x4002 23FF | 1KBytes (both rows) | Reserved |
| AHB | 0x4002 2000-0x4002 2120 | | Flash |
| AHB | 0x4002 1C00-0x4002 1FFF | 3KBytes | Reserved |
| AHB | 0x4002 1888-0x4002 1BFF | 1Kbytes (both rows) | Reserved |
| AHB | 0x4002 1800-0x4002 1884 | | EXTI (2) |
| AHB | 0x4002 1400-0x4002 17FF | 1Kbytes | Reserved |
| AHB | 0x4002 1064-0x4002 13FF | 1KBytes (both rows) | Reserved |
| AHB | 0x4002 1000-0x4002 1060 | | RCC (2) |
| AHB | 0x4002 0C00-0x4002 0FFF | 1KBytes | Reserved |
| AHB | 0x4002 0040-0x4002 03FF | 1KBytes (both rows) | Reserved |
| AHB | 0x4002 0000-0x4002 003C | | DMA |
| APB | 0x4001 5C00-0x4001 FFFF | 32KBytes | Reserved |
| APB | 0x4001 5880-0x4001 5BFF | 1KBytes (both rows) | Reserved |
| APB | 0x4001 5800-0x4001 587F | | DBG |
| APB | 0x4001 4C00-0x4001 57FF | 3KBytes | Reserved |
| APB | 0x4001 4850-0x4001 4BFF | 1KBytes (both rows) | Reserved |
| APB | 0x4001 4800-0x4001 484C | | TIM17 |
| APB | 0x4001 4450-0x4001 47FF | 1KBytes (both rows) | Reserved |
| APB | 0x4001 4400-0x4001 404C | | TIM16 |
| APB | 0x4001 3C00-0x4001 43FF | 2KBytes | Reserved |
| APB | 0x4001 381C-0x4001 3BFF | 1KBytes (both rows) | Reserved |
| APB | 0x4001 3800-0x4001 3018 | | USART1 |
| APB | 0x4001 3400-0x4001 37FF | 1Kbytes | Reserved |
| APB | 0x4001 3010-0x4001 33FF | 1Kbytes | Reserved |
| APB | 0x4001 3000-0x4001 300C | | SPI1 |
| APB | 0x4001 2C50-0x4001 2FFF | 1Kbytes (both rows) | Reserved |
| APB | 0x4001 2C00-0x4001 2C4C | | TIM1 |
| APB | 0x4001 2800-0x4001 2BFF | 1Kbytes | Reserved |
| APB | 0x4001 270C-0x4001 27FF | 1Kbytes (both rows) | Reserved |
| APB | 0x4001 2400-0x4001 2708 | | ADC |
| APB | 0x4001 0400-0x4001 23FF | 8Kbytes | Reserved |
| APB | 0x4001 0220-0x4001 03FF | 1KBytes (three rows) | Reserved |
| APB | 0x4001 0200-0x4001 021F | | COMP1 and COMP2 |
| APB | 0x4001 0000-0x4001 01FF | | SYSCFG |
| APB | 0x4000 B400-0x4000 FFFF | 19KBytes | Reserved |
| APB | 0x4000 B000-0x4000 B3FF | 1KBytes | Reserved |
| APB | 0x4000 8400-0x4000 AFFF | 11KBytes | Reserved |
| APB | 0x4000 8000-0x4000 83FF | 1KBytes | Reserved |
| APB | 0x4000 7C28-0x4000 7FFF | 1KBytes (both rows) | Reserved |
| APB | 0x4000 7C00-0x4000 7C24 | | LPTIM |
| APB | 0x4000 7400-0x4000 7BFF | 2KBytes | Reserved |
| APB | 0x4000 7018-0x4000 73FF | 1KBytes (both rows) | Reserved |
| APB | 0x4000 7000-0x4000 7014 | | PWR (3) |
| APB | 0x4000 5800-0x4000 6FFF | 6KBytes | Reserved |
| APB | 0x4000 5434-0x4000 57FF | 1KBytes (both rows) | Reserved |
| APB | 0x4000 5400-0x4000 5430 | | I2C |
| APB | 0x4000 4800-0x4000 53FF | 3KBytes | Reserved |
| APB | 0x4000 441C-0x4000 47FF | 1KBytes (both rows) | Reserved |
| APB | 0x4000 4400-0x4000 4418 | | USART2 |
| APB | 0x4000 3C00-0x4000 43FF | 1KBytes | Reserved |
| APB | 0x4000 3810-0x4000 3BFF | 1KBytes (both rows) | Reserved |
| APB | 0x4000 3800-0x4000 380C | | SPI2 |
| APB | 0x4000 3400-0x4000 37FF | 1KBytes | Reserved |
| APB | 0x4000 3014-0x4000 33FF | 1KBytes (both rows) | Reserved |
| APB | 0x4000 3000-0x4000 0010 | | IWDG |
| APB | 0x4000 2C0C-0x4000 2FFF | 1KBytes (both rows) | Reserved |
| APB | 0x4000 2C00-0x4000 2C08 | | WWDG |
| APB | 0x4000 2830-0x4000 2BFF | 1KBytes (both rows) | Reserved |
| APB | 0x4000 2800-0x4000 282C | | RTC (3) |
| APB | 0x4000 2420-0x4000 27FF | 1KBytes (both rows) | Reserved |
| APB | 0x4000 2400-0x4000 241C | | LED |
| APB | 0x4000 2054-0x4000 23FF | 1KBytes (both rows) | Reserved |
| APB | 0x4000 2000-0x4000 0050 | | TIM14 |
| APB | 0x4000 1800-0x4000 1FFF | 2KBytes | Reserved |
| APB | 0x4000 1400-0x4000 17FF | 1KBytes | Reserved |
| APB | 0x4000 1030-0x4000 13FF | 1KBytes (both rows) | Reserved |
| APB | 0x4000 1000-0x4000 102C | | Reserved |
| APB | 0x4000 0800-0x4000 0FFF | 2KBytes | Reserved |
| APB | 0x4000 0450-0x4000 07FF | 1Kbytes (both rows) | Reserved |
| APB | 0x4000 0400-0x4000 044C | | TIM3 |
| APB | 0x4000 0000-0x4000 03FF | 1KBytes | Reserved |

Note:

1. Areas marked Reserved on AHB in the table above cannot be written, read back as 0 and produce a hard fault; areas
   marked Reserved on APB cannot be written, read back as 0 and do not produce a hard fault.
2. Not only 32-bit word access but also halfword and byte access is supported.
3. Not only 32-bit word access but also halfword access is supported.

> Note (converter): in the PDF the size cell is merged over the peripheral row and the reserved row above it ("both
> rows"); for SPI1 the merged cell starts on the previous page with the two 1Kbytes rows above it, so its size is not
> printed. Several end addresses are printed lower than their start address: TIM16 "0x4001 4400-0x4001 404C" (448C
> meant? [uncertain]), USART1 "0x4001 3800-0x4001 3018" (0x4001 3818 meant), IWDG "0x4000 3000-0x4000 0010"
> (0x4000 3010 meant), TIM14 "0x4000 2000-0x4000 0050" (0x4000 2050 meant). They are kept as printed. Note (1) is
> printed after "Reserved" of 0x5000 1800 although it describes AHB and APB reserved areas.

### 3.4. Embedded SRAM

Up to 8 KB of SRAM is integrated on chip. SRAM can be accessed by bytes, half-words (16 bit) or words (32 bit).
Software reads or writes outside the defined range produce a hard fault.

### 3.5. Flash memory

The flash memory consists of two physical areas:

- Main flash area, 64KBytes, which holds the application program and user data.
- Information area, 4Kbytes, which contains:
  - Factory config. bytes: 128Bytes, holding trimming data (including the HSI trimming data), the power-up read check
    code and so on.
  - UID: 128Bytes, holding the UID of the chip.
  - Option bytes: 128Bytes, holding the configuration values for the chip hardware and memory protection.
  - System memory: 3.5KBytes, holding the boot loader.

The flash interface implements instruction fetch and data access based on the AHB protocol; through its registers it
also implements the basic flash program/erase operations.

### 3.6. Boot modes

With the BOOT0 pin and the boot configuration bit nBOOT1 (stored in the option bytes), one of three boot modes can be
selected, as shown in the table below:

*Table 3-3. Boot configuration*

| nBOOT1 bit | BOOT0 pin | Mode |
| --- | --- | --- |
| X | 0 | Main flash selected as boot area |
| 1 | 1 | System memory selected as boot area |
| 0 | 1 | SRAM selected as boot area |

The boot mode configuration is latched on the 4th SYSCLK after a system reset. The user selects the boot mode
according to the table above.

After this startup delay, the CPU fetches the top-of-stack value from address 0x0000 0000, then starts executing
instructions from address 0x0000 0004 of the boot memory. Depending on the selected boot mode, main flash, system memory
or SRAM is accessed as follows:

- Boot from main flash: main flash is aliased at 0x0000 0000 of the boot memory space, but can still be accessed at its
  own address (0x0800 0000). That is, the flash can be accessed from address 0x0000 0000 or from 0x0800 0000.
- Boot from system memory: system memory is aliased at 0x0000 0000 of the boot memory space, but can still be accessed
  at its own address 0x1FFF 0000.
- Boot from SRAM: SRAM is aliased at 0x0000 0000 of the boot memory space, but can still be accessed at address
  0x2000 0000.

#### 3.6.1. Physical remap

Once the boot mode is selected, application software can change which memory is accessible in the code space. This is
selected with the MEM_MODE bits of the SYSCFG_CFGR1 register (see the SYSCFG chapter).

#### 3.6.2. Embedded boot loader

The boot loader is programmed during chip production and is stored in system memory. It is used to reprogram the flash
memory through the following serial interface:

- USART, on PA14/PA15 or PA9/PA10 or PA2/PA3

> Note (converter): the bootloader of the HLK-LD2410S firmware (IAP at 0x0800 0000, application at 0x0800 2C00) is a
> user program in main flash, not this factory boot loader in system memory.

## 4. Embedded flash

### 4.1. Main flash features

- Main flash block: up to 64kBytes (16k x 32bit)
- Information block: 4kBytes (1k x 32bit)
- Page size: 128Bytes
- Sector size: 4kBytes

The main features of the flash control interface are:

- Flash program and erase
- Read protection
- Write protection

### 4.2. Flash functional description

#### 4.2.1. Flash organisation

The flash memory consists of 32-bit wide memory cells and can be used for program and data storage. The page size is
128Bytes, the sector size 4KBytes.

Functionally the flash is divided into main flash and information flash; the former is at most 64Kbytes, the latter is
4KBytes.

Page erase can be applied to main flash.

If no write protection is set, mass erase can be applied to main flash; otherwise it cannot.

*Table 4-1. Flash organisation and boundary addresses*

| Block | Sector | Page | Base address | Size |
| --- | --- | --- | --- | --- |
| Main flash | Sector 0 | Page 0-31 | 0x0800 0000-0x0800 0FFF | 4Kbytes |
| Main flash | Sector 1 | Page 32-63 | 0x0800 1000-0x0800 1FFF | 4Kbytes |
| Main flash | Sector 2 | Page 64-95 | 0x0800 2000-0x0800 2FFF | 4Kbytes |
| Main flash | … | … | … | … |
| Main flash | Sector 14 | Page 448-479 | 0x0800 E000-0x0800 EFFF | 4Kbytes |
| Main flash | Sector 15 | Page 480-511 | 0x0800 F000-0x0800 FFFF | 4Kbytes |
| System flash | Sector 16 | Page 0-27 | 0x1FFF 0000-0x1FFF 0DFF | 3.5Kbytes |
| UID | Sector 16 | Page 28 | 0x1FFF 0E00-0x1FFF 0E7F | 128bytes |
| Option bytes | Sector 16 | Page 29 | 0x1FFF 0E80-0x1FFF 0EFF | 128bytes |
| Factory config | Sector 16 | Page 30 | 0x1FFF 0F00-0x1FFF 0F7F | 128bytes |
| Reserved | Sector 16 | Page 31 | 0x1FFF 0F80-0x1FFF 0FFF | 128bytes |

> Note (converter): "Sector 16" is printed once in a cell merged over the five information-block rows. For the
> HLK-LD2410S: the application at 0x0800 2C00 starts at page 88 (0x2C00 / 128) inside sector 2.

#### 4.2.2. Flash read and access latency

The flash can be addressed directly as a general memory space. Its content is read with a dedicated read timing.

Instruction fetch and data access both go over the AHB bus. Reads are controlled by the Latency bit of the FLASH_ACR
register, which adds one wait state or none to flash reads: 0 adds no wait state to flash reads; 1 adds 1 wait state.
This is designed to match a fast system clock with the relatively slow flash read speed.

#### 4.2.3. Flash program and erase

The flash can be programmed by ICP (in-circuit programming) or IAP (in-application programming).

ICP: used to update the whole flash memory content, loading the user application into the MCU over the SWD protocol or
the boot loader. ICP allows fast and efficient design iterations and removes unnecessary package handling or
socketing.

IAP: data to be programmed can be downloaded into the flash over any communication interface the chip supports. IAP
lets the user reprogram the flash while the application runs. In that case part of the application must already have
been programmed into the flash by ICP.

If a reset occurs during a flash program or erase operation, the flash content is not protected.

During a flash program or erase operation any flash read stalls the bus. Reads proceed correctly as soon as the program
or erase operation has finished. This means that code and data cannot be fetched while a program or erase operation is
in progress.

The HSI must be on for program and erase operations.

Program and erase operations are done through the following registers of the control interface:

- Acess control register (FLASH_ACR)
- KEY register (FLASH_KEYR)
- Option byte key register (FLASH_OPTKEYR)
- Flash status register (FLASH_SR)
- Flash control register (FLASH_CR)
- Flash option register (FLASH_OPTR)
- Flash special area address register (FLASH_SAR)
- Flash write protection resister (FLASH_WRPR)
- Flash TS0 register (FLASH_TS0)
- Flash TS1 register (FLASH_TS1)
- Flash TS2P register (FLASH_TS2P)
- Flash TPS3 register (FLASH_TPS3)
- Flash TS3 register (FLASH_TS3)
- Flash page erase TPE register (FLASH_PERTPE)
- Flash sector/mass erase TPE register (FLASH_SMERTPE)
- Flash program TPE register (FLASH_PRGTPE)
- Flash pre-program TPE register (FLASH_PRETPE)

> Note (converter): the list is printed in English with the typos "Acess" and "resister". "FLASH_SAR" here (and in
> 4.4.2) is the register described as FLASH_SDKR in [4.8.7](#487-flash-sdk-address-register-flash_sdkr).

##### 4.2.3.1. Flash unlock

After reset the flash memory is protected against unwanted (for example caused by electrical disturbance) program and
erase operations. Writing the FLASH_CR register is not allowed (except the OBL_LAUNCH bit, used to reload the option
bytes). Every flash program and erase operation must enable access to the FLASH_CR register by writing an unlock
sequence to the FLASH_KEYR register.

The steps are:

- Step 1: write KEY1 = 0x4567 0123 to the FLASH_KEYR register
- Step 2: write KEY2 = 0xCDEF 89AB to the FLASH_KEYR register

Any wrong sequence locks the FLASH_CR register until the next reset. On a wrong KEY sequence a bus error is detected and
a Hard Fault interrupt is generated. Such errors include a KEY1 mismatch in the first write cycle, or a KEY1 match
followed by a KEY2 mismatch in the second write cycle.

The FLASH_CR register can be locked again by software by writing the LOCK bit of the FLASH_CR register.

In addition, the FLASH_CR register cannot be written while the BSY bit of the FLASH_SR register is set. Any attempt to
write the register (FLASH_CR) then stalls the AHB bus until the BSY1 bit is cleared.

> Note (converter): "BSY1" is printed; the BSY bit of FLASH_SR is meant.

##### 4.2.3.2. Flash program

The flash memory is programmed a whole page at a time in units of a word (32 bits) (half-word or byte operations produce
a hard fault). When the PG bit of the FLASH_CR register is set, a program operation starts when the CPU writes 32-bit
data into the flash memory address space. Any write that is not 32 bits causes a hard fault interrupt.

If the flash address to be programmed lies in an area protected by the FLASH_WRPR register, the program operation is
ignored and the WRPRTERR bit of the FLASH_CR register is set. At the end of the program operation the EOP bit of the
FLASH_CR register is set.

> Note (converter): printed as "FLASH_CR ... WRPRTERR" and "FLASH_CR ... EOP"; the flags are WRPERR and EOP of
> FLASH_SR ([4.8.4](#484-flash-status-register-flash_sr)).

The flash program steps are:

1) Check the BSY bit of the FLASH_SR register to make sure no flash operation is ongoing
2) If no flash erase or program operation is ongoing, software reads the 32 words of the page (do this if the page
   already holds data, otherwise skip this step)
3) Write KEY1 and KEY2 in turn to the FLASH_KEYR register to unlock the FLASH_CR register
4) Set the PG bit and the EOPIE bit of the FLASH_CR register
5) Write the 1st to 31st words to the target address (only 32-bit writes are accepted)
6) Set PGSTRT of the FLASH_CR register
7) Write the 32nd word
8) Wait until the BSY bit of the FLASH_SR register is cleared
9) Check the EOP flag of the FLASH_SR register (set when the program operation succeeded), then clear it in software
10) If there are no more program operations, software clears the PG bit

When step 7) has been executed successfully, the program operation starts automatically and hardware sets the BSY bit.

> Note (converter): programming is always a full page of 32 words (128 bytes); a partial update must read the page
> first (step 2) and write all 32 words back.

Flash erase

The flash memory can be erased by page, or by sector erase and mass erase (sector erase and mass erase have no effect on
the information memory).

##### 4.2.3.3. Page erase

A page protected by WRP is not erased, and the WRPERR bit is set. For a page erase do the following steps:

1) Check the BSY bit of the FLASH_SR register to make sure no flash operation is ongoing
2) Write KEY1 and KEY2 in turn to the FLASH_KEYR register to unlock the FLASH_CR register
3) Set the PER bit and the EOPIE bit of the FLASH_CR register
4) Write any data (must be 32-bit data) to the page
5) Wait until the BSY bit is cleared
6) Check that the EOP flag is set
7) Clear the EOP flag

##### 4.2.3.4. Mass erase

Mass erase erases the whole main flash; it has no effect on the information area. In addition, when WRP is enabled, mass
erase is ineffective, no mass erase is performed and the WEPERR bit is set.

> Note (converter): "WEPERR" is printed; WRPERR is meant.

Mass erase steps:

1) Check the BSY bit to make sure no flash operation is ongoing
2) Write KEY1, KEY2 in turn to the FLASH_KEYR register to unlock the FLASH_CR register
3) Set the MER bit and the EOPIE bit of the FLASH_CR register
4) Write any data (32-bit data) to any main flash address
5) Wait until the BSY bit is cleared
6) Check that the EOP flag is set
7) Clear the EOP flag

##### 4.2.3.5. Sector erase

Sector erase erases 4Kbytes of main flash; it has no effect on the information area. In addition, a sector protected by
WRP is not erased, and the WRPERR bit is set.

Sector erase steps:

1) Check the BSY bit to make sure no flash operation is ongoing
2) Write KEY1, KEY2 in turn to the FLASH_KEYR register to unlock the FLASH_CR register
3) Set the SER bit and the EOPIE bit of the FLASH_CR register
4) Write any data to the sector
5) Wait until the BSY bit is cleared
6) Check that the EOP flag is set
7) Clear the EOP flag

##### 4.2.3.6. Program and erase timing configuration

Flash program and erase times must be controlled precisely, otherwise the operation fails. Before programming or erasing
the flash, configure the flash program/erase timing registers correctly for the HSI output frequency, as described for
FLASH_TS0, FLASH_TS1, FLASH_TS2P, FLASH_TPS3, FLASH_TS3, FLASH_PERTPE, FLASH_SMERTPE, FLASH_PRGTPE and FLASH_PRETPE.

### 4.3. Unique device ID (UID)

Typical uses of the unique device ID:

- As a serial number
- As a key or cryptographic primitive when programming the internal flash, to increase code security
- To activate a secure boot process, and so on

The unique device ID gives a reference number that is unique for every device.

Users can never change these bits. The unique ID can be read as single bytes, half-words or words, and then combined
with a custom algorithm.

Base address: 0x1FFF 0E00

*UID bits (no table number in the PDF)*

| Offset | Description | Bits 7:0 |
| --- | --- | --- |
| 0 | Lot Numer | Lot Number ASCII code |
| 1 | Lot Numer | Lot Number ASCII code |
| 2 | Lot Numer | Lot Number ASCII code |
| 3 | Lot Numer | Lot Number ASCII code |
| 4 | Wafer Number | Wafer Number |
| 5 | Lot Numer | Lot Number ASCII code |
| 6 | Lot Numer | Lot Number ASCII code |
| 7 | Lot Numer | Lot Number ASCII code |
| 8 | Internal code | Internal code |
| 9 | Y coordinate, low part | Y coordinate, low part |
| 10 | X coordinate, low part | X coordinate, low part |
| 11 | X,Y coordinates, high part | Bits 7:4: Y coordinate, high part; bits 3:0: X coordinate, high part |
| 12 | Fixed code | 0x78 |
| 13 | Internal code | Internal code |
| 14 | Internal code | Internal code |
| 15 | Internal code | Internal code |

> Note (converter): "Lot Numer" is printed. Only offsets 0 to 15 are described; the UID area itself is 128 bytes
> (0x1FFF 0E00-0x1FFF 0E7F).

### 4.4. Flash option bytes

#### 4.4.1. Flash option words

Part of the information area of the on-chip flash is used as option bytes, which hold the hardware configuration chosen
for the chip or by the user for the application. For example, the watchdog can be selected as hardware or software mode.

For data safety, each option byte is stored both in true form and as its complement.

*Table 4-2. Option byte format*

| Bits 31:24 | Bits 23:16 | Bits 15:8 | Bits 7:0 |
| --- | --- | --- | --- |
| Complement of option byte 1 | Complement of option byte 0 | Option byte 1 | Option byte 0 |

The content of the option bytes can be read from the memory addresses given in the option byte organisation table, and
also from the following option-byte registers:

- FLASH user option register (FLASH_OPTR)
- FLASH SDK area address register (FLASH_SDKR)
- FLASH WRP address register (FLASH_WRPR)

*Table 4-3. Option byte organisation*

| Address | Description |
| --- | --- |
| 0x1FFF 0E80 | Option byte of the FLASH user options and its complement |
| 0x1FFF 0E84 | Option byte of the FLASH SDK area address and its complement |
| 0x1FFF 0E88 | Reserved |
| 0x1FFF 0E8C | Option byte of the FLASH WRP address and its complement |
| 0x1FFF 0E90 | Reserved |
| 0x1FFF 0E94 | Reserved |
| … | Reserved |
| … | Reserved |
| … | Reserved |
| 0x1FFF 0EFC | Reserved |

**Option byte of the flash user options**

Flash memory address: 0x1FFF 0E80

Production value: 0x4155 BEAA

After a power-on reset (POR/BOR/OBL_LAUNCH) is released, the value is read from the option byte area of the flash
information memory and written to the corresponding option bits of this register.

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31 | ~nBOOT1 | R | | Complement of nBOOT1 |
| 30 | ~NRST_MODE | R | | Complement of NRST_MODE |
| 29 | ~WWDG_SW | R | | Complement of WWDG_SW |
| 28 | ~IWDG_SW | R | | Complement of IWDG_SW |
| 27:25 | ~BOR_LEV[2:0] | R | | Complement of BOR_LEV |
| 24 | ~BOR_EN | R | | Complement of BOR_EN |
| 23:16 | ~RDP | R | | Complement of RDP |
| 15 | nBOOT1 | R | | Selects the boot mode of the chip together with the BOOT pin |
| 14 | NRST_MODE | R | | 0: reset input only<br>1: GPIO function |
| 13 | WWDG_SW | R | | 0: hardware watchdog<br>1: software watchdog |
| 12 | IWDG_SW | R | | 0: hardware watchdog<br>1: software watchdog |
| 11:9 | BOR_LEV[2:0] | R | | 000: BOR rising threshold 1.8V, falling threshold 1.7V<br>001: BOR rising threshold 2.0V, falling threshold 1.9V<br>010: BOR rising threshold 2.2V, falling threshold 2.1V<br>011: BOR rising threshold 2.4V, falling threshold 2.3V<br>100: BOR rising threshold 2.6V, falling threshold 2.5V<br>101: BOR rising threshold 2.8V, falling threshold 2.7V<br>110: BOR rising threshold 3.0V, falling threshold 2.9V<br>111: BOR rising threshold 3.2V, falling threshold 3.1V |
| 8 | BOR_EN | R | | BOR enable<br>0: BOR disabled<br>1: BOR enabled, BOR_LEV takes effect |
| 7:0 | RDP | R | | 0xAA: level 0, read protection off<br>Not 0xAA: level 1, read protection on |

> Note (converter): the production value 0x4155 BEAA decodes as RDP = 0xAA (level 0), BOR_EN = 1, BOR_LEV = 111,
> IWDG_SW = 1, WWDG_SW = 1, NRST_MODE = 0 (reset input only), nBOOT1 = 1, with the complement in the upper half.

**Option byte of the flash SDK area address**

Flash memory address: 0x1FFF 0E84

Production value: 0xFF00 00FF

After a power-on reset (POR/BOR/OBL_LAUNCH) is released, the value is read from the option byte area of the flash
information memory and written to the corresponding option bits of this register.

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:16 | Reserved | | | |
| 28:24 | Complemented SDK_END[4:0] | R | | Complement of SDK_END |
| 23:21 | Reserved | | | |
| 20:16 | Complemented SDK_STRT[4:0] | R | | Complement of SDK_STRT |
| 15:13 | Reserved | | | |
| 12:8 | SDK_END[4:0] | R | | End address of the SDK area, each step is 2Kbytes |
| 7:5 | Reserved | | | |
| 4:0 | SDK_STRT[4:0] | R | | Start address of the SDK area, each step is 2Kbytes |

> Note (converter): the first row "31:16 Reserved" overlaps the complement fields and is printed as such (the bit grid
> shows bits 31:29 reserved). The production value 0xFF00 00FF decodes as SDK_STRT = 0x1F, SDK_END = 0x00 (with
> the reserved bits 7:5 and 31:29 read as 1); with SDK_STRT > SDK_END the SDK protection is off
> ([4.6.1](#461-flash-software-development-kit-sdk-area-protection)).

**Option byte of the flash WRP address**

Flash memory address: 0x1FFF 0E8C

Production value: 0x0000 FFFF

After a power-on reset (POR/BOR/OBL_LAUNCH) is released, the value is read from the option byte area of the flash
information memory and written to the corresponding option bits of this register.

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:16 | Complemented WRP | R | | Complement of WRP |
| 15:0 | WRP | R | | 0: sector[y] protected<br>1: sector[y] not protected<br>y=0~15 |

#### 4.4.2. Writing the flash option bytes

After reset, the option-byte bits of the FLASH_CR register are write-protected. Before any option byte operation the
OPTLOCK bit in the FLASH_CR register must be cleared.

The following steps unlock the register:

1) Unlock the write protection of the FLASH_CR register with the unlock sequence
2) Write OPTKEY1 = 0x0819 2A3B to the FLASH_OPTKEYR register
3) Write OPTKEY2 = 0x4C5D 6E7F to the FLASH_OPTKEYR register

Any wrong sequence locks the FLASH_CR register until the next reset. On a wrong KEY sequence a bus error is detected and
a Hard Fault interrupt is generated.

The user options (the option bytes in the information flash) can be protected against unwanted erase or program by
software writing the OPTLOCK bit of the FLASH_CR register.

If software sets the Lock bit, the OPTLOCK bit is set automatically too.

Modifying the user option bytes

Programming the option bytes differs from programming main flash. To modify the option bytes, do the following steps:

1) Clear the OPTLOCK bit with the steps described above
2) Check the BSY bit to make sure no flash operation is ongoing
3) Write the desired values (1 to 3 words) to the option byte registers FLASH_OPTR/FLASH_SAR/FLASH_WRPR
4) Set the OPTSTRT bit
5) Write any 32-bit data to main flash address 0x4002 2080 (this triggers the actual program operation)
6) Wait until the BSY bit is cleared
7) Wait until EOP goes high, clear it in software

> Note (converter): step 5 says "main flash 0x4002 2080" as printed; 0x4002 2080 is in the flash register block
> (0x4002 2000-0x4002 2120), not in main flash.

On any change of the option bytes, hardware first erases the whole page of the option bytes, then writes the values of
the FLASH_OPTR, FLASH_SAR or FLASH_WRPR registers into the option bytes. Hardware also calculates the complements
automatically and writes them into the corresponding area of the option bytes.

Reloading the option bytes

After the BSY bit is cleared, all new option bytes have been written into the flash information memory, but are not
applied to the system yet. Reading the option byte registers still returns the values of the option bytes loaded last.
The new values take effect only after they have been loaded.

The option bytes are loaded in two cases:

- When the OBL_LAUNCH bit in the FLASH_CR register is set
- After a power-on reset (POR, BOR)

"Loading the option bytes" means: the option bytes in the information memory are read, and the data read are stored in
the internal option registers (FLASH_OPTR, FLASH_SAR and FLASH_WRPR). These internal registers configure the system and
can be read by software. Setting the OBL_LAUNCH bit generates a reset, so that the option bytes are loaded under a system
reset.

Each option bit has its complement at the same double-word address (the next half-word). During option byte loading the
option bits and their complements are verified, which makes sure the loading was correct.

- If true value and complement match, the option bytes are copied into the option registers.
- If true value and complement do not match, the OPTVERR status bit of the FLASH_SR register is set. The mismatched
  values are written into the option registers as:
  - For the user options:
    - BOR_LEV written as 000 (lowest threshold)
    - BOR_EN bit written as 0 (BOR disabled)
    - NRST_MODE bit written as 0 (reset input only)
    - RDP bits written as 0xff (that is level 1)
    - All other mismatched values written as 1
  - For the SDK area option, SDKR_STRT[4:0] = 0x00, SDKR_END[4:0] = 0x1F, that is the whole flash is set as SDK
  - For the WRP option, a mismatched value takes the default value "no protection"

After a system reset the content of the option bytes is copied into the following option registers (readable and
writable by software):

- FLASH_OPTR
- FLASH_SDKR
- FLASH_WRPR

These registers are also used to modify the option bytes. If the user does not modify them, they reflect the state of
the system options.

### 4.5. Flash configuration bytes

Part of the information area of the on-chip flash (1 page in total) is used as the factory config. bytes.

Page 0 holds information for software to read (true values only, no complements):

- HSI frequency selection control values and the corresponding trimming values
- Program/erase timing parameter values for the different HSI frequencies

*Table 4-4. Factory config. byte organization*

| Page | Word | Address | Contents |
| --- | --- | --- | --- |
| 0 | 0 | 0x1FFF 0F00 | HSI 4MHz frequency selection control and the corresponding trimming value |
| 0 | 1 | 0x1FFF 0F04 | HSI 8MHz frequency selection control and the corresponding trimming value |
| 0 | 2 | 0x1FFF 0F08 | HSI 16MHz frequency selection control and the corresponding trimming value |
| 0 | 3 | 0x1FFF 0F0C | HSI 22.12MHz frequency selection control and the corresponding trimming value |
| 0 | 4 | 0x1FFF 0F10 | HSI 24MHz frequency selection control and the corresponding trimming value |
| 0 | 5 | 0x1FFF 0F14 | TS_CAL1, temperature sensor calibration value at 30℃ |
| 0 | 6 | 0x1FFF 0F18 | TS_CAL2, temperature sensor calibration value at 85℃ |
| 0 | 7 | 0x1FFF 0F1C | Configuration values of FLASH_TS0, FLASH_TS1 for HSI 4MHz |
| 0 | 8 | 0x1FFF 0F20 | Configuration values of FLASH_TS2P, FLASH_TPS3 for HSI 4MHz |
| 0 | 9 | 0x1FFF 0F24 | Configuration value of FLASH_PERTPE for HSI 4MHz |
| 0 | 10 | 0x1FFF 0F28 | Configuration value of FLASH_SMERTPE for HSI 4MHz |
| 0 | 11 | 0x1FFF 0F2C | Configuration values of FLASH_PRGTPE, FLASH_PRETPE for HSI 4MHz |
| 0 | 12 | 0x1FFF 0F30 | Configuration values of FLASH_TS0, FLASH_TS1 for HSI 8MHz |
| 0 | 13 | 0x1FFF 0F34 | Configuration values of FLASH_TS2P, FLASH_TPS3 for HSI 8MHz |
| 0 | 14 | 0x1FFF 0F38 | Configuration value of FLASH_PERTPE for HSI 8MHz |
| 0 | 15 | 0x1FFF 0F3C | Configuration value of FLASH_SMERTPE for HSI 8MHz |
| 0 | 16 | 0x1FFF 0F40 | Configuration values of FLASH_PRGTPE, FLASH_PRETPE for HSI 8MHz |
| 0 | 17 | 0x1FFF 0F44 | Configuration values of FLASH_TS0, FLASH_TS1 for HSI 16MHz |
| 0 | 18 | 0x1FFF 0F48 | Configuration values of FLASH_TS2P, FLASH_TPS3 for HSI 16MHz |
| 0 | 19 | 0x1FFF 0F4C | Configuration value of FLASH_PERTPE for HSI 16MHz |
| 0 | 20 | 0x1FFF 0F50 | Configuration value of FLASH_SMERTPE for HSI 16MHz |
| 0 | 21 | 0x1FFF 0F54 | Configuration values of FLASH_PRGTPE, FLASH_PRETPE for HSI 16MHz |
| 0 | 22 | 0x1FFF 0F58 | Configuration values of FLASH_TS0, FLASH_TS1 for HSI 22.12MHz |
| 0 | 23 | 0x1FFF 0F5C | Configuration values of FLASH_TS2P, FLASH_TPS3 for HSI 22.12MHz |
| 0 | 24 | 0x1FFF 0F60 | Configuration value of FLASH_PERTPE for HSI 22.12MHz |
| 0 | 25 | 0x1FFF 0F64 | Configuration value of FLASH_SMERTPE for HSI 22.12MHz |
| 0 | 26 | 0x1FFF 0F68 | Configuration values of FLASH_PRGTPE, FLASH_PRETPE for HSI 22.12MHz |
| 0 | 27 | 0x1FFF 0F6C | Configuration values of FLASH_TS0, FLASH_TS1 for HSI 24MHz |
| 0 | 28 | 0x1FFF 0F70 | Configuration values of FLASH_TS2P, FLASH_TPS3 for HSI 24MHz |
| 0 | 29 | 0x1FFF 0F74 | Configuration value of FLASH_PERTPE for HSI 24MHz |
| 0 | 30 | 0x1FFF 0F78 | Configuration value of FLASH_SMERTPE for HSI 24MHz |
| 0 | 31 | 0x1FFF 0F7C | Configuration values of FLASH_PRGTPE, FLASH_PRETPE for HSI 24MHz |
| 1 | 0 | 0x1FFF 0F80-0x1FFF 0FFF | RESERVED |

> Note (converter): the table says FLASH_TS0/FLASH_TS1 for the first word of each group, but
> [4.5.3](#453-hsi_4m8m16m2212m24m_eppara0) shows that word also holds TS3[7:0].

#### 4.5.1. HSI_TRIMMING_FOR_USER

Address: 0x1FFF 0F00~0x1FFF 0F10

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:16 | Res | | | |
| 15:13 | HSI_FS[2:0] | R | | |
| 12:0 | HSI_TRIM[12:0] | R | | |

Software must read the data from this address and write it into HSI_FS[2:0] and HSI_TRIM[12:0] of the RCC_ICSCR
register to change the HSI frequency.

> Note (converter): this and the following words of 4.5 are printed only as bit grids with no bit table; they are
> rendered here as bit tables.

#### 4.5.2. Temperature sensor calibration values

Address: 0x1FFF 0F14 (30℃), 0x1FFF 0F18 (85℃)

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:12 | Res | | | |
| 11:0 | TSCAL[11:0] | | | |

Software must read the data from this address.

#### 4.5.3. HSI_4M/8M/16M/22.12M/24M_EPPARA0

Address: 0x1FFF 0F1C (4MHz), 0x1FFF 0F30 (8MHz), 0x1FFF 0F44 (16MHz), 0x1FFF 0F58 (22.12MHz), 0x1FFF 0F6C (24MHz)

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:25 | Res | | | |
| 24:16 | TS1[8:0] | R | | |
| 15:8 | TS3[7:0] | R | | |
| 7:0 | TS0[7:0] | R | | |

Software must read the data from the address for the HSI clock frequency to be used and write it into the FLASH_TS0,
FLASH_TS1 and FLASH_TS3 registers, to configure the program/erase times needed for that HSI frequency.

#### 4.5.4. HSI_4M/8M/16M/22.12M/24M_EPPARA1

Address: 0x1FFF 0F20 (4MHz), 0x1FFF 0F34 (8MHz), 0x1FFF 0F48 (16MHz), 0x1FFF 0F5C (22.12MHz), 0x1FFF 0F70 (24MHz)

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:27 | Res | | | |
| 26:16 | TPS3[10:0] | R | | |
| 15:8 | Res | | | |
| 7:0 | TS2P[7:0] | R | | |

Software must read the data from the address for the HSI clock frequency to be used and write it into the FLASH_TS2P
and FLASH_TPS3 registers, to configure the program/erase times needed for that HSI frequency.

#### 4.5.5. HSI_4M/8M/16M/22.12M/24M_EPPARA2

Address: 0x1FFF 0F24 (4MHz), 0x1FFF 0F38 (8MHz), 0x1FFF 0F4C (16MHz), 0x1FFF 0F60 (22.12MHz), 0x1FFF 0F74 (24MHz)

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:17 | Res | | | |
| 16 | PERTPE[16] | R | | |
| 15:0 | PERTPE[15:0] | R | | |

Software must read the data from the address for the HSI clock frequency to be used and write it into the FLASH_PERTPE
register, to configure the program/erase times needed for that HSI frequency.

#### 4.5.6. HSI_4M/8M/16M/22.12M/24M_EPPARA3

Address: 0x1FFF 0F28 (4MHz), 0x1FFF 0F3C (8MHz), 0x1FFF 0F50 (16MHz), 0x1FFF 0F64 (22.12MHz), 0x1FFF 0F78 (24MHz)

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:17 | Res | | | |
| 16 | SMERTPE[16] | R | | |
| 15:0 | SMERTPE[15:0] | R | | |

Software must read the data from the address for the HSI clock frequency to be used and write it into the
FLASH_SMERTPE register, to configure the program/erase times needed for that HSI frequency.

#### 4.5.7. HSI_4M/8M/16M/22.12M/24M_EPPARA4

Address: 0x1FFF 0F2C (4MHz), 0x1FFF 0F40 (8MHz), 0x1FFF 0F54 (16MHz), 0x1FFF 0F68 (22.12MHz), 0x1FFF 0F7C (24MHz)

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:30 | Res | | | |
| 29:16 | PRETPE[13:0] | R | | |
| 15:0 | PRGTPE[15:0] | R | | |

Software must read the data from the address for the HSI clock frequency to be used and write it into the FLASH_PRGTPE
and FLASH_PRETPE registers, to configure the program/erase times needed for that HSI frequency.

### 4.6. Flash protection

Protection of the flash main memory consists of the following mechanisms:

- SDK (software design kit) protection, which protects access to a specific program area, with a granularity of
  2Kbytes.
- Read protection (RDP), which prevents access from outside.
- Write protection (WRP) control, which prevents unwanted writes (caused by a corrupted program counter PC). The
  write protection granularity is 4Kbytes.
- Option byte write protection, with a dedicated unlock scheme.

#### 4.6.1. Flash software development kit (SDK) area protection

The area protected by the FLASH_SDKR register follows the access rights described in table 15.

> Note (converter): "table 15" is printed; the access rights are in [Table 4-6](#462-flash-read-protection).

The protected area is defined by SDKR_STRT[4:0] and SDKR_END[4:0] of the FLASH_SDKR register; each step is 2Kbytes.

Start address

FLASH memory base address + SDK_STRT[4:0] x 0x800 (included)

End address

FLASH memory base address + (SDK_END[4:0]+1) x 0x800 (excluded)

When SDK_STRT[4:0] is greater than SDK_END[4:0], SDK protection is inactive; when SDK_STRT[4:0] is less than or equal to
SDK_END[4:0], SDK protection is active.

While protection is active, when the FLASH_SDKR register is unprotected (writing SDK_STRT[4:0] greater than
SDK_END[4:0]), hardware first triggers a mass erase (the program protected in the SDK area was written before; the mass
erase is what protects the SDK area program), and then updates the SDK option value in the flash option bytes (the value
now written makes SDK protection inactive).

The content of the FLASH_SDKR register is not updated then; only on a power-on reset (POR/BOR/PDR) or an OBL reset is
the register loaded from the SDK option in the flash option bytes.

#### 4.6.2. Flash read protection

Read protection is activated by setting the RDP option byte and loading the new RDP option byte with a system reset
(POR/BOR or OPL reset). RDP protects the flah main memory, the option bytes and SRAM.

> Note (converter): "OPL reset" (OBL reset meant) and "flah" are printed.

If read protection is set while SWD debugging is still connected, a power-on reset is needed instead of a system reset.

The flash memory is protected when the RDP option byte and its complement are present as a correct pair in the option
bytes.

*Table 4-5. Flash read protection status*

| RDP byte value | RDP complemented byte value | Read protection level |
| --- | --- | --- |
| 0xAA | 0x55 | Level 0 |
| Any value except the combination (0xAA and 0x55) | | Level 1 |

Level 0: no protection

Read, program and erase of main flash are possible, and any operation on the option bytes is possible too.

Level 1: read protection

When RDP and its complement in the option bytes hold any combination other than (0xAA, 0x55), level 1 read protection
is active. Level 1 is the default protection level.

- User mode: a program executed in user mode (booted from main flash) can perform all operations on main flash and the
  option bytes.
- Debug, boot from SRAM and boot from system memory (boot loader): in debug mode, or when booted from SRAM or system
  memory (boot loader), main flash cannot be accessed. In these modes a read or write access to main flash produces a
  bus error and a hard fault interrupt.
- When at level 1 (any value other than 0xAA), changing to level 0 (writing 0xAA) makes hardware mass-erase the main
  flash.

*Table 4-6. Access status versus protection level and execution mode*

| Area | RDP level | SDK area protection | Boot from main flash (CPU), user code from non-SDK area: read / write / erase | Boot from main flash (CPU), user code from SDK area: read / write / erase | Debug / execution from RAM / from system memory: read / write / erase | DMA: read / write / erase |
| --- | --- | --- | --- | --- | --- | --- |
| Non SDK area | 0 | Disabled | Yes / Yes / Yes | N/A / N/A / N/A | Yes / Yes / Yes | Yes / No / No |
| Non SDK area | 0 | Enabled | Yes / Yes / Yes | Yes / Yes / Yes | Yes / Yes / Yes | Yes / No / No |
| SDK area | 0 | Disabled | N/A / N/A / N/A | N/A / N/A / N/A | N/A / N/A / N/A | N/A / N/A / N/A |
| SDK area | 0 | Enabled | No / No / No | Yes / Yes / Yes | No / No / No | No / No / No |
| Non SDK area | 1 | Disabled | Yes / Yes / Yes | N/A / N/A / N/A | No / No / No | No / No / No |
| Non SDK area | 1 | Enabled | Yes / Yes / Yes | Yes / Yes / Yes | No / No / No | No / No / No |
| SDK area | 1 | Disabled | N/A / N/A / N/A | N/A / N/A / N/A | N/A / N/A / N/A | N/A / N/A / N/A |
| SDK area | 1 | Enabled | No / No / No | Yes / Yes / Yes | No / No / No | No / No / No |
| System memory | x | Disable | Yes / No / No | N/A / N/A / N/A | Yes / No / No | No / No / No |
| System memory | x | Enable | Yes / No / No | Yes / No / No | Yes / No / No | No / No / No |
| Option byte area | x | Disable | Yes / Yes / Yes | N/A / N/A / N/A | Yes / Yes / Yes | No / No / No |
| Option byte area | x | Enable | Yes / Yes / Yes | Yes / Yes / Yes | Yes / Yes / Yes | No / No / No |
| Factory bytes | x | Disable | Yes / No / No | N/A / N/A / N/A | Yes / No / No | No / No / No |
| Factory bytes | x | Enable | Yes / No / No | Yes / No / No | Yes / No / No | No / No / No |
| UID | x | Disable | Yes / No / No | N/A / N/A / N/A | Yes / No / No | No / No / No |
| UID | x | Enable | Yes / No / No | Yes / No / No | Yes / No / No | No / No / No |

Note:

1. A mass erase command issued from any area erases the SDK area.
2. Any change from level 1 to level 0 triggers a hardware mass erase of main flash.
3. N/A means: when the SDK area is disabled, there is no SDK area, so the table has no case of a program read from the
   SDK area, nor of a program read from another area accessing the SDK area.
4. Executing a program from SRAM or system memory covers two cases: one is booting there through the boot setting, the
   other is booting from another memory and jumping to SRAM or system memory.

> Note (converter): the "SDK area / enabled" rows are shaded orange in the PDF. The SDK-protection column reads 不使能
> ("disabled") / 使能 ("enabled") for the flash areas and "Disable"/"Enable" for the information areas, as printed.

#### 4.6.3. Flash write protection

The flash can be write-protected against unwanted writes. Each bit of the WRP register controls a write-protected (WRP)
area of 4Kbytes, that is one sector. See the WRP register description.

When a WRP area is active, erase and program are not allowed. Accordingly, even if only one area is write-protected,
mass erase does not work.

In addition, an attempt to erase or program a write-protected area sets the write protection error flag (WRPERR) of the
FLASH_SR register.

Note: write protection applies to main flash only.

#### 4.6.4. Option byte write protection

By default the option bytes are readable and write-protected. To get erase or program access to the option bytes, the
correct sequence must be written to the OPTKEYR register.

### 4.7. Flash interrupts

*Table 4-7. Flash interrupt requests*

| Interrupt event | Event flag | Event flag / interrupt clear method | Enable control bit |
| --- | --- | --- | --- |
| End of operation | EOP | Write EOP=1 | EOPIE |
| Write protection | WRPERR | Write WRPERR=1 | ERRIE |

Note: the following events have no separate interrupt flag, but generate a hard fault:

- Wrong sequence when unlocking the FLASH_CR register of the flash memory
- Wrong sequence when unlocking writes to the flash option bytes
- Flash program operation without 32-bit data alignment
- Flash erase (page erase, sector erase and mass erase) operation without 32-bit data alignment
- Write to an option byte register without 32-bit data alignment

> Note (converter): the third column heading is printed as 时间标志/中断清除方法 ("time flag / interrupt clear method");
> 事件 ("event") is meant.

### 4.8. Flash registers

> Note (converter): the flash register block starts at 0x4002 2000 ([Table 3-2](#33-memory-organisation-overview)).

#### 4.8.1. FLASH access control register (FLASH_ACR)

Address offset: 0x00, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:1 | Reserved | | | |
| 0 | LATENCY | RW | 0 | Wait states for flash reads:<br>0: no wait state for flash reads (system clock 24MHz or lower)<br>1: 1 wait state for flash reads, that is each flash read takes two system clock cycles (system clock 48MHz) |

#### 4.8.2. FLASH key register (FLASH_KEYR)

Address offset: 0x08, reset value: 0x0000 0000

All register bits are write-only; reads return 0.

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:0 | KEY[31:0] | W | 0x0000 | The following values must be written in succession to unlock the FLASH_CR register and enable flash program/erase operations<br>KEY1: 0x4567 0123<br>KEY2: 0xCDEF 89AB |

#### 4.8.3. FLASH option key register (FLASH_OPTKEYR)

Address offset: 0x0C, reset value: 0x0000 0000

All register bits are write-only; reads return 0.

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:0 | OPTKEY[31:0] | W | 0x0000 0000 | The following values must be written in succession to unlock the flash option registers and enable option byte program/erase operations<br>KEY1: 0x0819 2A3B<br>KEY2: 0x4C5D 6E7F |

#### 4.8.4. FLASH status register (FLASH_SR)

Address offset: 0x10, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:17 | Reserved | | | |
| 16 | BSY | R | 0 | Busy flag<br>Indicates that a flash operation is in progress. Set by hardware at the start of a flash operation, cleared by hardware when the operation finishes or an error occurs. |
| 15 | OPTVERR | RC_W1 | 0 | Option and trimming bits loading validity error<br>Set by hardware when option and trimming bits do not match their complements. The mismatched option bytes loaded are forced to safe values.<br>Cleared by software writing 1. |
| 14:5 | reserved | | | |
| 4 | WRPERR | RC_W1 | 0 | Write protection error<br>Set by hardware when the address to be programmed/erased lies in a write-protected flash area (WRP).<br>Cleared by writing 1. |
| 3:1 | Reserved | | | |
| 0 | EOP | RC_W1 | 0 | Set by hardware when a flash program/erase operation completed successfully. Set only if the EOPIE bit of the FLASH_CR register is enabled.<br>Cleared by writing 1. |

#### 4.8.5. FLASH control register (FLASH_CR)

Address offset: 0x14, reset value: 0xC000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31 | Lock | RS | | FLASH_CR lock bit.<br>Software can only set this bit. When set, the FLASH_CR register is locked. When the correct unlock sequence is given, hardware clears this bit and the FLASH_CR register is unlocked.<br>[Software should set this bit after the program/erase operation is complete]<br>When an unsuccessful unlock sequence is given, the bit stays set until the next system reset. |
| 30 | OPTLOCK | RS | | Option byte lock bit.<br>Software can only set this bit. When set, the option-byte bits of the FLASH_CR register are locked. When the correct unlock sequence is given, hardware clears this bit and the FLASH_CR register is unlocked.<br>[Software should set this bit after the program/erase operation is complete]<br>When an unsuccessful unlock sequence is given, the bit stays set until the next system reset. |
| 29:28 | Reserved | | | |
| 27 | OBL_LAUNCH | RC_W1 | | Force option byte reload.<br>When set, this bit forces the system to reload the option bytes. Cleared by hardware only when the option byte loading has completed. It cannot be written if the OPTLOCK bit is set.<br>0: option byte reload complete<br>1: option byte reload requested; the system generates a reset and reloads the option bytes. |
| 25 | ERRIE | RW | | Error interrupt enable. When the WRPERR bit of the FLASH_SR register is set and this bit is enabled, an interrupt request is generated.<br>0: no interrupt generated<br>1: interrupt generated |
| 24 | EOPIE | RW | | End of operation interrupt enable<br>When the EOP bit of the FLASH_SR register is set, this bit enables the interrupt.<br>0: EOP interrupt off<br>1: EOP interrupt on |
| 23:18 | Reserved | RW | | |
| 19 | PGSTRT | RW | | Start bit of a flash main memory program operation.<br>This bit starts the flash main memory program operation. Set by software, cleared by hardware after the BSY bit of the FLASH_SR register is cleared. |
| 18 | Reserved | | | |
| 17 | OPTSTRT | RW | | Start bit of a flash option byte modification<br>This bit starts the modification of the option bytes. Set by software, cleared by hardware after the BSY bit of the FLASH_SR register is cleared.<br>Note: when the flash option bytes are modified, hardware automatically erases the whole 128-byte page, then programs it, including the automatic writing of the complements. |
| 16:12 | Reserved | | | |
| 11 | SER | RW | | 4kByte sector erase<br>0: flash sector erase not selected<br>1: flash sector erase selected<br>Notes:<br>1) Sector erase has no effect on the flash information memory.<br>2) Sector erase has no effect on areas set as WRP. |
| 10:3 | Reserved | | | |
| 2 | MER | RW | | Mass erase<br>0: flash mass erase not selected<br>1: flash mass erase selected<br>Note:<br>Mass erase has no effect on the flash information memory. When WRP is set, mass erase has no effect |
| 1 | PER | RW | | Page erase<br>0: flash page erase not selected<br>1: flash page erase selected |
| 0 | PG | RW | | Program<br>0: flash program not selected<br>1: flash program selected |

> Note (converter): bit 26 is missing from the bit table (the bit grid shows it reserved), and the row "23:18 Reserved
> RW" overlaps bits 19 and 18, both as printed. The register map in [4.8.19](#4819-flash-register-map) shows reset
> value 0 for LOCK and OPTLOCK, against the reset value 0xC000 0000 printed here.

#### 4.8.6. FLASH option register (FLASH_OPTR)

Address offset: 0x20, reset value: 0x0000 xxxx. After a power-on reset (POR/BOR/OBL_LAUNCH) is released, the value is
read from the option byte area of the flash information memory and written to the corresponding option bits of this
register.

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:16 | Reserved | | | |
| 15 | nBOOT1 | RW | | Selects the boot mode of the chip together with the BOOT pin |
| 14 | NRST_MODE | RW | | 0: reset input only<br>1: GPIO: GPIO function |
| 13 | WWDG_SW | RW | | 0: hardware watchdog<br>1: software watchdog |
| 12 | IWDG_SW | RW | | 0: hardware watchdog<br>1: software watchdog |
| 11:9 | BOR_LEV[2:0] | RW | | 000: BOR rising threshold 1.8V, falling threshold 1.7V<br>001: BOR rising threshold 2.0V, falling threshold 1.9V<br>010: BOR rising threshold 2.2V, falling threshold 2.1V<br>011: BOR rising threshold 2.4V, falling threshold 2.3V<br>100: BOR rising threshold 2.6V, falling threshold 2.5V<br>101: BOR rising threshold 2.8V, falling threshold 2.7V<br>110: BOR rising threshold 3.0V, falling threshold 2.9V<br>111: BOR rising threshold 3.2V, falling threshold 3.1V |
| 8 | BOR_EN | RW | | BOR enable<br>0: BOR disabled<br>1: BOR enabled, BOR_LEV takes effect |
| 7:0 | RDP | RW | | 0xAA: level 0, read protection inactive<br>Not 0xAA: level 1, read protection active |

#### 4.8.7. FLASH SDK address register (FLASH_SDKR)

Address offset: 0x24, reset value: 32'b0000 0000 0000 0000 000X XXXX 000X XXXX. After a power-on reset
(POR/BOR/OBL_LAUNCH) is released, the value is read from the option byte area of the flash information memory and
written to the corresponding option bits of this register.

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:13 | Reserved | | | |
| 12:8 | SDK_END[4:0] | RW | | SDK area end addres, each step is 2Kbytes |
| 7:5 | Reserved | | | |
| 4:0 | SDK_STRT[4:0] | RW | | SDK area start address, each step is 2Kbytes |

> Note (converter): the bit grid and the register map name the fields SA_END[4:0] and SA_STRT[4:0]; the text uses
> SDK_END/SDK_STRT and SDKR_END/SDKR_STRT. "addres" is printed.

#### 4.8.8. FLASH WRP address register (FLASH_WRPR)

Address offset: 0x2C, reset value: 0x0000 XXXX

After a power-on reset (POR/BOR/OBL_LAUNCH) is released, the value is read from the option byte area of the flash
information memory and written to the corresponding option bits of this register.

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:16 | Reserved | | | |
| 15 | WRP | RW | 1 | 0: sector 15 write-protected, program and erase not allowed<br>1: sector 15 not write-protected |
| 14 | WRP | RW | 1 | 0: sector 14 write-protected, program and erase not allowed<br>1: sector 14 not write-protected |
| 13 | WRP | RW | 1 | 0: sector 13 write-protected, program and erase not allowed<br>1: sector 13 not write-protected |
| 12 | WRP | RW | 1 | 0: sector 12 write-protected, program and erase not allowed<br>1: sector 12 not write-protected |
| 11 | WRP | RW | 1 | 0: sector 11 write-protected, program and erase not allowed<br>1: sector 11 not write-protected |
| 10 | WRP | RW | 1 | 0: sector 10 write-protected, program and erase not allowed<br>1: sector 10 not write-protected |
| 9 | WRP | RW | 1 | 0: sector 9 write-protected, program and erase not allowed<br>1: sector 9 not write-protected |
| 8 | WRP | RW | 1 | 0: sector 8 write-protected, program and erase not allowed<br>1: sector 8 write-protected |
| 7 | WRP | RW | 1 | 0: sector 7 write-protected, program and erase not allowed<br>1: sector 7 not write-protected |
| 6 | WRP | RW | 1 | 0: sector 6 write-protected, program and erase not allowed<br>1: sector 6 not write-protected |
| 5 | WRP | RW | 1 | 0: sector 5 write-protected, program and erase not allowed<br>1: sector 5 not write-protected |
| 4 | WRP | RW | 1 | 0: sector 4 write-protected, program and erase not allowed<br>1: sector 4 not write-protected |
| 3 | WRP | RW | 1 | 0: sector 3 write-protected, program and erase not allowed<br>1: sector 3 not write-protected |
| 2 | WRP | RW | 1 | 0: sector 2 write-protected, program and erase not allowed<br>1: sector 2 not write-protected |
| 1 | WRP | RW | 1 | 0: sector 1 write-protected, program and erase not allowed<br>1: sector 1 not write-protected |
| 0 | WRP | RW | 1 | 0: sector 0 write-protected, program and erase not allowed<br>1: sector 0 not write-protected |

> Note (converter): for sector 8 the value 1 is printed as "有写保护" ("write-protected"); "no write protection" is
> meant, as for all other sectors.

#### 4.8.9. FLASH sleep time configuration register (FLASH_STCR)

Address offset: 0x90, reset value: 0x0000 6400

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:8 | Reserved | | | |
| 15:8 | SLEEP_TIME | RW | 0x64 | Flash sleep time count (counter on the HSI_10M clock)<br>When the system clock is LSI or LSE, this register can be used to get a more optimised run-mode power consumption (recommended only when LSI or LSE is the system clock).<br>When this function is enabled, the time the flash sleeps in each half system clock low period is:<br>tHSI_10M * SLEEP_TIME<br>Note:<br>tHSI_10M is the period of HSI_10M;<br>to ensure correct flash operation, the recommended maximum setting of this register is 0x28. |
| 7:1 | Reserved | | | |
| 0 | SLEEP_EN | RW | 0 | Flash sleep mode enable<br>1: enable flash sleep<br>0: disable flash sleep |

> Note (converter): "31:8 Reserved" overlaps SLEEP_TIME (bits 15:8), as printed; bits 31:16 are reserved.

#### 4.8.10. FLASH TS0 register (FLASH_TS0)

Address offset: 0x100, reset value: 0x0000 xxxx

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:8 | Reserved | | | |
| 7:0 | TS0 | RW | 0x XXXX | Software reads the data stored at the corresponding address of the information area and writes it into this register, to configure the program/erase time needed for the HSI frequency.<br>Stored at the following flash addresses:<br>24MHz calibration value address: 0x1FFF 0F6C<br>22.12MHz calibration value address: 0x1FFF 0F58<br>16MHz calibration value address: 0x1FFF 0F44<br>8MHz calibration value address: 0x1FFF 0F30<br>4MHz calibration value address: 0x1FFF 0F1C |

#### 4.8.11. FLASH TS1 register (FLASH_TS1)

Address offset: 0x104, reset value: 0x0000 xxxx

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:9 | Reserved | | | |
| 8:0 | TS1 | RW | 0x XXXX | Software reads the data stored at the corresponding address of the information area and writes it into this register, to configure the program/erase time needed for the HSI frequency.<br>Stored at the following flash addresses:<br>24MHz calibration value address: 0x1FFF 0F6C<br>22.12MHz calibration value address: 0x1FFF 0F58<br>16MHz calibration value address: 0x1FFF 0F44<br>8MHz calibration value address: 0x1FFF 0F30<br>4MHz calibration value address: 0x1FFF 0F1C |

#### 4.8.12. FLASH TS2P register (FLASH_TS2P)

Address offset: 0x108, reset value: 0x0000 xxxx

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:8 | Reserved | | | |
| 7:0 | TS2P | RW | 0x XXXX | Software reads the data stored at the corresponding address of the information area and writes it into this register, to configure the program/erase time needed for the HSI frequency.<br>Stored at the following flash addresses:<br>24MHz calibration value address: 0x1FFF 0F70<br>22.12MHz calibration value address: 0x1FFF 0F5C<br>16MHz calibration value address: 0x1FFF 0F48<br>8MHz calibration value address: 0x1FFF 0F34<br>4MHz calibration value address: 0x1FFF 0F20 |

#### 4.8.13. FLASH TPS3 register (FLASH_TPS3)

Address offset: 0x10C, reset value: 0x0000 xxxx

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:11 | Reserved | | | |
| 10:0 | TPS3 | RW | 0x XXXX | Software reads the data stored at the corresponding address of the information area and writes it into this register, to configure the program/erase time needed for the HSI frequency.<br>Stored at the following flash addresses:<br>24MHz calibration value address: 0x1FFF 0F70<br>22.12MHz calibration value address: 0x1FFF 0F5C<br>16MHz calibration value address: 0x1FFF 0F48<br>8MHz calibration value address: 0x1FFF 0F34<br>4MHz calibration value address: 0x1FFF 0F20 |

#### 4.8.14. FLASH TS3 register (FLASH_TS3)

Address offset: 0x110, reset value: 0x0000 xxxx

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:8 | Reserved | | | |
| 7:0 | TS3 | RW | 0x XXXX | Software reads the data stored at the corresponding address of the information area and writes it into this register, to configure the program/erase time needed for the HSI frequency.<br>Stored at the following flash addresses:<br>24MHz calibration value address: 0x1FFF 0F6C<br>22.12MHz calibration value address: 0x1FFF 0F58<br>16MHz calibration value address: 0x1FFF 0F44<br>8MHz calibration value address: 0x1FFF 0F30<br>4MHz calibration value address: 0x1FFF 0F1C |

#### 4.8.15. FLASH page erase TPE register (FLASH_PERTPE)

Address offset: 0x114, reset value: 0x0001 xxxx

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:17 | Reserved | | | |
| 16:0 | PERTPE | RW | 0x XXXX | Software reads the data stored at the corresponding address of the information area and writes it into this register, to configure the program/erase time needed for the HSI frequency.<br>Stored at the following flash addresses:<br>24MHz calibration value address: 0x1FFF 0F74<br>22.12MHz calibration value address: 0x1FFF 0F60<br>16MHz calibration value address: 0x1FFF 0F4C<br>8MHz calibration value address: 0x1FFF 0F38<br>4MHz calibration value address: 0x1FFF 0F24 |

> Note (converter): the heading is printed as "FLASH 页擦写（PAGE ERASE）TPE register" ("FLASH page erase/write (PAGE
> ERASE) TPE register").

#### 4.8.16. FLASH sector/mass erase TPE register (FLASH_SMERTPE)

Address offset: 0x118, reset value: 0x0001 xxxx

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:17 | Reserved | | | |
| 16:0 | SMERTPE | RW | 0x XXXX | Software reads the data stored at the corresponding address of the information area and writes it into this register, to configure the program/erase time needed for the HSI frequency.<br>Stored at the following flash addresses:<br>24MHz calibration value address: 0x1FFF 0F78<br>22.12MHz calibration value address: 0x1FFF 0F64<br>16MHz calibration value address: 0x1FFF 0F50<br>8MHz calibration value address: 0x1FFF 0F3C<br>4MHz calibration value address: 0x1FFF 0F28 |

#### 4.8.17. FLASH program TPE register (FLASH_PRGTPE)

Address offset: 0x11C, reset value: 0x0000 xxxx

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:16 | Reserved | | | |
| 15:0 | PRGTPE | RW | 0x XXXX | Software reads the data stored at the corresponding address of the information area and writes it into this register, to configure the program/erase time needed for the HSI frequency.<br>Stored at the following flash addresses:<br>24MHz calibration value address: 0x1FFF 0F7C<br>22.12MHz calibration value address: 0x1FFF 0F68<br>16MHz calibration value address: 0x1FFF 0F54<br>8MHz calibration value address: 0x1FFF 0F40<br>4MHz calibration value address: 0x1FFF 0F2C |

#### 4.8.18. FLASH pre-program TPE register (FLASH_PRETPE)

Address offset: 0x120, reset value: 0x0000 xxxx

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:14 | Reserved | | | |
| 13:0 | PRETPE | RW | 0x12C0 | Software reads the data stored at the corresponding address of the information area and writes it into this register, to configure the program/erase time needed for the HSI frequency.<br>Stored at the following flash addresses:<br>24MHz calibration value address: 0x1FFF 0F7C<br>22.12MHz calibration value address: 0x1FFF 0F68<br>16MHz calibration value address: 0x1FFF 0F54<br>8MHz calibration value address: 0x1FFF 0F40<br>4MHz calibration value address: 0x1FFF 0F2C |

> Note (converter): the field reset value is printed as 0x12C0 here but the register reset value as 0x0000 xxxx, and the
> register map shows X for all PRETPE bits.

#### 4.8.19. FLASH register map

The PDF prints the register map as a 32-bit grid; below, each register with its fields (bit positions) and the reset
value row of the grid.

| Offset | Register | Fields (bits) | Reset value (from the map) |
| --- | --- | --- | --- |
| 0x00 | FLASH_ACR | LATENCY (0) | bit 0 = 0 |
| 0x08 | FLASH_KEYR | KEY[31:16] (31:16), KEY[15:0] (15:0) | all 0 |
| 0x0C | FLASH_OPTKEYR | OPTKEY[31:16] (31:16), OPTKEY[15:0] (15:0) | all 0 |
| 0x10 | FLASH_SR | BSY (16), OPTVER (15), WRPER (4), EOP (0) | BSY 0, OPTVER 0, WRPER 0, EOP 0 |
| 0x14 | FLASH_CR | LOCK (31), OPTLOCK (30), OBL_LAUNC (27), ERRIE (25), EOPIE (24), PGSTRT (19), OPTSTRT (17), SER (11), MER (2), PER (1), PG (0) | LOCK 0, OPTLOCK 0, OBL_LAUNCH 0, PGSTRT 0, OPTSTRT 0, SER 0, MER 0, PER 0, PG 0 (ERRIE, EOPIE blank) |
| 0x20 | FLASH_OPTR | nBOOT1 (15), NRST_MODE (14), WWDG_SW (13), IWDG_SW (12), BOR_LEV[2:0] (11:9), BOR_EN (8), RDP[7:0] (7:0) | bits 15:0 = X |
| 0x24 | FLASH_SDKR | SA_END[4:0] (12:8), SA_STRT[4:0] (4:0) | bits 12:8 and 4:0 = X |
| 0x2C | FLASH_WRPR | WRP[15:0] (15:0) | bits 15:0 = X |
| 0x90 | FLASH_STCR | SLEEP_TIME[7:0] (15:8), SLEEP_EN (0) | SLEEP_TIME = 0110 0100, SLEEP_EN = 0 |
| 0x100 | FLASH_TS0 | TS0[7:0] (7:0) | bits 7:0 = X |
| 0x104 | FLASH_TS1 | TS1[8:0] (8:0) | bits 8:0 = X |
| 0x108 | FLASH_TS2P | TS2P[7:0] (7:0) | bits 7:0 = X |
| 0x10C | FLASH_TPS3 | FLASH_TPS3[10:0] (10:0) | bits 10:0 = X |
| 0x110 | FLASH_TS3 | TS3[7:0] (7:0) | bits 7:0 = X |
| 0x114 | FLASH_PERTPE | PERTPE (16), WRP[15:0] (15:0) | bits 16:0 = X |
| 0x118 | FLASH_SMERTPE | SMERTPE[16:0] (16:0) | bits 16:0 = X |
| 0x11C | FLASH_PRGTPE | PRGTPE[15:0] (15:0) | bits 15:0 = X |
| 0x120 | FLASH_PRETPE | PRETPE[13:0] (13:0) | bits 13:0 = X |

All other bits are reserved ("Res."). Field names are as printed in the map (truncated names such as "LA-", "OPTVER",
"WRPER", "OBL LAUNC" and "SLEEP E" are completed above where the full name is obvious).

> Note (converter): in the map FLASH_PERTPE bits 15:0 are labelled "WRP[15:0]" (copy error; PERTPE[15:0] meant), and
> FLASH_CR shows reset value 0 for LOCK and OPTLOCK although the register reset value is 0xC000 0000
> ([4.8.5](#485-flash-control-register-flash_cr)).

## 5. Power control

PDF pages 49-51. Summary (converter).

Sections: 5.1. Power supply (5.1.1. Power supply block diagram), 5.2. Voltage regulator, 5.3. Dynamic voltage
management, 5.4. Power supervision (5.4.1. Power-on reset (POR)/power-down reset (PDR)/brown-out reset (BOR), 5.4.2.
Programmable voltage detector (PVD)).

The chip is supplied by VCC, VCCA (analog) and VCCIO (IO), each 1.7 V to 5.5 V. The internal core supply VDD
(1.2 V, or 1.0 V ±10% in stop mode) comes from the main regulator (MR) in run mode, or in stop mode from the MR or the
low-power regulator (LPR), chosen by software. Range 1 (MR 1.2 V) allows 48 MHz; range 2 (LPR at 1.0 V, VOS bit) is
only for stop mode. The chapter also describes POR/PDR, the BOR thresholds and the PVD.

## 6. Low-power control

PDF pages 52-58. Summary (converter).

Sections: 6.1. Low-power modes, 6.2. Sleep mode, 6.3. Stop mode, 6.4. Reducing the system clock frequency, 6.5.
Peripheral clock gating, 6.6. Power management registers (PWR_CR1, PWR_CR2, PWR_SR and register map).

Besides run mode there are two low-power modes. Sleep mode stops the CPU clock (NVIC, SysTick and the peripherals can
keep running). Stop mode keeps SRAM and register contents, switches off PLL, HSI and HSE and stops most clocks of the
VDD domain; LSI, LSE, RTC and LPTIM can keep running, and the regulator in stop mode is MR or LPR (software choice,
LPR gives lower current but longer wake-up). Tables give entry and wake-up conditions and the state of each module per
mode.

## 7. Reset

PDF pages 59-60. Translated in full.

The chip has two kinds of reset: power reset and system reset.

### 7.1. Reset sources

#### 7.1.1. Power reset

A power reset resets all registers. It is generated in these cases:

- power-on/power-down reset (POR/PDR)
- brown-out reset (BOR)

#### 7.1.2. System reset

A system reset sets most registers to their reset values; some special registers, such as the reset flag register,
are not reset by a system reset.

A system reset is generated by these events:

- reset on the NRST pin
- window watchdog reset (WWDG)
- independent watchdog reset (IWDG)
- SYSRESETREQ software reset
- option byte reload reset (OBL)
- power reset (POR/PDR, BOR)

The reset source can be identified by checking the reset flags in the RCC_CSR register.

#### 7.1.3. NRST pin (external reset)

Depending on the loaded option byte (NRST_MODE bit), the NRST pin can be configured in one of these modes (see the
option byte description for the configuration):

- Reset input

  In this mode any valid reset signal on the NRST pin is passed to the internal logic, but resets generated inside the
  chip are not output on the NRST pin.

  In this mode the GPIO function PF2 is not available.

  The NRST pin has a glitch filter: NRST must be at least 20 us wide; shorter signals are filtered out.

- GPIO

  In this mode the pin can be used as a standard GPIO, PF2. The reset function of the pin is disabled. The chip reset
  is generated only inside the chip and cannot be passed to the pin.

![Simplified reset circuit](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-59-0.png)

*Figure 7-1. Simplified reset circuit: the NRST pin with pull-up RPU to VCC goes through a Schmitt trigger and a 20 us
filter clocked by HSI_10M; the filtered NRST is ANDed with WWDG rstn, IWDG rstn, software rstn, POR/PDR rstn, BOR rstn
and OBL rstn to give Sysrstn.*

#### 7.1.4. Watchdog reset

See the independent watchdog and the system window watchdog.

#### 7.1.5. Software reset

A software reset is generated by setting the SYSRESETREQ bit in the application interrupt and reset control register
of the ARM M0+.

#### 7.1.6. Option byte reload reset

Software generates an option byte reload reset by setting FLASH_CR.OBL_LAUNCH=1, which starts a new load of the option
bytes.

## 8. Clocks

### 8.1. Clock sources

#### 8.1.1. High-speed external clock HSE

The high-speed external clock (HSE) has two possible sources:

- an external crystal with the internal oscillator circuit, generating a 4-32 MHz clock signal;
- a high-speed clock source fed in directly from outside.

*Table 8-1. HSE/LSE clock sources*

| Clock source | Hardware configuration |
| --- | --- |
| External clock | The external source drives OSC_IN; OSC_OUT is a GPIO |
| External crystal | Crystal between OSC_IN and OSC_OUT, with load capacitors CL1 (OSC_IN to ground) and CL2 (OSC_OUT to ground) |

> Note (converter): the hardware configuration column is a vector drawing in the PDF; it is described in words above.

External crystal

The 4-32 MHz crystal gives a very accurate clock. The HSERDY flag in RCC_CR shows whether the HSE is stable. The HSE
is switched on and off with the HSEON bit.

External clock source (HSE bypass)

In this mode an external clock source is supplied directly to the chip. Software selects this mode with the HSEBYP and
HSEON bits in RCC_CR. The external clock enters the chip on PF0; PF1 is then usable as GPIO.

#### 8.1.2. Low-speed external clock LSE

The low-speed external clock (LSE) has two possible sources:

- an external crystal with the internal oscillator circuit, generating a 32.768 kHz clock signal;
- a high-speed clock source fed in directly from outside.

The LSERDY flag in the RCC_BDCR register shows whether the LSE is stable. The LSE is switched on and off with the LSEON
bit. The drive strength can be adjusted with LSEDRV[1:0], as a trade-off between robustness and short start-up time.

External clock source (LSE bypass)

In this mode an external clock source is supplied. Software selects this mode with the LSEBYP and LSEON bits in RCC_CR.
The external clock enters the chip on PA10; PA9 is then usable as GPIO.

> Note (converter): printed as such: "high-speed clock source" for the LSE (a low-speed source is meant); LSEBYP and
> LSEON are bits of [RCC_BDCR](#8618-rtc-domain-control-register-rcc_bdcr), not RCC_CR; the drive bits are named
> LSE_DRIVER in [RCC_ECSCR](#865-external-clock-source-control-register-rcc_ecscr), not LSEDRV[1:0].

#### 8.1.3. High-speed internal clock HSI

The internal high-speed clock is the most important source of the chip system clock. The HSI clock source is designed
for a centre frequency of 24 MHz.

#### 8.1.4. Low-speed internal clock LSI

The internal low-speed clock clocks the RTC, IWDG and LPTIM, and is the system clock when the chip runs at low speed.
Its centre frequency is designed to be 32.768 kHz.

#### 8.1.5. PLL

The PLL can be used to multiply the HSI or HSE frequency. The PLL must be configured before it is enabled. Once the
PLL is enabled, the configured registers cannot be changed.

### 8.2. Clock tree

![Clock tree](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-61-0.png)

*Figure 8-1. System clock structure. HSI RC 24 MHz goes through HSIDIV to HSISYS; the x2 PLL takes HSI or HSE; the
SYSCLK multiplexer selects PLL, HSISYS, HSE (OSC_IN/OSC_OUT, 4-32 MHz, with clock detector), LSI or LSE. SYSCLK goes
through the AHB prescaler (/1, 2 ... 512) to the AHB bus, core, memory and DMA (HCLK), the Cortex free-running clock
(FCLK) and the Cortex system timer, and through the APB prescaler (/1, 2, 4, 8, 16) to PCLK for the APB peripherals;
TIM_PCLK is PCLK x1 if the APB prescaler is 1, otherwise x2. LSI RC 32 kHz goes to the IWDG; the RTC clock (RTCSEL)
is LSI, LSE or HSE/32; LSC (LSI or LSE) goes to the LSCO pin; MCO (/1...128) selects LSE, LSI, PLL, SYSCLK, HSE or HSI.
LPTIM takes PCLK, LSE or LSI; COMP takes PCLK or LSC; ADC takes PCLK or HSI.*

> Note (converter): the figure shows HSE/32 as the HSE input of the RTC clock multiplexer, while RTCSEL = 11 in
> [RCC_BDCR](#8618-rtc-domain-control-register-rcc_bdcr) is printed as "HSE divided by 128".

### 8.3. Clock security system (CSS)

The clock security system can be activated by software. In that case clock detection is switched on after the HSE
start-up delay. When the HSE is switched off, clock detection is switched off.

If a clock failure is detected on the HSE, the HSE is switched off automatically, a clock failure event is sent to the
break inputs of TIM1 (advanced timer) and TIM16/TIM17 (general-purpose timers), and an interrupt (Clock Security System
Interrupt, CSSI) is generated to inform software of the failure, so that the MCU can take rescue action. The CSSI is
linked to the NMI (non-maskable interrupt) exception vector of the Cortex-M0+.

Note: once the CSS is enabled and the HSE clock fails, a CSS interrupt is generated and an NMI is generated
automatically. The NMI is executed again and again until the CSS interrupt pending bit is cleared. Therefore the NMI
handler must clear the CSS interrupt by setting the CSSC bit in the clock interrupt clear register (RCC_CICR).

If the HSE is used directly or indirectly as the system clock (indirectly means: it is the PLL input and the PLL is the
system clock), a clock failure makes the system clock switch automatically to the HSI and switches the HSE off. If the
HSE is the PLL input clock when the failure occurs, the PLL is switched off too.

### 8.4. Clock output capability

For board-level applications, BOM cost savings and debugging, the chip provides a clock output function: the MCO
signals of the table below (with a divider) are output through the alternate function of a GPIO.

*Table 8-2. Output clock selection*

| Clock source | Can be output on MCO |
| --- | --- |
| HSI | √ |
| SYSCLK | √ |
| HSE | √ |
| PLL | √ |
| LSE | √ |
| LSI | √ |

Note: when the MCO clock source is switched, and at the start when the GPIO alternate function is set to MCO, the MCO
output may glitch; this period must be avoided.

### 8.5. TIM14 internal and external clock calibration

Temperature, voltage, process and production factors make the frequency of the internal clock sources (HSI, LSI and
others) drift. Therefore the drift must be calibrated as the external operating environment of the system changes.

The basic approach is: when the external environment changes, measure the internal clock of the chip dynamically in
real time to detect the problem, then trim the internal clock calibration parameters by software, achieving dynamic
calibration.

#### 8.5.1. HSI calibration

HSI clock calibration has two parts: clock measurement and clock calibration.

Clock measurement

The principle is a relative measurement (for example the HSI/LSE ratio); the accuracy depends closely on the ratio of
the two clock sources. The larger the ratio, the better the measurement.

The internal clock period is measured by counting HSI clocks between consecutive edges of the LSE signal. Using the
high accuracy of the LSE (ppm level), the user can determine the clock frequency with the same resolution and can trim
the clock source to compensate for frequency deviations caused by production, process, temperature and voltage.

The HSI oscillator has dedicated, user-accessible calibration bits for this purpose. If the LSE is not available,
HSE/32 can be selected for the most accurate calibration possible. The HSI frequency is measured through the channel 1
input capture of TIM14.

![TIM14 capture input selection](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-62-0.png)

*Figure 8-2. Frequency measurement with TIM14 in capture mode: TI1_RMP[1:0] selects GPIO, RTCCLK, HSE/32 or MCO as the
TI1 input of TIM14.*

The input capture channel of Timer 14 can be a GPIO or a clock inside the chip. The clock is selected with
TI1_RMP[1:0] of TIM14_OR. The four choices are:

- TIM14 channel 1 connected to a GPIO
- TIM14 channel 1 connected to the RTC clock
- TIM14 channel 1 connected to the HSE/32 clock
- TIM14 channel 1 connected to MCO (microcontroller clock output)

Clock division

Once an HSI clock anomaly is detected, software is notified by an interrupt. Software trims the internal clock
calibration parameters to achieve dynamic calibration.

> Note (converter): this paragraph is headed "时钟分频" ("clock division") in the PDF; it describes clock calibration.

The LSE is connected through the MCO multiplexer to the input capture of TIM14 channel 1, mainly to measure the HSI
accurately (in this case the HSI should be the system clock source). Counting the HSI clocks between two consecutive
LSE signal edges gives a measurement of the internal clock period.

This makes full use of the high accuracy (ppm) of the LSE with an external crystal: the internal clock frequency can be
determined with the same resolution and the clock source can then be calibrated to compensate for frequency drift
caused by process, temperature and voltage.

The HSI therefore has dedicated user-accessible calibration register bits.

The principle of this mechanism is a relative measurement (for example the HSI/LSE ratio): the accuracy depends closely
on the ratio of the two clock frequencies. The higher the ratio, the better the measurement.

#### 8.5.2. LSI calibration

Like the HSI, the LSI frequency drifts with voltage, temperature, process and production. The LSI is calibrated with
the HSE or HSI, whose frequency differs greatly from it; the method is similar to that of the HSI.

For LSI calibration the LSI output is connected to the input capture of TIM14. With the HSE as system clock source,
the number of HSE clocks between two consecutive LSI edges gives a measurement of the LSI period.

The principle is again a relative frequency ratio, HSE/LSI: the calibration accuracy depends closely on it; the larger
the ratio, the better the measurement.

### 8.6. Reset/clock registers

The registers of this module can be accessed as words (32 bits), half-words (16 bits) and bytes (8 bits).

#### 8.6.1. Clock control register (RCC_CR)

Address offset: 0x00, reset value: 0x0000 0100

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:26 | Reserved | - | - | Reserved |
| 25 | PLLRDY | R | 0 | PLL clock ready flag.<br>Set by hardware to show that the PLL clock is locked.<br>0: PLL unlocked<br>1: PLL locked |
| 24 | PLLON | RW | 0 | PLL enable.<br>Set and cleared by software. Cleared by hardware when entering stop mode. Cannot be reset while the PLL clock is the system clock.<br>0: PLL OFF<br>1: PLL ON |
| 23:20 | Reserved | - | - | Reserved |
| 19 | HSE_CSSON | RS | 0 | Clock security system enable.<br>Set by software to enable the clock security system. When this bit is set, hardware performs clock detection once the HSE is ready; when a clock failure is found, hardware disables clock detection.<br>This bit can only be set; it is cleared only by a reset.<br>0: clock security system off (clock detection off)<br>1: clock security system on (clock detection on if the HSE is stable, otherwise off) |
| 18 | HSEBYP | RW | 0 | Bypass the HSE external crystal and use a clock input on the pin.<br>Set and cleared by software to bypass the external crystal and connect an external pin input clock. The external clock must be enabled with HSEON. HSEBYP can only be set while the HSE external crystal is not enabled.<br>0: HSE external crystal not bypassed<br>1: HSE external crystal bypassed, clock input on the external pin |
| 17 | HSERDY | R | 0 | HSE clock ready flag.<br>Set by hardware to show that the HSE is stable.<br>0: HSE not ready<br>1: HSE ready<br>Note: HSERDY is cleared immediately when HSEON is cleared |
| 16 | HSEON | RW | 0 | HSE clock enable.<br>Set and cleared by software. Cleared by hardware when entering stop mode. Cannot be reset if the HSE is used directly or indirectly as the system clock.<br>0: HSE off<br>1: HSE on |
| 15:14 | Reserved | - | - | Reserved |
| 13:11 | HSIDIV[2:0] | RW | 0 | HSI clock division factor.<br>Set by software to the HSI division factor that produces the HSISYS clock:<br>000: 1<br>001: 2<br>010: 4<br>011: 8<br>100: 16<br>101: 32<br>110: 64<br>111: 128 |
| 10 | HSIRDY | R | 0 | HSI clock ready flag.<br>Set by hardware to show that the HSI oscillator is stable. Valid only when HSION=1.<br>0: HSI oscillator not ready;<br>1: HSI oscillator ready;<br>HSIRDY goes low immediately when HSION is cleared. |
| 9 | Reserved | - | - | Reserved |
| 8 | HSION | RW | 1 | HSI clock enable. Set and cleared by software.<br>Cleared by hardware when entering stop mode, stopping the HSI.<br>When the HSI is used directly or indirectly as the system clock (also when leaving stop mode, or when the HSE is the system clock and fails).<br>0: HSI off<br>1: HSI on |
| 7:0 | Reserved | - | - | Reserved |

> Note (converter): the HSION description breaks off after "When the HSI is used directly or indirectly as the system
> clock (...)" as printed; it presumably means the bit is then set by hardware or cannot be cleared [uncertain].

#### 8.6.2. Internal clock source calibration register (RCC_ICSCR)

Address offset: 0x04, reset value: 0x00FF 10FF, reset by POR/BOR

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:28 | Reserved | - | - | Reserved |
| 27:26 | LSI_STARTUP | RW | 2'b00 | LSI start-up (stabilisation) time selection:<br>11: 256 LSI clock cycles<br>10: 64 LSI clock cycles<br>01: 16 LSI clock cycles<br>00: 4 LSI clock cycles |
| 25 | Reserved | | | |
| 24:16 | LSI_TRIM | RW | 0x0FF | LSI frequency calibration.<br>After power-up, hardware writes the factory value (stored at 0x1FFF 0FA4) into this register so that the LSI outputs an accurate 32.768 kHz.<br>Each increment (decrement) of the value written by software raises (lowers) the LSI output frequency by about 0.2%. |
| 15:13 | HSI_FS | RW | 3'b000 | HSI frequency selection:<br>000: 4MHz<br>001: 8MHz<br>010: 16MHz<br>011: 22.12Mhz<br>100: 24MHz<br>>=101: 4MHz<br>After power-up 4 MHz is selected by default; after the option bytes have been reloaded, hardware switches to 8 MHz. |
| 12:0 | HSI_TRIM | RW | 0x10FF | Clock frequency calibration value.<br>After power-up hardware uses the default HSI 4 MHz calibration value; for calibration the factory value (stored at 0x1FFF 0FA0) is written into this register.<br>Software reads the data stored at the corresponding address of the information area and writes it into this register to calibrate the HSI at a given output frequency.<br>Stored in flash at these addresses:<br>24MHz calibration value: 0x1FFF 0F10<br>22.12MHz calibration value: 0x1FFF 0F0C<br>16MHz calibration value: 0x1FFF 0F08<br>8MHz calibration value: 0x1FFF 0F04<br>4MHz calibration value: 0x1FFF 0F00<br>After the calibration value has been written, the register value can also be changed around it as a centre value: each increment (decrement) by 1 raises (lowers) the HSI output frequency by about 0.1%. |

> Note (converter): the bit grid shows LSI_STARTUP at bits 27:26 and LSI_TRIM[8:0] at 24:16, HSI_FS[2:0] at 15:13 and
> HSI_TRIM[12:0] at 12:0. The text gives two different addresses for the factory values (0x1FFF 0FA4 / 0x1FFF 0FA0,
> and the 0x1FFF 0F00 to 0x1FFF 0F10 list), as printed; the memory map puts the factory configuration area at
> 0x1FFF 0F00-0x1FFF 0F7F.

#### 8.6.3. Clock configuration register (RCC_CFGR)

Address offset: 0x08, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31 | Reserved | - | - | Reserved |
| 30:28 | MCOPRE[2:0] | RW | 0 | MCO (microcontroller clock output) division factor. Set by software to the MCO output division factor:<br>000: 1<br>001: 2<br>010: 4<br>011: 8<br>100: 16<br>101: 32<br>110: 64<br>111: 128<br>Set these bits before the MCO output is enabled. |
| 27 | Reserved | - | - | Reserved |
| 26:24 | MCOSEL[2:0] | RW | 0 | MCO selection<br>000: no clock, MCO output disabled<br>001: SYSCLK<br>010: reserved<br>011: HSI<br>100: HSE<br>101: PLL CLK<br>110: LSI<br>111: LSE<br>Note: the output clock may be incomplete during clock start-up or switching. |
| 23:15 | Reserved | - | - | Reserved |
| 14:12 | PPRE[2:0] | RW | 0 | Controlled by software. Sets the HCLK division factor that produces the PCLK clock:<br>0xx: 1<br>100: 2<br>101: 4<br>110: 8<br>111: 16 |
| 11:8 | HPRE[3:0] | RW | 0 | AHB clock division factor.<br>Controlled by software. Sets the SYSCLK division factor that produces the HCLK clock:<br>0xxx: 1<br>1000: 2<br>1001: 4<br>1010: 8<br>1011: 16<br>1100: 64<br>1101: 128<br>1110: 256<br>1111: 512<br>For correct operation, configure a frequency suitable for the VR supply state.<br>Note: changing the division factor step by step is recommended. |
| 7:6 | Reserved | - | - | Reserved |
| 5:3 | SWS[2:0] | R | 0 | System clock switch status.<br>Controlled by hardware; shows which clock source is the system clock:<br>000: HSISYS<br>001: HSE<br>010: PLL CLK<br>011: LSI<br>100: LSE<br>Others: Reserved |
| 2:0 | SW[2:0] | RW | 0 | System clock source selection.<br>Controlled by software and hardware to select the system clock:<br>000: HSISYS<br>001: HSE<br>010: PLL CLK<br>011: LSI<br>100: LSE<br>Others: Reserved<br>Hardware sets HSISYS when:<br>1) the system leaves stop mode<br>2) software configured 001 (HSE) and the HSE fails (HSE is the system clock source, or HSE is the PLL input and the PLL is the system clock source) |

#### 8.6.4. PLL configuration register (RCC_PLLCFGR)

Address offset: 0x0C, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:1 | Reserved | | | |
| 0 | PLLSRC | RW | 0 | PLL clock source selection:<br>0: HSI<br>1: HSE |

#### 8.6.5. External clock source control register (RCC_ECSCR)

Address offset: 0x10, reset value: 0x0001_0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:18 | Reserved | RES | - | Reserved |
| 17:16 | LSE_DRIVER | RW | 0x10 | LSE crystal drive strength selection.<br>00: LSE off;<br>01: weak drive; (default)<br>10: medium drive; (recommended)<br>11: strong drive;<br>Note: choose a suitable drive strength for the crystal characteristics, load capacitance and board parasitics. The stronger the drive, the higher the power consumption; the weaker the drive, the lower the power consumption. |
| 15:4 | Reserved | | - | |
| 3:2 | HSE_FREQ | RW | 0x0 | HSE crystal operating frequency.<br>00: HSE off<br>01: 4MHz~8MHz<br>10: 8MHz ~16MHz<br>11: 16MHz~32MHz |
| 1:0 | Reserved | | | |

> Note (converter): printed inconsistently: the register reset value 0x0001_0000 means LSE_DRIVER = 01, the bit reset
> value is printed "0x10", the register map shows "1 0" for bits 17:16, and the text calls 01 the default.
> [ANSA-1001 1.2.3](ansa-1001-py32f030-application-guide-v1.2-zh.md#123-lse_driver-level) says to set LSE_DRIVER to
> "0x11" (strongest) when the LSE is used.

#### 8.6.6. Clock interrupt enable register (RCC_CIER)

Address offset: 0x18, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:6 | Reserved | - | - | Reserved |
| 5 | PLLRDYIE | RW | 0 | PLL interrupt enable.<br>0: disabled<br>1: enabled |
| 4 | HSERDYIE | RW | 0 | HSE interrupt enable.<br>0: disabled<br>1: enabled |
| 3 | HSIRDYIE | RW | 0 | HSI interrupt enable.<br>0: disabled<br>1: enabled |
| 2 | Reserved | - | - | Reserved |
| 1 | LSERDYIE | RW | 0 | LSE interrupt enable.<br>0: disabled<br>1: enabled |
| 0 | LSIRDYIE | RW | 0 | LSI interrupt enable.<br>0: disabled<br>1: enabled |

#### 8.6.7. Clock interrupt flag register (RCC_CIFR)

Address offset: 0x1C, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:10 | Reserved | - | - | Reserved |
| 9 | LSECSSF | R | 0 | LSE clock security system (CSS) interrupt flag.<br>Set when hardware detects a failure of the LSE oscillator clock.<br>0: no LSE clock detection failure interrupt;<br>1: LSE clock detection failure interrupt generated;<br>Cleared by writing 1 to LSECSSC. |
| 8 | CSSF | R | 0 | HSE clock security system interrupt flag.<br>Set when hardware detects a failure of the HSE oscillator clock.<br>0: no HSE clock detection failure interrupt;<br>1: HSE clock detection failure interrupt generated;<br>Cleared by writing 1 to CSSC. |
| 7:6 | Reserved | - | - | Reserved |
| 5 | PLLRDYF | R | 0 | PLL ready interrupt flag<br>Set by hardware when the PLL locks and PLLRDYIE is set. Cleared by software by setting PLLRDYC.<br>0: no clock ready interrupt caused by PLL lock<br>1: clock ready interrupt caused by PLL lock |
| 4 | HSERDYF | R | 0 | HSE ready interrupt flag<br>Set by hardware when the HSE is stable and HSERDYIE is enabled. Cleared by software by setting HSERDYC.<br>0: no clock ready interrupt caused by the HSE<br>1: clock ready interrupt caused by the HSE |
| 3 | HSIRDYF | R | 0 | HIS ready interrupt flag<br>Set by hardware when the HSI is stable and HSIRDYIE is enabled. Cleared by software by setting HSIRDYC.<br>0: no clock ready interrupt caused by the HSI<br>1: clock ready interrupt caused by the HSI |
| 2 | Res | - | - | Reserved |
| 1 | LSERDYF | R | 0 | LSE ready interrupt flag<br>Set by hardware when the LSE is stable and LSERDYIE is enabled. Cleared by software by setting LSERDYC.<br>0: no clock ready interrupt caused by the LSE<br>1: clock ready interrupt caused by the LSE |
| 0 | LSIRDYF | R | 0 | LSI ready interrupt flag<br>Set by hardware when the LSI is stable and LSIRDYIE is enabled. Cleared by software by setting LSIRDYC.<br>0: no clock ready interrupt caused by the LSI<br>1: clock ready interrupt caused by the LSI |

> Note (converter): "HIS" (bit 3) is printed; HSI is meant.

#### 8.6.8. Clock interrupt clear register (RCC_CICR)

Address offset: 0x20, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:10 | Reserved | - | - | Reserved |
| 9 | LSECSSC | W | 0 | LSE clock security system (CSS) interrupt flag clear.<br>0: no effect;<br>1: clear the LSECSSF flag |
| 8 | CSSC | W | 0 | Clock security interrupt clear.<br>0: no effect.<br>1: clear the CSSF flag. |
| 7:6 | Reserved | - | - | Reserved |
| 5 | PLLRDYC | W | 0 | PLL ready flag clear.<br>0: no effect.<br>1: clear PLLRDYF. |
| 4 | HSERDYC | W | 0 | HSE ready flag clear.<br>0: no effect.<br>1: clear HSERDYF. |
| 3 | HSIRDYC | W | 0 | HSI ready flag clear.<br>0: no effect.<br>1: clear HSIRDYF. |
| 2 | Reserved | - | - | Reserved |
| 1 | LSERDYC | W | 0 | LSE ready flag clear.<br>0: no effect.<br>1: clear LSERDYF. |
| 0 | LSIRDYC | W | 0 | LSI ready flag clear.<br>0: no effect.<br>1: clear LSIRDYF. |

#### 8.6.9. I/O port reset register (RCC_IOPRSTR)

Address offset: 0x24, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:6 | Reserved | - | - | Reserved |
| 5 | GPIOFRST | RW | 0 | I/O port F reset.<br>0: no effect;<br>1: port F I/O reset |
| 4:2 | Reserved | - | - | Reserved |
| 1 | GPIOBRST | RW | 0 | I/O port B reset.<br>0: no effect;<br>1: port B I/O reset |
| 0 | GPIOARST | RW | 0 | I/O port A reset.<br>0: no effect;<br>1: port A I/O reset |

#### 8.6.10. AHB peripheral reset register (RCC_AHBRSTR)

Address offset: 0x28, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:13 | Reserved | - | - | Reserved |
| 12 | CRCRST | RW | 0 | CRC module reset.<br>0: no effect;<br>1: CRC module reset; |
| 11:9 | Reserved | - | - | Reserved |
| 8:1 | Reserved | - | - | Reserved |
| 0 | DMARST | RW | 0 | DMA reset.<br>0: no effect;<br>1: DMA module reset |

#### 8.6.11. APB peripheral reset register 1 (RCC_APBRSTR1)

Address offset: 0x2C, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31 | LPTIMRST | RW | 0 | LP Timer module reset.<br>0: no effect;<br>1: module reset; |
| 30:29 | Reserved | - | - | Reserved |
| 28 | PWRRST | RW | 0 | Power interface module reset.<br>0: no effect;<br>1: module reset; |
| 27 | DBGRST | RW | 0 | MCU Debug module reset.<br>0: no effect;<br>1: module reset; |
| 26:22 | Reserved | - | - | Reserved |
| 21 | I2CRST | RW | 0 | I2C1 module reset.<br>0: no effect;<br>1: module reset; |
| 20:18 | Reserved | - | - | Reserved |
| 17 | USART2RST | RW | 0 | USART2 module reset.<br>0: no effect;<br>1: module reset |
| 16:15 | Reserved | - | - | Reserved |
| 14 | SPI2RST | RW | 0 | SPI2 module reset.<br>0: no effect;<br>1: module reset; |
| 13:2 | Reserved | - | - | Reserved |
| 1 | TIM3RST | RW | 0 | TIM3 module reset.<br>0: no effect;<br>1: module reset |
| 0 | Reserved | | | |

> Note (converter): the register map in [8.6.20](#8620-rcc-register-map) shows a field "RST" with reset value 0 at bit
> 4 of RCC_APBRSTR1, which the bit table lists as reserved.

#### 8.6.12. APB peripheral reset register 2 (RCC_APBRSTR2)

Address offset: 0x30, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:24 | Reserved | - | - | Reserved |
| 23 | LEDRST | RW | 0 | LED module reset.<br>0: no effect;<br>1: module reset; |
| 22 | COMP2RST | RW | 0 | COMP2 module reset.<br>0: no effect;<br>1: module reset; |
| 21 | COMP1RST | RW | 0 | COMP1 module reset.<br>0: no effect;<br>1: module reset; |
| 20 | ADCRST | RW | 0 | ADC module reset.<br>0: no effect;<br>1: module reset; |
| 19 | Reserved | - | - | Reserved |
| 18 | TIM17RST | RW | 0 | TIM17 module reset.<br>0: no effect;<br>1: module reset; |
| 17 | TIM16RST | RW | 0 | TIM16 module reset.<br>0: no effect;<br>1: module reset; |
| 16 | Reserved | - | - | Reserved |
| 15 | TIM14RST | RW | 0 | TIM14 module reset.<br>0: no effect;<br>1: module reset; |
| 14 | USART1RST | RW | 0 | USART1 module reset.<br>0: no effect;<br>1: module reset; |
| 13 | Reserved | - | - | Reserved |
| 12 | SPI1RST | RW | 0 | SPI1 module reset.<br>0: no effect;<br>1: module reset; |
| 11 | TIM1RST | RW | 0 | TIM1 module reset.<br>0: no effect;<br>1: module reset; |
| 10:1 | Reserved | - | - | Reserved |
| 0 | SYSCFGRST | RWs | 0 | SYSCFG module reset.<br>0: no effect;<br>1: module reset; |

> Note (converter): the access of SYSCFGRST is printed "RWs"; the bit grid shows RW.

#### 8.6.13. I/O port clock enable register (RCC_IOPENR)

Address offset: 0x34, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:6 | Reserved | - | - | Reserved |
| 5 | GPIOFEN | RW | 0 | I/O port F clock enable.<br>0: clock disabled;<br>1: clock enabled |
| 4:2 | Reserved | - | - | Reserved |
| 1 | GPIOBEN | RW | 0 | I/O port B clock enable.<br>0: clock disabled;<br>1: clock enabled |
| 0 | GPIOAEN | RW | 0 | I/O port A clock enable.<br>0: clock disabled;<br>1: clock enabled |

#### 8.6.14. AHB peripheral clock enable register (RCC_AHBENR)

Address offset: 0x38, reset value: 0x0000 0300

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:13 | Reserved | - | - | Reserved |
| 12 | CRCEN | RW | 0 | CRC module clock enable.<br>0: disabled<br>1: enabled |
| 11:10 | Reserved | - | - | Reserved |
| 9 | SRAMEN | RW | 1 | SRAM clock enable control in sleep mode<br>0: module clock off in sleep mode<br>1: module clock on in sleep mode<br>Note: this bit only affects the module clock in sleep mode; in normal run mode the module clock is never switched off |
| 8 | FLASHEN | RW | 1 | FLASH clock enable control in sleep mode<br>0: module clock off in sleep mode<br>1: module clock on in sleep mode<br>Note: this bit only affects the module clock in sleep mode; in normal run mode the module clock is never switched off |
| 7:1 | Reserved | - | - | Reserved |
| 0 | DMAEN | RW | 0 | DMA module clock enable.<br>0: disabled<br>1: enabled |

#### 8.6.15. APB peripheral clock enable register 1 (RCC_APBENR1)

Address offset: 0x3C, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31 | LPTIMEN | RW | 0 | LP Timer1 module clock enable.<br>0: disabled<br>1: enabled |
| 30:29 | Reserved | - | - | Reserved |
| 28 | PWREN | RW | 0 | Low-power control module clock enable.<br>0: disabled<br>1: enabled |
| 27 | DBGEN | RW | 0 | Debug module clock enable.<br>0: disabled<br>1: enabled |
| 26:22 | Reserved | - | - | Reserved |
| 21 | I2CEN | RW | 0 | I2C1 module clock enable.<br>0: disabled<br>1: enabled |
| 20:18 | Reserved | - | - | Reserved |
| 17 | USART2EN | RW | 0 | USART2 module clock enable.<br>0: disabled<br>1: enabled |
| 16:15 | Reserved | - | - | Reserved |
| 14 | SPI2EN | RW | 0 | SPI2 module clock enable.<br>0: disabled<br>1: enabled |
| 13:12 | Reserved | - | - | Reserved |
| 11 | WWDGEN | RW | 0 | Window WDG module clock enable.<br>0: disabled<br>1: enabled<br>This bit is cleared by a hardware system reset. |
| 10 | RTCAPBEN | RW | 0 | RTC module APB clock enable.<br>0: disabled<br>1: enabled |
| 9:2 | Reserved | - | - | Reserved |
| 1 | TIM3EN | RW | 0 | TIM3 module clock enable.<br>0: disabled<br>1: enabled |
| 0 | Reserved | | | |

> Note (converter): the register map in [8.6.20](#8620-rcc-register-map) shows a reset value 0 under bit 4 of
> RCC_APBENR1 with no field name; the bit table lists bit 4 as reserved.

#### 8.6.16. APB peripheral clock enable register 2 (RCC_APBENR2)

Address offset: 0x40, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:24 | Reserved | - | - | Reserved |
| 23 | LEDEN | RW | 0 | LED module clock enable.<br>0: disabled<br>1: enabled |
| 22 | COMP2EN | RW | 0 | COMP2 module clock enable.<br>0: disabled<br>1: enabled |
| 21 | COMP1EN | RW | 0 | COMP1 module clock enable.<br>0: disabled<br>1: enabled |
| 20 | ADCEN | RW | 0 | ADC module clock enable.<br>0: disabled<br>1: enabled |
| 19 | Reserved | - | - | Reserved |
| 18 | TIM17EN | RW | 0 | TIM17 module clock enable.<br>0: disabled<br>1: enabled |
| 17 | TIM16EN | RW | 0 | TIM16 module clock enable.<br>0: disabled<br>1: enabled |
| 16 | Reserved | - | - | Reserved |
| 15 | TIM14EN | RW | 0 | TIM14 module clock enable.<br>0: disabled<br>1: enabled |
| 14 | USART1EN | RW | 0 | USART1 module clock enable.<br>0: disabled<br>1: enabled |
| 13 | Reserved | - | - | Reserved |
| 12 | SPI1EN | RW | 0 | SPI1 module clock enable.<br>0: disabled<br>1: enabled |
| 11 | TIM1EN | RW | 0 | TIM1 module clock enable.<br>0: disabled<br>1: enabled |
| 10:1 | Reserved | - | - | Reserved |
| 0 | SYSCFGEN | RW | 0 | SYSCFG module clock enable.<br>0: disabled<br>1: enabled |

#### 8.6.17. Peripheral independent clock configuration register (RCC_CCIPR)

Address offset: 0x54, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:20 | Reserved | - | - | Reserved |
| 19:18 | LPTIMSEL[1:0] | RW | 2'b00 | LPTIM1 internal clock source selection.<br>00: PCLK<br>01: LSI<br>10: no clock<br>11: LSE |
| 17:10 | Reserved | - | - | Reserved |
| 9 | COMP2SEL | RW | 0 | COMP2 module clock source selection.<br>0: PCLK<br>1: LSC (the clock selected by RCC_BDCR.LSCOSEL)<br>Note: select the LSC clock before FLTEN is enabled. |
| 8 | COMP1SEL | RW | 0 | COMP1 module clock source selection.<br>0: PCLK<br>1: LSC (the clock selected by RCC_BDCR.LSCOSEL)<br>Note: configure this register to select the clock before COMP2_FR2.FLTEN is enabled. |
| 7 | PVDSEL | RW | 0 | PVD detection clock source selection.<br>0: PCLK<br>1: LSC (the clock selected by RCC_BDCR.LSCOSEL)<br>Note: configure this register to select the clock before COMP1_FR1.FLTEN is enabled. |
| 6:0 | Reserved | - | - | Reserved |

> Note (converter): printed as such: the notes of COMP1SEL and PVDSEL name COMP2_FR2.FLTEN and COMP1_FR1.FLTEN; they
> appear shifted by one row. The bit grid names the field LPTIM1SEL[1:0], the bit table LPTIMSEL[1:0].

#### 8.6.18. RTC domain control register (RCC_BDCR)

Address offset: 0x5C, reset value: 0x0000 0000, reset by POR/BOR

This register can only be written when PWR_CR1.DBP is 1.

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:26 | Reserved | - | - | Reserved |
| 25 | LSCOSEL | RW | 0 | Low-speed clock selection.<br>0: LSI<br>1: LSE |
| 24 | LSCOEN | RW | 0 | Low-speed clock enable.<br>0: disabled<br>1: enabled |
| 23:17 | Reserved | - | - | Reserved |
| 16 | BDRST | RW | 0 | RTC domain software reset.<br>0: no effect<br>1: reset |
| 15 | RTCEN | | 0 | RTC clock enable. Set or cleared by software.<br>0: disabled<br>1: enabled |
| 14:10 | Reserved | - | - | Reserved |
| 9:8 | RTCSEL[1:0] | RW | 0 | RTC clock source selection.<br>00: no clock<br>01: LSE<br>10: LSI<br>11: HSE divided by 128<br>Once the RTC clock source has been selected it cannot be changed, except when:<br>- the RTC is reset to 00<br>- LSE is selected (LSECSSD=1) but there is no LSE<br>- BDRST software reset to 00 |
| 7 | Reserved | - | - | Reserved |
| 6 | LSECSSD | R | 0 | LSE CSS (clock security system) failure detected.<br>Set by hardware to show that the CSS detected a failure of the 32.768KHz oscillator (LSE).<br>0: no LSE failure detected<br>1: ISE failure detected |
| 5 | LSECSSON | RW | 0 | LSE CSS enable<br>0: disabled<br>1: enabled<br>LSECSSON can only be enabled after LSEON=1 and LSERDY=1.<br>Once this bit is enabled it cannot be disabled again, unless LSECSSD=1. |
| 4:3 | Reserved | - | - | - |
| 2 | LSEBYP | RW | 0 | LSE OSC bypass<br>0: not bypassed, the low-speed external clock is the crystal<br>1: bypassed, the low-speed external clock is the clock input on the external pin<br>Note: this bit can only be written while the external 32.768KHz OSC is disabled (LSEON=0 and LSERDY=0). |
| 1 | LSERDY | R | 0 | LSE OSC ready.<br>Set and cleared by hardware; shows when the LSE is stable<br>0: not ready<br>1: ready |
| 0 | LSEON | RW | 0 | LSE OSC enable.<br>0: disabled<br>1: enabled |

> Note (converter): the access of RTCEN is not printed; "ISE" (bit 6) is printed, LSE is meant. RTCSEL = 11 is "HSE
> divided by 128" here but "HSE/32" in [Figure 8-1](#82-clock-tree).

#### 8.6.19. Control/status register (RCC_CSR)

Address offset: 0x60, reset value: 0x0000 0000

Reset sources: 1) [30:25]: POR reset; 2) LSION: system reset; 3) NRST_FLTIDS is not reset by a system reset.

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31 | Reserved | | | |
| 30 | WWDGRSTF | R | 0 | Window WDG reset flag.<br>Cleared by setting RMVF to 1. |
| 29 | IWDGRSTF | R | 0 | IWDG reset flag.<br>Cleared by setting RMVF to 1. |
| 28 | SFTRSTF | R | 0 | Software reset flag.<br>Cleared by setting RMVF to 1. |
| 27 | PWRRSTF | R | 0 | BOR/POR/PDR reset flag.<br>Cleared by setting RMVF to 1. |
| 26 | PINRSTF | R | 0 | External NRST pin reset flag.<br>Cleared by setting RMVF to 1. |
| 25 | OBLRSTF | R | 0 | Option byte loader reset flag.<br>Cleared by setting RMVF to 1. |
| 24 | Reserved | | | - |
| 23 | RMVF | RW | 0 | Set to 1 by software to clear the reset flags [30:25]. |
| 8 | NRST_FLTDIS | RW | 0 | NRST filter disable<br>0: HSI_10M enabled and the 20 us filter function enabled<br>1: filter function disabled and HSI_10M kept off |
| 7:2 | Reserved | - | - | Reserved |
| 1 | LSIRDY | R | 0 | LSI OSC stable flag.<br>0: LSI not stable<br>1: LSI stable |
| 0 | LSION | RW | 0 | LSI OSC enable.<br>0: disabled<br>1: enabled<br>Set and cleared by software. Hardware sets this bit when the IWDG is enabled by hardware (through the option bytes) and when LSECSSON is enabled by software. |

> Note (converter): bits 22:9 are not listed in the bit table (the bit grid shows them reserved). "NRST_FLTIDS" in the
> reset-source line is printed; NRST_FLTDIS is meant.

#### 8.6.20. RCC register map

*RCC register map (offsets, registers and reset values as printed; the PDF gives the full bit grid)*

| Offset | Register | Reset value |
| --- | --- | --- |
| 0x00 | RCC_CR | 0x0000 0100 |
| 0x04 | RCC_ICSCR | 0x00FF 10FF |
| 0x08 | RCC_CFGR | 0x0000 0000 |
| 0x0C | RCC_PLLCFGR | 0x0000 0000 |
| 0x10 | RCC_ECSCR | 0x0001 0000 |
| 0x14 | Reserved | - |
| 0x18 | RCC_CIER | 0x0000 0000 |
| 0x1C | RCC_CIFR | 0x0000 0000 |
| 0x20 | RCC_CICR | 0x0000 0000 |
| 0x24 | RCC_IOPRSTR | 0x0000 0000 |
| 0x28 | RCC_AHBRSTR | 0x0000 0000 |
| 0x2C | RCC_APBRSTR1 | 0x0000 0000 |
| 0x30 | RCC_APBRSTR2 | 0x0000 0000 |
| 0x34 | RCC_IOPENR | 0x0000 0000 |
| 0x38 | RCC_AHBENR | 0x0000 0300 |
| 0x3C | RCC_APBENR1 | 0x0000 0000 |
| 0x40 | RCC_APBENR2 | 0x0000 0000 |
| 0x44-0x50 | Reserved | - |
| 0x54 | RCC_CCIPR | 0x0000 0000 |
| 0x58 | Reserved | - |
| 0x5C | RCC_BDCR | 0x0000 0000 |
| 0x60 | RCC_CSR | 0x0000 0000 |

> Note (converter): the map in the PDF has no table number and no reset-value column; the reset values above are the
> register reset values of [8.6.1](#861-clock-control-register-rcc_cr) to
> [8.6.19](#8619-controlstatus-register-rcc_csr). The bit positions in the map agree with the bit tables, except the
> unnamed bit 4 entries of RCC_APBRSTR1 and RCC_APBENR1 noted above and LSE_DRIVER shown as "1 0".

## 9. General-purpose I/O (GPIO)

PDF pages 82-93. Summary (converter).

Sections: 9.1. GPIO introduction, 9.2. GPIO functional description, 9.3. GPIO functional description (printed twice),
9.4. GPIO registers (GPIOx_MODER, OTYPER, OSPEEDR, PUPDR, IDR, ODR, BSRR, LCKR, AFRL, AFRH, BRR for x = A, B, F, and
the register map).

Each port (A, B, F) has the mode, output type, speed and pull-up/pull-down configuration registers, input and output
data registers, a bit set/reset register, a lock register and two alternate function registers (up to 16 alternate
functions per pin). Pins can be input (floating, pull-up, pull-down, analog), push-pull or open-drain output, or
alternate function; the chapter describes the IO structure, the lock sequence and the alternate function selection.

## 10. System configuration controller (SYSCFG)

The chip has a set of configuration registers. The main purposes of the system configuration controller are:

- Enable or disable I2C Fast-mode Plus on some IO pins
- Remap some DMA trigger sources to different DMA channels
- Remap the memory located at the beginning of the code area
- Manage the external interrupts connected to the GPIOs
- Manage robustness features

### 10.1. System configuration registers

#### 10.1.1. SYSCFG configuration register 1 (SYSCFG_CFGR1)

This register is used for specific configurations of memory and DMA request remap and to control special IO functions.

Two bits configure the type of memory accessed at address 0x0000 0000. These two bits select the physical remap by
software and so bypass the hardware BOOT selection. After reset these bits take the value selected by the actual boot
mode configuration.

Address offset: 0x00, reset value: 0x0000 000x (x is the memory mode selected by the actual boot mode configuration)

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31 | Reserved | RW | - | Readable and writable |
| 30:18 | I2C_IOx_ANF | RW | 0 | Analog filter enable for the I2C-related IOs<br>0: analog filter off<br>1: analog filter enabled |
| 17:2 | Reserved | RW | 0 | Readable and writable |
| 1:0 | MEM_MODE[1:0] | RW | | Memory mapping selection bits<br>Set and cleared by software. They control the memory mapping at address 0x0000 0000. After reset these bits take the value of the actual boot mode configuration.<br>X0: Main flash mapped at 0x0000 0000<br>01: System flash mapped at 0x0000 0000<br>11: SRAM mapped at 0x0000 0000 |

> Note (converter): the bit-layout grid names the individual analog filter bits of field 30:18: bit 30 I2C_PF1_ANF,
> 29 I2C_PF0_ANF, 28 I2C_PB8_ANF, 27 I2C_PB7_ANF, 26 I2C_PB6_ANF, 25 I2C_PA12_ANF, 24 I2C_PA11_ANF, 23 I2C_PA10_ANF,
> 22 I2C_PA9_ANF, 21 I2C_PA8_ANF, 20 I2C_PA7_ANF, 19 I2C_PA3_ANF, 18 I2C_PA2_ANF; bits 17:16 and 15:2 are Res. The
> reset value of MEM_MODE is left empty in the bit table; the register map gives "X X". The bit-table rows 31 and 17:2
> say reserved bits are "RW / readable and writable", as printed.

> Note (converter): relevance for the HLK-LD2410S: an application started by the IAP bootloader at a non-zero flash
> offset can put its copied vector table at 0x2000 0000 and set MEM_MODE = 11 (SRAM at 0x0000 0000), or set SCB->VTOR
> as in the application note ANSA-1002.

#### 10.1.2. SYSCFG configuration register 2 (SYSCFG_CFGR2)

Address offset: 0x18, reset value: 0x0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:11 | Reserved | - | - | - |
| 10:9 | ETR_SRC_TIM1[1:0] | RW | 2'b00 | TIMER1 ETR input source selection.<br>2'b00: ETR comes from GPIO<br>2'b01: ETR comes from COMP1<br>2'b10: ETR comes from COMP2<br>2'b11: ETR comes from ADC |
| 8 | COMP2_BRK_TIM17 | RW | 0 | COMP2 as TIMx break input enable.<br>0: COMP2 output not used as TIM17 break input<br>1: COMP2 output used as TIM17 break input |
| 7 | COMP1_BRK_TIM17 | RW | 0 | COMP1 as TIMx break input enable.<br>0: COMP1 output not used as TIM17 break input<br>1: COMP1 output used as TIM17 break input |
| 6 | COMP2_BRK_TIM16 | RW | 0 | COMP2 as TIMx break input enable.<br>0: COMP2 output not used as TIM16 break input<br>1: COMP2 output used as TIM16 break input |
| 5 | COMP1_BRK_TIM16 | RW | 0 | COMP1 as TIMx break input enable.<br>0: COMP1 output not used as TIM16 break input<br>1: COMP1 output used as TIM16 break input |
| 4 | COMP2_BRK_TIM1 | RW | 0 | COMP2 as TIMx break input enable.<br>0: COMP2 output not used as TIM1 break input<br>1: COMP2 output used as TIM1 break input |
| 3 | COMP1_BRK_TIM1 | RW | 0 | COMP1 as TIMx break input enable.<br>0: COMP1 output not used as TIM1 break input<br>1: COMP1 output used as TIM1 break input |
| 2 | PVD_LOCK | RW | 0 | PVD lock enable bit<br>Set by software, cleared by a system reset. It can be used to enable and lock the connection of the PVD to the break input of TIM1/TIM16/TIM17, and it also locks PVDE of the PWR_CR register.<br>0: PVD interrupt not connected to the break input of TIM1/TIM16/TIM17. The PVDE bit can be written by the application.<br>1: PVD interrupt connected to the break input of TIM1/TIM16/TIM17. The PVDE bit is read-only. |
| 1 | Reserved | - | - | - |
| 0 | LOCKUP_LOCK | RW | | Enable bit for the Cortex-M0+ LOCKUP bit<br>Set by software, cleared by a system reset. It can enable and lock the connection of the Cortex-M0+ LOCKUP (hardfault) output to the break input of TIM1/TIM16/TIM17.<br>0: Cortex-M0+ LOCKUP output not connected to the break input of TIM1/TIM16/TIM17<br>1: Cortex-M0+ LOCKUP output connected to the break input of TIM1/TIM16/TIM17 |

> Note (converter): the reset value of LOCKUP_LOCK is empty in the bit table; the register map gives 0. The reset
> value "0x0000" is printed with 4 digits.

#### 10.1.3. SYSCFG configuration register 3 (SYSCFG_CFGR3)

Address offset: 0x1C, reset value: 0x0000_0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:22 | Reserved | | | |
| 21 | DMA3_ACKLVL | RW | 0 | DMA channel 3 response speed enable<br>0: normal speed response<br>1: fast response |
| 20:16 | DMA3_MAP | RW | 0 | 00000: ADC<br>00001: SPI1_TX<br>00010: SPI1_RX<br>00011: SPI2_TX<br>00100: SPI2_RX<br>00101: USART1_TX<br>00110: USART1_RX<br>00111: USART2_TX<br>01000: USART2_RX<br>01001: I2C_TX<br>01010: I2C_RX<br>01011: TIM1_CH1<br>01100: TIM1_CH2<br>01101: TIM1_CH3<br>01110: TIM1_CH4<br>01111: TIM1_COM;<br>10000: TIM1_UP<br>10001: TIM1_TRIG<br>10010: TIM3_CH1<br>10011: TIM3_CH3<br>10100: TIM3_CH4<br>10101: TIM3_TRG<br>10110: TIM3_UP<br>10111: reserved<br>11000: TIM16_CH1<br>11001: TIM16_UP<br>11010: TIM17_CH1<br>11011: TIM17_UP<br>Others: reserved |
| 15:14 | Reserved | | | |
| 13 | DMA2_ACKLVL | RW | 0 | DMA channel 2 response speed enable<br>0: normal speed response<br>1: fast response |
| 12:8 | DMA2_MAP | RW | 0 | 00000: ADC<br>00001: SPI1_TX<br>00010: SPI1_RX<br>00011: SPI2_TX<br>00100: SPI2_RX<br>00101: USART1_TX<br>00110: USART1_RX<br>00111: USART2_TX<br>01000: USART2_RX<br>01001: I2C_TX<br>01010: I2C_RX<br>01011: TIM1_CH1<br>01100: TIM1_CH2<br>01101: TIM1_CH3<br>01110: TIM1_CH4<br>01111: TIM1_COM<br>10000: TIM1_UP<br>10001: TIM1_TRIG<br>10010: TIM3_CH1<br>10011: TIM3_CH3<br>10100: TIM3_CH4<br>10101: TIM3_TRG<br>10110: TIM3_UP<br>10111: reserved<br>11000: TIM16_CH1<br>11001: TIM16_UP<br>11010: TIM17_CH1<br>11011: TIM17_UP<br>Others: reserved |
| 7:6 | Reserved | | | |
| 5 | DMA1_ACKLVL | RW | 0 | DMA channel 1 response speed enable<br>0: normal speed response<br>1: fast response |
| 4:0 | DMA1_MAP | RW | 0 | 00000: ADC<br>00001: SPI1_TX<br>00010: SPI1_RX<br>00011: SPI2_TX<br>00100: SPI2_RX<br>00101: USART1_TX<br>00110: USART1_RX<br>00111: USART2_TX<br>01000: USART2_RX<br>01001: I2C_TX<br>01010: I2C_RX<br>01011: TIM1_CH1<br>01100: TIM1_CH2<br>01101: TIM1_CH3<br>01110: TIM1_CH4<br>01111: TIM1_COM<br>10000: TIM1_UP<br>10001: TIM1_TRIG<br>10010: TIM3_CH1<br>10011: TIM3_CH3<br>10100: TIM3_CH4<br>10101: TIM3_TRG<br>10110: TIM3_UP<br>10111: reserved<br>11000: TIM16_CH1<br>11001: TIM16_UP<br>11010: TIM17_CH1<br>11011: TIM17_UP<br>Others: reserved |

> Note (converter): the three DMAx_MAP lists are identical; DMA3_MAP has a stray semicolon after "TIM1_COM", as
> printed. TIM3_CH2 has no code in these lists, although [Table 11-3](#1137-dma-request-mapping) lists TIM3_CH2 as a
> DMA request. SPI1_TX = 00001, SPI1_RX = 00010, SPI2_TX = 00011, SPI2_RX = 00100, USART2_TX = 00111,
> USART2_RX = 01000 are the codes an application such as the HLK-LD2410S firmware writes to route SPI1, SPI2 and USART2
> requests to a DMA channel.

#### 10.1.4. SYSCFG register map

*Table 10-1. SYSCFG register map (converter's summary of the rotated bit table)*

| Offset | Register | Bits (as printed) | Reset value (as printed) |
| --- | --- | --- | --- |
| 0x00 | SYSCFG_CFGR1 | 31 Res; 30 I2C_PF1_ANF; 29 I2C_PF0_ANF; 28 I2C_PB8_ANF; 27 I2C_PB7_ANF; 26 I2C_PB6_ANF; 25 I2C_PA12_ANF; 24 I2C_PA11_ANF; 23 I2C_PA10_ANF; 22 I2C_PA9_ANF; 21 I2C_PA8_ANF; 20 I2C_PA7_ANF; 19 I2C_PA3_ANF; 18 I2C_PA2_ANF; 17:2 Res; 1:0 MEM_MODE[1:0] | bits 30:18 = 0; bits 1:0 = X X |
| 0x18 | SYSCFG_CFGR2 | 31:11 Res; 10:9 ETR_SRC_TIM1[1:0]; 8 COMP2_BRK_TIM; 7 COMP1_BRK_TIM; 6 COMP2_BRK_TIM; 5 COMP1_BRK_TIM; 4 COMP2_BRK_TIM; 3 COMP2_BRK_TIM; 2 COMP2_BRK_TIM; 1 Res; 0 LOCKUP_LOCK | bits 10:2 = 0; bit 0 = 0 |
| 0x1C | SYSCFG_CFGR3 | 31:22 Res; 21 DMA3_ACKLVL; 20:16 DMA3_MAP[4:0]; 15:14 Res; 13 DMA2_ACKLVL; 12:8 DMA2_MAP[4:0]; 7:6 Res; 5 DMA1_ACKLVL; 4:0 DMA1_MAP[4:0] | all fields 0 (bit 21 has no value printed) |

> Note (converter): in the CFGR2 row of the map the names of bits 8 to 2 are truncated to "COMPx_BRK_TIM", and bits 3
> and 2 are printed "COMP2_BRK_TIM"; the bit table above names bit 3 COMP1_BRK_TIM1 and bit 2 PVD_LOCK. The bit
> table prevails. The map is printed rotated by 90 degrees in the PDF and is given here as a table.

## 11. DMA

### 11.1. Introduction

Direct memory access (DMA) provides high-speed data transfer between peripherals and memory, or between memory and
memory. Data can be moved quickly by DMA without CPU intervention, which saves CPU resources for other operations.

The DMA controller has 3 DMA channels; each channel manages memory access requests from one or more peripherals. The
DMA controller contains an arbiter that handles the priorities of the DMA requests.

### 11.2. DMA main features

- 3 independently configurable channels
- Each channel is connected directly to dedicated hardware DMA requests, and each channel also supports software
  trigger. These functions are configured by software
- On the same DMA module, the priority between requests can be programmed by software (four levels: very high, high,
  medium and low); with equal priority, hardware decides (request 1 has priority over request 2, and so on)
- Independent transfer width (byte, half-word, word) for source and destination, emulating packing and unpacking.
  Source and destination addresses must be aligned to the data transfer width
- Circular buffer management supported
- Each channel has 3 event flags (DMA half transfer, DMA transfer complete and DMA transfer error), logically ORed into
  a single interrupt request
- Memory-to-memory transfer
- Peripheral-to-memory, memory-to-peripheral and peripheral-to-peripheral data transfer
- FLASH, SRAM, APB and AHB peripherals can all be source and destination of an access
- Programmable number of transfers: 0 to 65535

### 11.3. DMA functional description

![DMA block diagram](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-98-0.png)

*Figure 11-1. DMA block diagram: the Cortex-M0+ (System bus) and the DMA (channels Ch. 1 to Ch. 3 with arbiter and AHB
slave) connect to the bus matrix, which serves Flash, SRAM, RCC, CRC and, over AHB and the AHB-to-APB bridge, the APB
peripherals ADC, USART1, USART2, SPI1/SPI2, I2C, TIM1, TIM3, TIM16, TIM17. Peripheral requests (dma_req) go through
the DMAMUX to the channels (chn_req); the DMA returns dma_ack to the peripherals.*

#### 11.3.1. DMA transactions

After an event, the peripheral sends a request signal to the DMA controller. The DMA controller serves the request
according to the channel priority. As soon as the DMA controller accesses the requesting peripheral, it sends it an
acknowledge signal. When the peripheral gets the acknowledge signal from the DMA controller, it releases its request
immediately. Once the peripheral has released the request, the DMA controller removes the acknowledge signal. If there
are more requests, the peripheral can start the next transaction.

In summary, each DMA transfer consists of three operations:

- A load from the peripheral data register or from the location given by the current peripheral/memory address
  register; the start address of the first transfer is the peripheral base address or memory location set in the
  DMA_CPARx or DMA_CMARx register.
- A store of the data to the peripheral register or to the memory address given by the current peripheral/memory
  address register; the start address of the first transfer is the peripheral base address or memory location set in
  the DMA_CPARx or DMA_CMARx register.
- A decrement of the DMA_CNDTRx register, which holds the number of transactions still to be done.

#### 11.3.2. Arbiter

The arbiter starts the peripheral/memory accesses according to the priority of the channel requests.

Priority management has 2 stages:

- Software: the priority of each channel can be set in the DMA_CCRx register, with 4 levels:
  - Very high priority
  - High priority
  - Medium priority
  - Low priority
- Hardware: if 2 requests have the same software priority, the channel with the lower number has priority over the
  channel with the higher number. For example, channel 2 has priority over channel 4.

> Note (converter): "channel 4" is printed although this DMA has only 3 channels; the example is generic.

#### 11.3.3. DMA channels

Each channel can perform DMA transfers between a peripheral register at a fixed address and a memory address. The
amount of data to transfer is programmable, at most 65535. The register that holds the number of data items to
transfer is decremented after each transfer.

Programmable data sizes

The transfer sizes of the peripheral and the memory are programmed with the PSIZE and MSIZE bits of the DMA_CCRx
register.

Pointer increment

By setting the PINC and MINC flags of the DMA_CCRx register, the peripheral and memory pointers can optionally be
incremented automatically after each transfer. In increment mode, the next address to transfer is the previous address
plus the increment, which is 1, 2 or 4 depending on the selected data size.

The address of the first transfer is the address held in the DMA_CPARx/DMA_CMARx register. During the transfer these
registers keep their initial values; software cannot change or read the address currently being transferred (it is in
the internal current peripheral/memory address register).

When the channel is configured in non-circular mode, no DMA request is served after the end of the transfer (that is,
when the transfer count reaches 0). To start a new DMA transfer, write the number of transfers into the DMA_CNDTRx
register again while the DMA channel is disabled.

In circular mode, at the end of the last transfer the DMA_CNDTRx register is reloaded automatically with its initial
value, and the internal current peripheral/memory address registers are reloaded with the initial base addresses set
in the DMA_CPARx/DMA_CMARx registers.

Circular mode

Circular mode handles circular buffers and continuous data transfers (such as the ADC scan mode). The CIRC bit of the
DMA_CCRx register enables this function. When circular mode is enabled and the number of data items to transfer
reaches 0, it is restored automatically to the initial value set when the channel was configured, and DMA operation
continues.

Memory-to-memory mode

A DMA channel can also work without a peripheral request; this is memory-to-memory mode.

When the MEM2MEM bit of the DMA_CCRx register is set, the DMA transfer starts as soon as software sets the EN bit of
the DMA_CCRx register to enable the channel. The DMA transfer ends when the DMA_CNDTRx register reaches 0.
Memory-to-memory mode cannot be used together with circular mode.

Channel configuration procedure

Configure a DMA channel as follows:

- Set the address of the peripheral register in the DMA_CPARx register. When a peripheral data transfer request
  occurs, this address is the source or destination of the transfer.
- Set the address of the data memory in the DMA_CMARx register. When a peripheral data transfer request occurs, the
  data is read from or written to this address.
- Set the amount of data to transfer in the DMA_CNDTRx register. This value is decremented after each data transfer.
- Set the channel priority in the PL[1:0] bits of the DMA_CCRx register.
- In the DMA_CCRx register, set the transfer direction, circular mode, peripheral and memory increment modes,
  peripheral and memory data sizes, and the interrupts at half transfer or at transfer complete.
- Set the ENABLE bit of the DMA_CCRx register to enable the channel.

As soon as the channel is enabled, it can serve DMA requests from the peripheral connected to it.

When half of the data has been transferred, the half-transfer flag (HTIF) is set to 1, and an interrupt request is
generated if the half-transfer interrupt enable bit (HTIE) is set. At the end of the data transfer, the transfer
complete flag (TCIF) is set to 1, and an interrupt request is generated if the transfer complete interrupt enable bit
(TCIE) is set.

> Note (converter): "ENABLE bit" is printed; the bit is named EN in [DMA_CCRx](#1143-dma-channel-1-configuration-register-dma_ccr1).

#### 11.3.4. Programmable data width, data alignment and endianness

When the memory data width MSIZE and the peripheral data width PSIZE differ, the DMA aligns the data as in the table
below.

*Table 11-1. Data width and endianness (PINC=MINC=1)*

| Source width | Destination width | Number of transfers | Source: address/data | Transfer operations | Destination: address/data |
| --- | --- | --- | --- | --- | --- |
| 8 | 8 | 4 | 0x0/B0<br>0x1/B1<br>0x2/B2<br>0x3/B3 | 1: read B0[7:0] at 0x0, write B0[7:0] at 0x0<br>2: read B1[7:0] at 0x1, write B1[7:0] at 0x1<br>3: read B2[7:0] at 0x2, write B2[7:0] at 0x2<br>4: read B3[7:0] at 0x3, write B3[7:0] at 0x3 | 0x0/B0<br>0x1/B1<br>0x2/B2<br>0x3/B3 |
| 8 | 16 | 4 | 0x0/B0<br>0x1/B1<br>0x2/B2<br>0x3/B3 | 1: read B0[7:0] at 0x0, write 00B0[7:0] at 0x0<br>2: read B1[7:0] at 0x1, write 00B1[7:0] at 0x2<br>3: read B2[7:0] at 0x2, write 00B2[7:0] at 0x4<br>4: read B3[7:0] at 0x3, write 00B3[7:0] at 0x6 | 0x0/00B0<br>0x2/00B1<br>0x4/00B2<br>0x6/00B3 |
| 8 | 32 | 4 | 0x0/B0<br>0x1/B1<br>0x2/B2<br>0x3/B3 | 1: read B0[7:0] at 0x0, write 000000B0[31:0] at 0x0<br>2: read B1[7:0] at 0x1, write 000000B1[31:0] at 0x4<br>3: read B2[7:0] at 0x2, write 000000B2[31:0] at 0x8<br>4: read B3[7:0] at 0x3, write 000000B3[31:0] at 0xC | 0x0/000000B0<br>0x4/000000B1<br>0x8/000000B2<br>0xC/000000B3 |
| 16 | 8 | 4 | 0x0/B1B0<br>0x2/B3B2<br>0x4/B5B4<br>0x6/B7B6 | 1: read B1B0[15:0] at 0x0, write B0[7:0] at 0x0<br>2: read B3B2[15:0] at 0x2, write B2[7:0] at 0x1<br>3: read B5B4[15:0] at 0x4, write B4[7:0] at 0x2<br>4: read B7B6[15:0] at 0x6, write B6[7:0] at 0x3 | 0x0/B0<br>0x1/B2<br>0x2/B4<br>0x3/B6 |
| 16 | 16 | 4 | 0x0/B1B0<br>0x2/B3B2<br>0x4/B5B4<br>0x6/B7B6 | 1: read B1B0[15:0] at 0x0, write B1B0[15:0] at 0x0<br>2: read B3B2[15:0] at 0x2, write B3B2[15:0] at 0x2<br>3: read B5B4[15:0] at 0x4, write B5B4[15:0] at 0x4<br>4: read B7B6[15:0] at 0x6, write B7B6[15:0] at 0x6 | 0x0/B1B0<br>0x2/B3B2<br>0x4/B5B4<br>0x6/B7B6 |
| 16 | 32 | 4 | 0x0/B1B0<br>0x2/B3B2<br>0x4/B5B4<br>0x6/B7B6 | 1: read B1B0[7:0] at 0x0, write 0000B1B0[31:0] at 0x0<br>2: read B3B2[7:0] at 0x2, write 0000B3B2[31:0] at 0x4<br>3: read B5B4[7:0] at 0x4, write 0000B5B4[31:0] at 0x8<br>4: read B7B6[7:0] at 0x6, write 0000B7B6[31:0] at 0xC | 0x0/0000B1B0<br>0x4/000B3B2<br>0x8/0000B5B4<br>0xC/0000B7B6 |
| 32 | 8 | 4 | 0x0/B3B2B1B0<br>0x4/B7B6B5B4<br>0x8/BBBAB9B8<br>0xC/BFBEBDBC | 1: read B3B2B1B0 [31:0] at 0x0, write B0[7:0] at 0x0<br>2: read B7B6B5B4 [31:0] at 0x4, write B4[7:0] at 0x1<br>3: read BBBAB9B8 [31:0] at 0x8, write B8[7:0] at 0x2<br>4: read BFBEBDBC [31:0] at 0xc, write BC[7:0] at 0x3 | 0x0/B0<br>0x1/B4<br>0x2/B8<br>0x3/BC |
| 32 | 16 | 4 | 0x0/B3B2B1B0<br>0x4/B7B6B5B4<br>0x8/BBBAB9B8<br>0xC/BFBEBDBC | 1: read B3B2B1B0 [31:0] at 0x0, write B1B0[7:0] at 0x0<br>2: read B7B6B5B4 [31:0] at 0x4, write B5B4[7:0] at 0x2<br>3: read BBBAB9B8 [31:0] at 0x8, write B9B8[7:0] at 0x4<br>4: read BFBEBDBC [31:0] at 0xc, write BDBC[7:0] at 0x6 | 0x0/B1B0<br>0x2/B5B4<br>0x4/B9B8<br>0x6/BDBC |
| 32 | 32 | 4 | 0x0/B3B2B1B0<br>0x4/B7B6B5B4<br>0x8/BBBAB9B8<br>0xC/BFBEBDBC | 1: read B3B2B1B0 [31:0] at 0x0, write B3B2B1B0[7:0] at 0x0<br>2: read B7B6B5B4 [31:0] at 0x4, write B7B6B5B4[7:0] at 0x2<br>3: read BBBAB9B8 [31:0] at 0x8, write BBBAB9B8[7:0] at 0x4<br>4: read BFBEBDBC [31:0] at 0xc, write BFBEBDBC[7:0] at 0x6 | 0x0/B3B2B1B0<br>0x4/B7B6B5B4<br>0x8/BBBAB9B8<br>0xC/BFBEBDBC |

> Note (converter): vendor mistakes kept as printed: in the 16-to-32 row the reads are given as "[7:0]" (16-bit reads,
> [15:0], are meant) and the second destination is "0x4/000B3B2" (0000B3B2); in the 32-to-16 row the writes are given
> as "[7:0]" ([15:0] meant); in the 32-to-32 row the write addresses are 0x0, 0x2, 0x4, 0x6 and the widths "[7:0]",
> whereas the destination column gives 0x0, 0x4, 0x8, 0xC with full words.

Access to slaves that do not support byte/half-word

If the DMA writes a byte or half-word to an AHB device that does not support byte or half-word writes (that is, HSIZE
does not suit the module), no error occurs; the DMA writes the 32-bit HWDATA as in the two examples below:

- With HSIZE = half-word, writing the half-word '0xABCD', the DMA sets the HWDATA bus to '0xABCDABCD'.
- With HSIZE = byte, writing the byte '0xAB', the DMA sets the HWDATA bus to '0xABABABAB'.

Assuming the AHB/APB bridge is a 32-bit AHB slave that does not handle the HSIZE parameter, it transfers any AHB byte
or half-word to the APB as 32 bits, as follows:

- An AHB byte write of '0xB0' to address 0x0 (or 0x1, 0x2 or 0x3) is converted to an APB word write of '0xB0B0B0B0' to
  address 0x0.
- An AHB half-word write of '0xB1B0' to address 0x0 (or 0x2) is converted to an APB word write of '0xB1B0B1B0' to
  address 0x0.

#### 11.3.5. Error management

Reading or writing a reserved address area causes a DMA transfer error. When a DMA transfer error occurs during a DMA
read or write, the hardware automatically clears the EN bit of the channel configuration register (DMA_CCRx) of the
channel where the error occurred, and the channel operation stops. The transfer error interrupt flag (TEIF) of that
channel in the DMA_ISR register is then set, and an interrupt is generated if the transfer error interrupt enable bit
is set in the DMA_CCRx register.

#### 11.3.6. DMA interrupts

Each DMA channel can generate an interrupt on DMA half transfer, transfer complete and transfer error. For flexibility
in the application, these interrupts are enabled by separate register bits.

*Table 11-2. DMA interrupt requests*

| Interrupt event | Event flag | Enable control bit |
| --- | --- | --- |
| Half transfer | HTIF | HTIE |
| Transfer complete | TCIF | TCIE |
| Transfer error | TEIF | TEIE |

Note: when the DMA_CNDTRx register is 1, the HTIFx bit is not set; transfer complete sets the TCIFx bit.

#### 11.3.7. DMA request mapping

DMA controller

*Table 11-3. DMA requests for each channel*

| Peripherals | Channel 1 | Channel 2 | Channel 3 |
| --- | --- | --- | --- |
| ADC | ADC | ADC | ADC |
| SPI | SPI_RX<br>SPI_TX | SPI_RX<br>SPI_TX | SPI_RX<br>SPI_TX |
| USART | USART1_RX<br>USART1_TX<br>USART2_RX<br>USART2_TX | USART1_RX<br>USART1_TX<br>USART2_RX<br>USART2_TX | USART1_RX<br>USART1_TX<br>USART2_RX<br>USART2_TX |
| I2C | I2C_RX<br>I2C_TX | I2C_RX<br>I2C_TX | I2C_RX<br>I2C_TX |
| TIM1 | TIM1_CH1<br>TIM1_CH2<br>TIM1_CH3<br>TIM1_CH4<br>TIM1_UP<br>TIM1_TRIG<br>TIM1_COM | TIM1_CH1<br>TIM1_CH2<br>TIM1_CH3<br>TIM1_CH4<br>TIM1_UP<br>TIM1_TRIG<br>TIM1_COM | TIM1_CH1<br>TIM1_CH2<br>TIM1_CH3<br>TIM1_CH4<br>TIM1_UP<br>TIM1_TRIG<br>TIM1_COM |
| TIM3 | TIM3_CH1<br>TIM3_CH2<br>TIM3_CH3<br>TIM3_CH4<br>TIM3_UP<br>TIM3_TRIG | TIM3_CH1<br>TIM3_CH2<br>TIM3_CH3<br>TIM3_CH4<br>TIM3_UP<br>TIM3_TRIG | TIM3_CH1<br>TIM3_CH2<br>TIM3_CH3<br>TIM3_CH4<br>TIM3_UP<br>TIM3_TRIG |
| TIM16 | TIM16_CH1<br>TIM16_UP | TIM16_CH1<br>TIM16_UP | TIM16_CH1<br>TIM16_UP |
| TIM17 | TIM17_CH1<br>TIM17_UP | TIM17_CH1<br>TIM17_UP | TIM17_CH1<br>TIM17_UP |

> Note (converter): every request can go to every channel; the request served by a channel is selected with
> DMA1_MAP, DMA2_MAP and DMA3_MAP in [SYSCFG_CFGR3](#1013-syscfg-configuration-register-3-syscfg_cfgr3). The table
> lists "SPI_RX/SPI_TX" without telling SPI1 and SPI2 apart; SYSCFG_CFGR3 has separate codes for SPI1 and SPI2.

### 11.4. DMA registers

#### 11.4.1. DMA interrupt status register (DMA_ISR)

Address offset: 0x00, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:12 | Reserved | - | - | Reserved |
| 11 | TEIF3 | R | 0 | Channel 3 transfer error flag.<br>Set by hardware, cleared by software writing DMA_IFCR=1.<br>0: no transfer error (TE)<br>1: channel 3 transfer error (TE) |
| 10 | HTIF3 | R | 0 | Channel 3 half transfer flag.<br>Set by hardware, cleared by software writing DMA_IFCR=1.<br>0: no half transfer event<br>1: channel 3 half transfer event occurred |
| 9 | TCIF3 | R | 0 | Channel 3 transfer complete flag.<br>0: no transfer complete (TC)<br>1: channel 3 transfer complete (TC) |
| 8 | GIF3 | R | 0 | Channel 3 global interrupt flag.<br>Set by hardware, cleared by software writing DMA_IFCR=1.<br>0: no TE/HT/TC event<br>1: TE/HT/TC event occurred on channel 3 |
| 7 | TEIF2 | R | 0 | Channel 2 transfer error flag.<br>Set by hardware, cleared by software writing DMA_IFCR=1.<br>0: no transfer error (TE)<br>1: channel 2 transfer error (TE) |
| 6 | HTIF2 | R | 0 | Channel 2 half transfer flag.<br>Set by hardware, cleared by software writing DMA_IFCR=1.<br>0: no half transfer event<br>1: channel 2 half transfer event occurred |
| 5 | TCIF2 | R | 0 | Channel 2 transfer complete flag.<br>Set by hardware, cleared by software writing DMA_IFCR=1.<br>0: no transfer complete (TC)<br>1: channel 2 transfer complete (TC) |
| 4 | GIF2 | R | 0 | Channel 2 global interrupt flag.<br>Set by hardware, cleared by software writing DMA_IFCR=1.<br>0: no TE/HT/TC event<br>1: TE/HT/TC event occurred on channel 2 |
| 3 | TEIF1 | R | 0 | Channel 1 transfer error flag.<br>Set by hardware, cleared by software writing DMA_IFCR=1.<br>0: no transfer error (TE)<br>1: channel 1 transfer error (TE) |
| 2 | HTIF1 | R | 0 | Channel 1 half transfer flag.<br>Set by hardware, cleared by software writing DMA_IFCR=1.<br>0: no half transfer event<br>1: channel 1 half transfer event occurred |
| 1 | TCIF1 | R | 0 | Channel 1 transfer complete flag.<br>Set by hardware, cleared by software writing DMA_IFCR=1.<br>0: no transfer complete (TC)<br>1: channel 1 transfer complete (TC) |
| 0 | GIF1 | R | 0 | Channel 1 global interrupt flag.<br>Set by hardware, cleared by software writing DMA_IFCR=1.<br>0: no TE/HT/TC event<br>1: TE/HT/TC event occurred on channel 1 |

> Note (converter): the TCIF3 description lacks the line "set by hardware, cleared by software writing DMA_IFCR=1",
> as printed.

#### 11.4.2. DMA interrupt flag clear register (DMA_IFCR)

Address offset: 0x04, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:12 | Reserved | - | - | Reserved |
| 11 | CTEIF3 | W | 0 | Channel 3 transfer error flag clear.<br>0: no effect<br>1: clear TEIF3 |
| 10 | CHTIF3 | W | 0 | Channel 3 half transfer flag clear.<br>0: no effect<br>1: clear HTIF3 |
| 9 | CTCIF3 | W | 0 | Channel 3 transfer complete flag clear.<br>0: no effect<br>1: clear TCIF3 |
| 8 | CGIF3 | W | 0 | Channel 3 global interrupt flag clear.<br>0: no effect<br>1: clear GIF/TEIF/HTIF/TCIF of channel 3 |
| 7 | CTEIF2 | W | 0 | Channel 2 transfer error flag clear.<br>0: no effect<br>1: clear TEIF2 |
| 6 | CHTIF2 | W | 0 | Channel 2 half transfer flag clear.<br>0: no effect<br>1: clear HTIF2 |
| 5 | CTCIF2 | W | 0 | Channel 2 transfer complete flag clear.<br>0: no effect<br>1: clear TCIF2 |
| 4 | CGIF2 | W | 0 | Channel 2 global interrupt flag clear.<br>0: no effect<br>1: clear GIF/TEIF/HTIF/TCIF of channel 2 |
| 3 | CTEIF1 | W | 0 | Channel 1 transfer error flag clear.<br>0: no effect<br>1: clear TEIF1 |
| 2 | CHTIF1 | W | 0 | Channel 1 half transfer flag clear.<br>0: no effect<br>1: clear HTIF1 |
| 1 | CTCIF1 | W | 0 | Channel 1 transfer complete flag clear.<br>0: no effect<br>1: clear TCIF1 |
| 0 | CGIF1 | W | 0 | Channel 1 global interrupt flag clear.<br>0: no effect<br>1: clear GIF/TEIF/HTIF/TCIF of channel 1 |

#### 11.4.3. DMA channel 1 configuration register (DMA_CCR1)

Address offset: 0x08, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:15 | Reserved | - | - | Reserved |
| 14 | MEM2MEM | RW | 0 | Channel 1 memory-to-memory mode.<br>0: disabled<br>1: memory-to-memory mode enabled |
| 13:12 | PL[1:0] | RW | 0 | Channel 1 priority level.<br>00: low<br>01: medium<br>10: high<br>11: very high |
| 11:10 | MSIZE[1:0] | RW | 0 | Channel 1 memory data size.<br>00: 8 bits<br>01: 16 bits<br>10: 32 bits<br>11: reserved |
| 9:8 | PSIZE[1:0] | RW | 0 | Channel 1 peripheral data size.<br>00: 8 bits<br>01: 16 bits<br>10: 32 bits<br>11: reserved |
| 7 | MINC | RW | 0 | Channel 1 memory increment mode.<br>0: disabled<br>1: memory increment mode enabled |
| 6 | PINC | RW | 0 | Channel 1 peripheral increment mode.<br>0: disabled<br>1: peripheral increment mode enabled |
| 5 | CIRC | RW | 0 | Channel 1 circular mode.<br>0: disabled<br>1: circular mode enabled |
| 4 | DIR | RW | 0 | Channel 1 data transfer direction.<br>0: read from peripheral<br>1: read from memory |
| 3 | TEIE | RW | 0 | Channel 1 transfer error interrupt (TE) enable.<br>0: disabled<br>1: TE interrupt enabled |
| 2 | HTIE | RW | 0 | Channel 1 half transfer interrupt (HT) enable.<br>0: disabled<br>1: HT interrupt enabled |
| 1 | TCIE | RW | 0 | Channel 1 transfer complete interrupt (TC) enable.<br>0: disabled<br>1: TC interrupt enabled |
| 0 | EN | RW | 0 | Channel 1 enable.<br>0: disabled<br>1: channel 1 enabled |

#### 11.4.4. DMA channel 1 number of data register (DMA_CNDTR1)

Address offset: 0x0C, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:16 | Reserved | - | - | Reserved |
| 15:0 | NDT[15:0] | RW | 0 | Channel 1 number of data to transfer.<br>The number of data to transfer is 0 to 65535. This register can be written only while the channel is disabled (DMA_CCR1.EN=0). Once the channel is enabled, the register is read-only and shows the remaining number of bytes to transfer. The register value is decremented after each DMA transfer.<br>When the data transfer is complete, the register either becomes 0 or, when the channel is configured in circular mode, is reloaded automatically with the previously configured value.<br>When this register is 0, no data is transferred even if the DMA channel is enabled. |

#### 11.4.5. DMA channel 1 peripheral address register (DMA_CPAR1)

Address offset: 0x10, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:0 | PA[31:0] | RW | 0 | Channel 1 peripheral address.<br>Base address of the channel 1 peripheral data register, the source or destination of the data transfer.<br>When PSIZE=2'b01, bit PA[0] is not used; the access is automatically aligned to a half-word address.<br>When PSIZE=2'b10, bits PA[1:0] are not used; the access is automatically aligned to a word address. |

#### 11.4.6. DMA channel 1 memory address register (DMA_CMAR1)

Address offset: 0x14, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:0 | MA[31:0] | RW | 0 | Channel 1 memory address.<br>Channel 1 memory address, the source or destination of the data transfer.<br>When MSIZE=2'b01, bit MA[0] is not used; the access is automatically aligned to a half-word address.<br>When MSIZE=2'b10, bits MA[1:0] are not used; the access is automatically aligned to a word address. |

#### 11.4.7. DMA channel 2 configuration register (DMA_CCR2)

Address offset: 0x1C, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:15 | Reserved | - | - | Reserved |
| 14 | MEM2MEM | RW | 0 | Channel 2 memory-to-memory mode.<br>0: disabled<br>1: memory-to-memory mode enabled |
| 13:12 | PL[1:0] | RW | 0 | Channel 2 priority level.<br>00: low<br>01: medium<br>10: high<br>11: very high |
| 11:10 | MSIZE[1:0] | RW | 0 | Channel 2 memory data size.<br>00: 8 bits<br>01: 16 bits<br>10: 32 bits<br>11: reserved |
| 9:8 | PSIZE[1:0] | RW | 0 | Channel 2 peripheral data size.<br>00: 8 bits<br>01: 16 bits<br>10: 32 bits<br>11: reserved |
| 7 | MINC | RW | 0 | Channel 2 memory increment mode.<br>0: disabled<br>1: memory increment mode enabled |
| 6 | PINC | RW | 0 | Channel 2 peripheral increment mode.<br>0: disabled<br>1: peripheral increment mode enabled |
| 5 | CIRC | RW | 0 | Channel 2 circular mode.<br>0: disabled<br>1: circular mode enabled |
| 4 | DIR | RW | 0 | Channel 2 data transfer direction.<br>0: read from peripheral<br>1: read from memory |
| 3 | TEIE | RW | 0 | Channel 2 transfer error interrupt (TE) enable.<br>0: disabled<br>1: TE interrupt enabled |
| 2 | HTIE | RW | 0 | Channel 2 half transfer interrupt (HT) enable.<br>0: disabled<br>1: HT interrupt enabled |
| 1 | TCIE | RW | 0 | Channel 2 transfer complete interrupt (TC) enable.<br>0: disabled<br>1: TC interrupt enabled |
| 0 | EN | RW | 0 | Channel 2 enable.<br>0: disabled<br>1: channel 1 enabled |

> Note (converter): "1: channel 1 enabled" is printed for channel 2 (copy error; channel 2 is meant). The same applies
> to [DMA_CCR3](#11411-dma-channel-3-configuration-register-dma_ccr3).

#### 11.4.8. DMA channel 2 number of data register (DMA_CNDTR2)

Address offset: 0x20, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:16 | Reserved | - | - | Reserved |
| 15:0 | NDT[15:0] | RW | 0 | Channel 2 number of data to transfer.<br>The number of data to transfer is 0 to 65535. This register can be written only while the channel is disabled (DMA_CCR2.EN=0). Once the channel is enabled, the register is read-only and shows the remaining number of bytes to transfer. The register value is decremented after each DMA transfer.<br>When the data transfer is complete, the register either becomes 0 or, when the channel is configured in circular mode, is reloaded automatically with the previously configured value.<br>When this register is 0, no data is transferred even if the DMA channel is enabled. |

#### 11.4.9. DMA channel 2 peripheral address register (DMA_CPAR2)

Address offset: 0x24, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:0 | PA[31:0] | RW | 0 | Channel 2 peripheral address.<br>Base address of the channel 2 peripheral data register, the source or destination of the data transfer.<br>When PSIZE=2'b01, bit PA[0] is not used; the access is automatically aligned to a half-word address.<br>When PSIZE=2'b10, bits PA[1:0] are not used; the access is automatically aligned to a word address. |

#### 11.4.10. DMA channel 2 memory address register (DMA_CMAR2)

Address offset: 0x28, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:0 | MA[31:0] | RW | 0 | Channel 2 memory address.<br>Channel 2 memory address, the source or destination of the data transfer.<br>When MSIZE=2'b01, bit MA[0] is not used; the access is automatically aligned to a half-word address.<br>When MSIZE=2'b10, bits MA[1:0] are not used; the access is automatically aligned to a word address. |

#### 11.4.11. DMA channel 3 configuration register (DMA_CCR3)

Address offset: 0x30, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:15 | Reserved | - | - | Reserved |
| 14 | MEM2MEM | RW | 0 | Channel 3 memory-to-memory mode.<br>0: disabled<br>1: memory-to-memory mode enabled |
| 13:12 | PL[1:0] | RW | 0 | Channel 3 priority level.<br>00: low<br>01: medium<br>10: high<br>11: very high |
| 11:10 | MSIZE[1:0] | RW | 0 | Channel 3 memory data size.<br>00: 8 bits<br>01: 16 bits<br>10: 32 bits<br>11: reserved |
| 9:8 | PSIZE[1:0] | RW | 0 | Channel 3 peripheral data size.<br>00: 8 bits<br>01: 16 bits<br>10: 32 bits<br>11: reserved |
| 7 | MINC | RW | 0 | Channel 3 memory increment mode.<br>0: disabled<br>1: memory increment mode enabled |
| 6 | PINC | RW | 0 | Channel 3 peripheral increment mode.<br>0: disabled<br>1: peripheral increment mode enabled |
| 5 | CIRC | RW | 0 | Channel 3 circular mode.<br>0: disabled<br>1: circular mode enabled |
| 4 | DIR | RW | 0 | Channel 3 data transfer direction.<br>0: read from peripheral<br>1: read from memory |
| 3 | TEIE | RW | 0 | Channel 3 transfer error interrupt (TE) enable.<br>0: disabled<br>1: TE interrupt enabled |
| 2 | HTIE | RW | 0 | Channel 3 half transfer interrupt (HT) enable.<br>0: disabled<br>1: HT interrupt enabled |
| 1 | TCIE | RW | 0 | Channel 3 transfer complete interrupt (TC) enable.<br>0: disabled<br>1: TC interrupt enabled |
| 0 | EN | RW | 0 | Channel 3 enable.<br>0: disabled<br>1: channel 1 enabled |

#### 11.4.12. DMA channel 3 number of data register (DMA_CNDTR3)

Address offset: 0x34, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:16 | Reserved | - | - | Reserved |
| 15:0 | NDT[15:0] | RW | 0 | Channel 3 number of data to transfer.<br>The number of data to transfer is 0 to 65535. This register can be written only while the channel is disabled (DMA_CCR3.EN=0). Once the channel is enabled, the register is read-only and shows the remaining number of bytes to transfer. The register value is decremented after each DMA transfer.<br>When the data transfer is complete, the register either becomes 0 or, when the channel is configured in circular mode, is reloaded automatically with the previously configured value.<br>When this register is 0, no data is transferred even if the DMA channel is enabled. |

#### 11.4.13. DMA channel 3 peripheral address register (DMA_CPAR3)

Address offset: 0x38, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:0 | PA[31:0] | RW | 0 | Channel 3 peripheral address.<br>Base address of the channel 3 peripheral data register, the source or destination of the data transfer.<br>When PSIZE=2'b01, bit PA[0] is not used; the access is automatically aligned to a half-word address.<br>When PSIZE=2'b10, bits PA[1:0] are not used; the access is automatically aligned to a word address. |

#### 11.4.14. DMA channel 3 memory address register (DMA_CMAR3)

Address offset: 0x3C, reset value: 0x0000 0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:0 | MA[31:0] | RW | 0 | Channel 3 memory address.<br>Channel 3 memory address, the source or destination of the data transfer.<br>When MSIZE=2'b01, bit MA[0] is not used; the access is automatically aligned to a half-word address.<br>When MSIZE=2'b10, bits MA[1:0] are not used; the access is automatically aligned to a word address. |

#### 11.4.15. DMA register map

*Table 11-4. DMA register map (converter's summary of the bit table)*

| Offset | Register | Fields | Reset value |
| --- | --- | --- | --- |
| 0x00 | DMA_ISR | 31:12 Res; 11 TEIF3, 10 HTIF3, 9 TCIF3, 8 GIF3, 7 TEIF2, 6 HTIF2, 5 TCIF2, 4 GIF2, 3 TEIF1, 2 HTIF1, 1 TCIF1, 0 GIF1 | 0 |
| 0x04 | DMA_IFCR | 31:12 Res; 11 CTEIF3, 10 CHTIF3, 9 CTCIF3, 8 CGIF3, 7 CTEIF2, 6 CHTIF2, 5 CTCIF2, 4 CGIF2, 3 CTEIF1, 2 CHTIF1, 1 CTCIF1, 0 CGIF1 | 0 |
| 0x08 | DMA_CCR1 | 31:15 Res; 14 MEM2MEM; 13:12 PL[1:0]; 11:10 MSIZE[1:0]; 9:8 PSIZE[9:8]; 7 MINC; 6 PINC; 5 CIRC; 4 DIR; 3 TEIE; 2 HTIE; 1 TCIE; 0 EN | 0 |
| 0x0C | DMA_CNDTR1 | 31:16 Res; 15:0 NDT[15:0] | 0 |
| 0x10 | DMA_CPAR1 | 31:0 PA[31:0] | 0x0000 0000 |
| 0x14 | DMA_CMAR1 | 31:0 MA[31:0] | 0x0000 0000 |
| 0x18 | Reserved | Res | |
| 0x1C | DMA_CCR2 | as DMA_CCR1 | 0 |
| 0x20 | DMA_CNDTR2 | 31:16 Res; 15:0 NDT[15:0] | 0 |
| 0x24 | DMA_CPAR2 | 31:0 PA[31:0] | 0x0000 0000 |
| 0x28 | DMA_CMAR2 | 31:0 MA[31:0] | 0x0000 0000 |
| 0x2C | Reserved | Res | |
| 0x30 | DMA_CCR3 | as DMA_CCR1 | 0 |
| 0x34 | DMA_CNDTR3 | 31:16 Res; 15:0 NDT[15:0] | 0 |
| 0x38 | DMA_CPAR3 | 31:0 PA[31:0] | 0x0000 0000 |
| 0x3C | DMA_CMAR3 | 31:0 MA[31:0] | 0x0000 0000 |

> Note (converter): the map names the PSIZE field "PSIZE[9:8]" (bits 9:8), as printed. The DMA channel registers are
> spaced 0x14 apart with a reserved word after each channel (0x18, 0x2C).

## 12. Interrupts and events

PDF pages 114-129. Summary (converter).

Sections: 12.1. Nested vectored interrupt controller (NVIC) (12.1.1. Main features, 12.1.2. SysTick calibration value
register, 12.1.3. Interrupt and exception vectors), 12.2. Extended interrupt/event controller (EXTI), 12.3. EXTI
registers (EXTI_RTSR, EXTI_FTSR, EXTI_SWIER, EXTI_PR, EXTI_EXTICR1 to 3, EXTI_IMR, EXTI_EMR, register map).

The NVIC has 32 maskable interrupt channels (not counting the 16 CPU exceptions) and 4 priority levels (2 priority
bits); the SysTick calibration value is 6000 (1 ms at a 6 MHz SysTick clock). Section 12.1.3 is the full vector table
with addresses from 0x0000 0000, so the vector table has 16 + 32 = 48 words (the 48 entries the APP in
[ANSA-1002](ansa-1002-py32f030-interrupt-vector-remapping-v1.0-zh.md) copies to SRAM). The EXTI manages up to 21
event lines (19 configurable, 2 direct) for wake-up from stop mode, with edge selection, software trigger, pending,
interrupt and event mask registers and the GPIO port selection of each line.

## 13. Cyclic redundancy check (CRC)

PDF pages 130-132. Summary (converter).

Sections: 13.1. Introduction, 13.2. CRC main features, 13.3. CRC functional description, 13.4. CRC registers (CRC_DR,
CRC_IDR, CRC_CR, register map).

The CRC unit computes a CRC-32 (Ethernet) with the polynomial 0x4C11DB7 over 32-bit input words, 4 AHB clocks per
word; one register is used for data input and result output, plus an 8-bit general-purpose register.

## 14. Analog-to-digital converter (ADC)

PDF pages 133-158. Summary (converter).

Sections: 14.1. Introduction, 14.2. ADC main features, 14.3. ADC functional description, 14.4. External trigger
conversion and trigger polarity (EXTSEL, EXTEN), 14.5. Data management, 14.6. Low-power features, 14.7. Analog
watchdog, 14.8. Temperature sensor and internal reference voltage, 14.9. ADC interrupts, 14.10. ADC registers
(ADC_ISR, ADC_IER, ADC_CR, ADC_CFGR1, ADC_CFGR2, ADC_SMPR, ADC_TR, ADC_CHSELR, ADC_DR, ADC_CCSR, ADC_CCR, register
map).

One 12-bit SAR ADC (resolution 12/10/8/6 bits, 1 us conversion at 12 bits) with 12 channels: 10 external (PA[7:0],
PB[1:0]), the temperature sensor and VREFINT. Single, continuous, scan and discontinuous modes, self-calibration,
programmable sampling time, DMA, software or hardware trigger (TIM1, TIM3, GPIO) and an analog watchdog.

## 15. Comparator (COMP)

PDF pages 159-166. Summary (converter).

Sections: 15.1. Introduction, 15.2. COMP main features, 15.3. COMP functional description, 15.4. COMP registers
(COMP1_CSR, COMP1_FR, COMP2_CSR, COMP2_FR, register map).

Two general-purpose comparators, COMP1 and COMP2, with selectable inputs (IO pins, VCC, temperature sensor, VREFINT and
1/4, 1/2, 3/4 of it), configurable hysteresis, speed/power and a digital filter. The output can go to an IO or to the
timers (OCREF_CLR, break) and can wake the chip from low-power modes.

## 16. LED controller

PDF pages 167-172. Summary (converter).

Sections: 16.1. LED introduction, 16.2. LED functional description, 16.3. LED registers (LED_CR, LED_PR, LED_TR,
LED_DR0 to LED_DR3, LED_IR, register map).

Drives 1 to 4 common-cathode 8-segment LED digits: segments SEG0 to SEG7 and four high-sink-current pins on port B
(20/40/60/80 mA configurable) as the digit commons, lighting one digit at a time with programmable prescaler and
on/off times.

## 17. Advanced-control timer (TIM1)

PDF pages 173-224. Summary (converter).

Sections: 17.1. TIM1 introduction, 17.2. TIM1 main features, 17.3. TIM1 functional description, 17.4. TIM1 register
description.

16-bit up/down/up-down auto-reload counter with a 16-bit prescaler, repetition counter, 4 channels (input capture,
output compare, edge- or center-aligned PWM, one-pulse), complementary outputs with programmable dead time, break
input, timer synchronisation, encoder and Hall sensor interfaces, interrupts and DMA requests.

## 18. General-purpose timer (TIM3)

PDF pages 225-268. Summary (converter).

Sections: 18.1. TIM3 introduction, 18.2. TIM3 main features, 18.3. TIM3 functional description, 18.4. TIM3 registers.

16-bit up/down/up-down auto-reload counter with a 16-bit prescaler and 4 independent channels (input capture, output
compare, PWM, one-pulse), synchronisation with other timers, encoder interface, interrupts and DMA requests.

## 19. General-purpose timer (TIM14)

PDF pages 269-285. Summary (converter).

Sections: 19.1. TIM14 introduction, 19.2. TIM14 main features, 19.3. TIM14 functional description, 19.4. TIM14
registers.

16-bit up-counting auto-reload timer with a 16-bit prescaler and one channel (input capture, output compare, PWM). Its
input can be remapped to internal clocks for clock calibration (see [8.5](#85-tim14-internal-and-external-clock-calibration)).

## 20. General-purpose timers (TIM16/17)

PDF pages 286-313. Summary (converter).

Sections: 20.1. TIM16/TIM17 main features, 20.2. TIM16/TIM17 functional description, 20.3. TIM16/TIM17 registers.

TIM16 and TIM17 are identical: 16-bit up-counting auto-reload counter, 16-bit prescaler, repetition counter, one
channel (input capture, output compare, edge-aligned PWM, one-pulse) with complementary output and dead time, break
input, interrupts and DMA.

## 21. Infrared interface (IRTIM)

PDF page 314. Summary (converter).

The IR interface combines TIM17 channel 1 (carrier) and TIM16 channel 1 (modulation envelope) into the IR_OUT pin for
remote control; a high sink current on PB9 is enabled by the I2C_PB9_FMP bit of SYSCFG_CFGR1.

## 22. Low-power timer (LPTIM)

PDF pages 315-321. Summary (converter).

Sections: 22.1. Introduction, 22.2. LPTIM main features, 22.3. LPTIM functional description, 22.4. LPTIM low-power
modes, 22.5. LPTIM interrupts, 22.6. LPTIM registers (LPTIM_ISR, LPTIM_ICR, LPTIM_IER, LPTIM_CFGR, LPTIM_CR, LPTIM_ARR,
LPTIM_CNT, register map).

16-bit up-counter with a 3-bit prescaler (divide by 1 to 128), clock from LSE, LSI or APB clock, 16-bit auto-reload
register and single (one-shot) mode; it can wake the system from low-power modes.

> Note (converter): the clock source list includes LSE, but [ANSA-1001 1.3.1](ansa-1001-py32f030-application-guide-v1.2-zh.md#131-lptim-clock-source)
> says the LPTIM internal clock source cannot be LSE.

## 23. Independent watchdog (IWDG)

PDF pages 322-325. Summary (converter).

Sections: 23.1. Introduction, 23.2. IWDG main features, 23.3. IWDG functional description, 23.4. IWDG registers
(IWDG_KR, IWDG_PR, IWDG_RLR, IWDG_SR, register map).

Free-running down-counter clocked by the LSI (works in stop mode); resets the system when the counter reaches 0.
Configured through the key, prescaler and reload registers; it can be started by hardware (option bytes) or software.

## 24. Window watchdog (WWDG)

PDF pages 326-330. Summary (converter).

Sections: 24.1. Introduction, 24.2. WWDG main features, 24.3. WWDG functional description, 24.4. WWDG registers
(WWDG_CR, WWDG_CFR, WWDG_SR, register map).

7-bit down-counter clocked from the divided APB clock; it resets the chip when T6 is cleared or when it is refreshed
outside the programmed window, with an early wake-up interrupt.

## 25. Real-time clock (RTC)

PDF pages 331-341. Summary (converter).

Sections: 25.1. Introduction, 25.2. RTC main features, 25.3. RTC functional description, 25.4. RTC registers (RTC_CRH,
RTC_CRL, RTC_PRLH, RTC_PRLL, RTC_DIVH, RTC_DIVL, RTC_CNTH, RTC_CNTL, RTC_ALRH, RTC_ALRL, BKP_RTCCR, register map).

A 32-bit programmable counter with a prescaler of up to 2^20, clocked from HSE/128, LSE or LSI, with alarm, second
and overflow interrupts and a calibration register. PCLK must be more than four times faster than the RTC clock.

> Note (converter): the prescaler maximum is printed "220"; 2^20 is meant.

## 26. I2C interface

PDF pages 342-360. Summary (converter).

Sections: 26.1. Introduction, 26.2. I2C main features, 26.3. I2C functional description, 26.4. I2C interrupts, 26.5.
I2C registers (I2C_CR1, I2C_CR2, I2C_OAR1, I2C_DR, I2C_SR1, I2C_SR2, I2C_CCR, I2C_TRISE, register map).

Multi-master I2C, master and slave, standard mode (up to 100 kHz) and fast mode (up to 400 kHz), 7-bit addressing,
clock generation, start/stop generation, programmable slave address, DMA support.

## 27. Universal synchronous asynchronous receiver transmitter (USART)

### 27.1. Introduction

The universal synchronous asynchronous receiver transmitter (USART) offers a flexible way to exchange full-duplex
data with external devices that use the industry-standard NRZ asynchronous serial data format. The USART uses a
fractional baud rate generator, which gives a wide range of baud rates.

It supports synchronous one-way communication and half-duplex single-wire communication. It also allows
multiprocessor communication.

High-speed data communication is possible by using DMA with a multibuffer configuration.

### 27.2. USART main features

- Full-duplex asynchronous communication
- NRZ standard format
- Configurable oversampling by 16 or by 8, for flexibility between speed and clock tolerance
- Programmable baud rate shared by transmit and receive, up to 4.5 Mbit/s
- Automatic baud rate detection
- Programmable data length of 8 or 9 bits
- Configurable stop bits (1 or 2 bits)
- Synchronous mode and clock output for synchronous communication
- Single-wire half-duplex communication
- Separate transmitter and receiver enable bits
- Hardware flow control
- Transmit/receive bytes buffered by DMA
- Detection flags
  - Receive buffer full
  - Transmit buffer empty
  - Transmission complete
- Parity control
  - Transmits the parity bit
  - Checks the parity of received data
- Interrupt sources with flags
  - CTS change
  - Transmit register empty
  - Transmission complete
  - Receive data register full
  - Bus idle detected
  - Overrun error
  - Framing error
  - Noise operation
  - Detection error
- Multiprocessor communication
  - Enters mute mode if the address does not match
  - Wake-up from mute mode: by idle line detection and address mark detection

### 27.3. USART functional description

The USART interface connects to other devices through three pins. Any USART bidirectional communication needs at
least two pins: receive data input (RX) and transmit data output (TX).

RX: serial receive data input. Oversampling is used to tell data from noise and so recover the data.

TX: transmit data output. When the transmitter is disabled, the output pin returns to its I/O port configuration.
When the transmitter is enabled and is not sending data, the TX pin is high. In single-wire mode this I/O is used both
to transmit and to receive data.

- The bus must be idle before transmission or reception
- One start bit
- One data word (8 or 9 bits), least significant bit first
- 1 or 2 stop bits, which mark the end of the data frame
- Fractional baud rate generator: 12-bit integer and 4-bit fraction
- One status register (USART_SR)
- Data register (USART_DR)
- One baud rate register (USART_BRR), 12-bit integer and 4-bit fraction

In synchronous mode the following pin is needed:

CK: transmitter clock output. This pin outputs the clock for synchronous transfer (there are no clock pulses on the
start bit and the stop bit; optionally, under software control, a clock pulse can be sent on the last data bit). Data
can be received synchronously on RX. This can be used to control external devices with shift registers (for example
an LCD driver). Clock phase and polarity are programmable by software.

The following pins are needed in hardware flow control mode:

- nCTS: clear to send; when high, blocks the next data transmission at the end of the current transfer.
- nRTS: request to send; when low, shows that the USART is ready to receive data.

![USART block diagram](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-362-0.png)
![USART baud rate generation](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-362-3.png)

*Figure 27-1. USART block diagram: data register DR (transmit data register TDR and receive data register RDR, written
or read by CPU or DMA), transmit and receive shift registers, IrDA SIR ENDEC block, GTPR (GT, PSC), CK control, control
bits of CR1/CR2/CR3, hardware flow controller (RTS, CTS), transmit control, wake-up unit, receiver control, SR flags
and USART interrupt control (first image); the conventional baud rate generation: fPCLKx (x=1,2) divided by /16 and
/USARTDIV, set by USART_BRR (DIV_Mantissa bits 15:4, DIV_Fraction bits 3:0), feeding the transmit rate control (TE)
and receiver rate control (RE) (second image).*

> Note (converter): the figure is stored as two image parts; the text labels are vector text in the PDF. The block
> diagram shows an IrDA SIR ENDEC block and SCEN, NACK, IRLP, IREN, LINE bits that the PY32F030 USART registers do not
> have (see [27.5](#275-usart-registers)); printed as such. "USART INTREEUPT CONTROL" is printed so.

#### 27.3.1. USART characteristics

The word length is selected as 8 or 9 bits by programming the M bit in the USART_CR1 register. The TX pin is low
during the start bit and high during the stop bit.

An idle character is a whole data frame made only of '1', followed by the start bit of the next frame containing data
(the number of '1' bits includes the stop bits).

A break character is a whole frame period of '0' received (including the stop bit period, which is also '0'). At the
end of the break character, the transmitter inserts 1 or 2 stop bits ('1') to acknowledge the start bit.

Transmission and reception are driven by a common baud rate generator; the clock for each is generated when the
transmitter and receiver enable bits are set.

![Word length programming](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-363-0.png)

*Figure 27-2. Word length programming: 9-bit word length (M bit set) and 8-bit word length (M bit reset), 1 stop bit
each, with data frame, clock, idle frame and break frame; "** LBCL bit controls last data clock pulse".*

#### 27.3.2. Transmitter

The transmitter sends 8-bit or 9-bit data words depending on the M bit. When the transmit enable bit (TE) is set, the
data in the transmit shift register is output on the TX pin and the corresponding clock pulses are output on the CK
pin.

##### 27.3.2.1. Character transmission

During a USART transmission, the least significant bit of the data is shifted out first on the TX pin. In this mode
the USART_DR register is a buffer between the internal bus and the transmit shift register.

Each character is preceded by a low start bit and followed by a configurable number of stop bits. The USART supports
these stop bit configurations: 1 and 2 stop bits.

Notes:

- The TE bit must not be reset during a data transfer, otherwise the data on the TX pin is corrupted because the baud
  rate counter stops counting. The data being transferred is lost.
- An idle frame is sent after the TE bit is enabled.

##### 27.3.2.2. Configurable stop bits

The number of stop bits sent with each character is programmed with bits 13 and 12 of control register 2.

1) 1 stop bit: the default number of stop bits.
2) 2 stop bits: usable in normal USART mode, single-wire mode and modem mode.

An idle frame includes the stop bits.

A break frame is 10 low bits followed by the stop bits (when m=0), or 11 low bits followed by the stop bits (when
m=1). Longer break frames (longer than 10 or 11 bits) cannot be sent.

![Configurable stop bits](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-364-0.png)

*Figure 27-3. Configurable stop bits: a) 1 stop bit, b) 2 stop bits.*

> Note (converter): the text says bits 13 and 12 of USART_CR2, but in [USART_CR2](#2755-control-register-2-usart_cr2)
> only bit 13 is STOP and bit 12 is reserved.

Configuration steps:

1) Activate the USART by setting the UE bit in the USART_CR1 register.
2) Program the M bit in USART_CR1 to define the word length.
3) Program the number of stop bits in USART_CR2.
4) If multibuffer communication is used, set the DMA enable bit (DMAT) in USART_CR3. Configure the DMA registers as
   described for multibuffer communication.
5) Select the required baud rate with the USART_BRR register.
6) Set the TE bit in USART_CR1 to send an idle frame as the first transmission.
7) Write the data to send into the USART_DR register (this clears the TXE bit). With a single buffer, repeat step 7
   for each data item to send.
8) After the last data word has been written to USART_DR, wait until TC=1, which shows that the transmission of the
   last frame has ended. Before the USART is disabled or the chip enters stop mode, the end of transmission must be
   confirmed so that the last transmission is not corrupted.

##### 27.3.2.3. Single-byte communication

The TXE bit is always cleared by a write to the data register. The TXE bit is set by hardware and shows that:

- the data has been moved from TDR to the shift register and the transmission has started;
- the TDR register is empty;
- the next data can be written to the USART_DR register without overwriting the previous data.

This flag generates an interrupt if the TXEIE bit is set.

If the USART is transmitting at that moment, a write to USART_DR stores the data in the TDR register; it is copied to
the shift register at the end of the current transmission.

If the USART is not transmitting at that moment (idle), a write to USART_DR places the data directly in the shift
register, the transmission starts and the TXE bit is set immediately.

When a frame has been sent (after the stop bit) and the TXE bit is set, the TC bit is set; an interrupt is generated
if the TCIE bit in USART_CR1 is set.

After the last data word has been written to USART_DR, wait until TC=1 before disabling the USART module or putting
the microcontroller into a low-power mode (see the figure below).

The TC bit is cleared by this software sequence:

1. Read the USART_SR register once;
2. Write the USART_DR register once.

Note: the TC bit can also be cleared by writing '0' to it in software. This way of clearing is recommended only in
multibuffer communication mode.

![TC/TXE behaviour when transmitting](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-365-0.png)

*Figure 27-4. TC/TXE behavior when transmitting: idle preamble then frames 1 to 3 on the TX line; TXE set by hardware
and cleared by software, TC set only after the last frame when TXE=1; the software waits until TXE=1 before writing
F1, F2, F3 into DR and waits until TC=1 at the end.*

##### 27.3.2.4. Break character

Setting SBK sends a break character. The break frame length depends on the M bit. If SBK=1 is set, a break character
is sent on the TX line after the current data transmission. SBK is reset by hardware when the break character has been
sent (during the stop bit of the break character). The USART inserts a logic '1' at the end of the last break frame so
that the start bit of the next frame is recognised.

Note: if software resets the SBK bit before the break frame transmission has started, the break character is not
sent. To send two consecutive break frames, set the SBK bit after the stop bit of the previous break character.

##### 27.3.2.5. Idle character

Setting TE makes the USART send an idle frame before the first data frame.

#### 27.3.3. Receiver

The USART receives 8-bit or 9-bit data words depending on the M bit of USART_CR1.

##### 27.3.3.1. Start bit detection

In the USART, a start bit is detected when a specific sample sequence is recognised. The sequence is: 1 1 1 0 X 0 X 0
X 0 0 0 0

![Start bit detection](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-366-0.png)

*Figure 27-5. Start bit detection: RX state idle then start bit; ideal and real sample clocks (16 samples per bit);
falling edge detection on 1 1 1 0, then at least 2 of the 3 samples at 0 on samples 3, 5, 7 and on samples 8, 9, 10;
7/16, 6/16 and one bit time marked.*

If the sequence is not complete, the receiver leaves start bit detection and returns to idle (no flag set) to wait for
a falling edge. If all 3 samples are '0' (the first sampling on bits 3, 5, 7 and the second sampling on bits 8, 9, 10
are all '0'), the start bit is confirmed; RXNE is then set and an interrupt is generated if RXNEIE=1.

If only 2 of the 3 samples are '0' in both samplings (samples 3, 5, 7 and samples 8, 9, 10), the start bit is still
valid but the NE noise flag is set. If this condition is not met, start bit detection is aborted and the receiver
returns to idle (no flag set).

If only 2 of the 3 samples are '0' in one sampling (samples 3, 5, 7 or samples 8, 9, 10), the start bit is still valid
but the NE noise flag is set.

> Note (converter): "this sets RXNE" on start bit confirmation is printed so; RXNE is set when the whole character has
> been received ([27.3.3.2](#27332-character-reception)).

##### 27.3.3.2. Character reception

During a USART reception, the least significant bit of the data is shifted in first from the RX pin. In this mode the
USART_DR register is a buffer between the internal bus and the receive shift register.

Configuration steps:

1. Activate the USART by setting UE in the USART_CR1 register.
2. Program the M bit in USART_CR1 to define the word length.
3. Program the number of stop bits in USART_CR2.
4. If multibuffer communication is needed, set the DMA enable bit (DMAR) in USART_CR3. Configure the DMA registers as
   required for multibuffer communication.
5. Select the required baud rate with the baud rate register USART_BRR.
6. Set the RE bit in USART_CR1. This activates the receiver, which starts looking for a start bit.

When a character is received:

- The RXNE bit is set. It shows that the content of the shift register has been moved to RDR. In other words, data has
  been received and can be read (together with its error flags).
- An interrupt is generated if the RXNEIE bit is set.
- The error flags are set if a framing error, noise or an overrun error was detected during reception.
- In multibuffer communication, RXNE is set after each byte received and is cleared by the DMA read of the data
  register.
- In single-buffer mode, RXNE is cleared by a software read of the USART_DR register. The RXNE flag can also be cleared
  by writing 0 to it. RXNE must be cleared before the end of the reception of the next character to avoid an overrun
  error.

Note: the RE bit must not be reset while data is being received. If RE is cleared during a reception, the byte being
received is lost.

##### 27.3.3.3. Break character

When a break frame is received, the USART handles it like a framing error.

##### 27.3.3.4. Idle character

When an idle frame is detected, it is handled like a normal received data frame, but an interrupt is generated if the
IDLEIE bit is set.

##### 27.3.3.5. Overrun error

An overrun error occurs when a character is received while RXNE has not been reset. Data can be moved from the shift
register to the RDR register only after the RXNE bit has been cleared. The RXNE flag is set after each byte received.
An overrun error occurs if RXNE is still set when the next data has been received or when the previous DMA request has
not been served.

When an overrun error occurs:

- The ORE bit is set.
- The RDR content is not lost. Reading USART_DR still gives the previous data.
- The previous content of the shift register is overwritten. All data received after that is lost.
- An interrupt is generated if the RXNEIE bit is set, or if both the EIE and DMAR bits are set.
- The ORE bit is reset by a read of USART_SR followed by a read of USART_DR.

Note: when ORE is set, at least 1 data item has been lost. There are two cases:

- If RXNE=1, the last valid data is still in the receive register RDR and can be read.
- If RXNE=0, the last valid data has already been read and there is nothing left in RDR. This can happen when new
  (that is, the lost) data is received while the last valid data in RDR is being read. It can also happen when new
  data is received during the read sequence (between the read access to USART_SR and the read access to USART_DR).

##### 27.3.3.6. Noise error

Oversampling (except in synchronous mode) is used to recover data by telling valid input data from noise.

![Data sampling for noise detection](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-367-0.png)

*Figure 27-6. Data sampling for noise detection: RX line, sample clock 1 to 16, sampled values at samples 8, 9, 10;
7/16, 6/16 and one bit time marked.*

*Table 27-1. Data sampling for noise detection*

| Sampled value | NE status | Received bit value | Data validity |
| --- | --- | --- | --- |
| 000 | 0 | 0 | Valid |
| 001 | 1 | 0 | Not Valid |
| 010 | 1 | 0 | Not Valid |
| 011 | 1 | 1 | Not Valid |
| 100 | 1 | 0 | Not Valid |
| 101 | 1 | 1 | Not Valid |
| 110 | 1 | 1 | Not Valid |
| 111 | 0 | 1 | Valid |

When noise is detected in a received frame:

- The NE flag is set on the rising edge of the RXNE bit.
- The invalid data is moved from the shift register to the USART_DR register.
- In single-byte communication no interrupt is generated. However, because the NE flag and the RXNE flag are set at the
  same time, RXNE generates an interrupt. In multibuffer communication, an interrupt is generated if the EIE bit in the
  USART_CR3 register is set.

Reading USART_SR and then USART_DR clears the NE flag.

##### 27.3.3.7. Framing error

A framing error is detected when:

The stop bit is not recognised at the expected time, because of a loss of synchronisation or a lot of noise.

When a framing error is detected:

- The FE bit is set by hardware.
- The invalid data is moved from the shift register to the USART_DR register.
- In single-byte communication no interrupt is generated. However, this bit is set together with the RXNE bit, which
  generates an interrupt. In multibuffer communication, an interrupt is generated if the EIE bit in the USART_CR3
  register is set.

The FE bit is reset by a read of USART_SR followed by a read of USART_DR.

##### 27.3.3.8. Configurable stop bits during reception

The number of stop bits to be received is configured with the control bits of control register 2; in normal mode it is
1 or 2.

- 1 stop bit: the 1 stop bit is sampled at the 8th, 9th and 10th samples.
- 2 stop bits: the 2 stop bits are sampled at the 8th, 9th and 10th samples of the first stop bit. If a framing error
  is detected during the first stop bit, the framing error flag is set. The second stop bit is not checked for a
  framing error. The RXNE flag is set at the end of the first stop bit.

#### 27.3.4. Fractional baud rate generation

The baud rates of the receiver and the transmitter are both set by the integer and fraction values programmed in
USARTDIV.

Tx / Rx baud rate = fCK / (16 * USARTDIV)

Here fCK is the clock of the peripheral; USARTDIV is an unsigned fixed-point number. This 12-bit value is set in the
USART_BRR register.

Note: after USART_BRR has been written, the baud rate counter is replaced by the new value of the baud rate register.
Therefore, do not change the baud rate register value while communication is in progress.

How to get USARTDIV from the USART_BRR register value:

Example 1:

If DIV_Mantissa = 27, DIV_Fraction = 12 (USART_BRR=0x1BC),

then:

Mantissa (USARTDIV) = 27
Fraction (USARTDIV) = 12/16 = 0.75
So USARTDIV = 27.75

Example 2:

USARTDIV = 25.62 is required,

so:

DIV_Fraction = 16*0.62 = 9.92
The nearest integer is: 10 = 0x0A
DIV_Mantissa = mantissa (25.620) = 25 = 0x19
Then USART_BRR = 0x19A

Example 3:

USARTDIV = 50.99 is required,

so:

DIV_Fraction = 16*0.99 = 15.84
The nearest integer is: 16 = 0x10 => DIV_frac[3:0] overflows => the carry must be added to the fraction part
DIV_Mantissa = mantissa (50.990 + carry) = 51 = 0x33
Then: USART_BRR = 0x330, USARTDIV=51

> Note (converter): in example 3 the carry is added to the mantissa, not to the fraction part as printed.

| No. | Baud rate (Kbps) | Actual (FPCLK=36MHz) | Value in baud rate register (FPCLK=36MHz) | Error (%) (FPCLK=36MHz) | Actual (FPCLK=72MHz) | Value in baud rate register (FPCLK=72MHz) | Error (%) (FPCLK=72MHz) |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 2.4 | 2.400 | 937.5 | 0% | 2.4 | 1875 | 0% |
| 2 | 9.6 | 9.600 | 234.375 | 0% | 9.6 | 468.75 | 0% |
| 3 | 19.2 | 19.2 | 117.1875 | 0% | 19.2 | 234.375 | 0% |
| 4 | 57.6 | 57.6 | 39.0625 | 0% | 57.6 | 78.125 | 0% |
| 5 | 115.2 | 115.384 | 19.5 | 0.15% | 115.2 | 39.0625 | 0% |
| 6 | 230.4 | 230.769 | 9.75 | 0.16% | 230.769 | 19.5 | 0.16% |
| 7 | 460.8 | 461.538 | 4.875 | 0.16% | 461.538 | 9.75 | 0.16% |
| 8 | 921.6 | 923.076 | 2.4375 | 0.16% | 923.076 | 4.875 | 0.16% |
| 9 | 2250 | 2250 | 1 | 0% | 2250 | 2 | 0% |
| 10 | 4500 | Impossible | Impossible | Impossible | 4500 | 1 | 0% |

Note: the lower the CPU clock frequency, the lower the error for a given baud rate. The upper limit of the achievable
baud rate can be derived from these data.

> Note (converter): the table has no caption in the PDF. Its clock frequencies (36 MHz, 72 MHz) are above the 48 MHz
> maximum of the PY32F030; the table is printed as such.

#### 27.3.5. USART receiver tolerance

The USART asynchronous receiver works correctly only if the total clock system deviation is smaller than the tolerance
of the USART asynchronous receiver. The factors that contribute to the deviation are:

- DTRA: deviation due to the transmitter error (including the deviation of the transmitter oscillator)
- DQUANT: error due to the rounding of the baud rate in the receiver
- DREC: deviation of the receiver oscillator
- DTCL: deviation due to the transmission line (usually caused by the difference between the low-to-high and the
  high-to-low transition timing of the transceivers)

The condition is: DTRA + DQUANT + DREC + DTCL < USART receiver tolerance.

For normal data reception, the USART receiver tolerance equals the maximum tolerated deviation and depends on:

- the 10-bit or 11-bit character length defined by the M bit of the USART_CR1 register
- whether fractional baud rate generation is used

*Table 27-2. USART receiver tolerance when DIV_Fraction is 0*

| M bit | NF is an error | NF is don't care |
| --- | --- | --- |
| 0 | 3.75% | 4.375% |
| 1 | 3.41% | 3.97% |

*Table 27-3. USART receiver tolerance when DIV_Fraction is not 0*

| M bit | NF is an error | NF is don't care |
| --- | --- | --- |
| 0 | 3.33% | 3.88% |
| 1 | 3.03% | 3.53% |

#### 27.3.6. USART automatic baud rate detection

The USART can detect and automatically set the value of the USARTx_BRR register from the reception of one character.
Automatic baud rate detection is useful when:

1) the communication speed of the system is not known in advance;
2) the system uses a clock source of relatively low accuracy; this mechanism gives the correct baud rate without
   measuring the clock deviation.

The clock source frequency must be compatible with the expected communication speed (oversampling by 16 must be
selected, and the baud rate must be between fCK/65535 and fCK/16).

Before automatic baud rate detection is activated, the automatic baud rate detection mode must be selected (with the
ABRMOD[1:0] bits of the USARTx_CR3 register). There are several modes, based on different character patterns.

In these automatic baud rate modes, the baud rate is measured several times during the synchronisation data reception,
and each measurement is compared with the previous one.

The modes are:

- MODE 0: any character starting with a 1 bit. In this case the USART measures the width of the start bit (falling
  edge to rising edge).
- MODE 1: any character starting with a 10xx bit pattern. In this case the USART measures the width of the start bit
  and the first data bit. The measurement is taken from falling edge to falling edge, for better accuracy with slowly
  rising signals.

In parallel, another check is made on each RX transition. If the transitions on RX are not sufficiently synchronised
with the receiver (the receiver baud rate computed from bit 0), an error is generated.

Before automatic baud rate detection is activated, the USARTx_BRR register must be initialised by writing a non-zero
baud rate value.

Automatic baud rate detection is activated by setting the ABREN bit of the USARTx_CR3 register. The USART then waits
for the first character on RX. Completion of the automatic baud rate detection is shown by the ABRF flag of the
USARTx_ISR register being set. If the line is noisy, correct automatic baud rate detection cannot be guaranteed. In
that case the BRR value may be corrupted and the ABRE error flag is set. An ABRE error also occurs if the
communication speed is not compatible with the automatic baud rate detection range (bit width not between 16 and
65535 clock cycles @ oversampling by 16).

The RXNE interrupt shows the completion of the operation. At any later time, automatic baud rate detection can be
started again by resetting the ABRF flag (by writing 0).

Note: if UE is cleared during automatic baud rate detection, the BRR value may be corrupted.

> Note (converter): "starting with a 1 bit" (MODE 0) is printed so ("以 1 开始的字符"). The PY32F030 has no USARTx_ISR
> register; ABRF is bit 10 of [USART_SR](#2751-status-register-usart_sr), and its bit table says it is cleared by
> writing 1 to ABRRQ, not by writing 0 to ABRF.

#### 27.3.7. Multiprocessor communication

Multiprocessor communication is possible with the USART (several USARTs connected in a network). For example, one
USART device can be the master, with its TX output connected to the RX inputs of the other USART slave devices; the TX
outputs of the slave devices are logically ANDed together and connected to the RX input of the master.

In a multiprocessor configuration it is usually desirable that only the addressed receiver is activated to receive the
following data, to reduce the redundant USART service overhead caused by the non-addressed receivers.

The non-addressed devices can be put into mute mode with the mute function. In mute mode:

- No receive status bit can be set.
- All receive interrupts are disabled.
- The RWU bit in the USARTx_CR1 register is set to 1. RWU can be controlled automatically by hardware or written by
  software under certain conditions.

Depending on the WAKE bit in the USARTx_CR1 register, the USARTx enters or leaves mute mode in one of two ways:

- If the WAKE bit is reset: idle line detection.
- If the WAKE bit is set: address mark detection.

##### 27.3.7.1. Idle line detection (WAKE=0)

The USART enters mute mode when 1 is written to the RWU bit. It wakes up when an idle frame is detected. RWU is then
cleared by hardware, but the IDLE bit in the USART_SR register is not set. RWU can also be written to 0 by software.
The figure below shows an example of entering and leaving mute mode with idle line detection.

![Mute mode using idle line detection](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-371-0.png)

*Figure 27-7. Mute mode using idle line detection: RWU written to 1 after data 2, mute mode until an idle frame is
detected after data 4, then normal mode with RXNE for data 5 and data 6.*

##### 27.3.7.2. Address mark detection (WAKE=1)

In this mode a byte is an address if its MSB is 1, otherwise it is data. In an address byte, the address of the target
receiver is in the 4 LSBs. The receiver compares this 4-bit address with its own address, which is programmed in ADD
of the USART_CR2 register.

If the received byte does not match its programmed address, the USART enters mute mode. Hardware then sets the RWU
bit.

Receiving that byte neither sets the RXNE flag nor generates an interrupt or a DMA request, because the USART is
already in mute mode.

When the received byte matches the address programmed in the receiver, the USART leaves mute mode. The RWU bit is then
cleared and the following bytes are received normally. Receiving this matching address byte sets the RXNE bit,
because the RWU bit has been cleared.

The RWU bit can be written to 0 or 1 when the receive buffer contains no data (RXNE=0 in USART_SR). Otherwise the
write is ignored. The figure below shows an example of entering and leaving mute mode with address mark detection.

![Mute mode using address mark detection](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-371-1.png)

*Figure 27-8. Mute mode using address mark detection; in this example the current address of the receiver is 1
(programmed in the USART_CR2 register): RWU written to 1 (RXNE was cleared), Addr=0 is a non-matching address (mute
mode), Addr=1 is the matching address (normal mode, RXNE for Addr=1, data 3, data 4), Addr=2 is a non-matching
address (mute mode).*

##### 27.3.7.3. Parity control

Parity control (generation of a parity bit on transmission and parity check on reception) is enabled by setting the
PCE bit in the USART_CR1 register. Depending on the frame length defined by the M bit, the possible USART frame
formats are listed in the table below.

*Table 27-4. Frame formats*

| M bit | PCE bit | USART frame |
| --- | --- | --- |
| 0 | 0 | SB—8 bit data—STB |
| 0 | 1 | SB—7 bit data—PB—STB |
| 1 | 0 | SB—9 bit data—STB |
| 1 | 1 | SB—8 bit data—PB—STB |

> Note (converter): the third column header is printed truncated as "USART fram". SB = start bit, PB = parity bit,
> STB = stop bit.

When a device is woken up by an address mark, the address match considers only the MSB of the data, not the parity bit
(the MSB is the last data bit sent, followed by the parity bit or the stop bit).

##### 27.3.7.4. Even parity

The parity bit makes the number of '1' in the 7 or 8 LSBs of the frame data plus the parity bit even.

For example: data=00110101, which has 4 '1'; if even parity is selected (PS=0 in USARTx_CR1), the parity bit is '0'.

##### 27.3.7.5. Odd parity

This parity bit makes the number of '1' in the 7 or 8 LSBs of the frame data plus the parity bit odd.

For example: data=00110101, which has 4 '1'; if odd parity is selected (PS=1 in USARTx_CR1), the parity bit is '1'.

##### 27.3.7.6. Transfer mode

If the PCE bit of USARTx_CR1 is set, the MSB of the data written to the data register is replaced by the parity bit
before it is sent (an even number of '1' if even parity is selected, an odd number of '1' if odd parity is selected).
If the parity check fails, the PE flag in the USART_SR register is set to '1', and an interrupt is generated if PEIE
in the USART_CR1 register was set beforehand.

#### 27.3.8. USART synchronous mode

Synchronous mode is selected by writing 1 to the CLKEN bit of the USART_CR2 register. In synchronous mode the
following bit must be kept cleared:

- the HDSEL bit in the USART_CR3 register

The USART lets the user control a bidirectional synchronous serial communication in master mode. The CK pin is the
output of the USART transmitter clock. No clock pulses are sent on the CK pin during the start bit and the stop bit.
Depending on the LBCL bit in the USART_CR2 register, a clock pulse is or is not generated during the last valid data
bit. The CPOL bit in USART_CR2 selects the clock polarity, and the CPHA bit in USART_CR2 selects the phase of the
external clock.

During bus idle, before the actual data arrives and while a break character is sent, the external CK clock is not
active.

In synchronous mode the USART transmitter works exactly as in asynchronous mode. But because CK is synchronised with
TX (according to CPOL and CPHA), the data on TX is sent synchronously with CK.

In synchronous mode the USART receiver works differently from asynchronous mode. If RE=1, the data is sampled on CK
(on the rising or falling edge, according to CPOL and CPHA), without any oversampling. The setup time and hold time
must be respected (they depend on the baud rate: 1/16 bit time).

Notes:

- The CK pin works together with the TX pin. The clock is therefore provided only when the transmitter is enabled
  (TE=1) and data is being sent (data written to the USART_DR register). This means that synchronous data cannot be
  received without sending data.
- LBCL, CPOL and CPHA must be configured while both the transmitter and the receiver are disabled; these bits must not
  be changed while the transmitter or the receiver is enabled.
- It is recommended to set TE and RE in the same instruction, to reduce the setup and hold time of the receiver.
- The USART supports master mode only: it cannot receive or send data with an input clock from another device (CK is
  always an output).

![USART synchronous transmission example](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-373-0.png)

*Figure 27-9. USART synchronous transmission example: USART RX to "Data out", TX to "Data in" and CK to "clock" of a
synchronous device (e.g. slave SPI).*

![USART data clock timing, M=0](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-373-1.png)

*Figure 27-10. USART data clock timing example (M=0): idle or preceding transmission, start, 8 data bits (M=0), stop;
clock for CPOL=0/1 and CPHA=0/1, data on TX (from master) and on RX (from slave), bits 0 (LSB) to 7 (MSB), capture
strobe; "LBCL bit controls last data clock pulse".*

![USART data clock timing, M=1](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-373-2.png)

*Figure 27-11. USART data clock timing example (M=1): the same with 9 data bits, bits 0 (LSB) to 8 (MSB).*

> Note (converter): Figures 27-10 and 27-11 are partly raster and partly vector; the images hold only the waveforms,
> the signal names listed in the captions are vector text. Inside Figure 27-11 the label is printed "M=0(9 data
> bits)"; M=1 is meant.

![RX data setup/hold time](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-374-0.png)

*Figure 27-12. RX data setup/hold time: CK (capture strobe on CK rising edge in this example), data on RX (from
slave); tSETUP = tHOLD = 1/16 bit time.*

#### 27.3.9. Single-wire half-duplex communication

Single-wire half-duplex mode is selected with the HDSEL bit of the USARTx_CR3 register. In this mode the following bit
must be kept cleared:

- the CLKEN bit of the USARTx_CR2 register

The USART can be configured to follow a single-wire half-duplex protocol. In single-wire half-duplex mode the TX and RX
pins are connected internally. Half-duplex or full-duplex communication is selected with the control bit "HALF DUPLEX
SEL" (HDSEL bit in USARTx_CR3).

When HDSEL is '1':

- RX is no longer used.
- TX is always released when no data is being transmitted. It therefore acts as a standard I/O in idle or receive
  state. This means that the I/O must be configured as floating input (or open-drain output high) when it is not
  driven by the USART.

Apart from this, communication is similar to normal USART mode. Conflicts on the line must be managed by software (for
example with a central arbiter). In particular, transmission is never blocked by hardware: as soon as data is written
to the data register while the TE bit is set, the transmission continues.

#### 27.3.10. Continuous communication using DMA

The USART can communicate continuously using DMA. The DMA requests for the Rx buffer and the Tx buffer are generated
separately.

##### 27.3.10.1. Transmission using DMA

DMA transmission is enabled by setting the DMAT bit in the USART_CR3 register. When the TXE bit is set to '1', the DMA
moves data from the specified SRAM area to the USART_DR register. The steps to assign a DMA channel to USART
transmission are (x is the channel number):

1) In the DMA control registers, configure the USART_DR register address as the DMA transfer destination. After each
   TXE event the data is moved to this address.
2) In the DMA control registers, configure the memory address as the DMA transfer source. After each TXE event the data
   is read from this memory area and moved to the USART_DR register.
3) Configure the total number of bytes to transfer in the DMA control register.
4) Configure the channel priority in the DMA registers.
5) Configure the DMA interrupt to be generated at half or full transfer, as the application requires.
6) Clear the TC bit by writing 0.
7) Activate the channel in the DMA registers.

When the amount of data set in the DMA controller has been transferred, the DMA controller generates an interrupt on
the interrupt vector of that DMA channel.

In transmit mode, when the DMA has transferred all the data to send, the DMA controller sets the TCIF flag of the
DMA_ISR register; monitoring the TC flag of the USARTx_SR register confirms whether the USART communication has ended,
which avoids corrupting the last transmission before the USART is disabled or stop mode is entered. Software must
first wait for TXE=1 and then for TC=1.

![Transmission using DMA](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-375-0.png)

*Figure 27-13. Transmission using DMA: software configures the DMA to send 3 data and enables the USART; the DMA writes
F1, F2, F3 into USART_DR (TXE set by hardware, cleared by DMA read); the DMA transfer is complete (TCIF=1 in DMA_ISR)
and a further DMA request is ignored by the DMA because the DMA transfer is complete; TC set by hardware; software
waits until TC=1.*

> Note (converter): the image is cut at its left edge (signal names "TX line", "DMA request", "flag DMA TCIF (transfer
> complete)" are partly missing in the image; they are in the PDF text).

##### 27.3.10.2. Reception using DMA

DMA reception is enabled by setting the DMAR bit of the USART_CR3 register. Each time a byte is received, the DMA
controller moves the data from the USART_DR register to the specified SRAM area (see the DMA description). The steps
to assign a DMA channel to USART reception are (x is the channel number):

1) Through the DMA control registers, configure the USART_DR register address as the transfer source. After each RXNE
   event the data is read from this address and moved to memory.
2) Through the DMA control registers, configure the memory address as the transfer destination. After each RXNE event
   the data is moved from USART_DR to this memory area.
3) Configure the total number of bytes to transfer in the DMA control register.
4) Configure the channel priority in the DMA registers.
5) Configure the DMA interrupt to be generated at half or full transfer, as the application requires.
6) Activate the channel in the DMA control register.

When the amount of data set in the DMA controller has been received, the DMA controller generates an interrupt on the
interrupt vector of that DMA channel.

##### 27.3.10.3. Error flags and interrupt generation in multibuffer communication

In multibuffer communication, if any error occurs during the communication, the error flag is set after the current
byte transfer. An interrupt is generated if the interrupt enable bit is set. For single-byte reception, the framing
error, overrun error and noise flags that are set together with RXNE have a separate error interrupt enable bit; if
it is set, an interrupt is generated after the end of the current byte transfer.

#### 27.3.11. Hardware flow control

The serial data flow between 2 devices can be controlled with the nCTS input and the nRTS output. The figure below
shows how to connect 2 devices in this mode.

![Hardware flow control between two USARTs](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-376-0.png)

*Figure 27-14. Hardware flow control between two USARTs: USART1 TX to USART2 RX, USART2 RTS to USART1 CTS; USART2 TX to
USART1 RX, USART1 RTS to USART2 CTS.*

##### 27.3.11.1. RTS flow control

If RTS flow control is enabled (RTSE=1), nRTS is asserted (tied low) as long as the USART receiver is ready to receive
new data. When data arrives in the receive register, nRTS is released, showing that the transfer should stop at the
end of the current frame.

![RTS flow control](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-376-1.png)

*Figure 27-15. RTS flow control: RTS goes high at RXNE of data 1 and low again when data 1 has been read ("Data 1 read,
Data 2 can now be transmitted").*

##### 27.3.11.2. CTS flow control

If CTS flow control is enabled (CTSE=1), the transmitter checks the nCTS input before sending the next frame. If nCTS
is asserted (pulled low), the next data is sent (assuming that data is ready to send, that is TXE=0); otherwise the
next frame is not sent. If nCTS is de-asserted during a transfer, transmission stops after the current transfer has
completed.

When CTSE=1, hardware sets the CTSIF status bit automatically whenever the nCTS input toggles. It shows whether the
receiver is ready to communicate. An interrupt is generated if the CTSIE bit of the USART_CT3 register is set.

> Note (converter): "USART_CT3" is printed; USART_CR3 is meant. The status bit is named CTS in
> [USART_SR](#2751-status-register-usart_sr).

![CTS flow control](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-377-0.png)

*Figure 27-16. CTS flow control: CTS, transmit data register TDR (data 2, empty, data 3, empty) and RX; after "writing
data 3 in DR" the "transmission of data 3 is delayed until CTS=0".*

### 27.4. USART interrupt requests

| No. | Interrupt event | Event flag | Enable bit | Transmit/receive |
| --- | --- | --- | --- | --- |
| 1 | Transmit data register empty | TXE | TXEIE | Transmit |
| 2 | CTS (Clear to Send) interrupt | CTSIF | CTSIE | Transmit |
| 3 | Transmission complete | TC | TCIE | Transmit |
| 4 | Receive register not empty (read data ready) | RXNE | RXNEIE | Receive |
| 5 | Overrun error | ORE | RXNEIE | Receive |
| 6 | Idle frame | IDLE | IDLEIE | Receive |
| 7 | Parity error | PE | PEIE | Receive |
| 8 | Noise, overrun and framing error in multiprocessor communication | NR/ORE/FE | EIE | Receive |

All USART interrupts share the same interrupt vector.

> Note (converter): the table has no caption in the PDF. RXNEIE is printed once across rows 4 and 5 (merged cell).
> "Over 正常运行错误" ("over normal running error") is the vendor's term for overrun error, translated as such. "NR" in
> row 8 is printed so; NE is meant. "Multiprocessor communication" in row 8 is printed so; the register descriptions
> refer to multibuffer communication.

![USART interrupt mapping diagram](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-377-1.png)

*Figure 27-17. USART interrupt mapping diagram: TC&TCIE, TXE&TXEIE, CTS&CTSIE, IDLE&IDLEIE, RXNEIE&ORE, RXNEIE&RXNE,
PE&PEIE, LBD&LBDIE, and (FE|NE|ORE)&EIE&DMAR are ORed into the USART interrupt.*

> Note (converter): LBD/LBDIE in the figure do not exist in the PY32F030 USART registers.

### 27.5. USART registers

#### 27.5.1. Status register (USART_SR)

Address offset: 0x00, reset value: 0x0000 00C0

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:13 | Reserved | RES | - | Reserved |
| 12 | ABRRQ | W | 0 | Automatic baud rate request.<br>Writing 1 to this bit resets the ABRF flag and requests automatic baud rate detection on the next frame. |
| 11 | ABRE | R | 0 | Automatic baud rate error flag.<br>Set by hardware when automatic baud rate detection fails (baud rate out of range or character comparison error).<br>Cleared by software by writing 1 to the ABRRQ register. |
| 10 | ABRF | R | 0 | Automatic baud rate detection flag.<br>Set to 1 by hardware when the automatic baud rate has been set (RXNE=1 is also set, and an interrupt is generated if enabled), or when the automatic baud rate detection fails (ABRE=1, RXNE=1, FE=1).<br>Cleared by software by writing 1 to the ABRRQ bit of the USART_RQR register. |
| 9 | CTS | RC_W0 | 0 | CTS flag.<br>Set to 1 when the CTS input toggles while CTSE=1. Cleared by software writing 0. A CTS interrupt is generated when CTSIE=1.<br>0: CTS line value not changed<br>1: CTS line value changed |
| 8 | reserved | | | |
| 7 | TXE | R | 1 | Transmit data register empty flag.<br>Set by hardware when the USART_DR register data has been moved to the shift register. An interrupt is generated when TXEIE=1.<br>A write to the USART_DR register clears this bit.<br>0: data not moved to the shift register<br>1: data moved to the shift register |
| 6 | TC | RC_W0 | 1 | Transmission complete flag.<br>Set by hardware when the transmission of a data frame is complete and TXE=1. An interrupt is generated when TCIE=1.<br>Cleared by software reading the USART_SR register and then writing the USART_DR register (for multiprocessor communication). Software can also clear it by writing 0.<br>0: transmission not complete<br>1: transmission complete |
| 5 | RXNE | RC_W0 | 0 | Read data register not empty flag.<br>Set by hardware when the shift register value has been moved to the USART_DR register.<br>Cleared by a software read of the USART_DR register or by writing 0.<br>An interrupt is generated when RXNEIE=1.<br>0: no data received<br>1: received data ready |
| 4 | IDLE | R | 0 | Idle flag.<br>Set by hardware when an IDLE line is detected. An interrupt is generated when IDLEIE=1.<br>Cleared by software reading the USART_SR register and then reading the USART_DR register.<br>0: no IDLE line detected<br>1: IDLE line detected |
| 3 | ORE | R | 0 | Overrun error flag.<br>Set by hardware when, with RXNE=1, data received in the shift register is ready to be moved to the RDR register.<br>Cleared by software reading the USART_SR register and then reading the USART_DR register.<br>An interrupt is generated when RXNEIE=1.<br>0: no overrun error<br>1: overrun error<br>Note: when this bit is set, the RDR register content is not lost but the shift register content is overwritten.<br>An ORE interrupt is generated when EIE=1. |
| 2 | NE | R | 0 | Noise error flag.<br>Set by hardware when noise is detected on a received data frame.<br>Cleared by software reading the USART_SR register and then reading the USART_DR register.<br>0: no noise error detected<br>1: noise error detected<br>Note: when RXNE and NE occur together, NE=1 does not generate an interrupt; the interrupt is generated when the RXNE flag is set. In multibuffer communication mode, NE=1 generates an interrupt when EIE=1. |
| 1 | FE | R | 0 | Framing error flag.<br>Set by hardware when a loss of synchronisation, excessive noise or a break character is detected.<br>Cleared by software reading the USART_SR register and then reading the USART_DR register.<br>0: no framing error detected<br>1: framing error or break character detected<br>Note: when RXNE and FE occur together, FE=1 does not generate an interrupt; the interrupt is generated when the RXNE flag is set. If the data being transferred causes both a framing error and an overrun error, hardware still continues the transfer of that data and sets only the ORE flag. In multibuffer communication mode, FE=1 generates an interrupt when EIE=1. |
| 0 | PE | R | 0 | Parity error.<br>Set by hardware when a parity error occurs on reception.<br>Cleared by software reading the USART_SR register and then reading the USART_DR register. But software must wait for RXNE=1 before clearing this bit.<br>An interrupt is generated when PEIE [is set].<br>0: no parity error<br>1: parity error |

> Note (converter): the PY32F030 has no USART_RQR register; ABRRQ is bit 12 of this register. "ABRRQ register" in the
> ABRE row is printed so (ABRRQ is a bit). "(for multiprocessor communication)" in the TC row is printed so;
> multibuffer communication is probably meant (see [27.3.2.3](#27323-single-byte-communication)).

#### 27.5.2. Data register (USART_DR)

Address offset: 0x04, reset value: undefined

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:9 | Reserved | RES | - | Reserved |
| 8:0 | DR[8:0] | RW | undefined | Receive/transmit data register.<br>Depending on a read or a write, it holds the received data or the data to send.<br>The DR register is physically two registers (TDR for transmit and RDR for receive), so DR has both a read and a write function.<br>TDR provides the parallel interface between the internal bus and the output shift register; RDR provides the parallel interface between the input shift register and the internal bus.<br>When parity is enabled for transmission, the value written to the MSB (bit 7 or bit 8) has no effect, because it is replaced by the parity bit.<br>When parity is enabled for reception, the MSB read is the received parity bit. |

> Note (converter): the reset value is printed as "undefined"; the register map in [27.5.7](#2757-usart-register-map)
> gives 0 for DR[8:0].

#### 27.5.3. Baud rate register (USART_BRR)

Address offset: 0x08, reset value: 0x0000_0000

In automatic baud rate detection mode, hardware updates this register.

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:16 | Reserved | RES | - | Reserved |
| 15:4 | DIV_Mantissa[15:4] | RW | 0 | 12-bit integer |
| 3:0 | DIV_Fraction[3:0] | RW | 0 | 4-bit fraction |

> Note (converter): the bit layout grid and the register map name the fields DIV_Mantissa[11:0] and
> "DIV_Faction[3:0]" (sic); the bit table names the integer field DIV_Mantissa[15:4].

#### 27.5.4. Control register 1 (USART_CR1)

Address offset: 0x0C, reset value: 0x0000_0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:14 | Reserved | RES | - | Reserved |
| 13 | UE | RW | 0 | USART enable. When this bit is cleared, the USART module stops the current operation immediately. Set and cleared by software.<br>0: USART prescaler and output disabled, low-power mode<br>1: USART enabled<br>Software must wait until USART_ISR.TC is set before clearing the UE bit to enter low-power mode;<br>also, the DMA channel must be disabled before the UE bit is cleared. |
| 12 | M | RW | 0 | 0: 1 start bit, 8 data bits, n stop bit<br>1: 1 start bit, 9 data bit, n stop bit |
| 11 | WAKE | RW | 0 | Receiver wake-up method.<br>Wake-up method from mute mode. Set or cleared by software.<br>0: Idle line wake-up<br>1: address wake-up |
| 10 | PCE | RW | 0 | Parity control.<br>0: parity disabled<br>1: parity enabled<br>Parity bit: the 9th bit for 9-bit [words]; the 8th bit for 8-bit [words]. |
| 9 | PS | RW | 0 | Parity selection. Set and cleared by software.<br>0: even parity<br>1: odd parity |
| 8 | PEIE | RW | 0 | PE interrupt enable. Set and cleared by software.<br>0: disabled<br>1: PE interrupt enabled |
| 7 | TXEIE | RW | 0 | TXE interrupt enable. Set and cleared by software.<br>0: disabled<br>1: TXE interrupt enabled |
| 6 | TCIE | RW | 0 | Transmission complete interrupt enable. Set and cleared by software.<br>0: disabled<br>1: TC interrupt enabled |
| 5 | RXNEIE | RW | 0 | RXNE interrupt enable; set and cleared by software.<br>0: disabled<br>1: ORE or RXNE interrupt enabled |
| 4 | IDLEIE | RW | 0 | IDLE interrupt enable. Set and cleared by software.<br>0: disabled<br>1: IDLE interrupt enabled |
| 3 | TE | RW | 0 | Transmitter enable.<br>0: transmitter disabled<br>1: transmitter enabled |
| 2 | RE | RW | 0 | Receiver enable.<br>0: receiver disabled<br>1: receiver enabled, starts looking for a start bit |
| 1 | RWU | RW | 0 | Receiver wake-up.<br>This bit shows whether the USART is in mute mode.<br>Set when the mute mode sequence is received; cleared when the wake-up sequence is received. Which wake-up sequence (address or IDLE) is used is controlled by the USART_CR1.WAKE bit.<br>0: receiver in active mode<br>1: receiver in mute mode<br>Note 1: before this bit is set to enter mute mode, the USART must already have received a data byte; otherwise it cannot be woken up from mute mode by idle line detection.<br>Note 2: when configured for address mark wake-up (WAKE=1), the RWU bit cannot be modified by software while RXNE is set. |
| 0 | SBK | RW | 0 | Send break frame.<br>Set by software to send a break byte. Cleared by hardware after the stop bit of the break frame has been sent.<br>0: no break byte sent<br>1: break byte sent |

> Note (converter): the PY32F030 has no USART_ISR register; TC is bit 6 of [USART_SR](#2751-status-register-usart_sr).

#### 27.5.5. Control register 2 (USART_CR2)

Address offset: 0x10, reset value: 0x0000_0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:14 | Reserved | RES | - | Reserved |
| 13 | STOP | RW | 0 | Stop bit configuration.<br>0: 1 stop bit;<br>1: 2 stop bits; |
| 12 | Reserved | | | |
| 11 | CLKEN | RW | 0 | CK pin enable.<br>0: disabled;<br>1: CK pin enabled;<br>This bit is reserved when synchronous mode is not supported. |
| 10 | CPOL | RW | 0 | Clock polarity.<br>In synchronous mode, polarity of the clock output on the CK pin.<br>0: CK pin steady low outside the transmission window;<br>1: CK pin steady high outside the transmission window; |
| 9 | CPHA | RW | 0 | In synchronous mode this bit selects the phase of the clock output on the CK pin. It works with the CPOL bit to produce the required clock/data relationship.<br>0: the first clock transition is the first data capture edge;<br>1: the second clock transition is the first data capture edge; |
| 8 | LBCL | RW | 0 | Whether the clock pulse of the last data bit is output on the CK pin.<br>0: the clock pulse of the last data bit is not output on the CK pin;<br>1: the clock pulse of the last data bit is output on the CK pin; |
| 7:4 | Reserved | RES | - | Reserved |
| 3:0 | ADD[3:0] | RW | 4'b0 | USART address.<br>Used in multiprocessor mute mode as the address for 4-bit address wake-up. |

#### 27.5.6. Control register 3 (USART_CR3)

Address offset: 0x14, reset value: 0x0000_0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:15 | Reserved | RES | - | Reserved |
| 14:13 | ABRMOD[1:0] | RW | 2'b0 | Automatic baud rate detection mode.<br>00: baud rate measured from the start bit<br>01: measured falling edge to falling edge<br>10: Reserved<br>11: Reserved<br>This register can only be written when ABREN=0 or UE=0. |
| 12 | ABREN | RW | 0 | Automatic baud rate enable.<br>0: disabled<br>1: automatic baud rate enabled |
| 11 | OVER8 | RW | 0 | Oversampling mode.<br>0: Oversampling by 16<br>1: Oversampling by 8<br>This bit can be written only when UE=0. |
| 10 | CTSIE | RW | 0 | CTS interrupt enable.<br>0: disabled;<br>1: CTSIF interrupt enabled; |
| 9 | CTSE | RW | 0 | CTS enable.<br>0: CTS hardware flow control disabled;<br>1: CTS mode enabled. Data is transmitted only when the CTS input is 0. If data is written to the data register in this state, the transmission starts only after CTS becomes active. |
| 8 | RTSE | RW | 0 | RTS enable.<br>0: RTS hardware flow control disabled;<br>1: RTS output enabled; the next data is requested only when the receive buffer is not full. Transmission pauses after the current data has been sent. When data can be received, RTS is asserted (0). |
| 7 | DMAT | RW | 0 | DMA enable for transmission.<br>0: disabled;<br>1: DMA enabled for transmission; |
| 6 | DMAR | RW | 0 | DMA enable for reception.<br>0: disabled;<br>1: DMA enabled for reception; |
| 5:4 | reserved | | | |
| 3 | HDSEL | RW | 0 | Half-duplex selection.<br>0: not half-duplex mode;<br>1: half-duplex mode selected; |
| 2:1 | | | | |
| 0 | EIE | RW | 0 | Error interrupt enable.<br>0: disabled;<br>1: interrupt enabled for framing error FE, overrun error ORE and noise NF. |

> Note (converter): the row for bits 2:1 is empty in the PDF (reserved in the bit layout grid). The text "can only be
> written" in the ABRMOD row is printed as "该寄存器只写" ("this register is write-only") [uncertain]. The flag named
> CTSIF here is the CTS bit of [USART_SR](#2751-status-register-usart_sr); "NF" is the NE flag.

#### 27.5.7. USART register map

| Offset | Register | Fields (bit position) | Reset value |
| --- | --- | --- | --- |
| 0x00 | USART_SR | ABRRQ (12), ABRE (11), ABRF (10), CTS (9), TXE (7), TC (6), RXNE (5), IDLE (4), ORE (3), NE (2), FE (1), PE (0); other bits Res. | bits 12:9 = 0, bits 7:6 = 1, bits 5:0 = 0 (0x0000 00C0) |
| 0x04 | USART_DR | DR[8:0] (8:0); other bits Res. | bits 8:0 = 0 |
| 0x08 | USART_BRR | DIV_Mantissa[11:0] (15:4), DIV_Faction[3:0] (3:0); other bits Res. | bits 15:0 = 0 |
| 0x0C | USART_CR1 | UE (13), M (12), WAKE (11), PCE (10), PS (9), PEIE (8), TXEIE (7), TCIE (6), RXNEIE (5), IDLEIE (4), TE (3), RE (2), RWU (1), SBK (0); other bits Res. | bits 13:0 = 0 |
| 0x10 | USART_CR2 | STOP (13), CLKEN (11), CPOL (10), CPHA (9), LBCL (8), ADD[3:0] (3:0); other bits Res. | defined bits = 0 |
| 0x14 | USART_CR3 | ABRMOD[1:0] (14:13), ABREN (12), OVER8 (11), CTSIE (10), CTSE (9), RTSE (8), DMAT (7), DMAR (6), HDSEL (3), EIE (0); other bits Res. | defined bits = 0 |
| 0x18 | Reserved | Res. | |

> Note (converter): the register map in the PDF is a 32-column bit grid; it is condensed here into the field list of
> each register. "DIV_Faction" is printed so.

## 28. Serial peripheral interface (SPI)

This design implements 2 SPI modules; their functions are exactly the same.

> Note (converter): in the HLK-LD2410S firmware SPI1 is a slave with DMA and SPI2 is a master. The vendor's usage notes
> for this SPI (maximum SCK, SLVFM, half-duplex extra clocks, DMA priority) are in
> [AN1014](an1014-py32f0-spi-application-notes-zh.md).

### 28.1. Introduction

The serial peripheral interface (SPI) lets the chip communicate with external devices in half-duplex, full-duplex or
simplex synchronous serial mode. The interface can be configured as master, and then provides the communication clock
(SCK) to the external slave device. The interface can also work in a multi-master configuration.

It can be used for many purposes, including two-wire simplex synchronous transfer with one bidirectional data line.

### 28.2. SPI main features

- SPI master mode and SPI slave mode
- 3-wire full-duplex synchronous transfer
- 2-wire half-duplex synchronous transfer (with bidirectional data line)
- 2-wire simplex synchronous transfer (without bidirectional data line)
- 8-bit or 16-bit transfer frame selection
- Multi-master mode
- 8 master mode baud rate prescalers (maximum fPCLK/4)
- Slave mode frequency (maximum fPCLK/4)
- NSS management by software or hardware in both master and slave mode: dynamic change of master/slave operation
- Programmable clock polarity and phase
- Programmable data order, MSB first or LSB first
- Dedicated transmit and receive flags that can trigger interrupts
- SPI bus busy status flag
- Motorola mode
- Master mode fault and overrun that can cause interrupts
- 2 32-bit Rx and Tx FIFOs with DMA capability

### 28.3. SPI functional description

#### 28.3.1. Overview

![SPI block diagram](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-386-0.png)

*Figure 28-1. SPI block diagram: APB bus, RxFIFO and TxFIFO, data shift register (LSB first), MOSI, MISO, SCK, NSS,
baud rate generator (BR[2:0]), communication control, master control logic, and the bit fields of SPI_CR1, SPI_CR2
and SPI_SR.*

The SPI connects to external devices through 4 pins:

- MISO: master in / slave out. This pin transmits data in slave mode and receives data in master mode.
- MOSI: master out / slave in. This pin transmits data in master mode and receives data in slave mode.
- SCK: serial clock, an output of the master and an input of the slave.
- NSS: slave select. Depending on the SPI and NSS settings, this pin can be used to:
  - select the slave to communicate with;
  - synchronise data frames;
  - detect conflicts between several masters.

The SPI bus allows communication between one master and one or more slaves. The bus consists of at least two wires:
one is the clock, the other carries the synchronously transferred data. Depending on the application, another data
line and the slave NSS signal can be added.

#### 28.3.2. Single master and single slave communication

For different applications the SPI can communicate in several configurations. These use 2 wires, 3 wires (software
NSS management) or 4 wires (hardware NSS management). Communication is normally started by the master.

##### 28.3.2.1. Full-duplex communication

By default the SPI is configured for full-duplex communication. In this configuration the shift registers of master
and slave are connected by two unidirectional lines between MOSI and MISO. During SPI communication, data is shifted
synchronously on the clock edges provided by the master. The master sends data on MOSI and receives data from the slave
on MISO. When the data frame transfer is complete (all bits shifted), the information between master and slave has
been exchanged.

![Full-duplex single master / single slave](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-387-0.png)

*Figure 28-2. Full-duplex single master / single slave application.*

##### 28.3.2.2. Half-duplex communication

By setting the BIDIMODE bit (SPI_CR1 register), the SPI can work in half-duplex mode. In this configuration one data
line connects the shift registers of master and slave. During communication, data is shifted synchronously between
the two shift registers on the SCK clock edges, in the direction selected by BIDIOE (SPI_CR1 register). In this
configuration the MISO of the master and the MOSI of the slave are freed for use as general-purpose pins.

![Half-duplex single master / single slave](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-387-1.png)

*Figure 28-3. Half-duplex single master / single slave application (1 kΩ resistor in the shared data line).*

NSS can be used for hardware flow control between master and slave. Optionally NSS is not used; the flow must then be
handled internally.

##### 28.3.2.3. Simplex communication

By using RXONLY (SPI_CR1 register), the SPI is set to transmit-only or receive-only mode and works in single-line mode.
In this configuration only 1 line is used between the shift registers of master and slave. The other of MISO and MOSI
is not used and can be freed as a general-purpose pin.

- Transmit-only mode (RXONLY=0): configured as for full duplex. The application ignores the information on the unused
  pin. This pin can be used as a standard GPIO.
- Receive-only mode (RXONLY=1): by setting RXONLY the application can disable the SPI output function. In a slave
  configuration the MISO output is disabled and the pin is used as GPIO. While its slave NSS signal is active, the
  slave keeps receiving data from MOSI. Whether a received-data event occurs depends on the data buffer configuration.
  In a master configuration the MOSI output is disabled and the pin can be used as GPIO. As long as the SPI is used,
  the clock signal is generated continuously. The only way to stop the clock is to clear RXONLY or SPE, until the input
  from MISO is complete.

![Simplex single master / single slave](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-388-0.png)

*Figure 28-4. Simplex single slave / single master application (master in transmit-only mode, slave in receive-only
mode).*

1. NSS can be used for hardware flow control between master and slave. Optionally NSS is not used; the flow must then
   be handled internally.
2. Unexpected input information is captured at the input of the Rx shift register. In standard transmit-only mode all
   events related to reception must be ignored.
3. In this configuration the MISO pins on both sides are used as GPIO.

Any simplex communication can be replaced by half-duplex communication by setting the transfer direction
(bidirectional mode enabled while the BIDIOE bit is not changed).

#### 28.3.3. Multi-slave communication

In a configuration with two or more independent slaves, the master manages the NSS of each slave with a GPIO. The
master must select a slave by pulling the NSS connected to that slave low. Once this is done, standard communication
between the master and that slave is established.

![Master with three independent slaves](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-389-0.png)

*Figure 28-5. Master communicating with three independent slaves (master pins IO1, IO2, IO3 drive the NSS of slaves 1
to 3).*

NSS is not used on the master side in this configuration. SSM=1, SSI=1 must be set to prevent any MODF error.

Because the MISO lines of the slaves are connected together, all slaves must configure their MISO GPIO as AF
open-drain.

#### 28.3.4. Multi-master communication

Unless the SPI bus is not designed for multi-master capability, the user can use the built-in feature that detects a
potential conflict between two nodes trying to control the bus at the same time. When this detection is needed, the
NSS pin configured in hardware input mode is used.

Connecting more than two SPI nodes in this mode is not possible, because only one node at a time can transmit on the
common data line.

When the nodes are inactive, both stay in slave mode by default. Once a node wants to control the bus, it switches
itself to master mode and applies the active level to the slave select input of the other node through a dedicated
GPIO. After the session is complete, the active slave select signal is released, the node that controlled the bus
temporarily returns to passive mode and waits for a new session to start.

If both nodes request control at the same time, a bus conflict event occurs (see the MODF event). The user can then
apply some simple arbitration procedure (for example, delaying the next attempt by different, predefined timeouts for
the two nodes).

> Note (converter): "Unless the SPI bus is not designed for multi-master capability" is a literal translation of the
> printed double negative; "if the SPI bus is designed for multi-master capability" is meant.

![Multi-master application](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-390-0.png)

*Figure 28-6. Multi-master application (each node drives the NSS of the other through a GPIO).*

NSS is configured in hardware input mode on both nodes. Its active level enables the MISO output control, and the
passive node is configured as slave.

#### 28.3.5. Slave select (NSS) pin management

In slave mode, NSS works as a standard chip select input that lets the slave communicate with the master. In master
mode, NSS can be used as either output or input. As an input it can prevent multi-master bus conflicts; as an output
it can drive the slave select signal of a single slave.

Hardware or software slave management is selected with the SSM bit of the SPI_CR1 register:

- Software NSS management (SSM=1): in this configuration the slave select signal is driven by the value of the internal
  SSI bit (SPI_CR1 register). The external NSS pin is freed for other applications.
- Hardware NSS management (SSM=0): in this case several configurations are possible.
  1. NSS output enabled (SSM=0, SSOE=1): this configuration is used only as master. Hardware manages the NSS pin. As
     soon as the SPI is enabled in master mode (SPE=1), the NSS signal is pulled low and stays low until the SPI is
     disabled (SPE=0). In a multi-master application the SPI cannot use this NSS configuration.
  2. NSS output disabled (SSM=0, SSOE=0): if the MCU is a master on the bus, this configuration allows multi-master
     capability. If the NSS pin is pulled low at this time, the SPI enters the master mode fault state and the chip is
     automatically reconfigured to slave mode. In slave mode the NSS pin works as a standard chip select input; the
     slave is selected while NSS is low.

![Hardware/software slave select management](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-391-0.png)

*Figure 28-7. Hardware/software slave select management: SSI and SSM control bits, multiplexer to "NSS Iutput", GPIO
logic, NSS output control (used in master mode and NSS hardware management only, controlled by SSOE). Inset table: NSS
input Vdd = master mode OK / slave mode non active; Vss = master mode conflict / slave mode OK.*

> Note (converter): the image file holds only a cropped part of the figure; the rest is vector text in the PDF (page
> 392). "NSS Iutput" and "GOIO logic" are printed so.

#### 28.3.6. Communication formats

During SPI communication, receive and transmit operations take place at the same time. SCK (serial clock) synchronises
the shifting and sampling of the information on the data lines. The communication format depends on the clock phase,
the clock polarity and the data frame format. To communicate, master and slave must follow the same format.

##### 28.3.6.1. Clock phase and polarity controls

With the CPOL and CPHA bits (SPI_CR1 register), software can select 4 possible timing relationships. CPOL (clock
polarity) controls the idle state of the clock when no data is transferred. This bit affects both master and slave. If
CPOL is reset, the SCK pin has a low-level idle state. If CPOL is set, the SCK pin has a high-level idle state.

If CPHA is set, the second edge of SCK captures the first transferred data bit (falling edge if CPOL is reset, rising
edge otherwise). Data is latched on each occurrence of this clock transition. If CPHA is reset, the first edge of SCK
captures the first transferred data bit (falling edge if CPOL is set, rising edge otherwise). Data is latched on each
occurrence of this clock transition.

The combination of CPOL and CPHA selects the data capture clock edge.

The SPI must be disabled (SPE=0) before CPOL/CPHA are changed.

The idle state of SCK must correspond to the polarity selected in the SPI_CR1 register.

*Figure 28-8. Data clock timing diagram.*

> Note (converter): figure 28-8 is a vector drawing (PDF pages 392 to 393): two panels, CPHA=1 and CPHA=0, each with
> SCK for CPOL=1 and CPOL=0, MOSI and MISO from MSBit to LSBit, NSS and the capture strobe.

The order of the data bits depends on the setting of the LSBFIRST bit.

##### 28.3.6.2. Data frame format

With the LSBFIRST bit (SPI_CR1 register), the SPI shift register can be set to MSB first or LSB first. The DS bit
(SPI_CR2 register) selects the number of bits of the data frame: 8 or 16 bits; the setting applies to both transmit
and receive.

#### 28.3.7. SPI configuration

The SPI configuration procedure is almost the same for master and slave. For a specific mode setup, follow the
dedicated sections. For standard communication, perform the following steps:

1. Write the related GPIO registers: configure the MOSI, MISO and SCK pins.
2. Write the SPI_CR1 register:
   1. Configure the clock baud rate with BR[2:0] (not needed in slave mode).
   2. Configure CPOL and CPHA.
   3. Select simplex or half-duplex mode with RXONLY, or BIDIMODE and BIDIOE (RXONLY and BIDIMODE cannot be active at
      the same time).
   4. Configure LSBFIRST.
   5. Configure SSM and SSI.
   6. Configure the MSTR bit (in a multi-master NSS configuration, if the master is configured to prevent MODF errors,
      avoid a conflicting state of NSS).
3. Write the SPI_CR2 register:
   1. Configure the DS bit to select the number of bits of the data frame.
   2. Configure SSOE (not needed in slave mode).
   3. Configure the FRXTH bit. The RXFIFO threshold must be aligned with the width of the accesses to the SPI_DR
      register.
4. Write the corresponding DMA registers: configure the DMA SPI Tx and Rx channels.

#### 28.3.8. SPI enable procedure

It is recommended to enable the SPI slave before the master sends the clock. Otherwise an unwanted data transfer may
occur. The data register of the slave must already contain the data to be sent before communication with the master
starts (either on the first edge of the communication clock, or, if the clock signal is continuous, before the end of
the ongoing communication). The SCK signal must be fixed at the idle state level (matching the selected polarity)
before the SPI slave is enabled.

In full-duplex mode (or transmit-only), the master starts communicating when the SPI is enabled and the TXFIFO is not
empty, or with the next write to the TXFIFO.

In any master receive-only mode (RXONLY=1, or BIDIMODE=1 and BIDIOE=0), the master starts communicating as soon as the
SPI is enabled, and the clock is provided immediately.

For DMA handling, follow the dedicated section.

#### 28.3.9. Data transmit and receive procedures

##### 28.3.9.1. RXFIFO and TXFIFO

All SPI data passes through 32-bit FIFOs. This lets the SPI work with a continuous data stream and prevents
communication problems caused by the CPU not handling data in time. Transmit and receive have separate FIFOs, called
TXFIFO and RXFIFO. These FIFOs are used in all SPI modes.

FIFO handling depends on several parameters, including: the data exchange mode (full duplex, half duplex), the data
frame format, and the width of the accesses to the FIFO data register (8 or 16 bits).

Reading the SPI_SR register returns the oldest data stored in the RXFIFO that has not been read yet. Writing the SPI_DR
register stores the written data at the end of the transmit FIFO queue. Read accesses must normally be aligned with the
RXFIFO threshold, which is configured with the FRXTH bit of the SPI_CR2 register. The FTLVL[1:0] and FRLVL[1:0] bits
show the current occupancy level of the two FIFOs.

> Note (converter): "Reading the SPI_SR register" is printed; reading SPI_DR is meant (SPI_SR holds only status bits,
> see [28.4.3](#2843-spi-status-register-spi_sr)).

Accesses to the SPI_DR register must be managed by the RXNE event. This event is triggered when data is stored in the
RXFIFO and the threshold (defined by the FRXTH bit) is reached. When RXNE is cleared, the RXFIFO is considered empty.

Similarly, writing the data frames to transmit is managed by the TXE event. This event is triggered when the TXFIFO
level is less than or equal to half of its capacity. Otherwise TXE is cleared and the TXFIFO is considered full.

In this way the RXFIFO can store 4 data frames, while the TXFIFO can store only 3 data frames (when the data frame
format is not larger than 8 bits). This difference prevents the following confusing situation: 3 8-bit data frames are
already in the TXFIFO while software writes more data to the TXFIFO in 16-bit (CPU data width) mode.

TXE and RXNE events can both be handled by polling, interrupt and DMA.

When the RXFIFO is full and the next data is received, an overrun event occurs. Overrun events can be handled by
polling and interrupt.

> Note (converter): "overrun" is printed throughout this chapter as "over 正常运行" ("over normal running"), an
> apparent machine-translation artefact of "overrun"; it is translated as overrun.

A set BSY bit shows that communication of a current data frame is in progress. When the clock signal is provided
continuously, the BSY flag stays set between two data frames on the master side. On the slave side, BSY stays low for
at least 1 SPI clock width between each data frame transfer.

##### 28.3.9.2. Sequence handling

Several data frames can be passed in a single sequence to complete one message. When transmission is enabled, the
sequence starts and continues while there is any data in the TXFIFO of the master. The clock signal is provided
continuously by the master until the TXFIFO is empty; it then stops and waits for more data.

In receive-only modes, that is half duplex (BIDIMODE=1, BIDIOE=0) or simplex mode (BIDIMODE=0, RXONLY=1), the master
starts receiving immediately when the SPI is enabled and receive-only mode is active. The master keeps providing the
clock and receiving data continuously until the master stops the SPI or turns off receive-only mode.

When the master can provide all communication in continuous mode (SCK signal continuous), it must take into account
the ability of the slave to handle the data stream. When necessary, the master must lower the communication speed and
provide either a slower clock, or separate frames, or delayed data packets. Note that there is no underflow error
signal for master or slave; data from the slave is always exchanged and handled by the master (even if the slave could
not prepare the data in time). For the slave, it is better to use DMA, especially when data frames are small and the
baud rate is high.

Each sequence must be enclosed by an NSS pulse, which in a multi-slave system also selects the one slave to
communicate with. In a single-slave system it is not necessary to control the slave with NSS, but it is usually better
to provide the pulse so that the slave synchronises with the start of each data sequence. NSS can be managed by
software or by hardware (see [28.3.5](#2835-slave-select-nss-pin-management)).

While BSY is set, it shows an ongoing data frame exchange. When the dedicated frame exchange is complete, the RXNE flag
is set: the last bit has been sampled and the whole data frame is stored in the RXFIFO.

##### 28.3.9.3. Procedure for disabling the SPI

When the SPI is disabled, a specific disable procedure must be followed. The procedure is important for the system,
because afterwards the application may stop the peripheral clock and the system may enter a low-power mode. In that
case (disable), an ongoing exchange is corrupted. In some modes the disable procedure is the only way to stop a
continuous communication.

In full-duplex or transmit-only mode, the master can complete the exchange when it stops providing data to send. In
this case the clock is stopped after the last data exchange. Take extra care in packing mode (when an odd number of
data frames is exchanged, to place some dummy byte exchange). In these modes the user must use the standard disable
procedure before the SPI is disabled. If the SPI is disabled during master transmission while a frame exchange is in
progress, or while the next data frame is stored in the TXFIFO, the SPI function cannot be guaranteed.

When the master is in any receive-only mode, the only way to stop the continuous clock is to stop the peripheral
(SPE=0). In this mode the dedicated SPI disable procedure is required.

When the SPI is disabled, received data not yet read stays in the RXFIFO; this data must be handled before the SPI is
next enabled to start a new sequence. To avoid unread data, make sure the RXFIFO is empty when the SPI is disabled
(using the correct disable procedure, or by initialising all SPI registers with a software reset).

The standard disable procedure is based on the BSY state and checks FTLVL[1:0] to make sure the transfer is fully
complete. The end of an ongoing exchange can also be identified by other specific checks, for example:

- when the NSS signal is managed by software, the master provides the correct NSS pulse to the slave; or
- when the data stream from DMA or the FIFO is complete while the last data frame or CRC frame is still being
  transferred.

The correct disable procedure (except in receive-only mode) is:

1. Wait for FTLVL[1:0]=00 (no more data to transmit).
2. Wait for BSY=0 (the last data has been processed).
3. Disable the SPI (SPE=0).
4. Read data until FRLVL[1:0]=00 (read all received data).

For the specific receive-only modes, the correct disable procedure is:

1. Interrupt the receive flow by disabling the SPI (SPE=0) during the transfer of the last data frame.
2. Wait for BSY=0 (the last data frame has been processed).
3. Read data until FRLVL[1:0]=00 (read all received data).

> Note (converter): the procedure mentions a CRC frame although this SPI has no CRC registers (see the register map in
> [28.4.5](#2845-spi-register-map)); printed as such.

##### 28.3.9.4. Data packing

When the frame size is 8 bits, data packing is used automatically for any 16-bit read or write access. In this case
two data frames are handled in parallel. The SPI first uses the pattern stored in the low part of the accessed word,
then the one stored in the high part.

The figure below shows data packing. After a single 16-bit access on the transmitter side, two data frames are sent.
On the receiver side, if the RXFIFO threshold is 16 bits (FRXTH=0), the sequence generates an RXNE event at once. In
response to the RXNE event, the receiver accesses the 2 data frames with one 16-bit read of the SPI_DR register. On the
receiving side the RxFIFO threshold setting and the following read accesses must stay aligned, otherwise data is lost.

On the transmitter side, writing the last data frame of an odd sequence with an 8-bit access is sufficient. To
generate the RXNE event for an odd number of data frames, the receiver must change the Rx_FIFO threshold for the last
received data frame.

![Packing data in FIFO](img/py32f030-reference-manual-v1.2-zh/PY32F030_Reference_Manual-zh-v1.2.pdf-395-0.png)

*Figure 28-9. Packing data in FIFO for transmission and reception: a 16-bit write SPI_DR=0x040A when TXE=1 sends 0x0A
then 0x04; on the receiver a 16-bit read returns SPI_DR=0x040A when RXNE=1.*

##### 28.3.9.5. Communication using DMA

To work at maximum speed and to speed up reading and writing data so as to avoid overrun, the SPI has DMA capability
with a simple request/acknowledge protocol.

A DMA request is generated when TXE or RXNE is set. The Tx and Rx buffers have separate requests.

- For transmission, a DMA request is generated each time TXE is set to 1. The DMA then writes data to the SPI_DR
  register.
- For reception, a DMA request is generated each time RXNE is set to 1. The DMA then reads data from the SPI_DR
  register.

When the SPI is used only to transmit data, only the SPI Tx DMA channel can be enabled. In this case the OVR flag is
set because the received data is not read. When the SPI is used only to receive data, the SPI Rx DMA channel can be
enabled.

For transmission, when the DMA has written all the data to send (TCIF flag set in the DMA_ISR register), the BSY flag
can be monitored to make sure the SPI communication is complete. This avoids corrupting the last transfer when the SPI
is disabled or stop mode is entered. Software must first wait for FTLVL[1:0]=00 and then for BSY=0.

When starting communication with DMA, the following steps must be followed to avoid error events on the DMA channel:

1. Enable the DMA Rx buffer (RXDMAEN bit in SPI_CR2) (if Rx DMA is used).
2. Enable the Tx and Rx DMA streams (in the DMA registers) (if the streams are used).
3. Enable the DMA Tx buffer (TXDMAEN bit in the SPI_CR2 register) (if Tx DMA is used).
4. Enable the SPI with the SPE bit.

To close communication, the following steps are mandatory:

1. Disable the DMA Tx and Rx streams (in the DMA registers) (if the streams are used).
2. Disable the SPI with the SPI disable procedure.
3. Disable the DMA Tx and Rx buffers by clearing TXDMAEN and RXDMAEN (SPI_CR2 register) (if DMA Tx and/or Rx is
   used).

> Note (converter): "streams" is printed; the PY32F030 DMA has channels (see the DMA chapter).

##### 28.3.9.6. Packing with DMA

If DMA manages the data transfers (TXDMAEN and RXDMAEN set), packing mode is enabled or disabled automatically
depending on the PSIZE value of the SPI TX and RX DMA channels. If PSIZE is 16 bits and the SPI data size is 8 bits,
packing mode is enabled. The DMA then manages the writes to the SPI_DR register automatically.

If packing mode is used and the number of data items to transfer is not even, the LDMA_TX/LDMA_RX bits must be set.
The SPI then considers only one data item to send and receive, to match the last (byte) DMA transfer.

##### 28.3.9.7. Communication diagrams

This section shows some typical timings, valid for polling, interrupt and DMA. For simplicity LSBFIRST=0, CPOL=0,
CPHA=1 are assumed. The complete DMA configuration is not given.

1. When NSS is active and the SPI is enabled, the slave starts to control MISO; the slave loses control of MISO when
   NSS is released or the SPI is turned off. For the slave, enough time must be given before the transfer starts so
   that the data can be prepared in advance.
   On the master side, the SPI peripheral controls the MOSI and SCK signals (and also the NSS signal) only while the
   SPI is enabled. If the SPI is disabled, the SPI peripheral is disconnected from the GPIO, so the levels on these
   lines depend on the GPIO settings.
2. On the master side, if communication is continuous, BSY stays active between frames. On the slave side, the BSY
   signal always goes low for at least one clock period between data frames.
3. The TXE signal is cleared only when the TXFIFO is full.
4. As soon as the TXDMAEN bit is set, DMA arbitration starts. The TXE interrupt is generated after TXEIE is set. While
   the TXE signal is active, data is transferred to the TxFIFO until the TxFIFO is full or the DMA transfer is
   complete.
5. If all data to send fits into the TxFIFO, the DMA Tx TCIF flag is raised before the transfer on the SPI bus. This
   flag stays high until the SPI exchange is complete.
6. In data packed mode, TxE and RxNE events occur in pairs, and each read/write access to the FIFO is 16 bits wide
   (until the number of data frames is even). If the TxFIFO is 3/4 full, the FTLVL status stays at the FIFO full level.
   This is why the last odd frame cannot be stored before the TxFIFO becomes 1/2 full. That data frame is stored in the
   TxFIFO with an 8-bit access (by software, or automatically by DMA when the LDMA_TX control is set).
7. To receive the last odd data frame in packed mode, the Rx threshold must be changed to 8 bits when the last data
   frame is processed (either by software setting FRXTH=1, or automatically by an internal DMA signal when LDMA_RX is
   set).

*Figure 28-10. Master full-duplex communication diagram (bit frame=8, FRXTH=0).*

> Note (converter): figure 28-10 is a vector drawing (PDF page 397): NSS, SCK, BUSY, MOSI frames D0 to D4, SPE ("Enable
> Tx/Rx DMA or interrupts"), Tx writes D1D0, D3D2, D4 ("DMA or software (polling or interrupt routine) control at Tx
> event"), FTLVL 00, 10, 11, 10, 11, 10, 01, 00, TXE, MISO frames Dn to Dn+4, RXNE, Rx reads Dn+1Dn, Dn+3Dn+2, Dn+4,
> FRLVL 00, 01, 10, 00, 01, 10, 00, 01, 00; markers 1 to 4 refer to the list above. The Rx line label also reads
> "control at Tx event" as printed.

Note 1: Thandling is the time the CPU takes to write data to the Tx FIFO.

#### 28.3.10. Status flags

The application can fully monitor the state of the SPI bus with 3 status flags.

##### 28.3.10.1. Tx buffer empty flag (TXE)

The TXE flag is set when the TXFIFO has enough space to store the data to send. The TXE flag depends on the TXFIFO
level. The flag goes high and stays high until the TXFIFO level is less than or equal to 1/2 of the FIFO depth before
it is cleared by hardware. If TXEIE (SPI_CR2) is set, an interrupt request is generated. When the TXFIFO level is
greater than 1/2, the bit is cleared automatically.

> Note (converter): the second sentence contradicts the first and last ones as printed; per the last sentence TXE is
> set while the TXFIFO level is at most 1/2 and cleared above 1/2.

##### 28.3.10.2. Rx buffer not empty flag (RXNE)

The RXNE flag is set depending on the value of the FRXTH bit (SPI_CR2):

- If FRXTH is 1, RXNE goes high and stays high until the RXFIFO level is greater than or equal to 1/4 (8 bits).
- If FRXTH is 0, RXNE goes high and stays high until the RXFIFO level is greater than or equal to 1/2 (16 bits).

If the RXNEIE bit (SPI_CR2) is set, an interrupt is generated.

When the above condition no longer holds, RXNE is cleared automatically by hardware.

> Note (converter): "until" is printed; RXNE is set while (not until) the RXFIFO level is at or above the threshold.

##### 28.3.10.3. Busy flag (BSY)

The BSY flag is set and cleared by hardware (writing this bit has no effect); it shows the state of the SPI
communication layer.

When it is set to '1', the SPI is busy communicating, with one exception: in bidirectional receive mode of master mode
(MSTR=1, BDM=1 and BDOE=0), the BSY flag stays low during reception.

Before software turns off the SPI module and enters stop mode (or turns off the device clock), the BSY flag can be used
to detect the end of a transfer, to avoid corrupting the last transfer; the procedure below must therefore be followed
strictly.

The BSY flag can also be used to avoid write conflicts in a multi-master system.

Except in bidirectional receive mode of master mode (MSTR=1, BDM=1 and BDOE=0), the BSY flag is set to '1' when a
transfer starts.

The flag is cleared to '0' when:

- the SPI is correctly disabled;
- in master mode, MODF=1 occurs;
- in master mode, the transfer is complete and there is no more valid data to send;
- in slave mode, between each data transfer the BSY flag is set to 0 and stays 0 for at least one SPI clock period.

Note: do not use the BSY flag to handle each data transmission and reception. TXE and RXNE are more suitable.

> Note (converter): BDM and BDOE are printed; the SPI_CR1 bits are named BIDIMODE and BIDIOE.

#### 28.3.11. Error flags

##### 28.3.11.1. Master mode fault (MODF)

A master mode fault (MODF) occurs only when NSS is an input signal (SSOE=0) and, with hardware NSS pin management, the
NSS pin of the master is pulled low; or, with software NSS pin management, the SSI bit is set to '0'. The MODF bit is
then set automatically. A master mode fault has the following effects on the SPI device:

- The MODF bit is set to '1'; if the ERRIE bit is set, an SPI interrupt is generated.
- The SPE bit is cleared to '0'. This stops all output and turns off the SPI interface.
- The MSTR bit is cleared to '0', forcing the device into slave mode.

The following steps clear the MODF bit:

1. While the MODF bit is '1', perform one read or write access to the SPI_SR register.
2. Then write the SPI_CR1 register.

In a system with several MCUs, to avoid conflicts between several slave devices, the NSS pin of this master must be
pulled high before the MODF bit is cleared. After clearing, the SPE and MSTR bits can be restored to their original
state.

For safety, hardware does not allow the SPE and MSTR bits to be set while the MODF bit is '1'.

In a normal configuration the MODF bit of a slave device cannot be set to '1'. In a multi-master configuration,
however, a device can be in slave mode with the MODF bit set; the MODF bit then indicates that a multi-master conflict
may have occurred. The interrupt routine can perform a reset or return to the default state to recover from the error
state.

##### 28.3.11.2. Overrun mode

An overrun condition occurs when data is received by the master or the slave and the RXFIFO does not have enough space
to store the received data. This happens if software or DMA does not have enough time to read the previously received
data (stored in the RXFIFO).

When an overrun condition occurs, the newly received data does not overwrite the data previously stored in the RXFIFO.
The newly received data is ignored, and all data sent afterwards is lost.

OVR is cleared by reading the SPI_DR register and then the SPI_SR register.

#### 28.3.12. SPI interrupts

*Table 28-1. SPI interrupt requests*

| Interrupt event | Event flag | Enable control bit |
| --- | --- | --- |
| TXFIFO ready to be loaded | TXE | TXEIE |
| Data received in RXFIFO | RXNE | RXNEIE |
| Master mode fault event | MODF | ERRIE |
| Overrun error | OVR | ERRIE |

### 28.4. SPI registers

The SPI registers can be accessed as 16-bit and 32-bit; the DR register supports 32-bit, 16-bit and 8-bit access.

#### 28.4.1. SPI control register 1 (SPI_CR1)

Address offset: 0x00, reset value: 0x0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 15 | BIDIMODE | RW | 0 | Bidirectional data mode enable.<br>0: "2-line unidirectional" mode<br>1: "1-line bidirectional" mode |
| 14 | BIDIOE | RW | 0 | Output enable in bidirectional mode.<br>Together with BIDIMODE, configures the output direction of the data in "1-line bidirectional" mode.<br>0: output disabled (receive-only mode)<br>1: output enabled (transmit-only mode)<br>The "1 line" is the MOSI pin on the master side and the MISO pin on the slave side. |
| 13 | Reserved | | 0 | |
| 12 | Reserved | | 0 | |
| 11 | Reserved | RES | - | Reserved |
| 10 | RXONLY | RW | 0 | Receive only.<br>Together with BIDIMODE, this bit selects the transfer direction in "2-line unidirectional" mode. In a configuration with several slaves, this bit is set to 1 on the slaves that are not addressed, so that only the addressed slave drives its output and there is no data conflict on the data line.<br>0: full duplex (transmit and receive)<br>1: output disabled (receive-only mode) |
| 9 | SSM | RW | 0 | Software slave management.<br>When SSM is set, the level of the NSS pin is determined by the value of the SSI bit.<br>0: software slave management disabled<br>1: software slave management enabled |
| 8 | SSI | RW | 0 | Internal slave select.<br>This bit is effective only when SSM=1. It determines the level of NSS; I/O operations on the NSS pin have no effect. |
| 7 | LSBFIRST | RW | 0 | Frame format.<br>0: MSB sent first<br>1: LSB sent first<br>This bit must not be changed while communication is in progress. |
| 6 | SPE | RW | 0 | SPI enable.<br>0: SPI disabled<br>1: SPI enabled |
| 5:3 | BR[2:0] | RW | 0 | Baud rate control.<br>000: fPCLK/2<br>001: fPCLK/4<br>010: fPCLK/8<br>011: fPCLK/16<br>100: fPCLK/32<br>101: fPCLK/64<br>110: fPCLK/128<br>111: fPCLK/256<br>This field must not be changed while communication is in progress.<br>Note: in slave mode the fastest baud rate supported is fPCLK/4. |
| 2 | MSTR | RW | 0 | Master selection.<br>0: slave configuration<br>1: master configuration<br>This bit must not be changed while communication is in progress. |
| 1 | CPOL | RW | 0 | Clock polarity.<br>0: SCK low when idle<br>1: SCK high when idle<br>This bit must not be changed while communication is in progress. |
| 0 | CPHA | RW | 0 | Clock phase.<br>0: data sampling starts on the first clock edge<br>1: data sampling starts on the second clock edge<br>This bit must not be changed while communication is in progress. |

> Note (converter): the bit table lists bits 15:0 only; the register is printed as 16 bits.

#### 28.4.2. SPI control register 2 (SPI_CR2)

Address offset: 0x04, reset value: 0x0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:16 | Reserved | | - | Reserved |
| 15 | SLVFM | RW | 0 | Slave fast mode enable.<br>0: slave normal mode; in slave mode the fastest supported SPI clock is lower than pclk/4<br>1: slave fast mode; in slave mode the SPI clock can reach pclk/4<br>Note: when the SPI clock is lower than pclk/4, this bit must not be set. |
| 14 | LDMA_TX | RW | 0 | Last DMA transfer (transmit).<br>Defines whether the total number of DMA transmit data items is even or odd. Effective only when data length=8, the TXDMAEN bit is set and 16-bit write accesses are used. This bit can be written only when SPE=0.<br>0: the total number of data items to send is even<br>1: the total number of data items to send is odd |
| 13 | LDMA_RX | RW | 0 | Last DMA transfer (receive).<br>Defines whether the total number of DMA receive data items is even or odd. Effective only when data length=8, the RXDMAEN bit is set and 16-bit read accesses are used. This bit can be written only when SPE=0.<br>0: the total number of data items to receive is even<br>1: the total number of data items to receive is odd |
| 12 | FRXTH | RW | 0 | FIFO receive threshold.<br>Sets the RXFIFO threshold that triggers the RXNE event.<br>0: RXNE is generated if the FIFO level is greater than or equal to 1/2 (16-bit)<br>1: RXNE is generated if the FIFO level is greater than or equal to 1/4 (8-bit) |
| 11 | DS | RW | 0 | SPI transfer data length.<br>0: 8-bit data frame<br>1: 16-bit data frame |
| 10:8 | Reserved | | | |
| 7 | TXEIE | RW | 0 | Tx buffer empty interrupt enable.<br>0: TXE interrupt disabled<br>1: TXE interrupt enabled; an interrupt request is generated when TXE=1. |
| 6 | RXNEIE | RW | 0 | Rx buffer not empty interrupt enable.<br>0: RXNE interrupt disabled<br>1: RXNE interrupt enabled; an interrupt request is generated when RXNE=1. |
| 5 | ERRIE | RW | 0 | Error interrupt enable.<br>0: error interrupt disabled<br>1: error interrupt enabled; an interrupt request is generated when CRCERR, OVR or MODF is 1. |
| 4:3 | Reserved | RES | - | Reserved |
| 2 | SSOE | RW | 0 | SS output enable.<br>0: SS output disabled in master mode; the device can work in a multi-master configuration<br>1: SS output enabled in master mode; the device cannot work in a multi-master configuration |
| 1 | TXDMAEN | RW | 0 | Tx buffer DMA enable.<br>0: Tx buffer DMA disabled<br>1: Tx buffer DMA enabled; a DMA request is issued when TXE=1. |
| 0 | RXDMAEN | RW | 0 | Rx buffer DMA enable.<br>0: Rx buffer DMA disabled<br>1: Rx buffer DMA enabled; a DMA request is issued when TXE=1. |

> Note (converter): for RXDMAEN the PDF prints "when TXE=1"; per [28.3.9.5](#28395-communication-using-dma) the Rx
> request is issued when RXNE=1. ERRIE mentions CRCERR although this SPI has no CRC error flag. The bit-layout grid
> shows bits 15:0 only; it marks bits 10:8 "Res" with access "RW" and bits 4:3 with no access, as printed.

Note:

FRXTH and DS give 4 combinations in total, but the software flow is restricted as follows:

1. If DS=F is configured (that is, transfer data length 16), this bit must be 0.
2. If DS=7 is configured (that is, transfer data length 8), two cases are distinguished:
   1. If the communication is 1 data frame, this bit must be set to 1.
   2. If the communication is more than 1 data frame, this bit is cleared to 0.

> Note (converter): "DS=F" and "DS=7" are printed although DS is a single bit (1 = 16-bit, 0 = 8-bit); "this bit"
> means FRXTH.

#### 28.4.3. SPI status register (SPI_SR)

Address offset: 0x08, reset value: 0x0002

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 31:13 | Reserved | RES | - | Reserved |
| 12:11 | FTLVL | R | 0 | FIFO transmit level. Set and cleared by hardware.<br>00: FIFO empty<br>01: 1/4 FIFO<br>10: 1/2 FIFO<br>11: FIFO full (above the 1/2 FIFO threshold the FIFO is considered full) |
| 10:9 | FRLVL | R | 0 | FIFO receive level. Set and cleared by hardware.<br>00: FIFO empty<br>01: 1/4 FIFO<br>10: 1/2 FIFO<br>11: FIFO full |
| 7 | BSY | R | 0 | Busy flag.<br>0: SPI not busy<br>1: SPI is communicating, or the transmit buffer is not empty. |
| 6 | OVR | R | 0 | Overrun flag.<br>0: no overrun error<br>1: overrun error occurred<br>Set by hardware, reset by a software sequence (the overflow and underflow sequences differ). |
| 5 | MODF | R | 0 | Mode fault.<br>0: no mode fault<br>1: mode fault occurred<br>Set by hardware, reset by a software sequence. |
| 4:2 | Reserved | | 0 | |
| 1 | TXE | R | 1 | Transmit buffer empty.<br>0: transmit buffer not empty<br>1: transmit buffer empty |
| 0 | RXNE | R | 0 | Receive buffer not empty.<br>1: receive buffer not empty<br>0: receive buffer empty |

> Note (converter): bit 8 is not listed in the bit table; the bit-layout grid shows it as "Res".

#### 28.4.4. SPI data register (SPI_DR)

Address offset: 0x0C, reset value: 0x0000

| Bit | Name | R/W | Reset value | Function |
| --- | --- | --- | --- | --- |
| 15:0 | DR[15:0] | RW | 0 | Data register.<br>Data to transmit or received data.<br>The data register is the interface to the RxFIFO and TxFIFO. A read actually accesses the RxFIFO, a write actually accesses the TxFIFO.<br>Note: depending on the DS bit (data frame width selection), data is transmitted or received as 8 or 16 bits.<br>For 8-bit data frames, the data register transmits and receives right-aligned 8-bit data. In receive mode DR[15:8] is set to 0 by hardware.<br>For 16-bit data frames, the data register is 16 bits and the whole DR[15:0] is used for transmit and receive. |

#### 28.4.5. SPI register map

*SPI register map*

| Offset | Register | Reset value | Bits (15 to 0) |
| --- | --- | --- | --- |
| 0x00 | SPI_CR1 | 0x0000 | 15 BIDIMODE, 14 BIDIOE, 13:11 Res., 10 RXONLY, 9 SSM, 8 SSI, 7 LSBFIRST, 6 SPE, 5:3 BR[2:0], 2 MSTR, 1 CPOL, 0 CPHA |
| 0x04 | SPI_CR2 | 0x0000 | 15 SLVFM, 14 LDMA_TX, 13 LDMA_RX, 12 FRXTH, 11 DS, 10:8 Res., 7 TXEIE, 6 RXNEIE, 5 ERRIE, 4:3 Res., 2 SSOE, 1 TXDMAEN, 0 RXDMAEN |
| 0x08 | SPI_SR | 0x0002 | 15:13 Res., 12:11 FTLVL[1:0], 10:9 FRLVL[1:0], 8 Res., 7 BSY, 6 OVR, 5 MODEF, 4:2 Res., 1 TXE, 0 RXNE |
| 0x0C | SPI_DR | 0x0000 | 15:0 DR[15:0] |

> Note (converter): the register map is printed without a table number and with one column per bit; it is condensed
> here. The map names SPI_SR bit 5 "MODEF" (the bit table calls it MODF). The SPI1 and SPI2 base addresses are in the
> peripheral register address table of [chapter 3](#3-memory-and-bus-architecture).

## 29. Debug support

PDF pages 404-411. Summary (converter).

Sections: 29.1. Overview, 29.2. Pin assignment and debug port pins, 29.3. ID code and locking mechanism, 29.4. SWD debug
port, 29.5. Core debug, 29.6. BPU break point unit, 29.7. DWT data watchpoint, 29.8. MCU debug module (DBGMCU), 29.9.
DBG registers (DBG_IDCODE, DBGMCU_CR, DBG_APB_FZ1, DBG_APB_FZ2, register map).

Debug is through serial wire (SWDIO on PA13, SWCLK on PA14) with the Cortex-M0+ SW-DP, BPU and DWT. After power-up the
hardware loads DBG_IDCODE (at 0x4001 5800) from the factory configuration byte at 0x1FFF 0FF8; tools such as Keil and
IAR use it. DBGMCU_CR keeps the debug connection in stop mode (DBG_STOP), and the freeze registers stop timers,
watchdogs, RTC and LPTIM while the core is halted.

## 30. Version history

PDF page 412. Translated in full.

| Version | Date | Changes |
| --- | --- | --- |
| V1.0 | 2021.10.20 | First edition |
| V1.1 | 2022.04.13 | 1. Table 4-5: parameters changed<br>2. Description of the status register (USART_SR) changed<br>3. Figure 15-1: comparator block diagram changed |
| V1.2 | 2022.07.26 | 1. Format changed |
