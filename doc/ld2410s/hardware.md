# ld2410s — test hardver

Stanje od 29. 11. 2026. Tajne (lozinke, ključevi, `secrets.yaml`) namerno nisu ovde.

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

Share `smb://homeassistant.ka11/config/esphome/` (samo čitano):

| Fajl | Sadržaj |
| --- | --- |
| `ds-esp32-829d5c.yaml` | glavna konfiguracija; trenutno uključuje `radar/ld2410s-pr10452.yaml` |
| `radar/ld2410s-pr10452.yaml` | `external_components: github://pr#10452`, distance + presence |
| `radar/ld2410s-pr8486.yaml` | originalni v2 sa svim entitetima (pragovi kao text senzori, kalibracija, energija, switch) |
| `radar/ld2410s-NovakIrs-ld2410s*.yaml` | stare varijante sa granama forka |
| `common/logger-ld2410s.yaml` | logger `VERY_VERBOSE` za `ld2410s` |

Za testiranje grana v3–v6 i dev-2: nova datoteka u `radar/` sa `external_components` na granu forka
(`github://NovakIrs/esphome@ld2410s-dev-2`) i uključivanje u `ds-esp32-829d5c.yaml` umesto `ld2410s-pr10452.yaml`.
