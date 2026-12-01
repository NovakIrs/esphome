// C library <string.h> (ARM Compiler library).
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== memcpy @ 08002d68 =====

/* WARNING: Unknown calling convention */

undefined * memcpy(undefined *p1,undefined *p2,uint p3)

{
  undefined4 uVar1;
  bool bVar2;
  
  if ((((uint)p1 | (uint)p2) & 3) == 0) {
    for (; 3 < p3; p3 = p3 - 4) {
      uVar1 = *(undefined4 *)p2;
      p2 = (undefined *)((int)p2 + 4);
      *(undefined4 *)p1 = uVar1;
      p1 = (undefined *)((int)p1 + 4);
    }
  }
  while (bVar2 = p3 != 0, p3 = p3 - 1, bVar2) {
    *p1 = *p2;
    p1 = (undefined *)((int)p1 + 1);
    p2 = (undefined *)((int)p2 + 1);
  }
  return (undefined *)(undefined4 *)p1;
}


// ===== __aeabi_memset @ 08002d8c =====

/* WARNING: Unknown calling convention */

void __aeabi_memset(undefined *p1,uint p2,int p3)

{
  bool bVar1;
  
  while (bVar1 = p2 != 0, p2 = p2 - 1, bVar1) {
    *p1 = (char)p3;
    p1 = p1 + 1;
  }
  return;
}


// ===== __aeabi_memclr @ 08002d9a =====

/* WARNING: Unknown calling convention */

void __aeabi_memclr(undefined *p1,uint p2)

{
  __aeabi_memset(p1,p2,0);
  return;
}


// ===== memset @ 08002d9e =====

/* WARNING: Unknown calling convention */

undefined * memset(undefined *p1,int p2,uint p3)

{
  __aeabi_memset(p1,p3,p2);
  return p1;
}


