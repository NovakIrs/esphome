// Puya PY32F0xx HAL: GPIO and EXTI line handler.
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== gpio_deinit @ 08007e4c =====

/* Name: high confidence. HAL_GPIO_DeInit: clears EXTI IMR/EMR/RTSR/FTSR+EXTICR, resets
   MODER/AFR/PUPDR */

void gpio_deinit(uint *param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  int local_24;
  int local_1c;
  uint local_c;
  
  for (local_c = 0; param_2 >> (local_c & 0xff) != 0; local_c = local_c + 1) {
    uVar2 = param_2 & 1 << (local_c & 0xff);
    if (uVar2 != 0) {
      if (param_1 == (uint *)0x50000000) {
        local_1c = 0;
      }
      else {
        local_24 = 1;
        if (param_1 != (uint *)0x50000400) {
          local_24 = 2;
        }
        local_1c = local_24;
      }
      if ((*(uint *)(&DAT_40021860 + (local_c & 0xfffffffc)) & 0xf << ((local_c & 3) << 3)) ==
          local_1c << ((local_c & 3) << 3)) {
        uVar1 = DAT_40021880;
        DAT_40021880 = uVar1 & ~uVar2;
        uVar1 = DAT_40021884;
        DAT_40021884 = uVar1 & ~uVar2;
        uVar1 = DAT_40021800;
        DAT_40021800 = uVar1 & ~uVar2;
        uVar1 = DAT_40021804;
        DAT_40021804 = uVar1 & ~uVar2;
        *(uint *)(&DAT_40021860 + (local_c & 0xfffffffc)) =
             *(uint *)(&DAT_40021860 + (local_c & 0xfffffffc)) & ~(0xf << ((local_c & 3) << 3));
      }
      *param_1 = *param_1 | 3 << ((local_c & 0x7f) << 1);
      param_1[(local_c >> 3) + 8] = param_1[(local_c >> 3) + 8] & ~(0xf << ((local_c & 7) << 2));
      param_1[2] = param_1[2] & ~(3 << ((local_c & 0x7f) << 1));
      param_1[1] = param_1[1] & ~(1 << (local_c & 0xff));
      param_1[3] = param_1[3] & ~(3 << ((local_c & 0x7f) << 1));
    }
  }
  return;
}


// ===== exti_line_irq_handler @ 08007fac =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* Name: high confidence. clears EXTI_PR 0x4002180C, NVIC disable IRQ6, disables EXTI line 3, calls
   callback */

void exti_line_irq_handler(ushort param_1)

{
  uint uVar1;
  
  uVar1 = DAT_4002180c;
  if ((uVar1 & param_1) != 0) {
    DAT_4002180c = (uint)param_1;
    DAT_4002180c = (uint)param_1;
    hal_nvic_disable_irq(6);
    uVar1 = DAT_40021880;
    DAT_40021880 = uVar1 & 0xfffffff7;
    uVar1 = DAT_40021804;
    DAT_40021804 = uVar1 & 0xfffffff7;
    uVar1 = DAT_40021800;
    DAT_40021800 = uVar1 & 0xfffffff7;
    uart_wake_exti_callback(param_1);
  }
  return;
}


// ===== gpio_init @ 08008008 =====

/* Name: high confidence. HAL_GPIO_Init: MODER/OTYPER/OSPEEDR/PUPDR/AFR + EXTICR/IMR/EMR/RTSR/FTSR
    */

void gpio_init(uint *param_1,uint *param_2)

{
  uint uVar1;
  int local_20;
  int local_18;
  uint local_14;
  uint local_c;
  
  for (local_c = 0; *param_2 >> (local_c & 0xff) != 0; local_c = local_c + 1) {
    uVar1 = *param_2 & 1 << (local_c & 0xff);
    if (uVar1 != 0) {
      if ((param_2[1] == 2) || (param_2[1] == 0x12)) {
        param_1[(local_c >> 3) + 8] =
             param_1[(local_c >> 3) + 8] & ~(0xf << ((local_c & 7) << 2)) |
             param_2[4] << ((local_c & 7) << 2);
      }
      *param_1 = *param_1 & ~(3 << ((local_c & 0x7f) << 1)) |
                 (param_2[1] & 3) << ((local_c & 0x7f) << 1);
      if ((((param_2[1] == 1) || (param_2[1] == 2)) || (param_2[1] == 0x11)) || (param_2[1] == 0x12)
         ) {
        param_1[2] = param_1[2] & ~(3 << ((local_c & 0x7f) << 1)) |
                     param_2[3] << ((local_c & 0x7f) << 1);
        param_1[1] = param_1[1] & ~(1 << (local_c & 0xff)) |
                     ((param_2[1] & 0x10) >> 4) << (local_c & 0xff);
      }
      param_1[3] = param_1[3] & ~(3 << ((local_c & 0x7f) << 1)) |
                   param_2[2] << ((local_c & 0x7f) << 1);
      if ((int)((uint)*(byte *)((int)param_2 + 7) * 0x8000000) < 0) {
        if (param_1 == (uint *)0x50000000) {
          local_18 = 0;
        }
        else {
          local_20 = 1;
          if (param_1 != (uint *)0x50000400) {
            local_20 = 2;
          }
          local_18 = local_20;
        }
        *(uint *)(&DAT_40021860 + (local_c & 0xfffffffc)) =
             *(uint *)(&DAT_40021860 + (local_c & 0xfffffffc)) & ~(0xf << ((local_c & 3) << 3)) |
             local_18 << ((local_c & 3) << 3);
        local_14 = DAT_40021880;
        local_14 = local_14 & ~uVar1;
        if ((*(byte *)((int)param_2 + 6) & 1) != 0) {
          local_14 = local_14 | uVar1;
        }
        DAT_40021880 = local_14;
        local_14 = DAT_40021884;
        local_14 = local_14 & ~uVar1;
        if ((int)((uint)*(byte *)((int)param_2 + 6) * 0x40000000) < 0) {
          local_14 = local_14 | uVar1;
        }
        DAT_40021884 = local_14;
        local_14 = DAT_40021800;
        local_14 = local_14 & ~uVar1;
        if ((int)((uint)*(byte *)((int)param_2 + 6) * 0x8000000) < 0) {
          local_14 = local_14 | uVar1;
        }
        DAT_40021800 = local_14;
        local_14 = DAT_40021804;
        local_14 = local_14 & ~uVar1;
        if ((int)((uint)*(byte *)((int)param_2 + 6) * 0x4000000) < 0) {
          local_14 = local_14 | uVar1;
        }
        DAT_40021804 = local_14;
      }
    }
  }
  return;
}


// ===== gpio_write_pin @ 080082a4 =====

/* Name: high confidence. writes pin mask to BSRR (+0x18) or BRR (+0x28) */

void gpio_write_pin(int param_1,ushort param_2,char param_3)

{
  if (param_3 == '\0') {
    *(uint *)(param_1 + 0x28) = (uint)param_2;
  }
  else {
    *(uint *)(param_1 + 0x18) = (uint)param_2;
  }
  return;
}


