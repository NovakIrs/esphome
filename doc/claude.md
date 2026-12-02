# Uputstvo za Claude sesije — ld2410s (stanje 2. 12. 2026)

Pročitati prvo ovaj fajl, zatim [ld2410s/README.md](ld2410s/README.md), [ld2410s/plan.md](ld2410s/plan.md) (§0 stanje),
[ld2410s/analysis.md](ld2410s/analysis.md) (§8 rezultati sa hardvera, §9 otvorena pitanja) i
[ld2410s/hardware.md](ld2410s/hardware.md). Stariji tracking fajlovi ([ld2410s/tracking/](ld2410s/tracking/)) opisuju
stanje iz avgusta 2026, pre merge-a, i služe samo kao istorija.

Sadržaj:

- [1. Korisnik i pravila rada](#1-korisnik-i-pravila-rada)
- [2. Grane i worktree-i](#2-grane-i-worktree-i)
- [3. Kako su napravljene grane v4–v7 i dev-2](#3-kako-su-napravljene-grane-v4v7-i-dev-2)
- [4. Šta komponenta sada radi](#4-šta-komponenta-sada-radi)
- [5. Protokol i hardver: utvrđene činjenice](#5-protokol-i-hardver-utvrđene-činjenice)
- [6. Test uređaj i alati](#6-test-uređaj-i-alati)
- [7. Home Assistant](#7-home-assistant)
- [8. Otvoreni poslovi](#8-otvoreni-poslovi)
- [9. Zamke koje su već koštale vremena](#9-zamke-koje-su-već-koštale-vremena)

## 1. Korisnik i pravila rada

- Korisnik: Ivan Novak (GitHub `NovakIrs`), autor ld2410s komponente u ESPHome-u. Komunikacija na srpskom, latinica,
  ekavica; kod, komentari u kodu i commit poruke za PR-ove na engleskom.
- Commit poruke **bez** `Co-Authored-By` (izričit zahtev korisnika). Naslov `[ld2410s] …` za grane za kod,
  `docs(ld2410s): …` (srpski) za doc granu.
- Grana `ld2410s-doc` je samo za dokumentaciju, analize, planove, alate i test konfiguracije **upstream** verzije.
  Grane za kod su čiste grane iz upstream `dev`, bez `doc/`.
- Tajne (HA share korisnik/lozinka, HA token) su samo u `doc/ld2410s/tools/local.env` (u `.gitignore`); nikad u
  praćene fajlove ni u commit. `tools/work/` (kopije HA konfiguracija sa `secrets.yaml`, rezervne kopije, logovi) se
  ne commit-uje.
- Na HA (Samba share, API) se piše samo na izričit zahtev, uz rezervnu kopiju u `tools/work/ha-backup/` i proveru
  posle upisa. Režim dozvola blokira upis u fajlove koje korisnik nije pomenuo i `git push --force`; tada stati i
  pitati.
- Pre izmene ID-jeva entiteta u HA pretražiti **sve** YAML fajlove (`packages/` je bio propušten, vidi §9).
- Flešovati preko **OTA**; posle USB flešovanja radar ne odgovara do isključenja napajanja.
- Na `ld2410s-doc` ponekad paralelno rade i druge Claude sesije (2. 12. 2026: `ld2410s`, `firmware-06`). Pre commit-a
  pogledati `git status`/`git log`, commit-ovati samo svoje izmene (privremeni indeks ili `git add -p`) i javiti se
  ostalima preko `SendMessage`.

## 2. Grane i worktree-i

Glavni checkout: `/home/novaki/Dev/git/github/NovakIRs/esphome` (na `ld2410s-doc`). Remote `origin` =
`NovakIrs/esphome`, `upstream` = `esphome/esphome`. Worktree-i pored njega, svaki sa svojom granom:

| Grana | Lokalno | `origin` | Sadržaj |
| --- | --- | --- | --- |
| `ld2410s-doc` | — | push-ovano | dokumentacija, alati (`doc/`) |
| `ld2410s-v3-fw-check` | `1f77bbaaef` | isto | verzija firmvera se uvek čita, upozorenje < 1.1.1, `firmware_supported_()`; min `max_distance` 1 gejt, `no_delay` 10 s; VV log primljenih frame-ova |
| `ld2410s-v4-factory-reset` | `3aa7802bd7` | isto | dugme za fabrički reset (sva četiri seta pragova) |
| `ld2410s-v5-auto-calibration` | `acab149f57` | isto | automatska kalibracija |
| `ld2410s-v6-standard-mode` | `41f5445c06` | isto | standardni mod, senzor energije za svaki gejt |
| `ld2410s-v7-manual-calibration` | `964b783a7b` | isto | trigger/hold prag po gejtu |
| `ld2410s-v8-limits` | `26ff06e4bd` (iznad v6) | isto | granice energije po gejtu ([ld2410s/min-max.md](ld2410s/min-max.md)) |
| `ld2410s-dev-2` | `dc9a86271d` | isto | v3 + v4 + v6 + v7 + v5 (kalibracija sa ponovnim čitanjem pragova) + v8 |

2. 12. 2026: dB skala firmvera za energiju (v6, v8) i fabrički reset sa sva četiri seta pragova (v4); v4, v6, v8 i
dev-2 force-push-ovani, v5 i v7 isti.

v8-limits (1. 12. 2026) je nova grana iznad v6; zbog tabele gejt senzora u `sensor.py` v6 i dev-2 su ponovo
force-push-ovani, v4, v5 i v7 su ostali isti. Istorija v4–v7 i dev-2 je 1. 12. 2026. napravljena iznova na v3 `1f77bbaaef` i force-push-ovana (uz odobrenje
korisnika): energija po gejtu umesto `energy_values`, maksimum poslednje sekunde. Dok PR-ovi ne postoje, izmena
funkcionalnosti ide u njen commit (ponovo `split.py` + `--force-with-lease`); posle otvaranja PR-ova samo novi commit-i.

Svi su na upstream `dev` `6d7f2ab92c`. PR-ovi prema `esphome/esphome` **nisu otvoreni**. Venv za razvoj:
`../esphome-ld2410s-dev-2/venv` i `../esphome-ld2410s-v3-fw-check/venv` (`pip install -e . -r requirements_test.txt
-r requirements_dev.txt`).

## 3. Kako su napravljene grane v4–v7 i dev-2

- Svaka funkcionalnost u dev-2 je pod svojim define-om: `USE_LD2410S_THRESHOLDS` (čitanje i upis tabela),
  `USE_LD2410S_THRESHOLD_NUMBERS` (v7), `USE_LD2410S_FACTORY_RESET` (v4), `USE_LD2410S_CALIBRATION` (v5),
  `USE_LD2410S_STANDARD_OUTPUT` (v6), `USE_LD2410S_ENERGY_LIMITS` (v8). Zajednički kod (red poslova `pending_`, `start_work_`, preskakanje komandi koje
  stariji firmver nema) je bez define-a.
- Rad se radi **u dev-2**, pa se grane generišu: `doc/ld2410s/tools/branch/regen.sh <v3-commit>` poziva `split.py`
  (unifdef za C++ i C++ test, Python platforme iz v3 ili skraćene, `defines.h`, test stub, `common.yaml`).
  `split.py SRC DST BASE v4,v5,v6,v7` daje bajt-za-bajt dev-2 (provereno). `unifdef` 2.12 je raspakovan u
  `tools/work/unifdef/` (`apt-get download unifdef && dpkg-deb -x …`, bez sudo).
- Istorija dev-2: v3 → v4 → v6 → v7 → v5 → v8, svaki commit je `split.py` za skup funkcionalnosti (v4 / v4,v6 /
  v4,v6,v7 / v4,v6,v7,v5 / sve); commit poruke su u `tools/branch/msg/` (`v5-dev2` za dev-2). Ponovna izgradnja: kopija
  `esphome/` i `tests/` iz dev-2 kao izvor, `git reset --hard <v3>`, pa za svaki korak `split.py` + ruff/clang-format +
  commit; završno stablo mora biti isto kao izvor (`diff -r`). Feature grane: `commit --amend -F msg/vN`; v8 posle novog
  v6 sa `reset --soft <v6>` + commit.
- Testovi: `tools/branch/test-branches.sh` (unit + build za svaku granu); dev-2: `script/cpp_unit_test.py ld2410s`
  (39), `script/test_build_components -e compile -c ld2410s` (4/4), `pytest tests/integration/test_uart_mock_ld2410s.py`
  (3). Veličina bez testova (limit 1000): v3 22, v4 262, v5 303, v6 196, v7 297, dev-2 742.
- Nezavisni pregled koda (agent) je našao 4 greške u kalibraciji; sve ispravljene i pokrivene testovima.

## 4. Šta komponenta sada radi

| YAML | Funkcija |
| --- | --- |
| `button: factory_reset` | upis fabričkih vrednosti u jednoj config sesiji (8,4 m, 0, 40 s, 4/0,5 Hz, Normal; sva četiri seta pragova iz binarnog firmvera 1.1.1: trigger `0x72` 48 42 36 34 32 31…, hold `0x76` 45 42 36 33 32 28…, nedokumentovani `0x74` (stanje „provera") 43 40 35 35 33 33 30… i `0x78` (stanje „odbrojavanje") 42 38 29 28 28 25…) |
| `button: auto_calibration` (+ `trigger_factor` 2, `hold_factor` 1, `scan_time` 120s) | kalibracija `0x0009` |
| `sensor: calibration_progress`, `binary_sensor: calibration_running` | napredak (%) i stanje |
| `switch: standard_output` | standardni/minimalni izlaz (`0x7A`) |
| `sensor: gate_0 … gate_15: energy` | najveća energija gejta u poslednjoj sekundi, ceo dB na skali pragova firmvera (`20·log10(v/100 + 0,001)`, ≤ 0 dB prikazano kao 0; od 2. 12. 2026); `unknown` kad je standardni izlaz isključen |
| `sensor: gate_0 … gate_15: energy_min / energy_max` (v8) | najmirniji vrh i najjači održan nivo 10 validnih vrednosti gejta (sirova 0 se preskače), od uključenja standardnog izlaza ([min-max.md](ld2410s/min-max.md)) |
| `number: gate_0 … gate_15: trigger_threshold / hold_threshold` | pragovi 10–100 dB, upis cele tabele |

Fabrički reset, kalibracija i pragovi rade samo na firmveru ≥ 1.1.1 (`firmware_supported_()`).

## 5. Protokol i hardver: utvrđene činjenice

- Modul: LD2410S, firmver **1.1.1** (najnoviji; noviji ne postoji — pretraga 29. 11. 2026). Dokumentacija proizvođača
  u [ld2410s/firmware/doc/md/](ld2410s/firmware/doc/md/), originali u [ld2410s/firmware/doc/raw/](ld2410s/firmware/doc/raw/).
- Analiza firmvera 1.1.1 (statička, Ghidra/capstone): [ld2410s/firmware/](ld2410s/firmware/CLAUDE.md); originalni
  `.bin`, dokumenti (`doc/raw`, `doc/md`) i alati proizvođača (`hlk-tools/`) su u istom folderu.
- Firmver 1.1.1 ima **četiri** tabele pragova, po jednu za svako stanje detekcije: trigger `0x72`/`0x73` (prazno),
  nedokumentovana `0x74`/`0x75` („provera" posle okidanja), hold `0x76`/`0x77` (prisutno), nedokumentovana
  `0x78`/`0x79` („odbrojavanje" posle isteka hold vremena). Čitanja `0x75`/`0x79` su provereno ista kao `0x73`/`0x77`
  (2. 12. 2026, privremeno dugme sa `uart.write` u lokalnoj konfiguraciji). U starijem firmveru su `0x74`/`0x75` bili
  SNR pragovi.
- Jedina komanda za reset modula je `0x64` (IAP): briše fleš stranice `0x0800F400` i parametre pa radi SYSRESETREQ;
  nije bezbedan reset. End config `0xFE` resetuje obradu signala (MTI pozadinu) bez fleša.
- ACK na `0xFF` javlja bafer od 128 B (protokol 3); RX bafer modula nema proveru granica, pa ne slati nizove > ~100 B.
- **Pragovi su na žici dB kao običan broj** (48 = 48 dB), ne `10^(dB/10)`; upis traje posle restarta.
- **Kalibracija:** ACK `09 01`, frame-ovi napretka tip `0x03` i u minimalnom modu, ~svakih 260 ms; komanda poslata
  odmah posle 100 % zaglavi modul do isključenja napajanja → komponenta čeka 5 s.
- Pravi fabrički hold pragovi su iz uputstva V1.04 (45 42 **36 33 32** 28…), ne iz Operation Guide-a. Posle
  fabričkog reseta komponente (2. 12. 2026) sva četiri seta pročitana sa modula su fabričke vrednosti iz binarnog
  firmvera (trigger 48 42 36 34 32 31…, `0x74` 43 40 35 35 33 33 30…, hold 45 42 36 33 32 28…, `0x78` 42 38 29 28 28 25…).
- Merenje 2. 12. 2026 (nova skala, posle OTA dev-2 `dc9a86271d`, bez osobe ispred radara): gejt 0 je i dalje stalno 0,
  gejt 1 se vratio (52–61 dB), gejtovi 2–15 38–63 dB — iznad fabričkih pragova (31–48), prisustvo nije provereno.
- Energija u standardnom frame-u je sirova. Firmver je sa pragom poredi kao `20·log10(v/100 + 0,001)` (analiza firmvera
  §14); komponenta od 2. 12. 2026 koristi istu skalu (ranije `10·log10(v)`; nova ≈ 2 · stara − 40). Vrednosti ispod su
  na staroj skali. Merenje 1. 12. 2026. bez osobe ispred radara: trenutne
  vrednosti 27–35 dB, na više gejtova 0,3–3,6 dB iznad trigger praga, a prisustvo OFF; povremeno jedan skok sa
  ~50,7 dB na **svih** 16 gejtova (nije meta). Na skali firmvera to je 14–30 dB, dakle ispod pragova — to objašnjava
  zašto prisustvo nije palilo. Gejt 0 je tada bio 58–64 dB (nova skala 76–88), izvan `min_distance` 0,7 m.
- Pri 4 Hz i pri 0,5 Hz frekvencije stanja modul šalje ~4 kratka frame-a u sekundi. Jednom je modul duže od 5 s ćutao
  (petlja „No data for 5 s") dok ga upis parametara nije probudio; uzrok nepoznat.

## 6. Test uređaj i alati

- `esp32-829d5c` (esp32dev, ESP-IDF), IP **192.168.11.186** (`esp32-829d5c.local`), USB `/dev/ttyUSB0` (CP210x;
  korisnik `novaki` je u `dialout`). Radar na UART `TX`/`RX` (GPIO1/3) — isti kao USB, pa serijski log nema logger
  izlaz; logovi preko web servera ili API-ja. BMP280 na I2C 0x76 ne radi (NA).
- Alati u [ld2410s/tools/](ld2410s/tools/README.md): `setup.sh` (venv `tools/.venv`, ESPHome dev), `ha-sync.sh`
  (kopija `/config/esphome` u `tools/work/ha-config/`), `web-logs.sh`, `api-logs.sh`, `serial-log.py` (bez reseta),
  `ota-upload.sh`, `usb-upload.sh`, `prepare-config.sh`, `ha-rename-entities.py`, `ha-fix-dashboard.py`, `branch/watch.sh`,
  `branch/states.py` (pregled stanja iz `/events`).
- Build grane za kod: venv worktree-a te grane (`../esphome-ld2410s-<grana>/venv/bin/esphome run <cfg> --device
  192.168.11.186`), sa lokalnom konfiguracijom u `tools/work/ha-config/esphome/` (npr. `ds-esp32-829d5c-dev2-local.yaml`
  sa svim entitetima, ne commit-uje se).
- Web server: `POST` zahtevi traže `-H 'Content-Length: 0'`; prijava iz `secrets.yaml` (`web_server_username/password`).
  Restart: `POST /switch/esp32_829d5c%20Restart/turn_on`; posle restarta init čita parametre i pragove sa modula.
- Komande koje komponenta ne šalje (npr. `0x75`/`0x79`): privremeni `button: platform: template` sa `uart.write`
  (`id: uart_bus`) u lokalnoj konfiguraciji; odgovori se vide u VV logu („< FD:FC:FB:FA…", „Unexpected
  acknowledgement"), komponenta nastavlja normalno. Posle provere dugme ukloniti i ponovo flešovati.

## 7. Home Assistant

- HA na `homeassistant.ka11` (Samba `//homeassistant.ka11/config`, API `http://homeassistant.ka11:8123`, token u
  `local.env`). ESPHome add-on je **2026.11.1** i ne može da build-uje dev-2 (nedostaje core `frame_reader.h`); build
  lokalno (`tools/.venv`, 2026.12.0-dev) i OTA, ili dev add-on.
- `ds-esp32-829d5c.yaml` uključuje `wifi/wifi-diag.yaml`, `mcu/esp32-debug.yaml` i `radar/ld2410s-dev-2.yaml` (`github://NovakIrs/esphome@ld2410s-dev-2`, svi
  entiteti) i ima `esp32: framework: log_level: WARN` (bez WiFi šuma; `mcu/esp32-idf.yaml` je zajednički, ne dirati).
- Uređaj u HA: ime „esp32 829d5c", soba DnevnaSoba. ID-jevi entiteta su 30. 11. 2026. preimenovani u
  `829d5c_esp32_*`, `829d5c_ld2410s_*`, `829d5c_bmp280_*` (`ha-rename-entities.py`). HA pravi ID novih entiteta od
  sobe + korisničkog imena uređaja, pa novi entiteti ponovo dobijaju dug prefiks — pokrenuti skriptu ponovo.
- Reference na stare ID-jeve ispravljene u `automations.yaml` i 6 paketa (`packages/lights_ds/…`, `sensors/
  pressure_average.yaml`, `TV/ds_tlc.yaml`, `telegram/exec_environment.yaml`, `region/climate.yaml`); provera
  konfiguracije i `reload_all` prošli. Rezervne kopije: `tools/work/ha-backup/`.
- Dashboard Overview (`lovelace`) je 30. 11. 2026. prepravljen na nove ID-jeve alatom `ha-fix-dashboard.py`
  (WebSocket `lovelace/config/save`, ne menjati `.storage` dok HA radi): 57 referenci, samo ID u postojećim
  karticama; `minimal_output` → `standard_output` uz obrnute uslove vidljivosti. v2 kartice pragova na prikazu
  „DS ESP32 LD2410S" zamenjene su odeljkom „Gates" iznad logbook-a (`ha-dashboard-gates.py`): kolona po gejtu,
  redovi rastojanje gejta / trigger sa +1 i −1 / hold relativno na trigger sa +1 i −1 / energija (samo kad je
  `standard_output` uključen). Tasteri pokreću `script.ld2410s_threshold_step` (HA `scripts.yaml`, kopija
  `tools/ha-scripts.yaml`); relativni hold su template senzori `sensor.829d5c_ld2410s_gate_N_hold_offset` (HA
  `packages/sensors/ld2410s_829d5c_gates.yaml`, kopija `tools/ha-package-ld2410s-gates.yaml`). Prekidač
  `standard_output` je uvek vidljiv. Od 1. 12. 2026. konfiguracija uređaja uključuje `wifi/wifi-diag.yaml` i `mcu/esp32-debug.yaml`, pa i
  WiFi/`device_info` kartice na prikazu „ESP32 829d5c" rade (`829d5c_esp32_*`). „Standard output" je na prikazu
  „DS ESP32 LD2410S" odmah iza firmvera. Dashboard „Baćevac" i stavke drugih uređaja nisu dirane.
- 66 automatizacija `unavailable` su stare stavke registra („restored"), nisu posledica ovih izmena.

## 8. Otvoreni poslovi

1. Test detekcije sa osobom ispred radara (§5): potvrditi dB skalu firmvera (trenutak uključenja prisustva prema
   energiji i pragu) i zašto su gejtovi 2–15 sada iznad fabričkih pragova bez osobe.
2. PR-ovi: v3 prvi; v4, v5, v7 nose v3 dok ne bude mergeovan („depends on #…"); v6 nezavisan. Za svaki PR
   esphome.io docs PR (grana `next`), PR obrazac, `prek`, `script/clang-tidy` (nije pokretan), hardverski test kao
   komentar. Posle merge-a v3–v7: dev-2 merge `upstream/dev`, ostaje samo ponovno čitanje pragova posle kalibracije.
3. Eventualno log pragova u formatu v2 (zarez) ili text senzori za cele tabele (pitanje
   korisnika ostalo otvoreno).
4. Uzrok povremenog ćutanja modula (§5).
5. BMP280 NA na test uređaju (nije ld2410s).
6. Gejt 0: do 21:38 UTC 1. 12. 2026 energija 58–64 dB (stara skala, sa nulama između), od tada modul šalje samo 0
   (VV log potvrdio); gejt 1 je 1. 12. bio 0, 2. 12. ponovo radi. Fabrički reset i restart (End config `0xFE` resetuje
   MTI pozadinu) ne pomažu. Hipoteza iz analize firmvera: MTI `(int16)(x − bg)` daje tačnu 0 kad je ulaz u zasićenju
   (jak odraz < 0,7 m); provera: pomeriti predmete ispred radara, isključiti napajanje radara.
7. Senzor `energy` zadržava staru vrednost kad u prozoru stignu samo sirove nule (objavljuje se samo kad je maksimum
   ≠ 0); predlog: `unknown` za takav prozor — čeka odluku korisnika.
8. Ispravljeno 1. 12. 2026 (v6, push-ovano): `standard_output` se posle restarta nije vraćao (`ApplySwitch` nema
   `setup()`, a hub nije imao pokazivač na prekidač, pa `restore()` niko nije zvao). Sada `SUB_SWITCH(standard_output)`
   i `restore(false)` pre prve init sekvence u `loop()`; provereno na uređaju (uključen → OTA → ostao uključen).

## 9. Zamke koje su već koštale vremena

- Lokalni `origin/dev` zastareva; za stanje upstream-a uvek `git fetch upstream dev`.
- Web server `/events` (SSE) linije imaju `\r\n`; vrednost stanja čitati iz JSON-a (`branch/states.py`), ne kolonama
  iz `web-logs.sh` izlaza.
- `env.sh` u Python skriptama učitavati sa `set -a`, inače `local.env` promenljive nisu u okruženju.
- `unifdef` ne pojednostavljuje `defined(A) || defined(B)` kad je samo jedan poznat — `split.py` to radi posle.
  Od `#elif defined(X)` pravi `#if   defined(X)` (više razmaka); `split.py` ga vraća u `#ifdef X`.
- U sandbox-u ne rade `git checkout`/`commit` u worktree-ima (`.git/worktrees` samo za čitanje), PlatformIO build
  (`~/.platformio` samo za čitanje) ni OTA/web server na LAN-u; te komande pokretati van sandbox-a. Bez toga
  `test-branches.sh` javlja prazan „build:", a `regen.sh` „index.lock: Read-only file system".
- Binarne fajlove u `firmware/doc/raw/` i `firmware/hlk-tools/` čuva `.gitattributes` (`-text`); repo inače menja CRLF → LF.
- Pri preimenovanju ID-jeva u HA reference su i u `packages/`, `core.config_entries` (pomoćnici) i dashboard-u.
- U kodu komponente: provera „5 s posle kalibracije" računata od `last_progress_at_ = 0` blokirala je rad posle boota i
  posle prelaska brojača preko nule — vremenske provere ne vezivati za neinicijalizovano „poslednje vreme".
