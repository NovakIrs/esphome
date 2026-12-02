# ld2410s — šta unaprediti u ESPHome komponenti posle analize firmvera 1.1.1

Stanje: 2. 12. 2026. Kod je čitan na grani `ld2410s-dev-2`, commit `dc9a86271d` (v3 + v4 + v6 + v7 + v5 + v8).
Nalazi o modulu su iz [firmware/LD2410S-protocol-v1.1.1.md](firmware/LD2410S-protocol-v1.1.1.md) (oznake D1–D14 su
defekti firmvera iz §8.1, R1–R25 razlike dokumentacije i firmvera iz §9, O1–O14 otvorena pitanja iz §10) i iz provera
na uređaju `esp32-829d5c` ([firmware/CLAUDE.md](firmware/CLAUDE.md), „Verified on hardware").

Oznake pouzdanosti:

- **uređaj** — provereno na modulu;
- **firmver** — statička analiza binarnog firmvera, nije provereno na modulu;
- **kod** — pročitano u kodu komponente (putanje su relativne na `esphome/components/ld2410s/` u dev-2).

Sadržaj:

- [0. Parametri modula p0–p13](#0-parametri-modula-p0p13)
- [1. Već urađeno](#1-već-urađeno)
- [2. Greške u komponenti](#2-greške-u-komponenti)
- [3. Otpornost na defekte modula](#3-otpornost-na-defekte-modula)
- [4. Skrivene funkcije modula koje vredi izložiti](#4-skrivene-funkcije-modula-koje-vredi-izložiti)
- [5. Šta ne koristiti](#5-šta-ne-koristiti)
- [6. Dokumentacija za korisnike (esphome.io)](#6-dokumentacija-za-korisnike-esphomeio)
- [7. Predlog redosleda](#7-predlog-redosleda)
- [8. Provere na uređaju pre implementacije](#8-provere-na-uređaju-pre-implementacije)

## 0. Parametri modula p0–p13

`pN` je parametar sa ključem `N` u komandama `0x70` (upis) i `0x71` (čitanje); svaki zapis je ključ (u16) i vrednost
(u32). Proizvođač dokumentuje samo šest (kolona „Dok."); ostali postoje u firmveru i čuvaju se u flešu. `p3`, `p8` i
`p13` se upisuju i kao vrednosti komande za kalibraciju `0x09`. Opsezi i provere u firmveru:
[firmware/LD2410S-protocol-v1.1.1.md §4.11](firmware/LD2410S-protocol-v1.1.1.md#411-parameters-p0-to-p13).

| Oznaka | Ključ | Značenje | Fabrički | Dok. | U komponenti |
| --- | --- | --- | --- | --- | --- |
| p0 | 0x00 | zaključavanje stanja detekcije (samo za test); čitanje vraća trenutno stanje | 0 | ne | — |
| p1 | 0x01 | proširenje dometa u stanju 0: modul se budi do gejta `p5 + p1` | 4 | ne | — |
| p2 | 0x02 | frekvencija izveštavanja u stanju 2 (prisutno), 0,1 Hz | 40 = 4 Hz | da | `status_reporting_frequency` |
| p3 | 0x03 | dB koje kalibracija dodaje za trigger tabelu (`0x72`) | 2 | ne | `trigger_factor` (kroz `0x09`) |
| p4 | 0x04 | isto, za tabelu stanja „provera" (`0x74`) | 2 | ne | — |
| p5 | 0x05 | najdalji gejt (koriste se gejtovi `< p5`); 12 = 8,4 m | 12 | da | `max_distance` |
| p6 | 0x06 | vreme bez prisustva (hold), s | 40 | da | `no_delay` |
| p7 | 0x07 | trajanje stanja „odbrojavanje", u jedinicama od 4 frame-a | 6 (≈ 5,7 s) | ne | — |
| p8 | 0x08 | dB koje kalibracija dodaje za hold tabelu (`0x76`) | 1 | ne | `hold_factor` (kroz `0x09`) |
| p9 | 0x09 | isto, za tabelu stanja „odbrojavanje" (`0x78`) | 1 | ne | — |
| p10 | 0x0A | najbliži gejt | 0 | da | `min_distance` |
| p11 | 0x0B | frekvencija merenja u stanju 0 (prazno), 0,1 Hz | 5 = 0,5 Hz (Normal; 10 = Fast) | da | `response_speed` |
| p12 | 0x0C | frekvencija merenja u stanju 2; od nje se računa i trajanje hold-a | 5 = 0,5 Hz | da | `distance_reporting_frequency` |
| p13 | 0x0D | trajanje kalibracije, s | 120 | ne | `scan_time` (kroz `0x09`) |

## 1. Već urađeno

| Šta | Grana | Osnov |
| --- | --- | --- |
| Verzija firmvera se uvek čita; pragovi, kalibracija i fabrički reset samo na ≥ 1.1.1 | v3 | stariji firmver ima druge komande pragova (R14) |
| Energija u dB na skali firmvera: `20·log10(v/100 + 0,001)` | v6, v8 | R19, firmver §5.2 |
| Fabrički reset upisuje parametre i **sva četiri** seta pragova u jednoj config sesiji | v4 | firmver §7.3 (metod 2), uređaj (sva četiri seta pročitana posle reseta) |
| Sirova energija 0 ne ulazi u `energy_min`/`energy_max` | v8 | prvi frame posle promene stanja ima sve nule (firmver §5.2) |
| Jedna komanda u letu, pauza 300 ms posle ACK-a, sekvenca uvek počinje sa `0xFF` i završava sa `0xFE`, čitanje najviše 16 ključeva | v3+ | D2, D3, D4, D7; kod: `ld2410s.cpp:141` |
| `standard_output` se vraća posle restarta ESP-a | v6 | kod |

## 2. Greške u komponenti

### K1. Posle kalibracije standardni izlaz se gubi (visok prioritet)

- **Modul:** na kraju kalibracije radi SYSRESETREQ i posle restarta šalje **minimalne** frame-ove; tip izveštaja
  (`0x7A`) se ne čuva u flešu (firmver §4.7, §6.4).
- **Komponenta:** `finish_calibration_()` (`ld2410s.cpp:390`) traži samo `WORK_THRESHOLDS_READ` (`FF 73 77 FE`), bez
  `0x7A` (kod). Restart modula traje oko 3 s, manje od `LINK_TIMEOUT_MS` od 5 s (`ld2410s.cpp:143`), pa ni ponovni
  init ne počinje. Posledica: prekidač `standard_output` je uključen, a energija po gejtu i `energy_min/max` stoje.
  Na uređaju nije provereno.
- **Predlog:** posle kalibracije pokrenuti ceo init (`restart_init_()`: čita parametre i pragove i šalje `0x7A`), ne
  samo čitanje pragova. Kalibracija upisuje i parametre p3, p8, p13 u fleš, pa je i čitanje parametara korisno.
- **Šire (vidi R6):** svaki neočekivani restart modula (kalibracija, `0x64`, pad napona) vraća minimalni izlaz.

### K2. Redosled `p5` i `p10` i provera min < max (visok prioritet)

- **Modul:** svaki upis `p5` (najdalji gejt) ili `p10` (najbliži) proverava se prema **trenutnoj** vrednosti drugog;
  ako `p5 ≤ p10`, firmver ih tiho ispravi (`p5 = p10 + 1` itd.). Zato `p10` treba upisati pre `p5` (firmver §4.9,
  R10).
- **Komponenta:** ključevi idu redom `0x05, 0x0A, …` (`ld2410s.cpp:63`), dakle `p5` pre `p10`; `set_parameter()`
  (`ld2410s.cpp:261`) ne proverava `min_distance < max_distance`, a posle upisa objavljuje svoju vrednost, ne onu koju
  je modul zadržao (kod).
- **Primer:** modul ima 7 m – 9,8 m (`p10` = 10, `p5` = 14), korisnik postavi 1,4 m – 3,5 m (`p10` = 2, `p5` = 5).
  Upis `p5` = 5 ≤ 10 → modul postavi `p5` = 11; zatim `p10` = 2. Rezultat 1,4 m – 7,7 m, a HA prikazuje 3,5 m.
- **Predlog:** u `PARAMETER_KEYS` staviti `0x0A` pre `0x05`; u `set_parameter()` odbiti (ili pomeriti drugi parametar)
  kad bi bilo `min ≥ max`, uz upozorenje u logu; posle upisa parametara pročitati ih ponovo (`0x71`) u istoj
  sesiji, da HA prikazuje stanje modula.

### K3. Frekvencije `p2` i `p12` bez provere odnosa (srednji prioritet)

- **Modul:** u stanju 2 meri na svakih `p2 / p12` perioda (celobrojno deljenje). `p12 > p2` daje deljenje nulom
  (O4, nije provereno), a `p2` koji nije umnožak `p12` skraćuje hold u odnosu na `p6` (firmver §3.9).
- **Komponenta:** `status_reporting_frequency` (`p2`) i `distance_reporting_frequency` (`p12`) su nezavisni brojevi
  0,5–8 Hz (`number.py:64`), bez provere odnosa (kod).
- **Predlog:** u `set_parameter()` dozvoliti samo `p12 ≤ p2` i `p2` deljivo sa `p12` (npr. 4 Hz / 0,5 Hz je u redu,
  4 Hz / 1,5 Hz nije); u dokumentaciji objasniti da `p2` određuje koliko često stiže izveštaj, a `p12` koliko često
  se zaista meri.

### K4. Ponovljeni izveštaji u stanju 2 kvare istoriju za `energy_min`/`energy_max` (srednji prioritet)

- **Modul:** u stanju 2 (prisutno), sa fabričkim `p2` = 4 Hz i `p12` = 0,5 Hz, 7 od 8 izveštaja su kopije
  prethodnog (D13, firmver §3.9); prava merenja stižu svake 2 s.
- **Komponenta:** v8 broji svaki frame kao novu vrednost (`ld2410s.cpp:888`, `add_energy_`), pa je prozor od 10
  frame-ova u stanju 2 tek jedno do dva merenja, i „održan nivo" (`energy_max`) postaje „jedno merenje" (kod).
- **Predlog:** preskočiti frame čije su sve energije iste kao u prethodnom (16 × `uint32` poređenje, bez nove memorije
  osim jednog bafera od 64 B ili heša). Isto važi i za izračun brzine ili trenda ako se nekad doda.
- Na uređaju proveriti O3 (tip 2 pokazuje kopije i hold tajmer).

### K5. Svaka config sesija daje kratko „nema prisustva" (srednji prioritet)

- **Modul:** `0xFE` uvek vraća detekciju u stanje 0 (D12); prisustvo se ponovo potvrđuje tek kroz stanje 1 (do
  ~5,7 s).
- **Komponenta:** config sesiju otvara init, svaka promena broja/prekidača i čitanje pragova posle kalibracije (kod).
  U HA to izgleda kao kratak pad prisustva, pa automatizacija može da ugasi svetlo.
- **Predlog:** ako je cilj bio prisutan pre sesije, posle `0xFE` zadržati `target` još npr. 6 s ili do prvog frame-a
  sa stanjem ≥ 2, i to samo za sesije koje je pokrenula komponenta. Alternativa: samo dokumentovati. Odluka korisnika.

### K6. Upis pragova uvek briše fleš dva puta (nizak prioritet)

- **Modul:** svaki upis `0x70`–`0x78` briše 7 stranica fleša, i kad se ništa ne menja (D8).
- **Komponenta:** promena jednog praga upisuje i trigger i hold tabelu (`THRESHOLDS_WRITE_SEQUENCE`,
  `ld2410s.cpp:115`); tasteri ±1 na dashboard-u mogu da daju desetine upisa (kod).
- **Predlog:** bit „izmenjeno" po tabeli i upis samo izmenjene; upis odložiti ~1 s posle poslednje promene (jedan
  `set_timeout` sa id-om) da se niz klikova spoji u jedan upis.

### K7. Senzor `energy` ostaje na staroj vrednosti kad stižu samo nule (nizak prioritet)

- Već upisano u [../claude.md](../claude.md) §8 tačka 7: prozor u kome je sirova energija gejta stalno 0 ne objavljuje
  ništa. Predlog: objaviti `unknown` (NAN) za takav prozor. Čeka odluku korisnika.

## 3. Otpornost na defekte modula

| # | Defekt | Danas u komponenti | Predlog |
| --- | --- | --- | --- |
| R1 | Zaglavljivanje RX-a (D1) i bez watchdog-a (D14): modul ne odgovara do isključenja napajanja | posle 5 s tišine ponovni init na svakih 15 s (`ld2410s.cpp:142`, `:251`), bez kraja (kod) | opcioni `power_pin` ili `power_switch` (npr. MOSFET na 3,3 V radara): posle N neuspelih init-a isključiti napajanje ~1 s, sačekati 3 s (firmver §3.10) pa init; bez opcije bar jedno `ESP_LOGE` posle N pokušaja |
| R2 | Modul na isti UART šalje ASCII greške (`Error State`, `PY32_SPI_Read_Regs Error` …) i staje (D11) | vide se samo kao odbačeni frame-ovi (`ld2410s.cpp:635`) (kod) | prepoznati početak `=====` / `PY32` / `Error` u nizu bajtova van frame-a i javiti grešku; sa R1 isključiti napajanje |
| R3 | Buđenje iz sna: prvi bajtovi se gube, modul sam šalje ACK za `0xFF` (D3) | sekvenca počinje sa `0xFF`, neočekivani ACK se ignoriše, timeout ponavlja (kod) | u redu; dodati test za slučaj „ACK `FF` umesto `73`" |
| R4 | Config mod ističe posle 3 s bez obaveštenja (D4) | pauza 300 ms, timeout 300 ms, 2 ponavljanja (kod) | u redu; posle dva timeout-a početi sesiju ispočetka (`0xFF`), ne slati sledeću komandu |
| R5 | Najduži niz bez pauze 108 B (D1) | najduži frame komponente je upis pragova, 108 B (kod) | u redu; zabeležiti u komentaru `CMD_FRAME_MAX_SIZE` da je 108 B granica modula |
| R6 | Neočekivan restart modula (kalibracija, `0x64`, pad napona) vraća minimalni izlaz i fabrički `p0` | ne prepoznaje se (kod) | ako je `standard_output_` uključen, a stiže minimalni frame (`6E … 62`) duže od ~2 s posle init-a, pokrenuti ponovo init; to pokriva i K1 |

## 4. Skrivene funkcije modula koje vredi izložiti

| # | Funkcija | Šta korisnik dobija | Predlog za YAML | Pouzdanost | Napor |
| --- | --- | --- | --- | --- | --- |
| F1 | Pragovi stanja 1 („provera", `0x74`/`0x75`) i stanja 3 („odbrojavanje", `0x78`/`0x79`) | podešavanje lažnih buđenja (stanje 1 gleda **svih 16** gejtova) i gubitka mirne osobe (stanje 3 koristi prosek 16 frame-ova) | `gate_N: check_threshold`, `countdown_threshold` kao `number` (kategorija config, podrazumevano isključeni); init čita `0x75`/`0x79` | uređaj (čitanje i fabričke vrednosti) | srednji (proširenje v7, `THRESHOLD_COUNT` 2 → 4) |
| F2 | Faktori kalibracije `p4` (za `0x74`) i `p9` (za `0x78`) | kalibracija daje sva četiri seta; danas se biraju samo `p3`/`p8` kroz `0x09` | `auto_calibration`: `check_factor`, `countdown_factor`; upis `0x70` pre `0x09` u istoj sesiji | firmver | mali |
| F3 | `p7`: trajanje stanja 3 (u jedinicama od 4 frame-a, fabrički 6 ≈ 5,7 s) | kraće/duže čekanje pre „nema nikoga" posle isteka hold vremena | `number: countdown_time` (s) | firmver | mali |
| F4 | `p1`: proširenje dometa u stanju 0 (`maxGate = p5 + p1`, fabrički 4) | manje lažnih buđenja izdaleka (`p1` = 0) | `number: wake_extension` (gejtovi) | firmver | mali |
| F5 | Inženjerski izveštaj, tip 2 (`0x7A` = 2, 89 B) | unutrašnje stanje 0–3 (vidi se „provera" i „odbrojavanje"), preostali hold, brojač stanja 3, oznaka povratka; energije kao u tipu 1 | `select: output_mode` (minimal / standard / engineering) umesto prekidača; `text_sensor: detection_state`, `sensor: hold_remaining` | firmver | srednji; frame ima 99 B, a `RX_BUFFER_SIZE` je 96 B, pa bafer treba povećati |
| F6 | Polje „Reserved" u standardnom frame-u = detektovani gejt × 70 cm (R5) | gejt na kome je meta, bez interpolacije | `sensor: detection_gate` ili `raw_distance` | firmver | mali |
| F7 | Serijski broj (`0x11`, dokumentovan) | identifikacija modula | `text_sensor: serial_number` | firmver | mali |
| F8 | Fabrički reset parametara `p1`, `p3`, `p4`, `p7`, `p8`, `p9`, `p13` | potpun fabrički povratak (danas samo 6 dokumentovanih parametara) | proširiti `DEFAULT_PARAMETERS` ključevima iz firmver §7.4 (90 B frame) | firmver | mali |

`p0` (zaključavanje stanja 0x10–0x13) korisno je samo za testiranje; ne izlagati, ili samo kao debug akcija.

## 5. Šta ne koristiti

- `0x01`, `0x02`, `0x12` (SPI pristup radarskom čipu): `0x02` piše rezultat na stek (D6); nema dokumentovanog smisla
  registara (O10).
- `0x64` kao „softverski reset": briše IAP oznaku i parametre; nije poznato da li bootloader posle toga pokreće
  aplikaciju (O1, firmver §7.5). Fabrički reset raditi upisom (već urađeno u v4).
- `0x65` bez `0xFE` posle: zaustavlja tajmer config moda (D5).
- Ažuriranje firmvera modula iz ESPHome-a (IAP `0x60`–`0x65`) ima smisla tek kad se razjasni O1 i format IAP
  blokova; danas samo kao ideja.

## 6. Dokumentacija za korisnike (esphome.io)

- Energija i pragovi su na istoj skali: `dB = 20·log10(v/100)`; hold je **apsolutni** prag (R8, R25), ne razlika u
  odnosu na trigger. Dashboard „hold offset" je samo prikaz.
- Četiri seta pragova i stanja detekcije (firmver §5.4–5.5): trigger budi, „provera" potvrđuje (do ~5,7 s), hold
  drži, „odbrojavanje" daje još ~5,7 s pre „nema nikoga". Ukupno od poslednjeg pokreta: `no_delay` + ~5,7 s.
- Posle svake promene podešavanja modul kratko javlja „nema prisustva" (K5), osim ako se K5 ne reši u kodu.
- Gejt koji stalno daje energiju 0 (na test uređaju gejt 0, 1. 12. i gejt 1) najverovatnije je u zasićenju zbog
  jakog odraza na < 0,7 m (firmver: MTI `(int16)(x − bg)`); savet za montažu: ništa ispred radara bliže od ~0,7 m.
- Kalibracija restartuje modul; ne slati komande dok traje; posle 100 % modul ćuti ~3 s (komponenta to već poštuje).
- Upisi troše fleš (D8): ne menjati pragove automatizacijom u petlji.

## 7. Predlog redosleda

| Red | Stavke | Gde | Razlog |
| --- | --- | --- | --- |
| 1 | K1 + R6, K2, K3 | v5 (K1), v3 ili v4 (K2, K3), dev-2 | greške koje korisnik vidi ili koje pogrešno podese modul; mali i dobro testabilni |
| 2 | K4, K7 | v8 (K4), v6 (K7) | tačnost novih senzora energije |
| 3 | F1 + F2, F8 | v7 (F1), v5 (F2), v4 (F8) | iskorišćava već provereno čitanje `0x75`/`0x79` |
| 4 | K5, K6 | v7 / zajednički kod | ponašanje u HA i trajanje fleša; K5 traži odluku |
| 5 | F5, F6, F3, F4, F7 | nova grana (npr. v9-engineering) | nove funkcije, više koda i entiteta |
| 6 | R1, R2 | nova grana | traži dodatni hardver (prekidač napajanja) za pun efekat |

Svaka stavka: izmena u dev-2 → `split.py` → testovi (`test-branches.sh`) → OTA na `esp32-829d5c` → provera u VV logu.
Grane još nemaju PR-ove, pa izmena ide u commit grane (force-push uz odobrenje).

## 8. Provere na uređaju pre implementacije

| Za | Provera | Kako |
| --- | --- | --- |
| K1, R6 | da li posle kalibracije stižu minimalni frame-ovi dok je `standard_output` uključen | pokrenuti kalibraciju, pratiti VV log i senzore energije posle 100 % |
| K2 | tiha ispravka `p5`/`p10` | sa 7–9,8 m postaviti 1,4–3,5 m, pa restart ESP-a (init čita `0x71`) |
| K3 | ponašanje za `p12 > p2` (O4) | samo na test modulu: `p2` = 0,5 Hz, `p12` = 1 Hz, osoba ispred radara |
| K4, F5 | kopije izveštaja u stanju 2 i trajanje hold-a (O3) | privremeno dugme sa `uart.write` za `0x7A` = 2 (kao provera `0x75`/`0x79`), VV log |
| K5 | trajanje pada prisustva posle `0xFE` | osoba ispred radara, promena jednog praga, vreme do ponovnog „prisutno" |
| F1 | upis `0x74`/`0x78` menja ponašanje stanja 1 i 3 | tip 2 izveštaj, visok prag `0x74` na jednom gejtu, pokret na tom gejtu |
