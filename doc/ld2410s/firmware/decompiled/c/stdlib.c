// C library <stdlib.h> (ARM Compiler library).
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== rand @ 08002d44 =====

uint rand(void)

{
  DAT_200000c0 = DAT_200000c0 * 0x41c64e6d + 0x3039;
  return DAT_200000c0 >> 1;
}


