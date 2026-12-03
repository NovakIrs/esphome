# Puya PY32F030 - ANSA-1002 PY32F030 series application guide: interrupt vector remapping (V1.0, Chinese edition)

| | |
| --- | --- |
| Vendor | Puya Semiconductor (Shanghai) Co., Ltd. |
| Title (as printed) | "应用指南 PY32F030系列应用指南 -中断向量重新映射" ("Application guide - PY32F030 series application guide - interrupt vector remapping") |
| Version (as printed) | V1.0 (version history; the document number ANSA-1002 is only in the file name) |
| Date (as printed) | 2022.03.04 (version history) |
| Copyright (as printed) | "Puya Semiconductor Co., Ltd." (no copyright line; important notice on the last page) |
| Source file | [ANSA-1002_PY32F030_Interrupt_Vector_Remapping-zh-V1.0.pdf](../raw/ANSA-1002_PY32F030_Interrupt_Vector_Remapping-zh-V1.0.pdf), 7 pages |
| Downloaded | 2026-12-03 from <https://raw.githubusercontent.com/decaday/PY32_Docs/main/PY32F030_003_002A/ApplicationNote/ANSA-1002%20PY32F030%E7%B3%BB%E5%88%97%E4%B8%AD%E6%96%AD%E5%90%91%E9%87%8F%E6%98%A0%E5%B0%84%E5%BA%94%E7%94%A8%E6%8C%87%E5%8D%97%20V1.0.pdf> (GitHub mirror of the Puya documents) |
| File sha256 | `860eaad5117f5f80e5d92009a3c4028b402a2eec529eee23177e6ba886f2b0c9` |
| Content of this file | Full English translation of the PDF; the code listings (screenshots in the PDF) transcribed as text |

The whole body is the converter's English translation of the Chinese text. Page headers ("应用指南", "Application
guide"), footers ("Puya Semiconductor Page N of 7") and the "PUYA CONFIDENTIAL" watermark were removed. Lines starting
with "> Note (converter):" were added by the converter.

The code listings are screenshots of the Keil editor in the PDF. They are transcribed character by character, Chinese
comments included (translated in a note below each listing); the editor line numbers are not part of the code and are
given in the note. In the [1.2.1](#121-code-description) listing the editor shows tabs and spaces as visible marks
(arrows and dots); they are reproduced as tab and space characters. The screenshots are kept next to the
transcription.

> Note (converter): relevance for the HLK-LD2410S: its PY32F030 firmware has an IAP bootloader at 0x08000000 and the
> application at 0x08002C00 (this note uses 0x08002000 as its example). The method here (copy the application vector
> table to the start of SRAM and point SCB->VTOR at it) is what this note prescribes for such an application; see also
> [the SYSCFG memory remap](py32f030-reference-manual-v1.2-zh.md#1011-syscfg-configuration-register-1-syscfg_cfgr1) in the
> reference manual.

## Contents

- [1 Introduction](#1-introduction)
  - [1.1 Principle](#11-principle)
  - [1.2 Notes on jumping from the bootloader to the APP](#12-notes-on-jumping-from-the-bootloader-to-the-app)
  - [1.3 IAP code](#13-iap-code)
  - [1.4 APP code](#14-app-code)
- [2 Version history](#2-version-history)
- [Important notice](#important-notice)

## 1 Introduction

The PY32F030 series microcontrollers use a high-performance 32-bit ARM® Cortex®-M0+ core. The boot mode is latched on
the 4th system clock after a system reset. The usual boot mode is boot from main flash, where 0x800 0000 is aligned with
0x0000 0000 of the boot memory space. The top-of-stack value is fetched from address 0x0000 0000, then execution starts
from address 0x0000 0004 of the boot memory.

In some applications the customer code does not run from the start address of main flash (0x800 0000). For example,
when a user-defined boot program (IAP) upgrades the user application (APP), the interrupt vector table must be
remapped. This application note explains how to remap the interrupt vector table.

### 1.1 Principle

On the PY32F030 series the interrupt vector table must be copied from the internal flash to RAM and then the SCB->VTOR
register must be set; only then does the APP run correctly. In the diagram below the APP vector table is copied to the
start address of RAM and SCB->VTOR is also set to the start address of RAM.

```text
                 +-----------------------------+  0x2000 1FFF
                 |             RAM             |
                 |                             |
           +---> | copied APP vector table     |  0x2000 0000
           |     +-----------------------------+
           |     |            other            |
           |     +-----------------------------+  0x0800 FFFF
      copy |     |                             |
           |     |                             |
           +---- | APP vector table            |  0x0800 2000
                 +-----------------------------+
                 |             IAP             |
                 | IAP vector table            |  0x0800 0000
                 +-----------------------------+
```

*Figure 1. Memory layout with IAP and APP: the APP vector table at 0x0800 2000 is copied ("复制") to the start of RAM at
0x2000 0000. Labels in the drawing: "复制后的APP向量表" ("copied APP vector table"), "APP向量表" ("APP vector table"),
"IAP向量表" ("IAP vector table").*

> Note (converter): the figure is a vector drawing in the PDF, reproduced above as text.

For details see the demo examples, IAP and APP code.

### 1.2 Notes on jumping from the bootloader to the APP

When the boot program jumps to the APP and the bootloader system clock is the PLL, the system clock must be switched to
HIS before jumping to the APP; otherwise the program does not work correctly.

> Note (converter): "HIS" is printed; HSI (the internal high-speed oscillator) is meant, as the code below shows.

#### 1.2.1 Code description

![Bootloader main(): switch back to HSI before the jump](img/ansa-1002-py32f030-interrupt-vector-remapping-v1.0-zh/ANSA-1002_PY32F030_Interrupt_Vector_Remapping-zh-V1.0.pdf-3-0.png)

*Figure 2. Bootloader `main()` that switches the system clock back to HSI before jumping to the APP (editor
screenshot).*

```c
int main(void)
{
	/* 配置系统时钟为PLL */
	SystemClock_Config();
	  	
	updata_flag = *((unsigned int *)ApplicationUpdateFlagAddr);

	if(updata_flag != 0x78563412)
	{
		/* 重新配置系统时钟为HSI */
		LL_RCC_SetSysClkSource(LL_RCC_SYS_CLKSOURCE_HSISYS);
	  while(LL_RCC_GetSysClkSource() != LL_RCC_SYS_CLKSOURCE_STATUS_HSISYS)
  {
  }
	  /* 程序跳转至APP */
	  Jump_App();
	} 
	
```

> Note (converter): comment translations: `/* 配置系统时钟为PLL */` = "configure the system clock as PLL";
> `/* 重新配置系统时钟为HSI */` = "reconfigure the system clock as HSI"; `/* 程序跳转至APP */` = "program jumps to the
> APP". The screenshot is cut off after the last line shown (no closing brace of `main` is visible). `updata_flag` is
> spelled so in the code. The fourth line holds only whitespace (tab, two spaces, tab); the line `}` after `Jump_App();`
> ends with a space.

### 1.3 IAP code

#### 1.3.1 Code description

![IAP main(): jump to the application](img/ansa-1002-py32f030-interrupt-vector-remapping-v1.0-zh/ANSA-1002_PY32F030_Interrupt_Vector_Remapping-zh-V1.0.pdf-3-2.png)

*Figure 3. IAP `main()` that checks the stack pointer of the application and jumps to it (editor screenshot, lines 30
to 62).*

```c
int main(void)
{
  BSP_PB_Init(BUTTON_KEY,BUTTON_MODE_GPIO);
 /* Test if Key push-button on PY32F030 Start_kit Board is pressed */
  if (BSP_PB_GetState(BUTTON_KEY) == GPIO_PIN_RESET)
  {
    /* If Key is pressed, execute user code */
//    IAP_Init();
  }
  else
  {/* Keep the user application running */

    /* Test if user code is programmed starting from address "APPLICATION_ADDRESS" */
    if (((*(__IO uint32_t*)APPLICATION_ADDRESS) & 0x2FFE0000 ) == 0x20000000)
    {
      /* Jump to user application */
      JumpAddress = *(__IO uint32_t*) (APPLICATION_ADDRESS + 4);
      Jump_To_Application = (pFunction) JumpAddress;

      /* Initialize user application's Stack Pointer */
      __set_MSP(*(__IO uint32_t*) APPLICATION_ADDRESS);

      /* Jump to application */
      Jump_To_Application();
    }
  }

  /* Infinite loop */
  while (1)
  {
  }

}
```

> Note (converter): editor lines 30 to 62. Indentation is two spaces per level as shown in the screenshot; line 33
> (`/* Test if Key ... */`) is indented by one space.

#### 1.3.2 MDK configuration

![Keil MDK target options of the IAP project](img/ansa-1002-py32f030-interrupt-vector-remapping-v1.0-zh/ANSA-1002_PY32F030_Interrupt_Vector_Remapping-zh-V1.0.pdf-4-0.png)

*Figure 4. Keil MDK "Options for Target 'Target 1'", tab Target, of the IAP project (device Puya PY32F030x8, Xtal
12.0 MHz, Use MicroLIB): IROM1 start 0x8000000, size 0x2000 (startup); IRAM1 start 0x20000000, size 0x2000. Both rows
are framed in red.*

### 1.4 APP code

#### 1.4.1 Code description

![APP main(): copy the vector table to SRAM and set VTOR](img/ansa-1002-py32f030-interrupt-vector-remapping-v1.0-zh/ANSA-1002_PY32F030_Interrupt_Vector_Remapping-zh-V1.0.pdf-4-2.png)

*Figure 5. APP `main()` that copies its 48-entry vector table to SRAM and sets SCB->VTOR (editor screenshot, lines 31
to 51).*

```c
int main(void)
{
    uint32_t i;
    //初始化所有外设，flash接口，systick
    HAL_Init();

  /* Copy the vector table from the Flash (mapped at the base of the application
   load address 0x08002000) to the base address of the SRAM at 0x20000000. */
    for(i = 0; i < 48; i++)
    {
      VectorTable[i] = *(__IO uint32_t*)(APPLICATION_ADDRESS + (i<<2));
    }

    SCB->VTOR = SRAM_BASE;
    TIM14_init();

    while (1)
    {
    }
}
```

> Note (converter): editor lines 31 to 51 (line 51 is empty). Comment translation: `//初始化所有外设，flash接口，systick`
> = "initialise all peripherals, the flash interface, systick". The comment block on lines 37 to 38 is indented by two
> spaces and its second line by three, as shown.

#### 1.4.2 MDK configuration

![Keil MDK target options of the APP project](img/ansa-1002-py32f030-interrupt-vector-remapping-v1.0-zh/ANSA-1002_PY32F030_Interrupt_Vector_Remapping-zh-V1.0.pdf-5-0.png)

*Figure 6. Keil MDK "Options for Target 'Target 1'", tab Target, of the APP project (device Puya PY32F030x8, Xtal
12.0 MHz, Use MicroLIB): IROM1 start 0x8002000, size 0xE000 (startup); IRAM1 start 0x200000C0, size 0x2000.*

> Note (converter): the APP RAM starts at 0x200000C0 so that the first 0xC0 bytes (48 vectors x 4 bytes) of SRAM stay
> free for the copied vector table. The IRAM1 size is still printed as 0x2000, so the region as entered runs 0xC0 bytes
> past 0x20001FFF, the end of RAM in [Figure 1](#11-principle).

## 2 Version history

| Version | Date | Changes | Author |
| --- | --- | --- | --- |
| V1.0 | 2022.03.04 | First edition | LSQ |

## Important notice

Puya Semiconductor Co., Ltd.

IMPORTANT NOTICE
Puya Semiconductor reserves the right to make changes without further notice to any products or specifications herein.
Puya Semiconductor does not assume any responsibility for use of any its products for any particular purpose, nor does
Puya Semiconductor assume any liability arising out of the application or use of any its products or circuits. Puya
Semiconductor does not convey any license under its patent rights or other rights nor the rights of others.

> Note (converter): the important notice is printed in English in the PDF and is reproduced as printed.
