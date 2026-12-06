# LD2410S — command and memory reference (from the analysis of firmware V1.1.1)

## Command dispatcher table (RAM 0x20000150, 24 entries of 12 B, ended by 0xFFFF at 0x20000270)

Entries 0-19: cmd, u32 handler, u32 0. Entries 20-23 (0x20000240, IAP): id, u32 0, u32 handler.

| cmd | handler | Description |
|---|---|---|
| 0x00FF | 0x08004E49 | Enable config |
| 0x00FE | 0x08004EC5 | End config (state 0 unless locked) |
| 0x0000 | 0x08004D09 | Read FW version |
| 0x0012 | 0x08004F25 | Write 3 eng params 0x200016F0 (undoc, no effect) |
| 0x0001 | 0x08005029 | SPI radar reg write+verify (undoc) |
| 0x0002 | 0x08004B79 | SPI radar reg bulk read (undoc, broken) |
| 0x0010 | 0x08005149 | Write serial |
| 0x0011 | 0x08004C89 | Read serial |
| 0x007A | 0x08004D79 | Switch output mode |
| 0x0009 | 0x08004D79 | Auto-threshold (calibration) |
| 0x0070 | 0x08003BC5 | Write parameters |
| 0x0072 | 0x08003BC5 | Write trigger (state 0 clear) |
| 0x0074 | 0x08003BC5 | Write confirm (state 1 presence check, undoc) |
| 0x0076 | 0x08003BC5 | Write hold (state 2 presence) |
| 0x0078 | 0x08003BC5 | Write still (state 3 absence check, undoc) |
| 0x0071 | 0x0800468D | Read parameters |
| 0x0073 | 0x0800468D | Read trigger |
| 0x0075 | 0x0800468D | Read confirm (undoc) |
| 0x0077 | 0x0800468D | Read hold |
| 0x0079 | 0x0800468D | Read still (undoc) |
| 0x0065 | 0x080066ED | IAP read chip UID word 0x1FFF0E00 |
| 0x0061 | 0x0800668D | IAP read flag word 0x0800F400 bit 0 |
| 0x0060 | 0x08006641 | IAP ready query |
| 0x0064 | 0x08006745 | IAP: erase 0x0800F400 + param flash, SYSRESETREQ |

## Factory thresholds (0x200000F0, 4 rows x16, dB)

row0 -> confirm 0x74 (state 1): [43, 40, 35, 35, 33, 33, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30]
row1 -> hold 0x76 (state 2): [45, 42, 36, 33, 32, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28]
row2 -> still 0x78 (state 3): [42, 38, 29, 28, 28, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25]
row3 -> trigger 0x72 (state 0): [48, 42, 36, 34, 32, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31]

## Key RAM/flash addresses

0x200000D8  cfg: +0 state, +2 period, +4 N, +6 maxGate, +8 minGate
0x200000F0  factory thresholds 4x16
0x20000150  command dispatcher table
0x20000240  IAP entries 20-23 of the same table
0x200000C0  rand() seed (0 at boot)
0x20000D3C  active thresholds per gate (u8 dB)
0x20000EDC  MTI background complex float x16
0x2000099C  raw chirps int16 I/Q
0x20001270  averaged complex bins
0x200012F0  energy E[16] float
0x20000C8C  output structure
0x2000149C  working structure 0x5C B (in flash): trigger 0x72
0x200014AC  confirm 0x74
0x200014BC  hold 0x76
0x200014CC  still 0x78
0x200014DC  parameters 0x70, words 0x06,0x07,0x05,0x01,0x0A, then 0x0B,0x0C,0x02 (u32), 0x03,0x04,0x08,0x09 (u8), 0x0D (u16)
0x200002CC  history of 16 frames x16 gates (state 3, calibration)
0x20000C0A  hold timer (frames)
0x20000C0C  state 3 counter
0x20000CD4  report type (0x7A; 3 = calibration)
0x200015D0  SPI driver context (radar)
0x20001640  write/read callback pair for 0x01/0x02
0x20001648  UART wake flag (EXTI sets it, USART IRQ drops bytes while set)
0x200010E0  configuration mode flag
0x200007E0  ACK TX buffer 128B
0x200010E4  ACK data buffer 256B
0x200011E4  RX work buffer 128B (unbounded copy target); 0x20001268 ACK send fn pointer
0x20000DDA  calibration frame counter
0x2000095C  calibration max_A (max_B 0x2000091C, max_C 0x200008DC)
0x200016FC  IDLE flag
0x20001708  RX buffer 128B
0x20001788  RX write index (+128 from the buffer!)
0x2000164B  UART TX buffer
0x200016F0  3 eng parameters (cmd 0x12)
0x0800ED58  flash descriptor: write_fn=0x0800ABC0, read_fn=0x0800AB64
0x0800F400  IAP flash page
0x0800F800  param flash: length (0x5C), data from 0x0800F804, 7 pages x128B
0x0800FB80  serial number: length, data from 0x0800FB84
0x0800B4BC  SYSRESETREQ (called by cmd 0x64)
0x0800B4D0  SYSRESETREQ at the end of calibration
0x08002C00  application base (to 0x0800F2FF)
