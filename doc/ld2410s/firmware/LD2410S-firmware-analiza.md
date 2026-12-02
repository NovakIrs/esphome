# HLK-LD2410S – analiza firmware-a V1.1.1

Statička analiza zvaničnog Hi-Link firmware-a `HLK-LD2410S(new_1.1.1).bin` (50 944 B), iz arhive
`HLK-LD2410S-The introduction of Updating Firmware(V1.1.1).zip`, koju je Hi-Link objavio 30. 9. 2025.

- Izvor: https://drive.google.com/drive/folders/1wC8KC-DaNavNbpeVouZ1HdiBzZ9YrAcg
- Datum analize: 1. 12. 2026.
- Status: statička analiza, upoređena sa zvaničnim protokolom V1.00. Nije testirano na uređaju.
- Revizija 2 (1. 12. 2026.): kompletna analiza inženjerskih komandi (0x01/0x02/0x12 = SPI pristup radaru; 0x74/0x78; IAP 0x60–0x65). Ispravka: softverski reset POSTOJI (0x64), vidi 9.4.
- Revizija 3 (2. 12. 2026.): procesi iz Ghidra dekompilacije, odeljci [12](#12-konfiguraciona-struktura-0x2000149c-i-fleš)–[17](#17-dekompajlirane-funkcije): konfiguracija i fleš, četiri niza pragova po stanju (0x72/0x74/0x76/0x78), energija, kalibracija 0x09, mašina stanja i udaljenost. Ispravke: pragovi se **čuvaju u flešu** (11.2), 0x64 **briše parametre** i vraća fabričke vrednosti (11.4), kalibracija se završava restartom (15.4).
- Revizija 5 (2. 12. 2026.): usklađeno sa [LD2410S-protocol-v1.1.1.md](LD2410S-protocol-v1.1.1.md), svaka tačka proverena u `decompiled/c/ld2410s_fw_v1.1.1.c` i disasembleru: format zapisa 0x01 i 0x12 i defekt 0x02 ([9.2](#92-inženjerske-komande-0x01-0x02-0x12--spi-pristup-radaru-icl1112)); 0x65 ne postavlja dužinu ACK-a ([9.3](#93-iap-grupa-0x60-0x61-0x64-0x65-firmware-update-preko-uart-a)); novi odeljci [9.5](#95-ostali-defekti-komandi-revizija-5) i [10.5](#105-buđenje-parser-i-uart-revizija-5) sa defektima komandi, buđenja, parsera i UART-a; 0x20001648 je flag buđenja (10.1); p5 i p10 bez gornje granice (12.2); korekcija kratkog dometa deluje samo u zaključanim stanjima ([13.2](#132-gde-se-upisuje-i-kada-deluje)); kalibracija pamti maksimume od 24. okvira ([15.2](#152-obrada-okvira-0x080039a8)); petlja 0x080067B4 i trajanje hold-a, kao zaključak ([14.3](#143-izveštaj), [16.3](#163-mašina-stanja-0x0800c9dc--0x0800c830), [17.3](#173-nerazjašnjeno)); PA12 ([16.4](#164-izveštavano-stanje-i-pin-ot2)).

## 1. Hardver i raspored memorije

| Stavka | Vrednost |
|---|---|
| Radarski SoC | ICL1112 (Iclegend), daje kompleksne range-binove |
| MCU | Puya **PY32F0xx** (ARM Cortex-M0+, Thumb), SWD na J1; stringovi `PY32_SPI_Read_Regs Error` u firmware-u, fleš stranica 128 B, GPIO 0x50000000 (revizija 3) |
| Baza aplikacije | **0x08002C00** (pre nje je IAP bootloader, oko 11 KB) |
| Početni SP | 0x20001B98 (oko 7 KB RAM-a) |
| Reset handler | 0x08002CD5 |
| Default handler | 0x08002CE7 (`b .`) |
| Kompajler | ARM Compiler (scatter-load, komprimovana RW sekcija), bez optimizacije (-O0) |

**Scatter-load tabela** (na 0x0800F208):

| src | dst | size | funkcija |
|---|---|---|---|
| 0x0800F228 | 0x20000000 | 0x288 | 0x080036F0 (decompress) |
| 0x0800F300 | 0x20000288 | 0x1910 | zero-init |

Konstante protokola (zaglavlja, tabela komandi, podrazumevani pragovi) postoje samo u **komprimovanoj** RW
sekciji. Pretraga sirovog bin-a ih zato ne nalazi na mestu gde ih kod koristi. Raspakivanje radi
`decompress_rw.py`.

### Runtime helperi (ARM AEABI, soft-float)

| Adresa | Funkcija |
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

Imena su izvedena iz upotrebe (konteksta), a ne iz simbola.

## 2. UART protokol (115200 8N1, little-endian)

### Komandni okvir

```
FD FC FB FA | len u16 | cmd u16 | payload | 04 03 02 01
ACK:          len u16 | (cmd | 0x0100) u16 | status u16 (0 = OK) | podaci
```

Statusna reč postoji samo ako je 0xFF poslat sa vrednošću ≠ 0 (revizija 5, [9.5](#95-ostali-defekti-komandi-revizija-5)).

### Tabela dispečera (RAM 0x20000150, zapisi od 12 B: `{u32 cmd, u32 handler, u32 0}`)

| cmd | handler | Opis | U PDF-u |
|---|---|---|---|
| 0x00FF | 0x08004E49 | Enable configuration | da |
| 0x00FE | 0x08004EC5 | End configuration | da |
| 0x0000 | 0x08004D09 | Read firmware version | da |
| 0x0010 | 0x08005149 | Write serial number | da |
| 0x0011 | 0x08004C89 | Read serial number | da |
| 0x0009 | 0x08004D79 | Auto-threshold | da |
| 0x007A | 0x08004D79 | Switch output mode | da |
| 0x0070 / 0x0072 / 0x0074 / 0x0076 / 0x0078 | 0x08003BC5 | Write param grupe (generic / trigger / **?** / hold / **?**) | 0x74 i 0x78 nisu |
| 0x0071 / 0x0073 / 0x0075 / 0x0077 / 0x0079 | 0x0800468D | Read param grupe | 0x75 i 0x79 nisu |
| 0x0001 | 0x08005029 | **nedokumentovano** | ne |
| 0x0002 | 0x08004B79 | **nedokumentovano** | ne |
| 0x0012 | 0x08004F25 | **nedokumentovano** | ne |

Druga tabela (RAM 0x20000240, format `{u32 id, u32 0, u32 handler}`) je verovatno IAP / upgrade:

| id | handler |
|---|---|
| 0x60 | 0x08006641 |
| 0x61 | 0x0800668D |
| 0x64 | 0x08006745 |
| 0x65 | 0x080066ED |

Zaglavlje i rep komandnog okvira su u RAM-u na 0x200000CE (`FD FC FB FA`) i 0x200000D2 (`04 03 02 01`).

### Izveštajni okviri (graditelj okvira: 0x08006D20, TX bafer: 0x2000164B)

Tip bira funkcija 0x0800775C (0 = minimalni).

**Minimalni**

```
6E | stanje u8 (donja 4 bita) | udaljenost u16 [cm] | 62
```

Stanje: 0/1 = nema nikoga, 2/3 = prisutnost.

**Standardni (tip 0x01, len = 70)**

```
F4 F3 F2 F1 | 46 00 | 01 | stanje u8 | udaljenost u16 | raw_udaljenost u16 | E[0..15] u32 × 16 | F8 F7 F6 F5
```

- `udaljenost`: usrednjena (vidi odeljak 4)
- `raw_udaljenost`: u PDF-u stoji "reserved", a zapravo je `gejt × 70` cm, bez usrednjavanja
- `E[i]` = `(uint32)(energija_float[i] × 100.0f)`

**Tip 0x02 (len = 89), nedokumentovano.** Isti okvir kao standardni, uz dodatke:
- posle stanja ide bajt konfiguracije (`cfg[0]`);
- posle udaljenosti ide 15 B internih polja: bajtovi strukture na 0x2000149C (+0x42, +0x44, +0x40, +0x41), tri u16 dobijena iz float-ova (+0x48, +0x4C, +0x50) kroz funkciju 0x0800C144 (tabela `512/k` na 0x20000130), vrednosti 0x20000C0A i 0x20000C0C, i `(0x20000C09 << 8) | 0x20001623`.

Tačan raspored polja je u [17.2](#172-izveštaj-tipa-2-len-89-inženjerski--raspored) (revizija 3).

**Tip 0x03 (napredak automatskog praga)**

```
F4 F3 F2 F1 | len | 03 | progress×100 u16 | F8 F7 F6 F5
```

Napredak je procenat 0–100, vidi [15.3](#153-napredak-izveštaj-tipa-3).

## 3. Lanac obrade signala: od radara do energije

Glavna petlja je na 0x08003A2C–0x08003AD8. Kad stigne okvir sa SoC-a, poziva se 0x0800C804.

1. **Akvizicija.** Radarski SoC (ICL1112) isporučuje po čirpu 16 kompleksnih range-binova kao int16 I/Q,
   64 B po čirpu, u bafer 0x2000099C + k·64. MCU **ne** radi FFT.
2. **Uklanjanje statičke pozadine (MTI)**, funkcija 0x0800D8A8, posebno za svaki bin i za I i Q:
   ```
   bg = x / 2^k + bg · (2^k − 1) / 2^k      // eksponencijalni IIR, alfa = 1/2^k
   y  = (int16)(x − bg)
   ```
   Na prvom pozivu (ili kada je postavljen reset flag 0x20001649) radi se samo `bg = x`, a izlaz je 0.
   `k = 3` u stanjima 0–2, `k = 6` u stanju 3; reset pri svakoj promeni stanja ([14.2](#142-obrada-0x08003a00--coherent_average-0x0800af80)).
   Pozadina se čuva u 0x20000EDC (16 × {float re, float im}). Rezultat se kopira nazad preko ulaznog čirpa.
3. **Koherentno usrednjavanje**, funkcija 0x0800AF80, za čirpove `k = skip .. N−1` (`N = cfg+4`):
   ```
   C[i].re += y_k[i].I / (N − skip)
   C[i].im += y_k[i].Q / (N − skip)
   ```
   Akumulator je na 0x20001270 (16 × complex float).
4. **Amplituda**, funkcija 0x0800D5F8 (`arm_cmplx_mag_f32`):
   ```
   E[i] = sqrt(re² + im²)          → 0x200012F0 (16 × float)
   ```
5. **Kopiranje u izlaznu strukturu**, funkcija 0x080070E4: `E` ide u 0x20000C8C + 8 + 4·i. U režimu 3 sa
   pod-režimom ≠ 2 kopira se iz alternativnog niza 0x20000288.
6. **Slanje** (0x08006D20): `uint32(E[i] · 100)`.

## 4. Detekcija cilja

Funkcija 0x0800CDBC izračuna `E` (`arm_cmplx_mag_f32`), pa bira logiku po režimu `cfg[0] & 0x0F` u `switch`-u
(jump tabela). Samo režimi 0 i 2 pozivaju posebnu funkciju; režimi 1 i 3 su `case` blokovi unutar 0x0800CDBC
(0x0800CE04 i 0x0800CE74 su adrese tih blokova, a ne funkcije):

| Režim | Kod | Logika |
|---|---|---|
| 0, 2 | funkcija 0x0800B4EC | Za gejt `i = minGate .. maxGate−1`: `dB = 20·log10(E[i] + 0.001)`. Cilj je **prvi** gejt gde je `dB ≥ prag[i]` **i** `E[i] ≥ E[i−1]`, `E[i] ≥ E[i+1]` (lokalni maksimum; na rubovima se proverava samo unutrašnji sused). |
| 1 | `case` na 0x0800CE04 | Prvi gejt gde je `20·log10(E[i] + 0.001) ≥ prag[i]`, bez provere suseda. |
| 3 | `case` na 0x0800CE74 | Automatski prag: istorija 16 okvira × 16 gejtova u 0x200002CC (1 KB), brojač 0x2000126C / 0x200002C8. Kad je 0x2000126C > 7, svaki okvir upisuje `E` u istoriju preko 0x0800C7B0 (vidi Udaljenost). |

Detalji:
- `prag[i]` je u8 niz na 0x20000D3C (u dB). U njega se kopira niz tekućeg stanja: 0 → 0x72, 1 → 0x74, 2 → 0x76 (hold), 3 → 0x78 ([13.2](#132-gde-se-upisuje-i-kada-deluje)). „Režim" `cfg[0] & 0x0F` je **stanje detekcije** ([16](#16-detekcija-prisustva-i-izračun-udaljenosti)), a niz 0x200002CC nije automatski prag, nego istorija stanja 3.
- `minGate` je na `cfg+8`, `maxGate` na `cfg+6`. `cfg` = 0x200000D8, a rezervna kopija od 10 B je na 0x200000E2.
- Podrazumevani pragovi u RW sekciji (0x200000F0, 4 reda × 16 B), u dB (redom fabrički za 0x74, 0x76, 0x78, 0x72, vidi [11.1](#111-ugrađeni-fabrički-pragovi)):
  ```
  2B 28 23 23 21 21 1E 1E 1E 1E 1E 1E 1E 1E 1E 1E   (43 40 35 35 33 33 30 ...)
  2D 2A 24 21 20 1C 1C ...                          (45 42 36 33 32 28 ...)
  2A 26 1D 1C 1C 19 19 ...                          (42 38 29 28 28 25 ...)
  30 2A 24 22 20 1F 1F ...                          (48 42 36 34 32 31 ...)
  ```

### Udaljenost (0x080070E4)

- `raw = gejt × 70` cm, odnosno 0,7 m po gejtu.
- Kad je cilj prisutan, `raw` se upisuje u istoriju od 10 × u16 (0x20001484). To je bafer sa **pomeranjem**, a ne
  kružni: 0x0800C7B0 (`history_shift_push(buf, item, count, item_size)`) pomera sve elemente za jedno mesto ulevo
  pomoću `memcpy` i upisuje novu vrednost na kraj (indeks 9). 0x200016CB broji važeće elemente (najviše 10).
- Izveštena udaljenost dolazi iz 0x0800B1F0 (`distance_average`) nad poslednjih `count` elemenata, na kopiji
  istorije: za manje od 5 vrednosti to je običan prosek; inače se kopija sortira (bubble sort) i usrednjavaju se samo
  srednje vrednosti (3–4 vrednosti kad je `count` < 9, 5–6 kad je `count` ≥ 9), pa se odbacuju krajnje vrednosti.
- Kad nema cilja (ili je stanje 0x10 / 0x13), bafer i udaljenost se resetuju na 0.

## 5. Praktična konverzija na strani hosta

```c
// v = u32 energija iz standardnog izveštaja
float E  = v / 100.0f;
float dB = 20.0f * log10f(E + 0.001f);   // uporedivo direktno sa trigger/hold pragovima (0x72/0x76)
```

## 6. Ključne RAM adrese

| Adresa | Sadržaj |
|---|---|
| 0x200000D8 | cfg (režim, N, maxGate, minGate, ...) |
| 0x200000E2 | rezervna kopija cfg |
| 0x20000130 | u16 tabela `512/k` |
| 0x20000150 | tabela dispečera komandi |
| 0x20000240 | druga tabela (IAP?) |
| 0x2000099C | sirovi čirpovi (int16 I/Q, 64 B po čirpu) |
| 0x20000D3C | pragovi po gejtu (u8, dB) |
| 0x20000EDC | MTI pozadina (complex float × 16) |
| 0x20001270 | usrednjeni kompleksni binovi |
| 0x200012F0 | energija E[16] (float) |
| 0x20000C8C | izlazna struktura: +0 flag, +1 stanje, +2 raw dist, +4 dist, +8 E[16] |
| 0x20001484 | bafer istorije udaljenosti (10 × u16) |
| 0x2000164B | UART TX bafer |

## 7. Otvorena pitanja

Stanje posle revizije 3: komande 0x01/0x02/0x12 i IAP su u odeljku 9; 0x74/0x78, izbor praga, `k` i tip 0x02 u
odeljcima 12–17. Otvoreno je ono što je navedeno u [17.3](#173-nerazjašnjeno).

## 8. Reprodukcija

```bash
pip install capstone unicorn
# raspakovati fw.bin iz zvanicne zip arhive
python decompress_rw.py fw.bin        # -> rw.bin (RW sekcija, 0x20000000)
python fwdis.py "dfun(0x08006D20)"    # graditelj izvestajnih okvira
python fwdis.py "dfun(0x0800CDBC)"    # glavni algoritam
```

U `fwdis.py`: `dfun(addr)` disasemblira funkciju do `pop {..., pc}`, `callers(addr)` pronalazi BL pozive,
a `users(val)` pronalazi funkcije čiji literal pool sadrži datu vrednost.

---

## 9. Nedokumentovane inženjerske komande (potpuna analiza)

Pored komandi iz zvaničnog protokola V1.00, tabela dispečera (RAM 0x20000150) i druga tabela
(0x20000240) sadrže komande kojih nema u PDF-u. Format okvira je isti: `FD FC FB FA | len | cmd |
payload | 04 03 02 01`. **Svi handleri prvo proveravaju config-enable flag 0x200010E0** (postavlja se
sa `0xFF`, briše sa `0xFE`), pa se nedokumentovane komande ne mogu aktivirati u normalnom radu.

### 9.1. Dodatne parametarske grupe (0x74/0x75, 0x78/0x79)

Dele handlere sa dokumentovanim pragovima: upis 0x08003BC4 (sa 0x72/0x76), čitanje 0x0800468C (sa
0x73/0x77). Handler za upis grana se po komandnoj reči i piše u konfiguracionu strukturu **0x2000149C**,
u različite 16-bajtne podregione (`strb r0, [0x2000149C + offset]`), gde je offset izveden iz komandne
reči i parametarske reči. 0x70 je poseban (piše i cfg na 0x200000D8).

| cmd | handler | cilj |
|---|---|---|
| 0x0074 (w) / 0x0075 (r) | 0x08003BC4 / 0x0800468C | 0x200014AC (+0x10): pragovi stanja 1 (provera kandidata) |
| 0x0078 (w) / 0x0079 (r) | 0x08003BC4 / 0x0800468C | 0x200014CC (+0x30): pragovi stanja 3 (odbrojavanje do odsustva) |

Format vrednosti je isti kao 0x72/0x76: `(2B gejt + 4B vrednost) × N`. Revizija 3: offseti su dekodovani
(0x72 +0x00, 0x74 +0x10, 0x76 +0x20, 0x78 +0x30), a svaki niz je prag jednog stanja detekcije; vidi
[odeljak 13](#13-komande-za-pragove-po-gejtu-0x72-0x74-0x76-0x78).

### 9.2. Inženjerske komande 0x01, 0x02, 0x12 — SPI pristup radaru (ICL1112)

Ovo su **direktni registarski pristup radarskom front-end čipu preko SPI-ja**, ne RAM parametri. Firmware
koristi par callback-ova (write/read) registrovan u tabeli 0x20001640 iz deskriptora u flešu 0x0800ED58
(`write_fn=0x0800ABC0`, `read_fn=0x0800AB64`). Transfer ide preko SPI drajvera (kontekst 0x200015D0,
timeout 5000), u 3-bajtnim okvirima:

- **Write** (0x0800ABC0): šalje `{reg, hi, lo}` — 16-bitni upis u registar `reg`.
- **Read** (0x0800AB64): šalje `{reg | 0x80, 0, 0}` — bit 0x80 je SPI „read" flag; rezultat je
  `(bajt1 << 8) | bajt2`, 16-bitna vrednost registra.

| cmd | handler | Funkcija |
|---|---|---|
| 0x0001 | 0x08005028 | **Registarski upis sa verifikacijom.** Payload: `sel u16 + {u8 reg, u8 popuna, u16 vrednost} × N`, `N=(len−4)/4` (revizija 5; ranije pogrešno „{u8 gejt, u16 vrednost}"). `sel << 1` se prosleđuje kao „adresa uređaja", koju SPI funkcije 0x0800ABC0/0x0800AB64 ne koriste; za `sel << 1 == 0x40` poziva se i prazna funkcija 0x0800BDD0. Za svaki zapis: upis preko write_fn (0x0800DF38), pauza 10 ms, čitanje preko read_fn (0x0800DF04) i poređenje (`vrednost != pročitano → status 1`, obrada se nastavlja). Upisan registar važi samo do sledećeg upisa tabele registara radara: na `0xFE`, pri promeni stanja i posle svakog buđenja (0x0800BED8, 0x080067B4). Vidi [protokol 4.16](LD2410S-protocol-v1.1.1.md#416-0x0001-upis-registra-radara). |
| 0x0002 | 0x08004B78 | **Bulk registarsko čitanje, neispravno u V1.1.1.** Payload: `sel u16 + {u8 reg, u8 popuna} × N`, `N=(len−4)/2`, ograničenje `N < 501`. Namera je ACK sa `N × u16`, ali handler upisuje pročitane vrednosti od adrese lokalne promenljive na sp+0x28 (koja čuva pokazivač izlaznog bafera), a ne u bafer (disasm 0x08004BFE–0x08004C46, revizija 5). ACK zato nosi N zatečenih reči iz 0x200010E4; za N ≥ 5 prepisuje se pokazivač na ulazni okvir (sp+0x30), a za N ≥ 11 i adresa povratka (sp+0x3C), pa se očekuje HardFault. Ne koristiti. Vidi [protokol 4.17](LD2410S-protocol-v1.1.1.md#417-0x0002-čitanje-registara-radara). |
| 0x0012 | 0x08004F24 | **Upis 3 interna inženjerska parametra** (0x200016F0, 3×u16). Payload: `{u16 id, u32 vrednost} × N`, `N=(len−2)/6`; donjih 16 bita vrednosti ide u 0x200016F0[id] za id 0, 1, 2 (revizija 5; ranije pogrešno „zbir dva bajta"). Drugi id daje status 1, a obrada se nastavlja. Ne čuva se u flešu. Jedine reference na 0x200016F0 su u ovom handleru, pa komanda nema vidljiv efekat. Vidi [protokol 4.18](LD2410S-protocol-v1.1.1.md#418-0x0012-inženjerski-parametri). |

**Upozorenje:** ove komande pišu/čitaju registre radarskog čipa direktno. Pogrešne vrednosti mogu
poremetiti detekciju ili kalibraciju dok se ne vrate fabričke (vidi odeljak 11). Koristiti samo uz
specifikaciju registara od Hi-Link-a / Iclegend-a. Nije testirano.

### 9.3. IAP grupa 0x60, 0x61, 0x64, 0x65 (firmware update preko UART-a)

Druga tabela (0x20000240) nosi IAP komande (in-application programming). Sve grade ACK preko 0x0800AC20
i rade sa fleš parametarskim/upgrade stranicama 0x0800F400 i 0x0800F800. Precondition `0x0800AF64`
je prosto „config mod uključen" (0x200010E0).

| cmd | handler | Radnja |
|---|---|---|
| 0x60 | 0x08006640 | Upit „spreman za IAP": u config modu vraća ACK sa vrednošću 2, inače grešku. |
| 0x61 | 0x0800668C | **Samo čita** reč na 0x0800F400 (0x0800751E) i vraća bit 0. Ništa ne upisuje (revizija 4; ranije pogrešno „upis/brisanje"). Aplikacija nigde ne upisuje 0x0800F400, pa tu reč verovatno postavlja bootloader. |
| 0x64 | 0x08006744 | **Finalizacija + reset.** Ako je config mod uključen: **briše** fleš 0x0800F400 (1 stranica) i parametarski fleš 0x0800F800 (7 stranica × 128 B; revizija 3, ranije pogrešno „upis 7-bajtnog zapisa"), zatim pozove 0x0800B4BC koji radi **SYSRESETREQ (SCB AIRCR = 0x05FA0004)** — MCU se restartuje i ne vraća ACK. Ako config mod nije uključen, samo vrati status. |
| 0x65 | 0x080066EC | Vraća reč sa 0x1FFF0E00 (0x080082E0), tj. **UID čipa PY32** („ID" na strani Update Firmware u Hi-Link alatu). Zaustavlja tajmer config moda i ne pokreće ga ponovo, pa config mod posle 0x65 ne ističe sam (do `0xFE`). Defekt (revizija 5): handler ne upisuje dužinu ACK-a u 0x20000DD8, pa se šalje ACK sa dužinom prethodnog odgovora (posle 0xFF ili 0x60 slučajno ispravnom). Vidi [protokol 4.20](LD2410S-protocol-v1.1.1.md#420-0x0065-iap-čitanje-id-a-čipa). |

### 9.4. Softverski reset POSTOJI (ispravka ranije analize)

Za razliku od ranijeg zaključka u ovoj analizi, **firmware ima host-dostupan softverski reset.**
Funkcija **0x0800B4BC** upisuje `0x05FA0004` u SCB AIRCR (SYSRESETREQ) i zavrti se dok MCU ne restartuje.
Poziva je **IAP komanda 0x64** kada je config mod uključen.

Praktične posledice:
- **Ne postoji „čista" reset komanda.** 0x64 pre reseta **briše** 0x0800F400 i parametarski fleš 0x0800F800
  (svi pragovi i parametri 0x70). Posle restarta se učitavaju i snimaju fabričke vrednosti, pa je 0x64 u stvari
  **factory reset + reboot** ([11.4](#114-determinističko-vraćanje-fabričkih-vrednosti)), a ne prost „reboot".
- Sekvenca koja izaziva reset: `0xFF` (enable config) → `0x64`. Odgovor (ACK) ne stiže jer se MCU
  restartuje.
- U lockup scenariju (odeljak 10) RX stanje je već iskvareno, pa uređaj verovatno neće ni isparsirati
  0x64 — tada ostaje samo hardverski reset. Ali na uređaju koji još prima komande, 0x64 je in-band put
  za restart.
- Postoji i drugi AIRCR reset blok (0x0800B4D0), koji preko 0x080084E8 poziva kraj kalibracije 0x09
  ([15.4](#154-izračun-pragova-kad-brojač--p13--4)): kalibracija se uvek završava restartom.

> Napomena: 0x64 briše sve korisničke pragove i parametre. Za reboot bez gubitka podešavanja koristiti
> cikliranje napajanja (pragovi su u flešu, 11.2).

### 9.5. Ostali defekti komandi (revizija 5)

Iz [LD2410S-protocol-v1.1.1.md](LD2410S-protocol-v1.1.1.md#81-defekti-firmware-a), svaka tačka proverena u kodu:

- **Nepoznata komanda nema ACK** (0x08004240): dispečer ne nađe komandnu reč u tabeli i ništa ne šalje. Host to vidi
  kao timeout.
- **Oblik ACK-a zavisi od vrednosti uz 0xFF** (0x08004E48, 0x08006AA0): vrednost se pamti u 0x20001620. Ako je 0xFF
  poslat bez vrednosti (`len` < 3) ili sa 0, svi sledeći ACK-ovi su u starom obliku, bez statusne reči
  (`len = 2 + 2 × broj_reči`); izuzetak su 0x11 i IAP komande, koje imaju sopstvene graditelje ACK-a. Host treba da
  šalje 0xFF sa `01 00`. Vidi [protokol 3.2](LD2410S-protocol-v1.1.1.md#32-komandni-okvir-i-ack).
- **0x71–0x79 sa 22 ili više reči** (disasm 0x0800468C): bafer odgovora je 80 B na sp+0x28, a brojač reči na sp+0x7C;
  22. vrednost prepisuje brojač. Posledica je pogrešan ACK ili kvarenje steka. Slati najviše 16 reči po zahtevu.
- **0x70: p10 pisati pre p5** (0x08003BC4): svaki upis p5 ili p10 se proverava prema trenutnoj vrednosti drugog.
  Zvanični primer piše p5 pa p10, što pri smanjivanju dometa daje pogrešan rezultat (iz p10 = 8, p5 = 12 u p10 = 2,
  p5 = 6: p5 se prvo koriguje na 9 i tako ostaje). p5 i p10 nemaju gornju granicu (12.2).
- **0xFE u normalnom radu uvek vraća detekciju u stanje 0** (0x08004EC4 → 0x0800BED8): kad stanje nije zaključano
  (p0), `cfg_apply` gradi stanje 0 i briše istoriju, udaljenost i hold tajmer. Posle svake config sesije izveštaj
  kratko pokazuje „nema nikoga" (i OT2 pada) dok detekcija ponovo ne prođe 0 → 1 → 2.

---

## 10. Analiza zaglavljivanja (lockup) i oporavak

Simptom: LD2410S povremeno prestane da reaguje na komande dok se fizički ne resetuje (napajanje).
Analiza RX puta otkriva verovatan uzrok.

### 10.1. Kako firmware prima bajtove

- **USART IRQ** (vektor 0xB0 → 0x0800D5B0):
  ```c
  if (rx_err_flag /*0x20001648*/ != 0)
      (void)*(u32*)0x40004404;      // samo pročita i odbaci bajt
  else
      rx_isr_body();                // 0x0800D5D4
  ```
- **rx_isr_body** (0x0800D5D4) → **uart_rx_store** (0x0800A870):
  ```c
  if (USART->SR & RXNE) {               // baza 0x40004400
      u8 b     = *(u8*)USART->DR;
      u32 idx  = *(u32*)0x20001788;      // write index
      *(u32*)0x20001788 = idx + 1;       // <-- BEZ provere granice
      ((u8*)0x20001708)[idx] = b;        // rx_buffer[idx] = b
  }
  ```
- **Glavna petlja** (0x0800DED2 → feeder 0x0800440C): ako je `rx_err_flag` postavljen, obriše ga i
  reinicijalizuje (revizija 5: 0x20001648 je zapravo flag buđenja, koji postavlja EXTI callback 0x08007F88, a
  „reinicijalizacija" je ulazak u config mod preko 0x080065D4, vidi [10.5](#105-buđenje-parser-i-uart-revizija-5)); inače na IDLE događaj (flag 0x200016FC) „zameni" bafer (0x0800A854): zabeleži
  `count`, resetuje index na 0, kopira u 0x200011E4, i parser (0x08004454) obradi `count` bajtova.

### 10.2. Uzrok

1. **RX bafer je 128 B** (0x20001708), a **index upisa (0x20001788) leži tačno 128 B iznad njega.**
2. **ISR nema proveru granice** na `idx`. Index raste neograničeno dok ne stigne IDLE pauza koja
   pokrene „zamenu" bafera.
3. Ako host pošalje **više od 128 bajtova bez IDLE pauze** (nalepljeni okviri, šum na liniji,
   zaglavljen TX, ili brže slanje nego što petlja prazni), 129. bajt **prepiše sam index upisa**, a
   sledeći bajtovi gaze `0x2000178C`/`0x20001790` (activity/idle brojači) i ostalo RX stanje.
4. Od tog trenutka je RX bukovodstvo iskvareno: bajtovi padaju na proizvoljne offsete, `count` postaje
   besmislen, parser nikad ne vidi validan okvir → **uređaj ignoriše komande.**
5. **Nema watchdog-a** (ni IWDG 0x40003000 ni WWDG 0x40002C00 se nigde ne koriste), pa se iskvareno
   stanje ne oporavlja samo — samo reset reinicijalizuje RAM.

Margina je mala: najduži validan okvir (upis pragova 0x72/0x76) je **108 B**, pa ostaje svega ~20 B
rezerve pre preliva. Dva nalepljena okvira ili bilo kakav gapless burst > 128 B pokreću problem.

> Napomena: parser proverava `len ≤ 118`, ali ta provera štiti samo parse-bafer (0x200011E4). Preliv
> se dešava ranije, u ISR-u, i ta provera ga ne sprečava.

### 10.3. Kako softverski izbeći i oporaviti

**Prevencija (host strana) — pouzdano:**
- Slati **jednu po jednu komandu** i čekati ACK pre sledeće.
- Ubaciti **IDLE pauzu između okvira** (ne slati nazad-na-nazad; nekoliko ms tišine je dovoljno da
  petlja odradi „zamenu" i isprazni bafer).
- Nikad ne slati **burst > ~100 B bez pauze.** Pošto je najduži okvir 108 B, poštovati i gornju
  granicu dužine.
- Na strani drajvera: posle svakog okvira kratka tišina na TX; pri ponovnom povezivanju ne „izručivati"
  nagomilane bajtove odjednom.

**Oporavak zaglavljenog uređaja — bez isključenja napajanja:**
- **Jedini pouzdan in-band reset** je IAP komanda 0x64 (odeljak 9.4), ali ona pre reseta briše
  sve pragove i parametre (vraća fabričke, 11.4) i radi samo ako je uređaj dovoljno „živ“ da je isparsira. U lockup stanju RX je iskvaren,
  pa 0x64 najčešće neće stići da se obradi.
- Ako je RAM stanje već iskvareno, ni duga tišina ga neće nužno vratiti (index ne mora da padne na
  ispravnu vrednost).
- **Jedini pouzdan oporavak je hardverski:** cikličko isključenje napajanja, ili reset/EN linija ako
  je dostupna. Praktično: držite VCC senzora na GPIO/MOSFET-u i u recovery rutini ga ciklirajte.
  Pin OT2 je samo izlaz (prisutnost), ne služi za reset.

**Ispravka u firmware-u (za Hi-Link / ako se radi custom build):**
- Dodati proveru granice u 0x0800A870: `if (idx < 128) buf[idx]=b; else overrun_flag=1;` i na overrun
  odbaciti do IDLE.
- Uključiti IWDG, da se eventualni desync sam oporavi.

### 10.4. Kratka provera hipoteze na uređaju

1. Normalno stanje: slati `Enable config` (0xFF), čitati verziju (0x00), proveriti ACK.
2. Poslati gapless burst > 128 B (npr. 200 B nasumično ili dva nalepljena 0x73 okvira bez pauze).
3. Pokušati ponovo `Enable config`. Očekivano: nema ACK-a (uređaj zaglavljen) dok se ne resetuje
   napajanje. Ako se reprodukuje, uzrok je potvrđen.

> Sve iz ovog odeljka je statička analiza; hipotezu treba potvrditi na uređaju pre nego što se oslonite
> na nju u proizvodu.

### 10.5. Buđenje, parser i UART (revizija 5)

Iz [LD2410S-protocol-v1.1.1.md](LD2410S-protocol-v1.1.1.md#311-config-mod-istek-i-buđenje), svaka tačka proverena u
kodu:

- **Buđenje gubi okvir** (0x08007F88, 0x0800D5B0, 0x080065D4): van config moda MCU između okvira spava u STOP režimu, a
  RX pin je podešen kao EXTI. Prva ivica postavlja flag 0x20001648 i ponovo uključuje UART; dok je flag postavljen,
  USART prekid čita i odbacuje bajtove, pa se okvir koji je probudio modul gubi. Glavna petlja zatim (0x080065D4)
  uključuje config mod, zaustavlja radar i **sama šalje ACK za 0xFF** (`{3, 0x80}`). Zato prva komanda koja nije 0xFF
  dobija ACK za 0xFF, a ne svoj; host uvek počinje sa 0xFF i čeka taj ACK.
- **Okvir sa `len` = 0** (disasm 0x08004454): parser proverava samo `len < 0x77`, a kraj payload-a prepoznaje kad
  brojač (u16, 0x200008D8) posle upisa bajta bude jednak `len`. Za `len` = 0 to se ne desi: sledećih 118 bajtova ide
  kao payload u 0x20000860, a 119. bajt pada na 0x200008D6, sopstvenu promenljivu stanja parsera. Nikad ne slati
  `len` = 0.
- **`printf` ide na isti UART** (`fputc` 0x0800DE80 → USART2): poruke kao `========= Error State =========`,
  `PY32_SPI_Read_Regs Error` i `PY32_SPI_Write_Regs Error` stižu hostu kao ASCII tekst, a firmware posle većine njih
  stoji u beskonačnoj petlji. Parser hosta mora da preskače bajtove van okvira; posle takvog teksta pomaže samo
  isključenje napajanja.
- **Prve 3 s posle uključenja modul ćuti** (`board_init` 0x0800BAD8): `delay_ms(3000)` je pre `uart2_init`, pa modul ne
  prima i ne šalje ništa. Host čeka najmanje 3 s posle uključenja i posle svakog restarta (kalibracija, 0x64).

---

## 11. Factory reset kalibracije, trigger i hold pragova

Kratak odgovor: **ne postoji namenska komanda „restore factory defaults".** Kompletan skup komandi
(odeljak 2 i 9) je poznat i nijedna ne vraća fabričke vrednosti. Ali postoje tri mehanizma koja
praktično postižu isti efekat.

### 11.1. Ugrađeni fabrički pragovi

> Revizija 3 (2. 12. 2026.): ovaj odeljak je ispravljen. Četiri reda tabele nisu „režimi brzine", nego fabričke
> vrednosti za **četiri niza pragova** (0x72, 0x74, 0x76, 0x78), po jedan za svako stanje detekcije. Detalji su u
> [odeljku 13](#13-komande-za-pragove-po-gejtu-0x72-0x74-0x76-0x78).

Fabrička tabela je u RW sekciji na **0x200000F0, 4 reda × 16 gejtova, u dB**. `load_default_thresholds`
(0x0800AD44) je kopira u radnu strukturu 0x2000149C **samo kada je parametarski fleš prazan**, i to ovim redom
(red tabele nije isti kao redosled nizova):

| Niz (komanda) | Adresa | Red tabele | Fabričke vrednosti, gejt 0–15 (dB) |
|---|---|---|---|
| 0x72 (stanje 0, „trigger") | 0x2000149C | 3 (0x20000120) | 48 42 36 34 32 31 31 31 31 31 31 31 31 31 31 31 |
| 0x74 (stanje 1, provera) | 0x200014AC | 0 (0x200000F0) | 43 40 35 35 33 33 30 30 30 30 30 30 30 30 30 30 |
| 0x76 (stanje 2, „hold") | 0x200014BC | 1 (0x20000100) | 45 42 36 33 32 28 28 28 28 28 28 28 28 28 28 28 |
| 0x78 (stanje 3, odbrojavanje) | 0x200014CC | 2 (0x20000110) | 42 38 29 28 28 25 25 25 25 25 25 25 25 25 25 25 |

Ove vrednosti se razlikuju od primera u PDF-u (50, 46, 34, … za trigger i 15/9 za hold), koji su samo ilustracija.
Hold u ovom firmware-u **nije relativan**: to je apsolutan prag u dB, isti format kao trigger.

### 11.2. Perzistencija u flešu

> Revizija 3: ranija tvrdnja da su pragovi samo u RAM-u **nije tačna**.

Cela radna struktura (0x2000149C, 0x5C B: četiri niza pragova i parametri komande 0x70) **čuva se u flešu** na
0x0800F804, sa zaglavljem (dužina 0x5C) na 0x0800F800. Snima se odmah posle **svake** komande 0x70, 0x72, 0x74,
0x76 i 0x78 i na kraju auto-thresholda. Na boot-u se učitava iz fleša; fabričke vrednosti se koriste samo kad je
fleš prazan (zaglavlje 0xFFFFFFFF). Detalji: [odeljak 12](#12-konfiguraciona-struktura-0x2000149c-i-fleš).

Posledica: **cikliranje napajanja NE vraća fabričke pragove.** Izlazni režim (0x7A) se, naprotiv, ne čuva: posle
svakog boot-a uređaj šalje minimalni izveštaj.

### 11.3. Rekalibracija: auto-threshold (0x09)

Komanda **0x0009** meri okolinu i iz izmerenih maksimuma generiše **sva četiri** niza pragova, snima ih u fleš i
**restartuje MCU**. Ne vraća fabričke vrednosti. Ceo algoritam je u [odeljku 15](#15-kalibracija-auto-threshold-0x09).

```
FD FC FB FA | 08 00 | 09 00 | 02 00 | 01 00 | 78 00 | 04 03 02 01
             len      cmd     trig.f  hold.f  scan(s)
```

### 11.4. Determinističko vraćanje fabričkih vrednosti

Po pouzdanosti:

> Revizija 4: 0x60/0x65/0x61/0x64 su redosled kojim Hi-Link alat započinje nadogradnju (upit, UID, flag, brisanje +
> reset). 0x64 briše i flag 0x0800F400, koji aplikacija samo čita. Bootloader (oko 11 KB pre 0x08002C00) nije u .bin
> fajlu, pa **nije provereno** da li posle 0x64 pokreće aplikaciju ili ostaje u bootloaderu i čeka novi firmware.
> Ako ostane, radar ne radi dok se firmware ne učita alatom. Najsigurniji put do fabričkog stanja je zato
> **nadogradnja zvaničnim .bin fajlom kroz Hi-Link alat** (koja sama šalje 0x64): nov firmware, prazan parametarski
> fleš, fabričke vrednosti na prvom boot-u, serijski broj ostaje.

1. **`0xFF` → `0x64`** (IAP finalize, odeljak 9.4). Handler 0x08006744 briše IAP stranicu 0x0800F400 (1 stranica)
   i **parametarski fleš 0x0800F800 (7 stranica × 128 B, do 0x0800FB80)**, pa restartuje MCU. Na sledećem boot-u
   fleš je prazan, pa `load_default_thresholds` učita fabričke vrednosti iz tabele u 11.1 i fabričke parametre
   0x70 (12.2) i odmah ih snimi. Serijski broj (0x0800FB80) ostaje. ACK ne stiže. Ovo je jedina komanda koja
   vraća **sve** fabričke vrednosti.
2. **Eksplicitan upis** sva četiri niza (0x72, 0x74, 0x76, 0x78) vrednostima iz 11.1 i parametara 0x70 iz 12.2.
   Ne restartuje uređaj; nove pragove primenjuje `0xFE`.
3. **Auto-threshold 0x09**, kad cilj nije fabričko stanje, nego pragovi za trenutno okruženje.

Cikliranje napajanja **ne** vraća fabričke vrednosti (11.2).

### 11.5. Provera na uređaju

1. Očitati 0x73, promeniti 0x72, ponovo očitati 0x73. Isključiti napajanje i očitati 0x73: očekuje se izmenjena
   vrednost (fleš).
2. `0xFF` → `0x64`, sačekati restart, pa `0xFF` → `0x73/0x75/0x77/0x79`: očekuju se vrednosti iz tabele u 11.1.

> Statička analiza; potvrditi na uređaju pre oslanjanja.

---

## 12. Konfiguraciona struktura 0x2000149C i fleš

Revizija 3 (2. 12. 2026.), izvor: Ghidra dekompilacija (`decompiled/c/ld2410s_fw_v1.1.1.c`) i disasembler.

### 12.1. Raspored (0x5C = 92 B, 23 reči)

| Offset | Adresa | Tip | Sadržaj | Upisuje |
|---|---|---|---|---|
| +0x00 | 0x2000149C | u8[16] | pragovi stanja 0 (trigger) | 0x72, kalibracija |
| +0x10 | 0x200014AC | u8[16] | pragovi stanja 1 (provera) | 0x74, kalibracija |
| +0x20 | 0x200014BC | u8[16] | pragovi stanja 2 (hold) | 0x76, kalibracija |
| +0x30 | 0x200014CC | u8[16] | pragovi stanja 3 (odbrojavanje) | 0x78, kalibracija |
| +0x40 | 0x200014DC | u8 | p6: vreme bez prisustva (s) | 0x70 |
| +0x41 | 0x200014DD | u8 | p7: trajanje stanja 3 (×4 okvira) | 0x70 |
| +0x42 | 0x200014DE | u8 | p5: najdalji gejt | 0x70 |
| +0x43 | 0x200014DF | u8 | p1: proširenje dometa u stanju 0 (gejtova) | 0x70 |
| +0x44 | 0x200014E0 | u8 | p10: najbliži gejt | 0x70 |
| +0x48 | 0x200014E4 | u32 | p11: brzina merenja u stanju 0 (×0,1 Hz), „response speed" | 0x70 |
| +0x4C | 0x200014E8 | u32 | p12: brzina izveštaja udaljenosti (×0,1 Hz) | 0x70 |
| +0x50 | 0x200014EC | u16 | p2: brzina merenja u stanju 2 (×0,1 Hz) | 0x70 |
| +0x54 | 0x200014F0 | u8 | p3: faktor za niz 0x72 (dB) | 0x70, 0x09 |
| +0x55 | 0x200014F1 | u8 | p4: faktor za niz 0x74 (dB) | 0x70 |
| +0x56 | 0x200014F2 | u8 | p8: faktor za niz 0x76 (dB) | 0x70, 0x09 |
| +0x57 | 0x200014F3 | u8 | p9: faktor za niz 0x78 (dB) | 0x70 |
| +0x58 | 0x200014F4 | u16 | p13: trajanje kalibracije (s) | 0x70, 0x09 |

`pN` je parametarska reč komande 0x70/0x71 (12.2).

### 12.2. Parametri komande 0x70 (upis) / 0x71 (čitanje)

Handler 0x08003BC4 (upis) i 0x0800468C (čitanje). Vrednosti su u8 osim p11, p12 (u32) i p2, p13 (u16 u
strukturi). Nepoznata parametarska reč vraća grešku (status 1) i prekida obradu ostatka okvira.

| p | U PDF-u | Značenje (iz koda) | Fabrički | Kako se koristi |
|---|---|---|---|---|
| 0 | ne | **Zaključavanje stanja (test).** Vrednost 0x10–0x13 zaključava detekciju u stanju 0–3; mašina stanja se tada ne izvršava. Vrednost čiji je gornji nibl 0 vraća normalan rad (0). Čitanje 0x71 p0 vraća **trenutno stanje** (`g_cfg[0]`). | 0 | `g_cfg[0]`, 0x200000D8 |
| 1 | ne | Broj gejtova koji se u stanju 0 gleda **preko** najdaljeg gejta (`maxGate = p5 + p1`, najviše 16; za p5 < 3 je `p5 + 1`). | 4 | 0x0800BED8, 0x0800C830 |
| 2 | da („status reporting frequency") | Brzina merenja i izveštaja u stanju 2 (prisutnost), u 0,1 Hz. | 40 (4 Hz) | period u stanju 2 |
| 3 | ne | Trigger faktor: dB koji kalibracija dodaje na izmereni maksimum za niz 0x72. | 2 | 0x080052EC |
| 4 | ne | Faktor za niz 0x74. | 2 | 0x080052EC |
| 5 | da | Najdalji gejt (1–16). Ako je ≤ p10, firmware ga koriguje na p10 + 1. Nema gornje granice (revizija 5). | 12 | `maxGate` |
| 6 | da („unmanned delay") | Vreme bez prisustva, u sekundama (osnova za hold tajmer, 16.3). | 40 | 0x0800E154 |
| 7 | ne | Trajanje stanja 3 u jedinicama od 4 okvira (`p7 × 4` okvira); isto se koristi kao period resetovanja u kalibraciji. | 6 | 0x0800C9DC |
| 8 | ne | Retention (hold) faktor: dB koji kalibracija dodaje za niz 0x76. | 1 | 0x080052EC |
| 9 | ne | Faktor za niz 0x78. | 1 | 0x080052EC |
| 10 (0x0A) | da | Najbliži gejt (0–16). Ako p5 ≤ p10, p5 = p10 + 1 (za p10 = 16: p10 = 15, p5 = 16). Nema gornje granice; u 0x70 pisati p10 pre p5 ([9.5](#95-ostali-defekti-komandi-revizija-5)). | 0 | `minGate` |
| 11 (0x0B) | da („response speed" 5/10) | Brzina merenja u stanju 0 (prazna prostorija), u 0,1 Hz: 5 = 0,5 Hz („normal"), 10 = 1 Hz („fast"). | 5 | period u stanju 0 |
| 12 (0x0C) | da („distance reporting frequency") | Frekvencija u 0,1 Hz kojom se vreme p6 pretvara u broj okvira hold tajmera; i odnos `p2 / p12` u petlji 0x080067B4. | 5 | 16.3 |
| 13 (0x0D) | ne | Trajanje kalibracije u sekundama (`p13 × 4` okvira). | 120 | 0x080052EC |

**Frekvencija → period.** `float_to_u16_scaled` (0x0800C144): `idx = (u8)((v/10 − 0,5) × 2)`, a period =
tabela 0x20000130 `[512, 256, 170, 128, 102, 85, 73, 64, 56, 51, 47, 43, 39, 37, 35, 34]` (`512/(idx+1)`), u
tikovima od 1/256 s. Na primer 0,5 Hz → 512 tikova = 2 s, 4 Hz → 64 = 0,25 s. Stanja 1 i 3 i kalibracija imaju
fiksan period 0x3D = 61 tik ≈ 0,238 s (≈ 4,2 Hz). Vrednost van 5–80 daje indeks van tabele (nema provere).

### 12.3. Fleš i boot redosled

- Glavna petlja 0x0800DEAC: `config_init` (0x080043F4) → `load_default_thresholds` (0x0800AD44) → učitavanje SN
  (0x080051E4) → podešavanje radara (0x080055E0, 0x0800E1B0) → beskonačna petlja (`uart_rx_poll`, obrada okvira).
- `load_default_thresholds`: ako je reč 0x0800F800 = 0xFFFFFFFF (prazan fleš), kopira fabričke nizove (11.1) i
  parametre (12.2) i odmah snima (`0x08003988(&cfg, 0x5C)`); inače kopira 23 reči sa 0x0800F804 (0x08003948).
  Zatim `0x0800BED8(0)` gradi `cfg` za stanje 0 i postavlja izlazni režim na 0 (`0x0800C798(0)`, minimalni).
- Snimanje (0x0800529C): briše **7 stranica × 128 B od 0x0800F800** (0x0800B738), upisuje reč dužine (0x5C) na
  0x0800F800 i 23 reči na 0x0800F804 (0x0800B79C). Brisanje se dešava pri **svakoj** komandi 0x70–0x78, čak i kad
  se vrednost ne menja, pa host treba da piše samo stvarne promene (habanje fleša).
- Čitanje 0x71/0x73/0x75/0x77/0x79 vraća vrednosti **iz fleša** (kopija na steku), a ne iz RAM-a. Pošto se upis
  odmah snima, razlika se ne vidi u normalnom radu.
- Serijski broj ima zasebnu stranicu 0x0800FB80 (dužina) / 0x0800FB84 (8 B); fabrički SN je `ICL_LP` + 2 nule.

### 12.4. Radna struktura `cfg` (0x200000D8, 10 B)

Gradi je `0x0800BED8` (na boot-u i na `0xFE`) i `0x0800C830` (pri svakoj promeni stanja). Kopija stanja sa početka
okvira je na 0x200000E2 (10 B).

| Offset | Sadržaj |
|---|---|
| +0 u8 | stanje detekcije 0–3 (ili 0x10–0x13 kad je zaključano, p0) |
| +2 u16 | period merenja u tikovima 1/256 s (12.2) |
| +4 u16 | N, broj čirpova po okviru: 1 u stanjima 0 i 2, 4 u stanjima 1 i 3 |
| +6 u16 | `maxGate` (isključivo): stanje 0 `p5 + p1` (najviše 16), ostala stanja `p5` |
| +8 u16 | `minGate` = p10 |

---

## 13. Komande za pragove po gejtu 0x72, 0x74, 0x76, 0x78

### 13.1. Format

Sve četiri komande dele handler 0x08003BC4, a čitanja 0x73/0x75/0x77/0x79 handler 0x0800468C. Uslov je config mod
(0xFF) i dužina ≥ 8.

```
upis:    FD FC FB FA | len | cmd u16 | { gejt u16 | prag u32 } × N | 04 03 02 01
         N = (len − 2) / 6, prag se upisuje kao u8 (gornja 3 bajta se ignorišu)
čitanje: FD FC FB FA | len | cmd u16 | { gejt u16 } × N | 04 03 02 01
ACK čitanja: status u16 | { prag u32 } × N
```

- Gejt ≥ 16 se **tiho preskače** (bez greške); kod čitanja se za njega vraća 0.
- Vrednost se ne proverava (bilo koji u8, u dB).
- Posle petlje cela struktura se snima u fleš (12.3), čak i ako nijedan gejt nije bio validan.
- Primer, upis 16 pragova u niz 0x72 (izmišljene vrednosti 48, 42, …), ukupno 108 B, što je najduži okvir
  (vidi lockup, odeljak 10):
  ```
  FD FC FB FA 62 00 72 00  00 00 30 00 00 00  01 00 2A 00 00 00 ... 0F 00 1F 00 00 00  04 03 02 01
  ```

### 13.2. Gde se upisuje i kada deluje

| Komanda | Niz | Stanje u kome je aktivan | Kalibracija ga računa iz |
|---|---|---|---|
| 0x72 / 0x73 | 0x2000149C | 0 – prazno, čeka se prvi pokret | maksimuma energije jednog čirpa (k = 3) + p3 |
| 0x74 / 0x75 | 0x200014AC | 1 – provera kandidata | maksimuma proseka 3 čirpa (k = 3) + p4 |
| 0x76 / 0x77 | 0x200014BC | 2 – prisutnost (hold) | maksimuma energije jednog čirpa (k = 3) + p8 |
| 0x78 / 0x79 | 0x200014CC | 3 – odbrojavanje do odsustva | maksimuma 16-okvirnog proseka (k = 6) + p9 |

(`k` je MTI konstanta, 14.2.)

Aktivni niz je kopija na **0x20000D3C** (`g_active_thresholds`), koju detekcija jedina čita. Kopira se:

- pri svakoj promeni stanja (`0x0800C830`), iz niza tog stanja, bez korekcije;
- na `0xFE` i na boot-u (`0x0800BED8` → `0x0800E000`), iz niza trenutnog stanja; tada se, ako je najdalji gejt
  p5 < 3 (kratak domet), od gejtova 0–5 oduzima **6 dB u stanju 1** i **5 dB u stanjima 2 i 3** (stanje 0 bez
  korekcije). Ova korekcija nestaje pri prvoj promeni stanja, jer `0x0800C830` kopira niz bez nje. Pošto `0xFE` i
  boot van zaključanih stanja uvek grade stanje 0 ([9.5](#95-ostali-defekti-komandi-revizija-5)), korekcija u praksi
  deluje samo u zaključanim stanjima 0x11–0x13 (p0) (revizija 5,
  [protokol 5.3](LD2410S-protocol-v1.1.1.md#53-najbliži-i-najdalji-gejt)).

Zato **upis praga deluje tek posle `0xFE`** (ili kad detekcija sledeći put uđe u to stanje), a odmah se snima u fleš.

### 13.3. Uticaj na merenje

- Gejt se smatra metom kada je `20·log10(E + 0,001) ≥ prag[gejt]` (14.3). Viši prag smanjuje osetljivost tog gejta,
  a niži je povećava (i povećava lažna okidanja).
- **0x72** određuje koliko jak pokret „budi" senzor iz praznog stanja. Gleda se i `p1` gejtova preko najdaljeg.
- **0x74** određuje da li se kandidat potvrdi (stanje 1, ~5,7 s, 4 čirpa). Prenizak 0x74 pretvara svaki šum iz
  stanja 0 u prisutnost; previsok vraća senzor u stanje 0 iako je neko tu.
- **0x76** određuje koliko dugo se prisutnost **održava**: svaki okvir iznad 0x76 obnavlja hold tajmer. Fabrički je
  0–3 dB niži od 0x72 (gejt 0: 45 prema 48 dB, gejtovi 5–15: 28 prema 31 dB).
- **0x78** odlučuje da li će mirna osoba (disanje) vratiti senzor iz odbrojavanja u prisutnost. Primenjuje se na
  energiju usrednjenu kroz do 16 okvira i samo na gejtove ispod 8 (16.2), uz dodatni uslov `E ≥ 10` (20 dB).

---

## 14. Generisanje i vraćanje energije

### 14.1. Akvizicija

- Radar šalje okvire po čirpu preko SPI-ja. Za svaki čirp, `0x0800D230` iz prijemnog bafera (posle 4 B zaglavlja)
  uzima 16 binova po 4 B: I i Q kao **big-endian int16**, i upisuje ih u 0x2000099C + čirp × 64.
- `0x0800AE90` broji čirpove; okvir je kompletan kad stigne čirp `N − 1` (N = 1 u stanjima 0/2, 4 u stanjima 1/3).
  Čirp koji ne stigne po redu resetuje brojač.

### 14.2. Obrada (`0x08003A00` → `coherent_average` 0x0800AF80)

1. **MTI uklanjanje statičke pozadine** (0x0800D8A8), za svaki bin, I i Q posebno:
   `bg = x/2^k + bg·(2^k − 1)/2^k`, `y = (int16)(x − bg)`. **k = 3** (α = 1/8) u stanjima 0, 1, 2; **k = 6**
   (α = 1/64) u stanju 3. Pozadina 0x20000EDC.
2. **Reset pozadine** (flag 0x20001649) pri svakoj promeni stanja, na `0xFE` i u zaključanom stanju 0x13 svakih
   `p7×4` okvira. Prvi čirp posle reseta samo postavi `bg = x` i daje izlaz 0.
3. **Preskakanje čirpa 0** u stanjima 1 i 3 (skip = 1), pa se usrednjavaju čirpovi 1–3:
   `C[i] = Σ y_k[i] / (N − skip)` (0x20001270).
4. **Amplituda** `E[i] = sqrt(re² + im²)` (`arm_cmplx_mag_f32`, u `detect_target`) → 0x200012F0.

Posledice vidljive u izveštaju:
- **Svi gejtovi 0** u prvom okviru posle svake promene stanja u stanjima 0 i 2 (N = 1, jedini čirp je onaj posle
  reseta), a u stanjima 1 i 3 je prvi okvir oslabljen (jedan od 3 usrednjena čirpa je 0). Ovo objašnjava povremene
  nulte energije (vidi [min-max.md](../min-max.md), „energija 0 dB nije validna").
- U stanju 0 pozadina se ažurira samo jednom po okviru, pri 0,5 Hz, pa je vremenska konstanta ~8 okvira ≈ 16 s.
  Spor pokret se postepeno „upije" u pozadinu.
- `E` je amplituda u jedinicama ADC-a posle MTI; nije kalibrisana fizička veličina.

### 14.3. Izveštaj

- `copy_to_output_and_distance` (0x080070E4) kopira `E` u 0x20000C94 (izlaz +8). **U stanju 3** se umesto
  trenutne energije šalje **16-okvirni prosek** 0x20000288 (osim u okviru u kome se tek ušlo iz stanja 2).
- `build_report_frame` (0x08006D20): `u32 = (uint32)(E × 100)` (odsecanje, `__aeabi_f2uiz`), little-endian, za
  svih 16 gejtova, bez obzira na min/max gejt.
- Šalje se svaki obrađeni okvir: brzina izveštaja je brzina merenja tekućeg stanja (12.2): 0,5 Hz prazno, ~4,2 Hz u
  stanjima 1 i 3, p2 (fabrički 4 Hz) u stanju 2. U stanju 2 petlja 0x080067B4 budi MCU brzinom p2, ali novi
  radarski okvir obrađuje samo na svako `p2/p12`-to buđenje (celobrojno deljenje, fabrički 8); između toga ponovo
  šalje poslednji izveštaj iz TX bafera (revizija 5, [protokol 3.9](LD2410S-protocol-v1.1.1.md#39-brzina-izveštaja)).
  Fabrički je zato 7 od 8 izveštaja u stanju 2 kopija prethodnog. Posledica za hold: 16.3.
- Host: `E = v/100`, `dB = 20·log10(E + 0,001)` je **ista** veličina koju firmware poredi sa pragovima. `v = 0`
  daje −60 dB, a `v ≤ 100` (E ≤ 1) daje ≤ 0 dB.
- Prekidač izveštaja 0x7A (handler 0x08004D78, payload `00 00 | tip u16`) postavlja tip na 0x20000CD4:
  0 minimalni, 1 standardni, 2 inženjerski (89 B, 17.2), 3 pokreće kalibraciju sa sačuvanim faktorima na `0xFE`.
  Tip se ne čuva u flešu.

---

## 15. Kalibracija (auto-threshold 0x09)

### 15.1. Pokretanje

1. `0xFF` → `0x09` sa `trigger faktor u16 | retention faktor u16 | vreme skeniranja u16 (s)`, dužina tačno 8.
   Handler 0x08004D78 upisuje p3 = trigger faktor, p8 = retention faktor, p13 = vreme i tip izveštaja = 3.
   (Faktori p4 i p9 za nizove 0x74 i 0x78 ostaju sačuvane vrednosti, menjaju se samo preko 0x70.)
2. `0xFE` (0x08004EC4): pošto je tip 3, poziva `0x0800BB38`: briše bafere i brojač 0x20000DDA, učitava radarsku
   konfiguraciju za 4 čirpa (`0x080055E0(3)`). Od tada svaki radarski okvir ide u `0x080039A8` umesto u detekciju.

### 15.2. Obrada okvira (0x080039A8)

Period okvira je fiksno 0x3D (≈ 0,238 s). Za svaki okvir:

- `0x0800B80C`: čirp 0 kroz MTI k = 3 (zasebna pozadina, 0x0800DC8C) → `E_A` (kao u stanjima 0/2); čirpovi 1–3 kroz
  MTI k = 3 (0x0800D6B4) → prosek → `E_C` (kao u stanju 1); čirpovi 1–3 kroz MTI k = 6 (0x0800DA9C) → prosek →
  `E_B1` (kao u stanju 3). Svakih `p7×4` okvira resetuje se k = 6 pozadina i istorija proseka (kao trajanje stanja 3).
- `0x08007588`: posle 8 okvira zagrevanja, `E_B1` ide u istoriju od 16 okvira, a `E_B = Σ/16` (kao detekcija u
  stanju 3).
- `0x080052EC`: od 24. okvira (0x080039A8 povećava brojač pre provere `> 23`; revizija 5, ranije pogrešno „od 25.") pamti se maksimum po gejtu: `max_A` (0x2000095C), `max_B`
  (0x2000091C), `max_C` (0x200008DC). Svaki okvir šalje izveštaj tipa 3 sa napretkom.

### 15.3. Napredak (izveštaj tipa 3)

```
F4 F3 F2 F1 | 03 00 | 03 | napredak u16 | F8 F7 F6 F5
napredak = (int)(brojač_okvira / (p13 × 4) × 100)      → 0..100 (%)
```

Firmware računa 4 okvira u sekundi, a stvarni period je ~4,2/s, pa skeniranje traje ~95 % zadatog vremena
(120 s → ~114 s).

### 15.4. Izračun pragova (kad brojač ≥ p13 × 4)

Za svaki gejt `g`:

```
dB(x) = (int)(20·log10(x + 0,001) + 0,5)       // zaokruživanje
ako je max ≤ 1,0:  max = 100 + rand() % 10     // prazan gejt → ~40–41 dB
prag_0x72[g] = dB(max_A[g]) + p3   (trigger faktor, fabrički 2)
prag_0x76[g] = dB(max_A[g]) + p8   (retention faktor, fabrički 1)
prag_0x74[g] = dB(max_C[g]) + p4   (fabrički 2)
prag_0x78[g] = dB(max_B[g]) + p9   (fabrički 1)
```

Zatim snima strukturu u fleš, čeka ~10 jedinica i **restartuje MCU** (0x080084E8 → SYSRESETREQ 0x0800B4D0).

Posledice za host:
- Prag je „najjača energija viđena tokom skeniranja + faktor". Ako se tokom skeniranja neko kretao, pragovi tih
  gejtova biće previsoki. Prostor mora biti prazan.
- Gejtovi bez ikakve energije (max ≤ 1, tj. sirovo ≤ 100) dobijaju **~40–41 dB + faktor**, nasumično, a ne nisku
  vrednost.
- Posle kalibracije uređaj se restartuje: izlaz se vraća na minimalni, config mod je isključen, a host mora ponovo
  da uključi standardni izlaz ako ga koristi. Kraj kalibracije se vidi kao poslednji okvir tipa 3 (~100 %), pa
  prekid izveštaja.

---

## 16. Detekcija prisustva i izračun udaljenosti

### 16.1. Okvir obrade (0x08003A00)

Za svaki kompletan radarski okvir: `coherent_average` → kopija `cfg` u 0x200000E2 → `detect_target` (vraća
`{detektovano u16, gejt u16}`) → ako stanje nije zaključano (p0): mašina stanja `0x0800C9DC` i primena novog stanja
`0x0800C830` → radarska konfiguracija za stanje (`0x080055E0`) → `copy_to_output_and_distance` → izveštaj.

### 16.2. Detekcija po stanju (`detect_target` 0x0800CDBC)

| Stanje | Gejtovi | Uslov za metu |
|---|---|---|
| 0, 2 (0x0800B4EC) | `minGate .. maxGate−1`, prvi koji ispuni | `dB(E[g]) ≥ prag[g]` i lokalni maksimum: `E[g] ≥ E[g−1]` i `E[g] ≥ E[g+1]`; na `minGate` samo desni sused, na `maxGate−1` samo levi |
| 1 (`case` 0x0800CE04) | **svih 16**, prvi koji ispuni | `dB(E[g]) ≥ prag[g]`, bez suseda i bez min/max gejta |
| 3 (`case` 0x0800CE74) | `minGate .. min(maxGate, 8)−1` | prvih 8 okvira posle ulaska nema detekcije; zatim `Ē = Σ(poslednjih ≤16 okvira)/16`, uslov `dB(Ē[g]) ≥ prag[g]`, lokalni maksimum kao gore i `Ē[g] ≥ 10` |

U stanju 3 se deli sa 16 i kada u istoriji ima manje od 16 okvira, pa prosek polako raste: posle zagrevanja treba
nekoliko okvira da se dostigne prag.

### 16.3. Mašina stanja (0x0800C9DC + 0x0800C830)

```
                 meta (bilo koji gejt)            meta na gejtu < p5, u prvih 23 okvira
  ┌─────────┐ ─────────────────────────▶ ┌─────────┐ ──────────────────────────────▶ ┌─────────┐
  │ 0 PRAZNO│                            │1 PROVERA│                                 │2 PRISUT.│◀─┐ meta: tajmer = T
  │ N=1     │ ◀───────────────────────── │ N=4     │                                 │ N=1     │──┘
  │ p11 Hz  │  24. okvir bez mete         │ 4,2 Hz  │                                 │ p2 Hz   │
  └─────────┘  (ili meta ≥ p5)            └─────────┘                                 └─────────┘
       ▲                                                                                │ tajmer = 0
       │                   p7×4 okvira bez mete       ┌──────────────┐  meta            │
       └───────────────────────────────────────────── │3 ODBROJAVANJE│ ───────▶ 2 ◀────┘
                                                      │ N=4, 4,2 Hz  │  (izveštaj „3")
                                                      └──────────────┘
```

| Stanje | Pragovi | N, MTI k | Period | Prelaz |
|---|---|---|---|---|
| 0 prazno | 0x72 | 1, k = 3 | p11 (fabrički 0,5 Hz = 2 s) | meta → 1 |
| 1 provera | 0x74 | 4 (skip 1), k = 3 | 0x3D ≈ 0,238 s | brojač do 24; meta na gejtu < p5 dok je brojač < 24 → 2; brojač = 24 i (nema mete ili gejt ≥ p5) → 0 |
| 2 prisutnost | 0x76 | 1, k = 3 | p2 (fabrički 4 Hz) | meta → tajmer = T; nema mete → tajmer−1, na 0 → 3 |
| 3 odbrojavanje | 0x78 | 4 (skip 1), k = 6 | 0x3D | meta → 2 (oznaka 0x20000C09 = 1); `p7×4` okvira bez mete → 0 |

- **Hold tajmer** T (0x20000C0A) = `p6 × p12/10` okvira (0x0800E154; najmanje 1, a 0 kad je p6 = 0). Fabrički:
  40 s × 0,5 Hz = **20 okvira**. U stanju 2 MCU se budi brzinom p2 (4 Hz), ali petlja 0x080067B4 obrađuje novi
  radarski okvir samo na svako `p2/p12`-to buđenje (14.3). **Zaključak iz koda, nije izmereno na uređaju** (revizija 5,
  [protokol 5.5](LD2410S-protocol-v1.1.1.md#55-mašina-stanja)): stvarna brzina okvira u stanju 2 je p12 (fabrički
  0,5 Hz), pa 20 okvira traje ≈ 40 s = p6, a od poslednjeg pokreta do „nema nikoga" prođe ≈ p6 + trajanje stanja 3
  (≈ 5,7 s). Ako p2 nije celobrojni umnožak p12, okvir traje `⌊p2/p12⌋` perioda i hold je kraći od p6; za p12 > p2
  odnos je 0 i firmware deli nulom (ponašanje neprovereno). Izmeriti tipom izveštaja 2 (tajmer T i brojač stanja 3,
  17.2).
- **Stanje 3** traje `p7 × 4` okvira (fabrički 24 ≈ 5,7 s); prvih 8 (~1,9 s) ne može da detektuje.
- Ivični slučaj u stanju 1: kad brojač dostigne 24, meta više ne vodi u stanje 2. Senzor ostaje u stanju 1 dok god
  ima mete, a vraća se u 0 na prvom okviru bez nje.
- Nepoznato stanje (> 3, a ne zaključano) ispisuje `"========= Error State ========="` i zaustavlja firmware
  (beskonačna petlja; nema watchdog-a).

### 16.4. Izveštavano stanje i pin OT2

Izveštaj ne šalje interno stanje direktno (0x080070E4, kraj):

| Interno stanje | Izveštaj | OT2 (GPIO 0x50000000, bit 2) |
|---|---|---|
| 0 | 0 (nema nikoga) | nisko |
| 1 | 1 (nema nikoga, provera u toku) | nisko |
| 2 ili 3, oznaka 0x20000C09 = 0 | 2 (prisutnost) | visoko |
| 2 ili 3, oznaka = 1 | 3 (prisutnost, ponovo uhvaćena iz odbrojavanja) | visoko |

Oznaka se postavlja pri povratku 3 → 2 i briše pri prvoj meti u stanju 2 ili pri ulasku u stanje 0. **Odbrojavanje
(stanje 3) se ne vidi u izveštaju**: tada se šalje 2. Pin PA12 (GPIO bit 12, 0x1000) se diže na početku obrade
radarskog okvira (0x0800C804), ostaje visok tokom celog spavanja između okvira i spušta se posle buđenja, pre ponovnog
upisa registara radara (0x0800C81E u 0x080067B4). Verovatno gasi ili blokira ICL1112 dok MCU spava (zaključak).
Revizija 5: ranije pogrešno „pin aktivnosti koji pada na kraju obrade okvira".

### 16.5. Udaljenost (0x080070E4)

- `raw` (izlaz +2) = `gejt × 70` cm, gejt detekcije (0 kad nema mete).
- Stanja 0 i 1: udaljenost 0, istorija se briše.
- Stanje 2, okvir u kome se tek ušlo iz 1: u istoriju ide `gejt × 70` (bez interpolacije).
- Inače, kad postoji meta, **parabolična interpolacija vrha** (0x0800AE20) nad izlaznim energijama `y₋ = E[g−1]`,
  `y₀ = E[g]`, `y₊ = E[g+1]`:
  ```
  δ = (y₊ − y₋) / (2·(2·y₀ − y₋ − y₊))
  d = (g + δ) × 70 cm
  ```
  Na `minGate` je `y₋ = y₀`, na `maxGate−1` je `y₊ = y₀`; za gejt 0 na ivici `d = 35` cm. U stanju 3 se koriste
  usrednjene energije.
- Vrednost ide u istoriju od 10 × u16 (0x20001484, pomeranje, brojač 0x200016CB), a izveštava se
  `distance_average` (0x0800B1F0): n < 5 prosek; n ≥ 5 sortiranje i prosek srednjih vrednosti (n = 10: srednjih 6,
  odbacuju se po 2 najmanje i najveće).
- Kad u stanju 2 ili 3 nema mete, istorija se ne menja i ponavlja se poslednja usrednjena udaljenost.
- Ako je istorija prazna u stanjima 2/3 (ne bi trebalo da se desi), firmware ispisuje poruku i zaustavlja se.
- Zaključana stanja (p0): 0x10 i 0x13 udaljenost 0; ostala `gejt × 70` bez interpolacije, bez mete ponavlja se
  poslednja vrednost.

---

## 17. Dekompajlirane funkcije

Izvor: Ghidra 12.2 headless (`tools/ghidra/Ld2410sDecompile.java`), izlaz `decompiled/c/`: aplikacija u
`ld2410s_fw_v1.1.1.c` (256 funkcija), kod biblioteka u `startup.c`, `rt_aeabi.c`, `string.c`, `stdlib.c`, `stdio.c`,
`math.c`, `arm_math.c` (ukupno 310). Imena i pouzdanost: `tools/ghidra/function_names.tsv`. Konstante i poređenja su
provereni disasemblerom (`tools/fwdis.py`). Imena u tabeli ispod su iz ove analize i mogu se razlikovati od imena u
`function_names.tsv`; adresa je jedinstven ključ.

### 17.1. Funkcije pročitane u reviziji 3

| Adresa | Ime (ovde) | Uloga |
|---|---|---|
| 0x0800DEAC | `main_loop` | init, pa beskonačna petlja: 0x0800BBCC, `uart_rx_poll`, 0x080067B4 |
| 0x080043F4 | `config_init` | `load_default_thresholds`, SN, callback za TX |
| 0x0800AD44 | `load_default_thresholds` | fleš ili fabričke vrednosti → 0x2000149C; `cfg` za stanje 0; izlaz = minimalni |
| 0x08005240 | `flash_cfg_header` | čita reč 0x0800F800 (−1 = prazno) |
| 0x08003948 | `flash_cfg_load` | 23 reči sa 0x0800F804 |
| 0x08003988 / 0x0800529C | `flash_cfg_save` | briše 7 stranica od 0x0800F800, upisuje dužinu i podatke |
| 0x0800B738 | `flash_erase_pages(addr, n)` | brisanje `n` stranica od 128 B (adresa poravnata na 128) |
| 0x0800B79C | `flash_write_words(addr, src, n)` | upis `n` reči, granica 0x08010000 |
| 0x080051E4 / 0x08005254 | `sn_load` / `sn_save` | stranica 0x0800FB80, fabrički `ICL_LP` |
| 0x08003BC4 | `cmd_write_param_group` | 0x70 (p0–p13), 0x72/0x74/0x76/0x78 → nizovi, snimanje |
| 0x0800468C | `cmd_read_param_group` | 0x71 (p0 = stanje uživo), 0x73–0x79 iz fleša |
| 0x08004D78 | `cmd_0009_007A` | 0x7A: tip izveštaja; 0x09: p3, p8, p13, tip = 3 |
| 0x08004E48 / 0x08004EC4 | `cmd_enable_config` / `cmd_end_config` | 0xFE: kalibracija (tip 3) ili `cfg_apply` |
| 0x0800BED8 | `cfg_apply(state, load_radar)` | gradi `cfg` (12.4), aktivne pragove, reset obrade |
| 0x0800E000 | `active_thresholds_for_state` | niz po stanju + korekcija kratkog dometa (13.2) |
| 0x0800C04C | `processing_reset` | hold tajmer, brojači, brisanje bafera, MTI reset |
| 0x0800C144 | `freq_to_period` | 0,1 Hz → tikovi 1/256 s preko tabele 0x20000130 |
| 0x0800C128 | `freq_to_hz` | `v / 10` |
| 0x0800E154 | `seconds_to_frames(s, hz)` | `max(1, (int)(s × hz))`, 0 za s = 0 |
| 0x08006014 | `on_radar_frame_complete` | tip 3 → 0x080039A8, inače 0x08003A00 + slanje |
| 0x08003A00 | `process_frame` | 16.1 |
| 0x0800AE90 | `chirp_counter` | N po stanju, kompletan okvir |
| 0x0800D230 | `store_chirp` | SPI bajtovi (BE int16 I/Q) → 0x2000099C |
| 0x0800AF80 | `coherent_average` | MTI (k = 3/6), skip, prosek |
| 0x0800D8A8 | `mti_clutter_removal(buf, k, reset)` | 14.2 |
| 0x0800DC8C / 0x0800D6B4 / 0x0800DA9C | MTI varijante kalibracije (čirp 0 k = 3 / `mti_clutter_removal_k3` / `mti_clutter_removal_k6`, paralelno nad istim čirpom) | zasebne pozadine (0x20000FDC / 0x2000105C / 0x20000F5C) |
| 0x0800CDBC | `detect_target` | 16.2 |
| 0x0800B4EC | `detect_local_max` | stanja 0 i 2 |
| 0x0800C9DC | `state_machine(det, gate)` | 16.3 |
| 0x0800C830 | `state_enter` | parametri `cfg` i aktivni prag za novo stanje |
| 0x080070E4 | `copy_to_output_and_distance` | energija u izlaz, udaljenost, izveštavano stanje |
| 0x0800AE20 | `peak_interpolate(g, y0, y−, y+)` | 16.5 |
| 0x0800C7B0 | `history_shift_push` | pomeranje bafera |
| 0x0800B1F0 | `distance_average` | 16.5 |
| 0x08006D20 | `build_report_frame` | tipovi 0/1/2/3 |
| 0x0800BEB8 / 0x0800BEC8 | `ot2_low` / `ot2_high` | GPIO 0x50000000 bit 2 |
| 0x0800C804 / 0x0800C81E | `pa12_high` / `pa12_low` | PA12 (GPIO bit 12): visoko od obrade okvira kroz spavanje, nisko posle buđenja (16.4) |
| 0x080039A8 | `calib_frame` | 15.2 |
| 0x0800BB38 | `calib_start` | 15.1 |
| 0x0800B80C | `calib_collect` | tri energije po okviru |
| 0x08007588 | `calib_average` | 16-okvirni prosek |
| 0x080052EC | `calib_track_and_finish` | maksimumi, izračun, snimanje, reset |
| 0x080084E8 → 0x0800B4D0 | `system_reset` | SYSRESETREQ |
| 0x08006744 | `iap_64_erase_and_reboot` | briše 0x0800F400 (1) i 0x0800F800 (7 stranica), reset |
| 0x080055E0 / 0x0800E1B0 | `radar_load_config(state)` / `radar_send_config` | tabele registara 0x0800EDE0+0x0800F0B0 (stanja 0/2) ili 0x0800EF48+0x0800F0D0 (1/3); za p5 < 3 menja registre 0x77, 0x70, 0x6D, 0x2F |
| 0x080030BC / 0x080030D8 / 0x080030F4 | `fcmple` / `fcmplt` / `fcmpgt` | poređenja float-a |

Ghidra-skripta je bafer 0x200002CC nazvala `g_autothr_history`. On služi i stanju 3 (16.2) i kalibraciji (15.2).

### 17.2. Izveštaj tipa 2 (len 89, inženjerski) – raspored

`F4 F3 F2 F1 | 59 00 | 02 | stanje u8 | cfg[0] u8 (interno stanje) | udaljenost u16 | raw u16 |` zatim:

| Polje | Izvor |
|---|---|
| u8 | p5 najdalji gejt |
| u8 | p10 najbliži gejt |
| u16 | period stanja 0 (iz p11) |
| u16 | period iz p12 |
| u16 | period stanja 2 (iz p2) |
| u16 | p6 vreme bez prisustva (s) |
| u16 | hold tajmer T, preostali okviri (0x20000C0A) |
| u16 | p7 |
| u16 | brojač stanja 3 (0x20000C0C) |
| u8, u8 | 0x20001623, oznaka 0x20000C09 |
| u32 × 16 | energije |

Ovaj tip je najbolji alat za proveru 16.3 na uređaju (tajmer i brojači se vide uživo).

### 17.3. Nerazjašnjeno

- Petlja 0x080067B4 između okvira uspavljuje MCU; prijem bajta na UART-u ga budi, a `uart_rx_poll` tada preko
  0x080065D4 zaustavlja radar, uključuje config mod i šalje **nezatražen ACK komande 0xFF** (`{3, 0x80}`). Posledica za
  host: bilo koji bajt poslat senzoru može ga prebaciti u config mod. Revizija 5: pročitani su i EXTI callback
  0x08007F88 i USART prekid 0x0800D5B0; okvir koji probudi modul se odbacuje (10.5).
- Petlja 0x080067B4 u stanju 2 kada je `p2 ≠ p12`: kod pokazuje da se novi radarski okvir obrađuje na svako
  `p2/p12`-to buđenje, a između toga se ponavlja poslednji izveštaj (14.3). Da je zato stvarna brzina okvira p12 i
  da hold traje ≈ p6 (40 s) je zaključak (16.3); izmeriti na uređaju.
- Značenje radarskih registara iz tabela 0x0800EDE0/0x0800EF48/0x0800F0B0/0x0800F0D0.
- 0x20001623 u izveštaju tipa 2.

### 17.4. Za proveru na uređaju

1. Perzistencija: 0x72 → isključiti napajanje → 0x73 (očekuje se izmenjena vrednost).
2. `0xFF` → `0x64` → fabričke vrednosti u 0x73/0x75/0x77/0x79 i 0x71.
3. Kalibracija: posle 100 % uređaj se restartuje, izlaz je minimalni; pragovi praznih gejtova ~41–42 dB.
4. Tip 2: trajanje hold-a (tajmer T) i stanja 3 pri fabričkim parametrima.
5. Nulte energije u prvom okviru posle promene stanja.

> Sve u odeljcima 12–17 je statička analiza V1.1.1; nije testirano na uređaju.
