// Puya PY32F0xx HAL: SPI (two copies of HAL_SPI_Init/DeInit are in the image).
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== spi_deinit @ 08005cbc =====

/* Name: high confidence. HAL_SPI_DeInit shape: state 0x49, clear CR1.SPE, MSP deinit, reset state;
   on g_spi_ctx */

bool spi_deinit(undefined4 *param_1)

{
  bool local_c;
  
  if (param_1 != (undefined4 *)0x0) {
    *(undefined1 *)((int)param_1 + 0x49) = 2;
    *(uint *)*param_1 = *(uint *)*param_1 & 0xffffffbf;
    spi_msp_deinit(param_1);
    param_1[0x13] = 0;
    *(undefined1 *)((int)param_1 + 0x49) = 0;
    *(undefined1 *)(param_1 + 0x12) = 0;
  }
  local_c = param_1 == (undefined4 *)0x0;
  return local_c;
}


// ===== spi_init @ 08005d18 =====

/* Name: high confidence. HAL_SPI_Init shape: MSP init, write CR1/CR2 from handle, FRXTH if
   datasize<=0x700 */

undefined1 spi_init(int *param_1)

{
  uint local_14;
  undefined1 local_c;
  
  if (param_1 == (int *)0x0) {
    local_c = 1;
  }
  else {
    if (*(char *)((int)param_1 + 0x49) == '\0') {
      *(undefined1 *)(param_1 + 0x12) = 0;
      spi_msp_init(param_1);
    }
    *(undefined1 *)((int)param_1 + 0x49) = 2;
    *(uint *)*param_1 = *(uint *)*param_1 & 0xffffffbf;
    if ((uint)param_1[3] < 0x701) {
      local_14 = 0x1000;
    }
    else {
      local_14 = 0;
    }
    *(uint *)*param_1 =
         param_1[1] | param_1[2] | param_1[4] | param_1[5] | param_1[6] & 0x200U | param_1[7] |
         param_1[8];
    *(uint *)(*param_1 + 4) =
         *(ushort *)((int)param_1 + 0x1a) & 4 | param_1[3] | param_1[9] | local_14;
    param_1[0x13] = 0;
    *(undefined1 *)((int)param_1 + 0x49) = 1;
    local_c = 0;
  }
  return local_c;
}


// ===== hal_spi_deinit @ 0800922c =====

/* Name: high confidence. HAL_SPI_DeInit: state=BUSY, clear SPE, MspDeInit, state=RESET; wrapper
   0800C334 on SPI1 handle */

bool hal_spi_deinit(undefined4 *param_1)

{
  bool local_c;
  
  if (param_1 != (undefined4 *)0x0) {
    *(undefined1 *)((int)param_1 + 0x49) = 2;
    *(uint *)*param_1 = *(uint *)*param_1 & 0xffffffbf;
    hal_spi1_msp_deinit(param_1);
    param_1[0x13] = 0;
    *(undefined1 *)((int)param_1 + 0x49) = 0;
    *(undefined1 *)(param_1 + 0x12) = 0;
  }
  local_c = param_1 == (undefined4 *)0x0;
  return local_c;
}


// ===== hal_spi_init @ 080092a0 =====

/* Name: high confidence. HAL_SPI_Init clone (CR1/CR2 from handle, DS<0x701 FRXTH); duplicate of
   08005D18; used for SPI1 */

undefined1 hal_spi_init(int *param_1)

{
  uint local_14;
  undefined1 local_c;
  
  if (param_1 == (int *)0x0) {
    local_c = 1;
  }
  else {
    if (*(char *)((int)param_1 + 0x49) == '\0') {
      *(undefined1 *)(param_1 + 0x12) = 0;
      hal_spi1_msp_init(param_1);
    }
    *(undefined1 *)((int)param_1 + 0x49) = 2;
    *(uint *)*param_1 = *(uint *)*param_1 & 0xffffffbf;
    if ((uint)param_1[3] < 0x701) {
      local_14 = 0x1000;
    }
    else {
      local_14 = 0;
    }
    *(uint *)*param_1 =
         param_1[1] | param_1[2] | param_1[4] | param_1[5] | param_1[6] & 0x200U | param_1[7] |
         param_1[8];
    *(uint *)(*param_1 + 4) =
         *(ushort *)((int)param_1 + 0x1a) & 4 | param_1[3] | param_1[9] | local_14;
    param_1[0x13] = 0;
    *(undefined1 *)((int)param_1 + 0x49) = 1;
    local_c = 0;
  }
  return local_c;
}


// ===== hal_spi_receive @ 08009550 =====

/* Name: high confidence. HAL_SPI_Receive blocking (RXNE poll, timeout); 2-line master path ->
   TransmitReceive; radar_reg_read */

undefined1 hal_spi_receive(int *param_1,int param_2,short param_3,uint param_4)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  undefined1 local_24;
  
  if ((param_1[1] == 0x104) && (param_1[2] == 0)) {
    *(undefined1 *)((int)param_1 + 0x49) = 4;
    uVar1 = hal_spi_transmit_receive(param_1,param_2,param_2,param_3,param_4);
    return uVar1;
  }
  if ((char)param_1[0x12] == '\x01') {
    return 2;
  }
  *(undefined1 *)(param_1 + 0x12) = 1;
  iVar2 = hal_get_tick();
  if (*(char *)((int)param_1 + 0x49) == '\x01') {
    if ((param_2 == 0) || (param_3 == 0)) {
      local_24 = 1;
    }
    else {
      *(uint *)*param_1 = *(uint *)*param_1 & 0xffffffbf;
      *(undefined1 *)((int)param_1 + 0x49) = 4;
      param_1[0x13] = 0;
      param_1[0xc] = param_2;
      *(short *)(param_1 + 0xd) = param_3;
      *(short *)((int)param_1 + 0x36) = param_3;
      param_1[10] = 0;
      *(undefined2 *)(param_1 + 0xb) = 0;
      *(undefined2 *)((int)param_1 + 0x2e) = 0;
      param_1[0xe] = 0;
      param_1[0xf] = 0;
      if ((uint)param_1[3] < 0x701) {
        *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) | 0x1000;
      }
      else {
        *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) & 0xffffefff;
      }
      if (param_1[2] == 0x8000) {
        *(uint *)*param_1 = *(uint *)*param_1 & 0xffffbfff;
      }
      if ((*(uint *)*param_1 & 0x40) != 0x40) {
        *(uint *)*param_1 = *(uint *)*param_1 | 0x40;
      }
      if ((uint)param_1[3] < 0x701) {
        do {
          while( true ) {
            if (*(short *)((int)param_1 + 0x36) == 0) goto LAB_080097a4;
            if ((*(uint *)(*param_1 + 8) & 1) == 0) break;
            *(undefined1 *)param_1[0xc] = *(undefined1 *)(*param_1 + 0xc);
            param_1[0xc] = param_1[0xc] + 1;
            *(short *)((int)param_1 + 0x36) = *(short *)((int)param_1 + 0x36) + -1;
          }
          iVar3 = hal_get_tick();
        } while ((((uint)(iVar3 - iVar2) < param_4) || (param_4 == 0xffffffff)) && (param_4 != 0));
        local_24 = 3;
      }
      else {
        do {
          while( true ) {
            if (*(short *)((int)param_1 + 0x36) == 0) goto LAB_080097a4;
            if ((*(uint *)(*param_1 + 8) & 1) == 0) break;
            *(short *)param_1[0xc] = (short)*(undefined4 *)(*param_1 + 0xc);
            param_1[0xc] = param_1[0xc] + 2;
            *(short *)((int)param_1 + 0x36) = *(short *)((int)param_1 + 0x36) + -1;
          }
          iVar3 = hal_get_tick();
        } while ((((uint)(iVar3 - iVar2) < param_4) || (param_4 == 0xffffffff)) && (param_4 != 0));
        local_24 = 3;
      }
    }
  }
  else {
    local_24 = 2;
  }
LAB_080097d0:
  *(undefined1 *)((int)param_1 + 0x49) = 1;
  *(undefined1 *)(param_1 + 0x12) = 0;
  return local_24;
LAB_080097a4:
  iVar2 = SPI_EndRxTransaction(param_1,param_4,iVar2);
  if (iVar2 != 0) {
    param_1[0x13] = 0x20;
  }
  local_24 = param_1[0x13] != 0;
  goto LAB_080097d0;
}


// ===== hal_spi_receive_dma @ 080097f4 =====

/* Name: high confidence. HAL_SPI_Receive_DMA: sets DMA half/cplt/err cbs, starts DMA on DR,
   RXDMAEN; SPI1 radar stream */

undefined1 hal_spi_receive_dma(int *param_1,int param_2,short param_3)

{
  int iVar1;
  undefined1 local_1c;
  undefined1 local_c;
  
  local_1c = 0;
  if ((param_1[2] == 0) && (param_1[1] == 0x104)) {
    *(undefined1 *)((int)param_1 + 0x49) = 4;
    local_c = hal_spi_transmit_receive_dma(param_1,param_2,param_2,param_3);
  }
  else if ((char)param_1[0x12] == '\x01') {
    local_c = 2;
  }
  else {
    *(undefined1 *)(param_1 + 0x12) = 1;
    if (*(char *)((int)param_1 + 0x49) == '\x01') {
      if ((param_2 == 0) || (param_3 == 0)) {
        local_1c = 1;
      }
      else {
        *(uint *)*param_1 = *(uint *)*param_1 & 0xffffffbf;
        *(undefined1 *)((int)param_1 + 0x49) = 4;
        param_1[0x13] = 0;
        param_1[0xc] = param_2;
        *(short *)(param_1 + 0xd) = param_3;
        *(short *)((int)param_1 + 0x36) = param_3;
        param_1[0xe] = 0;
        param_1[0xf] = 0;
        *(undefined2 *)(param_1 + 0xb) = 0;
        *(undefined2 *)((int)param_1 + 0x2e) = 0;
        if (param_1[2] == 0x8000) {
          *(uint *)*param_1 = *(uint *)*param_1 & 0xffffbfff;
        }
        *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) & 0xffffdfff;
        if ((uint)param_1[3] < 0x701) {
          *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) | 0x1000;
          if (*(int *)(param_1[0x11] + 0x14) == 0x400) {
            *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) & 0xffffefff;
            if ((*(ushort *)((int)param_1 + 0x36) & 1) == 0) {
              *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) & 0xffffdfff;
              *(ushort *)((int)param_1 + 0x36) = *(ushort *)((int)param_1 + 0x36) >> 1;
            }
            else {
              *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) | 0x2000;
              *(ushort *)((int)param_1 + 0x36) = (*(ushort *)((int)param_1 + 0x36) >> 1) + 1;
            }
          }
        }
        else {
          *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) & 0xffffefff;
        }
        *(code **)(param_1[0x11] + 0x2c) = SPI_DMAHalfReceiveCplt + 1;
        *(code **)(param_1[0x11] + 0x28) = SPI_DMAReceiveCplt + 1;
        *(code **)(param_1[0x11] + 0x30) = SPI_DMAError + 1;
        *(undefined4 *)(param_1[0x11] + 0x34) = 0;
        iVar1 = dma_start_it(param_1[0x11],*param_1 + 0xc,param_1[0xc],
                             *(undefined2 *)((int)param_1 + 0x36));
        if (iVar1 == 0) {
          if ((*(uint *)*param_1 & 0x40) != 0x40) {
            *(uint *)*param_1 = *(uint *)*param_1 | 0x40;
          }
          *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) | 0x20;
          *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) | 1;
        }
        else {
          param_1[0x13] = param_1[0x13] | 0x10;
          local_1c = 1;
          *(undefined1 *)((int)param_1 + 0x49) = 1;
        }
      }
    }
    else {
      local_1c = 2;
    }
    *(undefined1 *)(param_1 + 0x12) = 0;
    local_c = local_1c;
  }
  return local_c;
}


// ===== hal_spi_transmit @ 08009a78 =====

/* Name: high confidence. HAL_SPI_Transmit blocking (TXE poll, timeout); radar_reg_write and radar
   init table send */

undefined1 hal_spi_transmit(int *param_1,int param_2,short param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  undefined1 local_24;
  
  if ((char)param_1[0x12] == '\x01') {
    return 2;
  }
  *(undefined1 *)(param_1 + 0x12) = 1;
  iVar1 = hal_get_tick();
  if (*(char *)((int)param_1 + 0x49) == '\x01') {
    if ((param_2 == 0) || (param_3 == 0)) {
      local_24 = 1;
    }
    else {
      *(uint *)*param_1 = *(uint *)*param_1 & 0xffffffbf;
      *(undefined1 *)((int)param_1 + 0x49) = 3;
      param_1[0x13] = 0;
      param_1[10] = param_2;
      *(short *)(param_1 + 0xb) = param_3;
      *(short *)((int)param_1 + 0x2e) = param_3;
      param_1[0xc] = 0;
      *(undefined2 *)(param_1 + 0xd) = 0;
      *(undefined2 *)((int)param_1 + 0x36) = 0;
      param_1[0xf] = 0;
      param_1[0xe] = 0;
      if (param_1[2] == 0x8000) {
        *(uint *)*param_1 = *(uint *)*param_1 | 0x4000;
      }
      if ((*(uint *)*param_1 & 0x40) != 0x40) {
        *(uint *)*param_1 = *(uint *)*param_1 | 0x40;
      }
      if ((uint)param_1[3] < 0x701) {
        if ((param_1[1] == 0) || (param_3 == 1)) {
          *(undefined1 *)(*param_1 + 0xc) = *(undefined1 *)param_1[10];
          param_1[10] = param_1[10] + 1;
          *(short *)((int)param_1 + 0x2e) = *(short *)((int)param_1 + 0x2e) + -1;
        }
        do {
          while( true ) {
            if (*(short *)((int)param_1 + 0x2e) == 0) goto LAB_08009c9e;
            if (-1 < *(int *)(*param_1 + 8) * 0x40000000) break;
            *(undefined1 *)(*param_1 + 0xc) = *(undefined1 *)param_1[10];
            param_1[10] = param_1[10] + 1;
            *(short *)((int)param_1 + 0x2e) = *(short *)((int)param_1 + 0x2e) + -1;
          }
          iVar2 = hal_get_tick();
        } while ((((uint)(iVar2 - iVar1) < param_4) || (param_4 == 0xffffffff)) && (param_4 != 0));
        local_24 = 3;
      }
      else {
        if ((param_1[1] == 0) || (param_3 == 1)) {
          *(uint *)(*param_1 + 0xc) = (uint)*(ushort *)param_1[10];
          param_1[10] = param_1[10] + 2;
          *(short *)((int)param_1 + 0x2e) = *(short *)((int)param_1 + 0x2e) + -1;
        }
        do {
          while( true ) {
            if (*(short *)((int)param_1 + 0x2e) == 0) goto LAB_08009c9e;
            if (-1 < *(int *)(*param_1 + 8) * 0x40000000) break;
            *(uint *)(*param_1 + 0xc) = (uint)*(ushort *)param_1[10];
            param_1[10] = param_1[10] + 2;
            *(short *)((int)param_1 + 0x2e) = *(short *)((int)param_1 + 0x2e) + -1;
          }
          iVar2 = hal_get_tick();
        } while ((((uint)(iVar2 - iVar1) < param_4) || (param_4 == 0xffffffff)) && (param_4 != 0));
        local_24 = 3;
      }
    }
  }
  else {
    local_24 = 2;
  }
LAB_08009cf0:
  *(undefined1 *)((int)param_1 + 0x49) = 1;
  *(undefined1 *)(param_1 + 0x12) = 0;
  return local_24;
LAB_08009c9e:
  iVar1 = SPI_EndRxTxTransaction(param_1,param_4,iVar1);
  if (iVar1 != 0) {
    param_1[0x13] = 0x20;
  }
  local_24 = param_1[0x13] != 0;
  goto LAB_08009cf0;
}


// ===== hal_spi_transmit_receive @ 08009d18 =====

/* Name: high confidence. HAL_SPI_TransmitReceive blocking full-duplex; called by hal_spi_receive in
   2-line master */

undefined1 hal_spi_transmit_receive(int *param_1,int param_2,int param_3,short param_4,uint param_5)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  undefined1 local_3c;
  
  bVar1 = true;
  if ((char)param_1[0x12] == '\x01') {
    return 2;
  }
  *(undefined1 *)(param_1 + 0x12) = 1;
  iVar2 = hal_get_tick();
  if ((*(char *)((int)param_1 + 0x49) == '\x01') ||
     (((param_1[1] == 0x104 && (param_1[2] == 0)) && (*(char *)((int)param_1 + 0x49) == '\x04')))) {
    if (((param_2 == 0) || (param_3 == 0)) || (param_4 == 0)) {
      local_3c = 1;
    }
    else {
      if (*(char *)((int)param_1 + 0x49) != '\x04') {
        *(undefined1 *)((int)param_1 + 0x49) = 5;
      }
      *(uint *)*param_1 = *(uint *)*param_1 & 0xffffffbf;
      param_1[0x13] = 0;
      param_1[0xc] = param_3;
      *(short *)((int)param_1 + 0x36) = param_4;
      *(short *)(param_1 + 0xd) = param_4;
      param_1[10] = param_2;
      *(short *)((int)param_1 + 0x2e) = param_4;
      *(short *)(param_1 + 0xb) = param_4;
      param_1[0xe] = 0;
      param_1[0xf] = 0;
      if ((uint)param_1[3] < 0x701) {
        *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) | 0x1000;
      }
      else {
        *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) & 0xffffefff;
      }
      if ((*(uint *)*param_1 & 0x40) != 0x40) {
        *(uint *)*param_1 = *(uint *)*param_1 | 0x40;
      }
      if ((uint)param_1[3] < 0x701) {
        if ((param_1[1] == 0) || (param_4 == 1)) {
          *(undefined1 *)(*param_1 + 0xc) = *(undefined1 *)param_1[10];
          param_1[10] = param_1[10] + 1;
          *(short *)((int)param_1 + 0x2e) = *(short *)((int)param_1 + 0x2e) + -1;
        }
        do {
          bVar4 = true;
          if (*(short *)((int)param_1 + 0x2e) == 0) {
            bVar4 = *(short *)((int)param_1 + 0x36) != 0;
          }
          if (!bVar4) goto LAB_0800a062;
          if (((*(int *)(*param_1 + 8) * 0x40000000 < 0) && (*(short *)((int)param_1 + 0x2e) != 0))
             && (bVar1)) {
            *(undefined1 *)(*param_1 + 0xc) = *(undefined1 *)param_1[10];
            param_1[10] = param_1[10] + 1;
            *(short *)((int)param_1 + 0x2e) = *(short *)((int)param_1 + 0x2e) + -1;
            bVar1 = false;
          }
          if (((*(uint *)(*param_1 + 8) & 1) != 0) && (*(short *)((int)param_1 + 0x36) != 0)) {
            *(undefined1 *)param_1[0xc] = *(undefined1 *)(*param_1 + 0xc);
            param_1[0xc] = param_1[0xc] + 1;
            *(short *)((int)param_1 + 0x36) = *(short *)((int)param_1 + 0x36) + -1;
            bVar1 = true;
          }
          iVar3 = hal_get_tick();
        } while ((((uint)(iVar3 - iVar2) < param_5) || (param_5 == 0xffffffff)) && (param_5 != 0));
        local_3c = 3;
      }
      else {
        if ((param_1[1] == 0) || (param_4 == 1)) {
          *(uint *)(*param_1 + 0xc) = (uint)*(ushort *)param_1[10];
          param_1[10] = param_1[10] + 2;
          *(short *)((int)param_1 + 0x2e) = *(short *)((int)param_1 + 0x2e) + -1;
        }
        do {
          bVar4 = true;
          if (*(short *)((int)param_1 + 0x2e) == 0) {
            bVar4 = *(short *)((int)param_1 + 0x36) != 0;
          }
          if (!bVar4) goto LAB_0800a062;
          if (((*(int *)(*param_1 + 8) * 0x40000000 < 0) && (*(short *)((int)param_1 + 0x2e) != 0))
             && (bVar1)) {
            *(uint *)(*param_1 + 0xc) = (uint)*(ushort *)param_1[10];
            param_1[10] = param_1[10] + 2;
            *(short *)((int)param_1 + 0x2e) = *(short *)((int)param_1 + 0x2e) + -1;
            bVar1 = false;
          }
          if (((*(uint *)(*param_1 + 8) & 1) != 0) && (*(short *)((int)param_1 + 0x36) != 0)) {
            *(short *)param_1[0xc] = (short)*(undefined4 *)(*param_1 + 0xc);
            param_1[0xc] = param_1[0xc] + 2;
            *(short *)((int)param_1 + 0x36) = *(short *)((int)param_1 + 0x36) + -1;
            bVar1 = true;
          }
          iVar3 = hal_get_tick();
        } while (((uint)(iVar3 - iVar2) < param_5) || (param_5 == 0xffffffff));
        local_3c = 3;
      }
    }
  }
  else {
    local_3c = 2;
  }
LAB_0800a082:
  *(undefined1 *)((int)param_1 + 0x49) = 1;
  *(undefined1 *)(param_1 + 0x12) = 0;
  return local_3c;
LAB_0800a062:
  iVar2 = SPI_EndRxTxTransaction(param_1,param_5,iVar2);
  local_3c = iVar2 != 0;
  if ((bool)local_3c) {
    param_1[0x13] = 0x20;
  }
  goto LAB_0800a082;
}


// ===== hal_spi_transmit_receive_dma @ 0800a0ac =====

/* Name: high confidence. HAL_SPI_TransmitReceive_DMA: two DMA channels (hdmatx/hdmarx), TX/RXDMAEN
    */

undefined1 hal_spi_transmit_receive_dma(int *param_1,int param_2,int param_3,short param_4)

{
  int iVar1;
  undefined1 local_28;
  undefined1 local_c;
  
  local_28 = 0;
  if ((char)param_1[0x12] == '\x01') {
    local_c = 2;
  }
  else {
    *(undefined1 *)(param_1 + 0x12) = 1;
    if ((*(char *)((int)param_1 + 0x49) == '\x01') ||
       (((param_1[1] == 0x104 && (param_1[2] == 0)) && (*(char *)((int)param_1 + 0x49) == '\x04'))))
    {
      if (((param_2 == 0) || (param_3 == 0)) || (param_4 == 0)) {
        local_28 = 1;
      }
      else {
        if (*(char *)((int)param_1 + 0x49) != '\x04') {
          *(undefined1 *)((int)param_1 + 0x49) = 5;
        }
        *(uint *)*param_1 = *(uint *)*param_1 & 0xffffffbf;
        param_1[0x13] = 0;
        param_1[10] = param_2;
        *(short *)(param_1 + 0xb) = param_4;
        *(short *)((int)param_1 + 0x2e) = param_4;
        param_1[0xc] = param_3;
        *(short *)(param_1 + 0xd) = param_4;
        *(short *)((int)param_1 + 0x36) = param_4;
        param_1[0xe] = 0;
        param_1[0xf] = 0;
        *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) & 0xffff9fff;
        if ((uint)param_1[3] < 0x701) {
          *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) | 0x1000;
          if (*(int *)(param_1[0x10] + 0x14) == 0x400) {
            if ((*(ushort *)(param_1 + 0xb) & 1) == 0) {
              *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) & 0xffffbfff;
              *(ushort *)((int)param_1 + 0x2e) = *(ushort *)((int)param_1 + 0x2e) >> 1;
            }
            else {
              *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) | 0x4000;
              *(ushort *)((int)param_1 + 0x2e) = (*(ushort *)((int)param_1 + 0x2e) >> 1) + 1;
            }
          }
          if (*(int *)(param_1[0x11] + 0x14) == 0x400) {
            *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) & 0xffffefff;
            if ((*(ushort *)((int)param_1 + 0x36) & 1) == 0) {
              *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) & 0xffffdfff;
              *(ushort *)((int)param_1 + 0x36) = *(ushort *)((int)param_1 + 0x36) >> 1;
            }
            else {
              *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) | 0x2000;
              *(ushort *)((int)param_1 + 0x36) = (*(ushort *)((int)param_1 + 0x36) >> 1) + 1;
            }
          }
        }
        else {
          *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) & 0xffffefff;
        }
        if (*(char *)((int)param_1 + 0x49) == '\x04') {
          *(code **)(param_1[0x11] + 0x2c) = SPI_DMAHalfReceiveCplt + 1;
          *(code **)(param_1[0x11] + 0x28) = SPI_DMAReceiveCplt + 1;
        }
        else {
          *(code **)(param_1[0x11] + 0x2c) = SPI_DMAHalfTransmitReceiveCplt + 1;
          *(code **)(param_1[0x11] + 0x28) = SPI_DMATransmitReceiveCplt + 1;
        }
        *(code **)(param_1[0x11] + 0x30) = SPI_DMAError + 1;
        *(undefined4 *)(param_1[0x11] + 0x34) = 0;
        iVar1 = dma_start_it(param_1[0x11],*param_1 + 0xc,param_1[0xc],
                             *(undefined2 *)((int)param_1 + 0x36));
        if (iVar1 == 0) {
          *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) | 1;
          *(undefined4 *)(param_1[0x10] + 0x2c) = 0;
          *(undefined4 *)(param_1[0x10] + 0x28) = 0;
          *(undefined4 *)(param_1[0x10] + 0x30) = 0;
          *(undefined4 *)(param_1[0x10] + 0x34) = 0;
          iVar1 = dma_start_it(param_1[0x10],param_1[10],*param_1 + 0xc,
                               *(undefined2 *)((int)param_1 + 0x2e));
          if (iVar1 == 0) {
            if ((*(uint *)*param_1 & 0x40) != 0x40) {
              *(uint *)*param_1 = *(uint *)*param_1 | 0x40;
            }
            *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) | 0x20;
            *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) | 2;
          }
          else {
            param_1[0x13] = param_1[0x13] | 0x10;
            local_28 = 1;
            *(undefined1 *)((int)param_1 + 0x49) = 1;
          }
        }
        else {
          param_1[0x13] = param_1[0x13] | 0x10;
          local_28 = 1;
          *(undefined1 *)((int)param_1 + 0x49) = 1;
        }
      }
    }
    else {
      local_28 = 2;
    }
    *(undefined1 *)(param_1 + 0x12) = 0;
    local_c = local_28;
  }
  return local_c;
}


// ===== hal_spi_txrx_cplt_callback @ 0800a3cc =====

/* Name: high confidence. empty weak callback, called from SPI DMA TxRx complete 0800C2AA */

void hal_spi_txrx_cplt_callback(void)

{
  return;
}


// ===== hal_spi_txrx_half_cplt_callback @ 0800a3d4 =====

/* Name: high confidence. empty weak callback, called from SPI DMA TxRx half complete 0800C1EC */

void hal_spi_txrx_half_cplt_callback(void)

{
  return;
}


// ===== SPI_DMAError @ 0800c1a2 =====

/* Name: high confidence. HAL: clear CR2 DMA enables, ErrorCode|=0x10 (DMA), State=READY,
   ErrorCallback */

void SPI_DMAError(int param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 0x24);
  *(uint *)(*piVar1 + 4) = *(uint *)(*piVar1 + 4) & 0xfffffffc;
  piVar1[0x13] = piVar1[0x13] | 0x10;
  *(undefined1 *)((int)piVar1 + 0x49) = 1;
  hal_spi_error_callback(piVar1);
  return;
}


// ===== SPI_DMAHalfReceiveCplt @ 0800c1d6 =====

/* Name: high confidence. HAL DMA half-cplt callback set by Receive_DMA and TransmitReceive_DMA */

void SPI_DMAHalfReceiveCplt(int param_1)

{
  spi1_rx_half_cplt_callback(*(undefined4 *)(param_1 + 0x24));
  return;
}


// ===== SPI_DMAHalfTransmitReceiveCplt @ 0800c1ec =====

/* Name: high confidence. HAL DMA half-cplt callback set only by TransmitReceive_DMA (0800a0ac) */

void SPI_DMAHalfTransmitReceiveCplt(int param_1)

{
  hal_spi_txrx_half_cplt_callback(*(undefined4 *)(param_1 + 0x24));
  return;
}


// ===== SPI_DMAReceiveCplt @ 0800c202 =====

/* Name: high confidence. HAL: DMA CCR CIRC check, clear ERRIE/DMAEN, EndRxTransaction,
   RxXferCount=0, State READY */

void SPI_DMAReceiveCplt(undefined4 *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  
  piVar1 = (int *)param_1[9];
  uVar2 = hal_get_tick();
  if ((*(uint *)*param_1 & 0x20) != 0x20) {
    *(uint *)(*piVar1 + 4) = *(uint *)(*piVar1 + 4) & 0xffffffdf;
    if ((piVar1[2] == 0) && (piVar1[1] == 0x104)) {
      *(uint *)(*piVar1 + 4) = *(uint *)(*piVar1 + 4) & 0xfffffffc;
    }
    else {
      *(uint *)(*piVar1 + 4) = *(uint *)(*piVar1 + 4) & 0xfffffffe;
    }
    iVar3 = SPI_EndRxTransaction(piVar1,100,uVar2);
    if (iVar3 != 0) {
      piVar1[0x13] = 0x20;
    }
    *(undefined2 *)((int)piVar1 + 0x36) = 0;
    *(undefined1 *)((int)piVar1 + 0x49) = 1;
    if (piVar1[0x13] != 0) {
      hal_spi_error_callback(piVar1);
      return;
    }
  }
  spi1_rx_cplt_callback(piVar1);
  return;
}


// ===== SPI_DMATransmitReceiveCplt @ 0800c2aa =====

/* Name: high confidence. HAL: EndRxTxTransaction, clear TX/RXDMAEN, both XferCounts=0, State READY
    */

void SPI_DMATransmitReceiveCplt(undefined4 *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  
  piVar1 = (int *)param_1[9];
  uVar2 = hal_get_tick();
  if ((*(uint *)*param_1 & 0x20) != 0x20) {
    *(uint *)(*piVar1 + 4) = *(uint *)(*piVar1 + 4) & 0xffffffdf;
    iVar3 = SPI_EndRxTxTransaction(piVar1,100,uVar2);
    if (iVar3 != 0) {
      piVar1[0x13] = piVar1[0x13] | 0x20;
    }
    *(uint *)(*piVar1 + 4) = *(uint *)(*piVar1 + 4) & 0xfffffffc;
    *(undefined2 *)((int)piVar1 + 0x2e) = 0;
    *(undefined2 *)((int)piVar1 + 0x36) = 0;
    *(undefined1 *)((int)piVar1 + 0x49) = 1;
    if (piVar1[0x13] != 0) {
      hal_spi_error_callback(piVar1);
      return;
    }
  }
  hal_spi_txrx_cplt_callback(piVar1);
  return;
}


// ===== SPI_EndRxTransaction @ 0800c340 =====

/* Name: high confidence. HAL: wait BSY(0x80) clear, then FRLVL(0x600) empty for 1-line/RXONLY
   master */

undefined1 SPI_EndRxTransaction(undefined4 *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined1 local_c;
  
  if ((param_1[1] == 0x104) && ((param_1[2] == 0x8000 || (param_1[2] == 0x400)))) {
    *(uint *)*param_1 = *(uint *)*param_1 & 0xffffffbf;
  }
  iVar1 = SPI_WaitFlagStateUntilTimeout(param_1,0x80,0,param_2,param_3);
  if (iVar1 == 0) {
    if ((param_1[1] == 0x104) &&
       (((param_1[2] == 0x8000 || (param_1[2] == 0x400)) &&
        (iVar1 = SPI_WaitFifoStateUntilTimeout(param_1,0x600,0,param_2,param_3), iVar1 != 0)))) {
      param_1[0x13] = param_1[0x13] | 0x20;
      local_c = 3;
    }
    else {
      local_c = 0;
    }
  }
  else {
    param_1[0x13] = param_1[0x13] | 0x20;
    local_c = 3;
  }
  return local_c;
}


// ===== SPI_EndRxTxTransaction @ 0800c410 =====

/* Name: high confidence. HAL: wait FTLVL(0x1800), BSY(0x80), FRLVL(0x600) empty; timeout sets
   ErrorCode FLAG */

undefined1 SPI_EndRxTxTransaction(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined1 local_c;
  
  iVar1 = SPI_WaitFifoStateUntilTimeout(param_1,0x1800,0,param_2,param_3);
  if (iVar1 == 0) {
    iVar1 = SPI_WaitFlagStateUntilTimeout(param_1,0x80,0,param_2,param_3);
    if (iVar1 == 0) {
      iVar1 = SPI_WaitFifoStateUntilTimeout(param_1,0x600,0,param_2,param_3);
      if (iVar1 == 0) {
        local_c = 0;
      }
      else {
        *(uint *)(param_1 + 0x4c) = *(uint *)(param_1 + 0x4c) | 0x20;
        local_c = 3;
      }
    }
    else {
      *(uint *)(param_1 + 0x4c) = *(uint *)(param_1 + 0x4c) | 0x20;
      local_c = 3;
    }
  }
  else {
    *(uint *)(param_1 + 0x4c) = *(uint *)(param_1 + 0x4c) | 0x20;
    local_c = 3;
  }
  return local_c;
}


// ===== SPI_WaitFifoStateUntilTimeout @ 0800c554 =====

/* Name: high confidence. HAL: polls SR(+8)&mask==state with HAL_GetTick timeout, returns 3
   (TIMEOUT) */

undefined1
SPI_WaitFifoStateUntilTimeout(int *param_1,uint param_2,uint param_3,int param_4,int param_5)

{
  int iVar1;
  int iVar2;
  uint local_24;
  int local_20;
  
  iVar1 = hal_get_tick();
  local_24 = param_4 + (param_5 - iVar1);
  iVar1 = hal_get_tick();
  local_20 = local_24 * ((uint)(DAT_200000ec * 0x23) >> 0x14);
  while( true ) {
    do {
      if ((*(uint *)(*param_1 + 8) & param_2) == param_3) {
        return 0;
      }
    } while (param_4 == -1);
    iVar2 = hal_get_tick();
    if ((local_24 <= (uint)(iVar2 - iVar1)) || (local_24 == 0)) break;
    if (local_20 == 0) {
      local_24 = 0;
    }
    local_20 = local_20 + -1;
  }
  *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) & 0xffffff1f;
  if ((param_1[1] == 0x104) && ((param_1[2] == 0x8000 || (param_1[2] == 0x400)))) {
    *(uint *)*param_1 = *(uint *)*param_1 & 0xffffffbf;
  }
  *(undefined1 *)((int)param_1 + 0x49) = 1;
  *(undefined1 *)(param_1 + 0x12) = 0;
  return 3;
}


// ===== SPI_WaitFlagStateUntilTimeout @ 0800c678 =====

/* Name: high confidence. HAL: polls SR flag set/clear with HAL_GetTick timeout, returns 3 (TIMEOUT)
    */

undefined1
SPI_WaitFlagStateUntilTimeout(int *param_1,uint param_2,char param_3,int param_4,int param_5)

{
  int iVar1;
  int iVar2;
  uint local_2c;
  int local_28;
  
  iVar1 = hal_get_tick();
  local_2c = param_4 + (param_5 - iVar1);
  iVar1 = hal_get_tick();
  local_28 = local_2c * ((DAT_200000ec & 0x7ffffff) >> 0xf);
  while( true ) {
    do {
      if (((*(uint *)(*param_1 + 8) & param_2) == param_2) == (bool)param_3) {
        return 0;
      }
    } while (param_4 == -1);
    iVar2 = hal_get_tick();
    if ((local_2c <= (uint)(iVar2 - iVar1)) || (local_2c == 0)) break;
    if (local_28 == 0) {
      local_2c = 0;
    }
    local_28 = local_28 + -1;
  }
  *(uint *)(*param_1 + 4) = *(uint *)(*param_1 + 4) & 0xffffff1f;
  if ((param_1[1] == 0x104) && ((param_1[2] == 0x8000 || (param_1[2] == 0x400)))) {
    *(uint *)*param_1 = *(uint *)*param_1 & 0xffffffbf;
  }
  *(undefined1 *)((int)param_1 + 0x49) = 1;
  *(undefined1 *)(param_1 + 0x12) = 0;
  return 3;
}


