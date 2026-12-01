// C library <math.h> and its internal helpers, including __set_errno (ARM Compiler library).
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== __ARM_scalbnf @ 08003376 =====

/* Name: high confidence. Adds n to float exponent (ldexpf); used by logf subnormal path and NaN
   return */

uint __ARM_scalbnf(uint param_1,int param_2)

{
  if ((param_1 & 0x7fffffff) != 0) {
    if ((int)-((param_1 & 0x7fffffff) >> 0x17) < param_2) {
      return param_2 * 0x800000 + param_1;
    }
    param_1 = 0;
  }
  return param_1;
}


// ===== _fsqrt @ 0800338e =====

/* Name: high confidence. Bitwise float square root (24 iterations); only caller is sqrtf wrapper */

undefined4 _fsqrt(uint param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  
  if ((int)param_1 < 1) {
    return 0;
  }
  uVar2 = (param_1 & 0x7fffffff) >> 0x17;
  uVar1 = (param_1 & 0x7fffff) + 0x800000;
  if ((uVar2 & 1) == 0) {
    uVar1 = uVar1 * 2;
    uVar2 = uVar2 - 1;
  }
  iVar5 = 0;
  uVar3 = 0;
  do {
    iVar6 = (0x800000U >> (uVar3 & 0xff)) + iVar5;
    uVar7 = iVar5 + iVar6;
    if (uVar7 <= uVar1) {
      uVar1 = uVar1 - uVar7;
      iVar5 = iVar6;
    }
    uVar1 = uVar1 << 1;
    uVar3 = uVar3 + 1;
  } while ((int)uVar3 < 0x18);
  if ((uint)(iVar5 << 1) < uVar1) {
    uVar4 = 0xffffffff;
  }
  else {
    uVar4 = 0;
  }
  uVar4 = _float_round((((int)uVar2 >> 1) + 0x3f) * 0x800000 + iVar5,uVar4);
  return uVar4;
}


// ===== __mathlib_flt_divzero @ 0800e22e =====

/* Name: high confidence. Returns 1.0f/0.0f; log10f(0) path after errno=ERANGE(2) */

void __mathlib_flt_divzero(void)

{
  __aeabi_fdiv(1.0,0.0);
  return;
}


// ===== __mathlib_flt_infnan @ 0800e23c =====

/* Name: high confidence. Returns x scaled by 2 (x+x) for NaN input; log10f NaN path */

void __mathlib_flt_infnan(undefined4 param_1)

{
  __ARM_scalbnf(param_1,1);
  return;
}


// ===== __mathlib_flt_invalid @ 0800e246 =====

/* Name: high confidence. Returns 0.0f/0.0f (NaN); log10f(negative) path after errno=EDOM(1) */

void __mathlib_flt_invalid(void)

{
  __aeabi_fdiv(0.0,0.0);
  return;
}


// ===== __set_errno @ 0800e270 =====

/* Name: high confidence. Stores to DAT_200000c8 (errno); called with 1/2 from log10f and sqrtf */

void __set_errno(undefined4 param_1)

{
  DAT_200000c8 = param_1;
  return;
}


// ===== log10f @ 0800eb28 =====

/* WARNING: Unknown calling convention */

float log10f(float p1)

{
  float fVar1;
  float fVar2;
  int iVar3;
  float fVar4;
  uint uVar5;
  int iVar6;
  float fVar7;
  
  iVar6 = 0;
  if ((int)p1 - 0x800000U < 0x7f000000) {
LAB_0800eb3a:
    uVar5 = (int)p1 * 0x200 + 0x10000000U >> 0x1d;
    iVar3 = ((int)p1 + 0x80000 >> 0x17) + -0x7f;
    iVar6 = iVar6 + iVar3;
    fVar4 = (float)(uVar5 * 0x100000 + 0x3f800000);
    fVar7 = (float)((int)p1 + iVar3 * -0x800000);
    if (iVar6 == 0 && uVar5 == 0) {
      fVar4 = __aeabi_fsub(fVar7,1.0);
      fVar7 = __aeabi_fmul(fVar4,0.0826713);
      fVar7 = __aeabi_fadd(fVar7,-0.108630076);
      fVar7 = __aeabi_fmul(fVar7,fVar4);
      fVar7 = __aeabi_fadd(fVar7,0.14476843);
      fVar7 = __aeabi_fmul(fVar7,fVar4);
      fVar7 = __aeabi_fadd(fVar7,-0.21714723);
      fVar1 = __aeabi_fmul(fVar4,fVar4);
      fVar7 = __aeabi_fmul(fVar1,fVar7);
      fVar1 = __aeabi_fmul(fVar4,0.012419482);
      fVar7 = __aeabi_fadd(fVar1,fVar7);
      fVar4 = __aeabi_fmul(fVar4,0.421875);
      fVar4 = __aeabi_fadd(fVar4,fVar7);
      return fVar4;
    }
    fVar1 = __aeabi_fadd(fVar7,fVar4);
    fVar4 = __aeabi_fsub(fVar7,fVar4);
    fVar4 = __aeabi_fdiv(fVar4,fVar1);
    fVar7 = __aeabi_fmul(fVar4,fVar4);
    fVar1 = __aeabi_fmul(fVar7,0.17383906);
    fVar1 = __aeabi_fadd(fVar1,0.28952965);
    fVar7 = __aeabi_fmul(fVar4,fVar7);
    fVar7 = __aeabi_fmul(fVar7,fVar1);
    fVar1 = __aeabi_i2f(iVar6);
    fVar2 = __aeabi_fmul(fVar1,4.605039e-06);
    fVar2 = __aeabi_fadd(fVar2,*(float *)(&DAT_0800ed18 + uVar5 * 4));
    fVar7 = __aeabi_fadd(fVar2,fVar7);
    fVar4 = __aeabi_fmul(fVar4,0.868589);
    fVar4 = __aeabi_fadd(fVar4,fVar7);
    fVar7 = __aeabi_fmul(fVar1,0.3010254);
    fVar7 = __aeabi_fadd(fVar7,*(float *)(&DAT_0800ecf8 + uVar5 * 4));
    fVar4 = __aeabi_fadd(fVar7,fVar4);
    return fVar4;
  }
  if ((uint)((int)p1 * 2) < 0xff000001) {
    if (p1 != INFINITY) {
      if (0x80000000 < (uint)p1) {
        __set_errno(1);
        fVar4 = (float)__mathlib_flt_invalid();
        return fVar4;
      }
      if (ABS(p1) == 0.0) {
        __set_errno(2);
        fVar4 = (float)__mathlib_flt_divzero();
        return -fVar4;
      }
      iVar6 = -0x17;
      p1 = (float)__ARM_scalbnf(p1,0x17);
      goto LAB_0800eb3a;
    }
  }
  else {
    p1 = (float)__mathlib_flt_infnan();
  }
  return p1;
}


// ===== sqrtf @ 0800eccc =====

/* WARNING: Unknown calling convention */

float sqrtf(float p1)

{
  float fVar1;
  
  fVar1 = (float)_fsqrt();
  if ((0x7f800000 - (int)ABS(fVar1) < 0) && (-1 < 0x7f800000 - (int)ABS(p1))) {
    __set_errno(1);
  }
  return fVar1;
}


