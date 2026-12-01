// Puya PY32F0xx HAL: init, tick and delay.
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== hal_delay @ 08007a80 =====

/* Name: high confidence. HAL_Delay: busy-wait on tick counter 0x20001794 (+1 tick) */

void hal_delay(uint param_1)

{
  int iVar1;
  int iVar2;
  uint local_14;
  
  iVar1 = hal_get_tick();
  local_14 = param_1;
  if (param_1 != 0xffffffff) {
    local_14 = param_1 + DAT_2000027c;
  }
  do {
    iVar2 = hal_get_tick();
  } while ((uint)(iVar2 - iVar1) < local_14);
  return;
}


// ===== hal_get_tick @ 080082d8 =====

/* Name: high confidence. returns tick counter 0x20001794; used by all timeouts */

undefined4 hal_get_tick(void)

{
  return DAT_20001794;
}


// ===== hal_inc_tick @ 080082ec =====

/* Name: high confidence. tick += freq 0x2000027C; called from SysTick_Handler */

void hal_inc_tick(void)

{
  DAT_20001794 = DAT_20001794 + DAT_2000027c;
  return;
}


// ===== hal_init @ 08008300 =====

/* Name: high confidence. HAL_Init: hal_init_tick(3) then MSP init; first call of board init */

bool hal_init(void)

{
  int iVar1;
  bool local_c;
  
  iVar1 = hal_init_tick(3);
  if (iVar1 == 0) {
    hal_msp_init();
  }
  local_c = iVar1 != 0;
  return local_c;
}


// ===== hal_init_tick @ 0800832c =====

/* Name: high confidence. HAL_InitTick: SysTick config from 0x200000EC/1000, NVIC prio IRQ -1,
   stores prio */

bool hal_init_tick(uint param_1)

{
  uint p1;
  uint p2;
  int iVar1;
  bool local_10;
  
  p1 = DAT_200000ec;
  if (DAT_2000027c == 0) {
    local_10 = true;
  }
  else {
    p2 = __aeabi_uidiv(1000,DAT_2000027c);
    __aeabi_uidiv(p1,p2);
    iVar1 = hal_systick_config();
    if (iVar1 == 0) {
      local_10 = 3 < param_1;
      if (!local_10) {
        hal_nvic_set_priority(0xffffffff,param_1,0);
        DAT_20000280 = param_1;
      }
    }
    else {
      local_10 = true;
    }
  }
  return local_10;
}


// ===== systick_irq_enable @ 0800921c =====

/* Name: high confidence. SysTick CTRL (0xE000E010) |= TICKINT; HAL_ResumeTick, used after low-power
   wait in 080067B4 */

void systick_irq_enable(void)

{
  uint uVar1;
  
  uVar1 = DAT_e000e010;
  DAT_e000e010 = uVar1 | 2;
  return;
}


// ===== syscfg_cfgr3_set_bits @ 0800a3dc =====

/* Name: medium confidence. ORs arg into 0x4001001C (PY32 SYSCFG_CFGR3 DMA request map); called with
   0x200 before SPI1 DMA */

void syscfg_cfgr3_set_bits(uint param_1)

{
  uint uVar1;
  
  uVar1 = DAT_4001001c;
  DAT_4001001c = uVar1 | param_1;
  return;
}


// ===== systick_irq_disable @ 0800a404 =====

/* Name: high confidence. SysTick CTRL &= ~TICKINT; HAL_SuspendTick before low-power wait */

void systick_irq_disable(void)

{
  uint uVar1;
  
  uVar1 = DAT_e000e010;
  DAT_e000e010 = uVar1 & 0xfffffffd;
  return;
}


