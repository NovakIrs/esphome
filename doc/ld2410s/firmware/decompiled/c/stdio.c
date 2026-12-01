// C library <stdio.h>: printf from ARM microlib (fputc is the firmware's own UART retarget).
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== printf @ 0800e1e0 =====

/* Name: high confidence. Varargs -> _printf_core(fmt, ap, stdout 0x200000c4, fputc); prints "Error
   State" etc. */

void printf(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uStack_c = param_2;
  uStack_8 = param_3;
  uStack_4 = param_4;
  _printf_core(param_1,&uStack_c,&DAT_200000c4,fputc + 1);
  return;
}


// ===== _fp_digits @ 0800e27c =====

/* Name: high confidence. ARM microlib: double to decimal digit string with exponent (x0.30103 via
   0x4d10), for %f/%e */

int * _fp_digits(int *param_1,int param_2,int param_3,uint param_4,uint param_5,int param_6)

{
  uint uVar1;
  int iVar2;
  char extraout_r2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  bool bVar7;
  undefined1 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  double dVar11;
  longlong lVar12;
  undefined4 local_40;
  undefined4 local_3c;
  
  uVar1 = 0;
  if (param_3 == 0 && param_4 == 0) {
    if (param_6 == 1) {
      uVar1 = ~param_5;
    }
    param_1[2] = 1;
    *param_1 = (int)&DAT_0800e3e4;
    param_1[3] = param_6;
    param_1[1] = uVar1;
  }
  else {
    iVar5 = (int)(((param_4 >> 0x14) - 0x3ff) * 0x4d10) >> 0x10;
    do {
      while( true ) {
        if (param_6 == 1) {
          uVar1 = -param_5;
        }
        else {
          uVar1 = (iVar5 - param_5) + 1;
        }
        uVar9 = 0x4014000000000000;
        uVar10 = 0x3ff0000000000000;
        if ((int)uVar1 < 0) {
          uVar4 = -uVar1;
        }
        else {
          uVar4 = uVar1;
        }
        iVar2 = uVar4 * 0x100000;
        while( true ) {
          uVar6 = (undefined4)((ulonglong)uVar9 >> 0x20);
          local_3c = (undefined4)((ulonglong)uVar10 >> 0x20);
          local_40 = (undefined4)uVar10;
          if (uVar4 == 0) break;
          if ((uVar4 & 1) != 0) {
            uVar10 = __aeabi_dmul(local_40,local_3c,(int)uVar9,uVar6);
          }
          uVar9 = __aeabi_dmul((int)uVar9,uVar6);
          uVar4 = (int)uVar4 >> 1;
        }
        uVar8 = 1;
        if ((int)uVar1 < 0) {
          uVar10 = __aeabi_dmul();
          dVar11 = (double)__aeabi_dmul((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),local_40,
                                        local_3c);
        }
        else {
          uVar10 = __aeabi_ddiv(param_3,param_4,0,iVar2 + 0x3ff00000);
          dVar11 = (double)__aeabi_ddiv((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),local_40,
                                        local_3c);
        }
        bVar7 = true;
        __aeabi_cdcmple();
        if ((bool)uVar8 && !bVar7) {
          dVar11 = __aeabi_dadd(dVar11,0.5);
          lVar12 = __aeabi_d2ulz(SUB84(dVar11,0),(int)((ulonglong)dVar11 >> 0x20));
        }
        else {
          lVar12 = -1;
        }
        iVar2 = 0x10;
        while( true ) {
          if ((lVar12 == 0) || (iVar2 < 0)) break;
          lVar12 = __aeabi_uldivmod((int)lVar12,(int)((ulonglong)lVar12 >> 0x20),10,0);
          *(char *)(param_2 + iVar2) = extraout_r2 + '0';
          iVar2 = iVar2 + -1;
        }
        iVar3 = 0x11 - (iVar2 + 1);
        if (param_6 != 1) break;
        if (lVar12 == 0) {
          iVar5 = (iVar3 - param_5) + -1;
          goto LAB_0800e3c8;
        }
        param_5 = 0x11;
        param_6 = 0;
      }
      bVar7 = true;
      if ((lVar12 == 0) && (iVar3 <= (int)param_5)) {
        if (iVar3 < (int)param_5) {
          bVar7 = false;
          iVar5 = iVar5 + -1;
        }
      }
      else {
        bVar7 = false;
        iVar5 = iVar5 + 1;
      }
    } while (!bVar7);
LAB_0800e3c8:
    param_1[2] = iVar3;
    param_1[3] = param_6;
    *param_1 = param_2 + iVar2 + 1;
    param_1[1] = iVar5;
    param_1 = param_1 + 2;
  }
  return param_1;
}


// ===== _printf_core @ 0800e3f0 =====

/* WARNING: Type propagation algorithm not settling */
/* Name: high confidence. Format parser: flags, width '*', precision, l/h/j/z/t, calls _fp_digits
   and padding */

int _printf_core(byte *param_1,uint *param_2,undefined4 param_3,code *param_4)

{
  byte bVar1;
  char cVar2;
  uint uVar3;
  undefined1 **ppuVar4;
  uint uVar5;
  undefined1 *puVar6;
  int iVar7;
  undefined1 uVar8;
  char extraout_r1;
  int *piVar9;
  int iVar10;
  uint *puVar11;
  undefined4 *puVar12;
  int extraout_r2;
  undefined4 uVar13;
  uint uVar14;
  uint uVar15;
  int iVar16;
  byte *pbVar17;
  undefined1 *puVar18;
  char *pcVar19;
  uint uVar20;
  bool bVar21;
  bool bVar22;
  bool bVar23;
  longlong lVar24;
  undefined1 **in_stack_ffffff80;
  undefined1 *in_stack_ffffff84;
  undefined1 *local_78;
  undefined4 local_74;
  uint local_70;
  undefined1 *local_6c;
  char local_63 [2];
  undefined4 local_61;
  undefined4 *******local_4c;
  char *local_48;
  char *local_40;
  uint local_3c;
  undefined1 **local_38;
  undefined1 *local_34;
  int local_30;
  uint local_2c;
  byte *pbStack_24;
  uint *local_20;
  undefined4 local_1c;
  code *local_18;
  
  local_18 = param_4;
  local_1c = param_3;
  pbStack_24 = param_1;
  iVar16 = 0;
  local_20 = param_2;
LAB_0800e82c:
  uVar5 = (uint)*param_1;
  if (uVar5 == 0) {
    return iVar16;
  }
  if (uVar5 == 0x25) {
    uVar15 = 0;
    puVar18 = (undefined1 *)0x0;
    local_70 = 0;
    pbVar17 = param_1;
    while( true ) {
      param_1 = pbVar17 + 1;
      uVar5 = 1 << (*param_1 - 0x20 & 0xff);
      if ((uVar5 & 0x12809) == 0) break;
      uVar15 = uVar15 | uVar5;
      pbVar17 = param_1;
    }
    if (*param_1 == 0x2a) {
      local_70 = *local_20;
      local_20 = local_20 + 1;
      if ((int)local_70 < 0) {
        uVar15 = uVar15 | 0x2000;
        local_70 = -local_70;
      }
      uVar15 = uVar15 | 2;
      param_1 = pbVar17 + 2;
    }
    else {
      for (; *param_1 - 0x30 < 10; param_1 = param_1 + 1) {
        local_70 = (uint)*param_1 + local_70 * 10 + -0x30;
        uVar15 = uVar15 | 2;
      }
    }
    if (*param_1 == 0x2e) {
      uVar15 = uVar15 | 4;
      if (param_1[1] == 0x2a) {
        param_1 = param_1 + 2;
        puVar18 = (undefined1 *)*local_20;
        local_20 = local_20 + 1;
      }
      else {
        while( true ) {
          param_1 = param_1 + 1;
          if (9 < *param_1 - 0x30) break;
          puVar18 = (undefined1 *)((uint)*param_1 + (int)puVar18 * 10 + -0x30);
        }
      }
    }
    bVar1 = *param_1;
    if (bVar1 == 0x6c) {
      uVar5 = 0x100000;
LAB_0800e4ba:
      uVar15 = uVar15 | uVar5;
      if (param_1[1] == bVar1) {
        uVar15 = uVar15 + 0x100000;
        param_1 = param_1 + 1;
      }
    }
    else if (bVar1 < 0x6d) {
      if (bVar1 != 0x4c) {
        if (bVar1 == 0x68) {
          uVar5 = 0x300000;
          goto LAB_0800e4ba;
        }
        if (bVar1 != 0x6a) goto LAB_0800e4cc;
        uVar15 = uVar15 | 0x200000;
      }
    }
    else if ((bVar1 != 0x74) && (bVar1 != 0x7a)) goto LAB_0800e4cc;
    param_1 = param_1 + 1;
LAB_0800e4cc:
    uVar5 = (uint)*param_1;
    local_3c = uVar5;
    bVar23 = SBORROW4(uVar5,0x66);
    bVar21 = (int)(uVar5 - 0x66) < 0;
    bVar22 = uVar5 == 0x66;
LAB_0800e4d2:
    while (!bVar22) {
      if (bVar21 == bVar23) {
        if (uVar5 == 0x70) {
          iVar7 = 0x10;
          uVar15 = uVar15 | 4;
          puVar18 = &NMI;
        }
        else if (uVar5 < 0x71) {
          if (uVar5 == 0x67) break;
          if (uVar5 == 0x69) goto LAB_0800e604;
          if (uVar5 == 0x6e) {
            uVar5 = (uVar15 & 0x7fffff) >> 0x14;
            if (uVar5 == 2) {
              piVar9 = (int *)*local_20;
              *piVar9 = iVar16;
              piVar9[1] = iVar16 >> 0x1f;
            }
            else if (uVar5 == 3) {
              *(short *)*local_20 = (short)iVar16;
            }
            else if (uVar5 == 4) {
              *(char *)*local_20 = (char)iVar16;
            }
            else {
              *(int *)*local_20 = iVar16;
            }
            local_20 = local_20 + 1;
            goto LAB_0800e82a;
          }
          if (uVar5 != 0x6f) goto LAB_0800e522;
          iVar7 = 8;
        }
        else {
          if (uVar5 == 0x73) {
            in_stack_ffffff80 = (undefined1 **)*local_20;
            iVar7 = -1;
            goto LAB_0800e584;
          }
          if (uVar5 != 0x75) {
            if (uVar5 == 0x78) goto LAB_0800e678;
            goto LAB_0800e522;
          }
          iVar7 = 10;
        }
LAB_0800e694:
        uVar14 = (uVar15 & 0x7fffff) >> 0x14;
        if (uVar14 == 2) {
          puVar11 = (uint *)((uint)((int)local_20 + 7) & 0xfffffff8);
          uVar3 = *puVar11;
          uVar20 = puVar11[1];
          local_20 = puVar11 + 2;
        }
        else {
          uVar3 = *local_20;
          local_20 = local_20 + 1;
          uVar20 = 0;
          if (uVar14 == 3) {
            uVar3 = uVar3 & 0xffff;
          }
          if (uVar14 == 4) {
            uVar3 = uVar3 & 0xff;
          }
        }
        local_78 = (undefined1 *)0x0;
        if ((int)(uVar15 << 0x1c) < 0) {
          if (uVar5 == 0x70) {
            local_74 = (undefined1 **)CONCAT31(local_74._1_3_,0x40);
            local_78 = (undefined1 *)0x1;
LAB_0800e6fc:
          }
          else if ((iVar7 == 0x10) && (uVar20 != 0 || uVar3 != 0)) {
            local_74._0_2_ = CONCAT11(*param_1,0x30);
            local_78 = (undefined1 *)0x2;
            goto LAB_0800e6fc;
          }
          if ((iVar7 == 8) && ((uVar20 != 0 || uVar3 != 0 || ((int)(uVar15 << 0x1d) < 0)))) {
            local_74 = (undefined1 **)CONCAT31(local_74._1_3_,0x30);
            puVar18 = puVar18 + -1;
            local_78 = (undefined1 *)0x1;
          }
        }
LAB_0800e720:
        lVar24 = CONCAT44(uVar20,uVar3);
        uVar13 = 0;
        if (uVar5 == 0x58) {
          local_48 = "0123456789ABCDEF";
        }
        else {
          local_48 = "0123456789abcdef";
        }
        local_4c = &local_4c;
        while( true ) {
          if (lVar24 == 0) break;
          lVar24 = __aeabi_uldivmod((int)lVar24,(int)((ulonglong)lVar24 >> 0x20),iVar7,uVar13);
          local_4c = (undefined4 *******)((int)local_4c + -1);
          *(char *)local_4c = local_48[extraout_r2];
        }
        puVar6 = (undefined1 *)((int)&local_4c - (int)local_4c);
        if ((int)(uVar15 << 0x1d) < 0) {
          uVar15 = uVar15 & 0xfffeffff;
        }
        else {
          puVar18 = (undefined1 *)0x1;
        }
        if ((int)puVar6 < (int)puVar18) {
          ppuVar4 = (undefined1 **)(puVar18 + -(int)puVar6);
        }
        else {
          ppuVar4 = (undefined1 **)0x0;
        }
        local_70 = local_70 - (int)((undefined1 *)((int)ppuVar4 + (int)puVar6) + (int)local_78);
        if (-1 < (int)(uVar15 << 0xf)) {
          iVar7 = _printf_pre_padding(local_70,uVar15,local_1c,local_18);
          iVar16 = iVar7 + iVar16;
        }
        for (iVar7 = 0; iVar7 < (int)local_78; iVar7 = iVar7 + 1) {
          (*local_18)(local_63[iVar7 + -0x11],local_1c);
          iVar16 = iVar16 + 1;
        }
        if ((int)(uVar15 << 0xf) < 0) {
          iVar7 = _printf_pre_padding(local_70,uVar15,local_1c,local_18);
          iVar16 = iVar7 + iVar16;
        }
        while (in_stack_ffffff80 = (undefined1 **)((int)ppuVar4 + -1), 0 < (int)ppuVar4) {
          (*local_18)(0x30,local_1c);
          iVar16 = iVar16 + 1;
          ppuVar4 = in_stack_ffffff80;
        }
        while (in_stack_ffffff84 = puVar6 + -1, 0 < (int)puVar6) {
          cVar2 = *(char *)local_4c;
          local_4c = (undefined4 *******)((int)local_4c + 1);
          (*local_18)(cVar2,local_1c);
          iVar16 = iVar16 + 1;
          puVar6 = in_stack_ffffff84;
        }
        goto LAB_0800eac0;
      }
      if (uVar5 == 0x58) {
LAB_0800e678:
        iVar7 = 0x10;
        goto LAB_0800e694;
      }
      if (0x58 < uVar5) {
        if (uVar5 == 99) {
          local_78._0_2_ = (ushort)(byte)*local_20;
          in_stack_ffffff80 = &local_78;
          iVar7 = 1;
LAB_0800e584:
          local_20 = local_20 + 1;
          if ((int)(uVar15 << 0x1d) < 0) {
            for (iVar10 = 0;
                (iVar10 < (int)puVar18 &&
                ((iVar10 < iVar7 || (*(char *)((int)in_stack_ffffff80 + iVar10) != '\0'))));
                iVar10 = iVar10 + 1) {
            }
          }
          else {
            for (iVar10 = 0;
                (iVar10 < iVar7 || (*(char *)((int)in_stack_ffffff80 + iVar10) != '\0'));
                iVar10 = iVar10 + 1) {
            }
          }
          uVar5 = local_70 - iVar10;
          iVar7 = _printf_pre_padding(uVar5,uVar15,local_1c,local_18);
          iVar16 = iVar7 + iVar16 + iVar10;
          while (iVar7 = iVar10 + -1, iVar10 != 0) {
            uVar8 = *(undefined1 *)in_stack_ffffff80;
            in_stack_ffffff80 = (undefined1 **)((int)in_stack_ffffff80 + 1);
            (*local_18)(uVar8,local_1c);
            iVar10 = iVar7;
          }
          in_stack_ffffff84 = (undefined1 *)0xffffffff;
          goto LAB_0800e824;
        }
        if (uVar5 == 100) {
LAB_0800e604:
          iVar7 = 10;
          uVar14 = (uVar15 & 0x7fffff) >> 0x14;
          if (uVar14 == 2) {
            puVar11 = (uint *)((uint)((int)local_20 + 7) & 0xfffffff8);
            uVar3 = *puVar11;
            uVar20 = puVar11[1];
            local_20 = puVar11 + 2;
          }
          else {
            uVar3 = *local_20;
            local_20 = local_20 + 1;
            if (uVar14 == 3) {
              uVar3 = (uint)(short)uVar3;
            }
            uVar20 = (int)uVar3 >> 0x1f;
            if (uVar14 == 4) {
              uVar3 = (uint)(char)uVar3;
              uVar20 = (int)uVar3 >> 0x1f;
            }
          }
          if ((int)uVar20 < 0) {
            bVar22 = uVar3 != 0;
            uVar3 = -uVar3;
            uVar20 = -(uint)bVar22 - uVar20;
            uVar8 = 0x2d;
LAB_0800e660:
            local_74 = (undefined1 **)CONCAT31(local_74._1_3_,uVar8);
            local_78 = (undefined1 *)0x1;
          }
          else {
            if ((int)(uVar15 << 0x14) < 0) {
              uVar8 = 0x2b;
              goto LAB_0800e660;
            }
            local_78 = (undefined1 *)0x0;
            if ((uVar15 & 1) != 0) {
              uVar8 = 0x20;
              goto LAB_0800e660;
            }
          }
          goto LAB_0800e720;
        }
        if (uVar5 != 0x65) goto LAB_0800e522;
        break;
      }
      if (uVar5 == 0) {
        return iVar16;
      }
      bVar23 = SBORROW4(uVar5,0x45);
      bVar21 = (int)(uVar5 - 0x45) < 0;
      bVar22 = uVar5 == 0x45;
      if (!bVar22) goto code_r0x0800e4e4;
    }
    goto LAB_0800e83a;
  }
  goto LAB_0800e522;
code_r0x0800e4e4:
  bVar23 = SBORROW4(uVar5,0x46);
  bVar21 = (int)(uVar5 - 0x46) < 0;
  bVar22 = uVar5 == 0x46;
  if (!bVar22) goto code_r0x0800e4e8;
  goto LAB_0800e4d2;
code_r0x0800e4e8:
  if (uVar5 != 0x47) {
LAB_0800e522:
    (*local_18)(uVar5,local_1c);
    iVar16 = iVar16 + 1;
    goto LAB_0800e82a;
  }
LAB_0800e83a:
  if (-1 < (int)(uVar15 << 0x1d)) {
    puVar18 = (undefined1 *)0x6;
  }
  puVar12 = (undefined4 *)((uint)((int)local_20 + 7) & 0xfffffff8);
  uVar13 = *puVar12;
  local_20 = puVar12 + 2;
  if ((puVar12[1] & 0x80000000) == 0) {
    if ((int)(uVar15 << 0x14) < 0) {
      local_40 = "+";
    }
    else if ((uVar15 & 1) == 0) {
      local_40 = "";
    }
    else {
      local_40 = " ";
    }
  }
  else {
    local_40 = "-";
  }
  uVar14 = puVar12[1] & 0x7fffffff;
  if (uVar5 == 0x65) {
LAB_0800e894:
    if ((int)puVar18 < 0x11) {
      puVar6 = puVar18 + 1;
    }
    else {
      puVar6 = (undefined1 *)0x11;
    }
    _fp_digits(&local_3c,(int)&local_61 + 1,uVar13,uVar14,puVar6,0);
    local_6c = local_34;
    local_2c = local_3c;
    in_stack_ffffff84 = puVar18 + 1;
LAB_0800e962:
    in_stack_ffffff80 = (undefined1 **)0x0;
    local_78 = (undefined1 *)0x1;
    local_74 = local_38;
LAB_0800e994:
    local_6c = local_34;
    local_3c = local_2c;
  }
  else {
    if (uVar5 < 0x66) {
      if (uVar5 == 0x45) goto LAB_0800e894;
      if (uVar5 != 0x46) {
        if (uVar5 == 0x47) goto LAB_0800e90e;
        goto LAB_0800e996;
      }
    }
    else if (uVar5 != 0x66) {
      if (uVar5 == 0x67) {
LAB_0800e90e:
        if ((int)puVar18 < 1) {
          puVar18 = (undefined1 *)0x1;
        }
        if ((int)puVar18 < 0x12) {
          puVar6 = puVar18;
        }
        else {
          puVar6 = (undefined1 *)0x11;
        }
        _fp_digits(&local_3c,(int)&local_61 + 1,uVar13,uVar14,puVar6,0);
        local_6c = local_34;
        local_2c = local_3c;
        in_stack_ffffff80 = (undefined1 **)0x0;
        in_stack_ffffff84 = puVar18;
        if (-1 < (int)(uVar15 << 0x1c)) {
          in_stack_ffffff84 = local_34;
          if ((int)puVar18 <= (int)local_34) {
            in_stack_ffffff84 = puVar18;
          }
          for (; (1 < (int)in_stack_ffffff84 && (in_stack_ffffff84[local_3c - 1] == '0'));
              in_stack_ffffff84 = in_stack_ffffff84 + -1) {
          }
        }
        if (((int)puVar18 <= (int)local_38) || ((int)local_38 < -4)) goto LAB_0800e962;
        if ((int)local_38 < 1) {
          puVar18 = in_stack_ffffff84 + -(int)local_38;
          in_stack_ffffff80 = local_38;
LAB_0800e986:
          in_stack_ffffff84 = puVar18;
        }
        else {
          puVar18 = (undefined1 *)((int)local_38 + 1);
          if ((int)in_stack_ffffff84 < (int)puVar18) goto LAB_0800e986;
        }
        local_78 = (undefined1 *)((int)local_38 + (1 - (int)in_stack_ffffff80));
        local_74 = (undefined1 **)0x80000000;
        goto LAB_0800e994;
      }
      goto LAB_0800e996;
    }
    local_74 = (undefined1 **)0x80000000;
    _fp_digits(&local_3c,(int)&local_61 + 1,uVar13,uVar14,puVar18,1);
    local_6c = local_34;
    in_stack_ffffff80 = (undefined1 **)0x0;
    local_2c = local_3c;
    if (local_30 == 0) {
      in_stack_ffffff84 = (undefined1 *)((int)local_38 + (int)(puVar18 + 1));
    }
    else {
      in_stack_ffffff84 = local_34;
    }
    if (-1 < (int)puVar18 - (int)in_stack_ffffff84) {
      in_stack_ffffff80 = (undefined1 **)(-1 - ((int)puVar18 - (int)in_stack_ffffff84));
      in_stack_ffffff84 = puVar18 + 1;
    }
    local_78 = in_stack_ffffff84 + -(int)puVar18;
  }
LAB_0800e996:
  if ((-1 < (int)(uVar15 << 0x1c)) && ((int)in_stack_ffffff84 <= (int)local_78)) {
    local_78 = (undefined1 *)0xffffffff;
  }
  local_61._0_1_ = '\0';
  pcVar19 = (char *)&local_61;
  if (local_74 != (undefined1 **)0x80000000) {
    local_3c = 2;
    local_38 = (undefined1 **)0x2b;
    if ((int)local_74 < 0) {
      local_74 = (undefined1 **)-(int)local_74;
      local_38 = (undefined1 **)0x2d;
    }
    while ((uVar5 = local_3c, local_3c = local_3c - 1, 0 < (int)uVar5 ||
           (local_74 != (undefined1 **)0x0))) {
      local_74 = (undefined1 **)__aeabi_uidiv((uint)local_74,10);
      pcVar19 = pcVar19 + -1;
      *pcVar19 = extraout_r1 + '0';
    }
    pcVar19[-1] = (char)local_38;
    pcVar19 = pcVar19 + -2;
    *pcVar19 = (*param_1 & 0x20) + 0x45;
  }
  local_74 = (undefined1 **)(local_63 + (2 - (int)pcVar19));
  local_70 = (local_70 -
             (int)(in_stack_ffffff84 + ((int)local_78 >> 0x1f) + (uint)(*local_40 != '\0') +
                  (int)local_74)) - 1;
  if (-1 < (int)(uVar15 << 0xf)) {
    iVar7 = _printf_pre_padding(local_70,uVar15,local_1c,local_18);
    iVar16 = iVar7 + iVar16;
  }
  if (*local_40 != '\0') {
    (*local_18)(*local_40,local_1c);
    iVar16 = iVar16 + 1;
  }
  iVar7 = iVar16;
  puVar18 = in_stack_ffffff84;
  if ((int)(uVar15 << 0xf) < 0) {
    iVar7 = _printf_pre_padding(local_70,uVar15,local_1c,local_18);
    iVar7 = iVar7 + iVar16;
    puVar18 = in_stack_ffffff84;
  }
  while( true ) {
    iVar16 = iVar7;
    in_stack_ffffff84 = puVar18 + -1;
    if ((int)puVar18 < 1) break;
    if (((int)in_stack_ffffff80 < 0) || ((int)local_6c <= (int)in_stack_ffffff80)) {
      uVar8 = 0x30;
    }
    else {
      uVar8 = *(undefined1 *)(local_2c + (int)in_stack_ffffff80);
    }
    (*local_18)(uVar8,local_1c);
    in_stack_ffffff80 = (undefined1 **)((int)in_stack_ffffff80 + 1);
    local_78 = local_78 + -1;
    iVar7 = iVar16 + 1;
    puVar18 = in_stack_ffffff84;
    if (local_78 == (undefined1 *)0x0) {
      (*local_18)(0x2e,local_1c);
      iVar7 = iVar16 + 2;
      puVar18 = in_stack_ffffff84;
    }
  }
  while (ppuVar4 = local_74, local_74 = (undefined1 **)((int)local_74 + -1), 0 < (int)ppuVar4) {
    cVar2 = *pcVar19;
    pcVar19 = pcVar19 + 1;
    (*local_18)(cVar2,local_1c);
    iVar16 = iVar16 + 1;
  }
LAB_0800eac0:
  uVar5 = local_70;
LAB_0800e824:
  iVar7 = _printf_post_padding(uVar5,uVar15,local_1c,local_18);
  iVar16 = iVar7 + iVar16;
LAB_0800e82a:
  param_1 = param_1 + 1;
  goto LAB_0800e82c;
}


// ===== _printf_post_padding @ 0800eadc =====

/* Name: high confidence. Emits spaces if '-' flag (bit 13) set; called by _printf_core */

int _printf_post_padding(int param_1,int param_2,undefined4 param_3,code *param_4)

{
  int iVar1;
  
  iVar1 = 0;
  if (param_2 << 0x12 < 0) {
    while (param_1 = param_1 + -1, -1 < param_1) {
      (*param_4)(0x20,param_3);
      iVar1 = iVar1 + 1;
    }
  }
  return iVar1;
}


// ===== _printf_pre_padding @ 0800eafc =====

/* Name: high confidence. Emits '0' or ' ' padding unless '-' flag; called 5x by _printf_core */

int _printf_pre_padding(int param_1,int param_2,undefined4 param_3,code *param_4)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = 0;
  if (param_2 << 0xf < 0) {
    uVar2 = 0x30;
  }
  else {
    uVar2 = 0x20;
  }
  if (-1 < param_2 << 0x12) {
    while (param_1 = param_1 + -1, -1 < param_1) {
      (*param_4)(uVar2,param_3);
      iVar1 = iVar1 + 1;
    }
  }
  return iVar1;
}


