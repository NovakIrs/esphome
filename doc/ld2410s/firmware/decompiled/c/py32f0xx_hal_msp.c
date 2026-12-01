// MSP init/deinit (pins, clocks, NVIC for each peripheral): the project file from the PY32 template.
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== spi_msp_deinit @ 08005dd4 =====

/* Name: high confidence. SPI2 (0x40003800): RCC APBRSTR1 bit14 reset, GPIO deinit PB2, PA8/9/10 */

void spi_msp_deinit(undefined4 *param_1)

{
  uint uVar1;
  
  if ((undefined *)*param_1 == &DAT_40003800) {
    uVar1 = DAT_4002102c;
    DAT_4002102c = uVar1 | 0x4000;
    uVar1 = DAT_4002102c;
    DAT_4002102c = uVar1 & 0xffffbfff;
    gpio_deinit(0x50000400,4);
    gpio_deinit(0x50000000,0x100);
    gpio_deinit(0x50000000,0x200);
    gpio_deinit(0x50000000,0x400);
  }
  return;
}


// ===== spi_msp_init @ 08005e30 =====

/* Name: high confidence. SPI2 clock enable (APBENR1 bit14), GPIOA/B clock, AF init PB2 and PA8/9/10
    */

void spi_msp_init(undefined4 *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 *local_c;
  
  if ((undefined *)*param_1 == &DAT_40003800) {
    uVar1 = DAT_4002103c;
    DAT_4002103c = uVar1 | 0x4000;
    uVar2 = DAT_4002103c;
    uVar1 = DAT_40021034;
    DAT_40021034 = uVar1 | 1;
    uVar2 = DAT_40021034;
    uVar1 = DAT_40021034;
    DAT_40021034 = uVar1 | 2;
    uVar2 = DAT_40021034;
    local_20 = 4;
    local_1c = 2;
    local_18 = 1;
    local_14 = 3;
    local_10 = 1;
    local_c = param_1;
    gpio_init(0x50000400,&local_20);
    local_20 = 0x700;
    local_1c = 2;
    local_18 = 1;
    local_14 = 3;
    local_10 = 0;
    gpio_init(0x50000000,&local_20);
  }
  return;
}


// ===== lptim_msp_init @ 08008478 =====

/* Name: low confidence. empty weak MSP hook called from lptim_init */

void lptim_msp_init(void)

{
  return;
}


// ===== hal_msp_init @ 08008480 =====

/* Name: medium confidence. sets prio and enables NVIC IRQ 17 (LPTIM1); called from hal_init */

void hal_msp_init(void)

{
  hal_nvic_set_priority(0x11,1,0);
  hal_nvic_enable_irq(0x11);
  return;
}


// ===== hal_spi1_msp_deinit @ 0800935c =====

/* Name: high confidence. SPI1 0x40013000: RCC APBRSTR2 bit12 pulse, GPIO deinit PA5/PA6/PA7, PB0 */

void hal_spi1_msp_deinit(undefined4 *param_1)

{
  uint uVar1;
  
  if ((undefined *)*param_1 == &DAT_40013000) {
    uVar1 = DAT_40021030;
    DAT_40021030 = uVar1 | 0x1000;
    uVar1 = DAT_40021030;
    DAT_40021030 = uVar1 & 0xffffefff;
    gpio_deinit(0x50000000,0x20);
    gpio_deinit(0x50000000,0x40);
    gpio_deinit(0x50000000,0x80);
    gpio_deinit(0x50000400,1);
  }
  return;
}


// ===== hal_spi1_msp_init @ 080093b0 =====

/* Name: high confidence. SPI1 clocks, GPIO AF PA5-7/PB0, DMA ch2 (0x4002001C) RX circular init,
   NVIC IRQ10 */

void hal_spi1_msp_init(undefined4 *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 *local_c;
  
  if ((undefined *)*param_1 == &DAT_40013000) {
    uVar1 = DAT_40021034;
    DAT_40021034 = uVar1 | 1;
    uVar2 = DAT_40021034;
    uVar1 = DAT_40021034;
    DAT_40021034 = uVar1 | 1;
    uVar2 = DAT_40021034;
    uVar1 = DAT_40021034;
    DAT_40021034 = uVar1 | 1;
    uVar2 = DAT_40021034;
    uVar1 = DAT_40021034;
    DAT_40021034 = uVar1 | 2;
    uVar2 = DAT_40021034;
    uVar1 = DAT_40021040;
    DAT_40021040 = uVar1 | 0x1000;
    uVar2 = DAT_40021040;
    local_20 = 0x20;
    local_1c = 2;
    local_18 = 2;
    local_14 = 3;
    local_10 = 0;
    local_c = param_1;
    gpio_init(0x50000000,&local_20);
    local_20 = 0x40;
    local_10 = 0;
    gpio_init(0x50000000,&local_20);
    local_20 = 0x80;
    local_10 = 0;
    gpio_init(0x50000000,&local_20);
    local_20 = 1;
    local_10 = 0;
    gpio_init(0x50000400,&local_20);
    uVar1 = DAT_40021038;
    DAT_40021038 = uVar1 | 1;
    uVar2 = DAT_40021038;
    uVar1 = DAT_40021040;
    DAT_40021040 = uVar1 | 1;
    uVar2 = DAT_40021040;
    DAT_20000bb0 = &DAT_4002001c;
    DAT_20000bb4 = 0;
    DAT_20000bb8 = 0;
    DAT_20000bbc = 0x80;
    if ((uint)local_c[3] < 0x701) {
      DAT_20000bc0 = 0;
      DAT_20000bc4 = 0;
    }
    else {
      DAT_20000bc0 = 0x100;
      DAT_20000bc4 = 0x400;
    }
    DAT_20000bc8 = 0x20;
    DAT_20000bcc = 0x2000;
    dma_init();
    uVar1 = DAT_4002001c;
    DAT_4002001c = uVar1 & 0xffffcfff;
    uVar1 = DAT_4002001c;
    DAT_4002001c = uVar1 | 0x3000;
    local_c[0x11] = &DAT_20000bb0;
    DAT_20000bd4 = local_c;
    hal_nvic_set_priority(10,0,1);
    hal_nvic_enable_irq(10);
  }
  return;
}


// ===== hal_tim14_msp_init @ 0800a488 =====

/* Name: high confidence. RCC APBENR2 bit15 (TIM14EN), NVIC prio/enable IRQ 19 */

void hal_tim14_msp_init(void)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar1 = DAT_40021040;
  DAT_40021040 = uVar1 | 0x8000;
  uVar2 = DAT_40021040;
  hal_nvic_set_priority(0x13,0,0);
  hal_nvic_enable_irq(0x13);
  return;
}


// ===== hal_usart2_msp_deinit @ 0800a95c =====

/* Name: high confidence. RCC APBRSTR1 bit17 (USART2RST) pulse, GPIO deinit PA4/PA3 */

void hal_usart2_msp_deinit(void)

{
  uint uVar1;
  
  uVar1 = DAT_4002102c;
  DAT_4002102c = uVar1 | 0x20000;
  uVar1 = DAT_4002102c;
  DAT_4002102c = uVar1 & 0xfffdffff;
  gpio_deinit(0x50000000,0x10);
  gpio_deinit(0x50000000,8);
  return;
}


// ===== hal_usart2_msp_init @ 0800a990 =====

/* Name: high confidence. calls GPIO/clock setup 0800D2F8, NVIC prio/enable IRQ 28 (USART2) */

void hal_usart2_msp_init(undefined4 param_1)

{
  undefined4 extraout_r3;
  undefined4 uVar1;
  
  HAL_UART_MspInit();
  uVar1 = 0x1c;
  hal_nvic_set_priority(0x1c,0,1,extraout_r3,0x1c,param_1);
  hal_nvic_enable_irq(uVar1);
  return;
}


// ===== HAL_UART_MspInit @ 0800d2f8 =====

/* Name: high confidence. RCC IOPENR GPIOA, APBENR1 bit17 USART2; PA4 AF9 and PA3 AF4 via
   HAL_GPIO_Init */

void HAL_UART_MspInit(void)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar1 = DAT_40021034;
  DAT_40021034 = uVar1 | 1;
  uVar2 = DAT_40021034;
  uVar1 = DAT_4002103c;
  DAT_4002103c = uVar1 | 0x20000;
  uVar2 = DAT_4002103c;
  DAT_20000b9c = 0x10;
  DAT_20000ba0 = 0x12;
  DAT_20000ba4 = 1;
  DAT_20000ba8 = 2;
  DAT_20000bac = 9;
  gpio_init(0x50000000,&DAT_20000b9c);
  DAT_20000b9c = 8;
  DAT_20000bac = 4;
  gpio_init(0x50000000);
  return;
}


