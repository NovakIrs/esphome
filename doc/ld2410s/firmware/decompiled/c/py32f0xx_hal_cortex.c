// Puya PY32F0xx HAL: NVIC and SysTick wrappers.
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== hal_nvic_disable_irq @ 0800849a =====

/* Name: high confidence. wrapper of FUN_0800b3f4 which writes NVIC ICER 0xE000E180 */

void hal_nvic_disable_irq(char param_1)

{
  nvic_disable_irq((int)param_1);
  return;
}


// ===== hal_nvic_enable_irq @ 080084b2 =====

/* Name: high confidence. wrapper of FUN_0800b414 which writes NVIC ISER 0xE000E100 */

void hal_nvic_enable_irq(char param_1)

{
  nvic_enable_irq((int)param_1);
  return;
}


// ===== hal_nvic_set_priority @ 080084ca =====

/* Name: high confidence. wrapper of FUN_0800b434 writing NVIC IPR / SHPR */

void hal_nvic_set_priority(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  nvic_set_priority((int)(char)param_1,param_2,param_3,param_1,param_1,param_3);
  return;
}


// ===== hal_systick_config @ 0800a3f4 =====

/* Name: high confidence. thin wrapper to 0800CBEC (SysTick_Config) from HAL_InitTick 0800832C */

void hal_systick_config(undefined4 param_1)

{
  SysTick_Config(param_1);
  return;
}


