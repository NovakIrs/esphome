# Puya PY32F030/003/002A - AN1014 application note: SPI usage notes (V1.1, Chinese edition)

| | |
| --- | --- |
| Vendor | Puya Semiconductor (Shanghai) Co., Ltd. |
| Title (as printed) | "AN1014 应用笔记 PY32F030/003/002A 系列 SPI 的应用注意事项" ("AN1014 application note - PY32F030/003/002A series SPI usage notes") |
| Version (as printed) | V1.1 (last row of the version history) |
| Date (as printed) | 2022.10.24 (version history) |
| Copyright (as printed) | "Puya Semiconductor Co., Ltd." (no copyright line; important notice on the last page) |
| Source file | [AN1014_PY32F0_SPI_Application_Notes-zh.pdf](../raw/AN1014_PY32F0_SPI_Application_Notes-zh.pdf), 11 pages |
| Downloaded | 2026-12-03 from <https://raw.githubusercontent.com/decaday/PY32_Docs/main/PY32F030_003_002A/ApplicationNote/AN1014_PY32F030_PY32F003_PY32F002A%E7%B3%BB%E5%88%97_SPI%E7%9A%84%E5%BA%94%E7%94%A8%E6%B3%A8%E6%84%8F%E4%BA%8B%E9%A1%B9.pdf> (GitHub mirror of the Puya documents) |
| File sha256 | `61bbf78476c599e0b0d43d53c11f65c59cdc5f59e0e6f4ac59550233e2543ff6` |
| Content of this file | Full English translation of the PDF |

The whole body is the converter's English translation of the Chinese text. Code listings are kept exactly as printed;
their Chinese comments are kept and translated in a note below each listing. Page headers ("PY32F030/003 系列 SPI
的应用注意事项 AN1014"), footers ("Puya Semiconductor N / 11") and the "PUYA CONFIDENTIAL" watermark were removed.
Lines starting with "> Note (converter):" were added by the converter.

> Note (converter): relevance for the HLK-LD2410S: its PY32F030 firmware uses SPI1 as a slave with DMA and SPI2 as a
> master, so sections [4](#4-how-to-configure-the-slave-when-spi-is-a-slave-and-sck-is-pclk4),
> [5](#5-sck-requirements-when-spi-is-a-slave) and [7](#7-spi-transmit-and-receive-with-dma) apply directly.

## Contents

- [Preface](#preface)
- [1 Maximum SPI frequency](#1-maximum-spi-frequency)
- [2 How to handle the SPI TX FIFO](#2-how-to-handle-the-spi-tx-fifo)
- [3 How to receive in half-duplex mode when SPI is the master](#3-how-to-receive-in-half-duplex-mode-when-spi-is-the-master)
- [4 How to configure the slave when SPI is a slave and SCK is PCLK/4](#4-how-to-configure-the-slave-when-spi-is-a-slave-and-sck-is-pclk4)
- [5 SCK requirements when SPI is a slave](#5-sck-requirements-when-spi-is-a-slave)
- [6 Connecting two PY32F030/003/002A SPIs as master and slave](#6-connecting-two-py32f030003002a-spis-as-master-and-slave)
- [7 SPI transmit and receive with DMA](#7-spi-transmit-and-receive-with-dma)
- [8 Version history](#8-version-history)
- [Important notice](#important-notice)

## Preface

The serial peripheral interface (SPI) of the PY32F030/003/002A lets the chip communicate with external devices in
half-duplex, full-duplex or simplex synchronous serial mode. The interface can be configured as master, providing the
communication clock (SCK) to the external slave device. It can also work as a slave. It can be used for many purposes,
including two-wire simplex synchronous transfer with one bidirectional data line.

This application note helps users understand the points to watch when using the SPI module of the PY32F030/003/002A.

In this document, PY32 refers only to the product series listed in Table 1.

*Table 1. Applicable products*

| Type | Product series |
| --- | --- |
| Microcontroller series | PY32F030, PY32F003, PY32F002A |

## 1 Maximum SPI frequency

### 1.1 Notes

- When communicating with the SPI module of a PY32 device, the ratio between PCLK and the SPI clock frequency SCK
  must be taken into account to keep the data transfer reliable. Table 1-1 gives the recommended clock configuration
  of the SPI in each mode.

*Table 1-1. SPI frequency limit in each mode*

| Mode | Description |
| --- | --- |
| Master | In master mode the SCK frequency is at most PCLK/4 |
| Slave | In slave mode the SCK frequency is at most PCLK/4 |

### 1.2 Procedure

- Define a variable `SpiHandle` of type `SPI_HandleTypeDef` and initialise each member of `SpiHandle`.
- For the member `BaudRatePrescaler` of `SpiHandle`, whether the SPI is master or slave, set at most
  `SPI_BAUDRATEPRESCALER_4` (divide by 4); configure it for the actual application.
- Initialise the SPI module.
- Communicate over SPI.

### 1.3 Code example

```c
SPI_HandleTypeDef SpiHandle;
…
/* Set the SPI parameters */
SpiHandle.Instance                   = SPIx;
//设置 SPI SCK 的大小
SpiHandle.Init.BaudRatePrescaler     = SPI_BAUDRATEPRESCALER_4;
SpiHandle.Init.Direction             = SPI_DIRECTION_2LINES;
SpiHandle.Init.CLKPhase              = SPI_PHASE_1EDGE;
SpiHandle.Init.CLKPolarity           = SPI_POLARITY_LOW;
SpiHandle.Init.DataSize              = SPI_DATASIZE_8BIT;
SpiHandle.Init.FirstBit              = SPI_FIRSTBIT_MSB;
SpiHandle.Init.TIMode                = SPI_TIMODE_DISABLE;
SpiHandle.Init.CRCCalculation        = SPI_CRCCALCULATION_DISABLE;
SpiHandle.Init.CRCPolynomial         = 7;
SpiHandle.Init.CRCLength             = SPI_CRC_LENGTH_8BIT;
SpiHandle.Init.NSS                   = SPI_NSS_SOFT;
SpiHandle.Init.NSSPMode              = SPI_NSS_PULSE_DISABLE;
SpiHandle.Init.Mode                  = SPI_MODE_MASTER;
if(HAL_SPI_Init(&SpiHandle) != HAL_OK)
{
   /* Initialization Error */
   Error_Handler();
}
```

> Note (converter): comment translation: `//设置 SPI SCK 的大小` = "set the SPI SCK frequency".

## 2 How to handle the SPI TX FIFO

### 2.1 Notes

- By design of the SPI module, data written to the SPI TX FIFO cannot be cleared while it has not been sent yet.
- If the TX FIFO is full, further writes to SPI_DR are ignored and do not overwrite the data in the TX FIFO.
- In a real application, if the user wants to overwrite the data in the TX FIFO, this can be done with the procedure
  in [2.2](#22-procedure).

### 2.2 Procedure

- First reset the SPI module. For SPI1, for example, set the SPI1_RST bit in RCC->RCC_APB1RST2 and then clear it to
  0 to complete the reset of the SPI1 module.
- Initialise the SPI module.
- Communicate over SPI.

> Note (converter): "RCC->RCC_APB1RST2" is printed as such. In the reference manual SPI1RST is a bit of RCC_APBRSTR2
> (SPI2RST is in RCC_APBRSTR1); see [RCC_APBRSTR2](py32f030-reference-manual-v1.2-zh.md#8612-apb-peripheral-reset-register-2-rcc_apbrstr2).

### 2.3 Code example

```c
  /*复位 SPI1*/
__RCC_SPI1_FORCE_RESET();
__RCC_SPI1_RELEASE_RESET();
/* Set the SPI parameters */
…
if(HAL_SPI_Init(&SpiHandle) != HAL_OK)
{
      /* Initialization Error */
      Error_Handler();
}
```

> Note (converter): comment translation: `/*复位 SPI1*/` = "reset SPI1".

## 3 How to receive in half-duplex mode when SPI is the master

### 3.1 Notes

- In half-duplex master receive mode, after the master has finished receiving, it sends SCK for one more frame (8
  extra SCK clocks for the 8-bit data format, 16 extra SCK clocks for the 16-bit data format), as shown in Figure 3-1.

![Half-duplex master receive waveform](img/an1014-py32f0-spi-application-notes-zh/AN1014_PY32F0_SPI_Application_Notes-zh.pdf-4-0.png)

*Figure 3-1. Half-duplex master receiving data: logic analyser trace of 10 received bytes (01 to 0A); the red box marks
the 11th frame of SCK clocks that the master sends after the last byte.*

- The figure shows the waveform of receiving 10 bytes in half-duplex master receive mode: after the data has been
  received, the master sends SCK for 1 more byte. In a real application users should solve this with the procedure in
  [3.2](#32-procedure).

### 3.2 Procedure

Solution 1: use full-duplex mode instead of half-duplex mode

- Define a variable `SpiHandle` of type `SPI_HandleTypeDef` and initialise each member of `SpiHandle`.
- Set the member `Direction` of `SpiHandle` to `SPI_DIRECTION_2LINES` to use full-duplex mode.
- For interrupt mode communication, use the `HAL_SPI_TransmitReceive` interface instead of the `HAL_SPI_Receive`
  interface; DMA mode is handled the same way as interrupt mode. See the code example in [3.3](#33-code-example).

Solution 2:

- When receiving, receive one frame more and discard it. If the user expects to receive `datalen` items, this solution
  receives `datalen+1` items, as follows:
  `HAL_SPI_Receive(&SpiHandle, (uint8_t *)RxBuff, datalen+1, 0xFFFFFFFF)；`
- Then discard the last frame received in `RxBuff`; this solves the problem.

### 3.3 Code example

The following is the example for solution 1.

```c
SPI_HandleTypeDef SpiHandle;
…
/* Set the SPI parameters */
SpiHandle.Instance                    = SPIx;
SpiHandle.Init.BaudRatePrescaler      = SPI_BAUDRATEPRESCALER_4;
//全双工配置
SpiHandle.Init.Direction              = SPI_DIRECTION_2LINES;
SpiHandle.Init.CLKPhase               = SPI_PHASE_1EDGE;
SpiHandle.Init.CLKPolarity            = SPI_POLARITY_LOW;
SpiHandle.Init.DataSize               = SPI_DATASIZE_8BIT;
SpiHandle.Init.FirstBit               = SPI_FIRSTBIT_MSB;
SpiHandle.Init.TIMode                 = SPI_TIMODE_DISABLE;
SpiHandle.Init.CRCCalculation         = SPI_CRCCALCULATION_DISABLE;
SpiHandle.Init.CRCPolynomial          = 7;
SpiHandle.Init.CRCLength              = SPI_CRC_LENGTH_8BIT;
SpiHandle.Init.NSS                    = SPI_NSS_SOFT;
SpiHandle.Init.NSSPMode               = SPI_NSS_PULSE_DISABLE;
SpiHandle.Init.Mode                   = SPI_MODE_MASTER;
if(HAL_SPI_Init(&SpiHandle) != HAL_OK)
{
     /* Initialization Error */
    Error_Handler();
}
while(1)
{
  //全双工通信
  HAL_SPI_TransmitReceive(&SpiHandle,(uint8_t *)aTxBuffer,(uint8_t *)aRxBuffer,len,TIMEOUT );
  while(HAL_SPI_GetState(&SpiHandle) != HAL_SPI_STATE_READY);
}
```

> Note (converter): comment translation: `//全双工配置` = "full-duplex configuration" (the line after it is printed in
> bold); `//全双工通信` = "full-duplex communication". The call in solution 2 ends with a full-width semicolon `；` in
> the PDF, kept as printed.

## 4 How to configure the slave when SPI is a slave and SCK is PCLK/4

### 4.1 Notes

- The SLVFM bit in the SPI_CR2 register must be set. This bit enables the SPI slave fast speed mode; when the SCK
  speed is lower than PCLK/4, this bit must not be set.

### 4.2 Procedure

- Define a variable `SpiHandle` of type `SPI_HandleTypeDef` and initialise each member of `SpiHandle`.
- Initialise the SPI module.
- Set the SLVFM bit in the SPI_CR2 register.
- Communicate over SPI.

### 4.3 Code example

```c
SPI_HandleTypeDef SpiHandle;
…
/* Set the SPI parameters */
SpiHandle.Instance                     = SPIx;
//设置 SPI SCK 的大小
SpiHandle.Init.BaudRatePrescaler       = SPI_BAUDRATEPRESCALER_4;
SpiHandle.Init.Direction               = SPI_DIRECTION_2LINES;
SpiHandle.Init.CLKPhase                = SPI_PHASE_1EDGE;
SpiHandle.Init.CLKPolarity             = SPI_POLARITY_LOW;
SpiHandle.Init.DataSize                = SPI_DATASIZE_8BIT;
SpiHandle.Init.FirstBit                = SPI_FIRSTBIT_MSB;
SpiHandle.Init.TIMode                  = SPI_TIMODE_DISABLE;
SpiHandle.Init.CRCCalculation          = SPI_CRCCALCULATION_DISABLE;
SpiHandle.Init.CRCPolynomial           = 7;
SpiHandle.Init.CRCLength               = SPI_CRC_LENGTH_8BIT;
SpiHandle.Init.NSS                     = SPI_NSS_SOFT;
SpiHandle.Init.NSSPMode                = SPI_NSS_PULSE_DISABLE;
SpiHandle.Init.Mode                    = SPI_MODE_SLAVE;
if(HAL_SPI_Init(&SpiHandle) != HAL_OK)
{
     /* Initialization Error */
     Error_Handler();
}

SPIx->SPI_CR2 |= SPI_CR2_SLVFM;// 使能从机 fast speed mode
```

> Note (converter): comment translation: `//设置 SPI SCK 的大小` = "set the SPI SCK frequency";
> `// 使能从机 fast speed mode` = "enable slave fast speed mode".

## 5 SCK requirements when SPI is a slave

### 5.1 Notes

- When the SPI module is in slave mode, the SCK speed is limited, because of the internal design of the SPI. For the
  choice and configuration of SCK, see Table 4-1.

*Table 4-1. SCK configuration in SPI slave mode*

| SCK frequency | Configuration required |
| --- | --- |
| SCK ≤ 6M | No baud rate configuration needed. If SCK and PCLK are configured so that SCK = PCLK/4, SLVFM must be set; otherwise the SLVFM bit must not be set |
| SCK = 8M | 1. HSI set to 16M, PCLK configured to 32M<br>2. Baud rate configured to PCLK/4<br>3. SLVFM must be set |
| SCK = 11.6M | 1. HSI set to 22.12M, PCLK configured to 44.24M<br>2. Baud rate configured to PCLK/4<br>3. SLVFM must be set |
| SCK = 12M | 1. HSI set to 24M, PCLK configured to 48M<br>2. Baud rate configured to PCLK/4<br>3. SLVFM must be set |
| Other frequencies | Not supported for now |

- In slave mode the SPI module requires an SCK duty cycle of 45% to 55%. Take special care with a master that is an
  SPI emulated with GPIO; using a GPIO-emulated SPI as master is not recommended.

> Note (converter): the table is numbered "4-1" although it is in section 5 (printed as such). "HSI 16M, PCLK 32M"
> means the PLL doubles HSI.

## 6 Connecting two PY32F030/003/002A SPIs as master and slave

### 6.1 Notes

- With SCK at PCLK/4, communication fails when one PY32F030/003/002A SPI is the master and another is the slave.

### 6.2 Solutions

- Solution 1: use another prescaler so that SCK is PCLK/8 or lower.
- Solution 2: replace either the master or the slave by an SPI from another manufacturer.

## 7 SPI transmit and receive with DMA

### 7.1 Notes

- When the SPI sends and receives data by DMA, it is recommended to give the DMA receive channel a higher priority than
  the DMA transmit channel. By default the DMA channel priority follows the channel number from high to low, that is
  CH1 > CH2 > CH3.

## 8 Version history

| Version | Date | Changes |
| --- | --- | --- |
| V0.1 | 2021.10.15 | First edition |
| V1.0 | 2022.06.30 | Format changed |
| V1.1 | 2022.10.24 | PY32F002A content added |

## Important notice

Puya Semiconductor Co., Ltd.

IMPORTANT NOTICE
Puya Semiconductor reserves the right to make changes without further notice to any products or specifications herein.
Puya Semiconductor does not assume any responsibility for use of any its products for any particular purpose, nor does
Puya Semiconductor assume any liability arising out of the application or use of any its products or circuits. Puya
Semiconductor does not convey any license under its patent rights or other rights nor the rights of others.

> Note (converter): the important notice is printed in English in the PDF and is reproduced as printed.
