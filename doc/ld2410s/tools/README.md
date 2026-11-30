# ld2410s — alati za test, logovanje i upload

Skripte za rad sa test uređajem iz [../hardware.md](../hardware.md). Pokreću se iz bilo kog foldera.

| Fajl | Namena |
| --- | --- |
| `env.sh` | zajednička podešavanja; čita `local.env` |
| `local.env.example` | primer za `local.env` (korisnik i lozinka za HA share, adresa uređaja, port) |
| `setup.sh` | pravi `.venv` i instalira ESPHome iz `ESPHOME_SRC` (lokalni checkout ili pip spec) |
| `ha-sync.sh` | kopira ESPHome konfiguracije sa HA share-a u `work/ha-config/` (HA strana se samo čita) |
| `prepare-config.sh` | kopira `configs/` pored HA konfiguracija u `work/ha-config/esphome/` |
| `configs/ds-esp32-829d5c-upstream.yaml` | kopija HA konfiguracije uređaja sa ld2410s iz upstream ESPHome `dev` (podrazumevani `DEVICE_CONFIG`) |
| `configs/radar/ld2410s-upstream.yaml` | radarski paket bez `external_components`: komponenta iz ESPHome-a instaliranog u `.venv`, svi trenutni entiteti |
| `web-logs.sh [sekunde]` | logovi i promene stanja preko web servera uređaja (`/events`) |
| `api-logs.sh [config.yaml]` | logovi preko native API-ja (`esphome logs`) |
| `serial-log.py [--hex]` | čitanje USB serijskog porta bez resetovanja ploče |
| `ota-upload.sh [config.yaml] [--no-compile]` | kompajliranje i flešovanje preko WiFi-ja (OTA); preporučeno |
| `ha-rename-entities.py [--apply]` | preimenuje ID-jeve entiteta test uređaja u HA (`829d5c_esp32_*`, `829d5c_ld2410s_*`, `829d5c_bmp280_*`); bez `--apply` samo prikazuje plan; treba `HA_TOKEN` |
| `ha-fix-dashboard.py [--apply]` | u karticama dashboard-a Overview menja stare ID-jeve entiteta test uređaja u nove (`minimal_output` → `standard_output` uz obrnute uslove stanja); kartice entiteta koji više ne postoje ne dira; pre upisa rezervna kopija u `work/ha-backup/` |
| `ha-dashboard-gates.py [--apply] [--columns N]` | na prikazu „DS ESP32 LD2410S" pravi odeljak „Gates": kolona po gejtu, redovi rastojanje / trigger sa +1 i −1 / hold relativno na trigger sa +1 i −1 / energija (samo uz standardni izlaz); uklanja v2 kartice pragova i karticu `energy_values`; treba [ha-scripts.yaml](ha-scripts.yaml) u HA `scripts.yaml` i [ha-package-ld2410s-gates.yaml](ha-package-ld2410s-gates.yaml) u HA `packages/sensors/ld2410s_829d5c_gates.yaml`; ponovno pokretanje zamenjuje odeljak |
| `usb-upload.sh [config.yaml]` | kompajliranje i flešovanje preko USB-a (`esphome run --device`); radar se posle zaglavi |

## Prvo pokretanje

```bash
cd doc/ld2410s/tools
cp local.env.example local.env && chmod 600 local.env   # upisati HA_USER i HA_PASS
./setup.sh
./ha-sync.sh
./prepare-config.sh
./web-logs.sh 30
./ota-upload.sh        # flešuje ds-esp32-829d5c-upstream.yaml preko WiFi-ja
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
- Ova grana čuva samo konfiguracije za upstream verziju. Grana za kod (v3–v7, dev-2) se testira bez novih fajlova
  ovde: `ESPHOME_SRC` usmeriti na worktree te grane i ponovo pokrenuti `setup.sh`; komponenta se tada uzima iz
  tog checkout-a.
