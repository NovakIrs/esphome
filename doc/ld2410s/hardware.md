# ld2410s — test hardver

Stanje od 29. 11. 2026. Lozinke, ključevi i sadržaj `secrets.yaml` nisu ovde; pristup Home Assistant share-u je u
`tools/local.env`, koji se ne commit-uje ([tools/README.md](tools/README.md)).

## Uređaj

| Stavka | Vrednost |
| --- | --- |
| Ime | `esp32-829d5c` (u konfiguraciji „DnevnaSoba 829D5C ESP32 .186 LD2410S BMP280") |
| Ploča | `esp32dev`, ESP-IDF (`mcu/esp32-idf.yaml`) |
| IP | 192.168.1.186 (zakomentarisano: `use_address: 192.168.11.186`) |
| USB | `/dev/ttyUSB0`, Silicon Labs CP210x UART Bridge (`10c4:ea60`) |
| Radar | LD2410S na UART-u `TX` / `RX` (GPIO1 / GPIO3, isti UART kao USB serijski port) |
| Ostalo | BMP280 na I2C (SDA GPIO21, SCL GPIO22, adresa 0x76) |

Pošto radar koristi isti UART kao USB veza, serijski log preko USB-a nije pouzdan dok radar radi; logovi se čitaju
preko API-ja (`esphome logs`) ili web servera. Starije konfiguracije
(`.esp32-829d5c-NovakIrs-ld2410s.yaml`, `.esp32-829d5c-ld2410s-github-test.yaml`) koriste GPIO17 (TX) i GPIO16 (RX).

## Konfiguracije na Home Assistant-u

Share `smb://homeassistant.ka11/config/esphome/` (samo čitano); korisnik i lozinka su u `tools/local.env`.
Kopiju konfiguracija pravi `tools/ha-sync.sh` u `tools/work/ha-config/` (ne commit-uje se).

| Fajl | Sadržaj |
| --- | --- |
| `ds-esp32-829d5c.yaml` | glavna konfiguracija; uključuje jedan od `radar/ld2410s-*.yaml` |
| `radar/ld2410s-pr10452.yaml` | `external_components: github://pr#10452`, distance + presence |
| `radar/ld2410s-pr8486.yaml` | originalni v2 sa svim entitetima (pragovi kao text senzori, kalibracija, energija, switch) |
| `radar/ld2410s-NovakIrs-ld2410s*.yaml` | varijante sa granama forka (`ld2410s`, `ld2410s_v1`, `ld2410s_dev`) |
| `common/logger-ld2410s.yaml` | logger `VERY_VERBOSE` za `ld2410s` |

Na HA je 29. 11. 2026. u `ds-esp32-829d5c.yaml` uključen `radar/ld2410s-NovakIrs-ld2410s_dev.yaml` (stara grana
forka `ld2410s_dev`).

Za testiranje grane `ld2410s-dev-2` (i v3–v6) koristi se kopija iz [tools/configs/](tools/configs/):
`ds-esp32-829d5c-dev-2.yaml` je ista HA konfiguracija sa radarskim paketom `radar/ld2410s-dev-2.yaml`
(`github://NovakIrs/esphome@ld2410s-dev-2`). `tools/prepare-config.sh` je stavlja pored HA konfiguracija u
`tools/work/`; HA se ne menja. Proverena sa `esphome config` (ESPHome 2026.12.0-dev): ispravna.
