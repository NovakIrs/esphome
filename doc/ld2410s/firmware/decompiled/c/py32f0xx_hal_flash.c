// Puya PY32F0xx HAL: FLASH erase and program.
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== flash_program @ 08005a88 =====

/* Name: high confidence. PY32 flash timing regs 0x40022100..120 from HSI-freq table, program, clear
   FLASH_CR.PG */

char flash_program(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  uint uVar1;
  undefined4 *puVar2;
  char cVar3;
  uint uVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  
  if (DAT_20001628 == '\x01') {
    return '\x02';
  }
  DAT_20001628 = 1;
  uVar1 = DAT_40021004;
  uVar4 = (uVar1 & 0xffff) >> 0xd;
  uVar1 = DAT_40022100;
  if (((((uVar1 == **(byte **)(&DAT_0800f0f0 + uVar4 * 4)) &&
        (uVar1 = DAT_40022104,
        uVar1 == (*(ushort *)(*(int *)(&DAT_0800f0f0 + uVar4 * 4) + 2) & 0x1ff))) &&
       (uVar1 = DAT_40022110, uVar1 == *(byte *)(*(int *)(&DAT_0800f0f0 + uVar4 * 4) + 1))) &&
      ((uVar1 = DAT_40022108, uVar1 == *(byte *)(*(int *)(&DAT_0800f0f0 + uVar4 * 4) + 4) &&
       (uVar1 = DAT_4002210c,
       uVar1 == (*(ushort *)(*(int *)(&DAT_0800f0f0 + uVar4 * 4) + 6) & 0x7ff))))) &&
     ((uVar1 = DAT_40022114, uVar1 == (*(uint *)(*(int *)(&DAT_0800f0f0 + uVar4 * 4) + 8) & 0x1ffff)
      && ((uVar1 = DAT_40022118,
          uVar1 == (*(uint *)(*(int *)(&DAT_0800f0f0 + uVar4 * 4) + 0xc) & 0x1ffff) &&
          (uVar1 = DAT_4002211c, uVar1 == *(ushort *)(*(int *)(&DAT_0800f0f0 + uVar4 * 4) + 0x10))))
      ))) {
    puVar2 = (undefined4 *)DAT_40022120;
    puVar6 = (undefined4 *)0x3fff;
    puVar5 = (undefined4 *)(*(ushort *)(*(int *)(&DAT_0800f0f0 + uVar4 * 4) + 0x12) & 0x3fff);
    puVar7 = param_3;
    if (puVar2 == puVar5) goto LAB_08005c14;
  }
  DAT_40022100 = (uint)**(byte **)(&DAT_0800f0f0 + uVar4 * 4);
  DAT_40022104 = *(ushort *)(*(int *)(&DAT_0800f0f0 + uVar4 * 4) + 2) & 0x1ff;
  DAT_40022110 = (uint)*(byte *)(*(int *)(&DAT_0800f0f0 + uVar4 * 4) + 1);
  DAT_40022108 = (uint)*(byte *)(*(int *)(&DAT_0800f0f0 + uVar4 * 4) + 4);
  DAT_4002210c = *(ushort *)(*(int *)(&DAT_0800f0f0 + uVar4 * 4) + 6) & 0x7ff;
  puVar7 = &DAT_40022114;
  DAT_40022114 = *(uint *)(*(int *)(&DAT_0800f0f0 + uVar4 * 4) + 8) & 0x1ffff;
  DAT_40022118 = *(uint *)(*(int *)(&DAT_0800f0f0 + uVar4 * 4) + 0xc) & 0x1ffff;
  puVar6 = &DAT_4002211c;
  DAT_4002211c = (uint)*(ushort *)(*(int *)(&DAT_0800f0f0 + uVar4 * 4) + 0x10);
  puVar5 = &DAT_40022120;
  DAT_40022120 = *(ushort *)(*(int *)(&DAT_0800f0f0 + uVar4 * 4) + 0x12) & 0x3fff;
LAB_08005c14:
  cVar3 = flash_wait_for_last_operation(1000,puVar5,puVar6,puVar7,uVar4,1);
  if (cVar3 == '\0') {
    flash_program_page(param_1,param_2,(uint)param_3 & 0xffff);
    cVar3 = flash_wait_for_last_operation(1000);
    uVar1 = DAT_40022014;
    DAT_40022014 = uVar1 & 0xfffffffe;
    if (cVar3 != '\0') {
      return cVar3;
    }
    cVar3 = '\0';
  }
  DAT_20001628 = 0;
  return cVar3;
}


// ===== flash_mass_erase @ 08006938 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Name: high confidence. FLASH_CR(0x40022014)|=MER(bit2), writes 0x12344321 to 0x08000000 (PY32
   mass erase) */

void flash_mass_erase(void)

{
  uint uVar1;
  
  DAT_2000162c = 0;
  uVar1 = DAT_40022014;
  DAT_40022014 = uVar1 | 4;
  _DAT_08000000 = 0x12344321;
  return;
}


// ===== flash_page_erase @ 08006958 =====

/* Name: high confidence. FLASH_CR|=PER(bit1), writes 0xFF to page address */

void flash_page_erase(undefined4 *param_1)

{
  uint uVar1;
  
  DAT_2000162c = 0;
  uVar1 = DAT_40022014;
  DAT_40022014 = uVar1 | 2;
  *param_1 = 0xff;
  return;
}


// ===== flash_program_page @ 0800697c =====

/* Name: high confidence. FLASH_CR|=PG, IRQs off, copies words, sets PGSTRT(bit19) before last word
    */

uint flash_program_page(undefined4 *param_1,undefined4 *param_2,ushort param_3)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  undefined4 *local_28;
  undefined4 *local_24;
  uint local_20;
  
  local_20 = 0;
  uVar3 = DAT_40022014;
  DAT_40022014 = uVar3 | 1;
  uVar3 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    uVar3 = isIRQinterruptsEnabled();
  }
  disableIRQinterrupts();
  local_28 = param_2;
  local_24 = param_1;
  if (param_3 == 1) {
    uVar2 = DAT_40022014;
    DAT_40022014 = uVar2 | 0x80000;
    *param_1 = *param_2;
  }
  else {
    while (local_20 < param_3) {
      *local_24 = *local_28;
      local_28 = local_28 + 1;
      local_24 = local_24 + 1;
      local_20 = (uint)(byte)((char)local_20 + 1);
      if (local_20 == param_3 - 1) {
        uVar2 = DAT_40022014;
        DAT_40022014 = uVar2 | 0x80000;
      }
    }
  }
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    enableIRQinterrupts((uVar3 & 1) == 1);
  }
  return uVar3;
}


// ===== flash_sector_erase @ 08006a28 =====

/* Name: high confidence. FLASH_CR|=SER(bit11), writes 0xFF to sector address */

void flash_sector_erase(undefined4 *param_1)

{
  uint uVar1;
  
  uVar1 = DAT_40022014;
  DAT_40022014 = uVar1 | 0x800;
  *param_1 = 0xff;
  return;
}


// ===== flash_wait_for_last_operation @ 08006a48 =====

/* Name: high confidence. polls FLASH_SR(0x40022010) BSY bit16 with tick timeout, clears flags
   0x8011 */

undefined1 flash_wait_for_last_operation(int param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = hal_get_tick();
  do {
    uVar2 = DAT_40022010;
    if ((uVar2 & 0x10000) == 0) {
      DAT_40022010 = 0x8011;
      return 0;
    }
    uVar2 = hal_get_tick();
  } while (uVar2 < (uint)(iVar1 + param_1));
  return 3;
}


// ===== flash_erase @ 08007ac4 =====

/* Name: high confidence. HAL_FLASHEx_Erase: loads flash timing regs 0x40022100.. by HSI range;
   mass/page/sector */

char flash_erase(int *param_1,uint *param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint local_1c;
  char local_18;
  char local_c;
  
  local_18 = '\x01';
  if (DAT_20001628 == '\x01') {
    local_c = '\x02';
  }
  else {
    DAT_20001628 = 1;
    uVar1 = DAT_40021004;
    uVar2 = (uVar1 & 0xffff) >> 0xd;
    uVar1 = DAT_40022100;
    if ((((((uVar1 != **(byte **)(&DAT_0800f0f0 + uVar2 * 4)) ||
           (uVar1 = DAT_40022104,
           uVar1 != (*(ushort *)(*(int *)(&DAT_0800f0f0 + uVar2 * 4) + 2) & 0x1ff))) ||
          (uVar1 = DAT_40022110, uVar1 != *(byte *)(*(int *)(&DAT_0800f0f0 + uVar2 * 4) + 1))) ||
         ((uVar1 = DAT_40022108, uVar1 != *(byte *)(*(int *)(&DAT_0800f0f0 + uVar2 * 4) + 4) ||
          (uVar1 = DAT_4002210c,
          uVar1 != (*(ushort *)(*(int *)(&DAT_0800f0f0 + uVar2 * 4) + 6) & 0x7ff))))) ||
        ((uVar1 = DAT_40022114,
         uVar1 != (*(uint *)(*(int *)(&DAT_0800f0f0 + uVar2 * 4) + 8) & 0x1ffff) ||
         ((uVar1 = DAT_40022118,
          uVar1 != (*(uint *)(*(int *)(&DAT_0800f0f0 + uVar2 * 4) + 0xc) & 0x1ffff) ||
          (uVar1 = DAT_4002211c, uVar1 != *(ushort *)(*(int *)(&DAT_0800f0f0 + uVar2 * 4) + 0x10))))
         ))) || (uVar1 = DAT_40022120,
                uVar1 != (*(ushort *)(*(int *)(&DAT_0800f0f0 + uVar2 * 4) + 0x12) & 0x3fff))) {
      DAT_40022100 = (uint)**(byte **)(&DAT_0800f0f0 + uVar2 * 4);
      DAT_40022104 = *(ushort *)(*(int *)(&DAT_0800f0f0 + uVar2 * 4) + 2) & 0x1ff;
      DAT_40022110 = (uint)*(byte *)(*(int *)(&DAT_0800f0f0 + uVar2 * 4) + 1);
      DAT_40022108 = (uint)*(byte *)(*(int *)(&DAT_0800f0f0 + uVar2 * 4) + 4);
      DAT_4002210c = *(ushort *)(*(int *)(&DAT_0800f0f0 + uVar2 * 4) + 6) & 0x7ff;
      DAT_40022114 = *(uint *)(*(int *)(&DAT_0800f0f0 + uVar2 * 4) + 8) & 0x1ffff;
      DAT_40022118 = *(uint *)(*(int *)(&DAT_0800f0f0 + uVar2 * 4) + 0xc) & 0x1ffff;
      DAT_4002211c = (uint)*(ushort *)(*(int *)(&DAT_0800f0f0 + uVar2 * 4) + 0x10);
      DAT_40022120 = *(ushort *)(*(int *)(&DAT_0800f0f0 + uVar2 * 4) + 0x12) & 0x3fff;
    }
    if (*param_1 == 1) {
      iVar3 = flash_wait_for_last_operation(1000);
      if (iVar3 == 0) {
        flash_mass_erase();
        local_18 = flash_wait_for_last_operation(1000);
        uVar1 = DAT_40022014;
        DAT_40022014 = uVar1 & 0xfffffffb;
      }
    }
    else if (*param_1 == 2) {
      iVar3 = flash_wait_for_last_operation(1000);
      if (iVar3 == 0) {
        *param_2 = 0xffffffff;
        for (local_1c = param_1[1]; local_1c < (uint)(param_1[2] * 0x80 + param_1[1]);
            local_1c = local_1c + 0x80) {
          flash_page_erase(local_1c);
          local_18 = flash_wait_for_last_operation(1000);
          uVar1 = DAT_40022014;
          DAT_40022014 = uVar1 & 0xfffffffd;
          if (local_18 != '\0') {
            *param_2 = local_1c;
            break;
          }
        }
      }
    }
    else if ((*param_1 == 3) && (iVar3 = flash_wait_for_last_operation(1000), iVar3 == 0)) {
      *param_2 = 0xffffffff;
      for (local_1c = param_1[3]; local_1c < (uint)(param_1[4] * 0x1000 + param_1[3]);
          local_1c = local_1c + 0x1000) {
        flash_sector_erase(local_1c);
        local_18 = flash_wait_for_last_operation(1000);
        uVar1 = DAT_40022014;
        DAT_40022014 = uVar1 & 0xfffff7ff;
        if (local_18 != '\0') {
          *param_2 = local_1c;
          break;
        }
      }
    }
    DAT_20001628 = '\0';
    local_c = local_18;
  }
  return local_c;
}


// ===== flash_lock @ 08007dd4 =====

/* Name: high confidence. sets FLASH_CR LOCK bit31 */

bool flash_lock(void)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = DAT_40022014;
  DAT_40022014 = uVar1 | 0x80000000;
  iVar2 = DAT_40022014;
  return -1 < iVar2;
}


// ===== flash_unlock @ 08007e00 =====

/* Name: high confidence. writes keys 0x45670123/0xCDEF89AB to FLASH_KEYR 0x40022008 */

bool flash_unlock(void)

{
  int iVar1;
  bool local_4;
  
  local_4 = false;
  iVar1 = DAT_40022014;
  if (iVar1 < 0) {
    DAT_40022008 = 0x45670123;
    DAT_40022008 = 0xcdef89ab;
    iVar1 = DAT_40022014;
    local_4 = iVar1 < 0;
  }
  return local_4;
}


