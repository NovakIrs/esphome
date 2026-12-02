# ld2410s — plan unapređenja (v3–v7 i dev-2)

Plan za nastavak rada na komponenti `esphome/components/ld2410s` posle merge-a PR #10452 (osnova) i #8486 (Part 2).
Zasnovan na upstream `esphome/esphome` `dev`, commit `db3a47784` (29. 11. 2026), originalnom v2 (`f12579615`),
dokumentaciji proizvođača ([analysis.md](analysis.md), [firmware/doc/md/](firmware/doc/md/)) i aktuelnim pravilima za doprinos
([§8](#8-pravila-za-doprinos-esphome)).

Sadržaj:

- [0. Stanje (30. 11. 2026)](#0-stanje-30-11-2026)
- [1. Cilj i grane](#1-cilj-i-grane)
- [2. Redosled rada](#2-redosled-rada)
- [3. Zajednički kod](#3-zajednički-kod)
- [4. Grane po funkcionalnosti](#4-grane-po-funkcionalnosti)
- [5. dev-2 i završni PR](#5-dev-2-i-završni-pr)
- [6. Testovi](#6-testovi)
- [7. Dokumentacija za esphome.io](#7-dokumentacija-za-esphomeio)
- [8. Pravila za doprinos ESPHome](#8-pravila-za-doprinos-esphome)
- [9. Odluke koje treba potvrditi](#9-odluke-koje-treba-potvrditi)
- [10. Van obima](#10-van-obima)

## 0. Stanje (30. 11. 2026)

| Grana | Stanje |
| --- | --- |
| `ld2410s-v3-fw-check` | push-ovana; unit 28, integracioni 3, build 4/4; OTA test prošao |
| `ld2410s-v4-factory-reset` | generisana iz dev-2; unit 31, build 4/4; OTA test na dev-2 prošao |
| `ld2410s-v5-auto-calibration` | generisana iz dev-2; unit 29, build 4/4; OTA test na dev-2 prošao (sa 5 s čekanja) |
| `ld2410s-v6-standard-mode` | generisana iz dev-2; unit 29, build 4/4; OTA test na dev-2 prošao |
| `ld2410s-v7-manual-calibration` | generisana iz dev-2; unit 30, build 4/4; OTA test na dev-2 prošao |
| `ld2410s-dev-2` | sve funkcionalnosti; unit 34, integracioni 3, build 4/4 |

**Kako se grane prave:** svaka funkcionalnost u dev-2 je pod svojim define-om (`USE_LD2410S_THRESHOLDS`,
`…_THRESHOLD_NUMBERS`, `…_FACTORY_RESET`, `…_CALIBRATION`, `…_STANDARD_OUTPUT`). Grana v4–v7 se dobija iz dev-2
alatom `unifdef` (C++ i C++ test) uz skriptu koja Python platforme, `defines.h`, test stub i `common.yaml` svodi
na tu funkcionalnost; zajednički kod (red poslova `pending_`, preskakanje komandi za stariji firmver) je zato
bajt-za-bajt isti u svim granama. Skripta je proverena: za sve četiri funkcionalnosti daje tačno dev-2. Istorija
dev-2: v3, pa po jedan commit za v4, v6, v7 i v5 (v5 poslednja jer nosi i ponovno čitanje pragova posle kalibracije).

Veličina bez testova (dodato − obrisano prema upstream `dev`, sa v3): v3 22, v4 262, v5 303, v6 196, v7 297,
dev-2 742 — sve ispod limita od 1000.

## 1. Cilj i grane

bdraco je pri merge-u Part 2 napisao (PR #8486, 12. 10. 2026): „The gate thresholds, calibration, energy values and
the minimal-output switch are left for Part 3." Ovaj plan to deli na pet PR-ova: prvi (v3) uvodi proveru firmvera, a ostala četiri dodaju funkcionalnosti; uz
njih ide jedna integraciona grana.

| Grana | Sadržaj | PR |
| --- | --- | --- |
| `ld2410s-doc` | dokumentacija proizvođača (.md), analiza, ovaj plan, tracking fajlovi | ne, samo fork |
| `ld2410s-v3-fw-check` | verzija firmvera se uvek čita, upozorenje za firmver stariji od 1.1.1, `firmware_supported_()` za v4, v5 i v7; ispravljeni minimumi `max_distance` (1 gejt) i `no_delay` (10 s) | da, prvi |
| `ld2410s-v4-factory-reset` | dugme za fabrički reset (upis podrazumevanih parametara i pragova) | da |
| `ld2410s-v5-auto-calibration` | dugme za automatsku kalibraciju, senzor napretka, binarni senzor „u toku" | da |
| `ld2410s-v6-standard-mode` | prekidač standardnog izlaznog moda, text senzor energije po gejtovima (maksimumi) | da |
| `ld2410s-v7-manual-calibration` | pragovi po gejtovima (trigger i hold, gejtovi 0–15) kao `number` entiteti | da |
| `ld2410s-dev-2` | v3 + v4 + v5 + v6 + v7 + ponovno čitanje pragova posle kalibracije | završni PR |

Sve grane polaze od `upstream/dev`. Svi novi senzori, dugmad, prekidači i brojevi su opcioni: hub bez njih mora da se
kompajlira i radi kao danas (provera: postojeći `common-bare.yaml`).

## 2. Redosled rada

1. **`ld2410s-doc`** (urađeno u ovoj sesiji, čeka push): dokumentacija, analiza, plan.
2. **`ld2410s-dev-2` prvo**, iz `upstream/dev`. Commit-i su složeni tako da se mogu prenositi `cherry-pick`-om:
   1. `[ld2410s] Add pending work requests and command sequences` (zajednički kod, [§3.1](#31-zahtevi-za-rad-i-sekvence))
   0. v3 commit `[ld2410s] Always read the firmware version and fix the parameter ranges` (već urađen na
      grani `ld2410s-v3-fw-check`, [§4.1](#41-v3--provera-firmvera-ld2410s-v3-fw-check))
   2. `[ld2410s] Add gate threshold tables` (zajednički kod za v4 i v7, [§3.2](#32-tabele-pragova))
   3. jedan commit po funkcionalnosti: v4, v5, v6, v7
   4. `[ld2410s] Re-read gate thresholds after auto calibration` (veza v5 + v7)
3. Hardverski test cele dev-2 grane ([§6.4](#64-hardver)).
4. **Izdvajanje v3–v7**: svaka grana iz `upstream/dev`, pa `git cherry-pick` potrebnih commit-a iz dev-2:

   | Grana | Commit-i iz dev-2 |
   | --- | --- |
   | v3 | već postoji (`ld2410s-v3-fw-check`) |
   | v4 | v3, 2.1, 2.2 (samo deo za upis), v4 |
   | v5 | v3, 2.1, v5 |
   | v6 | 2.1, v6 |
   | v7 | v3, 2.1, 2.2, v7 |

   v4, v5 i v7 zavise od v3 (provera firmvera), pa ga nose dok v3 ne bude mergeovan; u opisu PR-a piše
   „depends on #<v3>". v6 ne zavisi od v3.
   Zajednički commit-i su bajt-za-bajt isti u svim granama, pa se posle merge-a prvog PR-a kod ostalih svodi na
   „već postoji" pri merge-u `dev`-a. Ako v4 treba samo deo 2.2, taj commit se u dev-2 deli na dva (upis / čitanje)
   da bi cherry-pick ostao čist.
5. Za svaku granu: build, testovi, provera veličine (`git diff --numstat upstream/dev -- esphome/` bez `tests/`
   mora biti ispod 1000 linija), pa PR (draft dok testovi ne prođu).
6. Posle merge-a v3–v7: `ld2410s-dev-2` se ažurira merge-om `upstream/dev` (bez force-push), ostaje samo commit 2.4,
   i to postaje završni PR ([§5](#5-dev-2-i-završni-pr)).

Commit poruke prate pravila repoa: naslov `[ld2410s] …` na engleskom, bez `Co-Authored-By` (pravilo 13 u
[tracking/esphome-claude.md](tracking/esphome-claude.md)).

## 3. Zajednički kod

Funkcionalnosti koje se preklapaju imaju isti kod u svim granama. Polazi se od postojećeg obrasca u `ld2410s.cpp`
(`parameters_known_` / `parameters_dirty_`, PROGMEM sekvence, `start_sequence_` / `run_sequence_`), bez novog
mehanizma za red komandi.

### 3.1. Zahtevi za rad i sekvence

- `parameters_dirty_` se uopštava u bit-masku zahteva `uint8_t pending_`, jedan bit po vrsti posla:
  `PENDING_PARAMETERS`, `PENDING_THRESHOLDS`, `PENDING_CALIBRATION`, `PENDING_OUTPUT_MODE`. Svaki PR uvodi samo svoj
  bit; enum je `enum class Pending : uint8_t`.
- Svaki posao ima svoju PROGMEM sekvencu, kao postojeća `WRITE_SEQUENCE`:

  | Posao | Sekvenca |
  | --- | --- |
  | parametri (postoji) | `FF 70 FE` |
  | pragovi (v4, v7) | `FF 72 76 FE` |
  | kalibracija (v5) | `FF 09 FE` |
  | izlazni mod (v6) | `FF 7A FE` |
  | fabrički reset (v4) | `FF 70 72 76 FE` |

- `loop()`: kad nema aktivne sekvence, init je gotov i `pending_ != 0`, uzima najniži postavljeni bit
  (`__builtin_ctz`, obrazac iz `dfrobot_sen0609`), briše ga i pokreće sekvencu. Pauza posle poslednjeg ACK-a ostaje
  kao danas (`in_gap`).
- `restart_init_()` briše sve zahteve, kao što danas briše `parameters_dirty_`.
- Odbijen upis (ACK ≠ 0) za `0x70`, `0x72` i `0x76` vodi na isto što danas radi za `0x70`: izlazak iz config moda i
  ponovno čitanje.
- `send_command_()` dobija po jedan `case` za nove komande. `CMD_FRAME_MAX_SIZE` raste na najveći frame (upis 16 pragova:
  4 + 2 + 2 + 16 × 6 + 4 = 108 bajtova).

### 3.2. Tabele pragova

Firmver 1.1.1 ima dve tabele: trigger (`0x72` upis / `0x73` čitanje) i hold (`0x76` / `0x77`), po 16 gejtova
([analysis §6](analysis.md#6-pragovi-po-gejtovima)). Treća (SNR) tabela iz v2 se ne prenosi
([analysis §2](analysis.md#2-dve-verzije-protokola)).

- Skladište: `uint8_t thresholds_[THRESHOLD_TABLE_COUNT][GATE_COUNT]` u dB (na žici 32-bitne; tip zavisi od jedinice
  na žici, [analysis §6](analysis.md#6-pragovi-po-gejtovima)),
  `bool thresholds_known_`. Define `USE_LD2410S_THRESHOLDS`, postavlja ga v4 dugme i v7 brojevi, dodaje se u
  `esphome/core/defines.h` kao i postojeća dva.
- Upis: `put_le16(gate)` + `put_le32(value)` za 16 gejtova; čitanje: 16 ključeva u zahtevu, odgovor 4 B status +
  16 × 4 B. Provera vrednosti pri čitanju kao u `handle_parameters_()`: vrednost veća od bajta → tabela ostaje
  nepoznata, upis zabranjen.
- Opisna tabela PROGMEM `{read_cmd, write_cmd}` po tabeli, da čitanje, upis i objavljivanje idu jednom petljom.

## 4. Grane po funkcionalnosti

### 4.1. v3 — provera firmvera (`ld2410s-v3-fw-check`)

Stanje 29. 11. 2026: implementirano u worktree-u `../esphome-ld2410s-v3-fw-check` (iz upstream `dev` `6d7f2ab92`),
nije commit-ovano. Testovi prolaze: `script/cpp_unit_test.py ld2410s` (28) i
`tests/integration/test_uart_mock_ld2410s.py` (3).

- **Verzija se uvek čita:** `VERSION_READ_CMD` je u `INIT_SEQUENCE` bez obzira na text senzor verzije; vrednosti
  se čuvaju u `uint16_t firmware_[3]`. `USE_LD2410S_VERSION` sada uključuje samo text senzor.
- **Provera:** `firmware_supported_()` je true za firmver 1.1.1 ili noviji (`MIN_FIRMWARE` u PROGMEM). Za stariji
  firmver init se završava normalno, uz upozorenje „Firmware older than 1.1.1, only presence, distance and the common
  parameters are supported". v4 (fabrički reset), v5 (automatska kalibracija) i v7 (ručna kalibracija) koriste
  `firmware_supported_()` i na starijem firmveru odbijaju rad uz upozorenje.
- **Ispravljeni opsezi** ([analysis §7](analysis.md#7-odstupanja-trenutnog-dev-koda-od-dokumentacije)):
  `max_distance` od 0,7 m (1 gejt) umesto 0, `no_delay` od 10 s umesto 1 s.
- **Testovi:** link-lost fixture sada javlja firmver 1.1.0 i test proverava upozorenje; glavni test (firmver 1.2.3)
  proverava da upozorenja nema.
- Drugih grešaka u trenutnom dev kodu nije nađeno.

### 4.2. v4 — fabrički reset (`ld2410s-v4-factory-reset`)

- **YAML:** `button: - platform: ld2410s` sa `factory_reset:`. Šema `button.factory_reset_button_schema(button.ApplyButton)`,
  `apply="factory_reset()"` (obrazac iz `ld2412/button.py`).
- **Ponašanje:** modul nema komandu za reset ([analysis §4](analysis.md#4-fabrički-reset)). `factory_reset()` upisuje
  podrazumevane vrednosti u `parameters_` i `thresholds_` (PROGMEM tabele), postavlja oba zahteva i pokreće
  sekvencu `FF 70 72 76 FE`. Zatim objavljuje nove vrednosti postojećim `number`/`select` entitetima.
- **Podrazumevane vrednosti** iz Operation Guide §2.3.1 ([analysis §4](analysis.md#4-fabrički-reset)): parametri
  0 / 12 gejtova (8,4 m) / 40 s / 4,0 Hz / 0,5 Hz / Normal; pragovi trigger 48, 42, 36, 34, 32, 31… i hold 45, 42,
  33, 32, 28… (isti kao u v2). Parametri iz v2 (16 gejtova, 10 s, 8/8 Hz) nisu fabrički i ne koriste se.
- Radi samo ako `firmware_supported_()` (v3); inače upozorenje i ništa se ne šalje.
- **Blokira:** jedinica pragova na žici (dB ili linearno, [analysis §8](analysis.md#8-rezultati-na-hardveru-2930-11-2026)).
  Do provere na hardveru v4 se ne otvara kao PR.
- **Izlazni mod** se ne dira (nije parametar modula).
- Reset radi i ako modul još nije javio svoje vrednosti, jer upisuje sve.

### 4.3. v5 — automatska kalibracija (`ld2410s-v5-auto-calibration`)

- **YAML:**

  ```yaml
  button:
    - platform: ld2410s
      auto_calibration:
        name: Auto calibration
        trigger_factor: 2     # optional, default 2
        hold_factor: 1        # optional, default 1
        scan_time: 120s       # optional, default 120 s
  sensor:
    - platform: ld2410s
      calibration_progress:
        name: Calibration progress
  binary_sensor:
    - platform: ld2410s
      calibration_running:
        name: Calibration running
  ```

  Opcije su deo šeme dugmeta (odgovor korisnika: opcioni YAML ključevi sa podrazumevanim vrednostima). Validacija:
  faktori `cv.int_range(min=1, max=65535)`, vreme `cv.positive_time_period_seconds` do 65535 s; tačni opsezi nisu
  dokumentovani ([analysis §8](analysis.md#8-rezultati-na-hardveru-2930-11-2026)).
- Dugme radi samo ako `firmware_supported_()` (v3); inače upozorenje i ništa se ne šalje.
- **Ponašanje:** sekvenca `FF 09 FE`, frame komande nosi tri `uint16`. Izlazni mod se ne menja: frame-ovi napretka
  stižu i u minimalnom modu ([analysis §3](analysis.md#3-kalibracija-u-minimalnom-izlaznom-modu)).
- **Prijem:** `handle_data_frame_()` dobija granu za tip `0x03`: napredak (LE `uint16`, 0–100) ide u
  `SensorWithDedup<uint8_t>`; prvi frame postavlja `calibration_running` na true, vrednost 100 na false.
- **Zaštite:**
  - dok kalibracija traje, ostali zahtevi (`pending_`) čekaju da se završi;
  - ako napredak prestane da stiže (scan_time + rezerva, npr. 30 s), kalibracija se proglašava završenom uz
    upozorenje;
  - novi pritisak dugmeta dok traje kalibracija se ignoriše.
- Modul na `0x0009` šalje uobičajeni ACK `09 01 00 00`, a tokom kalibracije ne šalje kratke frame-ove, nego samo
  frame-ove napretka oko svakih 260 ms ([analysis §3](analysis.md#3-kalibracija-u-minimalnom-izlaznom-modu)). Frame
  napretka zato mora da osvežava `last_frame_at_`, da praćenje veze (5 s) ne pokrene ponovni init usred kalibracije.

### 4.4. v6 — standardni izlazni mod (`ld2410s-v6-standard-mode`)

- **YAML:**

  ```yaml
  switch:
    - platform: ld2410s
      standard_output:
        name: Standard output
  text_sensor:
    - platform: ld2410s
      energy_values:
        name: Energy values
  ```

- **Prekidač:** `switch.switch_schema(switch.ApplySwitch, …)` sa `restore_mode` (podrazumevano „uvek isključen",
  kao danas: minimalni mod). Init sekvenca šalje `0x7A` sa vrednošću koju prekidač traži; promena prekidača postavlja
  `PENDING_OUTPUT_MODE`.
- **Energija (odgovor korisnika: kao v2, text senzor sa maksimumima):** standardni frame tip `0x01`, 16 × `uint32`
  posle 2 rezervisana bajta. Pretvaranje u dB `10·log10(v)` (od 2. 12. 2026 `20·log10(v/100 + 0,001)`, skala pragova u firmveru), maksimum po gejtu od uključenja standardnog moda,
  objavljuje se kao tekst „g0,g1,…,g15" samo kad se maksimum promeni. Bafer za tekst je na steku (`snprintf`), bez
  heap-a. U minimalnom modu senzor je „unknown" (zahtev Merikei).
- **Provera dužine:** frame se obrađuje samo ako ima punih 70 bajtova podataka (ispravka buga iz v2, koji je proveravao
  ≥ 7).
- Prisustvo i udaljenost iz standardnog frame-a se objavljuju kao i danas.

### 4.5. v7 — ručna kalibracija (`ld2410s-v7-manual-calibration`)

- **YAML** (obrazac iz `ld2412/number.py`):

  ```yaml
  number:
    - platform: ld2410s
      gate_0:
        trigger_threshold:
          name: Gate 0 trigger threshold
        hold_threshold:
          name: Gate 0 hold threshold
      # gate_1 … gate_15, each optional
  ```

- **Python:** petlja `for x in range(16)` sa `numbers.create(..., partial(hub.set_threshold_number, table, x),
  apply="control_threshold(entity, value)")`, jedinica dB, `entity_category: config`.
- **C++:** `std::array<number::Number *, GATE_COUNT>` po tabeli; `control_threshold()` nalazi tabelu i gejt po
  pokazivaču, upisuje vrednost u `thresholds_`, postavlja `PENDING_THRESHOLDS`. Upis ide celom tabelom (obe tabele u
  jednoj config sesiji), pa gejtovi koji nisu u YAML-u zadržavaju vrednost pročitanu iz modula.
- **Init:** `0x73` i `0x77` se dodaju u `INIT_SEQUENCE` pod `USE_LD2410S_THRESHOLDS`; čitaju se i upisuju samo ako
  `firmware_supported_()` (v3), jer stariji firmver ima druge komande za pragove.
- **Opseg brojeva:** 10–95 dB, korak 1 (alat proizvođača prikazuje „10~95 dB"); proveriti na hardveru.
- **Blokira:** jedinica pragova na žici. Ako je linearna (Guide §3.5.4), brojevi su u dB, a na žicu ide
  `10^(dB/10)` (vrednost više ne staje u bajt, skladište postaje `uint32_t`). Odluka posle čitanja `0x73` sa modula
  ([analysis §8](analysis.md#8-rezultati-na-hardveru-2930-11-2026)).
- Bez „izabranog gejta" iz v2: svaki gejt je poseban entitet, sve vrednosti su vidljive odjednom.

## 5. dev-2 i završni PR

- dev-2 = v4 + v5 + v6 + v7 + commit „Re-read gate thresholds after auto calibration": kad napredak dostigne 100,
  postavlja se zahtev za čitanje pragova (`FF 73 77 FE`) i nove vrednosti se objavljuju v7 brojevima.
- Dok v3–v7 nisu mergeovani, dev-2 služi za integraciju i hardverske testove; ne otvara se kao PR.
- Kad su svi mergeovani: merge `upstream/dev` u dev-2, razlika prema `dev` je samo poslednji commit; otvara se mali
  PR `[ld2410s] Re-read gate thresholds after auto calibration`.
- Ako review nekog od v3–v7 traži izmenu, ista izmena ide i u dev-2 (isti commit, cherry-pick u suprotnom smeru), da
  kod ostane isti.

## 6. Testovi

### 6.1. YAML build testovi

- `tests/components/ld2410s/common.yaml` dobija entitete svake funkcionalnosti (u svakoj grani samo svoje).
- `common-bare.yaml` ostaje bez ld2410s entiteta osim `has_target`, uz `template` entitete novih platformi
  (`button`, `switch`, `sensor`) da se proveri da tuđi entiteti ne uključuju kod ld2410s funkcija.
- Platforme kao danas: esp32-idf, esp8266-ard, rp2040-ard, test-bare esp8266-ard. Nijedan postojeći test fajl se ne
  briše (pravilo 12 u [tracking/esphome-claude.md](tracking/esphome-claude.md)).
- `script/test_build_components -e compile -c ld2410s`.

### 6.2. C++ unit testovi (gtest)

Po obrascu `ld2410s_parameter_write.cpp`, `script/cpp_unit_test.py ld2410s`:

- v3: (urađeno) upozorenje za firmver 1.1.0 u integracionom testu, bez upozorenja za 1.2.3;
- v4: redosled komandi `FF 70 72 76 FE` i sadržaj frame-ova sa podrazumevanim vrednostima;
- v5: frame `09` sa tri vrednosti; frame napretka 0 → 50 → 100 menja senzor i binarni senzor; timeout bez napretka;
- v6: `7A` nosi standardni/minimalni mod po prekidaču; parsiranje 70-bajtnog frame-a, odbacivanje kraćeg;
- v7: init čita `73` i `77`; promena jednog broja upisuje celu tabelu sa ostalim pročitanim vrednostima; vrednost
  veća od bajta zabranjuje upis.

### 6.3. Integracioni testovi (uart_mock)

Proširenje `tests/integration/test_uart_mock_ld2410s.py` i fixture-a: po jedan scenario po funkcionalnosti
(odgovori modula iz primera u protokolu V1.00).

### 6.4. Hardver

Skill `hardware-test`: ESP32 + LD2410S sa firmverom 1.1.1; proveriti otvorena pitanja iz
[analysis §8](analysis.md#8-rezultati-na-hardveru-2930-11-2026). Rezultat se objavljuje kao komentar na PR,
označavaju se samo ploče koje su stvarno testirane.

Na `esp32-829d5c` flešovati preko OTA; posle flešovanja preko USB-a radar ne odgovara dok se ploča ne isključi i
uključi ([hardware.md](hardware.md#istorija-testova)). Modul ima firmver 1.1.1.

### 6.5. Pre svakog PR-a

`prek run --all-files`, `script/clang-tidy --changed --all-headers`, `pytest tests/unit_tests`, build i testovi iz
§6.1–6.3. Ako lokalno nešto ne može da se pokrene, to se navodi u PR-u.

## 7. Dokumentacija za esphome.io

PR označen kao nova funkcionalnost bez linka na esphome.io PR dobija `needs-docs`, koji blokira merge. Za svaki od
v3–v7 poseban docs PR na grani `next` repoa `esphome/esphome.io`, stranica ld2410s plus indeks komponenti.

## 8. Pravila za doprinos ESPHome

Sažetak aktuelnih pravila (developers.esphome.io, `AGENTS.md`, workflow-i u `esphome/esphome`, 29. 11. 2026):

- **Skill-ovi u repou** (`.agents/skills/`, dostupni i kao `.claude/skills/`): za ovaj rad `component-codegen`,
  `config-validation`, `component-tests` (uart_mock integracioni testovi), `embedded-memory`, `hardware-test`,
  `silent-failure-review`, `code-review`, `pr-workflow`. Učitati odgovarajući pre rada.

- **Veličina:** bot stavlja `too-big` ako je (dodato − obrisano) van `tests/` preko 1000 linija; takav PR se ne
  pregleda. Preporuka su mali PR-ovi, jedna platforma po PR-u.
- **Naslov:** `[ld2410s] …`; obrazac PR-a se popunjava ceo, sa primerom `config.yaml` i linkom na docs PR.
- **Zavisni PR-ovi** su dozvoljeni uz međusobne linkove i redosled u opisu; ovde su v3–v7 namerno nezavisni.
- **Bez force-push** posle početka review-a; ažuriranje merge-om `dev`.
- **Kod:** `SUB_*` makroi, `PUBLISH_STATE`, `Apply*` entiteti, `App.get_loop_component_start_time()`, bez `delay()`
  preko 10 ms, bez heap alokacije posle `setup()`, `final` klase, članovi poređani bez paddinga, `enum class : uint8_t`,
  korak sekvence ostaje na čekanju dok ne stigne ispravan odgovor.
- **Python:** walrus, `CONF_` konstante u komponenti, `DOMAIN` u svakom `__init__.py`, bez čitanja tuđe konfiguracije.
- **Testovi:** novi feature bez izmena u `tests/` dobija `needs-tests`.

## 9. Odluke koje treba potvrditi

1. Imena ključeva: `factory_reset`, `auto_calibration` (+ `trigger_factor`, `hold_factor`, `scan_time`),
   `calibration_progress`, `calibration_running`, `standard_output`, `energy_values`,
   `gate_N.trigger_threshold` / `hold_threshold`. v2 je koristio `has_calibration_running`, `minimal_output`
   (uključen = minimalni mod), `threshold_trigger` i sl.
2. Jedinica pragova na žici (dB ili linearno) — provera na hardveru pre v4 i v7.
3. Podrška samo za firmver 1.1.1 (dve tabele pragova); stariji firmver dobija upozorenje u logu i dokumentaciji.
4. Opseg pragova u v7 (predlog 10–95 dB).

## 10. Van obima

- Akcija za upis cele tabele pragova iz automatizacije (obrazac `dfrobot_sen0395`), ako bude potrebe.
- Podrška za firmver 1.0.1/1.1.0 (SNR tabele).
