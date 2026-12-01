// ARM run-time ABI helpers (soft-float, integer division, 64-bit shifts) from the ARM Compiler library.
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== __aeabi_uidiv @ 08002cf0 =====

/* WARNING: Unknown calling convention */

uint __aeabi_uidiv(uint p1,uint p2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = 0;
  uVar2 = 0x20;
  while (uVar3 = uVar2 - 1, 0 < (int)uVar2) {
    uVar2 = uVar3;
    if (p2 <= p1 >> (uVar3 & 0xff)) {
      p1 = p1 - (p2 << (uVar3 & 0xff));
      uVar1 = uVar1 + (1 << (uVar3 & 0xff));
    }
  }
  return uVar1;
}


// ===== __aeabi_idiv @ 08002d1c =====

/* WARNING: Unknown calling convention */

int __aeabi_idiv(int p1,int p2)

{
  uint uVar1;
  bool bVar2;
  bool bVar3;
  
  bVar2 = p1 < 0;
  if (bVar2) {
    p1 = -p1;
  }
  bVar3 = p2 < 0;
  if (bVar3) {
    p2 = -p2;
  }
  uVar1 = __aeabi_uidiv(p1,p2);
  if (bVar2 != bVar3) {
    uVar1 = -uVar1;
  }
  return uVar1;
}


// ===== __aeabi_fadd @ 08002db0 =====

/* WARNING: Unknown calling convention */

float __aeabi_fadd(float p1,float p2)

{
  uint uVar1;
  float fVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  
  uVar4 = (uint)p1 ^ (uint)p2;
  fVar2 = p1;
  if ((uint)ABS(p1) < (uint)ABS(p2)) {
    fVar2 = p2;
    p2 = p1;
  }
  if (ABS(p2) == 0.0) {
    return fVar2;
  }
  uVar6 = (uint)fVar2 >> 0x17;
  uVar7 = (uVar6 & 0xff) - ((uint)ABS(p2) >> 0x17);
  if ((int)uVar7 < 0x20) {
    iVar5 = ((uint)p2 & 0x7fffff) + 0x800000;
    if ((int)uVar4 < 0) {
      iVar5 = -iVar5;
    }
    uVar3 = iVar5 << (0x20 - uVar7 & 0xff);
    uVar1 = (iVar5 >> (uVar7 & 0xff)) + (int)fVar2;
    if (uVar1 >> 0x17 != uVar6) {
      if ((int)uVar4 < 0) {
        if ((int)uVar7 < 2) {
          fVar2 = (float)_float_epilogue(uVar1 + uVar6 * -0x800000 + 0x800000,uVar3,
                                         (uint)fVar2 & 0x80000000,uVar6 & 0xff);
          return fVar2;
        }
        uVar1 = uVar1 * 2 + uVar6 * -0x800000 | uVar3 >> 0x1f;
        uVar3 = uVar3 << 1;
      }
      else {
        uVar3 = uVar3 >> 1 | uVar1 * -0x80000000;
        uVar1 = (uVar1 + uVar6 * -0x800000 + 0x800000 >> 1) + uVar6 * 0x800000;
      }
    }
  }
  else {
    uVar3 = ((int)uVar4 >> 0x1f) * 2 + 1;
    uVar1 = (int)fVar2 + ((int)uVar4 >> 0x1f);
  }
  fVar2 = (float)_float_round(uVar1,uVar3);
  return fVar2;
}


// ===== __aeabi_fsub @ 08002e52 =====

/* WARNING: Unknown calling convention */

float __aeabi_fsub(float p1,float p2)

{
  float fVar1;
  
  fVar1 = __aeabi_fadd(p1,-p2);
  return fVar1;
}


// ===== __aeabi_fmul @ 08002e62 =====

/* WARNING: Unknown calling convention */

float __aeabi_fmul(float p1,float p2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  
  if ((ABS(p1) == 0.0) || (ABS(p2) == 0.0)) {
    return 0.0;
  }
  iVar3 = ((uint)ABS(p1) >> 0x17) + ((uint)ABS(p2) >> 0x17);
  uVar1 = (uint)p1 & 0x7fffff;
  uVar5 = (uint)p2 & 0x7fffff;
  uVar2 = uVar5 * uVar1 + (uVar1 + uVar5) * 0x800000 >> 0x10;
  uVar6 = ((~uVar2 + (uVar5 >> 8) * (uVar1 >> 8) + (uVar1 + uVar5) * 0x80 >> 0x10) + 0x4001) *
          0x10000;
  iVar4 = iVar3 + -0x7f;
  if ((uVar5 * uVar1 & 0xffff) != 0) {
    uVar6 = uVar6 + 1;
  }
  uVar2 = uVar2 | uVar6;
  if (-1 < (int)uVar2) {
    uVar2 = uVar2 << 1;
    iVar4 = iVar3 + -0x80;
  }
  uVar1 = iVar4 * 0x1000000 + (uVar2 >> 7) + 1;
  uVar5 = uVar1 >> 1;
  if ((uVar2 & 0xff) == 0x80) {
    uVar5 = (uVar1 >> 2) << 1;
  }
  if (iVar4 < 0) {
    uVar5 = 0;
  }
  return (float)(uVar5 | ((uint)p1 ^ (uint)p2) & 0x80000000);
}


// ===== __aeabi_fdiv @ 08002edc =====

/* WARNING: Unknown calling convention */

float __aeabi_fdiv(float p1,float p2)

{
  uint uVar1;
  float fVar2;
  uint uVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  
  if ((ABS(p1) != 0.0) && (ABS(p2) != 0.0)) {
    uVar1 = 0x800000;
    iVar7 = ((uint)ABS(p1) >> 0x17) - ((uint)ABS(p2) >> 0x17);
    uVar3 = ((uint)p1 & 0x7fffff) + 0x800000;
    uVar5 = ((uint)p2 & 0x7fffff) + 0x800000;
    iVar8 = iVar7 + 0x7d;
    if (uVar3 < uVar5) {
      uVar3 = uVar3 * 2;
    }
    else {
      iVar8 = iVar7 + 0x7e;
    }
    if (-1 < iVar8) {
      uVar6 = 0;
      do {
        if (uVar5 <= uVar3) {
          uVar3 = uVar3 - uVar5;
          uVar6 = uVar6 | uVar1;
        }
        uVar1 = uVar1 >> 1;
        uVar3 = uVar3 * 2;
      } while (uVar1 != 0);
      uVar4 = 0;
      if (uVar3 != 0) {
        if (uVar3 == uVar5) {
          uVar4 = 0x80000000;
        }
        else if (uVar3 < uVar5) {
          uVar4 = 1;
        }
        else {
          uVar4 = 0xfffffffe;
        }
      }
      fVar2 = (float)_float_round(iVar8 * 0x800000 + uVar6 + (((uint)p1 ^ (uint)p2) & 0x80000000),
                                  uVar4);
      return fVar2;
    }
  }
  return 0.0;
}


// ===== __aeabi_dadd @ 08002f58 =====

/* WARNING: Unknown calling convention */

double __aeabi_dadd(double p1,double p2)

{
  longlong lVar1;
  double dVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  bool bVar10;
  ulonglong uVar11;
  uint local_24;
  int local_20;
  uint local_1c;
  
  uVar6 = (uint)((ulonglong)p2 >> 0x20);
  uVar4 = (uint)((ulonglong)p1 >> 0x20);
  iVar3 = (int)(uVar4 ^ uVar6) >> 0x1f;
  local_20 = -iVar3;
  uVar4 = uVar4 & 0x7fffffff;
  uVar6 = uVar6 & 0x7fffffff;
  dVar2 = p2;
  if (uVar4 <= uVar6 && (uint)(SUB84(p2,0) <= SUB84(p1,0)) <= uVar4 - uVar6) {
    dVar2 = p1;
    p1 = p2;
  }
  uVar4 = (uint)((ulonglong)dVar2 >> 0x20);
  iVar9 = SUB84(dVar2,0);
  if (((ulonglong)dVar2 & 0x7fffffff00000000) != 0 || iVar9 != 0) {
    local_24 = (uint)((ulonglong)p1 >> 0x34);
    local_1c = local_24 & 0x7ff;
    iVar5 = local_1c - ((uVar4 & 0x7fffffff) >> 0x14);
    if (iVar5 < 0x40) {
      uVar4 = uVar4 & 0xfffff | 0x100000;
      if (local_20 != 0) {
        bVar10 = iVar9 != 0;
        iVar9 = -iVar9;
        uVar4 = -(uint)bVar10 - uVar4;
      }
      uVar11 = __aeabi_llsl(iVar9,uVar4,0x40 - iVar5);
      uVar7 = (uint)(uVar11 >> 0x20);
      uVar6 = (uint)uVar11;
      lVar1 = __aeabi_lasr(iVar9,uVar4,iVar5,&local_24);
      lVar1 = (longlong)p1 + lVar1;
      uVar4 = (uint)lVar1;
      uVar8 = (uint)((ulonglong)lVar1 >> 0x20);
      if (uVar8 >> 0x14 != local_24 || (int)local_24 < 0) {
        if (local_20 == 0) {
          uVar11 = CONCAT44((uint)((uVar11 >> 1) >> 0x20) | uVar4 * -0x80000000,(int)(uVar11 >> 1));
          lVar1 = CONCAT44((uVar8 + local_24 * -0x100000 + 0x100000 >> 1) + local_24 * 0x100000,
                           uVar4 >> 1 | uVar8 * -0x80000000);
        }
        else {
          if (iVar5 < 2) {
            dVar2 = (double)_double_epilogue(uVar4,uVar8 + local_24 * -0x100000 + 0x100000,uVar6,
                                             uVar7,0,((local_24 & 0xfff) >> 0xb) << 0x1f,local_1c);
            return dVar2;
          }
          lVar1 = CONCAT44(local_24 * -0x100000 + uVar8 * 2 + (uint)CARRY4(uVar4,uVar4),
                           uVar4 * 2 | uVar7 >> 0x1f);
          uVar11 = CONCAT44(uVar7 * 2 + (uint)CARRY4(uVar6,uVar6),uVar6 * 2);
        }
      }
    }
    else {
      uVar11 = CONCAT44(-(uint)(1 < (uint)(iVar3 * -2)),iVar3 * 2 + 1);
      lVar1 = (longlong)p1 - (longlong)local_20;
    }
    p1 = (double)_double_round((int)lVar1,(int)((ulonglong)lVar1 >> 0x20),(int)uVar11,
                               (int)(uVar11 >> 0x20));
  }
  return p1;
}


// ===== __aeabi_fcmple @ 080030bc =====

/* Name: high confidence. Sign-flip unsigned float compare, returns 1 if a<=b; pairs with named
   __aeabi_fcmplt at 0x080030D8 */

undefined4 __aeabi_fcmple(uint param_1,uint param_2)

{
  if (-1 < (int)param_1) {
    param_1 = 0x80000000 - param_1;
  }
  if (-1 < (int)param_2) {
    param_2 = 0x80000000 - param_2;
  }
  if (param_1 < param_2) {
    return 0;
  }
  return 1;
}


// ===== __aeabi_fcmplt @ 080030d8 =====

/* WARNING: Unknown calling convention */

int __aeabi_fcmplt(float p1,float p2)

{
  if (-1 < (int)p1) {
    p1 = (float)(-0x80000000 - (int)p1);
  }
  if (-1 < (int)p2) {
    p2 = (float)(-0x80000000 - (int)p2);
  }
  if ((uint)p2 < (uint)p1) {
    return 1;
  }
  return 0;
}


// ===== __aeabi_fcmpgt @ 080030f4 =====

/* Name: high confidence. Same compare idiom, returns 1 if a>b; used as energy > 1.0f in
   auto-threshold */

undefined4 __aeabi_fcmpgt(uint param_1,uint param_2)

{
  if (-1 < (int)param_1) {
    param_1 = 0x80000000 - param_1;
  }
  if (-1 < (int)param_2) {
    param_2 = 0x80000000 - param_2;
  }
  if (param_1 < param_2) {
    return 1;
  }
  return 0;
}


// ===== __aeabi_i2f @ 08003110 =====

/* WARNING: Unknown calling convention */

float __aeabi_i2f(int p1)

{
  float fVar1;
  uint uVar2;
  
  uVar2 = p1 >> 0x1f;
  fVar1 = (float)_float_epilogue((p1 ^ uVar2) - uVar2,0,uVar2 * -0x80000000,0x96);
  return fVar1;
}


// ===== __aeabi_ui2f @ 08003126 =====

/* Name: high confidence. Calls float normalize/round with sign 0, exponent 0x96; unsigned twin of
   __aeabi_i2f */

void __aeabi_ui2f(undefined4 param_1)

{
  _float_epilogue(param_1,0,0,0x96);
  return;
}


// ===== __aeabi_f2iz @ 08003134 =====

/* WARNING: Unknown calling convention */

int __aeabi_f2iz(float p1)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = (uint)ABS(p1) >> 0x17;
  uVar1 = ((uint)p1 & 0x7fffff) + 0x800000;
  if (uVar2 < 0x7f) {
    uVar1 = 0;
  }
  else {
    if (uVar2 < 0x97) {
      uVar1 = uVar1 >> (0x96 - uVar2 & 0xff);
    }
    else {
      uVar1 = uVar1 << (uVar2 - 0x96 & 0xff);
    }
    if (((uint)p1 & 0x80000000) != 0) {
      return -uVar1;
    }
  }
  return uVar1;
}


// ===== __aeabi_f2uiz @ 08003166 =====

/* WARNING: Unknown calling convention */

uint __aeabi_f2uiz(float p1)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = (uint)ABS(p1) >> 0x17;
  uVar1 = ((uint)p1 & 0x7fffff) + 0x800000;
  if (uVar2 < 0x7f) {
    return 0;
  }
  if (uVar2 < 0x97) {
    return uVar1 >> (0x96 - uVar2 & 0xff);
  }
  return uVar1 << (uVar2 - 0x96 & 0xff);
}


// ===== __aeabi_d2uiz @ 08003190 =====

/* Name: high confidence. Double->uint truncation via exponent 0x3FF..0x433 shift, no sign handling
    */

int __aeabi_d2uiz(int param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = (param_2 & 0x7fffffff) >> 0x14;
  if (uVar2 < 0x3ff) {
    return 0;
  }
  if (uVar2 < 0x434) {
    iVar1 = __aeabi_llsr(param_1,param_2 & 0xfffff | 0x100000,0x433 - uVar2);
    return iVar1;
  }
  return param_1 << (uVar2 - 0x433 & 0xff);
}


// ===== __aeabi_f2d @ 080031cc =====

/* WARNING: Unknown calling convention */

double __aeabi_f2d(float p1)

{
  if (ABS(p1) == 0.0) {
    return 0.0;
  }
  return (double)CONCAT44((((uint)ABS(p1) >> 0x17) + 0x380) * 0x100000 | (uint)p1 & 0x80000000 |
                          ((uint)p1 & 0x7fffff) >> 3,(int)p1 << 0x1d);
}


// ===== __aeabi_d2f @ 080031f4 =====

/* WARNING: Unknown calling convention */

float __aeabi_d2f(double p1)

{
  uint uVar1;
  float fVar2;
  uint uVar3;
  int iVar4;
  
  uVar3 = (uint)((ulonglong)p1 >> 0x20);
  uVar1 = SUB84(p1,0);
  if (uVar1 != 0 || ((ulonglong)p1 & 0x7fffffff00000000) != 0) {
    iVar4 = ((uVar3 & 0x7fffffff) >> 0x14) - 0x380;
    if (0 < iVar4) {
      fVar2 = (float)_float_round((uVar1 >> 0x1d | (uVar3 & 0xfffff) << 3) + (uVar3 & 0x80000000) +
                                  iVar4 * 0x800000,uVar1 << 3);
      return fVar2;
    }
  }
  return 0.0;
}


// ===== __aeabi_uldivmod @ 0800322c =====

longlong __aeabi_uldivmod(uint param_1,int param_2,uint param_3,uint param_4)

{
  longlong lVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  bool bVar5;
  undefined8 uVar6;
  longlong lVar7;
  int local_2c;
  
  lVar1 = 0;
  iVar3 = 0x40;
  local_2c = param_2;
  while (iVar4 = iVar3 + -1, 0 < iVar3) {
    uVar6 = __aeabi_llsr(param_1,local_2c,iVar4);
    uVar2 = (uint)((ulonglong)uVar6 >> 0x20);
    iVar3 = iVar4;
    if (param_4 < uVar2 || uVar2 - param_4 < (uint)(param_3 <= (uint)uVar6)) {
      uVar6 = __aeabi_llsl(param_3,param_4,iVar4);
      bVar5 = param_1 < (uint)uVar6;
      param_1 = param_1 - (uint)uVar6;
      local_2c = (local_2c - (int)((ulonglong)uVar6 >> 0x20)) - (uint)bVar5;
      lVar7 = __aeabi_llsl(1,0,iVar4);
      lVar1 = lVar7 + lVar1;
    }
  }
  return lVar1;
}


// ===== __aeabi_llsl @ 0800328c =====

longlong __aeabi_llsl(uint param_1,int param_2,uint param_3)

{
  if ((int)param_3 < 0x20) {
    return CONCAT44(param_2 << (param_3 & 0xff) | param_1 >> (0x20 - param_3 & 0xff),
                    param_1 << (param_3 & 0xff));
  }
  return (ulonglong)(param_1 << (param_3 - 0x20 & 0xff)) << 0x20;
}


// ===== __aeabi_llsr @ 080032ac =====

ulonglong __aeabi_llsr(uint param_1,uint param_2,uint param_3)

{
  if ((int)param_3 < 0x20) {
    return CONCAT44(param_2 >> (param_3 & 0xff),
                    param_1 >> (param_3 & 0xff) | param_2 << (0x20 - param_3 & 0xff));
  }
  return (ulonglong)(param_2 >> (param_3 - 0x20 & 0xff));
}


// ===== __aeabi_lasr @ 080032ce =====

undefined8 __aeabi_lasr(uint param_1,uint param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  
  if ((int)param_3 < 0x20) {
    iVar2 = (int)param_2 >> (param_3 & 0xff);
    uVar1 = param_1 >> (param_3 & 0xff) | param_2 << (0x20 - param_3 & 0xff);
  }
  else {
    uVar1 = (int)param_2 >> (param_3 - 0x20 & 0xff);
    iVar2 = (int)(param_2 | uVar1) >> 0x1f;
  }
  return CONCAT44(iVar2,uVar1);
}


// ===== _float_round @ 080032f4 =====

/* Name: high confidence. Round-to-nearest-even on float result; called by fadd/fdiv/d2f/fsqrt
   epilogues */

uint _float_round(uint param_1,uint param_2)

{
  if (((int)param_2 < 0) && (param_1 = param_1 + 1, (param_2 & 0x7fffffff) == 0)) {
    param_1 = param_1 & 0xfffffffe;
  }
  return param_1;
}


// ===== _float_epilogue @ 08003304 =====

/* Name: high confidence. Normalize mantissa (CLZ steps), build exponent and round; used by
   i2f/ui2f/fadd */

uint _float_epilogue(uint param_1,uint param_2,int param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 0;
  if (param_1 >> 0x10 == 0) {
    iVar2 = 0x10;
    param_1 = param_1 << 0x10;
    if (param_1 == 0) {
      if (param_2 == 0) {
        return 0;
      }
      iVar2 = 0x11;
    }
  }
  if (param_1 >> 0x18 == 0) {
    param_1 = param_1 << 8;
    iVar2 = iVar2 + 8;
  }
  if (param_1 >> 0x1c == 0) {
    param_1 = param_1 << 4;
    iVar2 = iVar2 + 4;
  }
  if (param_1 >> 0x1e == 0) {
    param_1 = param_1 << 2;
    iVar2 = iVar2 + 2;
  }
  if (-1 < (int)param_1) {
    param_1 = param_1 << 1;
    iVar2 = iVar2 + 1;
  }
  if (param_2 != 0) {
    param_1 = param_1 | (uint)(param_2 << iVar2 != 0) | param_2 >> (0x20U - iVar2 & 0xff);
  }
  iVar2 = (param_4 - iVar2) + 7;
  if (iVar2 < 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = iVar2 * 0x800000 + (param_1 >> 8) + param_3;
    if (((int)(param_1 * 0x1000000) < 0) && (uVar1 = uVar1 + 1, (param_1 & 0x7f) == 0)) {
      return uVar1 & 0xfffffffe;
    }
  }
  return uVar1;
}


// ===== _double_round @ 080033e6 =====

/* Name: high confidence. Round-to-nearest-even on 64-bit double result; called by
   dadd/ddiv/epilogue */

undefined8 _double_round(uint param_1,int param_2,uint param_3,int param_4)

{
  bool bVar1;
  
  if (param_4 < 0) {
    bVar1 = 0xfffffffe < param_1;
    param_1 = param_1 + 1;
    param_2 = param_2 + (uint)bVar1;
    if ((param_3 & 0x7fffffff) == 0 && param_4 * 2 + (uint)CARRY4(param_3,param_3) == 0) {
      param_1 = param_1 & 0xfffffffe;
    }
  }
  return CONCAT44(param_2,param_1);
}


// ===== _double_epilogue @ 08003400 =====

/* Name: high confidence. Normalize 64-bit mantissa (CLZ 0x0800E200), set exponent, round; used by
   dadd/dmul */

uint _double_epilogue(undefined4 param_1,int param_2,int param_3,int param_4,uint param_5,
                     int param_6,int param_7)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  ulonglong uVar4;
  undefined8 uVar5;
  longlong lVar6;
  
  if (param_2 == 0) {
    iVar1 = __ARM_clz();
    iVar1 = iVar1 + 0x20;
  }
  else {
    iVar1 = __ARM_clz(param_2);
  }
  uVar4 = __aeabi_llsl(param_1,param_2,iVar1);
  uVar2 = (uint)(uVar4 >> 0x20);
  uVar3 = (uint)uVar4;
  if (!((uVar3 == 0 && param_3 == 0) && (uVar2 == 0 && param_4 == 0))) {
    if (param_3 != 0 || param_4 != 0) {
      uVar5 = __aeabi_llsr(param_3,param_4,0x40 - iVar1);
      lVar6 = __aeabi_llsl(param_3,param_4,iVar1);
      uVar4 = CONCAT44(uVar2 | (uint)((ulonglong)uVar5 >> 0x20),
                       uVar3 | (uint)uVar5 | (uint)(lVar6 != 0));
    }
    uVar3 = (uint)(uVar4 >> 0xb);
    iVar1 = (param_7 - iVar1) + 10;
    if (iVar1 < 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = _double_round(uVar3 + param_5,
                            iVar1 * 0x100000 + (int)((uVar4 >> 0xb) >> 0x20) + param_6 +
                            (uint)CARRY4(uVar3,param_5),0,(int)uVar4 << 0x15);
    }
  }
  return uVar3;
}


// ===== __aeabi_dmul @ 080034a4 =====

/* Name: high confidence. 16-bit limb schoolbook multiply of mantissas, exponent sum -0x3F3; used by
   printf fp */

void __aeabi_dmul(int param_1,uint param_2,int param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  bool bVar8;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  int local_28;
  uint local_24;
  int local_20;
  uint local_1c;
  
  local_20 = param_3;
  local_28 = param_1;
  if ((param_1 == 0 && (param_2 & 0x7fffffff) == 0) || (param_3 == 0 && (param_4 & 0x7fffffff) == 0)
     ) {
    return;
  }
  local_24 = param_2 & 0xfffff | 0x100000;
  local_1c = param_4 & 0xfffff | 0x100000;
  uVar3 = 0;
  uVar6 = 0;
  iVar1 = 0;
  do {
    iVar4 = iVar1;
    while( true ) {
      iVar5 = iVar4;
      for (iVar2 = iVar1 - iVar4; iVar2 <= iVar4; iVar2 = iVar2 + 1) {
        uVar7 = (uint)*(ushort *)((int)&local_20 + iVar2 * 2) *
                (uint)*(ushort *)((int)&local_28 + iVar5 * 2);
        bVar8 = CARRY4(uVar7,uVar3);
        uVar3 = uVar7 + uVar3;
        uVar6 = uVar6 + bVar8;
        iVar5 = iVar5 + -1;
      }
      *(short *)((int)&local_38 + iVar1 * 2) = (short)uVar3;
      uVar3 = uVar3 >> 0x10 | uVar6 << 0x10;
      uVar6 = uVar6 >> 0x10;
      iVar1 = iVar1 + 1;
      if (7 < iVar1) {
        _double_epilogue(local_30,local_2c,local_38,local_34,0,(param_2 ^ param_4) & 0x80000000,
                         ((param_2 & 0x7fffffff) >> 0x14) + ((param_4 & 0x7fffffff) >> 0x14) +
                         -0x3f3);
        return;
      }
      if (iVar1 < 3) break;
      iVar4 = 3;
    }
  } while( true );
}


// ===== __aeabi_ddiv @ 08003574 =====

/* Name: high confidence. Restoring division of 53-bit mantissas, exponent diff +0x3FD; used by
   printf fp */

void __aeabi_ddiv(uint param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  bool bVar9;
  int local_28;
  
  if ((param_1 != 0 || (param_2 & 0x7fffffff) != 0) && (param_3 != 0 || (param_4 & 0x7fffffff) != 0)
     ) {
    iVar1 = ((param_2 & 0x7fffffff) >> 0x14) - ((param_4 & 0x7fffffff) >> 0x14);
    local_28 = iVar1 + 0x3fd;
    uVar4 = param_2 & 0xfffff | 0x100000;
    uVar6 = param_4 & 0xfffff | 0x100000;
    if (uVar6 < uVar4 || uVar4 - uVar6 < (uint)(param_3 <= param_1)) {
      local_28 = iVar1 + 0x3fe;
    }
    else {
      bVar9 = CARRY4(param_1,param_1);
      param_1 = param_1 * 2;
      uVar4 = uVar4 * 2 + (uint)bVar9;
    }
    if (-1 < local_28) {
      uVar3 = 0x100000;
      uVar7 = 0;
      uVar8 = 0;
      for (uVar2 = 0; uVar2 != 0 || uVar3 != 0; uVar2 = uVar2 >> 1 | uVar5) {
        if (uVar6 < uVar4 || uVar4 - uVar6 < (uint)(param_3 <= param_1)) {
          bVar9 = param_1 < param_3;
          param_1 = param_1 - param_3;
          uVar4 = (uVar4 - uVar6) - (uint)bVar9;
          uVar7 = uVar7 | uVar2;
          uVar8 = uVar8 | uVar3;
        }
        uVar5 = uVar3 << 0x1f;
        uVar3 = uVar3 >> 1;
        bVar9 = CARRY4(param_1,param_1);
        param_1 = param_1 * 2;
        uVar4 = uVar4 * 2 + (uint)bVar9;
      }
      if (param_1 != 0 || uVar4 != 0) {
        if (param_3 == param_1 && uVar4 == uVar6) {
          param_1 = 0;
          uVar4 = 0x80000000;
        }
        else if (uVar6 < uVar4 || uVar4 - uVar6 < (uint)(param_3 <= param_1)) {
          param_1 = 0xfffffffe;
          uVar4 = 0xffffffff;
        }
        else {
          param_1 = 1;
          uVar4 = 0;
        }
      }
      _double_round(uVar7,local_28 * 0x100000 + uVar8 + ((param_2 ^ param_4) & 0x80000000),param_1,
                    uVar4);
    }
  }
  return;
}


// ===== __aeabi_d2ulz @ 08003664 =====

/* Name: high confidence. Double->uint64 via llsr/llsl on exponent; used after +0.5 in printf digit
   code */

void __aeabi_d2ulz(undefined4 param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = param_2 & 0xfffff | 0x100000;
  uVar2 = (param_2 & 0x7fffffff) >> 0x14;
  if (uVar2 < 0x3ff) {
    return;
  }
  if (uVar2 < 0x434) {
    __aeabi_llsr(param_1,uVar1,0x433 - uVar2);
    return;
  }
  __aeabi_llsl(param_1,uVar1,uVar2 - 0x433);
  return;
}


// ===== __aeabi_cdcmple @ 080036a4 =====

/* Name: medium confidence. Flag-returning double compare (sign-flip, cmp hi then lo, no result reg)
    */

int __aeabi_cdcmple(int param_1,int param_2)

{
  if (-1 < param_2) {
    param_1 = -param_1;
  }
  return param_1;
}


// ===== __ARM_clz @ 0800e200 =====

/* Name: high confidence. Binary-search count leading zeros of u32; called by soft-float 08003400 */

int __ARM_clz(uint param_1)

{
  int iVar1;
  
  iVar1 = 0x20;
  if (param_1 >> 0x10 != 0) {
    iVar1 = 0x10;
    param_1 = param_1 >> 0x10;
  }
  if (param_1 >> 8 != 0) {
    iVar1 = iVar1 + -8;
    param_1 = param_1 >> 8;
  }
  if (param_1 >> 4 != 0) {
    iVar1 = iVar1 + -4;
    param_1 = param_1 >> 4;
  }
  if (param_1 >> 2 != 0) {
    iVar1 = iVar1 + -2;
    param_1 = param_1 >> 2;
  }
  if (param_1 >> 1 == 0) {
    return iVar1 - param_1;
  }
  return iVar1 + -2;
}


