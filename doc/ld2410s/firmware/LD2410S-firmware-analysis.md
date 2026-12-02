# HLK-LD2410S – firmware V1.1.1 analysis

Static analysis of the official Hi-Link firmware `HLK-LD2410S(new_1.1.1).bin` (50 944 B), from the archive
`HLK-LD2410S-The introduction of Updating Firmware(V1.1.1).zip`, published by Hi-Link on 30 Sep 2025.

- Source: https://drive.google.com/drive/folders/1wC8KC-DaNavNbpeVouZ1HdiBzZ9YrAcg
- Analysis date: 1 Dec 2026
- Status: static analysis, compared with the official protocol V1.00. Not tested on a device.
- Revision 2 (1 Dec 2026): full analysis of the engineering commands (0x01/0x02/0x12 = SPI access to the radar; 0x74/0x78; IAP 0x60–0x65). Correction: a software reset DOES EXIST (0x64), see 9.4.
- Revision 3 (2 Dec 2026): corrections only. The detailed process write-up (config structure and flash, the four per-state threshold arrays 0x72/0x74/0x76/0x78, energy, auto-threshold 0x09, state machine and distance, decompiled function list) is in sections 12–17 of the Serbian version `LD2410S-firmware-analiza.md`. Main corrections: thresholds **are stored in flash** (11.2), 0x64 **erases the parameters** and restores factory values (9.4, 11.4), auto-threshold ends with an MCU reset.
- Revision 5 (2 Dec 2026): aligned with [LD2410S-protocol-v1.1.1.md](LD2410S-protocol-v1.1.1.md); each point was checked in `decompiled/c/ld2410s_fw_v1.1.1.c` and the disassembly: record format of 0x01 and 0x12 and the 0x02 defect ([9.2](#92-engineering-commands-0x01-0x02-0x12--spi-access-to-the-radar-icl1112)); 0x65 does not set the ACK length ([9.3](#93-iap-group-0x60-0x61-0x64-0x65-firmware-update-over-uart)); new sections [9.5](#95-other-command-defects-revision-5) and [10.5](#105-wake-up-parser-and-uart-revision-5) with defects of the commands, wake-up, parser and UART; 0x20001648 is the wake flag (10.1). The other revision 5 changes (short-range threshold correction, calibration from the 24th frame, the 0x080067B4 loop and hold time, PA12, p5/p10 limits) are in sections 12–17 of the Serbian version.

## 1. Hardware and memory layout

| Item | Value |
|---|---|
| Radar SoC | ICL1112 (Iclegend), delivers complex range bins |
| MCU | Puya **PY32F0xx** (ARM Cortex-M0+, Thumb), SWD on J1; firmware strings `PY32_SPI_Read_Regs Error`, 128 B flash pages (revision 3) |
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

- `distance`: averaged (see section 4)
- `raw_distance`: the PDF says "reserved", but it is actually `gate × 70` cm, without averaging
- `E[i]` = `(uint32)(energy_float[i] × 100.0f)`

**Type 0x02 (len = 89), undocumented.** The same frame as the standard one, with additions:
- after the state comes a configuration byte (`cfg[0]`);
- after the distance come 15 B of internal fields: bytes of the structure at 0x2000149C (+0x42, +0x44, +0x40, +0x41), three u16 obtained from floats (+0x48, +0x4C, +0x50) through function 0x0800C144 (table `512/k` at 0x20000130), the values 0x20000C0A and 0x20000C0C, and `(0x20000C09 << 8) | 0x20001623`.

The meaning of these fields has not been determined.

**Type 0x03 (auto-threshold progress)**

```
F4 F3 F2 F1 | len | 03 | progress×100 u16 | F8 F7 F6 F5
```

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
| 3 | `case` at 0x0800CE74 | Automatic threshold: history of 16 frames × 16 gates at 0x200002CC (1 KB), counter 0x2000126C / 0x200002C8. When 0x2000126C > 7, each frame pushes `E` into the history with 0x0800C7B0 (see Distance). |

Details:
- `threshold[i]` is a u8 array at 0x20000D3C (in dB). Revision 3: it receives the array of the current detection state: 0 → 0x72, 1 → 0x74, 2 → 0x76 (hold), 3 → 0x78. The "mode" `cfg[0] & 0x0F` is the **detection state**, and the 0x200002CC history belongs to state 3, not to the auto-threshold.
- `minGate` is at `cfg+8`, `maxGate` at `cfg+6`. `cfg` = 0x200000D8, and a 10 B backup copy is at 0x200000E2.
- Default thresholds in the RW section (0x200000F0, 4 rows × 16 B), in dB:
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

- Commands 0x01, 0x02, 0x12 and the parameter groups 0x74/0x75 and 0x78/0x79
- Table 0x60–0x65 (probably IAP)
- Fields of the type 0x02 report
- Choice of the trigger or hold threshold in detection
- The value of `k` in the MTI filter (it comes from parameter `r1` at the call)
- Interface to the ICL1112 (SPI/DMA)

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
| 0x0074 (w) / 0x0075 (r) | 0x08003BC4 / 0x0800468C | additional 16-byte array in 0x2000149C, parallel to the trigger thresholds (0x72) |
| 0x0078 (w) / 0x0079 (r) | 0x08003BC4 / 0x0800468C | additional 16-byte array in 0x2000149C, parallel to the hold thresholds (0x76) |

The value format is the same as for 0x72/0x76: `(2B parameter + 4B value) × N`. The default threshold
table (0x200000F0) has 4 rows × 16, Revision 3: offsets are decoded (0x72 +0x00, 0x74 +0x10, 0x76 +0x20,
0x78 +0x30); each array is the threshold of one detection state (0x74 = state 1, candidate check; 0x78 = state 3,
countdown to absence).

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
| 0x0001 | 0x08005028 | **Register write with verification.** Payload: `sel u16 + {u8 reg, u8 padding, u16 value} × N`, `N=(len−4)/4` (revision 5; earlier wrongly "{u8 gate, u16 value}"). `sel << 1` is passed on as a "device address", which the SPI functions 0x0800ABC0/0x0800AB64 do not use; for `sel << 1 == 0x40` the empty function 0x0800BDD0 is also called. For each record: write through write_fn (0x0800DF38), a 10 ms pause, a read through read_fn (0x0800DF04) and a comparison (`value != read → status 1`, the loop goes on). A written register lasts only until the radar register table is written again: on `0xFE`, on a state change and after every wake-up (0x0800BED8, 0x080067B4). See [protocol 4.16](LD2410S-protocol-v1.1.1.md#416-0x0001-upis-registra-radara). |
| 0x0002 | 0x08004B78 | **Bulk register read, broken in V1.1.1.** Payload: `sel u16 + {u8 reg, u8 padding} × N`, `N=(len−4)/2`, limit `N < 501`. The intent is an ACK with `N × u16`, but the handler writes the values starting at the address of the local variable at sp+0x28 (which holds the output buffer pointer), not into the buffer (disasm 0x08004BFE–0x08004C46, revision 5). So the ACK carries N old words from 0x200010E4; N ≥ 5 overwrites the pointer to the input frame (sp+0x30), and N ≥ 11 also the return address (sp+0x3C), so a HardFault is expected. Do not use. See [protocol 4.17](LD2410S-protocol-v1.1.1.md#417-0x0002-čitanje-registara-radara). |
| 0x0012 | 0x08004F24 | **Write of 3 internal engineering parameters** (0x200016F0, 3×u16). Payload: `{u16 id, u32 value} × N`, `N=(len−2)/6`; the low 16 bits of the value go to 0x200016F0[id] for id 0, 1, 2 (revision 5; earlier wrongly "the sum of two bytes"). Any other id gives status 1, and the loop goes on. Not stored in flash. The only references to 0x200016F0 are in this handler, so the command has no visible effect. See [protocol 4.18](LD2410S-protocol-v1.1.1.md#418-0x0012-inženjerski-parametri). |

**Warning:** these commands write/read the radar chip registers directly. Wrong values can
disturb detection or calibration until the factory values are restored (see section 11). Use them only with the
register specification from Hi-Link / Iclegend. Not tested.

### 9.3. IAP group 0x60, 0x61, 0x64, 0x65 (firmware update over UART)

The second table (0x20000240) holds the IAP commands (in-application programming). All of them build the ACK through 0x0800AC20
and work with the flash parameter/upgrade pages 0x0800F400 and 0x0800F800. The precondition `0x0800AF64`
is simply "config mode enabled" (0x200010E0).

| cmd | handler | Action |
|---|---|---|
| 0x60 | 0x08006640 | "Ready for IAP" query: in config mode it returns an ACK with value 2, otherwise an error. |
| 0x61 | 0x0800668C | **Only reads** the word at 0x0800F400 (0x0800751E) and returns bit 0. It writes nothing (revision 4; earlier wrongly "write/erase"). The application never writes 0x0800F400, so the bootloader probably sets that word. |
| 0x64 | 0x08006744 | **Finalize + reset.** If config mode is enabled: it **erases** flash 0x0800F400 (1 page) and the parameter flash at 0x0800F800 (7 pages × 128 B; revision 3), then calls 0x0800B4BC, which does **SYSRESETREQ (SCB AIRCR = 0x05FA0004)** — the MCU restarts and does not return an ACK. If config mode is not enabled, it only returns the status. |
| 0x65 | 0x080066EC | Returns the word at 0x1FFF0E00 (0x080082E0), the **PY32 chip UID** (the "ID" on the Update Firmware page of the Hi-Link tool). Stops the config-mode timer and does not start it again, so after 0x65 config mode does not time out by itself (until `0xFE`). Defect (revision 5): the handler does not write the ACK length to 0x20000DD8, so the ACK goes out with the length of the previous reply (correct by chance after 0xFF or 0x60). See [protocol 4.20](LD2410S-protocol-v1.1.1.md#420-0x0065-iap-čitanje-id-a-čipa). |

### 9.4. A software reset DOES EXIST (correction of the earlier analysis)

Unlike the earlier conclusion in this analysis, **the firmware has a software reset that the host can reach.**
Function **0x0800B4BC** writes `0x05FA0004` to SCB AIRCR (SYSRESETREQ) and spins until the MCU restarts.
It is called by **IAP command 0x64** when config mode is enabled.

Practical consequences:
- **There is no "clean" reset command.** 0x64 is part of the IAP flow: before the reset it **erases** 0x0800F400 and the parameter
  flash 0x0800F800 (all thresholds and 0x70 parameters). After the restart the factory values are loaded and saved,
  so 0x64 is in fact a **factory reset + reboot**, not a simple reboot.
- The sequence that causes a reset: `0xFF` (enable config) → `0x64`. The response (ACK) does not arrive because the MCU
  restarts.
- In the lockup scenario (section 10) the RX state is already corrupted, so the device will probably not even parse
  0x64 — then only a hardware reset is left. But on a device that still receives commands, 0x64 is an in-band way
  to restart.
- There is also a second AIRCR reset block (0x0800B4D0), reached through 0x080084E8 at the end of auto-threshold 0x09:
  calibration always ends with a reset.

> Note: test 0x64 carefully — every call touches flash. For a routine reboot without a flash write,
> power cycling is still the cleanest.

### 9.5. Other command defects (revision 5)

From [LD2410S-protocol-v1.1.1.md](LD2410S-protocol-v1.1.1.md#81-defekti-firmware-a), each point checked in the code:

- **An unknown command gets no ACK** (0x08004240): the dispatcher does not find the command word in its table and sends
  nothing. The host sees a timeout.
- **The ACK shape depends on the value sent with 0xFF** (0x08004E48, 0x08006AA0): the value is kept in 0x20001620. If
  0xFF was sent without a value (`len` < 3) or with 0, all following ACKs have the old shape without the status word
  (`len = 2 + 2 × word_count`); 0x11 and the IAP commands are the exception, as they build their own ACK. The host
  should send 0xFF with `01 00`. See [protocol 3.2](LD2410S-protocol-v1.1.1.md#32-komandni-okvir-i-ack).
- **0x71–0x79 with 22 or more words** (disasm 0x0800468C): the reply buffer is 80 B at sp+0x28 and the word counter is at
  sp+0x7C; the 22nd value overwrites the counter. The result is a wrong ACK or a corrupted stack. Send at most 16 words
  per request.
- **0x70: write p10 before p5** (0x08003BC4): every write of p5 or p10 is checked against the current value of the
  other. The official example writes p5 first, which gives a wrong result when the range gets smaller (from p10 = 8,
  p5 = 12 to p10 = 2, p5 = 6: p5 is first corrected to 9 and stays there). p5 and p10 have no upper limit.
- **In normal operation 0xFE always puts detection back to state 0** (0x08004EC4 → 0x0800BED8): when the state is not
  locked (p0), the state 0 config is built and the history, distance and hold timer are cleared. After every config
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
- **The only reliable in-band reset** is IAP command 0x64 (section 9.4), but it writes to
  flash before the reset and works only if the device is "alive" enough to parse it. In the lockup state RX is corrupted,
  so 0x64 will usually not get processed.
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

From [LD2410S-protocol-v1.1.1.md](LD2410S-protocol-v1.1.1.md#311-config-mod-istek-i-buđenje), each point checked in the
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
(sections 2 and 9) is known, and none of them restores factory values. But there are three mechanisms that
in practice achieve the same effect.

> **Revision 3 (2 Dec 2026): subsections 11.1–11.5 below replace the earlier text, which was wrong about RAM-only
> thresholds. Details in sections 11–17 of the Serbian version.**

### 11.1. Built-in factory thresholds

The table at 0x200000F0 (4 rows × 16, dB) holds the factory values of the **four threshold arrays**, one per
detection state. `load_default_thresholds` (0x0800AD44) uses it **only when the parameter flash is empty**:

| Array (command) | Address | Table row | Factory values, gates 0–15 (dB) |
|---|---|---|---|
| 0x72 (state 0, trigger) | 0x2000149C | 3 | 48 42 36 34 32 31 31 31 31 31 31 31 31 31 31 31 |
| 0x74 (state 1, candidate check) | 0x200014AC | 0 | 43 40 35 35 33 33 30 30 30 30 30 30 30 30 30 30 |
| 0x76 (state 2, hold) | 0x200014BC | 1 | 45 42 36 33 32 28 28 28 28 28 28 28 28 28 28 28 |
| 0x78 (state 3, countdown) | 0x200014CC | 2 | 42 38 29 28 28 25 25 25 25 25 25 25 25 25 25 25 |

Hold is an absolute threshold in dB, not a value relative to the trigger.

### 11.2. Persistence in flash

The whole working structure (0x2000149C, 0x5C bytes: four threshold arrays and the 0x70 parameters) is **stored in
flash** at 0x0800F804 (length word at 0x0800F800). It is saved after **every** 0x70/0x72/0x74/0x76/0x78 command and
at the end of auto-threshold, and loaded at boot. **A power cycle does not restore the factory thresholds.** The
report type (0x7A) is not stored: after every boot the device sends minimal reports.

### 11.3. Recalibration: auto-threshold (0x09)

0x09 measures the room, sets all four arrays to `round(dB(max energy seen)) + factor`, saves them to flash and
**resets the MCU**. Gates with no energy get ~40–41 dB + factor.

```
FD FC FB FA | 08 00 | 09 00 | 02 00 | 01 00 | 78 00 | 04 03 02 01
             len      cmd     trig.f  hold.f  scan(s)
```

### 11.4. Deterministic restore of factory values

> Revision 4: 0x60/0x65/0x61/0x64 are the order in which the Hi-Link tool starts an upgrade (query, UID, flag,
> erase + reset). 0x64 also erases the flag at 0x0800F400, which the application only reads. The bootloader (about
> 11 KB before 0x08002C00) is not in the .bin file, so it is **not checked** whether after 0x64 it starts the
> application or stays in the bootloader and waits for new firmware. If it stays, the radar does not run until
> firmware is loaded with the tool. The safest way to the factory state is therefore an **upgrade with the official
> .bin file through the Hi-Link tool** (which sends 0x64 itself): new firmware, empty parameter flash, factory
> values on the first boot, serial number kept.

1. **`0xFF` → `0x64`**: erases the parameter flash and resets; the next boot loads and saves all factory values.
   The serial number (0x0800FB80) is kept. No ACK arrives.
2. Write all four arrays (0x72, 0x74, 0x76, 0x78) with the values from 11.1, then `0xFE`.
3. Auto-threshold 0x09 when the goal is thresholds for the current room.

### 11.5. Check on a device

1. Read 0x73, change it with 0x72, power cycle, read 0x73 again: the changed value is expected.
2. `0xFF` → `0x64`, wait for the restart, read 0x73/0x75/0x77/0x79: the values from 11.1 are expected.

> Static analysis; confirm on a device before relying on it.
