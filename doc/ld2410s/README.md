# ld2410s — working documentation

For new Claude sessions: first [../claude.md](../claude.md) (status, rules, tools, open tasks).

This branch (`ld2410s-doc`) is for analyses, testing, documentation and plans and does not go into a PR to
`esphome/esphome`.

The code branches (`ld2410s-v4-factory-reset`, `ld2410s-v5-auto-calibration`, `ld2410s-v6-standard-mode`,
`ld2410s-v7-manual-calibration`, `ld2410s-dev-2`) are clean branches from upstream `esphome/esphome` `dev`, with only
the changes needed for that feature; files from `doc/` do not go into them.

| File | Content |
| --- | --- |
| [ld2410s.md](ld2410s.md) | **the module reference**: principle of operation, hardware, UART protocol, factory defaults |
| [analysis.md](analysis.md) | analysis of the manufacturer's documentation for the component plan, results on hardware |
| [calibration.md](calibration.md) | calibration in the ESPHome component: options, behaviour, index of the bugs (in the plan), open questions, exposing the four threshold arrays |
| [min-max.md](min-max.md) | v8-limits: energy limits per gate (logic, decisions, implementation) |
| [ld2410s-plan.md](ld2410s-plan.md) | plan of the versions v3–v8 (one branch and PR each), rules, decisions, items for later |
| [improvements.md](improvements.md) | labels of the improvements found by the firmware analysis with the plan version that takes each one, and what no version takes |
| [firmware/](firmware/) | firmware 1.1.1 internals, open questions and the original `HLK-LD2410S(new_1.1.1).bin` |
| [hardware/](hardware/) | vendor documents for the two chips on the module: radar SoC ICL1112 (`radar/`) and MCU PY32F030K28 (`mcu/`), originals in `raw/`, Markdown in `md/` |
| [hardware/radar/ICL1112-radar.md](hardware/radar/ICL1112-radar.md) | the ICL1112 radar chip: hardware, SPI links to the MCU, register tables, access through the LD2410S protocol |
| [firmware/doc/md/](firmware/doc/md/) | Hi-Link manufacturer documentation converted to Markdown (English; Chinese editions as a translation or a list of differences) |
| [firmware/doc/raw/](firmware/doc/raw/) | original manufacturer documents (PDF, .doc, .txt), each once |
| [firmware/hlk-tools/](firmware/hlk-tools/) | downloaded tools and archives: HLK tool 1.3.0.1 English, archives from `hlktech.com`, reference code, 3D model |
| [hlk-tool/](hlk-tool/HLK-LD2410S-tool-analysis.md) | decompilation of Hi-Link's Windows tool 1.3.0.1: which commands it sends for each button, Reset values, the firmware upgrade protocol |
| [hardware.md](hardware.md) | test device `esp32-829d5c` and the configurations on Home Assistant |
| [tracking/esphome-claude.md](tracking/esphome-claude.md) | rules for working on ld2410s (read first) |
| [tracking/esphome-history.md](tracking/esphome-history.md) | history of v1 and v2 |
| [tracking/esphome-tasks.md](tracking/esphome-tasks.md) | backlog of v1 and v2 (state up to 13 Aug 2026) |

The tracking files were moved from `NovakIRs/` (outside the repo) on 29 Nov 2026, with no changes to their content;
the state they describe is from August 2026, before PR #10452 and #8486 were merged.

To keep the documentation available while working on other branches, a separate worktree is recommended:

```bash
git worktree add ../esphome-ld2410s-doc ld2410s-doc
```
