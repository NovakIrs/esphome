// Puya PY32F0xx HAL: UART.
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== hal_uart_deinit @ 0800a7f0 =====

/* Name: high confidence. HAL_UART_DeInit: gState=0x24, clear UE, MspDeInit; on USART2 handle
   0x20000D8C */

bool hal_uart_deinit(int *param_1)

{
  bool local_c;
  
  if (param_1 != (int *)0x0) {
    *(undefined1 *)((int)param_1 + 0x45) = 0x24;
    *(uint *)(*param_1 + 0xc) = *(uint *)(*param_1 + 0xc) & 0xffffdfff;
    hal_usart2_msp_deinit(param_1);
    param_1[0x12] = 0;
    *(undefined1 *)((int)param_1 + 0x45) = 0;
    *(undefined1 *)((int)param_1 + 0x46) = 0;
    *(undefined1 *)(param_1 + 0x11) = 0;
  }
  local_c = param_1 == (int *)0x0;
  return local_c;
}


// ===== hal_uart_init @ 0800a8a4 =====

/* Name: high confidence. HAL_UART_Init: MspInit, SetConfig 0800D3DC, clear LINEN/HDSEL etc., UE;
   USART2 115200 8N1 */

undefined1 hal_uart_init(int *param_1)

{
  undefined1 local_c;
  
  if (param_1 == (int *)0x0) {
    local_c = 1;
  }
  else {
    if (*(char *)((int)param_1 + 0x45) == '\0') {
      *(undefined1 *)(param_1 + 0x11) = 0;
      hal_usart2_msp_init(param_1);
    }
    *(undefined1 *)((int)param_1 + 0x45) = 0x24;
    *(uint *)(*param_1 + 0xc) = *(uint *)(*param_1 + 0xc) & 0xffffdfff;
    UART_SetConfig(param_1);
    if (param_1[8] != 0) {
      UART_AdvFeatureConfig(param_1);
    }
    *(uint *)(*param_1 + 0x10) = *(uint *)(*param_1 + 0x10) & 0xfffff7ff;
    *(uint *)(*param_1 + 0x14) = *(uint *)(*param_1 + 0x14) & 0xfffffff7;
    *(uint *)(*param_1 + 0xc) = *(uint *)(*param_1 + 0xc) | 0x2000;
    param_1[0x12] = 0;
    *(undefined1 *)((int)param_1 + 0x45) = 0x20;
    *(undefined1 *)((int)param_1 + 0x46) = 0x20;
    local_c = 0;
  }
  return local_c;
}


// ===== hal_uart_transmit @ 0800a9b0 =====

/* Name: high confidence. HAL_UART_Transmit blocking (TXE/TC wait 0800D510, 9-bit path); used by
   uart send 0800DFD0 */

undefined1 hal_uart_transmit(int *param_1,ushort *param_2,short param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  ushort *local_24;
  ushort *local_20;
  undefined1 local_c;
  
  if (*(char *)((int)param_1 + 0x45) == ' ') {
    if ((param_2 == (ushort *)0x0) || (param_3 == 0)) {
      local_c = 1;
    }
    else if (((param_1[2] == 0x1000) && (param_1[4] == 0)) && (((uint)param_2 & 1) != 0)) {
      local_c = 1;
    }
    else if ((char)param_1[0x11] == '\x01') {
      local_c = 2;
    }
    else {
      *(undefined1 *)(param_1 + 0x11) = 1;
      param_1[0x12] = 0;
      *(undefined1 *)((int)param_1 + 0x45) = 0x21;
      uVar1 = hal_get_tick();
      *(short *)(param_1 + 0xc) = param_3;
      *(short *)((int)param_1 + 0x32) = param_3;
      if ((param_1[2] == 0x1000) && (param_1[4] == 0)) {
        local_20 = (ushort *)0x0;
        local_24 = param_2;
      }
      else {
        local_24 = (ushort *)0x0;
        local_20 = param_2;
      }
      while (*(short *)((int)param_1 + 0x32) != 0) {
        iVar2 = UART_WaitOnFlagUntilTimeout(param_1,0x80,0,uVar1,param_4);
        if (iVar2 != 0) {
          return 3;
        }
        if (local_20 == (ushort *)0x0) {
          *(uint *)(*param_1 + 4) = *local_24 & 0x1ff;
          local_24 = local_24 + 1;
        }
        else {
          *(uint *)(*param_1 + 4) = (uint)(byte)*local_20;
          local_20 = (ushort *)((int)local_20 + 1);
        }
        *(short *)((int)param_1 + 0x32) = *(short *)((int)param_1 + 0x32) + -1;
      }
      iVar2 = UART_WaitOnFlagUntilTimeout(param_1,0x40,0,uVar1,param_4);
      if (iVar2 == 0) {
        *(undefined1 *)((int)param_1 + 0x45) = 0x20;
        *(undefined1 *)(param_1 + 0x11) = 0;
        local_c = 0;
      }
      else {
        local_c = 3;
      }
    }
  }
  else {
    local_c = 2;
  }
  return local_c;
}


// ===== UART_AdvFeatureConfig @ 0800d29c =====

/* Name: medium confidence. If AdvFeatureInit bit6 set: CR3 ABREN(bit12) and ABRMOD(bits13-14); from
   HAL_UART_Init */

void UART_AdvFeatureConfig(int *param_1)

{
  if (((int)((uint)*(byte *)(param_1 + 8) * 0x2000000) < 0) &&
     (*(uint *)(*param_1 + 0x14) = *(uint *)(*param_1 + 0x14) & 0xffffefff | param_1[9],
     param_1[9] == 0x1000)) {
    *(uint *)(*param_1 + 0x14) = *(uint *)(*param_1 + 0x14) & 0xffff9fff | param_1[10];
  }
  return;
}


// ===== UART_SetConfig @ 0800d3dc =====

/* Name: high confidence. HAL: CR2 STOP, CR1 M/PCE/PS/TE/RE, CR3, BRR from PCLK (OVER8 0x800 branch)
    */

void UART_SetConfig(int *param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  *(uint *)(*param_1 + 0x10) = *(uint *)(*param_1 + 0x10) & 0xffffdfff | param_1[3];
  *(uint *)(*param_1 + 0xc) =
       *(uint *)(*param_1 + 0xc) & 0xffffe9f3 | param_1[2] | param_1[4] | param_1[5];
  *(uint *)(*param_1 + 0x14) = *(uint *)(*param_1 + 0x14) & 0xfffff7ff | param_1[7];
  *(uint *)(*param_1 + 0x14) = *(uint *)(*param_1 + 0x14) & 0xfffffcff | param_1[6];
  if (param_1[7] == 0x800) {
    iVar1 = rcc_get_pclk_freq();
    uVar2 = __aeabi_uidiv(iVar1 * 0x19,param_1[1] << 1);
    uVar3 = __aeabi_uidiv(uVar2,100);
    uVar2 = __aeabi_uidiv((uVar2 + uVar3 * -100) * 8 + 0x32,100);
    *(uint *)(*param_1 + 8) = uVar3 * 0x10 + (uVar2 & 0xf8) * 2 + (uVar2 & 7);
  }
  else {
    iVar1 = rcc_get_pclk_freq();
    uVar2 = __aeabi_uidiv(iVar1 * 0x19,param_1[1] << 2);
    uVar3 = __aeabi_uidiv(uVar2,100);
    uVar2 = __aeabi_uidiv((uVar2 + uVar3 * -100) * 0x10 + 0x32,100);
    *(uint *)(*param_1 + 8) = uVar3 * 0x10 + (uVar2 & 0xf0) + (uVar2 & 0xf);
  }
  return;
}


// ===== UART_WaitOnFlagUntilTimeout @ 0800d510 =====

/* Name: high confidence. HAL: polls SR flag with tick timeout, disables IT, gState/RxState=READY,
   returns 3 */

undefined1
UART_WaitOnFlagUntilTimeout(int *param_1,uint param_2,char param_3,int param_4,uint param_5)

{
  int iVar1;
  
  do {
    if (((*(uint *)*param_1 & param_2) == param_2) != (bool)param_3) {
      return 0;
    }
  } while ((param_5 == 0xffffffff) ||
          ((param_5 != 0 && (iVar1 = hal_get_tick(), (uint)(iVar1 - param_4) <= param_5))));
  *(uint *)(*param_1 + 0xc) = *(uint *)(*param_1 + 0xc) & 0xfffffe5f;
  *(uint *)(*param_1 + 0x14) = *(uint *)(*param_1 + 0x14) & 0xfffffffe;
  *(undefined1 *)((int)param_1 + 0x45) = 0x20;
  *(undefined1 *)((int)param_1 + 0x46) = 0x20;
  *(undefined1 *)(param_1 + 0x11) = 0;
  return 3;
}


