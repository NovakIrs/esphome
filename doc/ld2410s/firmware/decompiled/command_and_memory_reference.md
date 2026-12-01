# LD2410S — referenca komandi i memorije (iz analize firmware-a V1.1.1)

## Tabela dispečera komandi (RAM 0x20000150, zapisi 12B: cmd,u32 handler,u32 0)

| 0x00FF | 0x08004E49 | Enable config |
| 0x00FE | 0x08004EC5 | End config |
| 0x0000 | 0x08004D09 | Read FW version |
| 0x0012 | 0x08004F25 | Write 3 eng params 0x200016F0 (undoc) |
| 0x0001 | 0x08005029 | SPI radar reg write+verify (undoc) |
| 0x0002 | 0x08004B79 | SPI radar reg bulk read (undoc) |
| 0x0010 | 0x08005149 | Write serial |
| 0x0011 | 0x08004C89 | Read serial |
| 0x007A | 0x08004D79 | Switch output mode |
| 0x0009 | 0x08004D79 | Auto-threshold |
| 0x0070 | 0x08003BC5 | Write params(generic) |
| 0x0072 | 0x08003BC5 | Write thr state 0 (trigger) |
| 0x0074 | 0x08003BC5 | Write thr state 1 (undoc) |
| 0x0076 | 0x08003BC5 | Write thr state 2 (hold) |
| 0x0078 | 0x08003BC5 | Write thr state 3 (undoc) |
| 0x0071 | 0x0800468D | Read params(generic) |
| 0x0073 | 0x0800468D | Read thr state 0 (trigger) |
| 0x0075 | 0x0800468D | Read thr state 1 (undoc) |
| 0x0077 | 0x0800468D | Read thr state 2 (hold) |
| 0x0079 | 0x0800468D | Read thr state 3 (undoc) |

## Druga tabela (RAM 0x20000240, IAP): id,u32 0,u32 handler

| 0x65 | 0x080066ED | IAP read chip UID 0x1FFF0E00 |
| 0x61 | 0x0800668D | IAP read flag word 0x0800F400 |
| 0x60 | 0x08006641 | IAP ready query |
| 0x64 | 0x08006745 | IAP finalize: erase 0x0800F400 + param flash, SYSRESETREQ |
| 0xFFFF | 0x00000000 | ? |
| 0x01 | 0x00000000 | ? |

## Fabrički pragovi (0x200000F0, 4 reda x16, dB)

red0 -> niz 0x74 (stanje 1): [43, 40, 35, 35, 33, 33, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30]
red1 -> niz 0x76 (stanje 2, hold): [45, 42, 36, 33, 32, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28]
red2 -> niz 0x78 (stanje 3): [42, 38, 29, 28, 28, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25]
red3 -> niz 0x72 (stanje 0, trigger): [48, 42, 36, 34, 32, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31]

## Ključne RAM/flash adrese

0x200000D8  cfg: +0 stanje, +2 period, +4 N, +6 maxGate, +8 minGate
0x200000F0  fabricki pragovi 4x16
0x20000150  tabela dispecera komandi
0x20000240  IAP tabela
0x20000D3C  aktivni pragovi po gejtu (u8 dB)
0x20000EDC  MTI pozadina complex float x16
0x2000099C  sirovi cirpovi int16 I/Q
0x20001270  usrednjeni complex binovi
0x200012F0  energija E[16] float
0x20000C8C  izlazna struktura
0x2000149C  radna struktura 0x5C B (u flesu): niz 0x72 / stanje 0
0x200014AC  niz 0x74 / stanje 1
0x200014BC  niz 0x76 / stanje 2 (hold)
0x200014CC  niz 0x78 / stanje 3
0x200014DC  parametri 0x70 (p6,p7,p5,p1,p10,p11,p12,p2,p3,p4,p8,p9,p13)
0x200002CC  istorija 16 okvira x16 gejtova (stanje 3, kalibracija)
0x20000C0A  hold tajmer (okviri)
0x20000C0C  brojac stanja 3
0x20000CD4  tip izvestaja (0x7A; 3 = kalibracija)
0x200015D0  SPI drajver kontekst (radar)
0x20001640  callback par write/read za 0x01/0x02
0x20001648  RX error flag
0x200016FC  IDLE flag
0x20001708  RX bafer 128B
0x20001788  RX write index (+128 od bafera!)
0x2000164B  UART TX bafer
0x200016F0  3 eng parametra (cmd 0x12)
0x0800ED58  flash deskriptor: write_fn=0x0800ABC0, read_fn=0x0800AB64
0x0800F400  IAP flash stranica
0x0800F800  param flash: duzina (0x5C), podaci od 0x0800F804, 7 stranica x128B
0x0800FB80  serijski broj: duzina, podaci od 0x0800FB84
0x0800B4BC  SYSRESETREQ (zove cmd 0x64)
0x08002C00  baza aplikacije
