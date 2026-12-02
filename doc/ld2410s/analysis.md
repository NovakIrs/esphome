# ld2410s — analiza dokumentacije proizvođača

Analiza za plan grana v3–v7 i dev-2 ([plan.md](plan.md)). Izvori su dokumenti proizvođača Hi-Link konvertovani u
[firmware/doc/md/](firmware/doc/md/) (originali u javnom Google Drive folderu
<https://drive.google.com/drive/folders/1wC8KC-DaNavNbpeVouZ1HdiBzZ9YrAcg>, link sa PR #8486). Upoređeno sa
upstream `esphome/esphome` `dev`, commit `db3a47784` (29. 11. 2026), i originalnim v2, commit `f12579615`.

Sadržaj:

- [1. Izvori](#1-izvori)
- [2. Dve verzije protokola](#2-dve-verzije-protokola)
- [3. Kalibracija u minimalnom izlaznom modu](#3-kalibracija-u-minimalnom-izlaznom-modu)
- [4. Fabrički reset](#4-fabrički-reset)
- [5. Standardni izlazni mod i energija po gejtovima](#5-standardni-izlazni-mod-i-energija-po-gejtovima)
- [6. Pragovi po gejtovima](#6-pragovi-po-gejtovima)
- [7. Odstupanja trenutnog dev koda od dokumentacije](#7-odstupanja-trenutnog-dev-koda-od-dokumentacije)
- [8. Rezultati na hardveru (29.–30. 11. 2026)](#8-rezultati-na-hardveru-2930-11-2026)
- [9. Otvorena pitanja](#9-otvorena-pitanja)

## 1. Izvori

| Dokument | Firmver | Fajl |
| --- | --- | --- |
| Serial Communication Protocol V1.00 (2024-08-23) | 1.1.1 | [firmware/doc/md/hlk-ld2410s-serial-communication-protocol-v1.00.md](firmware/doc/md/hlk-ld2410s-serial-communication-protocol-v1.00.md) |
| User manual V1.2 (2023-10-31; na disku nazvan V1.3) | 1.1.0 | [firmware/doc/md/hlk-ld2410s-user-manual-v1.3.md](firmware/doc/md/hlk-ld2410s-user-manual-v1.3.md) |
| Operation Guide 1.0 | 1.1.0 i 1.1.1 | [firmware/doc/md/hlk-ld2410s-operation-guide-v1.0.md](firmware/doc/md/hlk-ld2410s-operation-guide-v1.0.md) |
| Uputstvo za ažuriranje firmvera (V1.1.1) | 1.1.1 | [firmware/doc/md/hlk-ld2410s-firmware-update.md](firmware/doc/md/hlk-ld2410s-firmware-update.md) |
| Konfiguracija i logovi HLK alata 1.3.0.1 | više verzija | [firmware/doc/md/hlk-ld2410s-tool-artifacts.md](firmware/doc/md/hlk-ld2410s-tool-artifacts.md) |
| Korisničko uputstvo V1.04 (2024-08-23, kineski, prevedeno) | 1.1.1 | [firmware/doc/md/hlk-ld2410s-user-manual-v1.04-zh.md](firmware/doc/md/hlk-ld2410s-user-manual-v1.04-zh.md) |
| Referentni kod za parsiranje izveštaja (STM32) | 1.1.1 | [firmware/doc/md/hlk-ld2410s-reference-code.md](firmware/doc/md/hlk-ld2410s-reference-code.md) |
| Serial Communication Protocol V1.00, kineski (razlike u odnosu na engleski) | 1.1.1 | [firmware/doc/md/hlk-ld2410s-serial-communication-protocol-v1.00-zh.md](firmware/doc/md/hlk-ld2410s-serial-communication-protocol-v1.00-zh.md) |
| Operation Guide 1.0, kineski (razlike u odnosu na engleski) | 1.1.0 i 1.1.1 | [firmware/doc/md/hlk-ld2410s-operation-guide-v1.0-zh.md](firmware/doc/md/hlk-ld2410s-operation-guide-v1.0-zh.md) |
| Korisničko uputstvo V1.3 (2023-11-29, kineski, razlike) | 1.1.0 | [firmware/doc/md/hlk-ld2410s-user-manual-v1.3-zh.md](firmware/doc/md/hlk-ld2410s-user-manual-v1.3-zh.md) |
| Uputstvo za ažuriranje firmvera, kineski (preveden) | 1.1.1 | [firmware/doc/md/hlk-ld2410s-firmware-update-zh.md](firmware/doc/md/hlk-ld2410s-firmware-update-zh.md) |
| Napomena uz HLK alat (kineski, preveden) | 1.0.1–1.1.1 | [firmware/doc/md/hlk-ld2410s-tool-notice-zh.md](firmware/doc/md/hlk-ld2410s-tool-notice-zh.md) |

Pretraga 29. 11. 2026. (sajt proizvođača `hlktech.com`, preuzimanje sa `h.hlktech.com`, forum `ask.hlktech.com`,
GitHub, Tasmota): **novijeg firmvera od 1.1.1 i novijeg protokola od V1.00 nema**. Firmver sa sajta je bajt-za-bajt
isti kao naš (sha256 `3030955…de8b05`). Jedini noviji dokument je kinesko korisničko uputstvo V1.04, i uz njega
referentni kod za STM32; dokumenti su u [firmware/doc/raw/](firmware/doc/raw/), arhive u
[firmware/hlk-tools/](firmware/hlk-tools/) (sa `SHA256SUMS-hlktech.com-2026-11-29`).

Dokumenti sa Google Drive-a su već na engleskom; prevedeni su samo kineski nazivi foldera i natpisi na slikama (označeni
`[translated]`).

## 2. Dve verzije protokola

Operation Guide 3.1: firmver 1.1.0 i 1.0.1 rade samo sa starim alatom (V1.2.0.15), firmver 1.1.1 samo sa novim
(V1.3.0.1), jer se komande za pragove razlikuju.

| Stavka | Firmver 1.0.1 / 1.1.0 (User manual V1.2) | Firmver 1.1.1 (Protocol V1.00) |
| --- | --- | --- |
| Pragovi | 4 tabele: trigger i hold za gejtove 0–7, trigger SNR i hold SNR za gejtove 8–15 | 2 tabele: trigger i hold za gejtove 0–15 |
| Komande | `0x72`/`0x73` trigger+hold gejtovi 0–7, `0x74`/`0x75` SNR gejtovi 8–15 | `0x72`/`0x73` trigger 0–15, `0x76`/`0x77` hold 0–15 |
| Energija po gejtovima | nema | standardni izlazni mod, 16 vrednosti |

Guide 3.2.6 i 3.3.1: „trigger threshold" i „trigger SNR threshold" su ista stvar sa različitim opsegom za gejtove
0–7 i 8–15; u novom firmveru spojeni su u jedan trigger prag (isto za hold). Logovi HLK alata to potvrđuju: na
firmveru v1.1.1 alat čita i upisuje samo `TriggerThreshold` i `HoldThreshold`, nikad SNR
([tool-artifacts §2](firmware/doc/md/hlk-ld2410s-tool-artifacts.md#2-threshold-commands-change-with-the-firmware)).

**Posledica:** originalni v2 je čitao i upisivao tri tabele (`0x73`, `0x77`, `0x75`), što je mešavina dva protokola.
Plan podržava samo firmver 1.1.1 (dve tabele). Stariji firmver se može ažurirati alatom proizvođača
([firmware-update](firmware/doc/md/hlk-ld2410s-firmware-update.md)).

## 3. Kalibracija u minimalnom izlaznom modu

**Odgovor: da, modul šalje frame-ove napretka i u minimalnom modu.** Potvrđeno zapisom serijske komunikacije
proizvođača (Guide 4.1.2); na našem hardveru još nije provereno.

- Protocol V1.00 §2.1: modul ima tri formata izveštaja: minimalni, standardni i „automatic threshold progress".
  Treći se koristi „only when automatic thresholds are generated", dakle nezavisno od izabranog izlaznog moda.
- Guide 4.1.2, zvanična procedura preko serijskog porta: uključi config mod, pošalji `0x0009`, isključi config mod.
  Izlazni mod se ne menja. Naredna komanda posle uključenja config moda mora stići u roku od 3 s.
- Screenshot terminala uz Guide 4.1.2 (prepisan u
  [firmware/doc/md/hlk-ld2410s-operation-guide-v1.0.md](firmware/doc/md/hlk-ld2410s-operation-guide-v1.0.md#412-automatically-generate-thresholds-using-serial-port-commands)):
  - modul je pre komande u minimalnom modu (stižu `6E 00 00 00 62`);
  - na `0x0009` modul odgovara uobičajenim ACK-om `FD FC FB FA 04 00 09 01 00 00 04 03 02 01`;
  - posle izlaska iz config moda stižu samo frame-ovi napretka `F4 F3 F2 F1 03 00 03 xx 00 F8 F7 F6 F5`, oko
    svakih 260 ms; kratki frame-ovi prisustva tokom kalibracije ne stižu;
  - napredak raste za 1 na oko 1,3 s, što odgovara procentu pri vremenu skeniranja od 120 s.
- Frame napretka: zaglavlje `F4 F3 F2 F1`, dužina `03 00`, tip `0x03`, napredak 2 bajta (LE), kraj `F8 F7 F6 F5`.
  Protokol piše „progress \*100": vrednost je procenat (0–100); da 100 znači kraj, nije prikazano u zapisu.
- Komanda `0x0009` nosi tri `uint16` vrednosti: trigger factor (primer 2), retention (hold) factor (primer 1) i
  vreme skeniranja (primer `0x78` = 120). Guide 4.1.1: generisanje traje 120 s. Opsezi vrednosti nisu dokumentovani.
- Trenutni dev prima ovaj frame (standardno zaglavlje) i tiho ga ignoriše jer prihvata samo tip `0x01`
  (`ld2410s.cpp:274-280`). v5 dodaje obradu tipa `0x03`.

Field test iz PR #8486 (Merikei, 15. 8. 2025): „the gates aren't auto-updating after calibration until I restart the
node". Uzrok nije utvrđen; dev-2 zato posle kalibracije izričito ponovo čita pragove.

## 4. Fabrički reset

- Protocol V1.00 nema komandu za fabrički reset. Spisak komandi: izlazni mod (`0x7A`), verzija (`0x00`), config mod
  (`0xFF`/`0xFE`), serijski broj (`0x10`/`0x11`), opšti parametri (`0x70`/`0x71`), automatski pragovi (`0x09`),
  trigger pragovi (`0x72`/`0x73`), hold pragovi (`0x76`/`0x77`).
- User manual §4.3: dugme „Reset" u alatu „will send the default parameters to the sensor". Reset je, dakle, upis
  podrazumevanih vrednosti, i v4 radi isto.
- Podrazumevane vrednosti su na screenshot-u „Default parameters" u Operation Guide §2.3.1 (HLK alat 1.3.0.1,
  firmver v1.1.1):

  | Parametar | Podrazumevano (Guide §2.3.1) | Na žici | v2 `factory_reset()` |
  | --- | --- | --- | --- |
  | Najbliža distanca | 0 m | gejt 0 | 0 |
  | Najdalja distanca | 8,4 m | gejt 12 | 16 |
  | Vreme bez prisustva | 40 s | 40 | 10 |
  | Frekvencija stanja | 4,0 Hz | 40 | 80 |
  | Frekvencija distance | 0,5 Hz | 5 | 80 |
  | Brzina odziva | Normal | 5 | 5 |

  | Gejt | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8–15 |
  | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
  | Trigger (dB) | 48 | 42 | 36 | 34 | 32 | 31 | 31 | 31 | 31 |
  | Hold (dB) | 45 | 42 | 33 | 32 | 28 | 28 | 28 | 28 | 28 |

- Korisničko uputstvo V1.04 (screenshot alata 1.3.0.1, firmver 1.1.1) daje iste trigger pragove, ali drugačije
  hold pragove za gejtove 2–4: **45, 42, 36, 33, 32**, 28… (Guide §2.3.1: 45, 42, **33, 32, 28**, 28…). Koja je tabela
  stvarno fabrička, može se utvrditi samo čitanjem `0x77` sa novog modula; do tada v4 koristi Guide §2.3.1 i navodi
  razliku u PR-u.
- Pragovi su isti kao trigger i hold tabele u v2 (`ld2410s.h:89-101` na `f12579615`), a parametri se razlikuju: v2
  nije koristio dokumentovane vrednosti. v4 koristi vrednosti iz Guide §2.3.1. SNR tabela iz v2 se na 1.1.1 ne
  koristi.
- `appConfig.xml` iz alata ([tool-artifacts §4](firmware/doc/md/hlk-ld2410s-tool-artifacts.md#4-appconfigxml)) ima iste
  frekvencije (4,0 / 0,5 Hz), 8,4 m i 40 s, što potvrđuje vrednosti parametara.

## 5. Standardni izlazni mod i energija po gejtovima

- `0x007A` sa vrednošću `00 00 01 00 00 00` uključuje standardni mod, `00 00 00 00 00 00` minimalni. Protocol §2.2.1
  piše „00 00 00 01 00 00", a primer frame-a ispod `00 00 01 00 00 00`; v2 je koristio drugi oblik i radio je.
- Standardni frame: tip `0x01`, stanje (1 B), udaljenost (2 B), 2 rezervisana bajta, zatim 16 × 4 B energije, ukupno
  70 bajtova podataka. Ceo frame ima 80 bajtova i staje u postojeći bafer od 96 bajtova (`RX_BUFFER_SIZE`).
- Referentni kod proizvođača ([reference-code](firmware/doc/md/hlk-ld2410s-reference-code.md)) računa isto:
  `int power_2410s = log10(power) * 10;`.
- Guide §3.5.4 daje primer frame-a sa energijom i računa dB kao `10·log10(v)`: gejt 0 = `BC 1B 00 00` = 7100 →
  38,5 dB. Konverzija iz v2 je, dakle, ona koju koristi i proizvođač.
- **Ispravka (2. 12. 2026, analiza firmvera §14):** firmver poredi sa pragom `20·log10(v/100 + 0,001)`, ne
  `10·log10(v)` (za 7100: 37,0 umesto 38,5 dB). Komponenta (v6, v8, dev-2) od 2. 12. 2026 koristi skalu firmvera, pa su
  energija, `energy_min`/`energy_max` i pragovi uporedivi. Nije provereno na uređaju.
- Merikei (PR #8486, 14. 7. 2025) je tražio maksimum umesto proseka i vrednosti u dB, jer se pragovi podešavaju u dB.

## 6. Pragovi po gejtovima

- Upis (`0x72`, `0x76`): `(2 B ključ + 4 B vrednost) × N`, ključ je broj gejta 0–15. N može biti manje od 16, dakle
  može se upisati samo deo gejtova.
- Čitanje (`0x73`, `0x77`): zahtev nosi listu ključeva, odgovor 4 B status + 16 × 4 B vrednosti.
- **Jedinica na žici nije jasna.** Guide §3.5.4 („Threshold parameter description" [translated]): vrednost u alatu je
  `N` dB, a preko serijskog porta `M`, uz `N = 10·log10(M)` i `M = 10^(N/10)`; primer: 48 dB ≈ 65536, 70 dB ≈
  10000000. Nasuprot tome, primeri u Protocol V1.00 §2.2.10–2.2.13 šalju i primaju male brojeve (50, 46, 34…; hold 15,
  9), a v2 je upisivao dB vrednosti direktno (48, 42, 36…). Ako važi Guide, v2 je upisivao pragove od oko 17 dB.
  Mora se proveriti čitanjem `0x73` sa modula pre v4 i v7 ([§8](#8-rezultati-na-hardveru-2930-11-2026)).
- Korisničko uputstvo V1.04 (tabela parametara alata) opisuje trigger i hold prag kao „apsolutni prag energije za
  gejtove 0–15, 10~95 dB"; primera frame-a nema, pa ni ono ne rešava jedinicu na žici.
- Opseg vrednosti na žici za firmver 1.1.1 nije dokumentovan. Stari firmver: 10–95 dB (gejtovi 0–7) i 5–63 dB (SNR, gejtovi
  8–15). Primeri u protokolu V1.00: trigger 50, 46, 34, 32…, hold 15…9.
- Za `0x76`, `0x72` i `0x70` protokol vraća 2 B status (0 uspeh, 1 neuspeh).

## 7. Odstupanja trenutnog dev koda od dokumentacije

Ispravljeno u v3 (`ld2410s-v3-fw-check`, [plan §4.1](plan.md#41-v3--provera-firmvera-ld2410s-v3-fw-check)).

| Parametar | Dokumentacija (Protocol Table 2-2) | dev `number.py` |
| --- | --- | --- |
| Najdalji gejt (`max_distance`) | 1–16 | 0–16 gejtova (`_DISTANCE_RANGE` min 0) |
| Vreme bez prisustva (`no_delay`) | 10–120 s (Guide 3.3.4: minimum 10 s) | 1–120 s |

## 8. Rezultati na hardveru (29.–30. 11. 2026)

Modul sa firmverom 1.1.1 na `esp32-829d5c`, kod sa grane `ld2410s-dev-2` ([hardware.md](hardware.md#istorija-testova)).

1. **Jedinica pragova na žici je dB kao običan broj.** `0x73`/`0x77` vraćaju male brojeve (48, 42…; posle
   kalibracije 95–100), a ne `10^(dB/10)`. Formula iz Guide §3.5.4 ne važi za žicu.
2. **Upis pragova radi:** gejt 15 trigger 95 → 90 je posle restarta ESP-a pročitan kao 90, pa vraćen na 95.
3. **Kalibracija:** modul potvrđuje `0x0009` (`09 01`), u minimalnom modu šalje frame-ove napretka oko svakih
   260 ms (1 % na 0,3 s pri skeniranju od 30 s), zatim 100 %. **Komanda za config mod poslata u istoj sekundi kada
   stigne 100 % ostaje bez odgovora, i modul se zaglavi dok mu se ne isključi napajanje.** Sa 5 s čekanja posle
   100 % sve komande rade.
4. **Stvarne fabričke vrednosti:** posle zaglavljene kalibracije i isključenja napajanja modul se sam vratio na
   8,4 m / 0 / 40 s / 4,0 Hz / 0,5 Hz / Normal, trigger 48, 42, 36, 34, 32, 31… i **hold 45, 42, 36, 33, 32, 28…**
   (kao uputstvo V1.04, ne kao Guide §2.3.1). Fabrički reset u kodu koristi te vrednosti.
5. **Rezultat kalibracije u ovoj sobi:** trigger 100, 100, 97, 97, 95…, hold 94 na svim gejtovima — iste vrednosti
   koje su bile na modulu pre testova (dakle od ranije kalibracije).
6. **Energija i pragovi nisu na istoj skali.** Energija preračunata kao `10·log10` (kao referentni kod proizvođača)
   je 40–52 posle kalibracije i 64–66 posle fabričkog reseta, a prisustvo je OFF i kad je energija iznad trigger
   praga. Kako modul poredi energiju sa pragom nije utvrđeno; za proveru detekcije treba test sa osobom ispred radara.
   **Objašnjenje (2. 12. 2026, statička analiza firmvera):** modul poredi `20·log10(v/100 + 0,001)`; na toj skali je
   „40–52" zapravo 40–64 dB, a 27–35 dB iz merenja 1. 12. je 14–30 dB, dakle ispod pragova. Komponenta sada koristi
   tu skalu.
7. Standardni mod radi (`7A` sa `00 00 01 00 00 00`), fabrički reset radi (`70`, pa `72` i `76`, bez odbijanja).

## 9. Otvorena pitanja

1. Kako modul poredi energiju sa pragom (tačka 6 gore); test sa osobom ispred radara.
2. Opseg trigger/hold faktora i vremena skeniranja.
3. Opseg pragova na firmveru 1.1.1 (modul je posle kalibracije sam upisao 100, iznad „10~95 dB" iz alata).
4. Da li modul pamti izlazni mod posle gubitka napajanja.
