# Granice energije po gejtu (v8-limits)

Grana `ld2410s-v8-limits`, define `USE_LD2410S_ENERGY_LIMITS`. Radi samo uz standardni izlaz (v6), pa je grana
napravljena iznad `ld2410s-v6-standard-mode`.

Sadržaj:

- [1. Cilj](#1-cilj)
- [2. Logika](#2-logika)
- [3. Kako čitati rezultat](#3-kako-čitati-rezultat)
- [4. Odluke koje zahtev nije odredio](#4-odluke-koje-zahtev-nije-odredio)
- [5. YAML i entiteti](#5-yaml-i-entiteti)
- [6. Implementacija](#6-implementacija)
- [7. Dashboard](#7-dashboard)
- [8. Testovi](#8-testovi)

## 1. Cilj

Senzor energije iz v6 prikazuje najveću vrednost gejta u poslednjoj sekundi. To pokazuje trenutni nivo, ali ne i
opseg u kome se energija kreće duže vreme, a jedan kratak skok (merenje 1. 12. 2026: ~50,7 dB na svih 16 gejtova
odjednom) ga sasvim prekrije. Za izbor trigger i hold praga treba okvir: nivo ispod koga energija ne pada ni kad je
prostor miran i nivo koji energija drži kad je meta prisutna. Granice se skupljaju dok je standardni izlaz uključen,
po mogućstvu satima, a pragovi se zatim biraju unutar njih.

## 2. Logika

Za svaki gejt `g` komponenta čuva poslednjih 10 **validnih** vrednosti energije (u dB, iz standardnih frame-ova) i
dve granice:

| Granica | Početna vrednost | Pravilo posle svakog frame-a |
| --- | --- | --- |
| `energy_min[g]` | najveća moguća (255) | `max(poslednjih 10)`; ako je manje od `energy_min[g]`, postaje nova `energy_min[g]` |
| `energy_max[g]` | najmanja moguća (0) | `min(poslednjih 10)`; ako je veće od `energy_max[g]`, postaje nova `energy_max[g]` |

Prvih 9 validnih vrednosti posle uključenja standardnog izlaza samo puni istoriju; granice se računaju od 10.,
kad je istorija puna. Posle toga svaka nova validna vrednost pomera prozor gejta za jedno mesto.

**Sirova energija 0 nije validna** (dodato 1. 12. 2026; do 2. 12. 2026 je izuzetak važio za 0 dB, tj. sirovo 0 ili 1
na staroj skali): ne upisuje se u istoriju tog gejta,
pa ne utiče ni na `energy_min` ni na `energy_max`. Zato svaki gejt ima svoju istoriju: frame u kome je jedan gejt 0
pomera prozore ostalih gejtova, ali ne i njegov. Samo preskakanje nula unutar zajedničkog prozora od 10 frame-ova
ne bi bilo dovoljno: jedan skok okružen nulama (gejt 0 na test uređaju: uglavnom 0, povremeno 59 dB) bio bi tada
jedina vrednost prozora i podigao bi `energy_max` kao da je održan nivo.

Smisao:

- `max(poslednjih 10)` je vrh energije u prozoru od 10 frame-ova. Njegov najmanji iznos tokom merenja,
  `energy_min`, je **najmirniji prozor**: vrh energije kada se ništa nije dešavalo.
- `min(poslednjih 10)` je nivo koji je energija **držala** svih 10 frame-ova. Njegov najveći iznos tokom merenja,
  `energy_max`, je najjači održan nivo, na primer od osobe koja stoji ili sedi u gejtu.
- Kratak skok (jedan ili nekoliko frame-ova) diže `max` prozora, ali ne i `min` prozora, pa ne menja `energy_max`;
  `energy_min` ga ionako ne uzima, jer bira najmanji vrh. Zato su granice otporne na skokove koji pokvare v6
  maksimum.

Primer za jedan gejt (vrednosti u dB, prozor od 10):

| Period | Energija | `max` prozora | `min` prozora | `energy_min` | `energy_max` |
| --- | --- | --- | --- | --- | --- |
| prazna soba | 28–33 | 33 | 28 | 33 | 28 |
| skok jednog frame-a | 28–33, jednom 51 | 51 | 28 | 33 | 28 |
| osoba sedi u gejtu | 44–50 | 50 | 44 | 33 | 44 |
| prazna, mirnija | 27–31 | 31 | 27 | **31** | 44 |

Okvir posle merenja: 31–44 dB.

## 3. Kako čitati rezultat

- **`energy_min` < `energy_max`**: okvir postoji. Trigger prag treba da bude iznad `energy_min` (inače prazan
  prostor okida) i ispod `energy_max` (inače prisutna osoba ne okida); hold prag isto, obično niži od triggera.
- **`energy_min` ≥ `energy_max`**: tokom merenja u gejtu nije bilo održane mete jače od šuma, okvir ne postoji.
  To je očekivano za gejtove u kojima niko nije boravio; za njih granice govore samo o šumu.
- `energy_min` je najmirniji trenutak, ne najgori šum. Ako prazan prostor ima povremene jače smetnje, prag tačno na
  `energy_min` + 1 dB može da okida; zato se prag bira sa rezervom. Koliko modul traži da energija bude iznad
  praga pre nego što javi prisustvo (jedan frame, više frame-ova, usrednjavanje) i dalje nije utvrđeno
  ([analysis.md §9](analysis.md#9-otvorena-pitanja)).
- Gejtovi izvan `min_distance`/`max_distance` se računaju isto, ali modul ih ne koristi za prisustvo.
- Prvo merenje na uređaju (1. 12. 2026, ~1 min): gejtovi 1–8 `energy_max` 35–39, `energy_min` 31–34 dB (okvir
  postoji); udaljeni gejtovi `energy_max` < `energy_min`. Gejt 0: modul često šalje 0, pa je bez izuzetka za 0
  `energy_min` bio 0, a `energy_max` `unknown`; posle izuzetka gejt 0 ima granice tek kad skupi 10 validnih vrednosti.

> **Skala dB (2. 12. 2026):** komponenta sada računa dB kao firmver kada energiju poredi sa pragovima,
> `20·log10(v/100 + 0,001)` ([analiza firmvera §14](firmware/LD2410S-firmware-analiza.md)). Merenja u ovom fajlu do
> 2. 12. 2026 su na staroj skali `10·log10(v)`; preračun: nova ≈ 2 · stara − 40 (npr. 30 → 20, 35 → 30, 50 → 60).

## 4. Odluke koje zahtev nije odredio

| Pitanje | Odluka | Razlog |
| --- | --- | --- |
| Kada počinje novo merenje | pri svakom uključenju standardnog izlaza (i posle restarta); isključenje postavlja senzore na `unknown`, kao kod energije iz v6 | prekidač je jedini prirodan „start"; bez standardnih frame-ova nema podataka |
| Rezolucija | ceo dB na skali pragova (`20·log10(v/100 + 0,001)`, kao firmver; zaokruženo, vrednosti ≤ 0 dB kao 0; do 2. 12. 2026 `10·log10(v)`), čuva se kao `uint8_t` | pragovi su celi dB; 16 × 10 vrednosti staje u 160 bajtova umesto 640 sa sirovim `uint32_t` |
| Najveća/najmanja moguća vrednost | 255 / 0 | `20·log10((2³² − 1)/100)` ≈ 153 dB, pa 255 ne može biti izmereno; sirova 0 se ne upisuje |
| Kada se objavljuje | samo kad se granica promeni | granice se menjaju retko; nema stanja za svaki frame |
| Šta se prikazuje pre 10. validne vrednosti gejta | `unknown` | granica još nije izračunata |
| Frame-ovi napretka kalibracije (tip `0x03`) | ne ulaze u istoriju | nisu energija |
| Trajanje prozora | 10 frame-ova; za minimalne frame-ove je izmereno ~4 u sekundi, za standardne nije posebno mereno (procena ~2,5 s) | zahtev traži broj frame-ova, ne vreme |

## 5. YAML i entiteti

```yaml
sensor:
  - platform: ld2410s
    gate_0:
      energy:
        name: Gate 0 Energy
      energy_min:
        name: Gate 0 Energy Min
      energy_max:
        name: Gate 0 Energy Max
```

Sva tri ključa su opciona i nezavisna; svaki gejt može imati bilo koji podskup. `energy_min`/`energy_max` uključuju
i `USE_LD2410S_STANDARD_OUTPUT`, jer bez standardnih frame-ova nema podataka. Jedinica dB, ceo broj, kategorija
`diagnostic`. Na test uređaju ID-jevi `sensor.829d5c_ld2410s_gate_N_energy_min/_max`.

## 6. Implementacija

- `sensor.py`: tabela `_GATE_SENSORS` (ključ, setter na hubu, define) zamenjuje pojedinačni `energy` ključ iz v6,
  pa v8 dodaje samo dva reda tabele i konstante. Ista šema senzora za sva tri ključa.
- `ld2410s.h`: `set_energy_min_sensor()` / `set_energy_max_sensor()`, nizovi pokazivača na senzore,
  `uint8_t energy_history_[16][10]`, `energy_limit_min_[16]`, `energy_limit_max_[16]`, pozicija i broj vrednosti
  u istoriji za svaki gejt. RAM: 160 + 32 + 32 bajta podataka + 128 bajtova pokazivača.
- `ld2410s.cpp`: `handle_energy_()` (v6) za svaki gejt poziva `add_energy_(gate, db)` za svaku sirovu vrednost različitu od 0; `add_energy_()` upisuje
  vrednost u istoriju gejta, posle punjenja računa `max`/`min` prozora i objavljuje granicu koja se promenila.
  `set_standard_output(true)` resetuje istoriju i granice, `set_standard_output(false)` postavlja senzore na NAN.
- Generisanje grana: `split.py` dobija `v8` (`USE_LD2410S_ENERGY_LIMITS`); grana v8 = `split.py … v6,v8` iznad v6
  commit-a, dev-2 istorija v3 → v4 → v6 → v7 → v5 → v8.
- Zbog tabele u `sensor.py` menja se i v6 commit (isti kod, drugi oblik), pa v6, v7, v5 i dev-2 dobijaju nove
  commit-e (force-push uz odobrenje).

## 7. Dashboard

U odeljku „Gates" na prikazu „DS ESP32 LD2410S" ispod reda energije dva nova reda sa istim uslovom prikaza
(standardni izlaz uključen): gornji „Energy max" (`energy_max`, najjači održan nivo) i donji „Energy min"
(`energy_min`, najmirniji vrh). `ha-dashboard-gates.py` ih pravi zajedno sa ostatkom tabele.

## 8. Testovi

C++ unit test: prvih 9 frame-ova ne daje granice, 10. daje; skok jednog frame-a ne menja `energy_max`; održan viši
nivo podiže `energy_max`; mirniji prozor spušta `energy_min`; isključenje daje NAN, ponovno uključenje počinje
iznova. Plus build test (`common.yaml` sa `energy_min`/`energy_max` za gejt 0) i test na uređaju.
