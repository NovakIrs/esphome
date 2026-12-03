# HLK-LD2410S firmware — reverse engineering

Static analysis of Hi-Link HLK-LD2410S firmware **V1.1.1** (ICL1112 radar + Puya PY32F0xx, Cortex-M0+).
See **CLAUDE.md** for the full index and findings, and **LD2410S-firmware-analysis.md**
for the detailed write-up.

- `LD2410S-firmware-analysis.md` — detailed report (protocol, signal chain, detection, lock-up, factory reset, engineering/IAP commands), and the processes in sections 12–17 (config and flash, per-state thresholds 0x72/0x74/0x76/0x78, energy, auto-threshold, state machine and distance, decompiled functions)
- `../hardware/radar/ICL1112-radar.md` — the ICL1112 radar chip: hardware, SPI link to the MCU, register tables, access over the LD2410S protocol (moved to `../hardware/` with the chip vendor documents)
- `LD2410S-protocol-v1.1.1.md` — complete UART protocol reference from the firmware (English): hardware and wiring, frames, every official and undocumented command, gate logic, calibration, factory reset, firmware defects
- `HLK-LD2410S(new_1.1.1).bin` — unmodified Hi-Link firmware image
- `doc/raw/` — unmodified Hi-Link documents (PDF, .doc, .txt), each kept once
- `doc/md/`  — Markdown conversions of those documents (figures in `img/`); Chinese editions as a translation or a list of differences
- `hlk-tools/` — downloaded Hi-Link tools and archives (HLK tool 1.3.0.1 English, hlktech.com archives, reference code, 3D model)
- `decompiled/` — annotated disassembly, Ghidra pseudo-C (`c/`), decompressed RW section, command/memory reference
- `tools/`      — capstone/unicorn scripts to reproduce and extend

**Disclaimer:** static analysis; only the points under "Verified on hardware" in CLAUDE.md were checked on a device. Confirm anything else before relying on it.
