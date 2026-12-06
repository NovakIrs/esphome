# CLAUDE.md — LD2410S firmware reverse engineering

Context file for Claude Code / future sessions working in this folder (`doc/ld2410s/firmware/` in the
`NovakIRs/esphome` repo): static reverse engineering of the Hi-Link HLK-LD2410S firmware V1.1.1.

Where the knowledge is:

- **What the module does** (hardware, detection, thresholds, parameters, calibration, UART protocol, firmware
  limitations, factory values, results seen on a device): [../ld2410s.md](../ld2410s.md).
- **Firmware internals** (memory map, RAM addresses, functions, signal chain in code, lock-up analysis, engineering and
  IAP commands, hardware internals in §18) and **open questions** (§19):
  [LD2410S-firmware-analysis.md](LD2410S-firmware-analysis.md).
- **ICL1112 radar chip** (SPI links, register tables, measurement cycle): [../hardware/radar/ICL1112-radar.md](../hardware/radar/ICL1112-radar.md).
- **Chip vendor documents**: [../hardware/](../hardware/README.md).

Everything in the analysis is static analysis unless marked [HW] (checked on a device). Revision 6 of the analysis
(3–4 Dec 2026) re-checked every claim and ran probe checks on the module; its §20 says what is solid, inferred or
contradicted. Open: the test module's calibration result does not match the published image (analysis §15.4, O15);
reading the module's flash over SWD would settle it.

Probe firmware for raw UART checks on `esp32-829d5c` (no ld2410s component, `send_hex` API action, every block logged
with `millis()`): `../tools/work/ha-config/esphome/probe-esp32-829d5c.yaml`, driver and decoders in
`../tools/work/probe/` (not committed; described in [../hardware.md](../hardware.md), test history 3–4 Dec 2026).
Rules used there: OTA only, snapshot the module first, no test that can hang the module (nobody can power-cycle it),
restore and verify by reading, flash the previous ESP build back from `../tools/work/fw-backup-*/`.

## Folder contents
```
firmware/
├── CLAUDE.md                     ← this file
├── LD2410S-firmware-analysis.md  ← firmware internals, sections 1–20 (12–17: processes, 18: hardware internals,
│                                   19: open questions, 20: consistency); user-level facts in ../ld2410s.md
├── HLK-LD2410S(new_1.1.1).bin    ← unmodified firmware image (50,944 B)
├── doc/                          ← Hi-Link documents
│   ├── raw/   unmodified originals, each once: serial protocol V1.00 (en, zh), User manual V1.3 (en, zh)
│   │          and V1.04 (zh), Operation Guide 1.0 (en, zh), firmware update .doc (en) and PDF (zh),
│   │          tool notice .txt (zh); names: <title>-<lang>-<version>, lang = en|zh
│   └── md/    Markdown conversions, figures in md/img/; Chinese editions are a translation or a list of
│              differences from the English one
├── hlk-tools/                    ← downloaded tools, archives extracted (zips not kept; each file byte-for-byte):
│                                   HLK tool 1.3.0.1 English, upper computer (Drive), hlktech.com host tool,
│                                   reference code, firmware, older versions, 3D model; identical tool folders
│                                   kept once (host_tool/); SHA256SUMS-hlktech.com-2026-11-29 = hashes of the
│                                   downloaded zips; file names are English, original names in doc/md/
├── decompiled/
│   ├── fw_disasm_functions.txt           annotated disassembly of all identified functions
│   ├── rw_section_0x20000000.bin         decompressed RW data image (0x20000000..+0x288)
│   ├── command_and_memory_reference.md   dispatcher table + RAM/flash map (machine-ish)
│   └── c/  Ghidra 12.2 pseudo-C: ld2410s_fw_v1.1.1.c (application), startup.c, rt_aeabi.c, string.c,
│           stdlib.c, stdio.c, math.c, arm_math.c (C/CMSIS-DSP library code), core_cm0plus.c,
│           system_py32f0xx.c, py32f0xx_hal*.c, py32f0xx_hal_msp.c (Puya HAL), ghidra_types.h
└── tools/
    ├── fwdis.py           capstone helper: dfun/callers/users/lit_refs (base 0x08002C00)
    ├── decompress_rw.py   unicorn: unpack the compressed RW section → rw.bin
    ├── gen_disasm.py      regenerate fw_disasm_functions.txt
    ├── gen_refmap.py      regenerate command_and_memory_reference.md
    └── ghidra/  Ld2410sDecompile.java (headless script → decompiled/c/),
                 function_names.tsv (function names with confidence and reason)
```
The official Windows tool is in `hlk-tools/` (source: Hi-Link’s Drive
https://drive.google.com/drive/folders/1wC8KC-DaNavNbpeVouZ1HdiBzZ9YrAcg and h.hlktech.com).

## Key addresses (quick ref)
`0x200000D8` cfg · `0x200000F0` default thresholds · `0x20000150` cmd table (24 entries; IAP entries 20–23 at
`0x20000240`) · `0x20000D3C` active thresholds · `0x2000149C/AC/BC/CC` trigger/confirm/hold/still arrays (working
config, saved to `0x0800F800`) · `0x2000099C` raw chirps · `0x200012F0` energies · `0x200010E0` config mode flag ·
`0x200015D0` SPI ctx · `0x20001640` reg r/w callbacks · `0x20001648` UART wake flag · `0x20001708` RX buf(128) ·
`0x20001788` RX idx · `0x200011E4` RX work buffer (unbounded copy) · `0x0800ED58` flash descriptor ·
`0x0800B4BC` SYSRESETREQ (0x64) · `0x0800B4D0` SYSRESETREQ (end of calibration).

## How to reproduce / extend
```bash
pip install capstone unicorn
cd tools
python decompress_rw.py "../HLK-LD2410S(new_1.1.1).bin"   # → rw.bin
# fwdis.py expects fw.bin in CWD:
cp "../HLK-LD2410S(new_1.1.1).bin" fw.bin
python fwdis.py "dfun(0x08006D20)"     # a function
python fwdis.py "print([hex(x) for x in callers(0x0800CDBC)])"
python gen_disasm.py                   # regenerate full listing
```
`fwdis.py` API: `dfun(addr)` disassemble to return, `callers(addr)` find BL sites,
`users(val)` find functions whose literal pool holds `val`, `fstart(addr)` find function start.

## Verified on hardware

Device results are marked [HW] in [../ld2410s.md](../ld2410s.md); the test log is in [../hardware.md](../hardware.md)
and [../analysis.md §8](../analysis.md#8-results-on-hardware-2930-nov-2026).

## Why this lives in the esphome repo
Reference for the ESPHome LD2410S component: understanding report framing, energy/dB conversion,
output modes, the lock-up failure mode (so the component can avoid gapless bursts), and the
auto-threshold / factory-default behavior.
