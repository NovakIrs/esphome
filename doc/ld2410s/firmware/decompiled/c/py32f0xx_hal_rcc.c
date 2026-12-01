// Puya PY32F0xx HAL: RCC (clocks) and RCCEx.
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== rcc_periph_clk_config @ 0800857c =====

/* Name: medium confidence. HAL_RCCEx_PeriphCLKConfig: PWR DBP, RCC_BDCR 0x4002105C RTC src, CCIPR
   0x40021054 */

undefined1 rcc_periph_clk_config(byte *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  bool bVar6;
  
  if ((int)((uint)param_1[2] * 0x40000000) < 0) {
    iVar4 = DAT_4002103c;
    bVar6 = -1 < iVar4 * 8;
    if (bVar6) {
      uVar1 = DAT_4002103c;
      DAT_4002103c = uVar1 | 0x10000000;
      uVar2 = DAT_4002103c;
    }
    iVar4 = DAT_40007000;
    if (-1 < iVar4 * 0x800000) {
      uVar1 = DAT_40007000;
      DAT_40007000 = uVar1 | 0x100;
      iVar4 = hal_get_tick();
      while (iVar5 = DAT_40007000, -1 < iVar5 * 0x800000) {
        iVar5 = hal_get_tick();
        if (2 < (uint)(iVar5 - iVar4)) {
          return 3;
        }
      }
    }
    uVar1 = DAT_4002105c;
    if (((uVar1 & 0x300) != 0) && ((uVar1 & 0x300) != (*(uint *)(param_1 + 0x14) & 0x300))) {
      uVar1 = DAT_4002105c;
      uVar3 = DAT_4002105c;
      DAT_4002105c = uVar3 | 0x10000;
      uVar3 = DAT_4002105c;
      DAT_4002105c = uVar3 & 0xfffeffff;
      DAT_4002105c = uVar1 & 0xfffffcff;
      if ((uVar1 & 1) != 0) {
        iVar4 = hal_get_tick();
        while (uVar1 = DAT_4002105c, (uVar1 & 2) == 0) {
          iVar5 = hal_get_tick();
          if (5000 < (uint)(iVar5 - iVar4)) {
            return 3;
          }
        }
      }
    }
    uVar1 = DAT_4002105c;
    DAT_4002105c = uVar1 & 0xfffffcff | *(uint *)(param_1 + 0x14);
    if (bVar6) {
      uVar1 = DAT_4002103c;
      DAT_4002103c = uVar1 & 0xefffffff;
    }
  }
  if ((*param_1 & 1) != 0) {
    uVar1 = DAT_40021054;
    DAT_40021054 = uVar1 & 0xffffff7f | *(uint *)(param_1 + 4);
  }
  if ((int)((uint)*param_1 * 0x40000000) < 0) {
    uVar1 = DAT_40021054;
    DAT_40021054 = uVar1 & 0xfffffeff | *(uint *)(param_1 + 8);
  }
  if ((int)((uint)*param_1 * 0x4000000) < 0) {
    uVar1 = DAT_40021054;
    DAT_40021054 = uVar1 & 0xfffffdff | *(uint *)(param_1 + 0xc);
  }
  if ((int)((uint)param_1[1] * 0x40000000) < 0) {
    uVar1 = DAT_40021054;
    DAT_40021054 = uVar1 & 0xfff3ffff | *(uint *)(param_1 + 0x10);
  }
  return 0;
}


// ===== rcc_clock_config @ 08008758 =====

/* Name: high confidence. HAL_RCC_ClockConfig: FLASH_ACR latency, RCC_CFGR SW/HPRE/PPRE,
   SystemCoreClock, tick */

undefined1 rcc_clock_config(byte *param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  undefined1 local_c;
  
  if (param_1 == (byte *)0x0) {
    local_c = 1;
  }
  else {
    uVar1 = DAT_40022000;
    if ((uVar1 & 1) < param_2) {
      uVar1 = DAT_40022000;
      DAT_40022000 = uVar1 & 0xfffffffe | param_2;
      iVar2 = hal_get_tick();
      do {
        uVar1 = DAT_40022000;
        if ((uVar1 & 1) == param_2) goto LAB_080087c2;
        iVar3 = hal_get_tick();
      } while ((uint)(iVar3 - iVar2) < 0x1389);
      local_c = 3;
    }
    else {
LAB_080087c2:
      if ((int)((uint)*param_1 * 0x40000000) < 0) {
        if ((int)((uint)*param_1 * 0x20000000) < 0) {
          uVar1 = DAT_40021008;
          DAT_40021008 = uVar1 | 0x7000;
        }
        uVar1 = DAT_40021008;
        DAT_40021008 = uVar1 & 0xfffff0ff | *(uint *)(param_1 + 8);
      }
      if ((*param_1 & 1) == 0) {
LAB_080088ec:
        uVar1 = DAT_40022000;
        if (param_2 < (uVar1 & 1)) {
          uVar1 = DAT_40022000;
          DAT_40022000 = uVar1 & 0xfffffffe | param_2;
          iVar2 = hal_get_tick();
          do {
            uVar1 = DAT_40022000;
            if ((uVar1 & 1) == param_2) goto LAB_0800893e;
            iVar3 = hal_get_tick();
          } while ((uint)(iVar3 - iVar2) < 0x1389);
          local_c = 3;
        }
        else {
LAB_0800893e:
          if ((int)((uint)*param_1 * 0x20000000) < 0) {
            uVar1 = DAT_40021008;
            DAT_40021008 = uVar1 & 0xffff8fff | *(uint *)(param_1 + 0xc);
          }
          uVar4 = rcc_get_sysclk_freq();
          uVar1 = DAT_40021008;
          DAT_200000ec = uVar4 >> (*(uint *)(&DAT_0800ed60 + ((uVar1 & 0xf00) >> 6)) & 0x1f);
          local_c = hal_init_tick(DAT_20000280);
        }
      }
      else {
        if (*(int *)(param_1 + 4) == 1) {
          iVar2 = DAT_40021000;
          if (-1 < iVar2 * 0x4000) {
            return 1;
          }
        }
        else if (*(int *)(param_1 + 4) == 0) {
          iVar2 = DAT_40021000;
          if (-1 < iVar2 * 0x200000) {
            return 1;
          }
        }
        else if (*(int *)(param_1 + 4) == 2) {
          iVar2 = DAT_40021000;
          if (-1 < iVar2 * 0x40) {
            return 1;
          }
        }
        else if (*(int *)(param_1 + 4) == 4) {
          iVar2 = DAT_4002105c;
          if (-1 < iVar2 * 0x40000000) {
            return 1;
          }
        }
        else {
          iVar2 = DAT_40021060;
          if (-1 < iVar2 * 0x40000000) {
            return 1;
          }
        }
        uVar1 = DAT_40021008;
        DAT_40021008 = uVar1 & 0xfffffff8 | *(uint *)(param_1 + 4);
        iVar2 = hal_get_tick();
        do {
          uVar1 = DAT_40021008;
          if ((uVar1 & 0x38) == *(int *)(param_1 + 4) * 8) goto LAB_080088ec;
          iVar3 = hal_get_tick();
        } while ((uint)(iVar3 - iVar2) < 0x1389);
        local_c = 3;
      }
    }
  }
  return local_c;
}


// ===== rcc_get_hclk_freq @ 080089ac =====

/* Name: high confidence. returns SystemCoreClock 0x200000EC */

undefined4 rcc_get_hclk_freq(void)

{
  return DAT_200000ec;
}


// ===== rcc_get_pclk_freq @ 080089b8 =====

/* Name: high confidence. HCLK >> APB prescaler table 0x0800EDA0; used for USART baud calc */

uint rcc_get_pclk_freq(void)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = rcc_get_hclk_freq();
  uVar1 = DAT_40021008;
  return uVar2 >> (*(uint *)(&DAT_0800eda0 + ((uVar1 & 0x7000) >> 10)) & 0x1f);
}


// ===== rcc_get_sysclk_freq @ 080089dc =====

/* Name: high confidence. SYSCLK from RCC_CFGR SWS: HSI 4/8/16/22.12/24 MHz table, HSE, PLL x2,
   LSI/LSE 32768 */

uint rcc_get_sysclk_freq(void)

{
  uint uVar1;
  uint local_28;
  uint local_24 [7];
  
  local_24[0] = 4000000;
  local_24[1] = 8000000;
  local_24[2] = 16000000;
  local_24[3] = 0x1518640;
  local_24[4] = 24000000;
  uVar1 = DAT_40021008;
  if ((uVar1 & 0x3f) >> 3 == 0) {
    uVar1 = DAT_40021000;
    local_24[6] = 1 << ((uVar1 & 0x3800) >> 0xb);
    uVar1 = DAT_40021004;
    local_28 = (uVar1 & 0xffff) >> 0xd;
    if (4 < local_28) {
      local_28 = 0;
    }
    local_24[5] = __aeabi_uidiv(local_24[local_28],local_24[6]);
  }
  else {
    uVar1 = DAT_40021008;
    if ((uVar1 & 0x38) == 8) {
      local_24[5] = 24000000;
    }
    else {
      uVar1 = DAT_40021008;
      if ((uVar1 & 0x38) == 0x10) {
        uVar1 = DAT_4002100c;
        if ((uVar1 & 1) == 0) {
          uVar1 = DAT_40021004;
          local_28 = (uVar1 & 0xffff) >> 0xd;
          if (4 < local_28) {
            local_28 = 0;
          }
          local_24[5] = local_24[local_28] << 1;
        }
        else if ((uVar1 & 1) == 1) {
          local_24[5] = 48000000;
        }
        else {
          local_24[5] = 48000000;
        }
      }
      else {
        uVar1 = DAT_40021008;
        if ((uVar1 & 0x38) == 0x20) {
          local_24[5] = 0x8000;
        }
        else {
          uVar1 = DAT_40021008;
          if ((uVar1 & 0x38) == 0x18) {
            local_24[5] = 0x8000;
          }
          else {
            local_24[5] = 0;
          }
        }
      }
    }
  }
  return local_24[5];
}


// ===== rcc_osc_config @ 08008b08 =====

/* Name: high confidence. HAL_RCC_OscConfig: HSE on/bypass, HSI trim ICSCR, LSI/LSE, tick timeouts
    */

undefined1 rcc_osc_config(byte *param_1)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  bool bVar6;
  
  if (param_1 == (byte *)0x0) {
    return 1;
  }
  if ((*param_1 & 1) != 0) {
    uVar5 = DAT_40021008;
    uVar2 = DAT_4002100c;
    if ((((uVar5 & 0x38) == 0x10) && ((uVar2 & 1) == 1)) || ((uVar5 & 0x38) == 8)) {
      iVar3 = DAT_40021000;
      if ((iVar3 * 0x4000 < 0) && (*(int *)(param_1 + 4) == 0)) {
        return 1;
      }
    }
    else {
      if (*(int *)(param_1 + 4) != 0) {
        if (*(int *)(param_1 + 8) == 0) {
          return 1;
        }
        uVar5 = DAT_40021010;
        DAT_40021010 = uVar5 & 0xfffffff3 | *(uint *)(param_1 + 8);
      }
      if (*(int *)(param_1 + 4) == 0x10000) {
        uVar5 = DAT_40021000;
        DAT_40021000 = uVar5 | 0x10000;
      }
      else if (*(int *)(param_1 + 4) == 0x50000) {
        uVar5 = DAT_40021000;
        DAT_40021000 = uVar5 | 0x40000;
        uVar5 = DAT_40021000;
        DAT_40021000 = uVar5 | 0x10000;
      }
      else {
        uVar5 = DAT_40021000;
        DAT_40021000 = uVar5 & 0xfffeffff;
        uVar5 = DAT_40021000;
        DAT_40021000 = uVar5 & 0xfffbffff;
      }
      if (*(int *)(param_1 + 4) == 0) {
        iVar3 = hal_get_tick();
        while (iVar4 = DAT_40021000, iVar4 * 0x4000 < 0) {
          iVar4 = hal_get_tick();
          if (200 < (uint)(iVar4 - iVar3)) {
            return 3;
          }
        }
      }
      else {
        iVar3 = hal_get_tick();
        while (iVar4 = DAT_40021000, -1 < iVar4 * 0x4000) {
          iVar4 = hal_get_tick();
          if (200 < (uint)(iVar4 - iVar3)) {
            return 3;
          }
        }
      }
    }
  }
  if ((int)((uint)*param_1 * 0x40000000) < 0) {
    uVar5 = DAT_40021008;
    uVar5 = uVar5 & 0x38;
    uVar2 = DAT_4002100c;
    if (((uVar5 == 0x10) && ((uVar2 & 1) == 0)) || (uVar5 == 0)) {
      iVar3 = DAT_40021000;
      if ((iVar3 * 0x200000 < 0) && (*(int *)(param_1 + 0x14) == 0)) {
        return 1;
      }
      uVar2 = DAT_40021004;
      DAT_40021004 = uVar2 & 0xffff0000 | *(uint *)(param_1 + 0x1c);
      iVar3 = hal_get_tick();
      while (iVar4 = DAT_40021000, -1 < iVar4 * 0x200000) {
        iVar4 = hal_get_tick();
        if (2 < (uint)(iVar4 - iVar3)) {
          return 3;
        }
      }
      if (uVar5 == 0) {
        uVar5 = DAT_40021000;
        DAT_40021000 = uVar5 & 0xffffc7ff | *(uint *)(param_1 + 0x18);
        uVar2 = rcc_get_sysclk_freq();
        uVar5 = DAT_40021008;
        DAT_200000ec = uVar2 >> (*(uint *)(&DAT_0800ed60 + ((uVar5 & 0xf00) >> 6)) & 0x1f);
      }
      iVar3 = hal_init_tick(DAT_20000280);
      if (iVar3 != 0) {
        return 1;
      }
    }
    else if (*(int *)(param_1 + 0x14) == 0) {
      uVar5 = DAT_40021000;
      DAT_40021000 = uVar5 & 0xfffffeff;
      iVar3 = hal_get_tick();
      while (iVar4 = DAT_40021000, iVar4 * 0x200000 < 0) {
        iVar4 = hal_get_tick();
        if (2 < (uint)(iVar4 - iVar3)) {
          return 3;
        }
      }
    }
    else {
      uVar5 = DAT_40021000;
      DAT_40021000 = uVar5 & 0xffffc7ff | *(uint *)(param_1 + 0x18);
      uVar5 = DAT_40021000;
      DAT_40021000 = uVar5 | 0x100;
      iVar3 = hal_get_tick();
      while (iVar4 = DAT_40021000, -1 < iVar4 * 0x200000) {
        iVar4 = hal_get_tick();
        if (2 < (uint)(iVar4 - iVar3)) {
          return 3;
        }
      }
      uVar5 = DAT_40021004;
      DAT_40021004 = uVar5 & 0xffff0000 | *(uint *)(param_1 + 0x1c);
    }
  }
  if ((int)((uint)*param_1 * 0x10000000) < 0) {
    uVar5 = DAT_40021008;
    if ((uVar5 & 0x38) == 0x18) {
      iVar3 = DAT_40021060;
      if ((iVar3 * 0x40000000 < 0) && (*(int *)(param_1 + 0x20) == 0)) {
        return 1;
      }
    }
    else if (*(int *)(param_1 + 0x20) == 0) {
      uVar5 = DAT_40021060;
      DAT_40021060 = uVar5 & 0xfffffffe;
      iVar3 = hal_get_tick();
      while (iVar4 = DAT_40021060, iVar4 * 0x40000000 < 0) {
        iVar4 = hal_get_tick();
        if (2 < (uint)(iVar4 - iVar3)) {
          return 3;
        }
      }
    }
    else {
      uVar5 = DAT_40021060;
      DAT_40021060 = uVar5 | 1;
      iVar3 = hal_get_tick();
      while (iVar4 = DAT_40021060, -1 < iVar4 * 0x40000000) {
        iVar4 = hal_get_tick();
        if (2 < (uint)(iVar4 - iVar3)) {
          return 3;
        }
      }
    }
  }
  if ((int)((uint)*param_1 * 0x20000000) < 0) {
    uVar5 = DAT_40021008;
    if ((uVar5 & 0x38) == 0x20) {
      iVar3 = DAT_4002105c;
      if ((iVar3 * 0x40000000 < 0) && (*(int *)(param_1 + 0xc) == 0)) {
        return 1;
      }
    }
    else {
      iVar3 = DAT_4002103c;
      bVar6 = -1 < iVar3 * 8;
      if (bVar6) {
        uVar5 = DAT_4002103c;
        DAT_4002103c = uVar5 | 0x10000000;
        uVar1 = DAT_4002103c;
      }
      iVar3 = DAT_40007000;
      if (-1 < iVar3 * 0x800000) {
        uVar5 = DAT_40007000;
        DAT_40007000 = uVar5 | 0x100;
        iVar3 = hal_get_tick();
        while (iVar4 = DAT_40007000, -1 < iVar4 * 0x800000) {
          iVar4 = hal_get_tick();
          if (2 < (uint)(iVar4 - iVar3)) {
            return 3;
          }
        }
      }
      if (*(int *)(param_1 + 0xc) != 0) {
        if ((param_1[0x12] & 3) == 0) {
          uVar5 = DAT_40021010;
          DAT_40021010 = (uVar5 & 0xfffcffff) + 0x20000;
        }
        else {
          uVar5 = DAT_40021010;
          DAT_40021010 = uVar5 & 0xfffcffff | *(uint *)(param_1 + 0x10);
        }
      }
      if (*(int *)(param_1 + 0xc) == 1) {
        uVar5 = DAT_4002105c;
        DAT_4002105c = uVar5 | 1;
      }
      else if (*(int *)(param_1 + 0xc) == 5) {
        uVar5 = DAT_4002105c;
        DAT_4002105c = uVar5 | 4;
        uVar5 = DAT_4002105c;
        DAT_4002105c = uVar5 | 1;
      }
      else {
        uVar5 = DAT_4002105c;
        DAT_4002105c = uVar5 & 0xfffffffe;
        uVar5 = DAT_4002105c;
        DAT_4002105c = uVar5 & 0xfffffffb;
      }
      if (*(int *)(param_1 + 0xc) == 0) {
        iVar3 = hal_get_tick();
        while (iVar4 = DAT_4002105c, iVar4 * 0x40000000 < 0) {
          iVar4 = hal_get_tick();
          if (5000 < (uint)(iVar4 - iVar3)) {
            return 3;
          }
        }
      }
      else {
        iVar3 = hal_get_tick();
        while (iVar4 = DAT_4002105c, -1 < iVar4 * 0x40000000) {
          iVar4 = hal_get_tick();
          if (5000 < (uint)(iVar4 - iVar3)) {
            return 3;
          }
        }
      }
      if (bVar6) {
        uVar5 = DAT_4002103c;
        DAT_4002103c = uVar5 & 0xefffffff;
      }
    }
  }
  if (*(int *)(param_1 + 0x24) != 0) {
    uVar5 = DAT_40021008;
    if ((uVar5 & 0x38) == 0x10) {
      if (*(int *)(param_1 + 0x24) == 1) {
        return 1;
      }
      uVar5 = DAT_4002100c;
      if ((uVar5 & 1) != *(uint *)(param_1 + 0x28)) {
        return 1;
      }
    }
    else if (*(int *)(param_1 + 0x24) == 2) {
      uVar5 = DAT_40021000;
      DAT_40021000 = uVar5 & 0xfeffffff;
      iVar3 = hal_get_tick();
      while (iVar4 = DAT_40021000, iVar4 * 0x40 < 0) {
        iVar4 = hal_get_tick();
        if (2 < (uint)(iVar4 - iVar3)) {
          return 3;
        }
      }
      if ((*(int *)(param_1 + 0x28) == 0) && (uVar5 = rcc_get_hsi_freq(), uVar5 < 16000000)) {
        return 1;
      }
      uVar5 = DAT_4002100c;
      DAT_4002100c = uVar5 & 0xfffffffe | *(uint *)(param_1 + 0x28);
      uVar5 = DAT_40021000;
      DAT_40021000 = uVar5 | 0x1000000;
      iVar3 = hal_get_tick();
      while (iVar4 = DAT_40021000, -1 < iVar4 * 0x40) {
        iVar4 = hal_get_tick();
        if (2 < (uint)(iVar4 - iVar3)) {
          return 3;
        }
      }
    }
    else {
      uVar5 = DAT_40021000;
      DAT_40021000 = uVar5 & 0xfeffffff;
      uVar5 = DAT_4002100c;
      DAT_4002100c = uVar5 & 0xfffffffe;
      iVar3 = hal_get_tick();
      while (iVar4 = DAT_40021000, iVar4 * 0x40 < 0) {
        iVar4 = hal_get_tick();
        if (2 < (uint)(iVar4 - iVar3)) {
          return 3;
        }
      }
    }
  }
  return 0;
}


// ===== rcc_get_hsi_freq @ 0800bba8 =====

/* Name: high confidence. table 0x0800EDC0 indexed by RCC_ICSCR (0x40021004) bits 15:13 (HSI_FS);
   used by RCC osc config */

undefined4 rcc_get_hsi_freq(void)

{
  uint uVar1;
  
  uVar1 = DAT_40021004;
  return *(undefined4 *)(&DAT_0800edc0 + ((uVar1 & 0xffff) >> 0xd) * 4);
}


