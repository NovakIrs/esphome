# HLK-LD2410S – firmware V1.1.1 analysis

Static analysis of the official Hi-Link firmware `HLK-LD2410S(new_1.1.1).bin` (50 944 B), from the archive
`HLK-LD2410S-The introduction of Updating Firmware(V1.1.1).zip`, published by Hi-Link on 30 Sep 2025.

- Source: https://drive.google.com/drive/folders/1wC8KC-DaNavNbpeVouZ1HdiBzZ9YrAcg
- Analysis date: 1 Dec 2026
- Status: static analysis, compared with the official protocol V1.00. Points checked on a device are marked [HW];
  the module-level facts and all [HW] results are in [../ld2410s.md](../ld2410s.md).
- Revision 2 (1 Dec 2026): full analysis of the engineering commands (0x01/0x02/0x12 = SPI access to the radar; 0x74/0x78; IAP 0x60–0x65). Correction: a software reset DOES EXIST (0x64), see [9.4](#94-software-reset-0x64-and-the-calibration-reset).
- Revision 3 (2 Dec 2026): processes from the Ghidra decompilation, sections [12](#12-configuration-structure-0x2000149c-and-flash)–[17](#17-decompiled-functions): configuration and flash, the four per-state threshold arrays (0x72/0x74/0x76/0x78), energy, calibration 0x09, state machine and distance. Corrections: thresholds **are stored in flash** ([11.2](#112-persistence-in-flash)), 0x64 **erases the parameters** and restores factory values ([9.4](#94-software-reset-0x64-and-the-calibration-reset), [11.3](#113-recalibration-restore-methods-and-checks)), calibration ends with an MCU reset ([15.4](#154-threshold-calculation)).
- Revision 4: IAP command 0x61 only reads a flag word; 0x60/0x65/0x61/0x64 are the upgrade start sequence of the Hi-Link tool ([9.3](#93-iap-group-0x60-0x61-0x64-0x65-firmware-update-over-uart), [11.3](#113-recalibration-restore-methods-and-checks)).
- Revision 5 (2 Dec 2026): aligned with [ld2410s.md](../ld2410s.md); each point was checked in `decompiled/c/ld2410s_fw_v1.1.1.c` and the disassembly: record format of 0x01 and 0x12 and the 0x02 defect ([9.2](#92-engineering-commands-0x01-0x02-0x12--spi-access-to-the-radar-icl1112)); 0x65 does not set the ACK length ([9.3](#93-iap-group-0x60-0x61-0x64-0x65-firmware-update-over-uart)); new sections [9.5](#95-other-command-defects) and [10.5](#105-wake-up-parser-and-uart) with defects of the commands, wake-up, parser and UART; 0x20001648 is the wake flag ([10.1](#101-how-the-firmware-receives-bytes)); the farthest and nearest gates have no upper limit ([12.2](#122-parameters-of-command-0x70-write--0x71-read)); the short-range threshold correction works only in locked states ([13.2](#132-where-it-is-written-and-when-it-takes-effect)); calibration keeps maxima from the 24th frame ([15.2](#152-frame-processing-0x080039a8)); the 0x080067B4 loop and the hold time, as a conclusion ([14.3](#143-report), [16.3](#163-state-machine-0x0800c9dc--0x0800c830), [17.3](#173-unresolved)); PA12 ([16.4](#164-reported-state-and-pin-ot2)).
- 2 Dec 2026: the English and Serbian versions were merged into this single English document (sections 1–17).
- Revision 6 (3–4 Dec 2026): second pass over every claim against the disassembly, with the PY32F030 and Hi-Link
  documents, and checks on the test module with a probe firmware ([../hardware.md](../hardware.md), test history
  3–4 Dec 2026), and the decompiled Hi-Link tool ([../hlk-tool/](../hlk-tool/HLK-LD2410S-tool-analysis.md): meaning of
  the 0x60 and 0x61 values, the download sequence after 0x64). Corrections: one command table, IAP entries at its end ([2](#2-uart-protocol-115200-8n1-little-endian));
  frame path and PA12 ([3](#3-signal-processing-chain-from-radar-to-energy)); MTI runs per chirp; RX overflow mechanism
  ([10.2](#102-cause)); configuration mode is also entered by a wake-up ([9](#9-undocumented-engineering-commands-full-analysis));
  first configuration session after a restart times out at once ([9.5](#95-other-command-defects)); +0x50 is a u32
  ([12.1](#121-layout-0x5c--92-b-23-words)); no division fault ([16.3](#163-state-machine-0x0800c9dc--0x0800c830)); the
  state 1 window is 23 frames, the real frame periods and the LSI tick were measured; calibration timing and the
  empty-gate values ([15](#15-calibration-auto-threshold-0x09)); 0x64 is not a reset command
  ([9.4](#94-software-reset-0x64-and-the-calibration-reset)). New: [20](#20-consistency-assessment). Names follow
  [../ld2410s.md](../ld2410s.md): states clear / presence check / presence / absence check, arrays trigger / confirm /
  hold / still, parameters by name.

## 1. Hardware and memory layout

| Item | Value |
|---|---|
| Radar SoC | ICL1112 (Iclegend), delivers complex range bins |
| MCU | Puya **PY32F030K28** (ARM Cortex-M0+, Thumb), SWD on J1; firmware strings `PY32_SPI_Read_Regs Error`, 128 B flash pages, GPIO 0x50000000 |
| Application base | **0x08002C00** to 0x0800F2FF (50 944 B; the IAP bootloader, 0x2C00 B = 11 KB, sits before it) |
| Initial SP | 0x20001B98 = end of RW + ZI (7 064 B); the stack is the top of ZI; 0x20001B98–0x20001FFF (1 128 B) is unused. The first 0xC0 B of RW are zeros, kept for the vector table copy (VTOR = 0x20000000, 0x08003748; method of PY32 ANSA-1002) |
| Reset handler | 0x08002CD5 |
| Default handler | 0x08002CE7 (`b .`) |
| Compiler | ARM Compiler (scatter-load, compressed RW section), no optimization (-O0) |

**Scatter-load table** (at 0x0800F208):

| src | dst | size | function |
|---|---|---|---|
| 0x0800F228 (0xD8 B compressed) | 0x20000000 | 0x288 | 0x080036F0 (decompress) |
| (unused) | 0x20000288 | 0x1910 | 0x0800E262 (zero-init) |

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

Frame and ACK format, status codes: [../ld2410s.md](../ld2410s.md) §4.2. Header and tail constants are in RAM at
0x200000CE (`FD FC FB FA`) and 0x200000D2 (`04 03 02 01`). The parser (0x08004454) is an 11-state jump table
(0x080044A8); the frame payload buffer is 0x20000860 (`len ≤ 118`), the ACK TX buffer 0x200007E0 (128 B), the ACK data
buffer 0x200010E4 (256 B); after each ACK the dispatcher waits 100 ms (0x080043D0).

### Dispatcher table (RAM 0x20000150, 24 entries of 12 B, ended by 0xFFFF at 0x20000270)

| cmd | handler | Description | In the PDF |
|---|---|---|---|
| 0x00FF | 0x08004E49 | Enable configuration | yes |
| 0x00FE | 0x08004EC5 | End configuration | yes |
| 0x0000 | 0x08004D09 | Read firmware version | yes |
| 0x0010 | 0x08005149 | Write serial number | yes |
| 0x0011 | 0x08004C89 | Read serial number | yes |
| 0x0009 | 0x08004D79 | Auto-threshold | yes |
| 0x007A | 0x08004D79 | Switch output mode | yes |
| 0x0070 / 0x0072 / 0x0074 / 0x0076 / 0x0078 | 0x08003BC5 | Write parameters / trigger / confirm / hold / still | 0x74 and 0x78 are not |
| 0x0071 / 0x0073 / 0x0075 / 0x0077 / 0x0079 | 0x0800468D | Read param groups | 0x75 and 0x79 are not |
| 0x0001 | 0x08005029 | **undocumented** | no |
| 0x0002 | 0x08004B79 | **undocumented** | no |
| 0x0012 | 0x08004F25 | **undocumented** | no |

Entries 0–19 have the form `{u32 cmd, u32 handler, u32 0}`. Entries 20–23 (RAM 0x20000240) are the IAP commands and
keep the handler in the third word, `{u32 id, u32 0, u32 handler}`; the dispatcher calls them with (frame, len) only
(0x0800439E–0x080043B8), and they build their own ACK. The word after the terminator (0x2000027C = 1) is the HAL
tick frequency, not a table entry. 0x0011 also takes its own ACK path (0x08004394 → 0x08006C0C).

| id | handler |
|---|---|
| 0x60 | 0x08006641 |
| 0x61 | 0x0800668D |
| 0x64 | 0x08006745 |
| 0x65 | 0x080066ED |


### Report frames (frame builder: 0x08006D20, TX buffer: 0x2000164B)

The type is selected by function 0x0800775C (0 = minimal). The report formats (minimal, standard, engineering,
calibration progress) are in [../ld2410s.md](../ld2410s.md) §4.2; the engineering layout with RAM sources is in
[17.2](#172-report-type-2-len-89-engineering--layout).

## 3. Signal processing chain: from radar to energy

The main loop is 0x0800DEAC. Every radar packet goes through 0x08006014 to `process_frame` (0x08003A00). When
`chirp_counter` (0x0800AE90) reports the frame complete, 0x08003A3E calls 0x0800C804 (`pa12_high`: PA12 high, the
radar most likely off) and runs the steps below.

1. **Acquisition.** The radar SoC (ICL1112) delivers per chirp 16 complex range bins as int16 I/Q,
   64 B per chirp, into the buffer 0x2000099C + k·64. The MCU does **not** do an FFT.
2. **Static background removal (MTI)**, function 0x0800D8A8, called **once per chirp** (chirps `skip .. N−1`), all
   chirps sharing one background, separately for each bin and for both I and Q:
   ```
   bg = x / 2^k + bg · (2^k − 1) / 2^k      // exponential IIR, alpha = 1/2^k
   y  = (int16)(x − bg)                     // with the updated bg (load at 0x0800DA40); int16 store wraps
   ```
   On the first call (or when the reset flag 0x20001649 is set) only `bg = x` is done, and the output is 0.
   `k = 3` in states 0–2, `k = 6` in state 3; the background is reset on every state change
   ([14.2](#142-processing-0x08003a00--coherent_average-0x0800af80)).
   The background is stored at 0x20000EDC (16 × {float re, float im}). The result is copied back over the input chirp.
   An input that never changes gives exactly 0 (the update only divides by powers of two); this is why gate 0 energy
   was 0 in every report on the test module [HW]: the ICL1112 most likely sends a constant bin 0 (zero range).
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
5. **Copy to the output structure**, function 0x080070E4: `E` goes to 0x20000C8C + 8 + 4·i. In state 3 (except the
   frame in which it was entered from state 2) the 16-frame average 0x20000288 is copied instead.
6. **Sending** (0x08006D20): `uint32(E[i] · 100)`.

## 4. Target detection

Function 0x0800CDBC computes `E` (`arm_cmplx_mag_f32`) and then selects the logic by the detection state
`cfg[0] & 0x0F` in a `switch` (jump table 0x0800CDF6). Only states 0 and 2 call a separate function; states 1 and 3 are
`case` blocks inside 0x0800CDBC (0x0800CE04 and 0x0800CE74 are addresses of those blocks, not functions):

| State | Code | Logic |
|---|---|---|
| 0, 2 | function 0x0800B4EC | For gate `i = minGate .. maxGate−1`: `dB = 20·log10(E[i] + 0.001)`. The target is the **first** gate where `dB ≥ threshold[i]` **and** `E[i] ≥ E[i−1]`, `E[i] ≥ E[i+1]` (local maximum; at the edges only the inner neighbor is checked). |
| 1 | `case` at 0x0800CE04 | The first gate where `20·log10(E[i] + 0.001) ≥ threshold[i]`, without checking the neighbors. |
| 3 | `case` at 0x0800CE74 | Absence check (still person): 8 warm-up frames (0x2000126C ≤ 7), then each frame pushes `E` into a history of 16 frames × 16 gates at 0x200002CC (1 KB, counter 0x200002C8) with 0x0800C7B0; `Ē = Σ(last ≤ 16)/16` (constant 16.0 at 0x0800CEF8) into 0x20000288 (cleared at the start of every state 3 frame); target = first local maximum with `dB(Ē) ≥ still threshold` and `Ē ≥ 10` (0x41200000), gates nearest … min(farthest, 8) − 1 (`cmp #9` at 0x0800CF48). |

Details:
- `threshold[i]` is a u8 array at 0x20000D3C (in dB). It receives the array of the current detection state:
  0 → trigger 0x72, 1 → confirm 0x74, 2 → hold 0x76, 3 → still 0x78 (0x0800C830,
  [13.2](#132-where-it-is-written-and-when-it-takes-effect)).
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

Moved to [../ld2410s.md](../ld2410s.md) §2.3 (energy and dB).

## 6. Key RAM addresses

| Address | Content |
|---|---|
| 0x200000D8 | cfg (mode, N, maxGate, minGate, ...) |
| 0x200000E2 | backup copy of cfg |
| 0x200000C0 | `rand()` seed (0 at boot; `srand` is never called) |
| 0x20000130 | u16 period table (ticks of 1/256 s), [12.2](#122-parameters-of-command-0x70-write--0x71-read) |
| 0x20000150 | command dispatcher table (24 entries) |
| 0x20000240 | IAP entries 20–23 of the same table (0x65, 0x61, 0x60, 0x64) |
| 0x200007E0 | ACK TX buffer (128 B) |
| 0x20000860 | frame payload buffer of the parser (118 B), parser state at 0x200008D6 |
| 0x200008DC / 0x2000091C / 0x2000095C | calibration maxima max_C / max_B / max_A |
| 0x20000CD4 | report type (0x7A) |
| 0x20000DD8 | length of the last ACK |
| 0x20000DDA | calibration frame counter |
| 0x200010E0 | configuration mode flag |
| 0x200010E4 | ACK data buffer (256 B) |
| 0x2000149C | working configuration (thresholds and parameters, saved to flash) |
| 0x20001648 | UART wake flag |
| 0x20001708 / 0x20001788 | RX buffer (128 B) / its write index |
| 0x200011E4 | work buffer the RX block is copied to (128 B); 0x20001264 count, 0x20001268 ACK send function pointer |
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
[19](#19-open-questions-and-checks-on-a-device).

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
payload | 04 03 02 01`. **Every handler except 0x0000, 0xFE and 0xFF first checks the configuration mode flag
0x200010E0.** It is set by `0xFF` and by any wake-up (0x080065E8), and cleared by `0xFE` and by the timeout
(0x0800A7DC → 0x0800D69C), so the check only means "send `0xFF` first"; it is no protection.

### 9.1. Additional parameter groups (0x74/0x75, 0x78/0x79)

They share handlers with the documented thresholds: write 0x08003BC4 (with 0x72/0x76), read 0x0800468C (with
0x73/0x77). The write handler branches on the command word and writes into the configuration structure **0x2000149C**,
into different 16-byte subregions (`strb r0, [0x2000149C + offset]`), where the offset is derived from the command
word and the parameter word. 0x70 is special (it also writes cfg at 0x200000D8).

| cmd | handler | target |
|---|---|---|
| 0x0074 (w) / 0x0075 (r) | 0x08003BC4 / 0x0800468C | 0x200014AC (+0x10): confirm thresholds, state 1 (presence check) |
| 0x0078 (w) / 0x0079 (r) | 0x08003BC4 / 0x0800468C | 0x200014CC (+0x30): still thresholds, state 3 (absence check) |

The value format is the same as for 0x72/0x76: `(2B gate + 4B value) × N`. The offsets are 0x72 +0x00, 0x74 +0x10,
0x76 +0x20, 0x78 +0x30, and each array is the threshold of one detection state; see
[section 13](#13-per-gate-threshold-commands-0x72-0x74-0x76-0x78). [HW: 0x75/0x79 read the confirm and still arrays.]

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
| 0x0001 | 0x08005028 | **Register write with verification.** Payload: `sel u16 + {u8 reg, u8 padding, u16 value} × N`, `N=(len−4)/4` (revision 5; earlier wrongly "{u8 gate, u16 value}"). `sel << 1` is passed on as a "device address", which the SPI functions 0x0800ABC0/0x0800AB64 do not use; for `sel << 1 == 0x40` the empty function 0x0800BDD0 is also called. For each record: write through write_fn (0x0800DF38), a 10 ms pause, a read through read_fn (0x0800DF04) and a comparison (`value != read → status 1`, the loop goes on). A written register lasts only until the radar register table is written again: on `0xFE`, on a state change and after every wake-up (0x0800BED8, 0x080067B4). See [ld2410s.md §4.3.8](../ld2410s.md#438-engineering-commands). |
| 0x0002 | 0x08004B78 | **Bulk register read, broken in V1.1.1.** Payload: `sel u16 + {u8 reg, u8 padding} × N`, `N=(len−4)/2`, limit `N < 501`. The intent is an ACK with `N × u16`, but the handler writes the values starting at the address of the local variable at sp+0x28 (which holds the output buffer pointer), not into the buffer (disasm 0x08004BFE–0x08004C46). So the ACK carries N old words from 0x200010E4. Stack slots hit: i = 2–3 an unused length local (harmless), i = 4–5 the pointer to the input frame (sp+0x30; the next register number is then read through the corrupted pointer, so N ≥ 6 can already fault), i = 6–7 the status slot (written again afterwards), i = 8–9 saved r4, i = 10–11 the return address (sp+0x3C): N ≥ 11 a HardFault is expected. N ≤ 4 is harmless. Do not use. See [ld2410s.md §4.3.8](../ld2410s.md#438-engineering-commands). |
| 0x0012 | 0x08004F24 | **Write of 3 internal engineering parameters** (0x200016F0, 3×u16). Payload: `{u16 id, u32 value} × N`, `N=(len−2)/6`; the low 16 bits of the value go to 0x200016F0[id] for id 0, 1, 2 (revision 5; earlier wrongly "the sum of two bytes"). Any other id gives status 1, and the loop goes on. Not stored in flash. The only references to 0x200016F0 are in this handler, so the command has no visible effect. See [ld2410s.md §4.3.8](../ld2410s.md#438-engineering-commands). |

**Warning:** these commands write/read the radar chip registers directly. Wrong values can
disturb detection or calibration until the factory values are restored (see [section 11](#11-factory-reset-of-calibration-trigger-and-hold-thresholds)). Use them only with the
register specification from Hi-Link / Iclegend. Not tested.

### 9.3. IAP group 0x60, 0x61, 0x64, 0x65 (firmware update over UART)

The second table (0x20000240) holds the IAP commands (in-application programming). All of them build the ACK through 0x0800AC20
and work with the flash parameter/upgrade pages 0x0800F400 and 0x0800F800. The precondition `0x0800AF64`
is simply "config mode enabled" (0x200010E0).

| cmd | handler | Action |
|---|---|---|
| 0x60 | 0x08006640 | Running-code query: in config mode it returns an ACK with value 2, otherwise status 1 [HW: 2]. Hi-Link's tool reads the value as 1 BootLoader, 2 App0, 4 App1 ([../hlk-tool/HLK-LD2410S-tool-analysis.md](../hlk-tool/HLK-LD2410S-tool-analysis.md) §7.1), so the application always reports App0. Does not restart the configuration timeout [HW]. |
| 0x61 | 0x0800668C | **Only reads** the word at 0x0800F400 (0x0800751E) and returns bit 0 [HW: 1]. It writes nothing. The application never writes 0x0800F400, so the bootloader sets that word. Hi-Link's tool reads the u32 as a bit mask of the partitions offered for download (bit `n` = App`n`, [../hlk-tool/HLK-LD2410S-tool-analysis.md](../hlk-tool/HLK-LD2410S-tool-analysis.md) §7.1), so 1 = only App0. Does not restart the configuration timeout. |
| 0x64 | 0x08006744 | **Erase + reset.** If config mode is enabled: it **erases** flash 0x0800F400 (1 page) and the parameter flash at 0x0800F800 (7 pages × 128 B; revision 3, earlier wrongly "write of a 7-byte record"), then calls 0x0800B4BC, which does **SYSRESETREQ (SCB AIRCR = 0x05FA0004)** — the MCU restarts and does not return an ACK. If config mode is not enabled, it only returns the status. |
| 0x65 | 0x080066EC | Returns the word at 0x1FFF0E00 (0x080082E0), the first word of the **PY32 chip UID** (the "Device ID" on the Update Firmware page of the Hi-Link tool) [HW: 0x4150344C; Hi-Link's screenshots 0x41503430]. Stops the config-mode timer unconditionally (0x080066FE) and does not start it again, so config mode does not time out until `0xFE` or the next `0xFF` [HW]. Defect: the handler does not write the ACK length to 0x20000DD8, so the dispatcher sends as many bytes as the previous reply had (correct after 0xFF or 0x60, both 18 B) [HW: after a 54 B ACK, 54 B went out: the correct 18 B frame, 32 stale bytes and the old tail]. See [ld2410s.md §4.3.9](../ld2410s.md#439-firmware-update-iap). |

### 9.4. Software reset: 0x64 and the calibration reset

Function **0x0800B4BC** writes `0x05FA0004` to SCB AIRCR (SYSRESETREQ) and spins until the MCU restarts. It is called by
**IAP command 0x64** when config mode is enabled. A second AIRCR block (0x0800B4D0), reached through 0x080084E8 (only
caller 0x080055AA), ends every calibration ([15.4](#154-threshold-calculation)).

0x64 is **not a reset command**:
- Before the reset it **erases** the IAP flag page 0x0800F400 and the parameter flash 0x0800F800 (all thresholds and
  0x70 parameters). The flag page is what 0x61 reads (the running partition, [9.3](#93-iap-group-0x60-0x61-0x64-0x65-firmware-update-over-uart));
  what the bootloader (0x08000000–0x08002BFF, not in the image) does with an erased flag is unknown: it may start the
  application (which then loads and saves the factory values) or wait for a new image.
- The response (ACK) does not arrive because the MCU restarts.
- On a module that nobody can power-cycle it is **unsafe**; it was not tried. In the lock-up scenario
  ([section 10](#10-lockup-analysis-and-recovery)) it would not even be parsed.
- With a successful restart it costs two erase cycles of the settings pages (the erase and the factory save at boot).

For a reboot that keeps the settings, use a power cycle (the thresholds are in flash, [11.2](#112-persistence-in-flash)).

### 9.5. Other command defects

From [ld2410s.md §4.4](../ld2410s.md#44-firmware-limitations-the-host-must-respect), each point checked in the code:

- **An unknown command gets no ACK** (0x08004240): the dispatcher does not find the command word in its table and sends
  nothing. The host sees a timeout [HW].
- **The first configuration session after every restart times out at once.** `tim14_init` (0x0800D1B8) →
  `HAL_TIM_Base_Init` (0x0800A424) → `TIM_Base_SetConfig` (0x0800CCD4) ends with `TIM14->EGR = 1` (0x0800CD9C–A0),
  which sets the update flag UIF; nothing clears TIM14 SR afterwards (old HAL behaviour), and TIM14 stays stopped until
  the first configuration entry. `HAL_TIM_Base_Start_IT` (0x0800A4C4) and the stop function (0x0800A4FC) do not clear
  SR either, so the first start raises IRQ 19 at once → 0x0800A70E → `tim14_timeout_exit_config_mode` (0x0800A7CE):
  config mode off (0x0800A7DC), radar restarted. On the wake-up path (0x080065D4) the timer is restarted at
  0x080065F8/0x080065FC, before the ACK is built (0x08006616) and sent (0x0800662C), so the host still gets the ACK.
  The next radar frame is then processed normally, 0x080067B4 sees the sleep flag 0x20001498 and sleeps (it never
  checks 0x200010E0), and the next command wakes the module again [HW: twice after a calibration restart; the
  wake-up ACK was followed by a minimal report, and 0x11 sent 0.2 s later got a second wake-up ACK]. The interrupt
  handler clears UIF, so later sessions have the normal 3 s. Whether the PY32 TIM14 sets UIF on UG exactly like
  STM32 is not in the converted reference manual; the device behaviour agrees.
- **Several reports in one block.** `0xFE` restarts the radar (0x08006250) before its ACK, then the dispatcher waits
  100 ms (0x080043D0); the DMA keeps filling the ping-pong buffers (ready flags 0x200015C8[0..1]), and back in the
  main loop 0x0800BBCC and 0x08006294 handle every pending frame and send each report at once (0x08006070), without a
  pause [HW: two minimal reports in one block after `0xFE`]. The same can happen after any slow handler.
- **Early second frame after `0xFE`.** The MCU sleeps with WFI (0x0800855E); an interrupt already pending (the SPI1/DMA
  interrupt of a second radar packet, or TIM14) ends STOP mode at once, and the wake-up path does not check that the
  LPTIM period ran out. So the first state 0 frame after `0xFE` (blind, background reset) is followed ≈ 40 ms later by
  a second one [HW: 5 of 5 sessions]. Which interrupt it is was not settled.
- **The ACK shape depends on the value sent with 0xFF** (0x08004E48, 0x08006AA0): the value is kept in 0x20001620. If
  0xFF was sent without a value (`len` < 3: 0x20001620 = 0 and a 2-byte ACK `02 00 FF 01`) or with 0, all following ACKs
  have the old shape without the status word (`len = 2 + 2 × word_count`; 0x0000 then returns only major, minor,
  patch, 0x08004D56–6A; write ACKs carry nothing); 0x11 and the IAP commands are the exception, as they build their
  own ACK. The wake-up path sets 0x20001620 = 1 (0x0800660A) [HW: all of this]. The host should send 0xFF with `01 00`.
  See [ld2410s.md §4.2.1](../ld2410s.md#421-command-and-ack).
- **0x71–0x79 with 22 or more words** (disasm 0x0800468C): the reply buffer is 80 B at sp+0x28 and the word counter is at
  sp+0x7C; the 21st value hits a temporary at sp+0x78 (harmless), the 22nd the u8 counter, and then
  `memcpy(0x200010E4, sp+0x28, counter × 2)` can run past the 256 B ACK data buffer (0x08004B4E–5C). The result is a
  wrong ACK or a corrupted stack. Send at most 16 words per request.
- **0x70: write the nearest gate (0x0A) before the farthest gate (0x05)** (0x08003D82–0x08003DFA,
  0x08003EDE–0x08003F2C): every write of one is checked against the current value of the other. The official example
  writes the farthest gate first, which gives a wrong result when the range gets smaller (from 8–12 to 2–6: the
  farthest gate is first corrected to 9 and stays there) [HW: 2–9]. Neither has an upper limit
  ([12.2](#122-parameters-of-command-0x70-write--0x71-read)).
- **In normal operation 0xFE puts detection back to state 0** (0x08004EC4 → 0x0800BED8): when the state is not
  locked (state lock 0x00; 0x0800BEF2–FA keep a locked state), `cfg_apply` builds the state 0 config and clears the
  history, distance and hold timer [HW]. After every config session the report briefly shows "nobody" (and OT2 goes
  low) until detection goes through 0 → 1 → 2 again.
- **Configuration timeout restart.** The 3 s timer is restarted (0x0800D1F0) by 0x0000, 0x01, 0x02, 0x10, 0x11, 0x12,
  0x70–0x79, 0x7A/0x09, and by 0xFF (stop + start); not by 0x60 and 0x61, nor by frames rejected before the call
  (0x70–0x78 len ≤ 7, 0x71–0x79 len ≤ 3) [HW: 0x60 does not restart it].
- **0x10 accepts length 0** (0x08005186: only `len ≥ 33` is rejected) and writes an empty serial number; it copies
  `len` bytes from the frame without checking the frame length. The serial page stores 8 words (32 B) at 0x0800FB84.
- **0x7A** stores only the low byte of the type (0x08004DBE–D8) and does not check the frame length.

---

## 10. Lockup analysis and recovery

Symptom: the LD2410S sometimes stops responding to commands until it is physically reset (power).
The analysis of the RX path reveals a likely cause.

### 10.1. How the firmware receives bytes

- **USART IRQ** (vector 0xB0 → 0x0800D5B0):
  ```c
  if (wake_flag /*0x20001648*/ != 0)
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
- **Main loop** (0x0800DED2 → feeder 0x0800440C): if the wake flag 0x20001648 (set by the EXTI callback 0x08007F88) is
  set, it clears it (0x0800D6A8) and enters config mode through 0x080065D4 ([10.5](#105-wake-up-parser-and-uart));
  otherwise, on an IDLE event (flag 0x200016FC, set after ≥ 11 SysTick ticks of 1 ms without a byte, 0x0800D3AC
  from the SysTick handler 0x0800CC40) it "swaps" the buffer (0x0800A854): it records `count` and resets the index to
  0; 0x0800DEE0 copies `count` bytes to the work buffer 0x200011E4 **without a limit**, and the parser (0x08004454)
  processes them.

### 10.2. Cause

1. **The RX buffer is 128 B** (0x20001708), and **the write index (0x20001788) sits exactly 128 B above it.**
2. **The ISR has no bounds check** on `idx`. The index grows without limit until an IDLE pause arrives that
   triggers the buffer "swap".
3. If the host sends **more than 128 bytes without an IDLE pause** (glued frames, line noise, stuck TX), the ISR
   increments the index **before** the store (0x0800A888–0x0800A890), so byte 129 (index 128) is stored on the low
   byte of the index itself: the index jumps to the **value of byte 129** (+1 for the next byte), and the following
   bytes go to `buf[value…]`, possibly over 0x2000178C/0x20001790 and the rest of the RX state.
4. At the next IDLE pause 0x0800A854 resets the index to 0, and 0x0800DEE0 copies `count` bytes into the 128 B work
   buffer 0x200011E4 **with no bound**. Right after it are `count` (0x20001264) and the pointer of the ACK send
   function (0x20001268, set once by 0x0800BE38, called with `blx` at 0x080043CE and 0x0800662C). A block of up to
   132 B only gives garbage, and the receiver recovers. A block of 133 B or more overwrites the send-function pointer
   (with 0 from 0x2000178C or with bytes of the burst), and the next ACK or wake-up ACK jumps there: HardFault.
5. **There is no watchdog** (no literal reference to IWDG 0x40003000, WWDG 0x40002C00 or the keys 0xCCCC/0xAAAA) and
   the HardFault vector (0x0800AB39) is an empty `bx lr`, so a fault loops forever: only a power cycle helps.

So whether a burst kills the module depends on its length and on its 129th byte; the outcome is not certain, as the
earlier text said. The longest frame a host needs is 108 B (16-gate threshold write); the parser accepts up to 128 B
(len 118, e.g. 0x70/0x72 with 19 records = 126 B, 0x02 with 57 registers = 128 B), which alone fills the buffer.

> Note: the parser's `len ≤ 118` check protects the frame payload buffer 0x20000860 (parser state at +0x76). The copy of
> the RX block into the work buffer 0x200011E4 has no limit.

### 10.3. How to avoid it and recover in software

Prevention and recovery on the host side: [../ld2410s.md](../ld2410s.md) §4.4 (L1, L12). 0x64 is not a recovery method: it erases the
settings and is part of the firmware update ([9.4](#94-software-reset-0x64-and-the-calibration-reset)).

**Fix in the firmware (for Hi-Link / if a custom build is made):**
- Add a bounds check in 0x0800A870: `if (idx < 128) buf[idx]=b; else overrun_flag=1;` and on overrun
  discard until IDLE.
- Enable IWDG, so that a possible desync recovers by itself.

### 10.4. Quick check of the hypothesis on a device

1. Normal state: send `Enable config` (0xFF), read the version (0x00), check the ACK.
2. Send a gapless burst of 129–132 B (the receiver should recover), then one of ≥ 133 B (the next ACK should crash
   the MCU).
3. Try `Enable config` again.

> **Unsafe** on a module that cannot be power-cycled; not run on the test module. Everything in this section is
> static analysis.

### 10.5. Wake-up, parser and UART

From [ld2410s.md §4.1.4](../ld2410s.md#414-configuration-mode), each point checked in the
code:

- **Wake-up loses the frame** (0x08007F88, 0x0800D5B0, 0x080065D4): outside config mode the MCU sleeps in STOP mode
  between frames, and the RX pin is set up as EXTI. The first edge sets the flag 0x20001648 and turns the UART back on;
  while the flag is set, the USART interrupt reads and drops the bytes, until the main loop reaches the feeder
  0x0800440C. So the frame that woke the module is lost, and so is a second frame in the same burst; a frame sent 50 ms
  later is answered [HW]. The main loop then (0x080065D4) enters config mode (0x080065E8), stops the radar, restarts
  the config timer, sets ACKs with status (0x20001620 = 1) and **sends an ACK for 0xFF by itself** (`{3, 0x80}`, length
  kept in a local, not in 0x20000DD8) [HW]. So the first command that is not 0xFF gets an ACK for 0xFF, not its own; the
  host should always start with 0xFF and wait for that ACK.
- **A frame with `len` = 0** (disasm 0x08004454, store at 0x080045A6–AA): the parser checks only `len < 0x77`, and it
  finds the end of the payload when the counter (u16, 0x200008D8) equals `len` after a byte is stored. With `len` = 0
  that never happens: the next 118 bytes go into 0x20000860 as payload, and the 119th byte lands on 0x200008D6, the
  parser's own state variable. If that byte is above 10, the next byte sends the parser back to state 0 (0x08004664),
  so the ~119 bytes and any frames in them are lost; a value 0–10 resumes parsing mid-frame. Not a lock-up by itself.
  Never send `len` = 0.
- **`printf` goes to the same UART** (`fputc` 0x0800DE80 → USART2): messages such as `========= Error State =========`,
  `PY32_SPI_Read_Regs Error` and `PY32_SPI_Write_Regs Error` reach the host as ASCII text, and after most of them the
  firmware stops in an endless loop. The host parser must skip bytes outside frames; after such text only a power
  cycle helps.
- **The module is silent for the first 3 s after power-up** (`board_init` 0x0800BAD8): `HAL_Delay(3000)` (0x0800BB0C)
  comes before the PA12/PA2 setup and `uart2_init` (0x0800D374), so the module neither receives nor sends and OT2 is not
  driven. The host should wait at least 3 s after power-up and after every restart (calibration, 0x64)
  [HW: 3.08 s after the 100 % calibration report].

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
| 0x74 (state 1, confirm) | 0x200014AC | 0 (0x200000F0) | 43 40 35 35 33 33 30 30 30 30 30 30 30 30 30 30 |
| 0x76 (state 2, hold) | 0x200014BC | 1 (0x20000100) | 45 42 36 33 32 28 28 28 28 28 28 28 28 28 28 28 |
| 0x78 (state 3, still) | 0x200014CC | 2 (0x20000110) | 42 38 29 28 28 25 25 25 25 25 25 25 25 25 25 25 |

These values differ from the examples in the PDF (50, 46, 34, … for trigger and 15/9 for hold), which are only an
illustration. In this firmware hold is **not relative**: it is an absolute threshold in dB, in the same format as
trigger.

### 11.2. Persistence in flash

> Revision 3: the earlier claim that the thresholds are only in RAM **is not correct**.

The whole working structure (0x2000149C, 0x5C bytes: four threshold arrays and the 0x70 parameters) is **stored in
flash** at 0x0800F804, with a header (length 0x5C) at 0x0800F800. It is saved right after **every**
0x70/0x72/0x74/0x76/0x78 command (except a 0x70 frame stopped by an unknown parameter word) and at the end of
auto-threshold; 0x09 itself writes only RAM. At boot it is loaded from flash; the factory values
are used only when the flash is empty (header 0xFFFFFFFF). Details:
[section 12](#12-configuration-structure-0x2000149c-and-flash).

Consequence: **a power cycle does NOT restore the factory thresholds.** The output mode (0x7A), on the other hand, is
not stored: after every boot the device sends minimal reports.

### 11.3. Recalibration, restore methods and checks

Moved to [../ld2410s.md](../ld2410s.md): calibration §2.8, factory values and restore methods §5. The internal flow of 0x64 is in
[9.3](#93-iap-group-0x60-0x61-0x64-0x65-firmware-update-over-uart) and [9.4](#94-software-reset-0x64-and-the-calibration-reset).

---

## 12. Configuration structure 0x2000149C and flash

Revision 3 (2 Dec 2026), source: Ghidra decompilation (`decompiled/c/ld2410s_fw_v1.1.1.c`) and the disassembler.

### 12.1. Layout (0x5C = 92 B, 23 words)

| Offset | Address | Type | Content | Written by |
|---|---|---|---|---|
| +0x00 | 0x2000149C | u8[16] | trigger thresholds (state 0) | 0x72, calibration |
| +0x10 | 0x200014AC | u8[16] | confirm thresholds (state 1) | 0x74, calibration |
| +0x20 | 0x200014BC | u8[16] | hold thresholds (state 2) | 0x76, calibration |
| +0x30 | 0x200014CC | u8[16] | still thresholds (state 3) | 0x78, calibration |
| +0x40 | 0x200014DC | u8 | no-presence time (s), word 0x06 | 0x70 |
| +0x41 | 0x200014DD | u8 | absence check length (×4 frames), word 0x07 | 0x70 |
| +0x42 | 0x200014DE | u8 | farthest gate, word 0x05 | 0x70 |
| +0x43 | 0x200014DF | u8 | wake-up range extension (gates), word 0x01 | 0x70 |
| +0x44 | 0x200014E0 | u8 | nearest gate, word 0x0A | 0x70 |
| +0x48 | 0x200014E4 | u32 | response speed (×0.1 Hz), word 0x0B | 0x70 |
| +0x4C | 0x200014E8 | u32 | distance reporting frequency (×0.1 Hz), word 0x0C | 0x70 |
| +0x50 | 0x200014EC | u32 holding a u8 | status reporting frequency (×0.1 Hz), word 0x02 (`ldrb` + `str` at 0x08003D22; read with `ldr`) | 0x70 |
| +0x54 | 0x200014F0 | u8 | trigger calibration factor (dB), word 0x03 | 0x70, 0x09 |
| +0x55 | 0x200014F1 | u8 | confirm calibration factor (dB), word 0x04 | 0x70 |
| +0x56 | 0x200014F2 | u8 | hold calibration factor (dB), word 0x08 | 0x70, 0x09 |
| +0x57 | 0x200014F3 | u8 | still calibration factor (dB), word 0x09 | 0x70 |
| +0x58 | 0x200014F4 | u16 | calibration scan time (s), word 0x0D | 0x70, 0x09 |

The words are those of command 0x70/0x71 ([12.2](#122-parameters-of-command-0x70-write--0x71-read)); the names are the
ones of [../ld2410s.md §2.6](../ld2410s.md#26-configuration-parameters).

### 12.2. Parameters of command 0x70 (write) / 0x71 (read)

Handler 0x08003BC4 (write, jump table 0x08003C78–0x08003FBE) and 0x0800468C (read). Only the low byte of words
0x00–0x0A is kept (also for 0x02, stored in a u32); 0x0D keeps 16 bits, 0x0B and 0x0C the full 32 bits. Records are
applied in order; an unknown parameter word (> 13) returns status 1 at once (0x08003FC2 → 0x08004232), so the earlier
records stay in RAM but nothing is saved. Names, units and the user view: [../ld2410s.md §2.6](../ld2410s.md#26-configuration-parameters).

| Word | Name | In the PDF | Code facts | Factory | Used in |
|---|---|---|---|---|---|
| 0x00 | state lock | no | Any value with a non-zero upper nibble locks (0x080074DC); 0x10–0x13 lock in state 0–3, 0x14–0xFF act as 0x10 (`cfg_apply` 0x0800BF56). A read returns the **current state** (`g_cfg[0]`). Not stored, but the frame is saved like any other. | 0 | `g_cfg[0]`, 0x200000D8 |
| 0x01 | wake-up range extension | no | State 0 looks at `farthest + extension` gates, at most 16; for a farthest gate ≤ 2 `farthest + 1` (0x0800BF90–D6, 0x0800C864). | 4 | 0x0800BED8, 0x0800C830 |
| 0x02 | status reporting frequency | yes | Wake-up and report rate in state 2. | 40 (4 Hz) | 0x080067B4 |
| 0x03 | trigger calibration factor | no (in 0x09) | dB added to `max_A` for the trigger array. | 2 | 0x080052EC |
| 0x04 | confirm calibration factor | no | dB for the confirm array. | 2 | 0x080052EC |
| 0x05 | farthest gate | yes | If it is ≤ the nearest gate, it is corrected to nearest + 1. No upper limit; state 0 caps `maxGate` at 16 (0x0800BF9C, 0x0800C870), states 1–3 copy the raw value (0x0800C8E6, 0x0800C928, 0x0800C982). | 12 | `maxGate` |
| 0x06 | no-presence time | yes ("unmanned delay") | Seconds, base of the hold timer ([16.3](#163-state-machine-0x0800c9dc--0x0800c830)). | 40 | 0x0800E154 |
| 0x07 | absence check length | no | State 3 lasts `× 4` frames; the same value is the reset period of the still measurement in calibration (`counter % (len × 4)`, 0x0800B824; 0 never resets). | 6 | 0x0800C9DC |
| 0x08 | hold calibration factor | no (in 0x09, Hi-Link: "retention factor") | dB added to `max_A` for the hold array. | 1 | 0x080052EC |
| 0x09 | still calibration factor | no | dB for the still array. | 1 | 0x080052EC |
| 0x0A | nearest gate | yes | If the farthest gate is ≤ it, farthest = nearest + 1 (nearest 0 → farthest 1; nearest 16 → 15/16). No upper limit; write it before the farthest gate ([9.5](#95-other-command-defects)). | 0 | `minGate` |
| 0x0B | response speed | yes ("response speed" 5/10) | Measurement rate in state 0, 0.1 Hz. | 5 | period in state 0 |
| 0x0C | distance reporting frequency | yes | Turns the no-presence time into hold timer frames; also the ratio `status / distance` in 0x080067B4. | 5 | [16.3](#163-state-machine-0x0800c9dc--0x0800c830) |
| 0x0D | calibration scan time | no (in 0x09) | Seconds; calibration ends at `× 4` frames (u16 counter). | 120 | 0x080052EC |

**Frequency → period.** 0x0800C144 (named `float_to_u16_scaled` by the Ghidra script): `idx = (u8)((v/10 − 0.5) × 2)`,
and the period = table 0x20000130 `[512, 256, 170, 128, 102, 85, 73, 64, 56, 51, 47, 43, 39, 37, 35, 34]` in ticks of
1/256 s, followed by `0x00FF, 0x0000`. The table is not `512/(idx+1)`: that formula gives 46.5, 42.7, 36.6, 34.1 and
32 for the last entries. For example 0.5 Hz → 512 ticks = 2 s, 4 Hz → 64 = 0.25 s, 8 Hz → 34 = 7.53 Hz. Below 5
(and 0) the index is 0 (2 s); 85–89 read 255 ticks; 90 and above read 0 or bytes after the table. States 1 and 3 and
calibration have a fixed period 0x3D = 61 ticks ≈ 0.238 s of sleep. The LPTIM restarts at sleep entry (0x080037C8), so
every real period is the sleep plus the time awake [HW: tick 3.956 ms, LSI ≈ 1.3 % slow on the test module; ≈ 14 ms
awake per measured 1-chirp frame with a type 2 report, ≈ 9 ms per copy, ≈ 18 ms per 4-chirp frame].

### 12.3. Flash and boot order

- Main 0x0800DEAC: `board_init` 0x0800BAD8 (HAL, clock 0x0800380C, LPTIM, `HAL_Delay(3000)` at 0x0800BB0C, PA12,
  PA2, USART2, TIM14, SPI2) → `config_init` 0x080043F4 (which calls `load_default_thresholds` 0x0800AD44 and the SN
  init 0x080051E4) → radar setup (0x080055E0 with state 0, 0x0800E1B0) → 0x08006210 → endless loop {0x0800BBCC,
  0x0800440C, 0x080067B4}. `cfg_apply` gets a byte from 0x20001480, which is never written, so 0.
- `load_default_thresholds`: if the word at 0x0800F800 = 0xFFFFFFFF (empty flash), it copies the factory arrays
  ([11.1](#111-built-in-factory-thresholds)) and parameters ([12.2](#122-parameters-of-command-0x70-write--0x71-read))
  and saves them right away (`0x08003988(&cfg, 0x5C)`); otherwise it copies 23 words from 0x0800F804 (0x08003948).
  Then `0x0800BED8(0)` builds `cfg` for state 0 and sets the output mode to 0 (`0x0800C798(0)`, minimal).
- Saving (0x0800529C): erases **7 pages × 128 B from 0x0800F800** (0x0800B738, page erase), writes the length word
  (0x5C) at 0x0800F800 and 23 words at 0x0800F804 (0x0800B79C); the data fill 96 B of the first page, the other 6
  pages are erased and stay empty. The erase happens on **every** command 0x70–0x78, even when the value does not
  change, so the host should write only real changes (flash wear). Each page is erased once per save; a save takes
  ≈ 23–35 ms (7 × 3.0–4.5 ms erase + 2 programs, PY32F030 datasheet table 6-18) [calc]. If an erase fails, the
  firmware stops in `b .` (0x0800B77C–84).
- Reading 0x71/0x73/0x75/0x77/0x79 returns the values **from flash** (a copy on the stack), not from RAM. Since a
  write is saved right away, the difference is not visible in normal operation.
- The serial number has its own page 0x0800FB80 (length) / 0x0800FB84 (32 B area, 8 words, 0x08005254); the init
  (0x080051E4) loads 9 words to 0x200016CC; the factory SN is `ICL_LP` + 2 zeros (8 B).

### 12.4. Working structure `cfg` (0x200000D8, 10 B)

It is built by `0x0800BED8` (at boot and on `0xFE`) and by `0x0800C830` (on every state change). A copy of the state
from the start of the frame is at 0x200000E2 (10 B).

| Offset | Content |
|---|---|
| +0 u8 | detection state 0–3 (or 0x10–0x13 when locked by the state lock 0x00) |
| +2 u16 | measurement period in ticks of 1/256 s ([12.2](#122-parameters-of-command-0x70-write--0x71-read)) |
| +4 u16 | N, number of chirps per frame: 1 in states 0 and 2, 4 in states 1 and 3 |
| +6 u16 | `maxGate` (exclusive): state 0 farthest gate + wake-up range extension (at most 16), other states the farthest gate |
| +8 u16 | `minGate` = nearest gate |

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
| 0x72 / 0x73 (trigger) | 0x2000149C | 0 clear | maximum energy of one chirp (k = 3) + trigger factor (0x03) |
| 0x74 / 0x75 (confirm) | 0x200014AC | 1 presence check | maximum of the 3-chirp average (k = 3) + confirm factor (0x04) |
| 0x76 / 0x77 (hold) | 0x200014BC | 2 presence | maximum energy of one chirp (k = 3) + hold factor (0x08) |
| 0x78 / 0x79 (still) | 0x200014CC | 3 absence check | maximum of the 16-frame average (k = 6) + still factor (0x09) |

(`k` is the MTI constant, [14.2](#142-processing-0x08003a00--coherent_average-0x0800af80).)

The active array is a copy at **0x20000D3C** (`g_active_thresholds`), and only detection reads it. It is copied:

- on every state change (`0x0800C830`), from the array of that state, without correction;
- on `0xFE` and at boot (`0x0800BED8` → `0x0800E000`), from the array of the current state; then, if the farthest
  gate is below 3 (short range), **6 dB in state 1** and **5 dB in states 2 and 3** are subtracted from gates 0–5
  (u8 subtraction, 0x0800E066/BE/0x0800E10C: a threshold below 6/5 wraps to about 250, which turns the gate off; state
  0 has no correction). This correction is lost at the first state change, because `0x0800C830` copies the array
  without it. Since `0xFE` and boot outside the locked states build state 0 ([9.5](#95-other-command-defects)), in
  practice the correction works only in the locked states 0x11–0x13 ([../ld2410s.md §2.4.3](../ld2410s.md#243-locked-state-test)).
  The radar register change for a farthest gate below 3 (0x080055E0, [ICL1112-radar.md §7.1](../hardware/radar/ICL1112-radar.md#71-how-the-tables-are-stored-and-selected))
  applies in every state.

So **a threshold write takes effect only after `0xFE`** (or when detection next enters that state), but it is saved to
flash right away.

### 13.3. Effect on measurement

Moved to [../ld2410s.md](../ld2410s.md) §2.5 (thresholds).

---

## 14. Energy generation and reporting

### 14.1. Acquisition

- The radar sends frames per chirp over SPI. For each chirp, `0x0800D230` takes 16 bins of 4 B from the receive
  buffer (after a 4 B header): I and Q as **big-endian int16**, and writes them to 0x2000099C + chirp × 64.
- `0x0800AE90` counts the chirps; a frame is complete when chirp `N − 1` arrives (N = 1 in states 0/2, 4 in states
  1/3). A chirp that arrives out of order resets the counter.

### 14.2. Processing (`0x08003A00` → `coherent_average` 0x0800AF80)

1. **MTI static background removal** (0x0800D8A8), once per chirp, for each bin, I and Q separately:
   `bg = x/2^k + bg·(2^k − 1)/2^k`, `y = (int16)(x − bg)` with the updated `bg`, so `y = (1 − 2^−k)(x − bg_old)`.
   **k = 3** (α = 1/8) in states 0, 1, 2; **k = 6** (α = 1/64) in state 3 / 0x13. Background at 0x20000EDC, shared
   by the chirps of a frame, so states 1 and 3 update it three times per frame.
2. **Background reset** (flag 0x20001649) when the state differs from the state at the previous frame start
   (0x200000E2, in 0x0800AF80), on `0xFE` (0x0800C04C) and in the locked state 0x13 every absence check length × 4
   frames. The first chirp after a reset only sets `bg = x` and gives output 0.
3. **Chirp 0 is skipped** in states 1 and 3 (skip = 1; the MTI loop also starts at `skip`), so chirps 1–3 are averaged:
   `C[i] = Σ y_k[i] / (N − skip)` (0x20001270).
4. **Amplitude** `E[i] = sqrt(re² + im²)` (`arm_cmplx_mag_f32`, in `detect_target`) → 0x200012F0.

Consequences visible in the report:
- **All gates are 0** in the first frame after every state change in states 0 and 2 (N = 1, the only chirp is the
  one after the reset) [HW]. In states 1 and 3 the reset hits chirp 1 and chirps 2–3 are measured against chirp 1 of
  the same frame, so the first frame shows only the change inside that frame. This explains the occasional zero
  energies (see [min-max.md](../min-max.md), "energy 0 dB is not valid"). The first frame of state 2 after 1 → 2 has no
  target and takes one frame off the hold timer [HW].
- In state 0 the background is updated only once per frame, at 0.5 Hz, so the time constant is ~8 frames ≈ 16 s; in
  state 1 ≈ 8 chirps ≈ 2.7 frames; in state 3 ≈ 64 chirps ≈ 21 frames ≈ 5.5 s. A slow movement is gradually
  "absorbed" into the background.
- The int16 output store wraps instead of saturating; the largest amplitude is √2 · 32768 ≈ 46 341 (≈ 93.3 dB).
- During the state 3 warm-up (frames 2–9) the reported energies are 0 (0x20000288 is cleared every frame).
- `E` is an amplitude in ADC units after MTI; it is not a calibrated physical quantity.

### 14.3. Report

- `copy_to_output_and_distance` (0x080070E4) copies `E` to 0x20000C94 (output +8). **In state 3** the
  **16-frame average** 0x20000288 is sent instead of the current energy (except in the frame in which state 3 was just
  entered from state 2).
- `build_report_frame` (0x08006D20): `u32 = (uint32)(E × 100)` (truncation, `__aeabi_f2uiz`), little-endian, for
  all 16 gates, regardless of the min/max gate.
- Every processed frame is sent: the report rate is the measurement rate of the current state
  ([12.2](#122-parameters-of-command-0x70-write--0x71-read)): 0.5 Hz when empty, ≈ 3.9 Hz in states 1 and 3 [HW],
  the status reporting frequency (factory 4 Hz) in state 2. In state 2 the loop 0x080067B4 wakes the MCU at the status
  reporting frequency, but it processes a new radar frame only on every `status / distance`-th wake-up (u8 ratio at
  0x080067C8, counter 0x20001622 mod ratio at 0x08006890–A8, reset on entering state 2 at 0x0800C960; only when the
  state byte is exactly 2, the frequencies differ, not locked and type ≠ 3); in between it sends the last report from
  the TX buffer 0x2000164B again (0x080068C6) [HW: 16 identical reports per frame at 8 Hz / 0.5 Hz]. A UART wake-up
  measures at once. From the factory 7 of 8 reports in state 2 are a copy. OT2 changes only on a built report, not on
  copies. Consequence for hold: [16.3](#163-state-machine-0x0800c9dc--0x0800c830).
- Host: `E = v/100`, `dB = 20·log10(E + 0.001)` is **the same** quantity the firmware compares with the thresholds.
  `v = 0` gives −60 dB, and `v ≤ 100` (E ≤ 1) gives ≤ 0 dB.
- The report switch 0x7A (handler 0x08004D78, payload `00 00 | type u16`) sets the type at 0x20000CD4:
  0 minimal, 1 standard, 2 engineering (89 B, [17.2](#172-report-type-2-len-89-engineering--layout)), 3 starts
  calibration with the saved factors on `0xFE`. The type is not stored in flash.

---

## 15. Calibration (auto-threshold 0x09)

### 15.1. Start

1. `0xFF` → `0x09` with `trigger factor u16 | hold factor u16 | scan time u16 (s)`, length exactly 8
   (0x08004DE8–0x08004E26). Handler 0x08004D78 writes the low bytes of the factors to +0x54 / +0x56, the scan time
   (u16) to +0x58 and report type = 3, in RAM only. (The confirm and still factors keep their saved values; they
   change only through 0x70.)
2. `0xFE` (0x08004EC4 → 0x08004EF0): since the type is 3, it calls `0x0800BB38`: clears 0x20001270, 0x200013F0,
   0x20000288, the backgrounds 0x20000FDC / 0x20000F5C, the warm-up and history counters and the frame counter
   0x20000DDA, and loads the radar configuration for 4 chirps (`0x080055E0(3)`). It does **not** clear the maxima or
   the k = 3 background 0x2000105C. From then on every radar frame goes to `0x080039A8` instead of detection.

### 15.2. Frame processing (0x080039A8)

The frame period is fixed at 0x3D ticks (0x080039E6) of sleep [HW: 254 ms per frame]. For each frame:

- `0x0800B80C`: chirp 0 through its own MTI k = 3 (0x0800DC8C, background 0x20000FDC) into 0x20001270 (0x0800BA80),
  then energy → `E_A` (as in states 0/2; this is the only use of chirp 0); chirps 1–3 through MTI k = 3 (0x0800D6B4)
  → average → `E_C` (0x200013B0, as in state 1); chirps 1–3 through MTI k = 6 (0x0800DA9C) → average → `E_B1` (as in
  state 3). Every absence check length × 4 frames (`counter % (len × 4)`, 0x0800B824) the k = 6 background and the
  average history are reset.
- `0x08007588`: after 8 warm-up frames (`cmp #7; bgt` at 0x080075C8), `E_B1` goes into a 16-frame history, and
  `E_B = Σ/16` (always divided by 16, 0x08007640, so the average ramps up after each reset) into 0x20000288.
- `0x080052EC`: from the 24th frame on (0x080039A8 increments 0x20000DDA before the `cmp #0x18; blt` at 0x080052FA),
  the maximum per gate is kept: `max_A` (0x2000095C), `max_B` (0x2000091C, from 0x20000288), `max_C` (0x200008DC, from
  0x200013B0). Every frame sends a type 3 report with the progress.

### 15.3. Progress (report type 3)

```
F4 F3 F2 F1 | 03 00 | 03 | progress u16 | F8 F7 F6 F5
progress = (int)(frame_counter / (scan time × 4) × 100)      → 0..100 (%), a float division (0x08007054)
```

The firmware counts 4 frames per second, but a frame takes 61 ticks of sleep plus the work, so the scan takes about
the set time or slightly more [HW: 20 frames, 5 % each, in 5.08 s with a 5 s scan; earlier 1 % per ≈ 0.3 s with a
30 s scan]. The earlier "≈ 95 % of the set time" was wrong. A scan time of 0 gives a division by 0 in float (inf, no
fault) and ends on the first frame.

### 15.4. Threshold calculation

When the frame counter reaches scan time × 4 (0x080053C6), for each gate `g` in this order (0x080053CC–0x08005580):

```
dB(x) = (int)(20·log10f(x + 0.001f) + 0.5f)    // rounding (0.001 = 0x3A83126F, 20 = 0x41A00000)
if max ≤ 1.0:  max = 100 + rand() % 10          // only then rand() is drawn (fcmpgt skips it) → 40 or 41 dB
trigger[g] = dB(max_A[g]) + trigger factor (+0x54)   → +0x00  (rand at 0x080053F6, store 0x08005456)
hold[g]    = dB(max_A[g]) + hold factor (+0x56)      → +0x20  (same max_A, store 0x0800548E)
confirm[g] = dB(max_C[g]) + confirm factor (+0x55)   → +0x10  (rand at 0x080054A6, store 0x08005500)
still[g]   = dB(max_B[g]) + still factor (+0x57)     → +0x30  (rand at 0x08005518, store 0x08005574)
```

`rand()` (0x08002D44) is a linear congruential generator; its seed 0x200000C0 is 0 after every boot and `srand` has no
caller, and the calibration routine is its only user. Calibration always ends with a restart, so the draws are the
same after every boot: an empty gate gets 40 (draw 0–5) or 41 (draw 6–9) dB from a fixed sequence. The maxima are
cleared after the calculation (0x08005582); the structure is saved, then `HAL_Delay(10)` and **the MCU restarts**
(0x080084E8 → SYSRESETREQ 0x0800B4D0).

Emulating 0x080052EC on the image (unicorn, maxima 0, scan time 5 s) gives for the factors 2 / 5 / 1 / 9 (trigger /
confirm / hold / still): trigger 42 43 43 42 42 42 43 42 43 42 43 42 43 43 43 42, confirm 46 46 45 46 45 45 45 46 46
45 45 45 45 45 45 45, hold = trigger − 1, still 49 49 49 49 49 50 49 49 50 49 50 50 50 49 50 49.

**The test module does not do exactly this** [HW, two calibrations with a 5 s scan, 3–4 Dec 2026, the same result
both times]. With the factors 2 / 5 / 1 / 9 it stored trigger 47 48 45 44 42 42 43 …, confirm 50 50 46 46 45 46 45
45 46 45 45 45 45 44 45 44, hold 45 45 42 41 41 41 42 …, still 50 50 49 50 49 49 49 50 50 49 49 49 49 49 49 49. The
same seed-0 draws are used (no maximum was above 1), and trigger and hold match the image on gates 4–15 (hold 2–15),
but:
- the 2nd draw of each gate goes to **still** and the 3rd to **confirm** (the image does the opposite);
- trigger gates 0–3 are higher by 5, 5, 2, 2 dB and hold gates 0–1 by 4, 3 dB, so trigger − hold is not the factor
  difference there (2, 3, 3, 3 instead of 1), which this code cannot produce;
- confirm gates 10–15 are 1 dB lower than the draw + factor, gates 0–3 higher.

The confirm and still factors themselves go to the right arrays (a change of a factor moved exactly that array). The
most likely explanation is that the module runs a different build of firmware 1.1.1 than the published image
(a reordered calibration with extra corrections for the near gates). Only reading its flash over SWD can settle it
([19](#19-open-questions-and-checks-on-a-device), O15). Until then, the formulas above are certain for the published
image only.

What this means for the host: [../ld2410s.md](../ld2410s.md) §2.8.

---

## 16. Presence detection and distance calculation

### 16.1. Processing a frame (0x08003A00)

For each complete radar frame: `coherent_average` → copy of `cfg` to 0x200000E2 → `detect_target` (returns
`{detected u16, gate u16}`) → if the state is not locked (state lock 0x00): state machine `0x0800C9DC` and applying the new state
`0x0800C830` → radar configuration for the state (`0x080055E0`) → `copy_to_output_and_distance` → report.

### 16.2. Detection per state (`detect_target` 0x0800CDBC)

| State | Gates | Target condition |
|---|---|---|
| 0, 2 (0x0800B4EC) | `minGate .. maxGate−1`, the first one that matches | `dB(E[g]) ≥ threshold[g]` and a local maximum: `E[g] ≥ E[g−1]` and `E[g] ≥ E[g+1]`; at `minGate` only the right neighbor, at `maxGate−1` only the left one |
| 1 (`case` 0x0800CE04) | **all 16**, the first one that matches | `dB(E[g]) ≥ threshold[g]`, no neighbors and no min/max gate |
| 3 (`case` 0x0800CE74) | `minGate .. min(maxGate, 8)−1` | no detection in the first 8 frames after entry; then `Ē = Σ(last ≤16 frames)/16`, condition `dB(Ē[g]) ≥ threshold[g]`, local maximum as above and `Ē[g] ≥ 10` |

In state 3 the sum is divided by 16 even when the history holds fewer than 16 frames, so the average rises slowly:
with `n` frames stored the effective still threshold is `20·log10(16/n)` dB higher (+24 dB on frame 9, +6 dB on frame
16). With the factory 24 frames the average is complete (n = 16) only on frame 24. The neighbour test at the edge
uses `farthest gate − 1` (`cfg+6 − 1`), so with a farthest gate above 8 gate 7 must also be ≥ gate 8.

### 16.3. State machine (0x0800C9DC + 0x0800C830)

```
                 target (any gate)                target below the farthest gate, frames 1–23
  ┌─────────┐ ─────────────────────────▶ ┌──────────────────┐ ───────────────────────────▶ ┌──────────┐
  │ 0 CLEAR │                            │ 1 PRESENCE CHECK │                              │2 PRESENCE│◀─┐ target: timer = T
  │ N=1     │ ◀───────────────────────── │ N=4              │                              │ N=1      │──┘
  │ resp.   │  frame 24 with no target   │ 61 ticks         │                              │ status f │
  └─────────┘  (or target ≥ farthest)    └──────────────────┘                              └──────────┘
       ▲                                                                                       │ timer = 0
       │        absence check length × 4 frames with no target  ┌─────────────────┐  target   │
       └──────────────────────────────────────────────────────── │ 3 ABSENCE CHECK │ ──────▶ 2 ◀┘
                                                                 │ N=4, 61 ticks   │  (report "3")
                                                                 └─────────────────┘
```

| State | Thresholds | N, MTI k | Period | Transition |
|---|---|---|---|---|
| 0 clear | trigger 0x72 | 1, k = 3 | response speed (factory 0.5 Hz = 2 s) | target → 1 |
| 1 presence check | confirm 0x74 | 4 (skip 1), k = 3 | 0x3D ticks (≈ 0.26 s real [HW]) | counter 0x200007DA is incremented (up to 24) **before** the test; target below the farthest gate while counter < 24 → 2; counter = 24 and (no target or gate ≥ farthest) → 0. So only frames 1–23 can confirm [HW: 23 frames, the 24th reported as state 0] |
| 2 presence | hold 0x76 | 1, k = 3 | status reporting frequency (factory 4 Hz) | target → timer = T; no target → timer − 1, at 0 → 3 |
| 3 absence check | still 0x78 | 4 (skip 1), k = 6 | 0x3D | target → 2 (flag 0x20000C09 = 1); absence check length × 4 frames with no target → 0 (counter 0x20000C0C, u16) |

- **Hold timer** T (0x20000C0A) = `no-presence time × distance reporting frequency / 10` frames (0x0800E154:
  truncated, at least 1, 0 when the no-presence time is 0; reloaded on a target and on 2 → 3). Factory: 40 s × 0.5 Hz
  = **20 frames**. In state 2 the MCU wakes at the status reporting frequency (4 Hz), but 0x080067B4 measures only on
  every `status / distance`-th wake-up ([14.3](#143-report)), so a frame lasts `⌊status / distance⌋` status periods
  from the table: factory 8 × 64 ticks = 2 s, so 20 frames ≈ 40 s plus the time awake [HW: with 10 s, 0.5 Hz
  distance and 8 Hz status, T = 5, 16 reports per frame, state 2 lasted 11.52 s]. If the status frequency is not a
  whole multiple of the distance frequency, hold is shorter than the no-presence time; the table makes it differ
  anyway (8 Hz / 0.5 Hz: 16 × 34 = 544 ticks per frame, +6 %, ≈ +8 % with the time awake).
- **Distance frequency above status frequency (or 0).** The ratio is a u8 from `__aeabi_uidivmod` 0x08002CF0, a
  shift-and-subtract divider with no zero check: `x / 0 = 0xFFFFFFFF`, `x % 0 = x`. So nothing faults: with a ratio
  of 0 the counter `(counter + 1) % 0` only matches when the u8 wraps, and state 2 measures once per 256 status
  periods (0.5 Hz status, 1 Hz distance: 512 s per frame, hold ≈ 5.7 h with 40 s); a distance frequency of 0 gives
  the ratio 255 and a hold timer of 1 frame. Not tried on the device (it could not be recovered if the reading were
  wrong).
- **State 3** lasts absence check length × 4 frames (factory 24 ≈ 6.2 s [HW]); in the first 8 it cannot detect; a
  target in frames 9 … len × 4 returns to 2 and sets 0x20000C09 = 1.
- Edge case in state 1: once the counter reaches 24, a target no longer leads to state 2. The sensor stays in state 1
  as long as there is a target below the farthest gate, and goes back to 0 on the first frame without one.
- An unknown state (> 3 and not locked) prints `"========= Error State ========="` and stops the firmware
  (endless loop; there is no watchdog).
- A report built on a state change shows the new state with the energies of the frame measured in the old state
  [HW].

### 16.4. Reported state and pin OT2

The report does not send the internal state directly (0x080070E4, end):

| Internal state | Report | OT2 (GPIO 0x50000000, bit 2) |
|---|---|---|
| 0 | 0 (nobody) | low |
| 1 | 1 (nobody, presence check in progress) | low |
| 2 or 3, flag 0x20000C09 = 0 | 2 (presence) | high |
| 2 or 3, flag = 1 | 3 (presence, found again during the absence check) | high |

The flag is set on the return 3 → 2 and cleared at the first target in state 2 (0x0800B4EC), on entering state 0
(0x0800C830) and in 0x0800C04C. **The absence check (state 3) is not visible in the report**: 2 is sent then [HW]. OT2
is set in 0x08006D20 from `reported & 0xF`, so it changes only when a report is built, not on the copies. Pin PA12 (GPIO bit 12, 0x1000) goes high at the
start of radar frame processing (0x0800C804), stays high during the whole sleep between frames and goes low after
wake-up, before the radar registers are written again (0x0800C81E in 0x080067B4). It probably switches off or blocks
the ICL1112 while the MCU sleeps (a conclusion; PA12 low at 0x080068D0, then a 1.6 ms delay at 0x080068DE before the
register table is written).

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
  At `minGate` `y₋ = y₀` (0x08007360–72), at `maxGate−1` `y₊ = y₀` (0x080073B6–C8), which makes `δ` exactly −0.5 /
  +0.5 there: a fixed `(g ∓ 0.5) × 70` cm, not a refinement; for gate 0 at the edge `d = 35` cm (0x420C0000). The
  result is cut to whole cm (`f2iz`). In state 3 the averaged energies are used.
- The value goes into the history of 10 × u16 (0x20001484, shift buffer, counter 0x200016CB), and
  `distance_average` (0x0800B1F0) is reported: n < 5 plain mean; otherwise the sorted copy and the mean of the middle
  values (n = 5 or 7: 3; n = 6 or 8: 4; n = 9: 5; n = 10: 6).
- When there is no target in state 2 or 3, the history does not change and the last averaged distance is repeated.
- If the history is empty in states 2/3 (this should not happen), the firmware prints "无有效距离平滑数据！" ("no valid
  distance-smoothing data!", string at 0x0800F179) and stops.
- Locked states (state lock 0x00): 0x10 and 0x13 distance 0; the others `gate × 70` without interpolation; with no target the last
  value is repeated.

---

## 17. Decompiled functions

Source: Ghidra 12.2 headless (`tools/ghidra/Ld2410sDecompile.java`), output `decompiled/c/`: the application in
`ld2410s_fw_v1.1.1.c` (256 functions), library code in `startup.c`, `rt_aeabi.c`, `string.c`, `stdlib.c`, `stdio.c`,
`math.c`, `arm_math.c` (310 in total). Names come from `tools/ghidra/Ld2410sDecompile.java` and
`tools/ghidra/function_names.tsv` (with confidence). Constants and comparisons were checked with the disassembler
(`tools/fwdis.py`). The names in the table below come from this analysis and can differ from those names; the address
is the unique key.

### 17.1. Functions

| Address | Name (here) | Role |
|---|---|---|
| 0x0800DEAC | `main_loop` | init ([12.3](#123-flash-and-boot-order)), then endless loop: 0x0800BBCC, `uart_rx_poll` 0x0800440C, 0x080067B4 |
| 0x0800BAD8 | `board_init` | HAL, clock, LPTIM, `HAL_Delay(3000)`, PA12, PA2, USART2, TIM14, SPI2 |
| 0x080067B4 | `sleep_wake_loop` | STOP with WFI (0x0800851C → 0x0800855E), PA12 low after wake-up, state 2 decimation, resend of the last report |
| 0x080065D4 | `uart_wake_enter_config` | config mode on, SPI1 off, SPI2 on, TIM14 restart, 0x20001620 = 1, wake-up ACK |
| 0x0800A7CE | `tim14_timeout_exit_config_mode` | config mode off, radar restarted (no `cfg_apply`) |
| 0x080043F4 | `config_init` | `load_default_thresholds`, SN, TX callback |
| 0x0800AD44 | `load_default_thresholds` | flash or factory values → 0x2000149C; `cfg` for state 0; output = minimal |
| 0x08005240 | `flash_cfg_header` | reads the word at 0x0800F800 (−1 = empty) |
| 0x08003948 | `flash_cfg_load` | 23 words from 0x0800F804 |
| 0x08003988 / 0x0800529C | `flash_cfg_save` | erases 7 pages from 0x0800F800, writes length and data |
| 0x0800B738 | `flash_erase_pages(addr, n)` | erases `n` pages of 128 B (address aligned to 128) |
| 0x0800B79C | `flash_write_words(addr, src, n)` | writes `n` words, limit 0x08010000 |
| 0x080051E4 / 0x08005254 | `sn_load` / `sn_save` | page 0x0800FB80, factory `ICL_LP` |
| 0x08003BC4 | `cmd_write_param_group` | 0x70 (words 0x00–0x0D), 0x72/0x74/0x76/0x78 → arrays, save |
| 0x0800468C | `cmd_read_param_group` | 0x71 (word 0x00 = live state), 0x73–0x79 from flash |
| 0x08004D78 | `cmd_0009_007A` | 0x7A: report type; 0x09: trigger factor, hold factor, scan time, type = 3 |
| 0x08004E48 / 0x08004EC4 | `cmd_enable_config` / `cmd_end_config` | 0xFE: calibration (type 3) or `cfg_apply` |
| 0x0800BED8 | `cfg_apply(state, load_radar)` | builds `cfg` ([12.4](#124-working-structure-cfg-0x200000d8-10-b)), active thresholds, processing reset |
| 0x0800E000 | `active_thresholds_for_state` | array per state + short-range correction ([13.2](#132-where-it-is-written-and-when-it-takes-effect)) |
| 0x0800C04C | `processing_reset` | hold timer, counters, buffer clear, MTI reset |
| 0x0800C144 | `freq_to_period` (Ghidra: `float_to_u16_scaled`) | 0.1 Hz → ticks of 1/256 s through table 0x20000130 |
| 0x0800C128 | `freq_to_hz` | `v / 10` |
| 0x0800E154 | `seconds_to_frames(s, hz)` | `max(1, (int)(s × hz))`, 0 for s = 0 |
| 0x08006014 | `on_radar_packet` | called for **every** radar packet; outside config mode: type 3 → 0x080039A8, otherwise 0x08003A00 (which acts only on a complete frame) + send (0x08006070) |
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
| 0x0800C804 / 0x0800C81E | `pa12_high` / `pa12_low` | PA12 (GPIO bit 12): high from frame processing through sleep, low after wake-up ([16.4](#164-reported-state-and-pin-ot2)); Ghidra named 0x0800C804 `on_radar_frame` |
| 0x080039A8 | `calib_frame` | [15.2](#152-frame-processing-0x080039a8) |
| 0x0800BB38 | `calib_start` | [15.1](#151-start) |
| 0x0800B80C | `calib_collect` | three energies per frame |
| 0x08007588 | `calib_average` | 16-frame average |
| 0x080052EC | `calib_track_and_finish` | maxima, calculation, save, reset |
| 0x080084E8 → 0x0800B4D0 | `system_reset` | SYSRESETREQ at the end of calibration (only caller 0x080055AA) |
| 0x08006744 | `iap_64_erase_and_reboot` | erases 0x0800F400 (1) and 0x0800F800 (7 pages), reset |
| 0x080055E0 / 0x0800E1B0 | `radar_load_config(state)` / `radar_send_config` | register tables 0x0800EDE0+0x0800F0B0 (states 0/2) or 0x0800EF48+0x0800F0D0 (1/3); for a farthest gate below 3 it changes registers 0x77, 0x70, 0x6D, 0x2F in every state |
| 0x08002CF0 | `__aeabi_uidivmod` | shift-and-subtract, no divide-by-zero check (x/0 = 0xFFFFFFFF, x%0 = x) |
| 0x08002D44 | `rand` | LCG, seed 0x200000C0 (0 at boot) |
| 0x080030BC / 0x080030D8 / 0x080030F4 | `fcmple` / `fcmplt` / `fcmpgt` | float comparisons |

The Ghidra script named the buffer 0x200002CC `g_autothr_history`. It is used both by state 3
([16.2](#162-detection-per-state-detect_target-0x0800cdbc)) and by calibration
([15.2](#152-frame-processing-0x080039a8)).

### 17.2. Report type 2 (len 89, engineering) – layout

Built by 0x08006D20; offsets from the start of the frame [HW: decoded on the test module]:

| Offset | Size | Field | Source |
|---|---|---|---|
| 0 | 4 | header `F4 F3 F2 F1` | |
| 4 | u16 | length 0x59 | |
| 6 | u8 | type 2 | 0x20000CD4 |
| 7 | u8 | reported state | 0x080070E4 |
| 8 | u8 | internal state (`cfg[0]`) | 0x200000D8 |
| 9 | u16 | distance (cm) | output +4 |
| 11 | u16 | raw distance (gate × 70) | output +2 |
| 13 | u8 | farthest gate | |
| 14 | u8 | nearest gate | |
| 15 | u16 | period of state 0 (response speed), ticks | [HW: 512] |
| 17 | u16 | period of the distance reporting frequency, ticks | [HW: 34 at 8 Hz, 512 at 0.5 Hz] |
| 19 | u16 | period of state 2 (status reporting frequency), ticks | [HW: 34 at 8 Hz] |
| 21 | u8 + 00 | no-presence time (s) | |
| 23 | u16 | hold timer T, frames left (0x20000C0A); in state 0 its reload value | [HW: 80 = 10 s × 8 Hz] |
| 25 | u8 + 00 | absence check length | |
| 27 | u16 | state 3 frame counter (0x20000C0C) | [HW: 24 at the end of state 3] |
| 29 | u8 | 0x20001623 | read only at 0x08006F90; no writer found in the code (`.bss`, so 0) [HW: always 0] |
| 30 | u8 | flag 0x20000C09 (found again during the absence check) | |
| 31 | 16 × u32 | energies × 100 | |
| 95 | 4 | tail `F8 F7 F6 F5` | |

This type is the best tool to check [16.3](#163-state-machine-0x0800c9dc--0x0800c830) on a device (the timer and the
counters are visible live).

### 17.3. Unresolved

- The meaning of the radar registers in the tables 0x0800EDE0/0x0800EF48/0x0800F0B0/0x0800F0D0
  ([ICL1112-radar.md §7](../hardware/radar/ICL1112-radar.md#7-register-tables)).
- Which pending interrupt ends the sleep ≈ 40 ms after `0xFE` ([9.5](#95-other-command-defects)).
- Why gate 0 is always 0: no code treats bin 0 differently, so the ICL1112 must send a constant bin 0; the raw value
  was not seen.
- The calibration result of the test module differs from the image ([15.4](#154-threshold-calculation)).

The open questions and device checks are collected in [19](#19-open-questions-and-checks-on-a-device).

---

## 18. Hardware internals

Moved from the protocol reference (deleted on 3 Dec 2026; its user-level content is now in
[../ld2410s.md](../ld2410s.md)). Markers: C = read in the code (with the function address), D = Hi-Link document,
I = inference, N = not checked.

### 18.1. Chips and memory

| Item | Value | Source |
|---|---|---|
| MCU | Puya **PY32F030K28** (ARM Cortex-M0+, 64 KB flash, 8 KB RAM). The marking "F030K28" can be seen on the chip in `doc/md/img/serial_protocol/fig1-1b_ld2410s_back_j1.png`. | D (photo), C (Puya HAL, strings `PY32_SPI_Read_Regs Error`, 0x0800AB64) |
| Radar SoC | Iclegend **ICL1112**, 24 GHz; gives 16 complex range bins per chirp, the MCU does no FFT | D (User manual, ch. 1), C (0x0800D230) |
| MCU clock | **48 MHz**: HSI 24 MHz (HSI_FS = 100, trim `(*0x1FFF0F10 & 0x1FFF) \| 0x8000`) × 2 by the PLL, SYSCLK = PLL, AHB and APB /1; HSI only around STOP (0x0800CBB8) | C 0x0800380C, D (RM ICSCR; datasheet: HSI 23.83–24.17 MHz at 25 °C) [HW: TIM14 timeout 3.01 s] |
| LPTIM clock | LSI 32.768 kHz (LPTIMSEL = 01 in CCIPR), prescaler 7 << 9 = /128, tick 1/256 s; one-shot, ARR = `cfg+2` halfword | C 0x080037A0, 0x080037C8, 0x0800380C; D (RM CCIPR; datasheet 6.3.8: LSI ±3 % at 25 °C) [HW: tick 3.956 ms, LSI ≈ 1.3 % slow] |
| Bootloader (IAP) | 0x08000000–0x08002BFF (11 KB); **not** in the .bin file | I (layout), C (the application copies 48 vector words from 0x08002C00 to 0x20000000 and sets VTOR, 0x08003748; method of PY32 ANSA-1002) |
| Application | 0x08002C00–0x0800F2FF (50 944 B; byte sum 0x0048F324 matches the checksum shown by Hi-Link's update guide) | C, D |
| IAP flag | 0x0800F400 (1 page of 128 B) | C 0x0800668C, 0x08006744 |
| Parameter flash | 0x0800F800 (length word) + 0x0800F804 (data), 7 pages × 128 B up to 0x0800FB7F | C 0x0800529C |
| Serial number | 0x0800FB80 (length) + 0x0800FB84 (32 B area; factory SN 8 B) | C 0x08005254 |
| Flash endurance | at least 100 000 cycles; 20 years retention after 10 000 cycles at 55 °C; page erase 3.0–4.5 ms | D (datasheet tables 6-18, 6-19) |
| Compiler | ARM Compiler, without optimization (-O0), soft-float, Puya HAL | C (code structure, `__aeabi_*`) |
| Watchdog | **does not exist** (no reference to IWDG/WWDG or their keys); the HardFault vector is an empty `bx lr` | C ([10.2](#102-cause)) |

### 18.2. Block diagram with peripherals

```
                  24 GHz antenna
                        │
             ┌──────────┴──────────┐
             │  ICL1112 (radar SoC) │
             └──┬───────────────┬──┘
   registers    │ SPI2 master   │ SPI1 slave + DMA (circular)
   {reg,hi,lo}  │ 0x40003800    │ 0x40013000, frames 0xAA … 0x55,
                │ PB2, PA8–PA10 │ PA5–PA7, PB0; 16 bins × I/Q int16 (BE)
             ┌──┴───────────────┴──┐
             │  PY32F030K28 (MCU)   │── PA12 (output, role in 2.4)
             │  detection, protocol │
             └──┬─────────┬──────┬─┘
        USART2  │ PA4 TX  │ PA3 RX (and EXTI wake-up)
       115200   │         │       └── PA2 → OT2 (presence)
                ▼         ▲
              J2 pin 3  J2 pin 4            J1: SWD (DIO, CLK)
              (OT1)     (RX)
```

Sources: C 0x08005E30 (SPI2 pins), C 0x080093B0 (SPI1 pins and DMA channel 0x4002001C), C 0x0800D2F8 (USART2
pins), C 0x0800752C (EXTI on PA3), C 0x0800BE68 (PA2), C 0x08006094 (SPI frame 0xAA … 0x55, based on the function
naming). Pin roles from the PY32F030 datasheet alternate-function table (D): SPI2 PB2 = SCK (AF1), PA8 = NSS,
PA9 = MISO, PA10 = MOSI (AF0); SPI1 PA5 = SCK, PA6 = MISO, PA7 = MOSI, PB0 = NSS (AF0); USART2 PA4 = TX (AF9), PA3 = RX
(AF4).

### 18.3. MCU GPIO and peripherals

| Resource | Use | Source |
|---|---|---|
| USART2 0x40004400 | host UART, 115200 8N1, receive by interrupt (RXNEIE), blocking transmit (`HAL_UART_Transmit`, timeout 1000 ms) | C 0x0800D374, 0x0800DFD0 |
| PA4 | USART2 TX (AF9), mode 0x12 (by the PY32 HAL convention AF open-drain), internal pull-up (30–70 kΩ), high speed | C 0x0800D2F8–0x0800D35A; D (datasheet); I (meaning of 0x12) |
| PA3 | USART2 RX (AF4), internal pull-up; before sleep EXTI on both edges (IRQ6) | C 0x0800D2F8, 0x0800752C |
| PA2 | OT2: push-pull, no pull; low when the reported state is 0 or 1, high when it is 2 or 3; set on every built report (not on copies). Floating input until `board_init` sets it up, ≈ 3 s after every reset (datasheet: all ports are floating inputs during and after reset) | C 0x0800BE68, 0x0800BEB8, 0x0800BEC8, 0x08006D20; D |
| PA12 | push-pull, low at boot; high at the start of radar frame processing, low after wake-up, before the radar is initialized again. The pin is high during the whole sleep, so it probably turns off or blocks the ICL1112 | C 0x0800B6E8, 0x0800C804, 0x0800C81E, 0x080067B4; I (purpose) |
| SPI2 0x40003800 | master, ICL1112 registers: write `{reg, hi, lo}`, read `{reg\|0x80, 0, 0}`, /16 = 3 MHz, timeout 5000 | C 0x0800ABC0, 0x0800AB64, 0x0800C514 |
| SPI1 0x40013000 | slave, DMA channel 2 in circular mode (SYSCFG_CFGR3 DMA2_MAP = SPI1_RX), receives chirps | C 0x080093B0, 0x0800C4A8; D (RM 10.1.3) |
| TIM14 0x40002000 | config mode timeout timer: PSC 4799, ARR 29999 (3 s at 48 MHz); its update flag is left set at init, so the first start after a reset times out at once ([9.5](#95-other-command-defects)) | C 0x0800D1B8, 0x0800CD9C, 0x0800A7CE; D (Operation Guide 2.2.2: "3 seconds") [HW: 3.01 s; first session after a restart ends at once] |
| LPTIM1 0x40007C00 | wake-up from STOP mode; ARR = period of the current state (`cfg+2`); started at sleep entry after a 65 µs wait (ANSA-1001 §1.3.2 asks to read CNT = 0 twice before SNGSTRT; not checked whether this matters) | C 0x080037A0, 0x080037C8; D |
| SysTick | HAL tick (1 ms, uwTickFreq 0x2000027C = 1) and detection of a pause on the RX line (≥ 11 ticks) | C 0x0800D3AC, 0x0800CC40 |

## 19. Open questions and checks on a device

Status after the device checks of 3–4 Dec 2026 ([../hardware.md](../hardware.md), test history). "Unsafe" means the
check can leave the module dead until a power cycle; the test module cannot be power-cycled without the user.

| # | Question | Status | How to check |
|---|---|---|---|
| O1 | Does the bootloader start the application after 0x64 | partly answered: Hi-Link's tool sends 0x64 without reading an ACK and requires 0x60 = 1 (BootLoader) 2 s later, then sends the bootloader commands 0x62/0x63 ([../hlk-tool/HLK-LD2410S-tool-analysis.md](../hlk-tool/HLK-LD2410S-tool-analysis.md) §7.2–7.3), so the bootloader waits for an image; whether it falls back to the application without one is open, **unsafe** | read the bootloader over SWD (0x08000000–0x08002BFF) and analyse it; do not send 0x64 to a module that cannot be power-cycled |
| O2 | Real clocks and config mode duration | **answered** [HW]: TIM14 timeout 3.01 s (48 MHz confirmed); LSI tick 3.956 ms (≈ 1.3 % slow at room temperature) | — |
| O3 | Repetition of reports in state 2 and hold duration | **answered** [HW]: 16 copies per frame at 8 Hz / 0.5 Hz; hold of 5 frames = 11.52 s; absence check 24 frames = 6.23 s | — |
| O4 | Distance frequency above status frequency (or 0) | statically: no fault, one measurement per 256 wake-ups ([16.3](#163-state-machine-0x0800c9dc--0x0800c830)); **unsafe** to try | — |
| O5 | Loss of the first command on wake-up | **answered** [HW]: wake-up ACK; a second frame in the same burst is lost too, one 50 ms later is answered | — |
| O6 | RX overflow (lock-up) | statically refined: ≤ 132 B recovers, ≥ 133 B crashes depending on byte 129 ([10.2](#102-cause)); **unsafe** | — |
| O7 | Persistence of thresholds | **answered** [HW]: thresholds and parameters survived the MCU reset at the end of calibration (a power cycle was not tried; the code loads the same flash) | — |
| O8 | Calibration result | **answered for the test module** [HW], but it differs from the image (O15); restart 3.08 s after 100 %, output minimal, ≈ 254 ms per frame | — |
| O9 | 0x20001623 in type 2; meaning of the flag 0x0800F400 | 0x20001623: no writer, always 0 [HW]. 0x0800F400 = 1 [HW], the bit mask of partitions offered for download (Hi-Link's tool, [../hlk-tool/HLK-LD2410S-tool-analysis.md](../hlk-tool/HLK-LD2410S-tool-analysis.md) §7.1) | bootloader analysis (O1) |
| O10 | Meaning of the radar registers; role of PA12 | open | ICL1112 register map; measure the ICL1112 supply together with PA12 |
| O11 | Is the word at 0x1FFF0E00 unique per chip | partly [HW]: 0x4150344C on the test module, 0x41503430 in Hi-Link's screenshots; only the low bytes differ | read a third module |
| O12 | Config mode timing out after 0x09 without 0xFE | open | test module, type 3 reports |
| O13 | Electrical properties of the TX pin (open-drain with pull-up) | open | oscilloscope on OT1 |
| O14 | Flash erase cycles of the PY32F030 | **answered** (D): ≥ 100 000; 20 years retention after 10 000 cycles at 55 °C | — |
| O15 | Does the module run exactly the published image | **new, open**: two calibrations on the test module gave thresholds this image cannot produce ([15.4](#154-threshold-calculation)); version 1.1.1 is reported | read the application flash over SWD (0x08002C00–0x0800F2FF) with the core running (or halt, read, resume) and compare its sha256 with `303095506014e2235554701573ff842eae43debeef955a7d9808f106b9de8b05`; needs the user |
| O16 | Which interrupt ends the sleep ≈ 40 ms after `0xFE` | open | statically (SPI1/DMA or TIM14 pending flag) |
| O17 | What the ICL1112 sends in bin 0 (gate 0 always 0) | open | log the raw SPI data, or 0x01 tests with the register map |
| O18 | The hang after a command ≈ 1 s after 100 % calibration ([../ld2410s.md §4.4](../ld2410s.md#44-firmware-limitations-the-host-must-respect), L13) | open; no mechanism in the application (the MCU is in the reset/bootloader then); **unsafe** | bootloader analysis (O1) |
| O19 | Real time of the first session timeout after power-on (TIM14 flag) | [HW] after the calibration restart; power-on assumed the same | after a power cycle: `0xFF`, 0.2 s, `0x11` |

## 20. Consistency assessment

How well the parts of this analysis hold together, after revision 6:

- **Solid** (code read instruction by instruction and confirmed on the module): protocol framing, ACK shapes, the
  configuration mode, its timeout and the wake-up path, the command table and handlers, the parameter table and its
  checks, the four threshold arrays and their roles per state, the state machine with its counters (23-frame presence
  check, hold timer, absence check), the decimation in state 2, the frequency table, the background reset and the
  zero frames, the restart at the end of calibration, the persistence in flash.
- **Solid in the code, not tried on purpose** (unsafe on the test module): the RX overflow and its crash rule, the
  `len` = 0 frame, 0x02 with 5 or more registers, 0x71–0x79 with 22 or more words, 0x64, distance frequency above the
  status frequency.
- **Inference**: PA12 switches the radar off; 0x0800F400 bit 0 is the running partition; the early wake-up after
  `0xFE` comes from a pending SPI1/DMA interrupt; the ICL1112 sends a constant bin 0; the meaning of the radar
  registers.
- **Contradicted by the module**: the calibration formula for gates 0–3 and the order of the confirm and still draws
  ([15.4](#154-threshold-calculation), O15). Everything else measured on the module agreed with the code, including
  numbers that were only computed before (state 1 window, hold time, periods, the TIM14 effect, the `0x65` length
  defect), which supports the rest of the static analysis. Earlier wrong conclusions that this pass corrected: "two
  command tables", "0x64 is a factory reset + reboot", "the overflow always locks up", "division by zero",
  "≈ 4.2 frames/s", "scan takes ≈ 95 %", "24-frame presence check window", "0x0800C804 is called when a frame
  arrives", "0x20001648 is an RX error flag", "+0x50 is a u16".
