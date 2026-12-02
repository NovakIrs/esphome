# HLK-LD2410S: referenca protokola za firmware V1.1.1

Referenca UART protokola radarskog modula Hi-Link HLK-LD2410S sa firmware-om V1.1.1, napisana iz dekompajliranog
firmware-a. Namenjena je onima koji pišu host drajver (ESPHome komponenta `ld2410s`) i testerima: šta modul
stvarno radi na svaki bajt, a ne samo šta piše u zvaničnom PDF-u.

- Firmware: `HLK-LD2410S(new_1.1.1).bin` (50 944 B), baza aplikacije 0x08002C00.
- Metod: statička analiza (Ghidra pseudo-C, disasembler, raspakovana RW sekcija), upoređena sa Hi-Link dokumentima.
- Grana: `ld2410s-doc`, folder `doc/ld2410s/firmware/`.
- Datum: 2. 12. 2026.
- **Ništa iz ovog dokumenta nije provereno na uređaju.** Pre oslanjanja u proizvodu potvrditi na modulu.

## Sadržaj

- [1. Uvod i legenda](#1-uvod-i-legenda)
  - [1.1. Izvori](#11-izvori)
  - [1.2. Oznake pouzdanosti](#12-oznake-pouzdanosti)
- [2. Hardver](#2-hardver)
  - [2.1. Čipovi i memorija](#21-čipovi-i-memorija)
  - [2.2. Blok šema](#22-blok-šema)
  - [2.3. Konektori J1 i J2](#23-konektori-j1-i-j2)
  - [2.4. GPIO i periferije MCU-a](#24-gpio-i-periferije-mcu-a)
  - [2.5. Napajanje i povezivanje na host](#25-napajanje-i-povezivanje-na-host)
  - [2.6. Radarske karakteristike](#26-radarske-karakteristike)
  - [2.7. Tehnička ograničenja](#27-tehnička-ograničenja)
- [3. Komunikacija](#3-komunikacija)
  - [3.1. UART](#31-uart)
  - [3.2. Komandni okvir i ACK](#32-komandni-okvir-i-ack)
  - [3.3. Statusni kodovi i greške](#33-statusni-kodovi-i-greške)
  - [3.4. Izveštajni okviri](#34-izveštajni-okviri)
  - [3.5. Tip 0 minimalni izveštaj](#35-tip-0-minimalni-izveštaj)
  - [3.6. Tip 1 standardni izveštaj](#36-tip-1-standardni-izveštaj)
  - [3.7. Tip 2 inženjerski izveštaj](#37-tip-2-inženjerski-izveštaj)
  - [3.8. Tip 3 napredak kalibracije](#38-tip-3-napredak-kalibracije)
  - [3.9. Brzina izveštaja](#39-brzina-izveštaja)
  - [3.10. Pravila tajminga](#310-pravila-tajminga)
  - [3.11. Config mod, istek i buđenje](#311-config-mod-istek-i-buđenje)
- [4. Komande](#4-komande)
  - [4.1. Pregled dispečera](#41-pregled-dispečera)
  - [4.2. 0x00FF Enable configuration](#42-0x00ff-enable-configuration)
  - [4.3. 0x00FE End configuration](#43-0x00fe-end-configuration)
  - [4.4. 0x0000 Read firmware version](#44-0x0000-read-firmware-version)
  - [4.5. 0x0010 Write serial number](#45-0x0010-write-serial-number)
  - [4.6. 0x0011 Read serial number](#46-0x0011-read-serial-number)
  - [4.7. 0x007A Switch output mode](#47-0x007a-switch-output-mode)
  - [4.8. 0x0009 Automatically update threshold](#48-0x0009-automatically-update-threshold)
  - [4.9. 0x0070 Write generic parameters](#49-0x0070-write-generic-parameters)
  - [4.10. 0x0071 Read generic parameters](#410-0x0071-read-generic-parameters)
  - [4.11. Parametri p0 do p13](#411-parametri-p0-do-p13)
  - [4.12. 0x0072 i 0x0073 trigger pragovi](#412-0x0072-i-0x0073-trigger-pragovi)
  - [4.13. 0x0074 i 0x0075 pragovi stanja 1](#413-0x0074-i-0x0075-pragovi-stanja-1)
  - [4.14. 0x0076 i 0x0077 hold pragovi](#414-0x0076-i-0x0077-hold-pragovi)
  - [4.15. 0x0078 i 0x0079 pragovi stanja 3](#415-0x0078-i-0x0079-pragovi-stanja-3)
  - [4.16. 0x0001 upis registra radara](#416-0x0001-upis-registra-radara)
  - [4.17. 0x0002 čitanje registara radara](#417-0x0002-čitanje-registara-radara)
  - [4.18. 0x0012 inženjerski parametri](#418-0x0012-inženjerski-parametri)
  - [4.19. 0x0060 IAP upit spremnosti](#419-0x0060-iap-upit-spremnosti)
  - [4.20. 0x0065 IAP čitanje ID-a čipa](#420-0x0065-iap-čitanje-id-a-čipa)
  - [4.21. 0x0061 IAP čitanje flega](#421-0x0061-iap-čitanje-flega)
  - [4.22. 0x0064 IAP brisanje i restart](#422-0x0064-iap-brisanje-i-restart)
- [5. Gejtovi i detekcija](#5-gejtovi-i-detekcija)
  - [5.1. Gejt i udaljenost](#51-gejt-i-udaljenost)
  - [5.2. Energija i dB](#52-energija-i-db)
  - [5.3. Najbliži i najdalji gejt](#53-najbliži-i-najdalji-gejt)
  - [5.4. Četiri niza pragova](#54-četiri-niza-pragova)
  - [5.5. Mašina stanja](#55-mašina-stanja)
  - [5.6. Pravila detekcije po stanju](#56-pravila-detekcije-po-stanju)
  - [5.7. Izračun udaljenosti](#57-izračun-udaljenosti)
  - [5.8. Podešavanje gejtova sa hosta](#58-podešavanje-gejtova-sa-hosta)
- [6. Kalibracija 0x09](#6-kalibracija-0x09)
  - [6.1. Parametri kalibracije](#61-parametri-kalibracije)
  - [6.2. Tok po okvirima](#62-tok-po-okvirima)
  - [6.3. Formula pragova](#63-formula-pragova)
  - [6.4. Kraj, fleš i restart](#64-kraj-fleš-i-restart)
  - [6.5. Šta host radi pre i posle](#65-šta-host-radi-pre-i-posle)
- [7. Fabričko stanje](#7-fabričko-stanje)
  - [7.1. Šta se gde čuva](#71-šta-se-gde-čuva)
  - [7.2. Fabričke vrednosti](#72-fabričke-vrednosti)
  - [7.3. Metode vraćanja](#73-metode-vraćanja)
  - [7.4. Okviri za metodu 2](#74-okviri-za-metodu-2)
  - [7.5. Rizici](#75-rizici)
- [8. Poznati defekti i preporuke za host](#8-poznati-defekti-i-preporuke-za-host)
  - [8.1. Defekti firmware-a](#81-defekti-firmware-a)
  - [8.2. Preporuke za host drajver](#82-preporuke-za-host-drajver)
- [9. Razlike između dokumentacije i firmware-a](#9-razlike-između-dokumentacije-i-firmware-a)
- [10. Otvorena pitanja i provera na uređaju](#10-otvorena-pitanja-i-provera-na-uređaju)

## 1. Uvod i legenda

### 1.1. Izvori

Redosled po autoritetu (kad se razlikuju, važi viši):

| # | Izvor | Putanja |
|---|---|---|
| 1 | Ghidra pseudo-C aplikacije | `decompiled/c/ld2410s_fw_v1.1.1.c` (HAL i biblioteke u ostalim `.c` fajlovima istog foldera) |
| 1 | Disasembler | `decompiled/fw_disasm_functions.txt` |
| 1 | Raspakovana RW sekcija (RAM od 0x20000000) | `decompiled/rw_section_0x20000000.bin`: tabela komandi +0x150, fabrički pragovi +0xF0, tabela perioda +0x130 |
| 2 | Postojeća analiza | `LD2410S-firmware-analiza.md` (revizije 3 i 4), `CLAUDE.md` |
| 3 | Hi-Link dokumenti | `original/md/HLK-LD2410S_serial_communication_protocol-V1.00.md`, `HLK-LD2410S_User_manual-V1.3.md`, `HLK-LD2410S_Operation_Guide-1.0.md`, `The_introduction_of_Updating_Firmware.md` |

Konvencije: adrese funkcija su adrese u flešu (npr. 0x08003BC4), adrese promenljivih su RAM adrese. Svi
višebajtni brojevi u okvirima su little-endian. Primeri okvira su sastavljeni skriptom iz formata u kodu; vrednosti
u primerima su izmišljene ili fabričke.

### 1.2. Oznake pouzdanosti

| Oznaka | Značenje |
|---|---|
| **K** | Potvrđeno u kodu; uz oznaku je adresa funkcije (npr. K 0x08003BC4). Kad je navedeno „disasm", provereno je i u asembleru, jer se Ghidra tu razlikovala ili je stvar kritična. |
| **D** | Iz Hi-Link dokumentacije (naveden dokument). |
| **Z** | Zaključak iz koda: nije direktno vidljivo u jednoj liniji, nego izvedeno iz više mesta ili iz konvencija PY32 HAL-a. |
| **N** | Nije provereno, otvoreno; naveden je način provere gde je poznat. |

Sve oznake K i Z su statička analiza; „potvrđeno u kodu" ne znači „izmereno na uređaju".

## 2. Hardver

### 2.1. Čipovi i memorija

| Stavka | Vrednost | Izvor |
|---|---|---|
| MCU | Puya **PY32F030K28** (ARM Cortex-M0+, 64 KB fleš, 8 KB RAM). Oznaka „F030K28" vidi se na čipu u `original/md/img/serial_protocol/fig1-1b_ld2410s_back_j1.png`. | D (fotografija), K (Puya HAL, stringovi `PY32_SPI_Read_Regs Error`, 0x0800AB64) |
| Radarski SoC | Iclegend **ICL1112**, 24 GHz; daje 16 kompleksnih range-binova po čirpu, MCU ne radi FFT | D (User manual, pogl. 1), K (0x0800D230) |
| Takt MCU-a | HSI sa trim vrednošću iz 0x1FFF0F10 i PLL; verovatno 48 MHz (24 MHz × 2) | K 0x0800380C (konfiguracija), Z (frekvencija), N (izmeriti) |
| LPTIM takt | LSI, preskaler 0xE00 (verovatno /128), tik ≈ 1/256 s; vremena spavanja u tabeli 0x20000130 su u tim tikovima | K 0x080037A0, 0x0800380C, Z |
| Bootloader (IAP) | oko 11 KB pre 0x08002C00; **nije** u .bin fajlu | Z (raspored), K (aplikacija kopira vektore sa 0x08002C00 u RAM i postavlja VTOR, 0x08003748) |
| Aplikacija | 0x08002C00 do oko 0x0800F300 | K (veličina .bin) |
| IAP fleg | 0x0800F400 (1 stranica od 128 B) | K 0x0800668C, 0x08006744 |
| Parametarski fleš | 0x0800F800 (reč dužine) + 0x0800F804 (podaci), 7 stranica × 128 B do 0x0800FB7F | K 0x0800529C |
| Serijski broj | 0x0800FB80 (dužina) + 0x0800FB84 (32 B) | K 0x08005254 |
| Kompajler | ARM Compiler, bez optimizacije (-O0), soft-float, Puya HAL | K (struktura koda, `__aeabi_*`) |
| Watchdog | **ne postoji** (IWDG i WWDG se ne koriste) | K (analiza, odeljak 10.2) |

### 2.2. Blok šema

```
                  24 GHz antena
                        │
             ┌──────────┴──────────┐
             │  ICL1112 (radar SoC) │
             └──┬───────────────┬──┘
   registri     │ SPI2 master   │ SPI1 slave + DMA (kružni)
   {reg,hi,lo}  │ 0x40003800    │ 0x40013000, okviri 0xAA … 0x55,
                │ PB2, PA8–PA10 │ PA5–PA7, PB0; 16 binova × I/Q int16 (BE)
             ┌──┴───────────────┴──┐
             │  PY32F030K28 (MCU)   │── PA12 (izlaz, uloga u 2.4)
             │  detekcija, protokol │
             └──┬─────────┬──────┬─┘
        USART2  │ PA4 TX  │ PA3 RX (i EXTI buđenje)
       115200   │         │       └── PA2 → OT2 (prisutnost)
                ▼         ▲
              J2 pin 3  J2 pin 4            J1: SWD (DIO, CLK)
              (OT1)     (RX)
```

Izvori: K 0x08005E30 (SPI2 pinovi), K 0x080093B0 (SPI1 pinovi i DMA kanal 0x4002001C), K 0x0800D2F8 (USART2
pinovi), K 0x0800752C (EXTI na PA3), K 0x0800BE68 (PA2), K 0x08006094 (SPI okvir 0xAA … 0x55, prema imenovanju
funkcije). Uloga pojedinačnih SPI pinova (SCK, MOSI, MISO, NSS) nije utvrđena (N).

### 2.3. Konektori J1 i J2

**J1, SWD** (D: Serial protocol V1.00, tabela 1-1):

| Pin | Ime | Funkcija | Napon |
|---|---|---|---|
| 1 | GND | masa | – |
| 2 | DIO | SWD podaci | 0–3,3 V |
| 3 | CLK | SWD takt | 0–3,3 V |
| 4 | 3V3 | napajanje | 3,0–3,6 V, tipično 3,3 V |

**J2, napajanje i UART** (D: Serial protocol V1.00, tabela 1-2; u PDF-u redovi greškom nose oznake „J1Pin1…5"):

| Pin | Ime | Funkcija (dokument) | GPIO (kod) | Izvor GPIO |
|---|---|---|---|---|
| 1 | 3V3 | napajanje 3,0–3,6 V | – | – |
| 2 | GND | masa | – | – |
| 3 | OT1 | UART_TX modula | PA4, USART2 AF9 | K 0x0800D2F8; Z (PA4 = TX jer je PA3 RX) |
| 4 | RX | UART_RX modula | PA3, USART2 AF4, i EXTI za buđenje | K 0x0800D2F8, 0x0800752C |
| 5 | OT2 | visoko = prisutnost, nisko = nema nikoga | PA2, push-pull izlaz | K 0x0800BE68, 0x08006D20; Z (PA2 = pin 5, šema nije dostupna) |

Na PY32F030 SWD je obično na PA13/PA14; to nije iz ovih izvora (N).

### 2.4. GPIO i periferije MCU-a

| Resurs | Upotreba | Izvor |
|---|---|---|
| USART2 0x40004400 | host UART, 115200 8N1, prijem preko prekida (RXNEIE), slanje blokirajuće (`HAL_UART_Transmit`, timeout 1000 ms) | K 0x0800D374, 0x0800DFD0 |
| PA4 | USART2 TX, režim 0x12 (po PY32 HAL konvenciji AF open-drain), interni pull-up | K 0x0800D2F8; Z (značenje 0x12) |
| PA3 | USART2 RX, interni pull-up; pre spavanja EXTI na obe ivice (IRQ6) | K 0x0800D2F8, 0x0800752C |
| PA2 | OT2: nisko kad je izveštavano stanje 0 ili 1, visoko kad je 2 ili 3; postavlja se pri svakom izveštaju | K 0x0800BEB8, 0x0800BEC8, 0x08006D20 |
| PA12 | push-pull, nisko na boot-u; visoko na početku obrade radarskog okvira, nisko posle buđenja, pre ponovne inicijalizacije radara. Pin je visok tokom celog spavanja, pa verovatno gasi ili blokira ICL1112 | K 0x0800B6E8, 0x0800C804, 0x0800C81E, 0x080067B4; Z (namena) |
| SPI2 0x40003800 | master, registri ICL1112: upis `{reg, hi, lo}`, čitanje `{reg|0x80, 0, 0}`, timeout 5000 | K 0x0800ABC0, 0x0800AB64, 0x0800C514 |
| SPI1 0x40013000 | slave, DMA kanal 2 u kružnom režimu, prijem čirpova | K 0x080093B0, 0x0800C4A8 |
| TIM14 0x40002000 | tajmer isteka config moda: PSC 4799, ARR 29999 (3 s pri taktu 48 MHz) | K 0x0800D1B8, 0x0800A7CE; D (Operation Guide 2.2.2: „3 seconds") |
| LPTIM1 0x40007C00 | buđenje iz STOP režima; ARR = period tekućeg stanja (`cfg+2`) | K 0x080037A0, 0x080037C8 |
| SysTick | HAL tik (1 ms) i detekcija pauze na RX liniji | K 0x0800D3AC |

### 2.5. Napajanje i povezivanje na host

| Stavka | Vrednost | Izvor |
|---|---|---|
| Napajanje | 3,0–3,6 V, tipično 3,3 V; bez izraženog spektralnog pika talasnosti ispod 100 kHz | D (User manual, tabela 2-1 i pogl. 10) |
| Prosečna struja | 0,04 / 0,12 / 0,6 mA (min / tip / max, kancelarija); „0,1 mA pri izveštaju 1 Hz"; grafici: 45 µA (minimalna brzina), 349 µA (srednja), 446 µA (maksimalna) | D (User manual, pogl. 1 i 2) |
| Logički nivo | 3,3 V (0–3,3 V na svim pinovima J2) | D |
| Veze | host TX → RX (J2-4), host RX ← OT1 (J2-3), GND, 3V3; OT2 opciono na ulaz hosta | D (User manual tabela 4-1, Operation Guide 1) |

Preporuke za host (Z, iz koda u 2.4 i 3.11):

- RX liniju modula držati na definisanom visokom nivou i dok host startuje. Svaka ivica na PA3 budi MCU i uvodi
  modul u config mod (3.11), pa plivajući ili nizak TX hosta zaustavlja izveštaje.
- TX modula je verovatno open-drain sa internim pull-up-om. Ako su ivice spore na dužem kablu, spoljni pull-up
  ka 3,3 V je razuman; nije provereno merenjem (N).
- Za oporavak od zaglavljivanja (8.1) napajanje modula voditi preko prekidača koji host kontroliše; reset pin ne
  postoji na J2.

### 2.6. Radarske karakteristike

| Stavka | Vrednost | Izvor |
|---|---|---|
| Opseg | 24–24,25 GHz, širina skeniranja 0,25 GHz, EIRP 10 dBm | D (User manual, tabela 2-1) |
| Gejtovi | 16 gejtova (0–15), 70 cm po gejtu | K 0x080070E4 (`gejt × 0x46`) |
| Domet | pokret 10 m (tabela) ili 8 m (tekst istog dokumenta), stacionarno 4 m; ugao ±60° pri montaži na zid na 1,5–2 m | D (User manual; dokument sam sebi protivreči za domet) |
| Tačnost udaljenosti | ±0,35 m (teorijski) | D (User manual, pogl. 11) |
| Fabrički najdalji gejt | 12 (8,4 m) | K 0x0800AD44 |
| Brzina merenja | po stanju: 0,5 Hz (prazno, fabrički), ≈ 4,2 Hz (provera i odbrojavanje), 4 Hz izveštaja i 0,5 Hz merenja u prisutnosti; vidi 3.9 | K, Z |
| Radna temperatura | −40 do 85 °C | D |

### 2.7. Tehnička ograničenja

| Ograničenje | Posledica | Izvor |
|---|---|---|
| Nema watchdog-a | svako zaglavljivanje traje do isključenja napajanja | K (analiza 10.2) |
| RX bafer 128 B bez provere granice | niz bajtova bez pauze duži od 128 B kvari RX stanje (8.1) | K 0x0800A870 |
| Parser prihvata `len` ≤ 118 (0x76) | duži okviri se odbacuju | K 0x08004454 |
| ACK najviše 58 u16 reči podataka | duži ACK se ne pošalje (dužina 0) | K 0x08006AA0 (`count < 0x3B`) |
| Fleš: svaka komanda 0x70–0x78 briše 7 stranica | habanje fleša; broj ciklusa za PY32F030 nije u ovim izvorima (N, proveriti u datasheet-u) | K 0x0800529C |
| 3 s posle uključenja modul ne inicijalizuje UART | prve 3 s modul ne odgovara i ne šalje ništa | K 0x0800BAD8 (`delay_ms(3000)` pre `uart2_init`) |
| Greške se ispisuju preko `printf` na isti UART | host može da primi ASCII tekst (8.1) | K 0x0800DE80 (`fputc` → USART2) |
| HardFault handler je prazan | posle hard fault-a MCU stoji | K 0x0800AB38 |

## 3. Komunikacija

### 3.1. UART

| Stavka | Vrednost | Izvor |
|---|---|---|
| Brzina | 115 200 bit/s (0x1C200) | K 0x0800D374; D |
| Format | 8 bita, bez parnosti, 1 stop bit (WordLength 0, StopBits 0, Parity 0), bez kontrole toka | K 0x0800D374; D |
| Redosled bajtova | little-endian | K (svi graditelji okvira); D |
| Kraj prijemnog bloka | ≈ 10 ms tišine (više od 10 SysTick tikova) | K 0x0800D3AC |

### 3.2. Komandni okvir i ACK

**Zahtev (host → modul):**

| Offset | Polje | Veličina | Vrednost |
|---|---|---|---|
| 0 | zaglavlje | 4 | `FD FC FB FA` |
| 4 | `len` | u16 | broj bajtova od komandne reči do repa (komandna reč + payload); prihvata se `len` ≤ 118 |
| 6 | komandna reč | u16 | npr. `FF 00` za 0x00FF |
| 8 | payload | `len − 2` | zavisi od komande |
| 6 + `len` | rep | 4 | `04 03 02 01` |

Parser 0x08004454 je mašina stanja koja čuva stanje između prijemnih blokova (K). Proverava zaglavlje bajt po
bajt, `len < 0x77`, upisuje `len` bajtova u 0x20000860 i proverava rep; tek ispravan rep poziva dispečer. Pri
neslaganju u zaglavlju vraća se na početak, ali **tekući bajt ne proverava ponovo** kao `FD` (sekvenca
`FD FD FC FB FA` se ne prepoznaje). Više okvira u jednom bloku obrađuje redom (K).

**ACK (modul → host), normalni oblik** (K 0x08006AA0, kad je 0xFF poslat sa vrednošću ≠ 0, što je uobičajeno):

| Offset | Polje | Veličina | Vrednost |
|---|---|---|---|
| 0 | zaglavlje | 4 | `FD FC FB FA` |
| 4 | `len` | u16 | `4 + 2 × broj_reči` |
| 6 | komandna reč ACK-a | u16 | `komanda | 0x0100` (npr. `FF 01`) |
| 8 | status | u16 | 0 = uspeh, 1 = greška (3.3) |
| 10 | podaci | `2 × broj_reči` | zavisi od komande |
| … | rep | 4 | `04 03 02 01` |

**ACK, stari oblik bez statusa** (K 0x08006AA0): ako je poslednji 0xFF bio bez vrednosti (`len` < 3) ili sa
vrednošću 0x0000, flag 0x20001620 je 0 i ACK nema statusnu reč: `len = 2 + 2 × broj_reči`, odmah posle komandne
reči idu podaci. Ovaj oblik koristi zvanični primer verzije iz protokola V1.00 (4.4). Izuzetak su 0x11 i IAP
komande, koje uvek imaju status (4.6, 4.19). Host treba da šalje 0xFF sa vrednošću `01 00`.

**Posle svakog ACK-a dispečer čeka 100 ms** (`delay_ms(100)`, K 0x08004240), pa tek onda obrađuje sledeći okvir.

### 3.3. Statusni kodovi i greške

| Situacija | Ponašanje | Izvor |
|---|---|---|
| Uspeh | status 0 | K |
| Komanda koja traži config mod, a on nije uključen | status 1, bez podataka; ništa se ne menja | K (svi handleri osim 0x00, 0xFF, 0xFE) |
| Nepoznata komandna reč | **nema ACK-a** (dispečer je ne nađe u tabeli) | K 0x08004240 |
| Neispravno zaglavlje ili rep, `len` > 118 | okvir se tiho odbacuje, nema ACK-a | K 0x08004454 |
| Prekratak payload (0x70–0x78 `len` < 8, 0x71–0x79 `len` < 4, 0x09 `len` ≠ 8, 0x7A prva reč ≠ 0) | status 1 | K 0x08003BC4, 0x0800468C, 0x08004D78 |
| Nepoznata parametarska reč u 0x70/0x71 | status 1, obrada ostatka okvira se prekida (4.9) | K |
| Gejt ≥ 16 u 0x72–0x79 | tiho se preskače, status 0 | K |
| Zahtev za ACK duži od 58 reči | ACK se ne gradi, šalje se 0 bajtova | K 0x08006AA0 |
| Config mod istekao | ništa se ne šalje; sledeća komanda dobija status 1 (ili buđenje, 3.11) | K 0x0800A7CE |

Status 1 je jedina vrednost greške u aplikaciji. IAP komande vraćaju 1 kad config mod nije uključen.

### 3.4. Izveštajni okviri

Modul sam šalje izveštaj posle svakog obrađenog radarskog okvira, osim u config modu (K 0x08006014: obrada i slanje
samo kad 0x200010E0 = 0). Tip bira 0x20000CD4 (komanda 0x7A, 4.7); posle svakog boot-a tip je 0 (K 0x0800AD44).

| Tip | Ukupno bajtova | `len` | Kada |
|---|---|---|---|
| 0 minimalni | 5 | – | podrazumevano |
| 1 standardni | 80 | 70 (0x46) | posle 0x7A sa 1 |
| 2 inženjerski | 99 | 89 (0x59) | posle 0x7A sa 2 (nedokumentovano) |
| 3 napredak | 13 | 3 | tokom kalibracije (0x09) |
| 4–255 | 80 | 70 | 0x7A sa tom vrednošću: format kao tip 1, u bajtu tipa je ta vrednost (K 0x08006D20; nema svrhe) |

Graditelj je 0x08006D20, TX bafer 0x2000164B (128 B). Okviri sa zaglavljem `F4 F3 F2 F1` imaju `len` = broj bajtova
od bajta tipa do repa `F8 F7 F6 F5`.

### 3.5. Tip 0 minimalni izveštaj

| Offset | Polje | Veličina | Sadržaj |
|---|---|---|---|
| 0 | zaglavlje | 1 | `6E` |
| 1 | stanje | u8 | izveštavano stanje & 0x0F: 0, 1 = nema nikoga; 2, 3 = prisutnost (5.5) |
| 2 | udaljenost | u16 | usrednjena udaljenost u cm (5.7); 0 u stanjima 0 i 1 |
| 4 | rep | 1 | `62` |

Primer (D: Operation Guide 2.2.1): `6E 02 23 00 62` = prisutnost, 35 cm.

### 3.6. Tip 1 standardni izveštaj

| Offset | Polje | Veličina | Sadržaj | Izvor |
|---|---|---|---|---|
| 0 | zaglavlje | 4 | `F4 F3 F2 F1` | K |
| 4 | `len` | u16 | `46 00` (70) | K |
| 6 | tip | u8 | `01` | K |
| 7 | stanje | u8 | izveštavano stanje, **ceo bajt** (bez maske): 0–3, ili 0x10–0x13 kad je stanje zaključano parametrom p0 (4.11) | K 0x08006D20 |
| 8 | udaljenost | u16 | usrednjena udaljenost, cm | K |
| 10 | „Reserved" (PDF) | u16 | gejt detekcije × 70 cm, bez usrednjavanja; 0 i kad nema mete i kad je meta u gejtu 0 | K 0x080070E4 |
| 12 | energije | 16 × u32 | `E[g] × 100`, odsečeno na ceo broj, za svih 16 gejtova bez obzira na min/max gejt | K 0x08006D20 |
| 76 | rep | 4 | `F8 F7 F6 F5` | K |

U stanju 3 (odbrojavanje) energije su 16-okvirni prosek, a ne trenutna vrednost (5.6). Primer (D: Operation Guide
3.5.4, vrednosti Hi-Link-a):

```
F4 F3 F2 F1 46 00 01 02 69 00 46 00 BC 1B 00 00 66 3B 00 00 0E 0D 00 00 F4 01 00 00
9C 01 00 00 64 00 00 00 64 00 00 00 DF 00 00 00 3C 01 00 00 5C 03 00 00 9C 01 00 00
D8 02 00 00 90 01 00 00 3C 01 00 00 58 02 00 00 84 03 00 00 F8 F7 F6 F5
```

Stanje 2, udaljenost 105 cm, gejt detekcije 1 (70 cm), gejt 0: 7100 → E = 71,00 → 20·log10(71,001) = 37,0 dB.

### 3.7. Tip 2 inženjerski izveštaj

Nedokumentovan. Uključuje se sa `0x7A` i vrednošću 2. K 0x08006D20:

| Offset | Polje | Veličina | Sadržaj |
|---|---|---|---|
| 0 | zaglavlje | 4 | `F4 F3 F2 F1` |
| 4 | `len` | u16 | `59 00` (89) |
| 6 | tip | u8 | `02` |
| 7 | stanje | u8 | izveštavano stanje (kao u tipu 1) |
| 8 | interno stanje | u8 | `cfg[0]`: 0–3 ili 0x10–0x13 (zaključano) |
| 9 | udaljenost | u16 | usrednjena, cm |
| 11 | gejt × 70 | u16 | kao „Reserved" u tipu 1 |
| 13 | p5 | u8 | najdalji gejt |
| 14 | p10 | u8 | najbliži gejt |
| 15 | period p11 | u16 | period stanja 0 u tikovima 1/256 s |
| 17 | period p12 | u16 | period iz p12 |
| 19 | period p2 | u16 | period stanja 2 |
| 21 | p6 | u16 | vreme bez prisustva, s |
| 23 | hold tajmer | u16 | preostali okviri hold tajmera (0x20000C0A) |
| 25 | p7 | u16 | trajanje stanja 3 u jedinicama od 4 okvira |
| 27 | brojač stanja 3 | u16 | 0x20000C0C |
| 29 | 0x20001623 | u8 | značenje nepoznato (N) |
| 30 | oznaka povratka | u8 | 0x20000C09: 1 = prisutnost ponovo uhvaćena iz stanja 3 |
| 31 | energije | 16 × u32 | kao u tipu 1 |
| 95 | rep | 4 | `F8 F7 F6 F5` |

Primer (izmišljene energije, fabrički parametri, stanje 2):

```
F4 F3 F2 F1 59 00 02 02 02 69 00 46 00 0C 00 00 02 00 02 40 00 28 00 11 00 06 00 00 00
00 00 BC 1B 00 00 66 3B 00 00 0E 0D 00 00 F4 01 00 00 9C 01 00 00 64 00 00 00 64 00
00 00 DF 00 00 00 3C 01 00 00 5C 03 00 00 9C 01 00 00 D8 02 00 00 90 01 00 00 3C 01
00 00 58 02 00 00 84 03 00 00 F8 F7 F6 F5
```

Ovaj tip je najbolji alat za testere: hold tajmer i brojač stanja 3 vide se uživo.

### 3.8. Tip 3 napredak kalibracije

| Offset | Polje | Veličina | Sadržaj |
|---|---|---|---|
| 0 | zaglavlje | 4 | `F4 F3 F2 F1` |
| 4 | `len` | u16 | `03 00` |
| 6 | tip | u8 | `03` |
| 7 | napredak | u16 | `(int)(brojač_okvira / (p13 × 4) × 100)`, procenat 0–100 |
| 9 | rep | 4 | `F8 F7 F6 F5` |

K 0x08006D20. PDF kaže „progress × 100", ali vrednost je procenat (D: Operation Guide 4.1.2 prikazuje 00, 01, 02, …).
Primer: `F4 F3 F2 F1 03 00 03 2A 00 F8 F7 F6 F5` = 42 %.

### 3.9. Brzina izveštaja

Između radarskih okvira MCU spava u STOP režimu, a LPTIM ga budi posle perioda tekućeg stanja (K 0x080067B4,
0x080037C8). Period je u tikovima od 1/256 s; frekvencijski parametri se pretvaraju preko tabele (K 0x0800C144,
RW 0x20000130):

```
indeks = (u8)((v / 10 − 0,5) × 2)            v u jedinicama 0,1 Hz
period = [512, 256, 170, 128, 102, 85, 73, 64, 56, 51, 47, 43, 39, 37, 35, 34][indeks]   (= 512 / (indeks + 1))
```

Važi za v = 5–80 (0,5–8 Hz u koracima od 0,5 Hz). Vrednost iznad 80 čita van tabele (bajtove tabele komandi), a
ispod 5 daje indeks 0 (Z, ponašanje `__aeabi_d2uiz` za negativan broj).

| Stanje | Period spavanja | Radarsko merenje | Izveštaj | Izvor |
|---|---|---|---|---|
| 0 prazno | iz p11 (fabrički 5 → 512 tikova = 2 s) | svaki period | svaki period | K 0x0800BED8, 0x0800C830 |
| 1 provera | 0x3D = 61 tik ≈ 0,238 s | svaki period | svaki period | K 0x0800C830 |
| 2 prisutnost | iz p2 (fabrički 40 → 64 tika = 0,25 s) | svakih `p2 / p12` perioda (fabrički 8 × 0,25 s = 2 s) | svaki period; između merenja **ponavlja se poslednji izveštaj** | K 0x080067B4; Z (tumačenje petlje) |
| 3 odbrojavanje | 61 tik ≈ 0,238 s | svaki period | svaki period | K 0x0800C830 |
| zaključano 0x12 | iz p12 | svaki period | svaki period | K 0x0800BED8 |
| kalibracija | 61 tik | svaki period | svaki period (tip 3) | K 0x080039A8 |
| config mod | ne spava | radar zaustavljen | nema | K 0x08006014 |

Detalj stanja 2 (K 0x080067B4): `odnos = p2 / p12` (celobrojno deljenje). Posle svakog buđenja brojač raste; dok
`brojač mod odnos ≠ 0`, MCU samo ponovo pošalje poslednji izveštaj iz TX bafera i opet spava. Petlja se prekida kad
stigne bajt na UART-u, stanje nije 2, `p2 = p12`, stanje je zaključano ili je tip izveštaja 3. Posledice (Z):

- U stanju 2 fabrički stižu 4 izveštaja u sekundi, a 7 od svakih 8 su kopije prethodnog; udaljenost i energije se
  menjaju na 2 s. Host ne treba da tumači ponovljen okvir kao novo merenje.
- Ako `p12 > p2`, `odnos = 0` i firmware deli nulom; ponašanje nije provereno (N). Držati `p12 ≤ p2`.
- Ako `p2` nije celobrojni umnožak `p12`, stvarna brzina merenja je `p2 / ⌊p2/p12⌋`, a hold traje kraće od p6
  (5.5).

Stvarni period je period spavanja plus vreme obrade i slanja, pa su frekvencije nešto niže od nominalnih (N,
izmeriti).

### 3.10. Pravila tajminga

| Pravilo | Vrednost | Izvor |
|---|---|---|
| Posle uključenja ili reseta | čekati najmanje 3 s pre prve komande; modul tada tek inicijalizuje UART | K 0x0800BAD8 |
| Jedna komanda u letu | poslati okvir, čekati ACK | K (dispečer obrađuje redom; RX bafer 128 B) |
| Posle ACK-a | čekati **najmanje 110 ms** (dispečer posle slanja ACK-a stoji 100 ms; bajtovi koji stignu u tom vremenu gomilaju se u isti RX bafer) | K 0x08004240, Z |
| Pauza između okvira | ≥ 10 ms tišine, da se okviri ne spoje u jedan RX blok | K 0x0800D3AC |
| Najduži niz bez pauze | ≤ 108 B (najduži ispravan okvir); nikad > 128 B | K 0x0800A870 |
| Config mod | sledeću komandu poslati u roku od 3 s od prethodnog ACK-a | K 0x0800D1B8; D (Operation Guide 2.2.2) |
| Timeout ACK-a na hostu | razumno 300–500 ms za obične komande; upis u fleš (0x70–0x78, 0x10) traje duže od čitanja (N, izmeriti) | Z |
| Posle 0x09 + 0xFE | izveštaji tipa 3 oko `p13 × 0,95` s, zatim restart (6.4) i ponovo 3 s tišine | K, Z |
| Posle 0x64 | restart bez ACK-a (4.22) | K |

### 3.11. Config mod, istek i buđenje

**Uključivanje.** Flag 0x200010E0 postavljaju komanda 0xFF (K 0x08004E48) i buđenje sa UART-a (K 0x080065D4). U
config modu radar je zaustavljen (SPI1 deinit), detekcija i izveštaji stoje, MCU ne spava.

**Istek.** TIM14 se pokreće na 0xFF i pri buđenju; ističe posle 3 s (Z: pri taktu 48 MHz; D: Operation Guide
kaže 3 s). Svaki handler koji traži config mod resetuje brojač (`config_timeout_restart`, K 0x0800D1F0). Izuzeci:
0x60 i 0x61 ga ne resetuju, a **0x65 ga zaustavlja**, pa posle 0x65 config mod ne ističe (K 0x080066EC). Na isteku
(K 0x0800A7CE) firmware briše flag i ponovo pokreće radar, **bez ACK-a i bez primene novih podešavanja**: novi
pragovi i parametri deluju tek kad detekcija promeni stanje (5.4), a stanje detekcije se ne resetuje. Uredan izlaz
je uvek 0xFE.

**Buđenje (važno za host).** Van config moda MCU skoro sve vreme spava u STOP režimu, a UART je tada isključen.
Pre spavanja RX pin PA3 se podešava kao EXTI na obe ivice (K 0x0800752C). Kad host pošalje bilo šta:

1. Prva ivica budi MCU; EXTI callback postavlja flag 0x20001648 i ponovo uključuje UART (K 0x08007F88).
2. Dok je flag postavljen, USART prekid čita i **odbacuje** primljene bajtove (K 0x0800D5B0). Okvir koji je
   probudio modul se zato gubi.
3. Glavna petlja vidi flag i poziva 0x080065D4: briše flag, uključuje config mod, zaustavlja radar, pokreće
   TIM14 i **sama šalje ACK za 0xFF**: `FD FC FB FA 08 00 FF 01 00 00 03 00 80 00 04 03 02 01`.

Posledice (Z):

- Ako host prvo pošalje 0xFF, dobija ACK koji izgleda kao normalan, iako 0xFF zapravo nije obrađen.
- Ako host prvo pošalje drugu komandu (npr. 0x73), dobija ACK za **0xFF**, a ne za 0x73. Host mora uvek da počne
  sa 0xFF i da tek posle tog ACK-a šalje ostale komande.
- Svaki šum na RX liniji prebacuje modul u config mod i zaustavlja izveštaje na najmanje 3 s.
- Buđenje postavlja flag 0x20001620 = 1, pa su sledeći ACK-ovi u normalnom obliku sa statusom.

## 4. Komande

### 4.1. Pregled dispečera

Tabela je u RAM-u na 0x20000150, zapisi od 12 B, kraj je `0xFFFF` na 0x20000270 (RW slika). Dispečer 0x08004240
traži komandnu reč u **jednoj** tabeli; IAP zapisi (od 0x20000240) imaju handler na +8, a ostali na +4.

| Komanda | Handler | Ime (Hi-Link) | Status u dokumentima | Config mod | Upis u fleš | Odeljak |
|---|---|---|---|---|---|---|
| 0x00FF | 0x08004E48 | Enable configuration | dokumentovana | ne | ne | [4.2](#42-0x00ff-enable-configuration) |
| 0x00FE | 0x08004EC4 | End configuration | dokumentovana | ne | ne | [4.3](#43-0x00fe-end-configuration) |
| 0x0000 | 0x08004D08 | Read firmware version | dokumentovana | ne | ne | [4.4](#44-0x0000-read-firmware-version) |
| 0x0012 | 0x08004F24 | – | nedokumentovana | da | ne | [4.18](#418-0x0012-inženjerski-parametri) |
| 0x0001 | 0x08005028 | – | nedokumentovana | da | ne | [4.16](#416-0x0001-upis-registra-radara) |
| 0x0002 | 0x08004B78 | – | nedokumentovana | da | ne | [4.17](#417-0x0002-čitanje-registara-radara) |
| 0x0010 | 0x08005148 | Write serial number | dokumentovana | da | da (SN stranica) | [4.5](#45-0x0010-write-serial-number) |
| 0x0011 | 0x08004C88 | Read serial number | dokumentovana | da | ne | [4.6](#46-0x0011-read-serial-number) |
| 0x007A | 0x08004D78 | Switch the module output mode | dokumentovana | da | ne | [4.7](#47-0x007a-switch-output-mode) |
| 0x0009 | 0x08004D78 | Automatically update the threshold | dokumentovana | da | na kraju kalibracije | [4.8](#48-0x0009-automatically-update-threshold) |
| 0x0070 | 0x08003BC4 | Write generic parameter | dokumentovana (deo parametara) | da | da | [4.9](#49-0x0070-write-generic-parameters) |
| 0x0072 | 0x08003BC4 | Write the trigger threshold | dokumentovana | da | da | [4.12](#412-0x0072-i-0x0073-trigger-pragovi) |
| 0x0074 | 0x08003BC4 | (User manual: „Write the SNR parameter") | V1.00 ne, User manual V1.3 drugačije | da | da | [4.13](#413-0x0074-i-0x0075-pragovi-stanja-1) |
| 0x0076 | 0x08003BC4 | Write the hold threshold | dokumentovana | da | da | [4.14](#414-0x0076-i-0x0077-hold-pragovi) |
| 0x0078 | 0x08003BC4 | – | nedokumentovana | da | da | [4.15](#415-0x0078-i-0x0079-pragovi-stanja-3) |
| 0x0071 | 0x0800468C | Read common parameter | dokumentovana | da | ne | [4.10](#410-0x0071-read-generic-parameters) |
| 0x0073 | 0x0800468C | Read trigger threshold | dokumentovana | da | ne | [4.12](#412-0x0072-i-0x0073-trigger-pragovi) |
| 0x0075 | 0x0800468C | (User manual: „Read the SNR parameter") | kao 0x74 | da | ne | [4.13](#413-0x0074-i-0x0075-pragovi-stanja-1) |
| 0x0077 | 0x0800468C | Read the hold threshold | dokumentovana | da | ne | [4.14](#414-0x0076-i-0x0077-hold-pragovi) |
| 0x0079 | 0x0800468C | – | nedokumentovana | da | ne | [4.15](#415-0x0078-i-0x0079-pragovi-stanja-3) |
| 0x0065 | 0x080066EC | (alat: „Get Firmware Information") | nedokumentovana | da | ne | [4.20](#420-0x0065-iap-čitanje-id-a-čipa) |
| 0x0061 | 0x0800668C | – | nedokumentovana | da | ne | [4.21](#421-0x0061-iap-čitanje-flega) |
| 0x0060 | 0x08006640 | – | nedokumentovana | da | ne | [4.19](#419-0x0060-iap-upit-spremnosti) |
| 0x0064 | 0x08006744 | – | nedokumentovana | da | **briše** | [4.22](#422-0x0064-iap-brisanje-i-restart) |

Druge komande ne postoje u V1.1.1 (K: tabela se završava na 0x20000270). Zapis `{0x01, 0x04, 0}` na 0x2000027C je
posle kraja tabele i dispečer ga ne vidi.

### 4.2. 0x00FF Enable configuration

Dokumentovana. Ne traži config mod. K 0x08004E48.

Zahtev:

| Polje | Veličina | Vrednost |
|---|---|---|
| komanda | u16 | `FF 00` |
| vrednost | u16 | `01 00` (PDF: „Command value 0x0001") |

ACK (kad je `len` ≥ 3):

| Polje | Veličina | Vrednost |
|---|---|---|
| status | u16 | `00 00` (uvek) |
| verzija protokola | u16 | `03 00` (PDF: „protocol version") |
| veličina bafera | u16 | `80 00` (128, veličina RX bafera) |

Šta radi: postavlja config mod, restartuje TIM14, zaustavlja radar (SPI1 deinit) i inicijalizuje SPI2. Vrednost iz
payload-a se pamti u 0x20001620 i bira oblik ACK-a za sve sledeće komande (3.2); vrednost 0 ili okvir bez vrednosti
(`len` = 2) daju stari oblik bez statusa i ACK samo sa komandnom rečju. Stanje detekcije se ne menja.

Primer:

```
→ FD FC FB FA 04 00 FF 00 01 00 04 03 02 01
← FD FC FB FA 08 00 FF 01 00 00 03 00 80 00 04 03 02 01
```

Isti ACK stiže i kad modul sam uđe u config mod posle buđenja (3.11).

### 4.3. 0x00FE End configuration

Dokumentovana. Ne traži config mod. K 0x08004EC4.

Zahtev: samo komanda `FE 00`. ACK: status `00 00` (uvek).

Šta radi:

1. Briše config mod i zaustavlja TIM14.
2. Ako je tip izveštaja 3 (posle 0x09 ili 0x7A sa 3): poziva 0x0800BB38 i **pokreće kalibraciju** (6.2).
3. Inače poziva `apply_radar_mode_config(stanje, 1)` (K 0x0800BED8): ako stanje nije zaključano (p0), **detekcija
   se vraća u stanje 0** (prazno), učitava pragove 0x72, računa `maxGate`/`minGate`, briše istoriju, MTI
   pozadinu, udaljenost i hold tajmer, i ponovo upisuje registre radara.
4. Ponovo pokreće prijem sa radara.

Posledica za host (K, Z): posle svake config sesije izveštaj pada na „nema nikoga" dok detekcija ponovo ne prođe
stanja 0 → 1 → 2 (tipično 0,5–3 s pri fabričkim parametrima). OT2 pada istovremeno.

Primer:

```
→ FD FC FB FA 02 00 FE 00 04 03 02 01
← FD FC FB FA 04 00 FE 01 00 00 04 03 02 01
```

### 4.4. 0x0000 Read firmware version

Dokumentovana. **Ne traži config mod** (ali van njega modul obično spava, 3.11). Restartuje TIM14. K 0x08004D08,
konstanta na 0x0800ED38.

ACK u normalnom obliku (5 reči):

| Polje | Veličina | Vrednost | Ime u User manual-u |
|---|---|---|---|
| status | u16 | `00 00` | – |
| tip uređaja | u16 | `00 80` (0x8000) | „Equipment type" |
| tip verzije | u16 | `00 00` | „Version type" |
| major | u16 | `01 00` | „Major version" |
| minor | u16 | `01 00` | „Minor version" |
| patch | u16 | `01 00` | „Patch version" |

U starom obliku (0x20001620 = 0) ACK nosi samo `major, minor, patch` bez statusa (`len` = 8), kao u PDF-u V1.00.

Primer:

```
→ FD FC FB FA 02 00 00 00 04 03 02 01
← FD FC FB FA 0E 00 00 01 00 00 00 80 00 00 01 00 01 00 01 00 04 03 02 01
```

### 4.5. 0x0010 Write serial number

Dokumentovana. Traži config mod. K 0x08005148, 0x0800CC84, 0x08005254.

Zahtev:

| Polje | Veličina | Vrednost |
|---|---|---|
| dužina | u16 | 1–32 (PDF: 8) |
| serijski broj | `dužina` | ASCII ili bilo koji bajtovi |

Provera: `dužina` ≤ 32, inače status 1. Dužina 0 ne menja SN u RAM-u, ali se stranica ipak prepiše postojećim SN-om.
Firmware ne proverava da li payload stvarno sadrži `dužina` bajtova; kraći payload upisuje zatečene bajtove iz
prijemnog bafera (Z). Posle upisa briše stranicu 0x0800FB80 i upisuje dužinu i 32 B (8 reči).

Fabrički SN kad je stranica prazna: `ICL_LP` + dva nulta bajta, dužina 8 (K 0x080051E4). Hi-Link alat i User manual
navode podrazumevani SN `12345678` (D); to nije vrednost iz firmware-a.

Primer (izmišljen SN):

```
→ FD FC FB FA 0C 00 10 00 08 00 31 32 33 34 35 36 37 38 04 03 02 01
← FD FC FB FA 04 00 10 01 00 00 04 03 02 01
```

### 4.6. 0x0011 Read serial number

Dokumentovana. Traži config mod. K 0x08004C88, ACK gradi 0x08006C0C (uvek sa statusom, bez obzira na 0x20001620).

ACK:

| Polje | Veličina | Vrednost |
|---|---|---|
| status | u16 | 0 ili 1 |
| dužina | u16 | dužina SN-a |
| serijski broj | `dužina` | bajtovi |

`len` ACK-a = `6 + dužina`. Van config moda ACK je `04 00 11 01 01 00` (status 1, bez dužine).

Primer (izmišljen SN):

```
→ FD FC FB FA 02 00 11 00 04 03 02 01
← FD FC FB FA 0E 00 11 01 00 00 08 00 31 32 33 34 35 36 37 38 04 03 02 01
```

### 4.7. 0x007A Switch output mode

Dokumentovana (vrednosti 0 i 1). Traži config mod. K 0x08004D78.

Zahtev:

| Polje | Veličina | Vrednost |
|---|---|---|
| reč 1 | u16 | mora biti `00 00`, inače status 1 |
| tip | u16 | 0 minimalni, 1 standardni, 2 inženjerski, 3 kalibracija na 0xFE; uzima se donji bajt |
| reč 3 | u16 | `00 00` (PDF ga šalje; firmware ga ne čita) |

Provere: dužina se ne proverava; nema provere opsega tipa (vrednosti 4–255 daju standardni format sa tom vrednošću u
bajtu tipa, 3.4). Tip važi odmah za sledeće izveštaje (koji stižu tek posle izlaska iz config moda). **Tip se ne
čuva u flešu**: posle svakog boot-a, restarta posle kalibracije ili 0x64 modul šalje minimalni izveštaj (K
0x0800AD44).

Tip 3 preko 0x7A pokreće kalibraciju na 0xFE sa sačuvanim faktorima p3, p8 i p13 (Z, isti put kao 0x09).

Primer (standardni izveštaj):

```
→ FD FC FB FA 08 00 7A 00 00 00 01 00 00 00 04 03 02 01
← FD FC FB FA 04 00 7A 01 00 00 04 03 02 01
```

### 4.8. 0x0009 Automatically update threshold

Dokumentovana. Traži config mod. K 0x08004D78.

Zahtev (`len` mora biti tačno 8, inače status 1):

| Polje | Veličina | Upisuje se u | Fabrički |
|---|---|---|---|
| trigger faktor | u16 (koristi se donji bajt) | p3 (0x200014F0) | 2 |
| retention faktor | u16 (donji bajt) | p8 (0x200014F2) | 1 |
| vreme skeniranja | u16, sekunde | p13 (0x200014F4) | 120 |

Takođe postavlja tip izveštaja na 3. **Kalibracija ne počinje odmah**, nego na 0xFE (4.3). ACK je običan status, a
ne napredak (PDF kaže „Return value: 2 bytes (progress ×100)"; snimak u Operation Guide 4.1.2 pokazuje običan ACK).
Faktori se upisuju u RAM; u fleš idu tek na kraju kalibracije zajedno sa pragovima. Nema provere opsega; p13 = 0
daje deljenje nulom u računu napretka i završava kalibraciju na prvom okviru (Z, N).

Detalji procesa su u [odeljku 6](#6-kalibracija-0x09).

Primer:

```
→ FD FC FB FA 08 00 09 00 02 00 01 00 78 00 04 03 02 01
← FD FC FB FA 04 00 09 01 00 00 04 03 02 01
→ FD FC FB FA 02 00 FE 00 04 03 02 01
← FD FC FB FA 04 00 FE 01 00 00 04 03 02 01
← F4 F3 F2 F1 03 00 03 00 00 F8 F7 F6 F5   … do 100 %, zatim restart
```

### 4.9. 0x0070 Write generic parameters

Dokumentovana (p2, p5, p6, p10, p11, p12). Traži config mod i `len` ≥ 8. K 0x08003BC4.

Zahtev: `{ parametarska reč u16 | vrednost u32 } × N`, `N = (len − 2) / 6`.

Obrada (K):

- Zapisi se obrađuju redom. Za svaki se odmah menja RAM.
- Nepoznata parametarska reč (> 0x0D): odmah status 1, **bez snimanja u fleš**; zapisi pre nje su već promenjeni u
  RAM-u i biće snimljeni tek pri sledećem uspešnom upisu. Posle greške pročitati stanje sa 0x71.
- Posle uspešne petlje cela radna struktura (0x2000149C, 92 B) se snima u fleš: briše se 7 stranica, čak i kad se
  vrednost ne menja.
- Nova podešavanja deluju na detekciju posle 0xFE (ili pri sledećoj promeni stanja, 5.4).
- Opsezi i provere po parametru su u [4.11](#411-parametri-p0-do-p13).

Redosled p10 i p5 je važan: svaki upis p5 ili p10 se proverava prema **trenutnoj** vrednosti drugog (4.11). Zato
uvek pisati **p10 pre p5**. Zvanični primer piše p5 pa p10, što pri smanjivanju dometa daje pogrešan rezultat.

Primer (fabričke vrednosti p10, p5, p6, p2, p12, p11; redosled p10 pre p5):

```
→ FD FC FB FA 26 00 70 00 0A 00 00 00 00 00 05 00 0C 00 00 00 06 00 28 00 00 00
  02 00 28 00 00 00 0C 00 05 00 00 00 0B 00 05 00 00 00 04 03 02 01
← FD FC FB FA 04 00 70 01 00 00 04 03 02 01
```

### 4.10. 0x0071 Read generic parameters

Dokumentovana. Traži config mod i `len` ≥ 4. K 0x0800468C.

Zahtev: `{ parametarska reč u16 } × N`, `N = (len − 2) / 2`. ACK: status + `{ vrednost u32 } × N`.

- Vrednosti se čitaju **iz fleša** (kopija na steku), a ne iz RAM-a; pošto se svaki upis odmah snima, razlika se ne
  vidi, osim posle 0x70 prekinutog greškom ili posle 0x09 pre kraja kalibracije (Z).
- p0 vraća **trenutno stanje detekcije** `cfg[0]` (0–3 ili 0x10–0x13), a ne upisanu vrednost.
- p2 se čita kao u32 iz polja u16; gornja 2 bajta su popuna (0 u praksi, Z).
- Nepoznata reč: status 1, bez podataka.
- **Najviše 16 reči po zahtevu.** Lokalni bafer ima 40 u16 reči; zahtev sa 22 ili više reči prepisuje brojač na
  steku (K disasm 0x0800468C: bafer sp+0x28, 0x50 B, brojač sp+0x7C). Iznad 29 reči ACK se ni ne šalje (3.3).

Primer (svih 14 parametara, fabričke vrednosti, stanje 0):

```
→ FD FC FB FA 1E 00 71 00 00 00 01 00 02 00 03 00 04 00 05 00 06 00 07 00 08 00 09 00
  0A 00 0B 00 0C 00 0D 00 04 03 02 01
← FD FC FB FA 3C 00 71 01 00 00 00 00 00 00 04 00 00 00 28 00 00 00 02 00 00 00 02 00
  00 00 0C 00 00 00 28 00 00 00 06 00 00 00 01 00 00 00 01 00 00 00 00 00 00 00 05 00
  00 00 05 00 00 00 78 00 00 00 04 03 02 01
```

### 4.11. Parametri p0 do p13

`pN` je parametarska reč komande 0x70/0x71. Sva polja su u radnoj strukturi 0x2000149C (osim p0) i čuvaju se u
flešu. K 0x08003BC4 (upis), 0x0800468C (čitanje), 0x0800AD44 (fabričke vrednosti).

| p | Reč | Ime (Hi-Link) | Značenje iz koda | Polje | Upisuje se | Fabrički | Validacija u firmware-u | Preporučeni opseg |
|---|---|---|---|---|---|---|---|---|
| p0 | 0x00 | – | Zaključavanje stanja (test). 0x10–0x13: detekcija stalno u stanju 0–3, mašina stanja se ne izvršava. Vrednost sa gornjim niblom 0: normalan rad. Čitanje vraća trenutno stanje. | `cfg[0]` 0x200000D8 (samo RAM) | u8 | 0 | gornji nibl 0 → 0; ostalo se upisuje; na 0xFE sve osim 0x11/0x12/0x13 postaje 0x10 | 0 ili 0x10–0x13 |
| p1 | 0x01 | – | Proširenje dometa u stanju 0: `maxGate = p5 + p1` (najviše 16); za p5 < 3 je `p5 + 1` | +0x43 | u8 | 4 | nema | 0–16 |
| p2 | 0x02 | Frequency of status reporting | brzina izveštaja u stanju 2, 0,1 Hz | +0x50 (u16) | donji bajt | 40 (4 Hz) | nema; samo donji bajt | 5–80, ≥ p12 |
| p3 | 0x03 | (alat: trigger koeficijent) | dB koji kalibracija dodaje za niz 0x72 | +0x54 | u8 | 2 | nema | 0–10 |
| p4 | 0x04 | – | dB koji kalibracija dodaje za niz 0x74 | +0x55 | u8 | 2 | nema | 0–10 |
| p5 | 0x05 | Detect the farthest distance gate | najdalji gejt (isključivo: gejtovi `< p5`) | +0x42 | u8 | 12 | ako p5 ≤ p10: p10 = 0 → p5 = 1; p10 = 16 → p10 = 15, p5 = 16; inače p5 = p10 + 1. **Nema gornje granice** | 1–16 |
| p6 | 0x06 | Unmanned delay time | vreme bez prisustva, s (hold tajmer, 5.5) | +0x40 | u8 | 40 | nema (dokument: 10–120) | 10–120 |
| p7 | 0x07 | – | trajanje stanja 3 u jedinicama od 4 okvira | +0x41 | u8 | 6 | nema | 3–30 (Z) |
| p8 | 0x08 | (alat: hold koeficijent) | dB koji kalibracija dodaje za niz 0x76 | +0x56 | u8 | 1 | nema | 0–10 |
| p9 | 0x09 | – | dB koji kalibracija dodaje za niz 0x78 | +0x57 | u8 | 1 | nema | 0–10 |
| p10 | 0x0A | Detect the nearest distance gate | najbliži gejt | +0x44 | u8 | 0 | ista korekcija kao kod p5; **nema gornje granice** | 0–15, < p5 |
| p11 | 0x0B | Response speed (5 Normal / 10 Fast); User manual i „Trigger refresh rate" | brzina merenja u stanju 0, 0,1 Hz | +0x48 | u32 | 5 (0,5 Hz) | nema | 5–80 |
| p12 | 0x0C | Frequency of distance reporting | brzina merenja u stanju 2 i osnova hold tajmera, 0,1 Hz | +0x4C | u32 | 5 (0,5 Hz) | nema | 5–80, ≤ p2, delilac p2 |
| p13 | 0x0D | (alat: scan time) | trajanje kalibracije, s | +0x58 | u16 | 120 | nema | 10–600 (Z) |

Napomene (K, Z):

- `maxGate` > 16 (p5 > 16 u stanjima 1–3, ili p10 > 15 koji podigne p5) čita energije i pragove van nizova od 16
  elemenata. Host mora da validira `0 ≤ p10 < p5 ≤ 16`.
- p11, p12 i p2 van 5–80 daju pogrešan period (3.9).
- p12 = 0: hold tajmer postaje 1 okvir (K 0x0800E154) i petlja stanja 2 deli nulom (N).
- p6 = 0: hold tajmer je 0, pa stanje 2 prelazi u 3 na prvom okviru bez mete (K 0x0800C9DC). Operation Guide kaže
  da je minimum 10 s; firmware to ne nameće.
- p0 se ne čuva u flešu; posle restarta je 0.

### 4.12. 0x0072 i 0x0073 trigger pragovi

Dokumentovane. Traže config mod. Upis K 0x08003BC4 (`len` ≥ 8), čitanje K 0x0800468C (`len` ≥ 4).

Niz 0x72 (0x2000149C, 16 × u8, dB) je aktivan u **stanju 0** (prazno, čeka se prvi pokret).

Upis: `{ gejt u16 | prag u32 } × N`, `N = (len − 2) / 6`. Upisuje se samo donji bajt praga (0–255 dB, bez provere
opsega; alat dozvoljava 10–95). Gejt ≥ 16 se tiho preskače. Posle petlje se snima u fleš i kad nijedan gejt nije bio
ispravan. Čitanje: `{ gejt u16 } × N`; ACK `{ prag u32 } × N`, za gejt ≥ 16 vraća 0; najviše 16 gejtova po zahtevu
(4.10).

Najduži ispravan okvir protokola je upis svih 16 gejtova: 108 B.

Primer upisa fabričkih vrednosti:

```
→ FD FC FB FA 62 00 72 00 00 00 30 00 00 00 01 00 2A 00 00 00 02 00 24 00 00 00 03 00
  22 00 00 00 04 00 20 00 00 00 05 00 1F 00 00 00 06 00 1F 00 00 00 07 00 1F 00 00 00
  08 00 1F 00 00 00 09 00 1F 00 00 00 0A 00 1F 00 00 00 0B 00 1F 00 00 00 0C 00 1F 00
  00 00 0D 00 1F 00 00 00 0E 00 1F 00 00 00 0F 00 1F 00 00 00 04 03 02 01
← FD FC FB FA 04 00 72 01 00 00 04 03 02 01
```

Primer čitanja:

```
→ FD FC FB FA 22 00 73 00 00 00 01 00 02 00 03 00 04 00 05 00 06 00 07 00 08 00 09 00
  0A 00 0B 00 0C 00 0D 00 0E 00 0F 00 04 03 02 01
← FD FC FB FA 44 00 73 01 00 00 30 00 00 00 2A 00 00 00 24 00 00 00 22 00 00 00 20 00
  00 00 1F 00 00 00 1F 00 00 00 1F 00 00 00 1F 00 00 00 1F 00 00 00 1F 00 00 00 1F 00
  00 00 1F 00 00 00 1F 00 00 00 1F 00 00 00 1F 00 00 00 04 03 02 01
```

### 4.13. 0x0074 i 0x0075 pragovi stanja 1

Nedokumentovane u protokolu V1.00. User manual V1.3 (7.3.10) opisuje 0x74/0x75 kao „SNR" pragove gejtova 8–15
starog firmware-a; u V1.1.1 je to drugi niz (K). Format, provere i fleš kao kod 0x72/0x73.

Niz 0x74 (0x200014AC) je aktivan u **stanju 1** (provera kandidata, 4 čirpa, ≈ 5,7 s). Fabrički: `43 40 35 35 33 33
30 30 30 30 30 30 30 30 30 30` dB.

Primer (fabričke vrednosti):

```
→ FD FC FB FA 62 00 74 00 00 00 2B 00 00 00 01 00 28 00 00 00 02 00 23 00 00 00 03 00
  23 00 00 00 04 00 21 00 00 00 05 00 21 00 00 00 06 00 1E 00 00 00 07 00 1E 00 00 00
  08 00 1E 00 00 00 09 00 1E 00 00 00 0A 00 1E 00 00 00 0B 00 1E 00 00 00 0C 00 1E 00
  00 00 0D 00 1E 00 00 00 0E 00 1E 00 00 00 0F 00 1E 00 00 00 04 03 02 01
← FD FC FB FA 04 00 74 01 00 00 04 03 02 01
→ FD FC FB FA 22 00 75 00 00 00 01 00 02 00 03 00 04 00 05 00 06 00 07 00 08 00 09 00
  0A 00 0B 00 0C 00 0D 00 0E 00 0F 00 04 03 02 01
← FD FC FB FA 44 00 75 01 00 00 2B 00 00 00 28 00 00 00 23 00 00 00 23 00 00 00 21 00
  00 00 21 00 00 00 1E 00 00 00 1E 00 00 00 1E 00 00 00 1E 00 00 00 1E 00 00 00 1E 00
  00 00 1E 00 00 00 1E 00 00 00 1E 00 00 00 1E 00 00 00 04 03 02 01
```

### 4.14. 0x0076 i 0x0077 hold pragovi

Dokumentovane. Format, provere i fleš kao kod 0x72/0x73.

Niz 0x76 (0x200014BC) je aktivan u **stanju 2** (prisutnost): svaki okvir sa metom iznad ovog niza obnavlja hold
tajmer. Hold je u V1.1.1 **apsolutan** prag u dB, istog formata kao trigger (primer u PDF-u sa vrednostima 15 i 9
odgovara starom, relativnom tumačenju). Fabrički: `45 42 36 33 32 28 28 28 28 28 28 28 28 28 28 28` dB.

Primer (fabričke vrednosti):

```
→ FD FC FB FA 62 00 76 00 00 00 2D 00 00 00 01 00 2A 00 00 00 02 00 24 00 00 00 03 00
  21 00 00 00 04 00 20 00 00 00 05 00 1C 00 00 00 06 00 1C 00 00 00 07 00 1C 00 00 00
  08 00 1C 00 00 00 09 00 1C 00 00 00 0A 00 1C 00 00 00 0B 00 1C 00 00 00 0C 00 1C 00
  00 00 0D 00 1C 00 00 00 0E 00 1C 00 00 00 0F 00 1C 00 00 00 04 03 02 01
← FD FC FB FA 04 00 76 01 00 00 04 03 02 01
→ FD FC FB FA 22 00 77 00 00 00 01 00 02 00 03 00 04 00 05 00 06 00 07 00 08 00 09 00
  0A 00 0B 00 0C 00 0D 00 0E 00 0F 00 04 03 02 01
← FD FC FB FA 44 00 77 01 00 00 2D 00 00 00 2A 00 00 00 24 00 00 00 21 00 00 00 20 00
  00 00 1C 00 00 00 1C 00 00 00 1C 00 00 00 1C 00 00 00 1C 00 00 00 1C 00 00 00 1C 00
  00 00 1C 00 00 00 1C 00 00 00 1C 00 00 00 1C 00 00 00 04 03 02 01
```

### 4.15. 0x0078 i 0x0079 pragovi stanja 3

Nedokumentovane. Format, provere i fleš kao kod 0x72/0x73.

Niz 0x78 (0x200014CC) je aktivan u **stanju 3** (odbrojavanje do odsustva). Poredi se sa energijom usrednjenom kroz
do 16 okvira, samo na gejtovima ispod 8 i uz uslov `Ē ≥ 10` (5.6). Odlučuje da li mirna osoba vraća senzor u
prisutnost. Fabrički: `42 38 29 28 28 25 25 25 25 25 25 25 25 25 25 25` dB.

Primer (fabričke vrednosti):

```
→ FD FC FB FA 62 00 78 00 00 00 2A 00 00 00 01 00 26 00 00 00 02 00 1D 00 00 00 03 00
  1C 00 00 00 04 00 1C 00 00 00 05 00 19 00 00 00 06 00 19 00 00 00 07 00 19 00 00 00
  08 00 19 00 00 00 09 00 19 00 00 00 0A 00 19 00 00 00 0B 00 19 00 00 00 0C 00 19 00
  00 00 0D 00 19 00 00 00 0E 00 19 00 00 00 0F 00 19 00 00 00 04 03 02 01
← FD FC FB FA 04 00 78 01 00 00 04 03 02 01
→ FD FC FB FA 22 00 79 00 00 00 01 00 02 00 03 00 04 00 05 00 06 00 07 00 08 00 09 00
  0A 00 0B 00 0C 00 0D 00 0E 00 0F 00 04 03 02 01
← FD FC FB FA 44 00 79 01 00 00 2A 00 00 00 26 00 00 00 1D 00 00 00 1C 00 00 00 1C 00
  00 00 19 00 00 00 19 00 00 00 19 00 00 00 19 00 00 00 19 00 00 00 19 00 00 00 19 00
  00 00 19 00 00 00 19 00 00 00 19 00 00 00 19 00 00 00 04 03 02 01
```

### 4.16. 0x0001 upis registra radara

Nedokumentovana, inženjerska. Traži config mod. K 0x08005028 (disasm).

Zahtev:

| Polje | Veličina | Sadržaj |
|---|---|---|
| sel | u16 | pomera se ulevo za 1 i prosleđuje kao „adresa uređaja"; SPI funkcije je ne koriste. Za `sel << 1 = 0x40` poziva se i prazna funkcija 0x0800BDD0 |
| zapisi | `{ reg u8, popuna u8, vrednost u16 } × N` | `N = (len − 4) / 4` |

Za svaki zapis: upis `{reg, hi, lo}` preko SPI2, pauza 10 ms, čitanje registra i poređenje sa upisanom vrednošću.
Ako se bilo koja razlikuje, status je 1 (obrada se nastavlja). ACK nema podataka.

Trajnost (Z): registri iz inicijalne tabele radara (0x0800EDE0/0x0800EF48 + 0x0800F0B0/0x0800F0D0) ponovo se
upisuju na 0xFE, pri promeni stanja i posle svakog buđenja (K 0x080067B4, 0x0800BED8). Upis preko 0x01 zato traje
samo do sledećeg ponovnog upisa tabele. Greška SPI prenosa zaustavlja firmware u beskonačnoj petlji uz ispis
`PY32_SPI_Write_Regs Error` (K 0x0800ABC0).

Ne koristiti bez mape registara ICL1112. Primer formata (izmišljen registar i vrednost):

```
→ FD FC FB FA 08 00 01 00 20 00 10 00 34 12 04 03 02 01
← FD FC FB FA 04 00 01 01 00 00 04 03 02 01
```

### 4.17. 0x0002 čitanje registara radara

Nedokumentovana, inženjerska, **neispravna u V1.1.1**. Traži config mod. K 0x08004B78 (disasm).

Zahtev:

| Polje | Veličina | Sadržaj |
|---|---|---|
| sel | u16 | kao kod 0x01, ne koristi se |
| registri | `{ reg u8, popuna u8 } × N` | `N = (len − 4) / 2`; provera `N < 501` |

Namera: ACK sa `{ vrednost u16 } × N`. Stvarno ponašanje (K disasm 0x08004BFE–0x08004C46): pročitane vrednosti se
upisuju na adresu **promenljive** koja čuva pokazivač izlaznog bafera (sp+0x28), a ne u bafer. Zato:

- ACK sadrži N reči zatečenih podataka iz bafera 0x200010E4 (ostatak prethodnog ACK-a), a ne vrednosti registara.
- Za N ≥ 3 prepisuju se lokalne promenljive, za N ≥ 5 pokazivač na ulazni okvir (sledeći indeksi se čitaju sa
  pogrešne adrese), a za N ≥ 11 i adresa povratka: očekuje se HardFault i zaglavljivanje (Z).

Ne koristiti. Primer formata (N = 1; ACK sadrži zatečene bajtove, ovde izmišljene):

```
→ FD FC FB FA 06 00 02 00 20 00 10 00 04 03 02 01
← FD FC FB FA 06 00 02 01 00 00 34 12 04 03 02 01
```

### 4.18. 0x0012 inženjerski parametri

Nedokumentovana. Traži config mod. K 0x08004F24.

Zahtev: `{ id u16 | vrednost u32 } × N`, `N = (len − 2) / 6`; upisuje se donjih 16 bita vrednosti u `g_eng_params[id]`
(0x200016F0, 3 × u16) za `id` 0, 1, 2. Drugi `id` daje status 1, ali se obrada nastavlja. Ne čuva se u flešu. U
aplikaciji niko ne čita ove tri reči (K: jedine reference su u handleru), pa komanda nema vidljiv efekat (Z).

Primer (izmišljena vrednost):

```
→ FD FC FB FA 08 00 12 00 00 00 10 00 00 00 04 03 02 01
← FD FC FB FA 04 00 12 01 00 00 04 03 02 01
```

### 4.19. 0x0060 IAP upit spremnosti

Nedokumentovana; prvi korak nadogradnje u Hi-Link alatu (D: User manual 4.7 i Operation Guide 3.4 opisuju samo
korake u alatu, a redosled komandi je iz analize, revizija 4). Traži config mod, ne restartuje TIM14. K 0x08006640.

IAP ACK (K 0x0800AC20) uvek ima status i 4 B podataka:

| Polje | Veličina | Vrednost |
|---|---|---|
| status | u16 | 0 u config modu, 1 van njega |
| vrednost | u32 | 2 u config modu, 0 van njega |

Payload zahteva se ne čita.

```
→ FD FC FB FA 02 00 60 00 04 03 02 01
← FD FC FB FA 08 00 60 01 00 00 02 00 00 00 04 03 02 01
```

### 4.20. 0x0065 IAP čitanje ID-a čipa

Nedokumentovana; korak „Get Firmware Information" u alatu (Z). Traži config mod. **Zaustavlja TIM14**, pa config mod
posle nje ne ističe sam (K 0x080066EC). Vraća u32 reč sa 0x1FFF0E00 (K 0x080082E0); da li je to jedinstveni ID
čipa ili ID modela nije provereno (N). Alat prikazuje „Device ID", na snimku 0x41503430 (D: Operation Guide 3.4).

Defekt (K disasm 0x08006732): handler ne upisuje dužinu ACK-a u 0x20000DD8, pa dispečer šalje novi ACK sa
**dužinom prethodnog odgovora**. Posle 0xFF ili 0x60 (oba 18 B) dužina slučajno odgovara; posle dužeg ACK-a host
dobija višak zatečenih bajtova, a posle kraćeg odsečen okvir. Uvek slati 0x65 odmah posle 0x60 ili 0xFF.

```
→ FD FC FB FA 02 00 65 00 04 03 02 01
← FD FC FB FA 08 00 65 01 00 00 78 56 34 12 04 03 02 01      (ID izmišljen)
```

### 4.21. 0x0061 IAP čitanje flega

Nedokumentovana. Traži config mod. K 0x0800668C, 0x0800751E.

Samo čita reč na 0x0800F400 i vraća bit 0 kao u32. Aplikacija tu reč nikad ne upisuje; briše je samo 0x64 (posle
brisanja je 0xFFFFFFFF, pa bit 0 = 1). Verovatno je postavlja bootloader; značenje (npr. „App0/App1" iz alata) nije
utvrđeno (N).

```
→ FD FC FB FA 02 00 61 00 04 03 02 01
← FD FC FB FA 08 00 61 01 00 00 01 00 00 00 04 03 02 01      (vrednost primera)
```

### 4.22. 0x0064 IAP brisanje i restart

Nedokumentovana; poslednji korak pre slanja nove slike u Hi-Link alatu (Z). K 0x08006744, 0x0800B4BC.

- U config modu: briše 0x0800F400 (1 stranica) i **ceo parametarski fleš** 0x0800F800–0x0800FB7F (7 stranica), pa
  radi SYSRESETREQ (AIRCR = 0x05FA0004). **ACK ne stiže.**
- Van config moda: ACK sa statusom 1, bez podataka.

Serijski broj (0x0800FB80) ostaje. Ako posle restarta krene aplikacija, `load_default_thresholds` nalazi prazan
fleš, učitava fabričke pragove i parametre i odmah ih snima (K 0x0800AD44). **Da li bootloader posle obrisanog flega
0x0800F400 pokreće aplikaciju ili čeka novi firmware nije provereno** (N, bootloader nije u .bin fajlu); vidi 7.5.

```
→ FD FC FB FA 02 00 64 00 04 03 02 01
   (u config modu: nema odgovora; restart)
← FD FC FB FA 04 00 64 01 01 00 04 03 02 01      (van config moda)
```

## 5. Gejtovi i detekcija

### 5.1. Gejt i udaljenost

- Radar daje 16 range-binova po čirpu; firmware ih zove gejtovima 0–15 (K 0x0800D230).
- Gejt g odgovara udaljenosti `g × 70 cm` (K 0x080070E4). Gejt 0 je 0 cm, gejt 12 je 840 cm.
- Prikaz u alatu „maksimalna udaljenost 8,4 m" = p5 = 12 (D: Operation Guide 3.2.2, „samo umnošci 0,7 m").

### 5.2. Energija i dB

Lanac obrade (K, detalji u analizi 3 i 14): ICL1112 → 16 kompleksnih binova (I/Q int16, big-endian) po čirpu → MTI
uklanjanje statičke pozadine (`bg = x/2^k + bg·(2^k − 1)/2^k`, k = 3 u stanjima 0–2, k = 6 u stanju 3) → koherentno
usrednjavanje čirpova → amplituda `E = sqrt(re² + im²)`.

| Veličina | Formula | Izvor |
|---|---|---|
| Energija u izveštaju | `v = (uint32)(E × 100)` | K 0x08006D20 |
| Energija na hostu | `E = v / 100` | – |
| dB za poređenje sa pragom | `dB = 20 · log10(E + 0,001)` | K 0x0800B4EC, 0x0800CDBC |
| Uslov mete u gejtu | `dB ≥ prag[g]` (prag u8, dB) | K |
| Najmanja vrednost | `v = 0` → −60 dB; `v ≤ 100` → ≤ 0 dB | – |

Host koji računa `20·log10(v/100 + 0,001)` dobija **istu** veličinu koju firmware poredi sa pragovima. Prvi okvir
posle svake promene stanja u stanjima 0 i 2 ima sve energije 0 (MTI reset, jedan čirp), a u stanjima 1 i 3 oslabljene
(analiza 14.2); takav okvir ne treba tumačiti kao merenje.

### 5.3. Najbliži i najdalji gejt

`cfg` (0x200000D8) čuva `minGate` (+8) i `maxGate` (+6, isključivo). K 0x0800BED8, 0x0800C830:

| Stanje | `minGate` | `maxGate` |
|---|---|---|
| 0 | p10 | `p5 + p1`, najviše 16; za p5 < 3: `p5 + 1` |
| 1, 2, 3 | p10 | p5 (stanje 3 dodatno najviše 8) |

Stanje 1 ipak gleda **svih 16 gejtova** (5.6), ali u stanje 2 prelazi samo ako je meta na gejtu `< p5`.

Kratak domet (p5 < 3): u zaključanim stanjima 0x11, 0x12 i 0x13 se pragovi gejtova 0–5 umanjuju za 6 dB (stanje 1)
ili 5 dB (stanja 2 i 3), i u radarske registre 0x77, 0x70, 0x6D i 0x2F upisuju se posebne vrednosti (K 0x0800E000,
0x080055E0). U normalnom radu 0xFE uvek vraća stanje 0, a promena stanja kopira niz bez korekcije, pa korekcija pragova
praktično važi samo u zaključanim stanjima (K, Z).

### 5.4. Četiri niza pragova

| Niz | Komanda | RAM | Aktivan u stanju | Energija sa kojom se poredi | Kalibracija |
|---|---|---|---|---|---|
| trigger | 0x72 / 0x73 | 0x2000149C | 0 prazno | trenutna, 1 čirp, k = 3 | max + p3 |
| (stanje 1) | 0x74 / 0x75 | 0x200014AC | 1 provera | prosek čirpova 1–3, k = 3 | max + p4 |
| hold | 0x76 / 0x77 | 0x200014BC | 2 prisutnost | trenutna, 1 čirp, k = 3 | max + p8 |
| (stanje 3) | 0x78 / 0x79 | 0x200014CC | 3 odbrojavanje | 16-okvirni prosek, k = 6 | max + p9 |

Detekcija čita samo kopiju aktivnog niza na 0x20000D3C. Kopiranje (K 0x0800C830, 0x0800E000):

- pri svakoj promeni stanja, iz niza novog stanja;
- na 0xFE i na boot-u, iz niza stanja 0 (ili zaključanog stanja).

Zato upis praga deluje tek posle 0xFE ili kad detekcija sledeći put uđe u to stanje; istek config moda (3.11) ne
kopira ništa.

### 5.5. Mašina stanja

K 0x0800C9DC (prelazi) i 0x0800C830 (parametri novog stanja).

```
               meta (bilo koji gejt)          meta na gejtu < p5, dok je brojač < 24
 ┌──────────┐ ─────────────────────▶ ┌──────────┐ ─────────────────────────────▶ ┌────────────┐
 │0 PRAZNO  │                        │1 PROVERA │                                │2 PRISUSTVO │◀┐ meta:
 │N=1, p11  │ ◀───────────────────── │N=4, 61 t │                                │N=1, p2/p12 │─┘ T = p6·p12/10
 └──────────┘ brojač = 24 i (nema    └──────────┘                                └────────────┘
      ▲       mete ili gejt ≥ p5)                                                       │ T = 0
      │                                                                                 ▼
      │            p7·4 okvira bez mete              ┌──────────────────┐   meta (posle 8 okvira)
      └───────────────────────────────────────────── │3 ODBROJAVANJE    │ ─────────▶ 2 (oznaka 0x20000C09 = 1)
                                                     │N=4, 61 t, k = 6  │
                                                     └──────────────────┘
```

| Stanje | Izveštaj | OT2 | Ulaz | Izlaz |
|---|---|---|---|---|
| 0 | 0 | nisko | boot, 0xFE, iz 1 ili 3 | meta → 1 |
| 1 | 1 | nisko | iz 0 | brojač raste do 24; meta na gejtu < p5 dok je brojač < 24 → 2; na 24. okviru bez mete ili sa metom ≥ p5 → 0; meta posle 24. okvira drži stanje 1 |
| 2 | 2 ili 3 | visoko | iz 1, iz 3 | meta → T = `p6 × p12 / 10` okvira (najmanje 1, 0 za p6 = 0); bez mete T − 1, na 0 → 3 |
| 3 | 2 ili 3 | visoko | iz 2 | meta (uz uslove 5.6) → 2 i oznaka = 1; `p7 × 4` okvira bez mete → 0 |

- Izveštavano stanje (K 0x080070E4): 2 ili 3 interno → izveštava se 3 ako je oznaka 0x20000C09 = 1, inače 2. Oznaka se
  postavlja pri povratku 3 → 2, a briše pri prvoj meti u stanju 2 ili ulasku u stanje 0. **Odbrojavanje (stanje 3) se ne
  vidi u izveštaju.**
- Zaključano stanje (p0 = 0x1X): mašina se ne izvršava, izveštava se `0x1X` (minimalni okvir maskira na 0–3).
- Fabrički trajanja (Z, iz 3.9): stanje 1 najviše 24 × 0,238 s ≈ 5,7 s; hold T = 40 × 0,5 = 20 okvira stanja 2, a
  okvir stanja 2 traje `p2/p12 = 8` perioda od 0,25 s, pa hold traje ≈ 40 s = p6; stanje 3 je 24 okvira ≈ 5,7 s.
  Od poslednjeg pokreta do izveštaja „nema nikoga" prođe ≈ p6 + 5,7 s. **Nije izmereno** (N; tip izveštaja 2 pokazuje T
  i brojač stanja 3).
- Nepoznato stanje (nije 0–3, a nije zaključano) ispisuje `========= Error State =========` na UART i zaustavlja
  firmware (K 0x0800C9DC, 0x0800CDBC).

### 5.6. Pravila detekcije po stanju

K 0x0800CDBC (`detect_target`) i 0x0800B4EC. Rezultat je `{detektovano, gejt}`; uzima se **prvi** gejt koji ispuni
uslov (najbliži), a ne najjači.

| Stanje | Gejtovi | Uslov |
|---|---|---|
| 0 i 2 | `minGate … maxGate − 1` | `dB(E[g]) ≥ prag[g]` i lokalni maksimum: `E[g] ≥ E[g−1]` i `E[g] ≥ E[g+1]`; na `minGate` samo desni sused, na `maxGate − 1` samo levi |
| 1 | svih 16 | `dB(E[g]) ≥ prag[g]`, bez suseda i bez min/max gejta |
| 3 | `minGate … min(maxGate, 8) − 1` | prvih 8 okvira posle ulaska nema detekcije; zatim `Ē = Σ(poslednjih ≤ 16 okvira) / 16`, `dB(Ē[g]) ≥ prag[g]`, lokalni maksimum kao gore i `Ē[g] ≥ 10` (20 dB) |

U stanju 3 deli se sa 16 i kad ima manje od 16 okvira, pa prosek posle zagrevanja raste postepeno. Ivica desnog
suseda se proverava prema `maxGate − 1`, a ne prema 7, pa za `maxGate` > 8 gejt 7 gleda i gejt 8 (K).

### 5.7. Izračun udaljenosti

K 0x080070E4, 0x0800AE20, 0x0800B1F0.

- „Reserved"/raw polje: `gejt detekcije × 70`.
- Stanja 0 i 1: udaljenost 0, istorija se briše.
- Prvi okvir stanja 2 posle stanja 1: u istoriju ide `gejt × 70`, bez interpolacije.
- Inače, kad postoji meta, parabolična interpolacija vrha nad izlaznim energijama `y₋ = E[g−1]`, `y₀ = E[g]`,
  `y₊ = E[g+1]`:

  ```
  δ = (y₊ − y₋) / (2 · (2·y₀ − y₋ − y₊))
  d = (g + δ) × 70 cm          (odsečeno na ceo broj)
  ```

  Na `minGate` je `y₋ = y₀`, na `maxGate − 1` je `y₊ = y₀`; meta na gejtu 0 na ivici daje 35 cm. U stanju 3 se koriste
  usrednjene energije.
- Vrednost ide u istoriju od 10 × u16 (pomeranje, 0x20001484). Izveštava se `distance_average`: za n < 5 običan prosek;
  za n ≥ 5 sortiranje i prosek srednjih 3–4 vrednosti (n < 9) ili 5–6 (n ≥ 9).
- Stanje 2 ili 3 bez mete: istorija se ne menja, ponavlja se poslednja usrednjena udaljenost.
- Zaključana stanja: 0x10 i 0x13 daju 0; 0x11 i 0x12 `gejt × 70` bez interpolacije, a bez mete ponavlja se poslednja
  vrednost.
- Ako je istorija prazna u stanju 2 ili 3, firmware ispisuje kineski tekst („nema važećih podataka za usrednjavanje
  udaljenosti") i staje (K, string na 0x0800F179).

### 5.8. Podešavanje gejtova sa hosta

Preporuke (Z, iz 5.3–5.6):

1. Domet: postaviti p10 pa p5 (4.9). `p5 = ceil(domet_cm / 70)`, najviše 16. Fabrički 12 (8,4 m); User manual kaže da
   je stvarni domet oko 8 m.
2. p1 (fabrički 4) produžava „buđenje" u stanju 0 preko p5. Ako lažna buđenja dolaze iz daljine, smanjiti p1; potvrda u
   stanje 2 ionako traži gejt < p5.
3. Pragove menjati na osnovu izmerenih energija u praznoj prostoriji: standardni izveštaj (tip 1), nekoliko minuta,
   maksimum po gejtu u dB, pa prag = maksimum + 2–3 dB za 0x72, + 1–2 dB za 0x76 (isti princip kao kalibracija, 6.3).
   Za praćenje u stanju 3 koristiti tip 2 (vidi se interno stanje).
4. Gejtove van dometa nije potrebno dirati (detekcija ih ne gleda, osim stanja 1, koje ionako ne potvrđuje metu ≥ p5).
5. Posle upisa obavezno 0xFE; očekivati kratko „nema nikoga" (4.3).
6. Ne pisati u fleš periodično: svaka komanda 0x70–0x78 briše 7 stranica. Pre upisa pročitati (0x71/0x73/…) i pisati
   samo stvarne promene.
7. Lažni alarmi zbog ventilatora ili zavese: povećati pragove tog gejta u 0x72 i 0x74. Gubljenje mirne osobe: smanjiti
   0x76 i 0x78 za te gejtove ili povećati p6 (D: Operation Guide 4.2 daje isti smer).

## 6. Kalibracija 0x09

### 6.1. Parametri kalibracije

| Parametar | Izvor vrednosti | Fabrički | Uticaj |
|---|---|---|---|
| p3 trigger faktor | 0x09 (reč 1) ili 0x70 | 2 | dB iznad maksimuma za 0x72 |
| p8 retention faktor | 0x09 (reč 2) ili 0x70 | 1 | dB iznad maksimuma za 0x76 |
| p13 vreme skeniranja | 0x09 (reč 3) ili 0x70 | 120 s | broj okvira = `p13 × 4` |
| p4 | samo 0x70 | 2 | dB iznad maksimuma za 0x74 |
| p9 | samo 0x70 | 1 | dB iznad maksimuma za 0x78 |
| p7 | samo 0x70 | 6 | period resetovanja k = 6 pozadine: `p7 × 4` okvira |

### 6.2. Tok po okvirima

K 0x08004D78, 0x08004EC4, 0x0800BB38, 0x080039A8, 0x0800B80C, 0x08007588, 0x080052EC.

1. `0xFF` → `0x09` (ACK status 0): upisuje p3, p8, p13 u RAM i tip izveštaja 3.
2. `0xFE`: tip je 3, pa 0x0800BB38 briše bafere, brojač okvira 0x20000DDA i pozadine, učitava radarsku konfiguraciju
   za 4 čirpa i ponovo pokreće radar. Detekcija i mašina stanja ne rade dok traje kalibracija.
3. Svaki radarski okvir (period 61 tik ≈ 0,238 s; MCU između okvira spava):
   - brojač okvira + 1;
   - tri energije: `E_A` (čirp 0, MTI k = 3, kao stanja 0/2), `E_C` (prosek čirpova 1–3, k = 3, kao stanje 1), `E_B`
     (16-okvirni prosek čirpova 1–3, k = 6, kao stanje 3; posle 8 okvira zagrevanja);
   - od 24. okvira (brojač ≥ 24) pamti se maksimum po gejtu: `max_A`, `max_C`, `max_B`;
   - šalje se izveštaj tipa 3 sa napretkom (3.8).
4. Kad je brojač ≥ `p13 × 4`: računaju se pragovi (6.3), snimanje i restart (6.4).

Firmware računa 4 okvira u sekundi, a stvarno ih je ≈ 4,2, pa skeniranje traje ≈ 95 % zadatog vremena (120 s →
≈ 114 s) (Z).

### 6.3. Formula pragova

K 0x080052EC:

```
dB(x) = (int)(20 · log10(x + 0,001) + 0,5)          zaokruživanje
ako je max ≤ 1,0 (sirovo ≤ 100):  max = 100 + rand() % 10     → ≈ 40–41 dB
0x72[g] = dB(max_A[g]) + p3
0x76[g] = dB(max_A[g]) + p8
0x74[g] = dB(max_C[g]) + p4
0x78[g] = dB(max_B[g]) + p9
```

Rezultat se upisuje kao u8 bez provere opsega (prelivanje iznad 255 nije sprečeno, Z). Gejt bez ikakve energije dobija
≈ 40–41 dB + faktor, a ne nisku vrednost.

### 6.4. Kraj, fleš i restart

Posle izračuna: brišu se maksimumi, cela radna struktura (pragovi + p0–p13 bez p0) snima se u fleš, pauza 10 ms i
**SYSRESETREQ** (K 0x080084E8 → 0x0800B4D0). Poslednji izveštaj tipa 3 nosi 100 %. Posle restarta: 3 s tišine,
minimalni izveštaj, config mod isključen, stanje 0.

Prekid kalibracije (Z): `0xFF` (zaustavlja radar) → `0x7A` sa 0 ili 1 → `0xFE`. Pragovi se ne menjaju, jer se upisuju
samo na kraju. Isključenje napajanja takođe prekida kalibraciju (tip 3 se ne čuva). Ako se posle 0x09 config mod
pusti da istekne bez 0xFE, kalibracija krene bez pripreme iz koraka 2 (brojač i baferi nisu obrisani); ponašanje nije
provereno (N).

### 6.5. Šta host radi pre i posle

Pre:

1. Prostorija prazna, bez pokreta u dometu tokom celog skeniranja (D: User manual 4.5, Operation Guide 4.1.1).
2. Po želji upisati p4, p9, p7 preko 0x70 (0x09 menja samo p3, p8, p13).
3. Ako se rezultat želi uporediti, pročitati sva četiri niza (0x73, 0x75, 0x77, 0x79).

Tokom:

4. `0xFF` → `0x09` → `0xFE`; pratiti tip 3; ne slati ništa (svaki bajt budi modul i ulazi u config mod, 3.11).
5. Timeout: `p13 × 1,1 s` plus 5 s.

Posle:

6. Kraj prepoznati po 100 % pa prekidu izveštaja (restart), zatim minimalnim izveštajima.
7. Sačekati ≥ 3 s, pa `0xFF` → `0x7A` (vratiti tip koji drajver koristi) → po želji pročitati nove pragove → `0xFE`.

## 7. Fabričko stanje

### 7.1. Šta se gde čuva

| Podatak | Mesto | Trajnost | Vraća se na fabričko |
|---|---|---|---|
| 4 niza pragova (0x72/0x74/0x76/0x78) | fleš 0x0800F804 (radna kopija 0x2000149C) | fleš | 0x64, nadogradnja, SWD brisanje, ili eksplicitan upis |
| p1–p13 | fleš 0x0800F844–0x0800F85F | fleš | isto |
| Zaglavlje dužine (0x5C) | fleš 0x0800F800 | fleš | 0xFFFFFFFF = prazno → fabričke vrednosti na boot-u |
| p0 (zaključavanje stanja) | RAM 0x200000D8 | do restarta | restart |
| Tip izveštaja (0x7A) | RAM 0x20000CD4 | do restarta | restart (0 = minimalni) |
| Registri radara (0x01) | ICL1112 | do ponovnog upisa tabele | 0xFE, promena stanja, buđenje |
| Inženjerski parametri (0x12) | RAM 0x200016F0 | do restarta | restart |
| Serijski broj | fleš 0x0800FB80 | fleš | ne vraća se ni sa 0x64 |
| IAP fleg | fleš 0x0800F400 | fleš | briše ga 0x64 |

K 0x0800AD44, 0x0800529C, 0x08005254, 0x08006744. **Isključenje napajanja ne vraća fabričke pragove.**

### 7.2. Fabričke vrednosti

Pragovi (dB), pročitani iz RW slike 0x200000F0 (redosled redova u tabeli nije redosled nizova; K 0x0800AD44):

| Gejt | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 0x72 trigger (red 3, 0x20000120) | 48 | 42 | 36 | 34 | 32 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 | 31 |
| 0x74 stanje 1 (red 0, 0x200000F0) | 43 | 40 | 35 | 35 | 33 | 33 | 30 | 30 | 30 | 30 | 30 | 30 | 30 | 30 | 30 | 30 |
| 0x76 hold (red 1, 0x20000100) | 45 | 42 | 36 | 33 | 32 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 | 28 |
| 0x78 stanje 3 (red 2, 0x20000110) | 42 | 38 | 29 | 28 | 28 | 25 | 25 | 25 | 25 | 25 | 25 | 25 | 25 | 25 | 25 | 25 |

Parametri (K 0x0800AD44):

| p0 | p1 | p2 | p3 | p4 | p5 | p6 | p7 | p8 | p9 | p10 | p11 | p12 | p13 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 0 (RAM) | 4 | 40 | 2 | 2 | 12 | 40 | 6 | 1 | 1 | 0 | 5 | 5 | 120 |

Ostalo: tip izveštaja 0, SN `ICL_LP\0\0` (samo ako je SN stranica prazna).

Vrednosti 0x72 i 0x76 odgovaraju snimku alata V1.3.0.1 u Operation Guide 3.3 (D).

### 7.3. Metode vraćanja

Od najsigurnije:

| # | Metoda | Šta vraća | Rizik |
|---|---|---|---|
| 1 | Nadogradnja zvaničnim `HLK-LD2410S(new_1.1.1).bin` kroz Hi-Link alat (V1.3.0.1) | alat sam šalje 0x60 → 0x65 → 0x61 → 0x64 i upisuje sliku; na prvom boot-u prazan parametarski fleš → sve fabričke vrednosti; SN ostaje | najmanji; traži Windows alat i UART adapter (Z: redosled komandi iz analize, D: postupak u alatu) |
| 2 | Eksplicitni upisi: `0xFF` → `0x70` (p1–p13) → `0x72`, `0x74`, `0x76`, `0x78` → `0xFE` | sve iz fleša osim zaglavlja; p0 i tip izveštaja vraća restart | mali; 5 brisanja fleša; okviri u 7.4 |
| 3 | `0xFF` → `0x64` | briše parametre i IAP fleg, restart; ako aplikacija krene, fabričke vrednosti | **bootloader može ostati u režimu nadogradnje** (7.5) |
| 4 | SWD preko J1: obrisati samo 0x0800F800–0x0800FB7F (7 stranica) | isto kao 3, bez diranja IAP flega i SN-a | treba SWD programator sa podrškom za PY32; pogrešno brisanje uništava aplikaciju ili bootloader |

Kalibracija (0x09) ne vraća fabričko stanje; daje pragove za trenutnu okolinu.

### 7.4. Okviri za metodu 2

Posle svake komande čekati ACK sa statusom 0 i ≥ 110 ms, ali ukupno manje od 3 s između komandi (3.10).

1. Enable configuration (ACK `FD FC FB FA 08 00 FF 01 00 00 03 00 80 00 04 03 02 01`):

   ```
   FD FC FB FA 04 00 FF 00 01 00 04 03 02 01
   ```

2. Parametri p10, p5, p1, p2, p3, p4, p6, p7, p8, p9, p11, p12, p13 (90 B; p10 pre p5, 4.9):

   ```
   FD FC FB FA 50 00 70 00 0A 00 00 00 00 00 05 00 0C 00 00 00 01 00 04 00 00 00 02 00
   28 00 00 00 03 00 02 00 00 00 04 00 02 00 00 00 06 00 28 00 00 00 07 00 06 00 00 00
   08 00 01 00 00 00 09 00 01 00 00 00 0B 00 05 00 00 00 0C 00 05 00 00 00 0D 00 78 00
   00 00 04 03 02 01
   ```

   ACK: `FD FC FB FA 04 00 70 01 00 00 04 03 02 01`

3. Niz 0x72: okvir iz [4.12](#412-0x0072-i-0x0073-trigger-pragovi).
4. Niz 0x74: okvir iz [4.13](#413-0x0074-i-0x0075-pragovi-stanja-1).
5. Niz 0x76: okvir iz [4.14](#414-0x0076-i-0x0077-hold-pragovi).
6. Niz 0x78: okvir iz [4.15](#415-0x0078-i-0x0079-pragovi-stanja-3).
7. Provera: 0x71 (svih 14) i 0x73/0x75/0x77/0x79 (ACK-ovi iz 4.10 i 4.12–4.15; p0 vraća trenutno stanje).
8. End configuration: `FD FC FB FA 02 00 FE 00 04 03 02 01`.
9. Ako je modul bio u zaključanom stanju (p0) ili u tipu izveštaja ≠ 0, isključiti napajanje ili poslati
   `0xFF` → `0x70` sa p0 = 0 i `0x7A` sa željenim tipom → `0xFE`.

### 7.5. Rizici

- **0x64 i bootloader (N).** 0x64 briše IAP fleg 0x0800F400 koji aplikacija samo čita. Bootloader nije u .bin fajlu,
  pa se ne zna da li posle obrisanog flega pokreće aplikaciju ili čeka novu sliku. Ako čeka, modul ne šalje izveštaje
  dok se firmware ne učita Hi-Link alatom. Provera: posle `0xFF` → `0x64` sačekati 5 s i gledati da li stižu minimalni
  izveštaji `6E … 62` (ili `F4 F3 F2 F1` ako je tip bio promenjen, što posle restarta ne bi trebalo); zatim `0xFF` →
  `0x73`. Ne raditi na jedinom primerku bez Hi-Link alata pri ruci.
- **Habanje fleša.** Metoda 2 briše parametarski fleš 5 puta. Ne raditi je automatski pri svakom startu hosta.
- **Delimičan upis.** Ako se config mod prekine (istek, buđenje, nestanak napajanja) usred metode 2, u flešu ostaje
  mešavina; ponoviti ceo postupak. Nestanak napajanja tokom brisanja može ostaviti prazno zaglavlje (fabričke vrednosti
  na boot-u) ili oštećene podatke (N).
- **Okviri duži od 100 B** (0x70 sa 13 parametara je 90 B, nizovi 108 B): slati u jednom komadu, bez drugih bajtova pre
  i posle, uz pauzu (8.1).

## 8. Poznati defekti i preporuke za host

### 8.1. Defekti firmware-a

| # | Defekt | Posledica | Izvor | Zaobilaženje |
|---|---|---|---|---|
| D1 | RX ISR upisuje u bafer od 128 B bez provere granice; indeks upisa je odmah iza bafera | niz > 128 B bez pauze od 10 ms prepisuje indeks i RX stanje; modul ignoriše komande do isključenja napajanja (nema watchdog-a) | K 0x0800A870 (analiza 10) | jedna komanda u letu, pauze ≥ 10 ms, nikad > 108 B bez pauze; oporavak samo isključenjem napajanja |
| D2 | Bajtovi stigli dok dispečer čeka 100 ms posle ACK-a gomilaju se u isti RX bafer | dva brzo poslata duga okvira mogu preći 128 B (D1) | K 0x08004240, Z | posle ACK-a čekati ≥ 110 ms |
| D3 | Buđenje sa UART-a odbacuje okvir i samo uključuje config mod sa ACK-om za 0xFF | prva komanda posle mirovanja se gubi; svaki šum zaustavlja izveštaje na ≥ 3 s | K 0x08007F88, 0x0800D5B0, 0x080065D4 | uvek početi sa 0xFF i čekati ACK; držati RX liniju stabilno visoko |
| D4 | Config mod ističe posle 3 s bez obaveštenja i bez primene podešavanja | host misli da je u config modu, a dobija status 1 ili buđenje; upisani pragovi ne deluju do promene stanja | K 0x0800A7CE | komande na < 3 s; uvek završiti sa 0xFE; posle statusa 1 ponoviti 0xFF |
| D5 | 0x65 zaustavlja tajmer config moda i šalje ACK sa dužinom prethodnog odgovora | config mod ostaje uključen zauvek (radar stoji) dok ne stigne 0xFE; ACK pogrešne dužine | K disasm 0x080066EC | slati 0x65 samo posle 0x60 ili 0xFF i uvek završiti sa 0xFE |
| D6 | 0x02 upisuje rezultate na stek umesto u bafer | pogrešni podaci, za N ≥ 5 kvarenje steka, za N ≥ 11 verovatno HardFault | K disasm 0x08004B78 | ne koristiti 0x02 |
| D7 | 0x71–0x79 sa ≥ 22 reči prepisuje brojač na steku | pogrešan ACK ili kvarenje steka | K disasm 0x0800468C | najviše 16 reči po zahtevu |
| D8 | Svaki upis 0x70–0x78 briše 7 stranica fleša, i kad se ništa ne menja | habanje fleša | K 0x0800529C | pisati samo promene; ne pisati pri svakom boot-u hosta |
| D9 | Nema provere opsega za p2, p5, p10, p11, p12, p13 i pragove | čitanje van nizova (p5 > 16), pogrešni periodi, deljenje nulom (p12 > p2, p13 = 0) | K 0x08003BC4, Z | validacija na hostu (4.11) |
| D10 | Okvir sa `len` = 0 | parser upisuje do 118 sledećih bajtova kao payload, a 119. bajt pada na sopstvenu promenljivu stanja | K disasm 0x08004454 (brojač u16 na 0x200008D8, stanje na 0x200008D6), Z | nikad ne slati `len` = 0 |
| D11 | `printf` greške idu na isti UART: `========= Error State =========`, `PY32_SPI_Read_Regs Error`, `PY32_SPI_Write_Regs Error`, `hspi->ErrorCode = %d`, `Error: unsupport dataType`, `Error: dataLen is too long` i kineska poruka o udaljenosti | host prima ASCII; posle većine ovih poruka firmware stoji u beskonačnoj petlji | K 0x0800DE80 i mesta poziva | parser hosta mora da preskače bajtove van okvira; posle ovakvog teksta isključiti napajanje |
| D12 | 0xFE uvek vraća detekciju u stanje 0 | kratko „nema nikoga" posle svake config sesije | K 0x0800BED8 | izbegavati nepotrebne config sesije; u logici hosta ignorisati pad prisutnosti odmah posle 0xFE |
| D13 | U stanju 2 se između merenja ponavlja isti izveštaj | 7 od 8 izveštaja je kopija (fabrički) | K 0x080067B4, Z | ne računati brzinu kretanja iz uzastopnih izveštaja stanja 2 |
| D14 | Nema watchdog-a, HardFault handler je prazan | svako zaglavljivanje je trajno do isključenja napajanja | K 0x0800AB38 | napajanje modula preko prekidača koji host kontroliše |

### 8.2. Preporuke za host drajver

1. **Start:** posle uključenja čekati ≥ 3 s. Ne slati komande dok se ne vidi prvi izveštaj ili ne prođe 3,5 s.
2. **Ulazak u config:** poslati 0xFF sa vrednošću `01 00`, čekati ACK `FF 01`. Ako stigne ACK za 0xFF umesto za
   drugu komandu, to je buđenje (3.11): ponoviti komandu. Prihvatiti 0xFF ACK i kad host nije ništa poslao (šum).
3. **Sekvenca:** jedna komanda, ACK, pauza ≥ 110 ms, sledeća komanda, ukupno < 3 s između dve komande. Uvek završiti
   sa 0xFE, i posle greške.
4. **Timeout i ponavljanje:** bez ACK-a za 500 ms ponoviti 0xFF pa komandu; posle tri neuspeha zaključiti da je modul
   zaglavljen (D1) i isključiti napajanje ako je moguće.
5. **Parser izveštaja:** sinhronizacija na `F4 F3 F2 F1` ili `6E`, provera `len` (3, 70 ili 89) i repa; preskakanje
   ASCII teksta i ACK okvira; prihvatanje stanja 0x10–0x13 u standardnom okviru.
6. **Energije:** `dB = 20·log10(v/100 + 0,001)`; okvir sa svim energijama 0 posle promene stanja ignorisati.
7. **Upis podešavanja:** pročitati, uporediti, pisati samo razlike; p10 pre p5; validirati opsege iz 4.11; posle 0xFE
   očekivati pad prisutnosti.
8. **Tip izveštaja:** posle svakog restarta modula (detektovanog po minimalnim okvirima ili tišini od 3 s) ponovo
   postaviti 0x7A ako drajver koristi standardni ili inženjerski izveštaj.
9. **Kalibracija:** postupak iz 6.5; za vreme kalibracije ne slati ništa.
10. **Ne koristiti** 0x01, 0x02, 0x12 i IAP komande u produkcionom drajveru.

## 9. Razlike između dokumentacije i firmware-a

| # | Dokument | Šta piše | Šta radi firmware V1.1.1 | Izvor |
|---|---|---|---|---|
| R1 | Protokol V1.00, 2.2.3 | „Svaka druga komanda radi tek posle 0xFF" | 0x0000 i 0xFE rade i bez config moda | K 0x08004D08, 0x08004EC4 |
| R2 | Protokol V1.00, 2.2.2 | ACK verzije `08 00 00 01` + 3 reči, bez statusa | to je stari oblik (posle 0xFF sa vrednošću 0); posle dokumentovanog 0xFF sa `01 00` ACK je `0E 00` sa statusom, tipom 0x8000, tipom verzije 0 i 1.1.1 (kao User manual 7.3.1, osim patch broja) | K 0x08004D08, 0x08006AA0 |
| R3 | Protokol V1.00, 2.2.1 i 2.2.9 | vrednosti u tekstu `00 00 00 01 00 00`, `00 02`, `00 01`, `00 78` | tekst je bajt-obrnut; ispravni su bajtovi u tabeli okvira (`00 00 01 00 00 00`, `02 00 01 00 78 00`) | K |
| R4 | Protokol V1.00, 2.2.9 | ACK 0x09 je „progress ×100" | ACK je običan status; napredak stiže u izveštajima tipa 3, i to kao procenat 0–100, a ne ×100; kalibracija počinje tek na 0xFE | K 0x08004D78, 0x08006D20; D (Operation Guide 4.1.2) |
| R5 | Protokol V1.00, 2.1 | „Reserved Bits" 2 B u standardnom izveštaju | gejt detekcije × 70 cm | K 0x080070E4 |
| R6 | Protokol V1.00, 2.1 | tri tipa izveštaja | postoji i tip 2 (inženjerski, 89 B) | K 0x08006D20 |
| R7 | Protokol V1.00, 2.2.10 i 2.2.11 | lista pragova `[50, 46, 34, 32, …]` | bajtovi istog primera se ne slažu sa listom (gejt 2 je 0x2E = 46, gejt 10 je 0x20 = 32, gejtovi 11–15 su 0x1E = 30); oba se razlikuju od fabričkih vrednosti | D (konverzija beleži razliku), K (fabričke 7.2) |
| R8 | Protokol V1.00, 2.2.12 | hold primer 15 i 9 dB | hold je apsolutan prag 28–45 dB fabrički; 15/9 odgovara starom relativnom tumačenju | K 0x0800AD44 |
| R9 | Protokol V1.00, 2.2.7, tabela 2-2 | p6 10–120 s, p5 1–16, p10 0–16, frekvencije 0,5–8 Hz | firmware ne proverava opseg (osim odnosa p5/p10) | K 0x08003BC4 |
| R10 | Protokol V1.00, 2.2.7 | primer piše p5 pa p10 | redosled je bitan; p10 treba pisati prvi (4.9) | K |
| R11 | Protokol V1.00, 2.2.7 | primer „status reporting frequency 0,5 Hz" | fabrički p2 je 40 (4 Hz); D: Operation Guide 2.3.1 prikazuje 4,0 Hz | K 0x0800AD44 |
| R12 | Protokol V1.00 | nema 0x74/0x75, 0x78/0x79, 0x01, 0x02, 0x12, 0x60–0x65, p0, p1, p3, p4, p7, p8, p9, p13 | postoje | K (tabela 0x20000150) |
| R13 | User manual V1.3, tabela 5-2 | parametarska reč 0x0B navedena dva puta („Trigger refresh rate" 0,5–8 Hz i „Response speed" 5/10), 0x0C kao „Maintain refresh rate" | 0x0B je jedan parametar: brzina merenja u stanju 0 u 0,1 Hz (5 i 10 su samo dve vrednosti); 0x0C je p12 | K 0x08003BC4, 0x0800C830 |
| R14 | User manual V1.3, 7.3.8 i 7.3.10 | 0x72: reči 0–7 trigger, 8–15 hold za gejtove 0–7; 0x74: „SNR" za gejtove 8–15 | u V1.1.1 reč je broj gejta 0–15, a 0x72/0x74/0x76/0x78 su četiri niza po stanju (stari opis važi za firmware V1.0.1/V1.1.0, D: Operation Guide 3.1) | K 0x08003BC4 |
| R15 | User manual V1.3, 7.2 | izveštaj sa 34 B „Reserved" | V1.1.1 ima minimalni i standardni izveštaj (protokol V1.00) | K |
| R16 | User manual V1.3, 7.3.3 i 7.3.6 | 0xFE: zahtev i ACK zamenjeni; komandna reč „0x7000", „0x7100" | ispravno je 0x00FE / 0x0070 / 0x0071 (bajtovi `FE 00`, `70 00`, `71 00`) | K |
| R17 | User manual V1.3, 4.2 | podrazumevani SN 12345678 | firmware upisuje `ICL_LP\0\0` kad je SN stranica prazna; 12345678 je verovatno fabrički upisan ili vrednost iz alata (N) | K 0x080051E4 |
| R18 | User manual V1.3, tabela 2-1 i pogl. 1 | domet pokreta 10 m (tabela) i 8 m (tekst) | firmware ima 16 gejtova (11,2 m), fabrički p5 = 12 (8,4 m) | K |
| R19 | Operation Guide 3.5.4 | prag u dB = `10·log10(M)`, M = sirova u32 vrednost | firmware poredi `20·log10(M/100 + 0,001)`; npr. M = 7100: dokument 38,5 dB, firmware 37,0 dB; M = 65536: 48,2 prema 56,3 dB | K 0x0800B4EC |
| R20 | Operation Guide 3.2.4 | „15 gejtova po 0,7 m, ukupno 10,5 m" | 16 gejtova (0–15) | K |
| R21 | Operation Guide 2.3.1 | hold na snimku: `45 42 33 32 28 …` | fabrički hold je `45 42 36 33 32 28 …` (isti dokument u 3.3 prikazuje tačne vrednosti) | K, D |
| R22 | Operation Guide 3.3.4 | „najmanje 10 s, ograničeno algoritmom" | p6 može biti 0–255; 0 skraćuje hold na jedan okvir | K 0x0800E154 |
| R23 | Operation Guide 2.2.2 | posle 0xFF izveštaji prestaju | tačno; dodatno, bilo koji bajt (ne samo 0xFF) uvodi modul u config mod iz spavanja | K 0x080065D4 |
| R24 | Protokol V1.00, 2.2.3 | ACK 0xFF: „buffer size 0x80" | tačno: RX bafer je 128 B, ali bez provere granice (D1) | K |
| R25 | User manual 4.3, Operation Guide | trigger „detektuje pokret", hold „statičku energiju" | sva četiri niza se porede sa istom energijom; razlikuju se stanjem u kome važe i načinom usrednjavanja (5.4) | K |

## 10. Otvorena pitanja i provera na uređaju

| # | Pitanje | Kako proveriti |
|---|---|---|
| O1 | Da li bootloader posle 0x64 pokreće aplikaciju | `0xFF` → `0x64`, čekati 5 s, gledati izveštaje; ili SWD čitanje bootloadera (0x08000000–0x08002BFF) i analiza |
| O2 | Stvarne frekvencije (takt 48 MHz, LSI 32 kHz) i trajanje config moda (3 s) | logički analizator na OT1: razmak izveštaja u stanju 0 (očekivano ≈ 2 s), vreme od ACK-a 0xFF do ponovnih izveštaja bez 0xFE |
| O3 | Ponavljanje izveštaja u stanju 2 i trajanje hold-a | tip 2, osoba stoji pa izađe; brojati identične okvire i meriti vreme do stanja 0 (očekivano ≈ p6 + 5,7 s) |
| O4 | Ponašanje pri `p12 > p2` (deljenje nulom) | upisati p2 = 5, p12 = 10 na test modulu i posmatrati stanje 2 |
| O5 | Gubitak prve komande pri buđenju | poslati 0x73 iz mirovanja; očekuje se ACK za 0xFF |
| O6 | Lock-up hipoteza (D1) | poslati 200 B bez pauze, pa 0xFF; očekuje se bez odgovora do isključenja napajanja |
| O7 | Perzistencija pragova | 0x72 → isključiti napajanje → 0x73 (očekuje se izmenjena vrednost) |
| O8 | Kalibracija | posle 100 % restart i minimalni izveštaj; prazni gejtovi ≈ 41–42 dB u 0x72 |
| O9 | Šta je 0x20001623 u tipu 2 i šta znači fleg 0x0800F400 | praćenje tipa 2 kroz sva stanja; čitanje 0x61 pre i posle nadogradnje |
| O10 | Značenje radarskih registara (tabele 0x0800EDE0, 0x0800EF48, 0x0800F0B0, 0x0800F0D0) i uloga PA12 | mapa registara ICL1112 od Iclegend-a; merenje struje ICL1112 uz PA12 |
| O11 | Da li je reč na 0x1FFF0E00 jedinstvena po čipu | 0x65 na dva modula |
| O12 | Ponašanje kad config mod istekne posle 0x09 bez 0xFE | test modul, tip 2 i 3 izveštaji |
| O13 | Električne osobine TX pina (open-drain sa pull-up-om) | osciloskop na OT1, ivice pri 115200 |
| O14 | Broj ciklusa brisanja fleša PY32F030 | datasheet Puya |
