// Puya PY32F0xx HAL: LPTIM.
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== lptim_autoreload_match_callback @ 080083bc =====

/* Name: medium confidence. empty weak callback called from lptim_irq_handler */

void lptim_autoreload_match_callback(void)

{
  return;
}


// ===== lptim_irq_handler @ 080083c4 =====

/* Name: medium confidence. checks ISR/IER bit1 (ARRM), writes ICR=2; via FUN_0800af70 = IRQ17
   vector (LPTIM1) */

void lptim_irq_handler(int *param_1)

{
  if (((*(uint *)*param_1 & 2) != 0) && ((*(uint *)(*param_1 + 8) & 2) != 0)) {
    *(undefined4 *)(*param_1 + 4) = 2;
    lptim_autoreload_match_callback(param_1);
  }
  return;
}


// ===== lptim_init @ 08008404 =====

/* Name: medium confidence. HAL_LPTIM_Init on 0x40007C00: state, CFGR mask 0xFFBFF1FF |=
   presc|update */

undefined1 lptim_init(int *param_1)

{
  undefined1 local_c;
  
  if (param_1 == (int *)0x0) {
    local_c = 1;
  }
  else {
    if (*(char *)((int)param_1 + 0xd) == '\0') {
      *(undefined1 *)(param_1 + 3) = 0;
      lptim_msp_init(param_1);
    }
    *(undefined1 *)((int)param_1 + 0xd) = 2;
    *(uint *)(*param_1 + 0xc) = *(uint *)(*param_1 + 0xc) & 0xffbff1ff | param_1[1] | param_1[2];
    *(undefined1 *)((int)param_1 + 0xd) = 1;
    local_c = 0;
  }
  return local_c;
}


