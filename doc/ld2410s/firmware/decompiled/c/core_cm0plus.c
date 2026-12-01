// CMSIS core functions from core_cm0plus.h (NVIC, SysTick).
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== nvic_disable_irq @ 0800b3f4 =====

/* Name: high confidence. writes 1<<irq to NVIC ICER 0xE000E180 */

void nvic_disable_irq(byte param_1)

{
  DAT_e000e180 = 1 << (param_1 & 0x1f);
  return;
}


// ===== nvic_enable_irq @ 0800b414 =====

/* Name: high confidence. writes 1<<irq to NVIC ISER 0xE000E100 */

void nvic_enable_irq(byte param_1)

{
  DAT_e000e100 = 1 << (param_1 & 0x1f);
  return;
}


// ===== nvic_set_priority @ 0800b434 =====

/* Name: high confidence. NVIC IPR 0xE000E400 / SCB SHPR 0xE000ED1C, 2-bit priority <<6 */

void nvic_set_priority(byte param_1,uint param_2)

{
  int iVar1;
  
  if ((char)param_1 < '\0') {
    iVar1 = ((int)(char)param_1 & 3U) << 3;
    *(uint *)(&DAT_e000ed1c + (((int)(char)param_1 & 0xfU) - 8 & 0xfffffffc)) =
         *(uint *)(&DAT_e000ed1c + ((param_1 & 0xf) - 8 & 0xfffffffc)) & ~(0xff << iVar1) |
         ((param_2 & 3) << 6) << iVar1;
  }
  else {
    iVar1 = ((int)(char)param_1 & 3U) << 3;
    *(uint *)(&DAT_e000e400 + ((int)(char)param_1 & 0xfffffffc)) =
         *(uint *)(&DAT_e000e400 + ((int)(char)param_1 & 0xfffffffc)) & ~(0xff << iVar1) |
         ((param_2 & 3) << 6) << iVar1;
  }
  return;
}


// ===== SysTick_Config @ 0800cbec =====

/* Name: high confidence. CMSIS: LOAD(0xE000E014)=n-1, prio, VAL=0, CTRL=7; caller HAL_InitTick-like
   0800a3f4 */

bool SysTick_Config(int param_1)

{
  bool bVar1;
  
  bVar1 = param_1 - 1U >> 0x18 == 0;
  if (bVar1) {
    DAT_e000e014 = param_1 + -1;
    nvic_set_priority(0xffffffff,3);
    DAT_e000e018 = 0;
    DAT_e000e010 = 7;
  }
  return !bVar1;
}


