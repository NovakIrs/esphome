// Startup code: vector handlers and ARM C library scatter-load (__main) from the ARM Compiler library.
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== __rt_entry @ 08002cc8 =====

/* Name: medium confidence. ARM C library stub before Reset_Handler that only calls the C main
   (0x08003748) */

void __rt_entry(void)

{
  remap_vectors_and_start();
  return;
}


// ===== Reset_Handler @ 08002cd4 =====

/* WARNING: This function may have set the stack pointer */

void Reset_Handler(void)

{
  SystemInit();
  __scatterload();
  remap_vectors_and_start();
  return;
}


// ===== Default_Handler @ 08002ce6 =====

void Default_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== __scatterload @ 080036cc =====

/* WARNING: Control flow encountered bad instruction data */
/* Name: high confidence. Walks scatter-load table 0x0800F208..F228 calling copy/decompress, then rt
   entry */

void __scatterload(void)

{
  undefined **ppuVar1;
  
  for (ppuVar1 = &g_scatterload_table; ppuVar1 < &DAT_0800f228; ppuVar1 = ppuVar1 + 4) {
    (*(code *)ppuVar1[3])(*ppuVar1,ppuVar1[1],ppuVar1[2]);
  }
  __rt_entry();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


// ===== __scatterload_decompress @ 080036f0 =====

undefined4 __scatterload_decompress(byte *param_1,byte *param_2,int param_3)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  byte *pbVar5;
  byte *pbVar6;
  uint uVar7;
  
  pbVar6 = param_2 + param_3;
  do {
    uVar7 = (uint)*param_1;
    uVar4 = uVar7 & 7;
    pbVar5 = param_1 + 1;
    if ((*param_1 & 7) == 0) {
      uVar4 = (uint)param_1[1];
      pbVar5 = param_1 + 2;
    }
    param_1 = pbVar5;
    uVar2 = (int)uVar7 >> 4;
    if (uVar2 == 0) {
      uVar2 = (uint)*param_1;
      param_1 = param_1 + 1;
    }
    while (uVar4 = uVar4 - 1, uVar4 != 0) {
      *param_2 = *param_1;
      param_1 = param_1 + 1;
      param_2 = param_2 + 1;
    }
    if ((int)(uVar7 << 0x1c) < 0) {
      bVar1 = *param_1;
      param_1 = param_1 + 1;
      pbVar5 = param_2 + -(uint)bVar1;
      iVar3 = uVar2 + 2;
      while (iVar3 = iVar3 + -1, -1 < iVar3) {
        *param_2 = *pbVar5;
        param_2 = param_2 + 1;
        pbVar5 = pbVar5 + 1;
      }
    }
    else {
      while (uVar2 = uVar2 - 1, -1 < (int)uVar2) {
        *param_2 = 0;
        param_2 = param_2 + 1;
      }
    }
  } while (param_2 < pbVar6);
  return 0;
}


