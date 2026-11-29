# ld2410s development history

Nomenclature used throughout: **v1** = PR [#10452](https://github.com/esphome/esphome/pull/10452), branch `ld2410s_v1`. **v2** = PR [#8486](https://github.com/esphome/esphome/pull/8486), branch `ld2410s`. Both fork off `esphome/esphome`'s `dev` branch from the fork `NovakIrs/esphome`. v2 is the full implementation and is **live, in real users' hands** — see its field-testing section below. v1 is a deliberately stripped-down (~1K line) subset of v2, submitted separately only because ESPHome's automatic PR-size bot blocks anything larger from being reviewed as one unit.

## Table of contents

- [v1 — PR #10452, branch `ld2410s_v1`](#v1--pr-10452-branch-ld2410s_v1)
  - [Milestone timeline](#v1-milestone-timeline)
  - [Review rounds](#v1-review-rounds)
- [v2 — PR #8486, branch `ld2410s`](#v2--pr-8486-branch-ld2410s)
  - [Git history note: the "soft reset" squash](#v2-git-history-note-the-soft-reset-squash)
  - [Milestone timeline](#v2-milestone-timeline)
  - [Field-testing thread highlights](#v2-field-testing-thread-highlights)
  - [Review rounds](#v2-review-rounds)

---

## v1 — PR #10452, branch `ld2410s_v1`

Created 2025-08-26. Currently open, `CHANGES_REQUESTED`. 14 changed files, ~1040 total additions (~1010-1027 non-test lines per the repo's own size bot, which has flagged it "too large" on every size-check run so far). Base: `esphome:dev`.

### v1 milestone timeline

Built from `git log` — 595 commits touch `esphome/components/ld2410s/` or `tests/components/ld2410s/` on this branch between 2025-03-30 and 2026-03-26 (note: the branch's commit history starts the same day as v2's original PR, since both were developed together before being split).

- **2025-03-30** — `LD2410s initial commit`, followed same-day by `Code formating` and `CI fixes`.
- **2025-08-26** — PR #10452 opened, explicitly framed by the author as the sub-1000-line stripped extract of PR #8486, "useless as is, but intended to be expanded with remaining of PR8486 code" once merged.
- **2025-11-21** — First substantive human review round (bdraco, maintainer). See [Review rounds](#v1-review-rounds).
- **2025-11-29 – 2025-12-13** — Fix commits addressing bdraco's round: `fixed sending 128 bytes`, `fix array initialization`, `fix fallthrough`, `fix time_started_ initialization`, `fix includes`, `deduplicate code for CFG_PARAMS_READ_CMD`, `append_seq_data_value append_gate_thresholds`, `include distance & presence`, `test yaml for sensors`, `namespace` (switch to C++17 nested-namespace style), `line shrinking`.
- **2025-11-29** — Author's own summary comment consolidating replies to every bdraco inline comment in one place, explaining the switch-fallthrough in `send_()` is intentional (SCHEDULED build-then-send-then-pause-for-retry design) and that the commented-out code / `LD2410S_V2` `#ifdef` placeholders exist so the remaining PR #8486 pieces can be dropped in later without restructuring.
- **2026-03-08** — GitHub Copilot automated review round. See [Review rounds](#v1-review-rounds).
- **2026-03-08 – 2026-03-08** — Fix commits: bounds-check fix in `LD2410Srx::receive_byte()` (`ld2410s.cpp:305`), author reply deferring the `LD2410S_V2` placeholder / typo fix ("it will be fixed later").
- **2026-03-22, 2026-08-01** — Stale-bot warnings (7-day auto-close threshold), both times the PR stayed open without an explicit keep-open comment from the author in between.
- **2026-03-26** — `[ld2410s] Rename TxCmdState enum values to avoid macro conflicts` — most recent substantive commit.
- **2026-08-06** — `@esphbot review` requested by swoboda1337; automated Kōan-bot review posted same day. See [Review rounds](#v1-review-rounds). Still the open, unresolved state as of this document.

### v1 review rounds

1. **bdraco (maintainer), 2025-11-21** — `CHANGES_REQUESTED`. Flagged: switch-fallthrough missing `break` (later confirmed intentional, `[[fallthrough]]` added), `write_array` sending the full 128-byte buffer instead of actual frame size (fixed), uninitialized threshold arrays (fixed with `= {}`), code duplication, old-style namespace nesting (fixed to C++17 style), commented-out code, logging-best-practices pointer.
2. **GitHub Copilot, 2026-03-08** — `COMMENTED`, 8 inline findings: `calibration_runing` misspelling flagged (not present in current tree — either already-correct or a different revision), commented-out `LD2410S_V2` define in a public header, `LD2410Srx::receive_byte()` off-by-one overflow guard (fixed), `LD2410Sschedule::append()` underflow on first-append logging (not confirmed fixed as of this document), `build_cmd_frame_()` not propagating bad-config failure (still open), `#pragma region` non-standard usage (still open), "Unkown header" typo (status not verified).
3. **Kōan bot ("esphbot"), 2026-08-06** — `CHANGES_REQUESTED`. Most thorough pass to date: 7 blocking issues (dead TX-scheduling path, unpublished calibration entities, presence-sensor initial-publish bug, duplicated hex-dump formatting, heap-allocating `msg_`, `append()` one-past-array write, test YAML bus-migration needed), 8 non-blocking suggestions, and a separate "Silent Failure Analysis" section with 3 HIGH + 6 MEDIUM severity findings (ack failures treated as success, build failures not propagated, discarded overflow-check returns, and others). This review is the direct basis for the fix plan in `esphome-tasks.md`.

Also relevant: CI is currently failing `clang-tidy` on ESP32 Arduino, LibreTiny, ESP8266, RP2, and ZEPHYR targets (passes on ESP32 IDF/C6/S3/P4) — root cause not yet investigated as of this document.

---

## v2 — PR #8486, branch `ld2410s`

Created 2025-03-30 (same day as v1's initial commit). Currently open, `CHANGES_REQUESTED`. 32 changed files, ~2511 additions. Base: `esphome:dev`. Title: "[ld2410s] New component" — the full implementation, described by the author as having "ALL documented protocol options... except s/n read/write", command queueing, diagnostics for gate-sensitivity tuning, and safe gate-threshold/hold/snr defaults.

### v2 git history note: the "soft reset" squash

Unlike v1, v2's branch history does **not** preserve the granular development history from its active review period. `git log dev..origin/ld2410s` for the component's paths returns only **8 commits**, the oldest of which is `bb13c6ef5 soft reset` (2025-12-14), which by itself adds 2447 lines across 31 files — i.e. the entire component as a single squashed commit. Everything from the original 2025-03-30 creation through 2025-12-14 (the whole kbx81/jesserockz review period and the bulk of the field-testing thread below) exists only in the **PR conversation itself** (75 issue comments, 13 reviews, 34 inline review comments), not in retrievable commit-by-commit form. Treat the PR thread as the authoritative record for that period.

Commits after the squash (chronological): `bb13c6ef5 soft reset` → `d487cd3ba Replace heap-allocating calls with stack-buffer alternatives` (`format_hex_pretty()`→`format_hex_pretty_to()`, `to_string()`/`std::to_string()`→`snprintf()`) → `586d9ae3e [ld2410s] Rename TxCmdState enum values to avoid macro conflicts` → `1e5292ad2 Fix receive buffer overflow, stuck schedule, and out-of-bounds accesses` → `e2247617a Fix payload size overflow and gate threshold OOB access` → `7a486446d Guard parse_cmd_frame_() against short payloads` → `7e3273794 Fix spelling errors in identifiers, log messages, and comments` → `f12579615 Guard ACK sub-parsers against truncated CMD frame payloads` (current head).

### v2 milestone timeline

- **2025-03-30** — PR opened.
- **2025-07-04** — First review round opens (kbx81, `CHANGES_REQUESTED`); PR marked as a review draft.
- **2025-07-06 – 2025-07-28** — Second review round: kbx81 (`COMMENTED` then `CHANGES_REQUESTED` again 2025-07-28), jesserockz (`COMMENTED`), plus extensive back-and-forth with community tester Merikei starting a detailed field-testing thread (see below).
- **2025-08-24** — Author reports rewriting significant portions of the buffer/parsing code trying to fix intermittent UART noise, cutting buffer RAM usage by ~2KB; separately pushes an experimental debug branch `LD2410S_DC` for a tester to try.
- **2025-08-24 – 2025-11-29** — Ongoing field-testing and small fixes; repeated automated "Memory Impact Analysis" comments track RAM/flash growth as features are added (RAM +384B→+1872B, Flash +39.9KB→+93.7KB over this period as more platforms/entities were added).
- **2025-09-04** — `esphome[bot]` automated review: `CHANGES_REQUESTED`.
- **2026-03-22, 2026-08-01** — Stale-bot warnings.
- **2026-05-02, 2026-08-07** — Users (`4b686f61-2c1b`) report continued active use ("Works like the LD2410 on an ESP32S3... current draw... way better", "If all you care about is presence this sensor works great").

### v2 field-testing thread highlights

This is the section that establishes v2 as a live component with real users, not a draft — relevant to how carefully any future v2 change must be made:

- **Firmware version misparsed** (Merikei, 2025-07-14): v1.1.1 reported as v0.128.0 — fixed same day by the author.
- **Energy values**: initially averaged, found "erratic"; later changed to report in dB (`10*log10(x)`, suggested by Merikei 2025-07-14, implemented by 2025-07-14/17); update-frequency behavior discussed and partially addressed.
- **UART noise / garbage bytes on certain ESP-IDF versions** (multiple users, Aug 2025): traced to an upstream ESP-IDF UART regression ([espressif/esp-idf#17459](https://github.com/espressif/esp-idf/issues/17459)) affecting 5.4.1/5.4.2; confirmed fixed by pinning `esp32.framework.version: 5.4.0`. This is the same intermittent-noise behavior both v1 and v2's PR descriptions still mention.
- **A long fix-request list from Merikei (2025-07-28)** — presence-on-boot always showing `Unknown` until first movement (fixed — this is the same class of bug the Kōan review flagged as still-open in v1, and confirmed above to be worked around in v2 only via force-publish in `setup()`, not a structural fix), `minimal_output` changed from a toggle button to a switch, `energy_values_ts` showing `0` instead of `Unknown` in minimal-output mode, several config-key renames (`trigger_threshold`→`threshold_trigger` etc., to match HiLink's own naming).
- **Auto-calibration hang report** (chmutoff, 2025-08-07): module stopping responding after calibration until power-cycled; unreproducible by Merikei after "many code-changes since"; not conclusively resolved either way in the thread.
- **ESP32-S3 wiring confusion** (rgnyldz, 2025-08-05): resolved as a pin-mapping misunderstanding (TX/RX label vs. GPIO number), not a component bug.
- **Factory-reset SNR defaults determined empirically** (Merikei, 2025-07-28): `51,50,30,28,25,25,25,25,25,25,25,25,25,22,22,22` — these are the literal values now hardcoded in `CFG_GATE_THRESHOLD_SNR_WRITE_DATA` in both branches' `ld2410s.h`.
- **ESPHome-core crash unrelated to this component** (Merikei, 2025-08-15/16): traced to a WiFi-disconnect-during-logging bug fixed upstream in ESPHome 2025.08 ([esphome#10152](https://github.com/esphome/esphome/pull/10152)), not a v2 bug.

### v2 review rounds

1. **kbx81, 2025-07-04 & 2025-07-28** — `CHANGES_REQUESTED` both times, `COMMENTED` once in between (2025-07-06).
2. **jesserockz, 2025-07-28** — `COMMENTED`.
3. **esphome[bot] automated review, 2025-09-04** — `CHANGES_REQUESTED`.
4. **34 inline review comments** total across the PR (not yet individually triaged in this document — see `esphome-tasks.md` for the subset already cross-checked against v1's review findings).

No Copilot or Kōan-bot pass has run on v2 as of this document — only v1 has received those two automated reviews so far.
