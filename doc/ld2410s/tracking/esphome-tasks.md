# ld2410s issue & task tracker

> **Historical (6 Dec 2026).** This tracker of Aug 2026 belongs to PRs #10452 (v1) and #8486 (v2), both merged in Oct 2026; the component code has been rewritten upstream since. It is kept as history; the current work is in
> [ld2410s-plan.md](../ld2410s-plan.md) (v3–v8), and what is still open from the analysis is in
> [improvements.md §2](../improvements.md#2-not-planned-yet).

Nomenclature: **v1** = PR [#10452](https://github.com/esphome/esphome/pull/10452) / branch `ld2410s_v1`. **v2** = PR [#8486](https://github.com/esphome/esphome/pull/8486) / branch `ld2410s`. See `esphome-history.md` for full background. **v2 is live, used by real people — its items are its own backlog, not just "candidates to backport."**

All file:line references are current as of this document (verified via `git show`/`git diff`, no working-tree changes made to v2 this session). Scope for all work below: only `esphome/components/ld2410s/` and `tests/components/ld2410s/`, on these two branches.

## Table of contents

- [Remaining work](#remaining-work-as-of-2026-08-12)
- [v1 tasks](#v1-tasks)
  - [Tier 0 — wire up the minimal TX path](#tier-0--wire-up-the-minimal-tx-path-ports-real-field-tested-code-from-v2)
  - [Tier 1 — HIGH silent-failure bugs](#tier-1--fix-the-3-high-silent-failure-bugs)
  - [Tier 2 — strip confirmed-dead code](#tier-2--strip-confirmed-dead-code-to-fund-tier-01)
  - [Tier 3 — remaining MEDIUM/suggestion items](#tier-3--remaining-mediumsuggestion-items-budget-permitting)
  - [Line budget](#line-budget)
- [v2 tasks (backlog — not touched this session)](#v2-tasks-backlog--not-touched-this-session)
- [Cross-branch table](#cross-branch-table)

---

## Remaining work (as of 2026-08-12)

Everything below is genuinely outstanding — nothing in this section is done. Checked-off items live in the tiered lists further down; this is the punch list for what's actually left, across both branches, ordered roughly by dependency.

### v1 — blocking, before this session's changes go anywhere
1. ~~Run the toolchain~~ **Fully done 2026-08-13** (in two passes — see [Verification status](#verification-status) for the complete account): all 4 v1 compile targets (esp32-ard, esp32-idf, esp8266-ard, rp2040-ard) and all 5 originally-CI-failing clang-tidy environments (ESP8266, ESP32 Arduino, ZEPHYR, RP2, LibreTiny) actually run and confirmed clean. No remaining toolchain gaps for v1.
2. ~~Fix whatever the above surfaces~~ **Done**: `clang-format` drift; the two CI-reported `clang-tidy` "redundant string init" issues (already incidentally fixed); and a real systemic `-Wformat=` bug caught only by actually compiling for ESP-IDF — 12 call sites logging `uint32_t loop_count_` with `%d` (fixed to `%" PRIu32 "`, matching repo convention).
3. ~~Commit the working-tree changes~~ **Done 2026-08-13**: commit `4d565aee2`, "[ld2410s] Wire up TX path, fix silent-failure bugs, and clean up dead code".
4. ~~Push and update PR #10452~~ **Done**: pushed to `origin/ld2410s_v1` (fast-forward `e19087bc1..4d565aee2`). Still need to either request a fresh review or comment `@esphbot rebase --fix` per the bot's own instructions — not done yet.
5. Re-check the non-test line count against the size bot's actual measurement now that it's pushed (this session measured 1002 vs. `dev` locally via `git diff --numstat`; confirm the bot agrees before assuming the "too large" flag won't fire again).

### v1 — real but deliberately deferred this session
6. Move protocol constants from `ld2410s.h` into `ld2410s.cpp` (kbx81's "keep binary size to a minimum" request, verified real — see Tier 3). Needs its own pass: a few sizing constants (`RX_TX_BUFFER_SIZE` etc.) must stay in the header for the inline `append_seq_data`/`read_seq_data` templates, so it's a partial split, not a mechanical move-everything.

### v2 (branch `ld2410s`, PR #8486) — nothing implemented yet, only documented in the backlog below
7. Implement the 3 HIGH-severity bugs (ack ignored in `verify_response`, build failures not propagated, discarded `append_seq_data*` overflow checks) — **live impact today**, v2's TX path is reachable by real users right now.
8. Implement the `msg_` heap→stack fix, hex-dump-duplication consolidation, `CFG_RESPONSE_SPEED_NORMAL`/`_FAST` removal, test-YAML `packages:` migration, and `#pragma region` cleanup — all confirmed present in v2, none touched.
9. Fix `publish_presence_()`/`publish_distance_()`'s underlying `state != value` comparison itself (v2 only avoids the symptom today via the boot-time force-publish workaround — one future `setup()` change could reintroduce the bug).
10. **Verify, not yet done**: does v2's own `append()` have the same recursive one-past-array-write bug as v1 had? Does v2's `payload_size()`/`frame_size()` have the same `uint8_t`-truncates-`uint16_t` bug? Both are listed as "needs verification" in the cross-branch table below — read v2's actual current code before filing either as confirmed.
11. **Resolve before re-applying**: kbx81 wants members ordered widest-to-narrowest; the author (you, in the original 2025-07 thread) pushed back that the existing protocol-message-mirroring order is more readable/maintainable. That disagreement was never settled on v2. Applying the reordering to v2 without addressing it would just repeat the same friction.
12. Apply the same "constants into `.cpp`" treatment to v2 (item 6, but v2's case is the stronger one — it still has the `CFG_GATE_THRESHOLD_*_WRITE_DATA` arrays, actual large storage duplicated per translation unit, not just scalar constants).
13. Every v2 change needs its own compile/test verification pass before commit — v2 ships to real users today, unlike v1's previously-dead code paths.

### Cross-branch / ongoing
14. Once v1's line budget allows (post-review, or if the size-bot threshold proves flexible), port v2's `number`/`switch`/`button`/`select`/`text_sensor` platforms into v1 incrementally. Not started.
15. Keep `esphome-history.md`, this file, and `esphome-claude.md` current as items move from "documented only" to "done" on either branch — a standing instruction, not a one-time task.

---

## v1 tasks

Source: Kōan bot review, PR #10452, submitted 2026-08-06 (`CHANGES_REQUESTED`), plus earlier bdraco/Copilot rounds. Full quoted findings are in the review itself; this list is the actionable plan, verified against v2's actual code before each decision (port vs. strip vs. author-fresh).

**Status: implemented this session (2026-08-12), pending toolchain verification** — see [Verification status](#verification-status) below. All Tier 0-3 items are done in the working tree; not yet committed/pushed.

### Tier 0 — wire up the minimal TX path (ports real, field-tested code from v2)

- [x] Replace empty `LD2410S::setup()` with a real init that schedules `OUTPUT_MODE_SWITCH_CMD`, `CFG_FW_READ_CMD`, `CFG_PARAMS_READ_CMD`, and the three `CFG_GATE_THRESHOLD_*_READ_CMD` (via new `init_()`/`read_all_thresholds_()`) — ported from v2 `ld2410s_v2.cpp:31-48` (`init_()`/`read_all_()`).
- [x] Force-publish distance/presence at boot (`publish_distance_(0, true)`, `publish_presence_(false, true)`) in the new `setup()` — ported from v2 `ld2410s.cpp:11-15`.
- [x] Implement `parse_data_frame_()`'s `case 0x03` (was an empty stub) — ported from v2 `ld2410s.cpp:322-346`: checks `payload_size() >= 3`, decodes progress, calls the new publish methods.
- [x] Add `publish_calibration_progress_()`/`publish_calibration_running_()` in `ld2410s_v2.cpp` — ported from v2 `ld2410s_v2.cpp:286-309`.
- [x] Add `parse_ack_threshold_trigger_read_`/`_hold_read_`/`_snr_read_` and dispatch from `parse_cmd_frame_()`'s `command_word` switch (was empty) — ported from v2 `ld2410s_v2.cpp:239-266`, stripped of the `number`-platform-only publish calls v1 doesn't have. Populates `thresholds_trigger_`/`_hold_`/`_snr_` from the sensor's live values.
- [x] Fix `FAILED` recovery to re-run init via `pause_tx_` + `set_timeout(TX_REINIT_PAUSE_TIMEOUT, ...)` + `init_()`, matching v2's pattern (new named constant, v2 uses a literal `15000`).

### Tier 1 — fix the 3 HIGH silent-failure bugs

(Author fresh for v1. **Identical bug confirmed in v2** — see v2 backlog below; do not treat these as v1-only.)

- [x] `verify_response()` now takes `ack` and returns early (leaving `state_` as `SENT` so the existing timeout/retry logic re-sends) when the sensor rejects a command instead of advancing the schedule.
- [x] `build_cmd_frame_()` now returns `bool`; the bad-config path returns `false`, and `send_()`'s `SCHEDULED` case checks the return, resetting the schedule instead of falling through to `SEND` on failure.
- [x] Every `append_seq_data()`/`append_seq_data_value()` call in `build_cmd_frame_()` now feeds an accumulated `ok` flag; the function bails out (zeroing `tx_frame_size_`, returning `false`) if any append overflowed.

### Tier 2 — strip confirmed-dead code to fund Tier 0/1

(v1-only strips — each verified against v2 first; v2 genuinely uses this code via platforms v1 doesn't have, so **do not** strip these from v2.)

- [x] Removed `thresholds_selected_gate_`, `energy_values_[16]`, `energy_values_str_` — used in v2 only by `number.threshold_selected_gate`/`text_sensor.energy_values`, out of scope for v1.
- [x] Removed `CFG_GATE_THRESHOLD_*_WRITE_CMD` opcodes + `_WRITE_DATA` tables and the now-unused `append_gate_thresholds()` write path — used in v2 only inside `factory_reset()` (`button` platform), out of scope for v1.
- [x] Removed unused `CFG_RESPONSE_SPEED_NORMAL`/`CFG_RESPONSE_SPEED_FAST` — confirmed unused in both branches (v2 item too, see backlog).
- [x] Removed all `#ifdef LD2410S_V2`/`#endif` guards (including the commented-out `#define` itself) — filled in with real code or deleted outright, rather than v2's approach of leaving the macro permanently `#define`d.
- [x] Consolidated all hex-dump call sites onto the `format_hex_pretty_to(buffer, data, len, sep)` array-overload (matches v2's own newer style) so each site is a buffer declaration + one `ESP_LOG*` call instead of three statements.
- [x] **Beyond the original plan, applying the same already-approved logic**: also removed the `CFG_PARAMS_WRITE_CMD` and `CALIBRATION_CMD` cases from `build_cmd_frame_()`, and the six now-fully-unreferenced members (`max_dist_`, `min_dist_`, `delay_`, `status_freq_`, `dist_freq_`, `resp_speed_`) plus the four `CALIBRATION_*`/`CFG_PARAMS_WRITE_CMD` constants. These were confirmed unreachable in v1 the same way the gate-threshold WRITE stuff was (v2 uses them only via its `number`/`button` platforms), and stripping them was needed to bring the diff back to net-zero after Tier 0/1/3 additions — see [Line budget](#line-budget). **v2 needs all of this — not touched there.**

### Tier 3 — remaining MEDIUM/suggestion items, budget permitting

- [x] `append()`'s one-past-array write on recursive insert at capacity — added a re-check of `last_ >= TX_SCHEDULE_BUFFER_SIZE` right before the write, in addition to the entry check. (v2's own `append()` was not independently re-verified for the same recursion pattern this session — still listed as "needs verification" in the cross-branch table.)
- [x] `msg_` changed from heap-allocating `std::string` to a fixed `char msg_[64]`; all three assignment sites now `snprintf()` directly into it (also simplified `evaluate_size_()`, removing its separate local buffer).
- [x] Widened `payload_size()`/`frame_size()` from `uint8_t` to `uint16_t` to match the backing `uint16_t` members.
- [x] Added `payload_size()` bounds checks before indexing in `parse_data_frame_()` (top-of-function `>= 1` guard plus a `>= 4` guard in the `0x01` case) and `parse_cmd_frame_()` (`>= 4` guard at the top, `>= 68` guards before each new threshold-ACK dispatch — matches v2's own already-added guards for the same cases).
- [x] `#pragma region`/`#pragma endregion` → plain `//` comments in both `.h` and `.cpp`; the orphaned `#pragma endregion` at the old `ld2410s.cpp:278` (no matching open) was simply deleted rather than given a comment, since `// LD2410S` already marks that section.
- [x] Python nits: `"ld2410s_uart"` → `"ld2410s"` in `__init__.py`'s `final_validate_device_schema`; dropped the redundant `cv.All(...)` wrapper; `HAS_CALIBRATION_RUNNING` → `CONF_HAS_CALIBRATION_RUNNING` in `binary_sensor.py`; added `DEPENDENCIES = ["ld2410s"]` to both `sensor.py` and `binary_sensor.py`.
- [x] **Reordered members widest-to-narrowest** in `LD2410Srx`, `LD2410Sschedule`, and `LD2410S` (custom struct/class members placed last) to minimize struct padding — this is a **verified, explicit repo-maintainer request**: kbx81 asked for this twice on PR #8486's review (2025-07-04 discussion_r2184855862, 2025-07-06 discussion_r2187942252, with a concrete before/after example), not something inferred from general best practice. **Important: v2's current code does NOT actually comply with this** — the request appears to have been made but not durably applied (or lost in the Dec 2025 "soft reset" squash). This is now also a v2 backlog item (see below) — v1 is currently the one branch that actually follows kbx81's explicit ordering request.
- [x] Migrated the 4 remaining `test.*.yaml` files (esp32-ard, esp32-idf, esp8266-ard, rp2040-ard) to dict-style `packages:` + `tests/test_build_components/common/uart_115200/<platform>.yaml`, matching `tests/components/ld6002b/`. Added `calibration_progress`/`has_calibration_running` to `common.yaml`.
- [x] **Removed `test.esp32-c3-ard.yaml`/`test.esp32-c3-idf.yaml`** — this went through a full back-and-forth this session, resolved as follows: (1) initially removed per the Kōan review's suggestion #8 (no platform-specific code exists, so C3 builds are redundant with plain ESP32); (2) user corrected 2026-08-12 that files under `tests/` shouldn't be removed without confirmation, files were restored and migrated to `packages:` instead; (3) user then confirmed 2026-08-12 that the removal *was* the PR's own review request and explicitly directed implementing it anyway — removed again, final state. The general rule in `esphome-claude.md` (get confirmation before removing test coverage) held throughout; this is the confirmed exception, not a reason to weaken the rule for next time.

### Line budget

**Result: 996 non-test lines vs. `dev`, up from 989 before this session — net +7 lines**, effectively at the net-zero target (measured via `git diff --numstat dev -- esphome/components/ld2410s`, same methodology the repo's size bot uses excluding `tests/`). Getting there required the additional Tier 2 strip noted above (`CFG_PARAMS_WRITE_CMD`/`CALIBRATION_CMD` and their exclusive members) beyond what was originally enumerated — Tier 0's real ported functionality plus Tier 1's three bug fixes cost roughly +64 lines net before that extra strip closed most of the gap.

### Verification status

**Update 2026-08-13: actually executed, not just manually reviewed.** The sandbox has no system `pip`/`venv` (no `python3-venv` Debian package, no passwordless `sudo` to install it — confirmed by trying). Worked around it for everything not requiring ESP-IDF's own internal venv step, by bootstrapping pip into an isolated directory via `get-pip.py --target=<dir>` (no sudo, no system changes) and installing `requirements.txt`/`requirements_dev.txt`/`requirements_test.txt` there, plus a `pio` shim script (`exec python3 -m platformio "$@"`) since the `--target` install doesn't generate console-script entry points.

**What actually ran, with real results:**
- `python3 -m ruff check` / `ruff format --check` on all 3 `.py` files: **clean** (had to fetch ruff's standalone binary release directly — `pip --target` didn't install its native binary correctly).
- `python3 -m flake8` and `python3 -m pylint` on all 3 `.py` files: **clean** (exit 0, zero findings).
- `script/test_build_components.py -e config -c ld2410s`: **4 passed, 0 failed** across all 4 v1 test platforms (esp32-ard, esp32-idf, esp8266-ard, rp2040-ard).
- `script/test_build_components.py -e compile -c ld2410s -t esp8266-ard` and `-t rp2040-ard`: **both actually compiled and linked** (real firmware binaries produced, RAM/flash usage reported). `-t esp32-ard`/`esp32-idf` fail — not a code problem, ESP-IDF's build itself calls `python -m venv` internally regardless of framework (even "Arduino" on ESP32 is layered on ESP-IDF), hitting the same missing-`python3-venv` wall from a different angle.
- `clang-format -style=file` on `ld2410s.h`/`ld2410s.cpp`: found real (if minor) drift — applied `-i` to fix, then re-verified the diff against clang-format's own output is empty. Re-ran the esp8266-ard compile afterward to confirm the reformat didn't break anything: still compiles.
- **`script/clang-tidy -e esp8266-arduino-tidy`** and **`-e rp2-tidy`** on `ld2410s.cpp`: **both exit 0, zero findings** — confirmed by reading the script's own source (`run_tidy()` in `script/clang-tidy`) to verify silence really means "ran and found nothing," not "silently skipped." `-e esp32-arduino-tidy` hits the same ESP-IDF-venv wall (this time inside PlatformIO's own subprocess, importing `esphome.espidf.clang_tidy`).
- This also **closes the loop on the original CI clang-tidy failures**: fetched the actual GitHub Actions annotations for the failing checks (all 5 failing platforms cited the identical two lines — `ld2410s.h:107` `std::string msg_{""};` and `ld2410s.h:175` `std::string energy_values_str_ = "";`, both "redundant string initialization"). Both are already gone from the code (msg_ → `char[64]`, energy_values_str_ → deleted entirely) as side effects of unrelated Tier fixes — confirmed via grep, then confirmed for real via the clang-tidy runs above.

**Update 2026-08-13, later same day: `python3-venv` became available (user installed it) — full verification completed, no gaps left.** Redid the toolchain setup properly with a real venv (`python3 -m venv`) instead of the `--target` workaround, which also fixed the earlier hack's rough edges (console scripts like `pio`/`ruff` now install correctly). Results:

- **`esp32-ard` and `esp32-idf` now fully compile** (real firmware binaries, both previously blocked by the missing venv). One retry was needed after the venv became available: the *first* `esp32-idf` attempt failed with `No module named 'yaml'` inside ESP-IDF's own nested Python env — that was a corrupted leftover from an earlier failed attempt (made while my shell's stray `PYTHONPATH` was leaking into the nested venv and poisoning its package resolution); deleting the cached broken env at `~/.cache/esphome/idf/penvs/5.5.5` and retrying fixed it cleanly.
- **A real, systemic compiler warning was caught and fixed**: `-Wformat=` on all 12 `ESP_LOGxx(..., "[%d] ...", this->loop_count_, ...)` call sites — `loop_count_`/`loop_count` is `uint32_t`, which (unlike `uint8_t`/`uint16_t`) does not undergo default argument promotion to `int`, so `%d` was a genuine type mismatch on every one of them. This pre-dates this session (the pattern existed in the original code) but had never been caught before because nothing had actually compiled it. Fixed properly: not `%u` (still warns — on this Xtensa toolchain `uint32_t` is `long unsigned int`, a different type from `unsigned int` at the language level despite matching width) but `%" PRIu32 "` from `<cinttypes>` (already transitively included via `esphome/core/log.h`), matching the repo's own established convention (confirmed via grep — dozens of other components already use this exact pattern for `uint32_t`). Verified zero warnings after the fix, on a from-scratch recompile.
- **All 5 originally-failing CI clang-tidy environments now confirmed clean by actually running them**, not just inferred: `esp8266-arduino-tidy`, `esp32-arduino-tidy`, `nrf52-tidy` (= "ZEPHYR" in the CI matrix), `rp2-tidy`, `bk72xx-tidy` (= "LibreTiny" in the CI matrix, per `.github/workflows/ci.yml`'s exact `--environment`/`environments` values). `esp32-arduino-tidy` needed one fix to reach: running `script/clang-tidy` by path (not `-m`) doesn't put the repo root on `sys.path`, and that script's `esp32`/`nrf`-prefixed environments import the local `esphome` package directly (not via a subprocess) — needed `PYTHONPATH=$(pwd)` for those two.
- Re-ran `esp8266-ard`/`rp2040-ard` compiles and `clang-format`/config-validation checks after the `PRIu32` fix to confirm nothing regressed: all still clean.

**Final state: every environment in the original 5-way CI clang-tidy failure, plus all 4 of v1's compile targets, has been actually run and confirmed clean. No remaining "couldn't verify" gaps for v1.** Non-test line count: 1002 vs. `dev` (the `PRIu32` fix added a few characters per line, no new lines).

---

## v2 tasks (backlog — not touched this session)

These are confirmed-present-in-v2 bugs, several with live field impact since v2's TX/data path is reachable today (unlike v1's, which has been dead until Tier 0 above). No git operations on the `ld2410s` branch happened this session — this is a documented backlog for a future session, which will need its own compile/test pass given real users depend on this branch.

- [ ] **`verify_response()` ack-ignored bug** — same as v1 Tier 1 item 1. **Live impact**: v2's TX path is reachable, so a rejected config write is silently treated as applied today for real users.
- [ ] **`build_cmd_frame_()` failure not propagated** — same as v1 Tier 1 item 2. Live impact: same reasoning.
- [ ] **`append_seq_data()`/`append_seq_data_value()` return values discarded** — same as v1 Tier 1 item 3. Live impact: real overflow risk for users actively writing config (thresholds, calibration, etc.) via v2's number/button entities today, not hypothetical.
- [ ] **`msg_` heap-allocating `std::string`** — identical to v1. Confirmed to fire on every malformed frame; v2's own PR description says some ESP-IDF versions feed it "random bytes" continuously, so this is an active fragmentation risk in the field.
- [ ] **Hex-dump duplication** — v2 has 9 sites (vs. v1's 7), same unconditional-formatting pattern, real flash/CPU cost on every deployed v2 device.
- [ ] **`CFG_RESPONSE_SPEED_NORMAL`/`_FAST` unused `std::string` globals** — same dead code as v1 had; low priority, but free to remove alongside any other v2 header cleanup.
- [ ] **Test YAMLs use inline `uart:` bus** — v2 hasn't migrated to the `packages:`/`uart_115200` pattern either; same CI-grouping cost as v1 had.
- [ ] **`#pragma region`/`#pragma endregion`** — same non-standard usage as v1; cosmetic, lower priority.
- [ ] **`publish_presence_()`/`publish_distance_()` raw `state != value` comparison** — structurally identical to v1's bug. v2 currently avoids the symptom only because `setup()` force-publishes at boot; the underlying comparison was never fixed. One future change to `setup()`'s init order could silently reintroduce the "first `false` never publishes" bug for v2's users. Worth fixing the comparison itself (e.g. gate on `has_state()`), not just relying on the force-publish workaround.
- [ ] **`append()` recursive one-past-array write** — needs the same verification against v2's actual `append()` implementation that v1's Tier 3 item calls for, before filing definitively; flagged here as "check", not yet "confirmed", pending that read. Live impact if confirmed: v2's schedule is active, so this could be a real memory-corruption bug in the field, not latent.
- [ ] **`payload_size()`/`frame_size()` `uint8_t` truncation** and **unchecked payload-size indexing** — same "check v2's accessors/parsers" caveat; if confirmed, live impact since v2's data path is active (malformed/short frames could publish garbage readings to real users' dashboards).
- [ ] **`receive_()`'s UART read failure is silent** — confirmed identical in v2 (`ld2410s.cpp:239`, `if (!this->read_byte(&rx)) break;` with no log, no `status_set_warning()`). Live impact: a wedged/misconfigured UART on a real device looks identical to an idle bus, no diagnostic signal at all.
- [ ] **`verify_response()`'s mismatch branch logs at `ESP_LOGD`, not escalated** — confirmed identical in v2 (`ld2410s.cpp`, all 3 "unexpected confirmation"/"wrong command" cases use `ESP_LOGD`). A real schedule desync is invisible unless the user is already running verbose-enough logging to notice.
- [ ] **`-Wformat=` bug: `%d` used with `loop_count` (`uint32_t`)** — confirmed present in v2 too (`ld2410s.cpp:732,738,801` at least, likely more; not exhaustively counted). `uint32_t` doesn't undergo default argument promotion to `int`, so this is a genuine compiler warning, not stylistic — only caught in v1 by actually compiling for ESP-IDF this session (2026-08-13). Fix: `%" PRIu32 "` from `<cinttypes>`, matching the repo's own established convention elsewhere. Since v2's TX/logging path is live, this is worth an actual compile pass on v2 to find the true count before fixing, rather than assuming v1's exact 12 sites map 1:1.
- [ ] **Member ordering (widest-to-narrowest) not actually applied**, despite kbx81 (repo maintainer) explicitly requesting it twice on this PR's own review thread (2025-07-04, 2025-07-06, with a worked example on this exact file). Verified by reading v2's current `ld2410s.h`: `tx_schedule_`/`rx_` (class-type members) are declared *first* in `LD2410S`, ahead of the scalar members, and the scalar/array members in `LD2410Srx`/`LD2410Sschedule`/`LD2410S` are not ordered by width either. Since v2 ships to real users and every byte of padding costs RAM on their devices, this is a real (if minor) live-impact item, not just a style nit — and it's a repeat of an already-agreed-but-unapplied reviewer request, which the maintainer will likely notice again on a future review pass. **Note**: `NovakIrs` (the author) pushed back on this in the original thread ("These fields were arranged in a logical way, as they are used in messages to/from ld2410s. Rearranging them will somewhat reduce readability...") — a legitimate tradeoff the maintainer didn't directly address. Worth resolving that disagreement explicitly before re-applying to v2, rather than silently reordering again.
- [ ] **Constants declared in the header instead of the `.cpp` file** — kbx81 also asked (2025-07-04, on `LD2410S.h`) to "move constants into the cpp file to help keep the binary size to a minimum." v1 currently declares all ~30 protocol constants at namespace scope in `ld2410s.h` (checked: none are referenced by `ld2410s_v2.cpp`, the only other translation unit including this header, so they *could* move to `ld2410s.cpp` file-scope). Not applied yet — deferred because `RX_TX_BUFFER_SIZE` and a few sizing constants are genuinely needed in the header (used inside the `append_seq_data`/`read_seq_data` inline templates), so this would be a partial split, not a clean move-everything. Worth doing as its own pass rather than folding into this session's changes. Same applies to v2, which has the identical pattern (and more constants, plus the still-present `CFG_GATE_THRESHOLD_*_WRITE_DATA` arrays, which are the actual "large storage duplicated per TU" case kbx81's concern is really about).
- [ ] **`Don't use std::map` / avoid heavy STL containers** (kbx81, v2 review) — already covered by `CLAUDE.md`'s own STL container guidance; verified v1 has no `std::map`/`std::set`/`std::unordered_map` usage. No action needed, listed for completeness.
- [x] **Checked, found compliant, no action needed**: `this->` prefix on all member access (verified via grep — no bare member-name statements found); no mutable function-local `static` state that would corrupt across multiple component instances (the one `static const uint8_t CFG_END[]` local array in `send_()` is immutable, safe to share across instances — a genuinely different case from the mutable-static-buffer pattern kbx81 was warning about); no bare floating-point literals missing an `f` suffix (no float members exist in v1 currently); CODEOWNERS already has a single `esphome/components/ld2410s/*` entry, not one per subdirectory (moot for v1, which has no subdirectory platforms).
- [x] **Checked and deliberately NOT changed**: the `for (uint16_t i = 0; i < 16; i++)` loop in `build_cmd_frame_()`'s gate-threshold-read case looks like a candidate for kbx81's "you don't need an `int`/wider type to count to 15" suggestion, but `i` is passed by address into `append_seq_data(..., &i)`, whose template deduces the serialized wire-frame field width from `i`'s type — shrinking it to `uint8_t` would silently truncate the sub-command value written to the actual protocol frame (which expects 16-bit sub-commands, per `NO_SUB_CMD = 0xffff`). Not a safe mechanical style fix here; left as `uint16_t`.
- [x] **Merged `ld2410s_v2.cpp` into `ld2410s.cpp`, deleted the former.** This file split predates this session's v1/v2 PR nomenclature (see `esphome-claude.md`'s naming-collision note) and had no remaining reason to exist as a separate translation unit — it only ever held `publish_distance_`/`publish_presence_`/`publish_calibration_progress_`/`publish_calibration_running_`. Confirmed no build-system or codegen references to the filename before deleting (`grep -rn "ld2410s_v2"` across `.py`/`.ini`/`.txt`/`.cmake` — zero hits); ESPHome auto-discovers `.cpp` files per component directory, so no other change was needed. Re-verified compile after the merge.
- [x] **Two Kōan-review MEDIUM findings caught on re-verification, not in the original Tier list**: `receive_()`'s `if (!this->read_byte(&rx)) break;` silently swallowed UART read failures — added `ESP_LOGW` + `status_set_warning()` before the break. `verify_response()`'s mismatch branch (wrong/unexpected confirmation received) only logged at `ESP_LOGD`, invisible by default — escalated all three sub-cases to `ESP_LOGW`. Found by systematically re-checking every individual Kōan finding against current code rather than trusting the earlier Tier 0-3 summary — two real gaps had been missed.
- [x] **Kōan suggestion #6's "worth considering" item**: added `baud_rate=115200` to `__init__.py`'s `final_validate_device_schema` (verified the parameter exists and does what's expected by reading `uart/__init__.py:386-402` first) — catches a misconfigured `baud_rate:` at config-validation time instead of the sensor producing silent garbage frames at runtime.
- [x] **Log message cleanup** (per `https://developers.esphome.io/architecture/logging/`, which bdraco linked on the v1 review): removed all `!!!`/`!!` punctuation from log messages (`send_()`'s FAILED case, `parse_()`'s unknown-frame-type message, `append()`'s overflow message, `check_state()`'s restart/give-up messages), fixed the "reseting"/"Reseting" typo → "resetting" throughout, and de-duplicated `append()`'s two identical overflow log call sites into one shared `handle_overflow_()` helper (the logging doc explicitly says not to repeat similar strings across log calls — this was a literal duplicate, not just similar).

## Cross-branch table

| Item | Found while fixing v1 | Confirmed in v2 | Direction | Status |
|---|---|---|---|---|
| `verify_response()` ignores ack | v1 Tier 1 | Yes | v1 fix + v2 backlog (independent fixes, same root cause) | Documented only |
| `build_cmd_frame_()` failure not propagated | v1 Tier 1 | Yes | v1 fix + v2 backlog | Documented only |
| `append_seq_data*` return values discarded | v1 Tier 1 | Yes | v1 fix + v2 backlog | Documented only |
| `msg_` heap-allocating `std::string` | v1 Tier 3 | Yes | v1 fix + v2 backlog | Documented only |
| Hex-dump duplication | v1 Tier 2 | Yes (9 sites) | v1 fix (this session) + v2 backlog | v1: planned; v2: documented only |
| `CFG_RESPONSE_SPEED_NORMAL/_FAST` unused | v1 Tier 2 | Yes | v1 strip (this session) + v2 backlog | v1: planned; v2: documented only |
| Inline `uart:` bus in test YAMLs | v1 Tier 3 | Yes | v1 migrate (this session) + v2 backlog | v1: planned; v2: documented only |
| `#pragma region` usage | v1 Tier 3 | Yes | v1 fix (this session) + v2 backlog (lower priority) | v1: planned; v2: documented only |
| Presence/distance raw `state != value` compare | v1 (worked around via force-publish, Tier 0) | Yes (same workaround, not same fix) | v2 backlog: fix the comparison itself | Documented only |
| `append()` one-past-array write | v1 Tier 3 | Needs verification | TBD pending v2 code check | Not yet confirmed |
| `payload_size()`/`frame_size()` truncation + unchecked indexing | v1 Tier 3 | Needs verification | TBD pending v2 code check | Not yet confirmed |
| v2's `number`/`switch`/`button`/`select`/`text_sensor` platforms | — | v2-only today | v2 → v1 (future port, once v1's line budget allows) | Not started; see v1's line-budget fallback note |
| Member ordering (widest-to-narrowest, custom types last) | v1 applied 2026-08-12 | Requested by kbx81 2025-07-04/07-06 but **not applied** in v2's current code | v1 fix (this session) + v2 backlog (re-apply the maintainer's own request) | v1: done; v2: documented only |
| `-Wformat=` on `%d` with `uint32_t loop_count` | v1 Tier 3, caught only by actually compiling for ESP-IDF (2026-08-13) | Yes, at least 3 sites (`ld2410s.cpp:732,738,801`), not exhaustively counted | v1 fix (this session, `%" PRIu32 "`) + v2 backlog | v1: done; v2: documented only |

Update this table (and the two backlog sections above) as items move from "documented only" to "fixed" on either branch.
