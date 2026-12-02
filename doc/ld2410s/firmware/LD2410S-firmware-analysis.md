# HLK-LD2410S – firmware V1.1.1 analysis

Static analysis of the official Hi-Link firmware `HLK-LD2410S(new_1.1.1).bin` (50 944 B), from the archive
`HLK-LD2410S-The introduction of Updating Firmware(V1.1.1).zip`, published by Hi-Link on 30 Sep 2025.

- Source: https://drive.google.com/drive/folders/1wC8KC-DaNavNbpeVouZ1HdiBzZ9YrAcg
- Analysis date: 1 Dec 2026
- Status: static analysis, compared with the official protocol V1.00. Not tested on a device.
- Revision 2 (1 Dec 2026): full analysis of the engineering commands (0x01/0x02/0x12 = SPI access to the radar; 0x74/0x78; IAP 0x60–0x65). Correction: a software reset DOES EXIST (0x64), see [9.4](#94-a-software-reset-does-exist-correction-of-the-earlier-analysis).
- Revision 3 (2 Dec 2026): processes from the Ghidra decompilation, sections [12](#12-configuration-structure-0x2000149c-and-flash)–[17](#17-decompiled-functions): configuration and flash, the four per-state threshold arrays (0x72/0x74/0x76/0x78), energy, calibration 0x09, state machine and distance. Corrections: thresholds **are stored in flash** ([11.2](#112-persistence-in-flash)), 0x64 **erases the parameters** and restores factory values ([9.4](#94-a-software-reset-does-exist-correction-of-the-earlier-analysis), [11.4](#114-deterministic-restore-of-factory-values)), calibration ends with an MCU reset ([15.4](#154-threshold-calculation-when-counter--p13--4)).
- Revision 4: IAP command 0x61 only reads a flag word; 0x60/0x65/0x61/0x64 are the upgrade start sequence of the Hi-Link tool ([9.3](#93-iap-group-0x60-0x61-0x64-0x65-firmware-update-over-uart), [11.4](#114-deterministic-restore-of-factory-values)).
- Revision 5 (2 Dec 2026): aligned with [LD2410S-protocol-v1.1.1.md](LD2410S-protocol-v1.1.1.md); each point was checked in `decompiled/c/ld2410s_fw_v1.1.1.c` and the disassembly: record format of 0x01 and 0x12 and the 0x02 defect ([9.2](#92-engineering-commands-0x01-0x02-0x12--spi-access-to-the-radar-icl1112)); 0x65 does not set the ACK length ([9.3](#93-iap-group-0x60-0x61-0x64-0x65-firmware-update-over-uart)); new sections [9.5](#95-other-command-defects-revision-5) and [10.5](#105-wake-up-parser-and-uart-revision-5) with defects of the commands, wake-up, parser and UART; 0x20001648 is the wake flag ([10.1](#101-how-the-firmware-receives-bytes)); p5 and p10 have no upper limit ([12.2](#122-parameters-of-command-0x70-write--0x71-read)); the short-range threshold correction works only in locked states ([13.2](#132-where-it-is-written-and-when-it-takes-effect)); calibration keeps maxima from the 24th frame ([15.2](#152-frame-processing-0x080039a8)); the 0x080067B4 loop and the hold time, as a conclusion ([14.3](#143-report), [16.3](#163-state-machine-0x0800c9dc--0x0800c830), [17.3](#173-unresolved)); PA12 ([16.4](#164-reported-state-and-pin-ot2)).
- 2 Dec 2026: the English and Serbian versions were merged into this single English document (sections 1–17).

## 1. Hardware and memory layout

| Item | Value |
|---|---|
| Radar SoC | ICL1112 (Iclegend), delivers complex range bins |
| MCU | Puya **PY32F0xx** (ARM Cortex-M0+, Thumb), SWD on J1; firmware strings `PY32_SPI_Read_Regs Error`, 128 B flash pages, GPIO 0x50000000 (revision 3) |
| Application base | **0x08002C00** (the IAP bootloader, about 11 KB, sits before it) |
| Initial SP | 0x20001B98 (about 7 KB of RAM) |
| Reset handler | 0x08002CD5 |
| Default handler | 0x08002CE7 (`b .`) |
| Compiler | ARM Compiler (scatter-load, compressed RW section), no optimization (-O0) |

**Scatter-load table** (at 0x0800F208):

| src | dst | size | function |
|---|---|---|---|
| 0x0800F228 | 0x20000000 | 0x288 | 0x080036F0 (decompress) |
| 0x0800F300 | 0x20000288 | 0x1910 | zero-init |

The protocol constants (headers, command table, default thresholds) exist only in the **compressed** RW
section. So a search of the raw bin does not find them at the place where the code uses them. Unpacking is done by
`decompress_rw.py`.

### Runtime helpers (ARM AEABI, soft-float)

| Address | Function |
|---|---|
| 0x08002DB0 | `__aeabi_fadd` |
| 0x08002E52 | `__aeabi_fsub` |
| 0x08002E62 | `__aeabi_fmul` |
| 0x08002EDC | `__aeabi_fdiv` |
| 0x08002F58 | `__aeabi_dadd` |
| 0x080030D8 | `__aeabi_fcmplt` |
| 0x08003110 | `__aeabi_i2f` |
| 0x08003134 | `__aeabi_f2iz` |
| 0x08003166 | `__aeabi_f2uiz` |
| 0x080031CC | `__aeabi_f2d` |
| 0x080031F4 | `__aeabi_d2f` |
| 0x0800EB28 | `log10f` |
| 0x0800D656 | `arm_sqrt_f32` |
| 0x08002D9A | `memset` (0) |
| 0x08002D68 | `memcpy` |

The names are derived from usage (context), not from symbols.

## 2. UART protocol (115200 8N1, little-endian)

### Command frame

```
FD FC FB FA | len u16 | cmd u16 | payload | 04 03 02 01
ACK:          len u16 | (cmd | 0x0100) u16 | status u16 (0 = OK) | data
```

The status word is there only if 0xFF was sent with a value other than 0 (revision 5, [9.5](#95-other-command-defects-revision-5)).

### Dispatcher table (RAM 0x20000150, 12 B entries: `{u32 cmd, u32 handler, u32 0}`)

| cmd | handler | Description | In the PDF |
|---|---|---|---|
| 0x00FF | 0x08004E49 | Enable configuration | yes |
| 0x00FE | 0x08004EC5 | End configuration | yes |
| 0x0000 | 0x08004D09 | Read firmware version | yes |
| 0x0010 | 0x08005149 | Write serial number | yes |
| 0x0011 | 0x08004C89 | Read serial number | yes |
| 0x0009 | 0x08004D79 | Auto-threshold | yes |
| 0x007A | 0x08004D79 | Switch output mode | yes |
| 0x0070 / 0x0072 / 0x0074 / 0x0076 / 0x0078 | 0x08003BC5 | Write param groups (generic / trigger / **?** / hold / **?**) | 0x74 and 0x78 are not |
| 0x0071 / 0x0073 / 0x0075 / 0x0077 / 0x0079 | 0x0800468D | Read param groups | 0x75 and 0x79 are not |
| 0x0001 | 0x08005029 | **undocumented** | no |
| 0x0002 | 0x08004B79 | **undocumented** | no |
| 0x0012 | 0x08004F25 | **undocumented** | no |

The second table (RAM 0x20000240, format `{u32 id, u32 0, u32 handler}`) is probably IAP / upgrade:

| id | handler |
|---|---|
| 0x60 | 0x08006641 |
| 0x61 | 0x0800668D |
| 0x64 | 0x08006745 |
| 0x65 | 0x080066ED |

The header and tail of the command frame are in RAM at 0x200000CE (`FD FC FB FA`) and 0x200000D2 (`04 03 02 01`).

### Report frames (frame builder: 0x08006D20, TX buffer: 0x2000164B)

The type is selected by function 0x0800775C (0 = minimal).

**Minimal**

```
6E | state u8 (lower 4 bits) | distance u16 [cm] | 62
```

State: 0/1 = nobody present, 2/3 = presence.

**Standard (type 0x01, len = 70)**

```
F4 F3 F2 F1 | 46 00 | 01 | state u8 | distance u16 | raw_distance u16 | E[0..15] u32 × 16 | F8 F7 F6 F5
```

- `distance`: averaged (see [section 4](#distance-0x080070e4))
- `raw_distance`: the PDF says "reserved", but it is actually `gate × 70` cm, without averaging
- `E[i]` = `(uint32)(energy_float[i] × 100.0f)`

**Type 0x02 (len = 89), undocumented.** The same frame as the standard one, with additions:
- after the state comes a configuration byte (`cfg[0]`);
- after the distance come 15 B of internal fields: bytes of the structure at 0x2000149C (+0x42, +0x44, +0x40, +0x41), three u16 obtained from floats (+0x48, +0x4C, +0x50) through function 0x0800C144 (table `512/k` at 0x20000130), the values 0x20000C0A and 0x20000C0C, and `(0x20000C09 << 8) | 0x20001623`.

The exact field layout is in [17.2](#172-report-type-2-len-89-engineering--layout) (revision 3; the earlier text said
the meaning of these fields was not determined).

**Type 0x03 (auto-threshold progress)**

```
F4 F3 F2 F1 | len | 03 | progress×100 u16 | F8 F7 F6 F5
```

The progress is a percentage 0–100, see [15.3](#153-progress-report-type-3).

## 3. Signal processing chain: from radar to energy

The main loop is at 0x08003A2C–0x08003AD8. When a frame arrives from the SoC, 0x0800C804 is called.

1. **Acquisition.** The radar SoC (ICL1112) delivers per chirp 16 complex range bins as int16 I/Q,
   64 B per chirp, into the buffer 0x2000099C + k·64. The MCU does **not** do an FFT.
2. **Static background removal (MTI)**, function 0x0800D8A8, separately for each bin and for both I and Q:
   ```
   bg = x / 2^k + bg · (2^k − 1) / 2^k      // exponential IIR, alpha = 1/2^k
   y  = (int16)(x − bg)
   ```
   On the first call (or when the reset flag 0x20001649 is set) only `bg = x` is done, and the output is 0.
   `k = 3` in states 0–2, `k = 6` in state 3; the background is reset on every state change
   ([14.2](#142-processing-0x08003a00--coherent_average-0x0800af80)).
   The background is stored at 0x20000EDC (16 × {float re, float im}). The result is copied back over the input chirp.
3. **Coherent averaging**, function 0x0800AF80, for chirps `k = skip .. N−1` (`N = cfg+4`):
   ```
   C[i].re += y_k[i].I / (N − skip)
   C[i].im += y_k[i].Q / (N − skip)
   ```
   The accumulator is at 0x20001270 (16 × complex float).
4. **Amplitude**, function 0x0800D5F8 (`arm_cmplx_mag_f32`):
   ```
   E[i] = sqrt(re² + im²)          → 0x200012F0 (16 × float)
   ```
5. **Copy to the output structure**, function 0x080070E4: `E` goes to 0x20000C8C + 8 + 4·i. In mode 3 with
   sub-mode ≠ 2 it is copied from the alternative array 0x20000288.
6. **Sending** (0x08006D20): `uint32(E[i] · 100)`.

## 4. Target detection

Function 0x0800CDBC computes `E` (`arm_cmplx_mag_f32`) and then selects the logic by the mode `cfg[0] & 0x0F` in a
`switch` (jump table). Only modes 0 and 2 call a separate function; modes 1 and 3 are `case` blocks inside 0x0800CDBC
(0x0800CE04 and 0x0800CE74 are addresses of those blocks, not functions):

| Mode | Code | Logic |
|---|---|---|
| 0, 2 | function 0x0800B4EC | For gate `i = minGate .. maxGate−1`: `dB = 20·log10(E[i] + 0.001)`. The target is the **first** gate where `dB ≥ threshold[i]` **and** `E[i] ≥ E[i−1]`, `E[i] ≥ E[i+1]` (local maximum; at the edges only the inner neighbor is checked). |
| 1 | `case` at 0x0800CE04 | The first gate where `20·log10(E[i] + 0.001) ≥ threshold[i]`, without checking the neighbors. |
| 3 | `case` at 0x0800CE74 | Automatic threshold: history of 16 frames × 16 gates at 0x200002CC (1 KB), counter 0x2000126C / 0x200002C8. When 0x2000126C > 7, each frame pushes `E` into the history with 0x0800C7B0 (see [Distance](#distance-0x080070e4)). |

Details:
- `threshold[i]` is a u8 array at 0x20000D3C (in dB). Revision 3: it receives the array of the current detection
  state: 0 → 0x72, 1 → 0x74, 2 → 0x76 (hold), 3 → 0x78 ([13.2](#132-where-it-is-written-and-when-it-takes-effect)).
  The "mode" `cfg[0] & 0x0F` is the **detection state** ([16](#16-presence-detection-and-distance-calculation)), and
  the 0x200002CC history belongs to state 3, not to the auto-threshold.
- `minGate` is at `cfg+8`, `maxGate` at `cfg+6`. `cfg` = 0x200000D8, and a 10 B backup copy is at 0x200000E2.
- Default thresholds in the RW section (0x200000F0, 4 rows × 16 B), in dB (in this order they are the factory values
  for 0x74, 0x76, 0x78, 0x72, see [11.1](#111-built-in-factory-thresholds)):
  ```
  2B 28 23 23 21 21 1E 1E 1E 1E 1E 1E 1E 1E 1E 1E   (43 40 35 35 33 33 30 ...)
  2D 2A 24 21 20 1C 1C ...                          (45 42 36 33 32 28 ...)
  2A 26 1D 1C 1C 19 19 ...                          (42 38 29 28 28 25 ...)
  30 2A 24 22 20 1F 1F ...                          (48 42 36 34 32 31 ...)
  ```

### Distance (0x080070E4)

- `raw = gate × 70` cm, that is 0.7 m per gate.
- When a target is present, `raw` is pushed into a history of 10 × u16 (0x20001484). It is a **shift** buffer, not a
  circular one: 0x0800C7B0 (`history_shift_push(buf, item, count, item_size)`) moves all entries one place to the left
  with `memcpy` and writes the new value at the end (index 9). 0x200016CB counts the valid entries (at most 10).
- The reported distance comes from 0x0800B1F0 (`distance_average`) over the last `count` entries, on a copy of the
  history: with fewer than 5 values it is the plain mean; otherwise the copy is sorted (bubble sort) and only the middle
  values are averaged (3–4 values when `count` < 9, 5–6 when `count` ≥ 9), so outliers at both ends are dropped.
- When there is no target (or the state is 0x10 / 0x13), the buffer and the distance are reset to 0.

The full distance calculation, including the peak interpolation, is in [16.5](#165-distance-0x080070e4).

## 5. Practical conversion on the host side

```c
// v = u32 energy from the standard report
float E  = v / 100.0f;
float dB = 20.0f * log10f(E + 0.001f);   // directly comparable with the trigger/hold thresholds (0x72/0x76)
```

## 6. Key RAM addresses

| Address | Content |
|---|---|
| 0x200000D8 | cfg (mode, N, maxGate, minGate, ...) |
| 0x200000E2 | backup copy of cfg |
| 0x20000130 | u16 table `512/k` |
| 0x20000150 | command dispatcher table |
| 0x20000240 | second table (IAP?) |
| 0x2000099C | raw chirps (int16 I/Q, 64 B per chirp) |
| 0x20000D3C | per-gate thresholds (u8, dB) |
| 0x20000EDC | MTI background (complex float × 16) |
| 0x20001270 | averaged complex bins |
| 0x200012F0 | energy E[16] (float) |
| 0x20000C8C | output structure: +0 flag, +1 state, +2 raw dist, +4 dist, +8 E[16] |
| 0x20001484 | distance history buffer (10 × u16) |
| 0x2000164B | UART TX buffer |

## 7. Open questions

State after revision 3: commands 0x01/0x02/0x12 and IAP are answered in [section 9](#9-undocumented-engineering-commands-full-analysis);
0x74/0x78, the choice of threshold, the value of `k` and report type 0x02 in sections
[12](#12-configuration-structure-0x2000149c-and-flash)–[17](#17-decompiled-functions). What is still open is listed in
[17.3](#173-unresolved).

## 8. Reproduction

```bash
pip install capstone unicorn
# unpack fw.bin from the official zip archive
python decompress_rw.py fw.bin        # -> rw.bin (RW section, 0x20000000)
python fwdis.py "dfun(0x08006D20)"    # report frame builder
python fwdis.py "dfun(0x0800CDBC)"    # main algorithm
```

In `fwdis.py`: `dfun(addr)` disassembles a function up to `pop {..., pc}`, `callers(addr)` finds BL calls,
and `users(val)` finds functions whose literal pool contains the given value.

---

## 9. Undocumented engineering commands (full analysis)

Besides the commands from the official protocol V1.00, the dispatcher table (RAM 0x20000150) and the second table
(0x20000240) contain commands that are not in the PDF. The frame format is the same: `FD FC FB FA | len | cmd |
payload | 04 03 02 01`. **All handlers first check the config-enable flag 0x200010E0** (it is set
with `0xFF` and cleared with `0xFE`), so the undocumented commands cannot be triggered in normal operation.

### 9.1. Additional parameter groups (0x74/0x75, 0x78/0x79)

They share handlers with the documented thresholds: write 0x08003BC4 (with 0x72/0x76), read 0x0800468C (with
0x73/0x77). The write handler branches on the command word and writes into the configuration structure **0x2000149C**,
into different 16-byte subregions (`strb r0, [0x2000149C + offset]`), where the offset is derived from the command
word and the parameter word. 0x70 is special (it also writes cfg at 0x200000D8).

| cmd | handler | target |
|---|---|---|
| 0x0074 (w) / 0x0075 (r) | 0x08003BC4 / 0x0800468C | 0x200014AC (+0x10): thresholds of state 1 (candidate check) |
| 0x0078 (w) / 0x0079 (r) | 0x08003BC4 / 0x0800468C | 0x200014CC (+0x30): thresholds of state 3 (countdown to absence) |

The value format is the same as for 0x72/0x76: `(2B gate + 4B value) × N`. Revision 3: the offsets are decoded
(0x72 +0x00, 0x74 +0x10, 0x76 +0x20, 0x78 +0x30), and each array is the threshold of one detection state; see
[section 13](#13-per-gate-threshold-commands-0x72-0x74-0x76-0x78).

### 9.2. Engineering commands 0x01, 0x02, 0x12 — SPI access to the radar (ICL1112)

These are **direct register access to the radar front-end chip over SPI**, not RAM parameters. The firmware
uses a pair of callbacks (write/read) registered in table 0x20001640 from the descriptor in flash at 0x0800ED58
(`write_fn=0x0800ABC0`, `read_fn=0x0800AB64`). The transfer goes through the SPI driver (context 0x200015D0,
timeout 5000), in 3-byte frames:

- **Write** (0x0800ABC0): sends `{reg, hi, lo}` — a 16-bit write to register `reg`.
- **Read** (0x0800AB64): sends `{reg | 0x80, 0, 0}` — bit 0x80 is the SPI "read" flag; the result is
  `(byte1 << 8) | byte2`, the 16-bit register value.

| cmd | handler | Function |
|---|---|---|
| 0x0001 | 0x08005028 | **Register write with verification.** Payload: `sel u16 + {u8 reg, u8 padding, u16 value} × N`, `N=(len−4)/4` (revision 5; earlier wrongly "{u8 gate, u16 value}"). `sel << 1` is passed on as a "device address", which the SPI functions 0x0800ABC0/0x0800AB64 do not use; for `sel << 1 == 0x40` the empty function 0x0800BDD0 is also called. For each record: write through write_fn (0x0800DF38), a 10 ms pause, a read through read_fn (0x0800DF04) and a comparison (`value != read → status 1`, the loop goes on). A written register lasts only until the radar register table is written again: on `0xFE`, on a state change and after every wake-up (0x0800BED8, 0x080067B4). See [protocol 4.16](LD2410S-protocol-v1.1.1.md#416-0x0001-radar-register-write). |
| 0x0002 | 0x08004B78 | **Bulk register read, broken in V1.1.1.** Payload: `sel u16 + {u8 reg, u8 padding} × N`, `N=(len−4)/2`, limit `N < 501`. The intent is an ACK with `N × u16`, but the handler writes the values starting at the address of the local variable at sp+0x28 (which holds the output buffer pointer), not into the buffer (disasm 0x08004BFE–0x08004C46, revision 5). So the ACK carries N old words from 0x200010E4; N ≥ 5 overwrites the pointer to the input frame (sp+0x30), and N ≥ 11 also the return address (sp+0x3C), so a HardFault is expected. Do not use. See [protocol 4.17](LD2410S-protocol-v1.1.1.md#417-0x0002-radar-register-read). |
| 0x0012 | 0x08004F24 | **Write of 3 internal engineering parameters** (0x200016F0, 3×u16). Payload: `{u16 id, u32 value} × N`, `N=(len−2)/6`; the low 16 bits of the value go to 0x200016F0[id] for id 0, 1, 2 (revision 5; earlier wrongly "the sum of two bytes"). Any other id gives status 1, and the loop goes on. Not stored in flash. The only references to 0x200016F0 are in this handler, so the command has no visible effect. See [protocol 4.18](LD2410S-protocol-v1.1.1.md#418-0x0012-engineering-parameters). |

**Warning:** these commands write/read the radar chip registers directly. Wrong values can
disturb detection or calibration until the factory values are restored (see [section 11](#11-factory-reset-of-calibration-trigger-and-hold-thresholds)). Use them only with the
register specification from Hi-Link / Iclegend. Not tested.

### 9.3. IAP group 0x60, 0x61, 0x64, 0x65 (firmware update over UART)

The second table (0x20000240) holds the IAP commands (in-application programming). All of them build the ACK through 0x0800AC20
and work with the flash parameter/upgrade pages 0x0800F400 and 0x0800F800. The precondition `0x0800AF64`
is simply "config mode enabled" (0x200010E0).

| cmd | handler | Action |
|---|---|---|
| 0x60 | 0x08006640 | "Ready for IAP" query: in config mode it returns an ACK with value 2, otherwise an error. |
| 0x61 | 0x0800668C | **Only reads** the word at 0x0800F400 (0x0800751E) and returns bit 0. It writes nothing (revision 4; earlier wrongly "write/erase"). The application never writes 0x0800F400, so the bootloader probably sets that word. |
| 0x64 | 0x08006744 | **Finalize + reset.** If config mode is enabled: it **erases** flash 0x0800F400 (1 page) and the parameter flash at 0x0800F800 (7 pages × 128 B; revision 3, earlier wrongly "write of a 7-byte record"), then calls 0x0800B4BC, which does **SYSRESETREQ (SCB AIRCR = 0x05FA0004)** — the MCU restarts and does not return an ACK. If config mode is not enabled, it only returns the status. |
| 0x65 | 0x080066EC | Returns the word at 0x1FFF0E00 (0x080082E0), the **PY32 chip UID** (the "ID" on the Update Firmware page of the Hi-Link tool). Stops the config-mode timer and does not start it again, so after 0x65 config mode does not time out by itself (until `0xFE`). Defect (revision 5): the handler does not write the ACK length to 0x20000DD8, so the ACK goes out with the length of the previous reply (correct by chance after 0xFF or 0x60). See [protocol 4.20](LD2410S-protocol-v1.1.1.md#420-0x0065-iap-read-chip-id). |

### 9.4. A software reset DOES EXIST (correction of the earlier analysis)

Unlike the earlier conclusion in this analysis, **the firmware has a software reset that the host can reach.**
Function **0x0800B4BC** writes `0x05FA0004` to SCB AIRCR (SYSRESETREQ) and spins until the MCU restarts.
It is called by **IAP command 0x64** when config mode is enabled.

Practical consequences:
- **There is no "clean" reset command.** 0x64 is part of the IAP flow: before the reset it **erases** 0x0800F400 and the parameter
  flash 0x0800F800 (all thresholds and 0x70 parameters). After the restart the factory values are loaded and saved,
  so 0x64 is in fact a **factory reset + reboot** ([11.4](#114-deterministic-restore-of-factory-values)), not a simple reboot.
- The sequence that causes a reset: `0xFF` (enable config) → `0x64`. The response (ACK) does not arrive because the MCU
  restarts.
- In the lockup scenario ([section 10](#10-lockup-analysis-and-recovery)) the RX state is already corrupted, so the device will probably not even parse
  0x64 — then only a hardware reset is left. But on a device that still receives commands, 0x64 is an in-band way
  to restart.
- There is also a second AIRCR reset block (0x0800B4D0), reached through 0x080084E8 at the end of auto-threshold 0x09
  ([15.4](#154-threshold-calculation-when-counter--p13--4)): calibration always ends with a reset.

> Note: 0x64 erases all user thresholds and parameters, and every call writes to flash. For a reboot that keeps the
> settings, use a power cycle (the thresholds are in flash, [11.2](#112-persistence-in-flash)).

### 9.5. Other command defects (revision 5)

From [LD2410S-protocol-v1.1.1.md](LD2410S-protocol-v1.1.1.md#81-firmware-defects), each point checked in the code:

- **An unknown command gets no ACK** (0x08004240): the dispatcher does not find the command word in its table and sends
  nothing. The host sees a timeout.
- **The ACK shape depends on the value sent with 0xFF** (0x08004E48, 0x08006AA0): the value is kept in 0x20001620. If
  0xFF was sent without a value (`len` < 3) or with 0, all following ACKs have the old shape without the status word
  (`len = 2 + 2 × word_count`); 0x11 and the IAP commands are the exception, as they build their own ACK. The host
  should send 0xFF with `01 00`. See [protocol 3.2](LD2410S-protocol-v1.1.1.md#32-command-frame-and-ack).
- **0x71–0x79 with 22 or more words** (disasm 0x0800468C): the reply buffer is 80 B at sp+0x28 and the word counter is at
  sp+0x7C; the 22nd value overwrites the counter. The result is a wrong ACK or a corrupted stack. Send at most 16 words
  per request.
- **0x70: write p10 before p5** (0x08003BC4): every write of p5 or p10 is checked against the current value of the
  other. The official example writes p5 first, which gives a wrong result when the range gets smaller (from p10 = 8,
  p5 = 12 to p10 = 2, p5 = 6: p5 is first corrected to 9 and stays there). p5 and p10 have no upper limit
  ([12.2](#122-parameters-of-command-0x70-write--0x71-read)).
- **In normal operation 0xFE always puts detection back to state 0** (0x08004EC4 → 0x0800BED8): when the state is not
  locked (p0), `cfg_apply` builds the state 0 config and clears the history, distance and hold timer. After every config
  session the report briefly shows "nobody" (and OT2 goes low) until detection goes through 0 → 1 → 2 again.

---

## 10. Lockup analysis and recovery

Symptom: the LD2410S sometimes stops responding to commands until it is physically reset (power).
The analysis of the RX path reveals a likely cause.

### 10.1. How the firmware receives bytes

- **USART IRQ** (vector 0xB0 → 0x0800D5B0):
  ```c
  if (rx_err_flag /*0x20001648*/ != 0)
      (void)*(u32*)0x40004404;      // only reads and discards the byte
  else
      rx_isr_body();                // 0x0800D5D4
  ```
- **rx_isr_body** (0x0800D5D4) → **uart_rx_store** (0x0800A870):
  ```c
  if (USART->SR & RXNE) {               // base 0x40004400
      u8 b     = *(u8*)USART->DR;
      u32 idx  = *(u32*)0x20001788;      // write index
      *(u32*)0x20001788 = idx + 1;       // <-- NO bounds check
      ((u8*)0x20001708)[idx] = b;        // rx_buffer[idx] = b
  }
  ```
- **Main loop** (0x0800DED2 → feeder 0x0800440C): if `rx_err_flag` is set, it clears it and
  reinitializes (revision 5: 0x20001648 is really the wake flag, set by the EXTI callback 0x08007F88, and the
  "reinitialization" is entering config mode through 0x080065D4, see [10.5](#105-wake-up-parser-and-uart-revision-5));
  otherwise, on an IDLE event (flag 0x200016FC) it "swaps" the buffer (0x0800A854): it records
  `count`, resets the index to 0, copies to 0x200011E4, and the parser (0x08004454) processes `count` bytes.

### 10.2. Cause

1. **The RX buffer is 128 B** (0x20001708), and **the write index (0x20001788) sits exactly 128 B above it.**
2. **The ISR has no bounds check** on `idx`. The index grows without limit until an IDLE pause arrives that
   triggers the buffer "swap".
3. If the host sends **more than 128 bytes without an IDLE pause** (glued frames, line noise,
   stuck TX, or sending faster than the loop empties the buffer), the 129th byte **overwrites the write index itself**, and
   the following bytes overwrite `0x2000178C`/`0x20001790` (activity/idle counters) and the rest of the RX state.
4. From that moment the RX bookkeeping is corrupted: bytes land at arbitrary offsets, `count` becomes
   meaningless, the parser never sees a valid frame → **the device ignores commands.**
5. **There is no watchdog** (neither IWDG 0x40003000 nor WWDG 0x40002C00 is used anywhere), so the corrupted
   state does not recover by itself — only a reset reinitializes the RAM.

The margin is small: the longest valid frame (threshold write 0x72/0x76) is **108 B**, so only ~20 B
of reserve is left before the overflow. Two glued frames or any gapless burst > 128 B trigger the problem.

> Note: the parser checks `len ≤ 118`, but that check protects only the parse buffer (0x200011E4). The overflow
> happens earlier, in the ISR, and that check does not prevent it.

### 10.3. How to avoid it and recover in software

**Prevention (host side) — reliable:**
- Send **one command at a time** and wait for the ACK before the next one.
- Insert an **IDLE pause between frames** (do not send back-to-back; a few ms of silence is enough for
  the loop to do the "swap" and empty the buffer).
- Never send a **burst > ~100 B without a pause.** Since the longest frame is 108 B, also respect the upper
  length limit.
- On the driver side: after every frame a short silence on TX; on reconnect do not "dump"
  the accumulated bytes all at once.

**Recovering a stuck device — without switching off power:**
- **The only reliable in-band reset** is IAP command 0x64 ([section 9.4](#94-a-software-reset-does-exist-correction-of-the-earlier-analysis)), but before the reset it erases
  all thresholds and parameters (restores the factory values, [11.4](#114-deterministic-restore-of-factory-values)) and works only if the device is "alive" enough to parse it.
  In the lockup state RX is corrupted, so 0x64 will usually not get processed.
- If the RAM state is already corrupted, even a long silence will not necessarily restore it (the index does not have to fall back to
  a correct value).
- **The only reliable recovery is in hardware:** a power cycle, or the reset/EN line if
  it is available. In practice: keep the sensor VCC on a GPIO/MOSFET and cycle it in the recovery routine.
  Pin OT2 is output only (presence); it cannot be used for reset.

**Fix in the firmware (for Hi-Link / if a custom build is made):**
- Add a bounds check in 0x0800A870: `if (idx < 128) buf[idx]=b; else overrun_flag=1;` and on overrun
  discard until IDLE.
- Enable IWDG, so that a possible desync recovers by itself.

### 10.4. Quick check of the hypothesis on a device

1. Normal state: send `Enable config` (0xFF), read the version (0x00), check the ACK.
2. Send a gapless burst > 128 B (for example 200 random bytes or two glued 0x73 frames without a pause).
3. Try `Enable config` again. Expected: no ACK (device stuck) until the power is
   reset. If this reproduces, the cause is confirmed.

> Everything in this section is static analysis; the hypothesis must be confirmed on a device before you rely
> on it in a product.

### 10.5. Wake-up, parser and UART (revision 5)

From [LD2410S-protocol-v1.1.1.md](LD2410S-protocol-v1.1.1.md#311-config-mode-timeout-and-wake-up), each point checked in the
code:

- **Wake-up loses the frame** (0x08007F88, 0x0800D5B0, 0x080065D4): outside config mode the MCU sleeps in STOP mode
  between frames, and the RX pin is set up as EXTI. The first edge sets the flag 0x20001648 and turns the UART back on;
  while the flag is set, the USART interrupt reads and drops the bytes, so the frame that woke the module is lost. The
  main loop then (0x080065D4) enters config mode, stops the radar and **sends an ACK for 0xFF by itself** (`{3, 0x80}`).
  So the first command that is not 0xFF gets an ACK for 0xFF, not its own; the host should always start with 0xFF and
  wait for that ACK.
- **A frame with `len` = 0** (disasm 0x08004454): the parser checks only `len < 0x77`, and it finds the end of the
  payload when the counter (u16, 0x200008D8) equals `len` after a byte is stored. With `len` = 0 that never happens: the
  next 118 bytes go into 0x20000860 as payload, and the 119th byte lands on 0x200008D6, the parser's own state
  variable. Never send `len` = 0.
- **`printf` goes to the same UART** (`fputc` 0x0800DE80 → USART2): messages such as `========= Error State =========`,
  `PY32_SPI_Read_Regs Error` and `PY32_SPI_Write_Regs Error` reach the host as ASCII text, and after most of them the
  firmware stops in an endless loop. The host parser must skip bytes outside frames; after such text only a power
  cycle helps.
- **The module is silent for the first 3 s after power-up** (`board_init` 0x0800BAD8): `delay_ms(3000)` comes before
  `uart2_init`, so the module neither receives nor sends. The host should wait at least 3 s after power-up and after
  every restart (calibration, 0x64).

---

## 11. Factory reset of calibration, trigger and hold thresholds

Short answer: **there is no dedicated "restore factory defaults" command.** The full command set
([sections 2](#2-uart-protocol-115200-8n1-little-endian) and [9](#9-undocumented-engineering-commands-full-analysis)) is known, and none of them restores factory values. But there are three mechanisms that
in practice achieve the same effect.

> **Revision 3 (2 Dec 2026): subsections 11.1–11.5 below replace the earlier text, which was wrong about RAM-only
> thresholds. Details in sections [12](#12-configuration-structure-0x2000149c-and-flash)–[17](#17-decompiled-functions).**

### 11.1. Built-in factory thresholds

> Revision 3 (2 Dec 2026): this section was corrected. The four rows of the table are not "speed modes", but the
> factory values of the **four threshold arrays** (0x72, 0x74, 0x76, 0x78), one for each detection state. Details are in
> [section 13](#13-per-gate-threshold-commands-0x72-0x74-0x76-0x78).

The factory table is in the RW section at **0x200000F0, 4 rows × 16 gates, in dB**. `load_default_thresholds`
(0x0800AD44) copies it into the working structure 0x2000149C **only when the parameter flash is empty**, in this
order (the table row is not the same as the array order):

| Array (command) | Address | Table row | Factory values, gates 0–15 (dB) |
|---|---|---|---|
| 0x72 (state 0, trigger) | 0x2000149C | 3 (0x20000120) | 48 42 36 34 32 31 31 31 31 31 31 31 31 31 31 31 |
| 0x74 (state 1, candidate check) | 0x200014AC | 0 (0x200000F0) | 43 40 35 35 33 33 30 30 30 30 30 30 30 30 30 30 |
| 0x76 (state 2, hold) | 0x200014BC | 1 (0x20000100) | 45 42 36 33 32 28 28 28 28 28 28 28 28 28 28 28 |
| 0x78 (state 3, countdown) | 0x200014CC | 2 (0x20000110) | 42 38 29 28 28 25 25 25 25 25 25 25 25 25 25 25 |

These values differ from the examples in the PDF (50, 46, 34, … for trigger and 15/9 for hold), which are only an
illustration. In this firmware hold is **not relative**: it is an absolute threshold in dB, in the same format as
trigger.

### 11.2. Persistence in flash

> Revision 3: the earlier claim that the thresholds are only in RAM **is not correct**.

The whole working structure (0x2000149C, 0x5C bytes: four threshold arrays and the 0x70 parameters) is **stored in
flash** at 0x0800F804, with a header (length 0x5C) at 0x0800F800. It is saved right after **every**
0x70/0x72/0x74/0x76/0x78 command and at the end of auto-threshold. At boot it is loaded from flash; the factory values
are used only when the flash is empty (header 0xFFFFFFFF). Details:
[section 12](#12-configuration-structure-0x2000149c-and-flash).

Consequence: **a power cycle does NOT restore the factory thresholds.** The output mode (0x7A), on the other hand, is
not stored: after every boot the device sends minimal reports.

### 11.3. Recalibration: auto-threshold (0x09)

Command **0x0009** measures the room and builds **all four** threshold arrays from the measured maxima
(`round(dB(max energy seen)) + factor`), saves them to flash and **resets the MCU**. Gates with no energy get
~40–41 dB + factor. It does not restore factory values. The whole algorithm is in
[section 15](#15-calibration-auto-threshold-0x09).

```
FD FC FB FA | 08 00 | 09 00 | 02 00 | 01 00 | 78 00 | 04 03 02 01
             len      cmd     trig.f  hold.f  scan(s)
```

### 11.4. Deterministic restore of factory values

In order of reliability:

> Revision 4: 0x60/0x65/0x61/0x64 are the order in which the Hi-Link tool starts an upgrade (query, UID, flag,
> erase + reset). 0x64 also erases the flag at 0x0800F400, which the application only reads. The bootloader (about
> 11 KB before 0x08002C00) is not in the .bin file, so it is **not checked** whether after 0x64 it starts the
> application or stays in the bootloader and waits for new firmware. If it stays, the radar does not run until
> firmware is loaded with the tool. The safest way to the factory state is therefore an **upgrade with the official
> .bin file through the Hi-Link tool** (which sends 0x64 itself): new firmware, empty parameter flash, factory
> values on the first boot, serial number kept.

1. **`0xFF` → `0x64`** (IAP finalize, [section 9.4](#94-a-software-reset-does-exist-correction-of-the-earlier-analysis)).
   Handler 0x08006744 erases the IAP page 0x0800F400 (1 page) and the **parameter flash 0x0800F800 (7 pages × 128 B,
   up to 0x0800FB80)**, then resets the MCU. On the next boot the flash is empty, so `load_default_thresholds` loads
   the factory values from the table in [11.1](#111-built-in-factory-thresholds) and the factory 0x70 parameters
   ([12.2](#122-parameters-of-command-0x70-write--0x71-read)) and saves them right away. The serial number
   (0x0800FB80) is kept. No ACK arrives. This is the only command that restores **all** factory values.
2. **Explicit write** of all four arrays (0x72, 0x74, 0x76, 0x78) with the values from
   [11.1](#111-built-in-factory-thresholds), and of the 0x70 parameters from
   [12.2](#122-parameters-of-command-0x70-write--0x71-read). It does not restart the device; `0xFE` applies the new
   thresholds.
3. **Auto-threshold 0x09**, when the goal is not the factory state but thresholds for the current room.

A power cycle does **not** restore factory values ([11.2](#112-persistence-in-flash)).

### 11.5. Check on a device

1. Read 0x73, change it with 0x72, read 0x73 again. Switch the power off and read 0x73: the changed value is
   expected (flash).
2. `0xFF` → `0x64`, wait for the restart, then `0xFF` → `0x73/0x75/0x77/0x79`: the values from the table in
   [11.1](#111-built-in-factory-thresholds) are expected.

> Static analysis; confirm on a device before relying on it.

---

## 12. Configuration structure 0x2000149C and flash

Revision 3 (2 Dec 2026), source: Ghidra decompilation (`decompiled/c/ld2410s_fw_v1.1.1.c`) and the disassembler.

### 12.1. Layout (0x5C = 92 B, 23 words)

| Offset | Address | Type | Content | Written by |
|---|---|---|---|---|
| +0x00 | 0x2000149C | u8[16] | thresholds of state 0 (trigger) | 0x72, calibration |
| +0x10 | 0x200014AC | u8[16] | thresholds of state 1 (check) | 0x74, calibration |
| +0x20 | 0x200014BC | u8[16] | thresholds of state 2 (hold) | 0x76, calibration |
| +0x30 | 0x200014CC | u8[16] | thresholds of state 3 (countdown) | 0x78, calibration |
| +0x40 | 0x200014DC | u8 | p6: no-presence time (s) | 0x70 |
| +0x41 | 0x200014DD | u8 | p7: duration of state 3 (×4 frames) | 0x70 |
| +0x42 | 0x200014DE | u8 | p5: farthest gate | 0x70 |
| +0x43 | 0x200014DF | u8 | p1: range extension in state 0 (gates) | 0x70 |
| +0x44 | 0x200014E0 | u8 | p10: nearest gate | 0x70 |
| +0x48 | 0x200014E4 | u32 | p11: measurement rate in state 0 (×0.1 Hz), "response speed" | 0x70 |
| +0x4C | 0x200014E8 | u32 | p12: distance report rate (×0.1 Hz) | 0x70 |
| +0x50 | 0x200014EC | u16 | p2: measurement rate in state 2 (×0.1 Hz) | 0x70 |
| +0x54 | 0x200014F0 | u8 | p3: factor for array 0x72 (dB) | 0x70, 0x09 |
| +0x55 | 0x200014F1 | u8 | p4: factor for array 0x74 (dB) | 0x70 |
| +0x56 | 0x200014F2 | u8 | p8: factor for array 0x76 (dB) | 0x70, 0x09 |
| +0x57 | 0x200014F3 | u8 | p9: factor for array 0x78 (dB) | 0x70 |
| +0x58 | 0x200014F4 | u16 | p13: calibration duration (s) | 0x70, 0x09 |

`pN` is the parameter word of command 0x70/0x71 ([12.2](#122-parameters-of-command-0x70-write--0x71-read)).

### 12.2. Parameters of command 0x70 (write) / 0x71 (read)

Handler 0x08003BC4 (write) and 0x0800468C (read). The values are u8 except p11, p12 (u32) and p2, p13 (u16 in the
structure). An unknown parameter word returns an error (status 1) and stops processing the rest of the frame.

| p | In the PDF | Meaning (from the code) | Factory | How it is used |
|---|---|---|---|---|
| 0 | no | **State lock (test).** A value 0x10–0x13 locks detection in state 0–3; the state machine then does not run. A value whose upper nibble is 0 returns to normal operation (0). Reading 0x71 p0 returns the **current state** (`g_cfg[0]`). | 0 | `g_cfg[0]`, 0x200000D8 |
| 1 | no | Number of gates looked at in state 0 **beyond** the farthest gate (`maxGate = p5 + p1`, at most 16; for p5 < 3 it is `p5 + 1`). | 4 | 0x0800BED8, 0x0800C830 |
| 2 | yes ("status reporting frequency") | Measurement and report rate in state 2 (presence), in 0.1 Hz. | 40 (4 Hz) | period in state 2 |
| 3 | no | Trigger factor: dB that calibration adds to the measured maximum for array 0x72. | 2 | 0x080052EC |
| 4 | no | Factor for array 0x74. | 2 | 0x080052EC |
| 5 | yes | Farthest gate (1–16). If it is ≤ p10, the firmware corrects it to p10 + 1. No upper limit (revision 5). | 12 | `maxGate` |
| 6 | yes ("unmanned delay") | No-presence time, in seconds (base for the hold timer, [16.3](#163-state-machine-0x0800c9dc--0x0800c830)). | 40 | 0x0800E154 |
| 7 | no | Duration of state 3 in units of 4 frames (`p7 × 4` frames); the same value is used as the reset period in calibration. | 6 | 0x0800C9DC |
| 8 | no | Retention (hold) factor: dB that calibration adds for array 0x76. | 1 | 0x080052EC |
| 9 | no | Factor for array 0x78. | 1 | 0x080052EC |
| 10 (0x0A) | yes | Nearest gate (0–16). If p5 ≤ p10, p5 = p10 + 1 (for p10 = 16: p10 = 15, p5 = 16). No upper limit; in 0x70 write p10 before p5 ([9.5](#95-other-command-defects-revision-5)). | 0 | `minGate` |
| 11 (0x0B) | yes ("response speed" 5/10) | Measurement rate in state 0 (empty room), in 0.1 Hz: 5 = 0.5 Hz ("normal"), 10 = 1 Hz ("fast"). | 5 | period in state 0 |
| 12 (0x0C) | yes ("distance reporting frequency") | Frequency in 0.1 Hz used to turn the time p6 into a number of hold timer frames; also the ratio `p2 / p12` in the loop 0x080067B4. | 5 | [16.3](#163-state-machine-0x0800c9dc--0x0800c830) |
| 13 (0x0D) | no | Calibration duration in seconds (`p13 × 4` frames). | 120 | 0x080052EC |

**Frequency → period.** `float_to_u16_scaled` (0x0800C144): `idx = (u8)((v/10 − 0.5) × 2)`, and the period =
table 0x20000130 `[512, 256, 170, 128, 102, 85, 73, 64, 56, 51, 47, 43, 39, 37, 35, 34]` (`512/(idx+1)`), in
ticks of 1/256 s. For example 0.5 Hz → 512 ticks = 2 s, 4 Hz → 64 = 0.25 s. States 1 and 3 and calibration have a
fixed period 0x3D = 61 ticks ≈ 0.238 s (≈ 4.2 Hz). A value outside 5–80 gives an index outside the table (there is
no check).

### 12.3. Flash and boot order

- Main loop 0x0800DEAC: `config_init` (0x080043F4) → `load_default_thresholds` (0x0800AD44) → load SN
  (0x080051E4) → radar setup (0x080055E0, 0x0800E1B0) → endless loop (`uart_rx_poll`, frame processing).
- `load_default_thresholds`: if the word at 0x0800F800 = 0xFFFFFFFF (empty flash), it copies the factory arrays
  ([11.1](#111-built-in-factory-thresholds)) and parameters ([12.2](#122-parameters-of-command-0x70-write--0x71-read))
  and saves them right away (`0x08003988(&cfg, 0x5C)`); otherwise it copies 23 words from 0x0800F804 (0x08003948).
  Then `0x0800BED8(0)` builds `cfg` for state 0 and sets the output mode to 0 (`0x0800C798(0)`, minimal).
- Saving (0x0800529C): erases **7 pages × 128 B from 0x0800F800** (0x0800B738), writes the length word (0x5C) at
  0x0800F800 and 23 words at 0x0800F804 (0x0800B79C). The erase happens on **every** command 0x70–0x78, even when
  the value does not change, so the host should write only real changes (flash wear).
- Reading 0x71/0x73/0x75/0x77/0x79 returns the values **from flash** (a copy on the stack), not from RAM. Since a
  write is saved right away, the difference is not visible in normal operation.
- The serial number has its own page 0x0800FB80 (length) / 0x0800FB84 (8 B); the factory SN is `ICL_LP` + 2 zeros.

### 12.4. Working structure `cfg` (0x200000D8, 10 B)

It is built by `0x0800BED8` (at boot and on `0xFE`) and by `0x0800C830` (on every state change). A copy of the state
from the start of the frame is at 0x200000E2 (10 B).

| Offset | Content |
|---|---|
| +0 u8 | detection state 0–3 (or 0x10–0x13 when locked, p0) |
| +2 u16 | measurement period in ticks of 1/256 s ([12.2](#122-parameters-of-command-0x70-write--0x71-read)) |
| +4 u16 | N, number of chirps per frame: 1 in states 0 and 2, 4 in states 1 and 3 |
| +6 u16 | `maxGate` (exclusive): state 0 `p5 + p1` (at most 16), other states `p5` |
| +8 u16 | `minGate` = p10 |

---

## 13. Per-gate threshold commands 0x72, 0x74, 0x76, 0x78

### 13.1. Format

All four commands share handler 0x08003BC4, and the reads 0x73/0x75/0x77/0x79 share handler 0x0800468C. The
condition is config mode (0xFF) and length ≥ 8.

```
write:    FD FC FB FA | len | cmd u16 | { gate u16 | threshold u32 } × N | 04 03 02 01
          N = (len − 2) / 6, the threshold is stored as u8 (the upper 3 bytes are ignored)
read:     FD FC FB FA | len | cmd u16 | { gate u16 } × N | 04 03 02 01
read ACK: status u16 | { threshold u32 } × N
```

- A gate ≥ 16 is **silently skipped** (no error); on a read 0 is returned for it.
- The value is not checked (any u8, in dB).
- After the loop the whole structure is saved to flash ([12.3](#123-flash-and-boot-order)), even if no gate was valid.
- Example, write of 16 thresholds into array 0x72 (made-up values 48, 42, …), 108 B in total, which is the longest
  frame (see lockup, [section 10](#10-lockup-analysis-and-recovery)):
  ```
  FD FC FB FA 62 00 72 00  00 00 30 00 00 00  01 00 2A 00 00 00 ... 0F 00 1F 00 00 00  04 03 02 01
  ```

### 13.2. Where it is written and when it takes effect

| Command | Array | State in which it is active | Calibration computes it from |
|---|---|---|---|
| 0x72 / 0x73 | 0x2000149C | 0 – empty, waiting for the first movement | maximum energy of one chirp (k = 3) + p3 |
| 0x74 / 0x75 | 0x200014AC | 1 – candidate check | maximum of the 3-chirp average (k = 3) + p4 |
| 0x76 / 0x77 | 0x200014BC | 2 – presence (hold) | maximum energy of one chirp (k = 3) + p8 |
| 0x78 / 0x79 | 0x200014CC | 3 – countdown to absence | maximum of the 16-frame average (k = 6) + p9 |

(`k` is the MTI constant, [14.2](#142-processing-0x08003a00--coherent_average-0x0800af80).)

The active array is a copy at **0x20000D3C** (`g_active_thresholds`), and only detection reads it. It is copied:

- on every state change (`0x0800C830`), from the array of that state, without correction;
- on `0xFE` and at boot (`0x0800BED8` → `0x0800E000`), from the array of the current state; then, if the farthest
  gate p5 < 3 (short range), **6 dB in state 1** and **5 dB in states 2 and 3** are subtracted from gates 0–5 (state 0
  has no correction). This correction is lost at the first state change, because `0x0800C830` copies the array
  without it. Since `0xFE` and boot outside the locked states always build state 0
  ([9.5](#95-other-command-defects-revision-5)), in practice the correction works only in the locked states
  0x11–0x13 (p0) (revision 5, [protocol 5.3](LD2410S-protocol-v1.1.1.md#53-nearest-and-farthest-gate)).

So **a threshold write takes effect only after `0xFE`** (or when detection next enters that state), but it is saved to
flash right away.

### 13.3. Effect on measurement

- A gate counts as a target when `20·log10(E + 0.001) ≥ threshold[gate]` ([14.3](#143-report)). A higher threshold
  makes that gate less sensitive, and a lower one makes it more sensitive (and increases false triggers).
- **0x72** sets how strong a movement must be to "wake" the sensor from the empty state. `p1` gates beyond the
  farthest gate are also checked.
- **0x74** decides whether a candidate is confirmed (state 1, ~5.7 s, 4 chirps). A 0x74 that is too low turns any
  noise from state 0 into presence; one that is too high sends the sensor back to state 0 even though someone is there.
- **0x76** sets how long presence is **held**: every frame above 0x76 renews the hold timer. From the factory it is
  0–3 dB lower than 0x72 (gate 0: 45 against 48 dB, gates 5–15: 28 against 31 dB).
- **0x78** decides whether a still person (breathing) brings the sensor back from the countdown to presence. It is
  applied to the energy averaged over up to 16 frames and only to gates below 8
  ([16.2](#162-detection-per-state-detect_target-0x0800cdbc)), with the extra condition `E ≥ 10` (20 dB).

---

## 14. Energy generation and reporting

### 14.1. Acquisition

- The radar sends frames per chirp over SPI. For each chirp, `0x0800D230` takes 16 bins of 4 B from the receive
  buffer (after a 4 B header): I and Q as **big-endian int16**, and writes them to 0x2000099C + chirp × 64.
- `0x0800AE90` counts the chirps; a frame is complete when chirp `N − 1` arrives (N = 1 in states 0/2, 4 in states
  1/3). A chirp that arrives out of order resets the counter.

### 14.2. Processing (`0x08003A00` → `coherent_average` 0x0800AF80)

1. **MTI static background removal** (0x0800D8A8), for each bin, I and Q separately:
   `bg = x/2^k + bg·(2^k − 1)/2^k`, `y = (int16)(x − bg)`. **k = 3** (α = 1/8) in states 0, 1, 2; **k = 6**
   (α = 1/64) in state 3. Background at 0x20000EDC.
2. **Background reset** (flag 0x20001649) on every state change, on `0xFE` and in the locked state 0x13 every
   `p7×4` frames. The first chirp after a reset only sets `bg = x` and gives output 0.
3. **Chirp 0 is skipped** in states 1 and 3 (skip = 1), so chirps 1–3 are averaged:
   `C[i] = Σ y_k[i] / (N − skip)` (0x20001270).
4. **Amplitude** `E[i] = sqrt(re² + im²)` (`arm_cmplx_mag_f32`, in `detect_target`) → 0x200012F0.

Consequences visible in the report:
- **All gates are 0** in the first frame after every state change in states 0 and 2 (N = 1, the only chirp is the
  one after the reset), and in states 1 and 3 the first frame is weaker (one of the 3 averaged chirps is 0). This
  explains the occasional zero energies (see [min-max.md](../min-max.md), "energy 0 dB is not valid").
- In state 0 the background is updated only once per frame, at 0.5 Hz, so the time constant is ~8 frames ≈ 16 s.
  A slow movement is gradually "absorbed" into the background.
- `E` is an amplitude in ADC units after MTI; it is not a calibrated physical quantity.

### 14.3. Report

- `copy_to_output_and_distance` (0x080070E4) copies `E` to 0x20000C94 (output +8). **In state 3** the
  **16-frame average** 0x20000288 is sent instead of the current energy (except in the frame in which state 3 was just
  entered from state 2).
- `build_report_frame` (0x08006D20): `u32 = (uint32)(E × 100)` (truncation, `__aeabi_f2uiz`), little-endian, for
  all 16 gates, regardless of the min/max gate.
- Every processed frame is sent: the report rate is the measurement rate of the current state
  ([12.2](#122-parameters-of-command-0x70-write--0x71-read)): 0.5 Hz when empty, ~4.2 Hz in states 1 and 3, p2
  (factory 4 Hz) in state 2. In state 2 the loop 0x080067B4 wakes the MCU at rate p2, but it processes a new radar
  frame only on every `p2/p12`-th wake-up (integer division, factory 8); in between it sends the last report from the
  TX buffer again (revision 5, [protocol 3.9](LD2410S-protocol-v1.1.1.md#39-report-rate)). So from the factory 7 of 8
  reports in state 2 are a copy of the previous one. Consequence for hold: [16.3](#163-state-machine-0x0800c9dc--0x0800c830).
- Host: `E = v/100`, `dB = 20·log10(E + 0.001)` is **the same** quantity the firmware compares with the thresholds.
  `v = 0` gives −60 dB, and `v ≤ 100` (E ≤ 1) gives ≤ 0 dB.
- The report switch 0x7A (handler 0x08004D78, payload `00 00 | type u16`) sets the type at 0x20000CD4:
  0 minimal, 1 standard, 2 engineering (89 B, [17.2](#172-report-type-2-len-89-engineering--layout)), 3 starts
  calibration with the saved factors on `0xFE`. The type is not stored in flash.

---

## 15. Calibration (auto-threshold 0x09)

### 15.1. Start

1. `0xFF` → `0x09` with `trigger factor u16 | retention factor u16 | scan time u16 (s)`, length exactly 8.
   Handler 0x08004D78 writes p3 = trigger factor, p8 = retention factor, p13 = time and report type = 3.
   (The factors p4 and p9 for arrays 0x74 and 0x78 keep their saved values; they change only through 0x70.)
2. `0xFE` (0x08004EC4): since the type is 3, it calls `0x0800BB38`: clears the buffers and the counter 0x20000DDA,
   loads the radar configuration for 4 chirps (`0x080055E0(3)`). From then on every radar frame goes to `0x080039A8`
   instead of detection.

### 15.2. Frame processing (0x080039A8)

The frame period is fixed at 0x3D (≈ 0.238 s). For each frame:

- `0x0800B80C`: chirp 0 through MTI k = 3 (separate background, 0x0800DC8C) → `E_A` (as in states 0/2); chirps 1–3
  through MTI k = 3 (0x0800D6B4) → average → `E_C` (as in state 1); chirps 1–3 through MTI k = 6 (0x0800DA9C) →
  average → `E_B1` (as in state 3). Every `p7×4` frames the k = 6 background and the average history are reset (as
  the duration of state 3).
- `0x08007588`: after 8 warm-up frames, `E_B1` goes into a 16-frame history, and `E_B = Σ/16` (as detection in
  state 3).
- `0x080052EC`: from the 24th frame on (0x080039A8 increments the counter before the `> 23` check; revision 5, earlier
  wrongly "from the 25th"), the maximum per gate is kept: `max_A` (0x2000095C), `max_B` (0x2000091C), `max_C`
  (0x200008DC). Every frame sends a type 3 report with the progress.

### 15.3. Progress (report type 3)

```
F4 F3 F2 F1 | 03 00 | 03 | progress u16 | F8 F7 F6 F5
progress = (int)(frame_counter / (p13 × 4) × 100)      → 0..100 (%)
```

The firmware counts 4 frames per second, but the real period is ~4.2/s, so the scan takes ~95 % of the set time
(120 s → ~114 s).

### 15.4. Threshold calculation (when counter ≥ p13 × 4)

For each gate `g`:

```
dB(x) = (int)(20·log10(x + 0.001) + 0.5)       // rounding
if max ≤ 1.0:  max = 100 + rand() % 10         // empty gate → ~40–41 dB
threshold_0x72[g] = dB(max_A[g]) + p3   (trigger factor, factory 2)
threshold_0x76[g] = dB(max_A[g]) + p8   (retention factor, factory 1)
threshold_0x74[g] = dB(max_C[g]) + p4   (factory 2)
threshold_0x78[g] = dB(max_B[g]) + p9   (factory 1)
```

Then it saves the structure to flash, waits ~10 units and **resets the MCU** (0x080084E8 → SYSRESETREQ 0x0800B4D0).

Consequences for the host:
- The threshold is "the strongest energy seen during the scan + factor". If someone moved during the scan, the
  thresholds of those gates will be too high. The room must be empty.
- Gates with no energy at all (max ≤ 1, that is raw ≤ 100) get **~40–41 dB + factor**, at random, not a low value.
- After calibration the device restarts: the output goes back to minimal, config mode is off, and the host must turn
  the standard output on again if it uses it. The end of calibration shows as the last type 3 frame (~100 %),
  followed by a break in the reports.

---

## 16. Presence detection and distance calculation

### 16.1. Processing a frame (0x08003A00)

For each complete radar frame: `coherent_average` → copy of `cfg` to 0x200000E2 → `detect_target` (returns
`{detected u16, gate u16}`) → if the state is not locked (p0): state machine `0x0800C9DC` and applying the new state
`0x0800C830` → radar configuration for the state (`0x080055E0`) → `copy_to_output_and_distance` → report.

### 16.2. Detection per state (`detect_target` 0x0800CDBC)

| State | Gates | Target condition |
|---|---|---|
| 0, 2 (0x0800B4EC) | `minGate .. maxGate−1`, the first one that matches | `dB(E[g]) ≥ threshold[g]` and a local maximum: `E[g] ≥ E[g−1]` and `E[g] ≥ E[g+1]`; at `minGate` only the right neighbor, at `maxGate−1` only the left one |
| 1 (`case` 0x0800CE04) | **all 16**, the first one that matches | `dB(E[g]) ≥ threshold[g]`, no neighbors and no min/max gate |
| 3 (`case` 0x0800CE74) | `minGate .. min(maxGate, 8)−1` | no detection in the first 8 frames after entry; then `Ē = Σ(last ≤16 frames)/16`, condition `dB(Ē[g]) ≥ threshold[g]`, local maximum as above and `Ē[g] ≥ 10` |

In state 3 the sum is divided by 16 even when the history holds fewer than 16 frames, so the average rises slowly:
after the warm-up it takes a few frames to reach the threshold.

### 16.3. State machine (0x0800C9DC + 0x0800C830)

```
                 target (any gate)                target at gate < p5, in the first 23 frames
  ┌─────────┐ ─────────────────────────▶ ┌─────────┐ ──────────────────────────────▶ ┌─────────┐
  │ 0 EMPTY │                            │ 1 CHECK │                                 │2 PRESENT│◀─┐ target: timer = T
  │ N=1     │ ◀───────────────────────── │ N=4     │                                 │ N=1     │──┘
  │ p11 Hz  │  24th frame with no target │ 4.2 Hz  │                                 │ p2 Hz   │
  └─────────┘  (or target ≥ p5)          └─────────┘                                 └─────────┘
       ▲                                                                                │ timer = 0
       │                   p7×4 frames with no target ┌──────────────┐  target          │
       └───────────────────────────────────────────── │ 3 COUNTDOWN  │ ───────▶ 2 ◀────┘
                                                      │ N=4, 4.2 Hz  │  (report "3")
                                                      └──────────────┘
```

| State | Thresholds | N, MTI k | Period | Transition |
|---|---|---|---|---|
| 0 empty | 0x72 | 1, k = 3 | p11 (factory 0.5 Hz = 2 s) | target → 1 |
| 1 check | 0x74 | 4 (skip 1), k = 3 | 0x3D ≈ 0.238 s | counter up to 24; target at gate < p5 while counter < 24 → 2; counter = 24 and (no target or gate ≥ p5) → 0 |
| 2 presence | 0x76 | 1, k = 3 | p2 (factory 4 Hz) | target → timer = T; no target → timer−1, at 0 → 3 |
| 3 countdown | 0x78 | 4 (skip 1), k = 6 | 0x3D | target → 2 (flag 0x20000C09 = 1); `p7×4` frames with no target → 0 |

- **Hold timer** T (0x20000C0A) = `p6 × p12/10` frames (0x0800E154; at least 1, and 0 when p6 = 0). Factory:
  40 s × 0.5 Hz = **20 frames**. In state 2 the MCU wakes at rate p2 (4 Hz), but the loop 0x080067B4 processes a new
  radar frame only on every `p2/p12`-th wake-up ([14.3](#143-report)). **Conclusion from the code, not measured on a
  device** (revision 5, [protocol 5.5](LD2410S-protocol-v1.1.1.md#55-state-machine)): the real frame rate in state 2
  is p12 (factory 0.5 Hz), so 20 frames last ≈ 40 s = p6, and from the last movement to "nobody" it takes ≈ p6 + the
  duration of state 3 (≈ 5.7 s). If p2 is not a whole multiple of p12, a frame lasts `⌊p2/p12⌋` periods and hold is
  shorter than p6; for p12 > p2 the ratio is 0 and the firmware divides by zero (behavior not checked). Measure it
  with report type 2 (timer T and the state 3 counter, [17.2](#172-report-type-2-len-89-engineering--layout)).
- **State 3** lasts `p7 × 4` frames (factory 24 ≈ 5.7 s); in the first 8 (~1.9 s) it cannot detect.
- Edge case in state 1: once the counter reaches 24, a target no longer leads to state 2. The sensor stays in state 1
  as long as there is a target, and goes back to 0 on the first frame without one.
- An unknown state (> 3 and not locked) prints `"========= Error State ========="` and stops the firmware
  (endless loop; there is no watchdog).

### 16.4. Reported state and pin OT2

The report does not send the internal state directly (0x080070E4, end):

| Internal state | Report | OT2 (GPIO 0x50000000, bit 2) |
|---|---|---|
| 0 | 0 (nobody) | low |
| 1 | 1 (nobody, check in progress) | low |
| 2 or 3, flag 0x20000C09 = 0 | 2 (presence) | high |
| 2 or 3, flag = 1 | 3 (presence, re-acquired from the countdown) | high |

The flag is set on the return 3 → 2 and cleared at the first target in state 2 or on entering state 0. **The
countdown (state 3) is not visible in the report**: 2 is sent then. Pin PA12 (GPIO bit 12, 0x1000) goes high at the
start of radar frame processing (0x0800C804), stays high during the whole sleep between frames and goes low after
wake-up, before the radar registers are written again (0x0800C81E in 0x080067B4). It probably switches off or blocks
the ICL1112 while the MCU sleeps (a conclusion). Revision 5: earlier wrongly "an activity pin that goes low at the end
of frame processing".

### 16.5. Distance (0x080070E4)

- `raw` (output +2) = `gate × 70` cm, the detection gate (0 when there is no target).
- States 0 and 1: distance 0, the history is cleared.
- State 2, in the frame in which it was just entered from 1: `gate × 70` goes into the history (no interpolation).
- Otherwise, when there is a target, **parabolic peak interpolation** (0x0800AE20) over the output energies
  `y₋ = E[g−1]`, `y₀ = E[g]`, `y₊ = E[g+1]`:
  ```
  δ = (y₊ − y₋) / (2·(2·y₀ − y₋ − y₊))
  d = (g + δ) × 70 cm
  ```
  At `minGate` `y₋ = y₀`, at `maxGate−1` `y₊ = y₀`; for gate 0 at the edge `d = 35` cm. In state 3 the averaged
  energies are used.
- The value goes into the history of 10 × u16 (0x20001484, shift buffer, counter 0x200016CB), and
  `distance_average` (0x0800B1F0) is reported: n < 5 plain mean; n ≥ 5 sorting and the mean of the middle values
  (n = 10: the middle 6, the 2 smallest and 2 largest are dropped).
- When there is no target in state 2 or 3, the history does not change and the last averaged distance is repeated.
- If the history is empty in states 2/3 (this should not happen), the firmware prints a message and stops.
- Locked states (p0): 0x10 and 0x13 distance 0; the others `gate × 70` without interpolation; with no target the last
  value is repeated.

---

## 17. Decompiled functions

Source: Ghidra 12.2 headless (`tools/ghidra/Ld2410sDecompile.java`), output `decompiled/c/`: the application in
`ld2410s_fw_v1.1.1.c` (256 functions), library code in `startup.c`, `rt_aeabi.c`, `string.c`, `stdlib.c`, `stdio.c`,
`math.c`, `arm_math.c` (310 in total). Names and confidence: `tools/ghidra/function_names.tsv`. Constants and
comparisons were checked with the disassembler (`tools/fwdis.py`). The names in the table below come from this
analysis and can differ from the names in `function_names.tsv`; the address is the unique key.

### 17.1. Functions read in revision 3

| Address | Name (here) | Role |
|---|---|---|
| 0x0800DEAC | `main_loop` | init, then endless loop: 0x0800BBCC, `uart_rx_poll`, 0x080067B4 |
| 0x080043F4 | `config_init` | `load_default_thresholds`, SN, TX callback |
| 0x0800AD44 | `load_default_thresholds` | flash or factory values → 0x2000149C; `cfg` for state 0; output = minimal |
| 0x08005240 | `flash_cfg_header` | reads the word at 0x0800F800 (−1 = empty) |
| 0x08003948 | `flash_cfg_load` | 23 words from 0x0800F804 |
| 0x08003988 / 0x0800529C | `flash_cfg_save` | erases 7 pages from 0x0800F800, writes length and data |
| 0x0800B738 | `flash_erase_pages(addr, n)` | erases `n` pages of 128 B (address aligned to 128) |
| 0x0800B79C | `flash_write_words(addr, src, n)` | writes `n` words, limit 0x08010000 |
| 0x080051E4 / 0x08005254 | `sn_load` / `sn_save` | page 0x0800FB80, factory `ICL_LP` |
| 0x08003BC4 | `cmd_write_param_group` | 0x70 (p0–p13), 0x72/0x74/0x76/0x78 → arrays, save |
| 0x0800468C | `cmd_read_param_group` | 0x71 (p0 = live state), 0x73–0x79 from flash |
| 0x08004D78 | `cmd_0009_007A` | 0x7A: report type; 0x09: p3, p8, p13, type = 3 |
| 0x08004E48 / 0x08004EC4 | `cmd_enable_config` / `cmd_end_config` | 0xFE: calibration (type 3) or `cfg_apply` |
| 0x0800BED8 | `cfg_apply(state, load_radar)` | builds `cfg` ([12.4](#124-working-structure-cfg-0x200000d8-10-b)), active thresholds, processing reset |
| 0x0800E000 | `active_thresholds_for_state` | array per state + short-range correction ([13.2](#132-where-it-is-written-and-when-it-takes-effect)) |
| 0x0800C04C | `processing_reset` | hold timer, counters, buffer clear, MTI reset |
| 0x0800C144 | `freq_to_period` | 0.1 Hz → ticks of 1/256 s through table 0x20000130 |
| 0x0800C128 | `freq_to_hz` | `v / 10` |
| 0x0800E154 | `seconds_to_frames(s, hz)` | `max(1, (int)(s × hz))`, 0 for s = 0 |
| 0x08006014 | `on_radar_frame_complete` | type 3 → 0x080039A8, otherwise 0x08003A00 + send |
| 0x08003A00 | `process_frame` | [16.1](#161-processing-a-frame-0x08003a00) |
| 0x0800AE90 | `chirp_counter` | N per state, complete frame |
| 0x0800D230 | `store_chirp` | SPI bytes (BE int16 I/Q) → 0x2000099C |
| 0x0800AF80 | `coherent_average` | MTI (k = 3/6), skip, average |
| 0x0800D8A8 | `mti_clutter_removal(buf, k, reset)` | [14.2](#142-processing-0x08003a00--coherent_average-0x0800af80) |
| 0x0800DC8C / 0x0800D6B4 / 0x0800DA9C | calibration MTI variants (chirp 0 k = 3 / `mti_clutter_removal_k3` / `mti_clutter_removal_k6`, in parallel on the same chirp) | separate backgrounds (0x20000FDC / 0x2000105C / 0x20000F5C) |
| 0x0800CDBC | `detect_target` | [16.2](#162-detection-per-state-detect_target-0x0800cdbc) |
| 0x0800B4EC | `detect_local_max` | states 0 and 2 |
| 0x0800C9DC | `state_machine(det, gate)` | [16.3](#163-state-machine-0x0800c9dc--0x0800c830) |
| 0x0800C830 | `state_enter` | `cfg` parameters and active threshold for the new state |
| 0x080070E4 | `copy_to_output_and_distance` | energy to output, distance, reported state |
| 0x0800AE20 | `peak_interpolate(g, y0, y−, y+)` | [16.5](#165-distance-0x080070e4) |
| 0x0800C7B0 | `history_shift_push` | shift buffer |
| 0x0800B1F0 | `distance_average` | [16.5](#165-distance-0x080070e4) |
| 0x08006D20 | `build_report_frame` | types 0/1/2/3 |
| 0x0800BEB8 / 0x0800BEC8 | `ot2_low` / `ot2_high` | GPIO 0x50000000 bit 2 |
| 0x0800C804 / 0x0800C81E | `pa12_high` / `pa12_low` | PA12 (GPIO bit 12): high from frame processing through sleep, low after wake-up ([16.4](#164-reported-state-and-pin-ot2)) |
| 0x080039A8 | `calib_frame` | [15.2](#152-frame-processing-0x080039a8) |
| 0x0800BB38 | `calib_start` | [15.1](#151-start) |
| 0x0800B80C | `calib_collect` | three energies per frame |
| 0x08007588 | `calib_average` | 16-frame average |
| 0x080052EC | `calib_track_and_finish` | maxima, calculation, save, reset |
| 0x080084E8 → 0x0800B4D0 | `system_reset` | SYSRESETREQ |
| 0x08006744 | `iap_64_erase_and_reboot` | erases 0x0800F400 (1) and 0x0800F800 (7 pages), reset |
| 0x080055E0 / 0x0800E1B0 | `radar_load_config(state)` / `radar_send_config` | register tables 0x0800EDE0+0x0800F0B0 (states 0/2) or 0x0800EF48+0x0800F0D0 (1/3); for p5 < 3 it changes registers 0x77, 0x70, 0x6D, 0x2F |
| 0x080030BC / 0x080030D8 / 0x080030F4 | `fcmple` / `fcmplt` / `fcmpgt` | float comparisons |

The Ghidra script named the buffer 0x200002CC `g_autothr_history`. It is used both by state 3
([16.2](#162-detection-per-state-detect_target-0x0800cdbc)) and by calibration
([15.2](#152-frame-processing-0x080039a8)).

### 17.2. Report type 2 (len 89, engineering) – layout

`F4 F3 F2 F1 | 59 00 | 02 | state u8 | cfg[0] u8 (internal state) | distance u16 | raw u16 |` then:

| Field | Source |
|---|---|
| u8 | p5 farthest gate |
| u8 | p10 nearest gate |
| u16 | period of state 0 (from p11) |
| u16 | period from p12 |
| u16 | period of state 2 (from p2) |
| u16 | p6 no-presence time (s) |
| u16 | hold timer T, frames left (0x20000C0A) |
| u16 | p7 |
| u16 | state 3 counter (0x20000C0C) |
| u8, u8 | 0x20001623, flag 0x20000C09 |
| u32 × 16 | energies |

This type is the best tool to check [16.3](#163-state-machine-0x0800c9dc--0x0800c830) on a device (the timer and the
counters are visible live).

### 17.3. Unresolved

- The loop 0x080067B4 puts the MCU to sleep between frames; a byte received on the UART wakes it, and `uart_rx_poll`
  then, through 0x080065D4, stops the radar, enables config mode and sends an **unrequested ACK of command 0xFF**
  (`{3, 0x80}`). Consequence for the host: any byte sent to the sensor can switch it to config mode. Revision 5: the
  EXTI callback 0x08007F88 and the USART interrupt 0x0800D5B0 were also read; the frame that wakes the module is
  dropped ([10.5](#105-wake-up-parser-and-uart-revision-5)).
- The loop 0x080067B4 in state 2 when `p2 ≠ p12`: the code shows that a new radar frame is processed on every
  `p2/p12`-th wake-up, and in between the last report is repeated ([14.3](#143-report)). That the real frame rate is
  therefore p12 and that hold lasts ≈ p6 (40 s) is a conclusion ([16.3](#163-state-machine-0x0800c9dc--0x0800c830));
  measure it on a device.
- The meaning of the radar registers in the tables 0x0800EDE0/0x0800EF48/0x0800F0B0/0x0800F0D0.
- 0x20001623 in report type 2.

### 17.4. To check on a device

1. Persistence: 0x72 → switch the power off → 0x73 (the changed value is expected).
2. `0xFF` → `0x64` → factory values in 0x73/0x75/0x77/0x79 and 0x71.
3. Calibration: after 100 % the device restarts, the output is minimal; thresholds of empty gates ~41–42 dB.
4. Type 2: duration of hold (timer T) and of state 3 with the factory parameters.
5. Zero energies in the first frame after a state change.

> Everything in sections 12–17 is static analysis of V1.1.1; it was not tested on a device.
