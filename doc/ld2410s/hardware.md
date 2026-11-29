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
(`tools/api-logs.sh`). Flešovanje preko USB-a ide sa `tools/usb-upload.sh`; frame-ovi radara na RX liniji mogu da
ometaju bootloader. Starije konfiguracije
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
| `radar/ld2410s-dev-2.yaml` | `github://NovakIrs/esphome@ld2410s-dev-2`, svi trenutni entiteti (iz `tools/configs/radar/`) |
| `common/logger-ld2410s.yaml` | logger `VERY_VERBOSE` za `ld2410s` |

29. 11. 2026. na zahtev korisnika: na HA je dodat `radar/ld2410s-dev-2.yaml`, a u `ds-esp32-829d5c.yaml` je
radarski paket prebačen sa `radar/ld2410s-NovakIrs-ld2410s_dev.yaml` na `radar/ld2410s-dev-2.yaml` (izmenjena samo ta
linija; rezervna kopija u `tools/work/ha-backup/`). Pre toga je uređaj radio sa firmverom sa grane `ld2410s_dev`:
radar je ispravno slao kratke frame-ove `6E 00 00 00 62` na oko 2 s, BMP280 je javljao NA. Iste večeri pokrenuto je
flešovanje te konfiguracije preko USB-a.

Lokalna kopija iste konfiguracije je u [tools/configs/](tools/configs/):
`ds-esp32-829d5c-dev-2.yaml` je ista HA konfiguracija sa radarskim paketom `radar/ld2410s-dev-2.yaml`
(`github://NovakIrs/esphome@ld2410s-dev-2`). `tools/prepare-config.sh` je stavlja pored HA konfiguracija u
`tools/work/`; HA se ne menja. Proverena sa `esphome config` (ESPHome 2026.12.0-dev): ispravna.
