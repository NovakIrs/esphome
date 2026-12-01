// CMSIS device system file of the Puya PY32F030 (SystemInit).
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== SystemInit @ 0800cc4c =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Name: high confidence. RCC ICSCR(0x40021004) |= HSI trim from 0x1FFF0F04, VTOR=0x08002C00; caller
   Reset_Handler */

void SystemInit(void)

{
  uint uVar1;
  
  uVar1 = DAT_40021004;
  DAT_40021004 = uVar1 & 0xffff0000 | _DAT_1fff0f04 | 0x2000;
  DAT_e000ed08 = &DAT_08002c00;
  return;
}


