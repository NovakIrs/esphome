// CMSIS-DSP library <arm_math.h>.
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== arm_cmplx_mag_f32 @ 0800d5f8 =====

/* WARNING: Unknown calling convention */

void arm_cmplx_mag_f32(undefined *p1,undefined *p2,uint p3)

{
  float fVar1;
  float fVar2;
  float *pfVar3;
  uint local_14;
  undefined *local_10;
  float *local_c;
  
  local_10 = p2;
  local_c = (float *)p1;
  for (local_14 = p3; local_14 != 0; local_14 = local_14 - 1) {
    pfVar3 = local_c + 1;
    fVar1 = *local_c;
    local_c = local_c + 2;
    fVar2 = *pfVar3;
    fVar1 = __aeabi_fmul(fVar1,fVar1);
    fVar2 = __aeabi_fmul(fVar2,fVar2);
    fVar1 = __aeabi_fadd(fVar1,fVar2);
    arm_sqrt_f32(fVar1,local_10);
    local_10 = local_10 + 4;
  }
  return;
}


// ===== arm_sqrt_f32 @ 0800d656 =====

/* WARNING: Unknown calling convention */

int arm_sqrt_f32(float p1,undefined *p2)

{
  int iVar1;
  float fVar2;
  char local_c;
  
  iVar1 = __aeabi_fcmplt(p1,0.0);
  if (iVar1 == 0) {
    fVar2 = sqrtf(p1);
    *(float *)p2 = fVar2;
    local_c = '\0';
  }
  else {
    *(undefined4 *)p2 = 0;
    local_c = -1;
  }
  return (int)local_c;
}


