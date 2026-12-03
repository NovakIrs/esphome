# CLAUDE.md — LD2410S firmware reverse engineering

Context file for Claude Code / future sessions working in this folder.
Scope: `doc/ld2410s/firmware/` inside the `NovakIRs/esphome` repo. This folder documents a
static reverse‑engineering analysis of the Hi‑Link **HLK‑LD2410S** 24 GHz presence radar
firmware, used to improve the ESPHome LD2410S integration and to understand field problems
(lock‑ups, factory reset, engineering/undocumented commands).

> All findings here are **static analysis** of firmware image V1.1.1, cross‑checked against the
> official Hi‑Link protocol PDF. Only the points listed under "Verified on hardware" below were checked on a
> device; confirm anything else before relying on it. Author of analysis: session with Claude (Opus), 1 Dec 2026.

## Hardware
- **Radar SoC:** Iclegend **ICL1112** (24 GHz, delivers 16 complex range bins; MCU does no FFT).
- **MCU:** Puya **PY32F030K28** (chip marking `F030K28` on the J1 side, photo `doc/md/img/serial_protocol/fig1-1b_ld2410s_back_j1.png`; 64 KB flash, 8 KB RAM; Cortex‑M0+, Thumb; `PY32_SPI_*` strings in the image, 128 B flash pages), SWD on header **J1**, UART (5 pins) on **J2**.
- **MCU↔radar link:** two SPI links: SPI2 control (MCU master, register read/write, driver context RAM `0x200015D0`) and SPI1 data (MCU slave, DMA); details in [ICL1112-radar.md](../hardware/radar/ICL1112-radar.md).
- **Chip vendor documents** (ICL1112 radar, PY32F030 datasheet/reference manual/app notes): [../hardware/](../hardware/README.md).
- **Firmware image base:** `0x08002C00` (IAP bootloader ~11 KB sits *before* it, not in the .bin).
- **No watchdog** (no IWDG/WWDG) — a corrupted state never self‑recovers.

## Folder contents
```
firmware/
├── CLAUDE.md                     ← this file
├── LD2410S-firmware-analysis.md  ← full write-up, sections 1–17 (12–17: processes, rev. 3)
├── LD2410S-protocol-v1.1.1.md    ← protocol reference (English): hardware, frames, all commands, gates,
│                                   calibration, factory reset, firmware defects found in the code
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

## UART protocol (115200 8N1, little-endian)
- Command: `FD FC FB FA | len(u16) | cmd(u16) | payload | 04 03 02 01`; ACK = `cmd|0x0100` + status(u16).
- Reports: header `F4 F3 F2 F1` … tail `F8 F7 F6 F5`; minimal frame `6E | state | dist(u16) | 62`.
- Standard report type 0x01 (len 70): state, avg distance, raw distance (gate×70 cm), **16×u32 energies**.
- `energy_u32 = (uint32)(E_float × 100)`; compare to thresholds via `dB = 20·log10(E + 0.001)`. The ESPHome component (v6/v8)
  publishes energies on this scale: `dB = 20·log10(u32/100 + 0.001)`, rounded, values ≤ 0 dB as 0.

## Signal chain (raw → energy → detection)
Full details: LD2410S-firmware-analysis.md sections 14 (energy) and 16 (detection, state machine, distance).
1. ICL1112 → 16 complex bins per chirp (big-endian int16 I/Q) @ `0x2000099C`; N chirps/frame = 1 (states 0, 2) or 4 (states 1, 3, chirp 0 skipped).
2. MTI IIR (`0x0800D8A8`): `bg = x/2^k + bg·(2^k−1)/2^k; y = x − bg`; k = 3, k = 6 in state 3. Background resets on
   every state change → first frame after a change reports all-zero energy (N = 1 states).
3. Coherent average → `0x20001270`; magnitude → `0x200012F0`; report `u32 = E×100`. State 3 reports a 16-frame average.
4. Detection (`0x0800CDBC`): `20·log10(E+0.001) ≥ threshold[gate]`, threshold array = the one for the current state.
5. State machine (`0x0800C9DC`/`0x0800C830`): 0 empty (0x72, rate p11) → 1 check (0x74, ~4.2 Hz, ≤23 frames) →
   2 present (0x76, rate p2, hold timer `p6×p12/10` frames) → 3 countdown (0x78, `p7×4` frames) → 0.
   Reported state: 0, 1, 2 (states 2 and 3), 3 (re-acquired from countdown). OT2 high for reported 2/3.
6. Distance: parabolic peak interpolation between gates ×70 cm, trimmed mean of last 10 (`0x0800B1F0`).

## Command set (see decompiled/command_and_memory_reference.md for the full table)
Documented: 0xFF/0xFE (config), 0x00 (version), 0x10/0x11 (serial), 0x09 (auto-threshold),
0x7A (output mode), 0x70–0x73 (generic/trigger params), 0x76/0x77 (hold params).

**Undocumented / engineering (all gated by config mode 0x200010E0):**
- **0x01** — SPI radar register **write-with-verify**. Payload `sel(2B)+{u8 reg,u8 pad,u16 val}×N`, N=(len−4)/4;
  overwritten by the next register-table write (0xFE, state change, every wake).
- **0x02** — SPI radar register **bulk read, broken in V1.1.1**: payload `sel(2B)+{u8 reg,u8 pad}×N` (N<501), but the
  handler writes the values onto its stack instead of the ACK buffer (stale ACK; N ≥ 11 likely HardFault).
- **0x12** — write 3 internal engineering params to `0x200016F0`: records `{u16 id,u32 val}`, id 0/1/2, low 16 bits
  stored; RAM only.
- **0x74/0x75, 0x78/0x79** — thresholds of detection states 1 and 3 (`0x200014AC`, `0x200014CC`); see
  LD2410S-firmware-analysis.md section 13. 0x70 also has undocumented params p0, p1, p3, p4, p7, p8, p9, p13 (section 12.2).
  0x75/0x79 are reads in the 0x73/0x77 format (verified on hardware, see below).
- **IAP group (table 0x20000240):** 0x60 ready query, 0x61 read flag word `0x0800F400`, 0x65 read chip UID
  `0x1FFF0E00`, **0x64 erase `0x0800F400` + param flash, SYSRESETREQ** (the Hi-Link tool's upgrade start; whether
  the bootloader then waits for new firmware is unchecked).

SPI reg access helpers: write `0x0800ABC0` (`{reg,hi,lo}`), read `0x0800AB64` (`{reg|0x80,0,0}` → u16);
registered from flash descriptor `0x0800ED58` into callback table `0x20001640`.

## Two field problems solved this session
### Lock-up (device ignores commands until power-cycle)
- RX ISR (`0x0800A870`) stores bytes into a **128-byte** buffer `0x20001708` with an **unbounded**
  write index `0x20001788` that sits **exactly 128 B above** the buffer — **no bounds check**.
- A gapless burst > 128 B (glued frames, line noise, stuck TX) overwrites the index and adjacent RX
  state → parser desyncs → commands ignored. No watchdog → only reset recovers.
- Longest valid frame is 108 B (0x72/0x76), so margin is ~20 B.
- **Host mitigation:** one command at a time, wait for ACK, insert idle gaps, never burst > ~100 B.
- **Recovery:** power-cycle / reset line. In-band reset exists (cmd 0x64) but needs a live RX path and
  erases all thresholds/params (factory reset), so it is no substitute for a power cycle.
- **FW fix:** bounds-check in `0x0800A870`; enable IWDG.

### Factory reset of calibration / trigger / hold
(Corrected in revision 3, 2 Dec 2026 — the earlier "RAM-only" conclusion was wrong.)
- Config struct `0x2000149C` (0x5C B: four threshold arrays + 0x70 params) is **saved to flash** `0x0800F804`
  after every 0x70–0x78 write and after calibration; loaded at boot. **Power cycle does not reset thresholds.**
- Factory arrays (dB), used only when the flash page is empty:
  - 0x72 (state 0): `48 42 36 34 32 31×11`
  - 0x74 (state 1): `43 40 35 35 33 33 30×10`
  - 0x76 (state 2, hold): `45 42 36 33 32 28×11`
  - 0x78 (state 3): `42 38 29 28 28 25×11`
- **`0xFF` → `0x64` = factory reset + reboot** (the Hi-Link tool's upgrade start; whether the bootloader then runs the
  app or waits for new firmware is unchecked — safest full reset is an upgrade with the official .bin): erases `0x0800F400` and the 7 param pages at `0x0800F800`; SN at
  `0x0800FB80` is kept; no ACK.
- Auto-threshold 0x09: threshold = `round(dB(max energy during scan)) + factor` for all four arrays, saved, then
  **MCU reset** (output returns to minimal). Empty gates get ~40–41 dB + factor.
- Report type (0x7A) is not persisted; always minimal after boot.

## Key addresses (quick ref)
`0x200000D8` cfg · `0x200000F0` default thresholds · `0x20000150` cmd table · `0x20000240` IAP table ·
`0x20000D3C` active thresholds · `0x2000149C/AC/BC/CC` 0x72/74/76/78 arrays · `0x0800F800` config flash · `0x2000099C` raw chirps · `0x200012F0` energies · `0x2000149C` working
config · `0x200015D0` SPI ctx · `0x20001640` reg r/w callbacks · `0x20001648` RX err flag ·
`0x20001708` RX buf(128) · `0x20001788` RX idx · `0x0800ED58` flash descriptor · `0x0800B4BC` SYSRESETREQ.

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

2 Dec 2026, `esp32-829d5c` with firmware 1.1.1, ESPHome `ld2410s-dev-2` `dc9a86271d` (frames from the component's VV log):

- **0x75 / 0x79 read the 0x74 / 0x78 threshold sets.** Request `FD FC FB FA 22 00 75 00`, gate keys 0–15 (u16 each),
  tail; ACK `75 01`, status `00 00`, then 16 × u32 dB, same format as 0x73/0x77.
- **The factory defaults above are what the module stores.** After the component's factory reset (one config session
  `FF 70 72 74 76 78 FE`, no write refused) and an ESP restart: 0x73 = `48 42 36 34 32 31…`, 0x77 = `45 42 36 33 32
  28…`, 0x75 = `43 40 35 35 33 33 30…`, 0x79 = `42 38 29 28 28 25…`.
- **0xFF ACK** is `FF 01 | 00 00 | 03 00 | 80 00`: status, protocol version 3, buffer size 0x80 = 128 B, matching
  the 128-byte RX buffer at `0x20001708`.

## Open / unconfirmed
- Real frame rate in state 2 (p2 vs p12, loop `0x080067B4`) → real hold duration (40 s default?). Measure with report type 2.
- Semantics of ICL1112 registers touched by 0x01/0x02 and the register tables at `0x0800EDE0/EF48/F0B0/F0D0`.
- IAP block format for 0x60/0x61/0x65; field `0x20001623` in report type 2.
- Everything is static analysis; device checks listed in LD2410S-firmware-analysis.md 17.4.

## Why this lives in the esphome repo
Reference for the ESPHome LD2410S component: understanding report framing, energy/dB conversion,
output modes, the lock-up failure mode (so the component can avoid gapless bursts), and the
auto-threshold / factory-default behavior.
