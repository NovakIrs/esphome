# HLK-LD2410S firmware — reverse engineering

Static analysis of Hi-Link HLK-LD2410S firmware **V1.1.1** (ICL1112 radar + Puya PY32F0xx, Cortex-M0+).
See **CLAUDE.md** for the full index and findings, and **LD2410S-firmware-analiza.md**
for the detailed write-up (Serbian; English: **LD2410S-firmware-analysis.md**).

- `LD2410S-firmware-analiza.md` / `-analysis.md` — detailed report (protocol, signal chain, detection, lock-up, factory reset, engineering/IAP commands); the Serbian version also documents the processes in sections 12–17 (config and flash, per-state thresholds 0x72/0x74/0x76/0x78, energy, auto-threshold, state machine and distance, decompiled functions)
- `LD2410S-protocol-v1.1.1.md` — complete UART protocol reference from the firmware (English): hardware and wiring, frames, every official and undocumented command, gate logic, calibration, factory reset, firmware defects
- `HLK-LD2410S(new_1.1.1).bin` — unmodified Hi-Link firmware image
- `doc/raw/` — unmodified Hi-Link documents (PDF, .doc, .txt), each kept once
- `doc/md/`  — Markdown conversions of those documents (figures in `img/`); Chinese editions as a translation or a list of differences
- `hlk-tools/` — downloaded Hi-Link tools and archives (HLK tool 1.3.0.1 English, hlktech.com archives, reference code, 3D model)
- `decompiled/` — annotated disassembly, Ghidra pseudo-C (`c/`), decompressed RW section, command/memory reference
- `tools/`      — capstone/unicorn scripts to reproduce and extend

**Disclaimer:** static analysis only, not verified on hardware. Confirm before relying on it.
