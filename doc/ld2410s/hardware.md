# ld2410s — test hardver

Stanje od 29. 11. 2026. Lozinke, ključevi i sadržaj `secrets.yaml` nisu ovde; pristup Home Assistant share-u je u
`tools/local.env`, koji se ne commit-uje ([tools/README.md](tools/README.md)).

## Uređaj

| Stavka | Vrednost |
| --- | --- |
| Ime | `esp32-829d5c` (u konfiguraciji „DnevnaSoba 829D5C ESP32 .186 LD2410S BMP280") |
| Ploča | `esp32dev`, ESP-IDF (`mcu/esp32-idf.yaml`) |
| IP | 192.168.11.186, `esp32-829d5c.local` (komentar u konfiguraciji kaže .1.186, ta adresa ne odgovara) |
| USB | `/dev/ttyUSB0`, Silicon Labs CP210x UART Bridge (`10c4:ea60`); korisnik `novaki` je u grupi `dialout` |
| Radar | LD2410S na UART-u `TX` / `RX` (GPIO1 / GPIO3, isti UART kao USB serijski port) |
| Ostalo | BMP280 na I2C (SDA GPIO21, SCL GPIO22, adresa 0x76) |

Pošto radar koristi isti UART kao USB veza, logger ne piše na USB: u normalnom radu na USB-u nema ničega (komande
radaru idu samo pri pokretanju). Logovi se čitaju preko web servera (`tools/web-logs.sh`) ili API-ja
(`tools/api-logs.sh`). Flešovati preko WiFi-ja (`tools/ota-upload.sh`). Flešovanje preko USB-a (`tools/usb-upload.sh`) radi, ali radar
posle njega ne odgovara dok se ploča ne isključi i uključi ([Istorija testova](#istorija-testova)). Starije konfiguracije
(`.esp32-829d5c-NovakIrs-ld2410s.yaml`, `.esp32-829d5c-ld2410s-github-test.yaml`) koriste GPIO17 (TX) i GPIO16 (RX).

## Konfiguracije na Home Assistant-u

Share `smb://homeassistant.ka11/config/esphome/`; korisnik i lozinka su u `tools/local.env`. Na HA se piše samo na
izričit zahtev korisnika.
Kopiju konfiguracija pravi `tools/ha-sync.sh` u `tools/work/ha-config/` (ne commit-uje se).

| Fajl | Sadržaj |
| --- | --- |
| `ds-esp32-829d5c.yaml` | glavna konfiguracija; uključuje jedan od `radar/ld2410s-*.yaml` |
| `radar/ld2410s-pr10452.yaml` | `external_components: github://pr#10452`, distance + presence |
| `radar/ld2410s-pr8486.yaml` | originalni v2 sa svim entitetima (pragovi kao text senzori, kalibracija, energija, switch) |
| `radar/ld2410s-NovakIrs-ld2410s*.yaml` | varijante sa granama forka (`ld2410s`, `ld2410s_v1`, `ld2410s_dev`) |
| `radar/ld2410s-dev-2.yaml` | `github://NovakIrs/esphome@ld2410s-dev-2` sa svim entitetima v3–v7 (16 gejtova × trigger/hold, fabrički reset, kalibracija, standardni mod, energija); od 30. 11. 2026. |
| `common/logger-ld2410s.yaml` | logger `VERY_VERBOSE` za `ld2410s` |

29. 11. 2026. na zahtev korisnika: na HA je dodat `radar/ld2410s-dev-2.yaml`, a u `ds-esp32-829d5c.yaml` je
radarski paket prebačen sa `radar/ld2410s-NovakIrs-ld2410s_dev.yaml` na `radar/ld2410s-dev-2.yaml` (izmenjena samo ta
linija; rezervna kopija u `tools/work/ha-backup/`). Pre toga je uređaj radio sa firmverom sa grane `ld2410s_dev`:
radar je ispravno slao kratke frame-ove `6E 00 00 00 62` na oko 2 s, BMP280 je javljao NA. Istorija flešovanja je u
[Istorija testova](#istorija-testova).

Lokalna test konfiguracija u [tools/configs/](tools/configs/) koristi ld2410s iz upstream ESPHome `dev` (bez
`external_components`): `ds-esp32-829d5c-upstream.yaml` je ista HA konfiguracija sa radarskim paketom
`radar/ld2410s-upstream.yaml`. `tools/prepare-config.sh` je stavlja pored HA konfiguracija u `tools/work/`; HA se ne
menja. Proverena sa `esphome config` (ESPHome 2026.12.0-dev): ispravna. Grane za kod se testiraju sa `ESPHOME_SRC`
na njihov worktree ([tools/README.md](tools/README.md)).

## Istorija testova

### 29. 11. 2026. — `ld2410s-dev-2` (= upstream `dev` `3cbed68ab`) na `esp32-829d5c`

Build: ESPHome 2026.12.0-dev iz `tools/.venv`, ESP-IDF 6.1.1; RAM 27,2 %, flash 53,5 %.

1. **USB flešovanje** (`esphome run --device /dev/ttyUSB0`): uspešno, hash proveren. Posle restarta radar ne
   odgovara: `No acknowledgement for command 00FF, resending`, pa `starting over in 15 s`, u krug; na RX ne stiže
   nijedan bajt (nema ni odbačenih frame-ova). TX radi (komande se vide na USB-u). Logger je na `UART0`, radar na
   `UART1` preusmerenom na GPIO1/GPIO3, pa raspodela nije uzrok.
2. **Isključenje i uključenje ploče**: radar radi odmah:

   ```text
   [D][ld2410s:400]: Firmware 1.1.1
   [D][ld2410s:382]: Parameters: gates 0 to 16, no delay 10 s, frequencies 80/80 dHz, response speed 5
   [D][ld2410s:345]: Setup done
   [W][component:326]: ld2410s cleared Warning flag
   ```

   Zaključak: esptool i bootloader pri USB flešovanju šalju podatke preko pinova koje deli radar i zaglave ga;
   restart ESP-a ga ne oporavlja jer se radar napaja sa ploče.
3. **OTA flešovanje** (`esphome upload --device 192.168.11.186`): 981 520 bajtova (674 294 komprimovano), 9,7 s,
   „OTA successful". Posle restarta radar radi bez isključivanja napajanja: firmver 1.1.1, parametri pročitani, bez
   upozorenja o izostanku potvrde.

Parametri na modulu (16 gejtova, 10 s, 8,0/8,0 Hz, Normal) su vrednosti iz `factory_reset()` originalnog v2, a ne
fabričke vrednosti iz dokumentacije (12 gejtova, 40 s, 4,0/0,5 Hz; [analysis §4](analysis.md#4-fabrički-reset)):
na ovom modulu je ranije pokrenut v2 fabrički reset.

### 29.–30. 11. 2026. — `ld2410s-v3-fw-check` i `ld2410s-dev-2` (v3–v7) preko OTA

Build: ESPHome 2026.12.0-dev iz venv-a worktree-a grane, ESP-IDF 6.1.1, lokalna konfiguracija sa svim entitetima
u `tools/work/` (ne commit-uje se). Svi upload-i preko OTA.

- **v3:** firmver 1.1.1 pročitan bez text senzora verzije, upozorenja nema.
- **Pragovi (v7):** čitanje i upis rade; jedinica na žici je dB ([analysis §8](analysis.md#8-rezultati-na-hardveru-2930-11-2026)).
- **Standardni mod (v6):** prelazak u oba smera radi; energija po gejtovima se objavljuje.
- **Kalibracija (v5):** prvi pokušaj je zaglavio modul (komanda odmah posle 100 %); posle isključenja napajanja
  modul se sam vratio na fabričke vrednosti. Sa 5 s čekanja posle 100 % kalibracija i ponovno čitanje pragova
  rade.
- **Fabrički reset (v4):** upisuje parametre i obe tabele bez odbijanja; modul je posle testa na fabričkim
  vrednostima.
- **HA konfiguracija (30. 11. 2026, na zahtev korisnika):** `radar/ld2410s-dev-2.yaml` na HA sada uključuje sve
  entitete v3–v7; proverena sa `esphome config` (2026.12.0-dev, komponenta preuzeta sa GitHub grane). HA build
  traži ESPHome iz `dev` (izdanje 2026.11.x nema potreban core kod). Rezervna kopija prethodne verzije je u
  `tools/work/ha-backup/`.
- Modul je posle poslednjeg testa kalibrisan u sobi (trigger 93–98, hold 90–94).

### 30. 11. 2026. — log bez WiFi šuma, prekidi veze, log primljenih frame-ova

- **WiFi šum:** `mcu/esp32-idf.yaml` (deljen sa drugim uređajima) postavlja ESP-IDF `log_level: VERBOSE`. Na zahtev
  korisnika `ds-esp32-829d5c.yaml` na HA sada za ovaj uređaj postavlja `esp32: framework: log_level: WARN`; posle
  OTA u logu nema `wifi`/`phy_comm`/`httpd` linija.
- **Prekidi veze:** posle OTA flešovanja HA konfiguracije komponenta je na ~7 s javljala „No data for 5 s (0 frames
  dropped), starting over"; modul nije slao nijedan frame. Parametri na modulu su tada bili gejtovi 0–7, 40 s,
  0,5/0,5 Hz, Fast (neko ih je promenio). Upis frekvencije stanja 4 Hz je zaustavio petlju. Merenje sa logom
  primljenih frame-ova: i pri 4 Hz i pri 0,5 Hz modul šalje ~4 kratka frame-a u sekundi, pa frekvencija nije
  uzrok. Uzrok ćutanja modula nije utvrđen (pre toga je rađena kalibracija); ispravka praćenja veze nije uvedena.
- **Log primljenih frame-ova:** nov commit na v3 (`1f77bbaaef`) loguje svaki primljeni frame na nivou VV (`< …`).
