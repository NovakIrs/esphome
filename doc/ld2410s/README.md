# ld2410s — radna dokumentacija

Za nove Claude sesije: prvo [../claude.md](../claude.md) (stanje, pravila, alati, otvoreni poslovi).

Ova grana (`ld2410s-doc`) služi za analize, testiranje, dokumentaciju i planove i ne ide u PR prema
`esphome/esphome`.

Grane za kod (`ld2410s-v4-factory-reset`, `ld2410s-v5-auto-calibration`, `ld2410s-v6-standard-mode`,
`ld2410s-v7-manual-calibration`, `ld2410s-dev-2`) su čiste grane iz upstream `esphome/esphome` `dev`, samo sa
izmenama potrebnim za tu funkcionalnost; fajlovi iz `doc/` u njih ne ulaze.

| Fajl | Sadržaj |
| --- | --- |
| [plan.md](plan.md) | plan grana v3–v7 i dev-2 |
| [analysis.md](analysis.md) | analiza dokumentacije proizvođača i otvorena pitanja |
| [min-max.md](min-max.md) | v8-limits: granice energije po gejtu (logika, odluke, implementacija) |
| [improvements.md](improvements.md) | šta unaprediti u komponenti posle analize firmvera 1.1.1 (greške, otpornost, skrivene funkcije) |
| [firmware/](firmware/) | analiza firmvera 1.1.1 i originalni `HLK-LD2410S(new_1.1.1).bin` |
| [firmware/doc/md/](firmware/doc/md/) | dokumentacija proizvođača Hi-Link konvertovana u Markdown (engleski; kineska izdanja kao prevod ili spisak razlika) |
| [firmware/doc/raw/](firmware/doc/raw/) | originalni dokumenti proizvođača (PDF, .doc, .txt), svaki jednom |
| [firmware/hlk-tools/](firmware/hlk-tools/) | preuzeti alati i arhive: HLK alat 1.3.0.1 English, arhive sa `hlktech.com`, referentni kod, 3D model |
| [hardware.md](hardware.md) | test uređaj `esp32-829d5c` i konfiguracije na Home Assistant-u |
| [tracking/esphome-claude.md](tracking/esphome-claude.md) | pravila za rad na ld2410s (čitati prvo) |
| [tracking/esphome-history.md](tracking/esphome-history.md) | istorija v1 i v2 |
| [tracking/esphome-tasks.md](tracking/esphome-tasks.md) | backlog v1 i v2 (stanje do 13. 8. 2026) |

Tracking fajlovi su premešteni iz `NovakIRs/` (van repoa) 29. 11. 2026, bez izmena sadržaja; stanje opisano u njima je
od avgusta 2026, pre merge-a PR #10452 i #8486.

Da bi dokumentacija bila dostupna dok se radi na drugim granama, preporuka je poseban worktree:

```bash
git worktree add ../esphome-ld2410s-doc ld2410s-doc
```
