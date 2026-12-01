// Puya PY32F0xx HAL: TIM base and its weak callbacks.
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== hal_tim_break_callback @ 0800a414 =====

/* Name: medium confidence. empty weak callback for TIM SR bit7 (BIF) in TIM IRQ handler */

void hal_tim_break_callback(void)

{
  return;
}


// ===== hal_tim_commutation_callback @ 0800a41c =====

/* Name: medium confidence. empty weak callback for TIM SR bit5 (COMIF) in TIM IRQ handler */

void hal_tim_commutation_callback(void)

{
  return;
}


// ===== hal_tim_base_init @ 0800a424 =====

/* Name: high confidence. HAL_TIM_Base_Init: state byte +0x3D, MspInit, TIM_Base_SetConfig 0800CCD4;
   TIM14 handle */

undefined1 hal_tim_base_init(undefined4 *param_1)

{
  undefined1 local_c;
  
  if (param_1 == (undefined4 *)0x0) {
    local_c = 1;
  }
  else {
    if (*(char *)((int)param_1 + 0x3d) == '\0') {
      *(undefined1 *)(param_1 + 0xf) = 0;
      hal_tim14_msp_init(param_1);
    }
    *(undefined1 *)((int)param_1 + 0x3d) = 2;
    TIM_Base_SetConfig(*param_1,param_1 + 1);
    *(undefined1 *)((int)param_1 + 0x3d) = 1;
    local_c = 0;
  }
  return local_c;
}


// ===== hal_tim_base_start_it @ 0800a4c4 =====

/* Name: high confidence. DIER|=UIE, CEN unless slave mode trigger (SMS==6); started via 0800D1FC */

undefined4 hal_tim_base_start_it(int *param_1)

{
  *(uint *)(*param_1 + 0xc) = *(uint *)(*param_1 + 0xc) | 1;
  if ((*(uint *)(*param_1 + 8) & 7) != 6) {
    *(uint *)*param_1 = *(uint *)*param_1 | 1;
  }
  return 0;
}


// ===== hal_tim_base_stop_it @ 0800a4fc =====

/* Name: high confidence. DIER&=~UIE, clears CEN if no CCxE/CCxNE active; stopped via 0800D210 */

undefined4 hal_tim_base_stop_it(int *param_1)

{
  *(uint *)(*param_1 + 0xc) = *(uint *)(*param_1 + 0xc) & 0xfffffffe;
  if (((*(uint *)(*param_1 + 0x20) & 0x1111) == 0) && ((*(uint *)(*param_1 + 0x20) & 0x444) == 0)) {
    *(uint *)*param_1 = *(uint *)*param_1 & 0xfffffffe;
  }
  return 0;
}


// ===== hal_tim_ic_capture_callback @ 0800a54c =====

/* Name: medium confidence. empty weak callback for CCx capture path in TIM IRQ handler */

void hal_tim_ic_capture_callback(void)

{
  return;
}


// ===== hal_tim_irq_handler @ 0800a554 =====

/* Name: high confidence. HAL_TIM_IRQHandler: dispatch CC1-4/UIF/BIF/TIF/COMIF; called from
   IRQ19_Handler (TIM14) */

void hal_tim_irq_handler(int *param_1)

{
  if (((*(uint *)(*param_1 + 0x10) & 2) != 0) && ((*(uint *)(*param_1 + 0xc) & 2) != 0)) {
    *(undefined4 *)(*param_1 + 0x10) = 0xfffffffd;
    *(undefined1 *)(param_1 + 7) = 1;
    if ((*(uint *)(*param_1 + 0x18) & 3) == 0) {
      hal_tim_oc_delay_elapsed_callback(param_1);
      hal_tim_pwm_pulse_finished_callback(param_1);
    }
    else {
      hal_tim_ic_capture_callback(param_1);
    }
    *(undefined1 *)(param_1 + 7) = 0;
  }
  if (((*(uint *)(*param_1 + 0x10) & 4) != 0) && ((*(uint *)(*param_1 + 0xc) & 4) != 0)) {
    *(undefined4 *)(*param_1 + 0x10) = 0xfffffffb;
    *(undefined1 *)(param_1 + 7) = 2;
    if ((*(uint *)(*param_1 + 0x18) & 0x3ff) >> 8 == 0) {
      hal_tim_oc_delay_elapsed_callback(param_1);
      hal_tim_pwm_pulse_finished_callback(param_1);
    }
    else {
      hal_tim_ic_capture_callback(param_1);
    }
    *(undefined1 *)(param_1 + 7) = 0;
  }
  if (((*(uint *)(*param_1 + 0x10) & 8) != 0) && ((*(uint *)(*param_1 + 0xc) & 8) != 0)) {
    *(undefined4 *)(*param_1 + 0x10) = 0xfffffff7;
    *(undefined1 *)(param_1 + 7) = 4;
    if ((*(uint *)(*param_1 + 0x1c) & 3) == 0) {
      hal_tim_oc_delay_elapsed_callback(param_1);
      hal_tim_pwm_pulse_finished_callback(param_1);
    }
    else {
      hal_tim_ic_capture_callback(param_1);
    }
    *(undefined1 *)(param_1 + 7) = 0;
  }
  if (((*(uint *)(*param_1 + 0x10) & 0x10) != 0) && ((*(uint *)(*param_1 + 0xc) & 0x10) != 0)) {
    *(undefined4 *)(*param_1 + 0x10) = 0xffffffef;
    *(undefined1 *)(param_1 + 7) = 8;
    if ((*(uint *)(*param_1 + 0x1c) & 0x3ff) >> 8 == 0) {
      hal_tim_oc_delay_elapsed_callback(param_1);
      hal_tim_pwm_pulse_finished_callback(param_1);
    }
    else {
      hal_tim_ic_capture_callback(param_1);
    }
    *(undefined1 *)(param_1 + 7) = 0;
  }
  if (((*(uint *)(*param_1 + 0x10) & 1) != 0) && ((*(uint *)(*param_1 + 0xc) & 1) != 0)) {
    *(undefined4 *)(*param_1 + 0x10) = 0xfffffffe;
    tim14_timeout_exit_config_mode(param_1);
  }
  if (((*(uint *)(*param_1 + 0x10) & 0xff) >> 7 != 0) &&
     ((*(uint *)(*param_1 + 0xc) & 0xff) >> 7 != 0)) {
    *(undefined4 *)(*param_1 + 0x10) = 0xffffff7f;
    hal_tim_break_callback(param_1);
  }
  if (((*(uint *)(*param_1 + 0x10) & 0x40) != 0) && ((*(uint *)(*param_1 + 0xc) & 0x40) != 0)) {
    *(undefined4 *)(*param_1 + 0x10) = 0xffffffbf;
    hal_tim_trigger_callback(param_1);
  }
  if (((*(uint *)(*param_1 + 0x10) & 0x20) != 0) && ((*(uint *)(*param_1 + 0xc) & 0x20) != 0)) {
    *(undefined4 *)(*param_1 + 0x10) = 0xffffffdf;
    hal_tim_commutation_callback(param_1);
  }
  return;
}


// ===== hal_tim_oc_delay_elapsed_callback @ 0800a7be =====

/* Name: medium confidence. empty weak callback for CCx output-compare path in TIM IRQ handler */

void hal_tim_oc_delay_elapsed_callback(void)

{
  return;
}


// ===== hal_tim_pwm_pulse_finished_callback @ 0800a7c6 =====

/* Name: medium confidence. empty weak callback after OC delay elapsed in TIM IRQ handler */

void hal_tim_pwm_pulse_finished_callback(void)

{
  return;
}


// ===== hal_tim_trigger_callback @ 0800a7e8 =====

/* Name: medium confidence. empty weak callback for TIM SR bit6 (TIF) in TIM IRQ handler */

void hal_tim_trigger_callback(void)

{
  return;
}


// ===== TIM_Base_SetConfig @ 0800ccd4 =====

/* Name: high confidence. HAL: CR1 CMS/DIR/CKD/ARPE per TIM1/3/14/16/17 bases, ARR, PSC, RCR, EGR=UG
    */

void TIM_Base_SetConfig(uint *param_1,uint *param_2)

{
  uint local_c;
  
  local_c = *param_1;
  if ((param_1 == (uint *)&DAT_40012c00) || (param_1 == (uint *)&DAT_40000400)) {
    local_c = local_c & 0xffffff8f | param_2[1];
  }
  if ((((param_1 == (uint *)&DAT_40012c00) || (param_1 == (uint *)&DAT_40000400)) ||
      (param_1 == (uint *)&DAT_40002000)) ||
     ((param_1 == (uint *)&DAT_40014400 || (param_1 == (uint *)&DAT_40014800)))) {
    local_c = local_c & 0xfffffcff | param_2[3];
  }
  *param_1 = local_c & 0xffffff7f | param_2[5];
  param_1[0xb] = param_2[2];
  param_1[10] = *param_2;
  if (((param_1 == (uint *)&DAT_40012c00) || (param_1 == (uint *)&DAT_40014400)) ||
     (param_1 == (uint *)&DAT_40014800)) {
    param_1[0xc] = param_2[4];
  }
  param_1[5] = 1;
  return;
}


