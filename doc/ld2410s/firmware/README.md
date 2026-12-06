# HLK-LD2410S firmware — reverse engineering

Static analysis of Hi-Link HLK-LD2410S firmware **V1.1.1** (ICL1112 radar + Puya PY32F0xx, Cortex-M0+).
See **CLAUDE.md** for the full index and findings, and **LD2410S-firmware-analysis.md**
for the detailed write-up.

- `LD2410S-firmware-analysis.md` — firmware internals: memory and RAM addresses, functions, signal chain, detection, lock-up, engineering/IAP commands, processes (sections 12–17), hardware internals (18), open questions (19) and a consistency assessment (20)
- `../hardware/radar/ICL1112-radar.md` — the ICL1112 radar chip: hardware, SPI link to the MCU, register tables, access over the LD2410S protocol (moved to `../hardware/` with the chip vendor documents)
- `../ld2410s.md` — the module reference for users: principle of operation, hardware, protocol, factory defaults (the former protocol reference was merged into it on 3 Dec 2026)
- `HLK-LD2410S(new_1.1.1).bin` — unmodified Hi-Link firmware image
- `doc/raw/` — unmodified Hi-Link documents (PDF, .doc, .txt), each kept once
- `doc/md/`  — Markdown conversions of those documents (figures in `img/`); Chinese editions as a translation or a list of differences
- `hlk-tools/` — downloaded Hi-Link tools and archives (HLK tool 1.3.0.1 English, hlktech.com archives, reference code, 3D model)
- `decompiled/` — annotated disassembly, Ghidra pseudo-C (`c/`), decompressed RW section, command/memory reference
- `tools/`      — capstone/unicorn scripts to reproduce and extend

**Disclaimer:** static analysis; only the points marked [HW] (in the analysis and in ../ld2410s.md) were checked on a device. Confirm anything else before relying on it.
