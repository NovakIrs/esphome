# Tools

Static-analysis tooling for the HLK-LD2410S firmware (ARM Cortex-M0, Thumb, base 0x08002C00).

## Requirements
```bash
pip install capstone unicorn
```

## fwdis.py
Capstone helper. Expects `fw.bin` in the current directory:
```bash
cp "../original/raw/HLK-LD2410S(new_1.1.1).bin" fw.bin
python fwdis.py "dfun(0x08006D20)"                      # disassemble a function
python fwdis.py "print([hex(x) for x in callers(0x0800CDBC)])"
python fwdis.py "print([hex(f) for f in sorted(users(0x20001648))])"
```
API: `dfun(addr)`, `callers(addr)`, `users(value)`, `fstart(addr)`, `lit_refs(lo,hi)`.

## decompress_rw.py
Unpacks the compressed initial RW (scatter-load) section by emulating the firmware’s own
decompressor (unicorn):
```bash
python decompress_rw.py "../original/raw/HLK-LD2410S(new_1.1.1).bin"   # → rw.bin
```
`rw.bin` maps to RAM 0x20000000..0x20000288 and holds the command dispatcher table,
default thresholds, and frame constants.

## gen_disasm.py / gen_refmap.py
Regenerate `../decompiled/fw_disasm_functions.txt` and `../decompiled/command_and_memory_reference.md`.
Both expect `fw.bin` (and `rw.bin` for the refmap) in the current directory.

## ghidra/Ld2410sDecompile.java
Ghidra headless post-script that writes pseudo-C of all functions to `../decompiled/c/`: application code to
`ld2410s_fw_v1.1.1.c`, library code to one file per library (`startup.c`, `rt_aeabi.c`, `string.c`, `stdlib.c`,
`stdio.c`, `math.c`, `arm_math.c`, `core_cm0plus.c`, `system_py32f0xx.c`, `py32f0xx_hal*.c`, `py32f0xx_hal_msp.c`). It adds the RAM/peripheral memory map and the unpacked RW section, names the
functions and globals (from the analysis and from `ghidra/function_names.tsv`), sets soft-float signatures for the
`__aeabi_*` helpers, and marks literal-pool pointers constant.
`function_names.tsv` columns: address, name, confidence, reason (printed above the function), library file.
Needs Ghidra 12.2 and JDK 25 (`JAVA_HOME`):
```bash
F=$PWD/..   # the firmware/ folder
analyzeHeadless /tmp/ghidra-proj ld2410s -import "$F/original/raw/HLK-LD2410S(new_1.1.1).bin" \
  -loader BinaryLoader -loader-baseAddr 0x08002C00 -processor ARM:LE:32:Cortex \
  -scriptPath "$F/tools/ghidra" -postScript Ld2410sDecompile.java \
  "$F/decompiled/rw_section_0x20000000.bin" "$F/decompiled/fw_disasm_functions.txt" \
  "$F/decompiled/c" "$F/tools/ghidra/function_names.tsv"
```
