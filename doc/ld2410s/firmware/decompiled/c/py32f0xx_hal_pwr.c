// Puya PY32F0xx HAL: PWR stop mode.
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== pwr_config_stop_mode @ 080084f0 =====

/* Name: medium confidence. read-modify-write PWR_CR1 0x40007000 mask 0xFFF0F1FF from config struct
    */

undefined4 pwr_config_stop_mode(uint *param_1)

{
  uint uVar1;
  
  uVar1 = DAT_40007000;
  DAT_40007000 = uVar1 & 0xfff0f1ff | *param_1 | param_1[1] | param_1[3] | param_1[4];
  return 0;
}


// ===== pwr_enter_stop_mode @ 0800851c =====

/* Name: high confidence. PWR_CR1 bit14 per arg, SCB_SCR SLEEPDEEP, WFI or WFE, clears SLEEPDEEP */

void pwr_enter_stop_mode(int param_1,char param_2)

{
  uint uVar1;
  
  if (param_1 == 0) {
    uVar1 = DAT_40007000;
    DAT_40007000 = uVar1 & 0xffffbfff;
  }
  else {
    uVar1 = DAT_40007000;
    DAT_40007000 = uVar1 | 0x4000;
  }
  uVar1 = DAT_e000ed10;
  DAT_e000ed10 = uVar1 | 4;
  if (param_2 == '\x01') {
    WaitForInterrupt();
  }
  else {
    WaitForEvent();
    WaitForEvent();
  }
  uVar1 = DAT_e000ed10;
  DAT_e000ed10 = uVar1 & 0xfffffffb;
  return;
}


