# ld2410s — alati za test, logovanje i upload

Skripte za rad sa test uređajem iz [../hardware.md](../hardware.md). Pokreću se iz bilo kog foldera.

| Fajl | Namena |
| --- | --- |
| `env.sh` | zajednička podešavanja; čita `local.env` |
| `local.env.example` | primer za `local.env` (korisnik i lozinka za HA share, adresa uređaja, port) |
| `setup.sh` | pravi `.venv` i instalira ESPHome iz `ESPHOME_SRC` (lokalni checkout ili pip spec) |
| `ha-sync.sh` | kopira ESPHome konfiguracije sa HA share-a u `work/ha-config/` (HA strana se samo čita) |
| `prepare-config.sh` | kopira `configs/` pored HA konfiguracija u `work/ha-config/esphome/` |
| `configs/ds-esp32-829d5c-dev-2.yaml` | kopija HA konfiguracije uređaja sa radarom sa grane `ld2410s-dev-2` (podrazumevani `DEVICE_CONFIG`) |
| `configs/radar/ld2410s-dev-2.yaml` | radarski paket: `github://NovakIrs/esphome@ld2410s-dev-2`, svi trenutni entiteti |
| `web-logs.sh [sekunde]` | logovi i promene stanja preko web servera uređaja (`/events`) |
| `api-logs.sh [config.yaml]` | logovi preko native API-ja (`esphome logs`) |
| `serial-log.py [--hex]` | čitanje USB serijskog porta bez resetovanja ploče |
| `ota-upload.sh [config.yaml] [--no-compile]` | kompajliranje i flešovanje preko WiFi-ja (OTA); preporučeno |
| `usb-upload.sh [config.yaml]` | kompajliranje i flešovanje preko USB-a (`esphome run --device`); radar se posle zaglavi |

## Prvo pokretanje

```bash
cd doc/ld2410s/tools
cp local.env.example local.env && chmod 600 local.env   # upisati HA_USER i HA_PASS
./setup.sh
./ha-sync.sh
./prepare-config.sh
./web-logs.sh 30
./ota-upload.sh        # flešuje ds-esp32-829d5c-dev-2.yaml preko WiFi-ja
```

## Šta se ne commit-uje

`.gitignore` u ovom folderu isključuje:

- `local.env` — korisnik i lozinka za HA share;
- `work/` — kopija HA konfiguracija (uključujući `secrets.yaml`) i logovi (`work/logs/`);
- `.venv/` — Python okruženje.

## Napomene

- USB port (`/dev/ttyUSB0`) pripada grupi `dialout`; bez članstva `serial-log.py` i `usb-upload.sh` ne rade:
  `sudo usermod -aG dialout $USER`, pa ponovo se prijaviti.
- Na `esp32-829d5c` radar koristi isti UART kao USB, pa serijski izlaz meša log i komande ka radaru; za logove je
  pouzdaniji `web-logs.sh` ili `api-logs.sh`.
- Za test grane iz forka: `ESPHOME_SRC` usmeriti na worktree te grane i ponovo pokrenuti `setup.sh`, a u konfiguraciji
  koristiti `external_components` sa `github://NovakIrs/esphome@<grana>` ili `type: local`.
