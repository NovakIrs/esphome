// Puya PY32F0xx HAL: DMA.
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== dma_set_config @ 08005f04 =====

/* Name: high confidence. HAL DMA_SetConfig: clear IFCR flags, CNDTR=len, CPAR/CMAR by direction
   0x10 */

void dma_set_config(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  *(int *)(param_1[0xf] + 4) = 1 << (param_1[0x10] & 0xffU);
  *(undefined4 *)(*param_1 + 4) = param_4;
  if (param_1[1] == 0x10) {
    *(undefined4 *)(*param_1 + 8) = param_3;
    *(undefined4 *)(*param_1 + 0xc) = param_2;
  }
  else {
    *(undefined4 *)(*param_1 + 8) = param_2;
    *(undefined4 *)(*param_1 + 0xc) = param_3;
  }
  return;
}


// ===== dma_irq_handler @ 08007768 =====

/* Name: high confidence. HAL_DMA_IRQHandler: DMA ISR/IFCR 0x40020000/04, TC/HT/TE callbacks; from
   IRQ10_Handler */

void dma_irq_handler(undefined4 *param_1)

{
  uint uVar1;
  int iVar2;
  undefined4 local_2c;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_18;
  
  uVar1 = *(uint *)param_1[0xf];
  iVar2 = *(int *)*param_1;
  if (((int)((uVar1 >> (param_1[0x10] & 0xff)) * 0x20000000) < 0) && (iVar2 * 0x20000000 < 0)) {
    if (-1 < *(int *)*param_1 * 0x4000000) {
      *(uint *)*param_1 = *(uint *)*param_1 & 0xfffffffb;
    }
    if ((undefined *)*param_1 == &DAT_40020008) {
      local_18 = 4;
    }
    else {
      local_20 = 0x40;
      if ((undefined4 *)*param_1 != &DAT_4002001c) {
        local_20 = 0x400;
      }
      local_18 = local_20;
    }
    DAT_40020004 = local_18;
    if (param_1[0xb] != 0) {
      (*(code *)param_1[0xb])();
    }
  }
  else if (((int)((uVar1 >> (param_1[0x10] & 0xff)) * 0x40000000) < 0) && (iVar2 * 0x40000000 < 0))
  {
    if (-1 < *(int *)*param_1 * 0x4000000) {
      *(uint *)*param_1 = *(uint *)*param_1 & 0xfffffff5;
      *(undefined1 *)((int)param_1 + 0x21) = 1;
    }
    if ((undefined *)*param_1 == &DAT_40020008) {
      local_24 = 2;
    }
    else {
      local_2c = 0x20;
      if ((undefined4 *)*param_1 != &DAT_4002001c) {
        local_2c = 0x200;
      }
      local_24 = local_2c;
    }
    DAT_40020004 = local_24;
    *(undefined1 *)(param_1 + 8) = 0;
    if (param_1[10] != 0) {
      (*(code *)param_1[10])();
    }
  }
  else if (((int)((uVar1 >> (param_1[0x10] & 0xff)) * 0x10000000) < 0) && (iVar2 * 0x10000000 < 0))
  {
    *(uint *)*param_1 = *(uint *)*param_1 & 0xfffffff1;
    *(int *)(param_1[0xf] + 4) = 1 << (param_1[0x10] & 0xff);
    param_1[0xe] = 1;
    *(undefined1 *)((int)param_1 + 0x21) = 1;
    *(undefined1 *)(param_1 + 8) = 0;
    if (param_1[0xc] != 0) {
      (*(code *)param_1[0xc])();
    }
  }
  return;
}


// ===== dma_init @ 0800790c =====

/* Name: high confidence. HAL_DMA_Init: channel index from (addr-0x40020008)/0x14, CCR mask
   0xFFFFC00F */

bool dma_init(int *param_1)

{
  uint uVar1;
  bool local_c;
  
  if (param_1 != (int *)0x0) {
    uVar1 = __aeabi_uidiv(*param_1 + 0xbffdfff8,0x14);
    param_1[0x10] = uVar1 << 2;
    param_1[0xf] = (int)&DAT_40020000;
    *(undefined1 *)((int)param_1 + 0x21) = 2;
    *(uint *)*param_1 =
         *(uint *)*param_1 & 0xffffc00f |
         param_1[1] | param_1[2] | param_1[3] | param_1[4] | param_1[5] | param_1[6] | param_1[7];
    param_1[0xe] = 0;
    *(undefined1 *)((int)param_1 + 0x21) = 1;
    *(undefined1 *)(param_1 + 8) = 0;
  }
  local_c = param_1 == (int *)0x0;
  return local_c;
}


// ===== dma_start_it @ 080079b4 =====

/* Name: high confidence. HAL_DMA_Start_IT: lock, set state busy, config, enable TC/HT/TE irqs and
   channel EN */

undefined1
dma_start_it(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 local_20;
  undefined1 local_c;
  
  local_20 = 0;
  if (*(char *)(param_1 + 8) == '\x01') {
    local_c = 2;
  }
  else {
    *(undefined1 *)(param_1 + 8) = 1;
    if (*(char *)((int)param_1 + 0x21) == '\x01') {
      *(undefined1 *)((int)param_1 + 0x21) = 2;
      param_1[0xe] = 0;
      *(uint *)*param_1 = *(uint *)*param_1 & 0xfffffffe;
      dma_set_config(param_1,param_2,param_3,param_4);
      if (param_1[0xb] == 0) {
        *(uint *)*param_1 = *(uint *)*param_1 & 0xfffffffb;
        *(uint *)*param_1 = *(uint *)*param_1 | 10;
      }
      else {
        *(uint *)*param_1 = *(uint *)*param_1 | 0xe;
      }
      *(uint *)*param_1 = *(uint *)*param_1 | 1;
    }
    else {
      *(undefined1 *)(param_1 + 8) = 0;
      local_20 = 2;
    }
    local_c = local_20;
  }
  return local_c;
}


