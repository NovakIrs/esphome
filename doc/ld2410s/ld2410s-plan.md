# ld2410s — plan of versions, branches and pull requests

Status: 6 Dec 2026. Written by the planning session; the **development session** follows it. This file is the complete
instruction for that session: read it, then the documents in [§2](#2-read-first), and work through
[§5](#5-version-v2-general-improvements) onwards. Ask the user when something here is unclear or contradicts the code;
do not guess.

Contents:

- [1. Goal and rules](#1-goal-and-rules)
- [2. Read first](#2-read-first)
- [3. Branches, repositories and the workflow of one version](#3-branches-repositories-and-the-workflow-of-one-version)
- [4. Before the first version](#4-before-the-first-version)
- [5. Version v2: general improvements](#5-version-v2-general-improvements)
- [6. Version v3: factory reset](#6-version-v3-factory-reset)
- [7. Version v4: automatic calibration](#7-version-v4-automatic-calibration)
- [8. Version v5: standard mode](#8-version-v5-standard-mode)
- [9. Version v6: manual calibration](#9-version-v6-manual-calibration)
- [10. Device test after every version](#10-device-test-after-every-version)
- [11. Pull requests](#11-pull-requests)
- [12. Separating the radar UART from the logger on the ESP32](#12-separating-the-radar-uart-from-the-logger-on-the-esp32)
- [13. Open decisions](#13-open-decisions)

## 1. Goal and rules

The ld2410s component in upstream ESPHome is extended in five versions. Each version is **one branch and one pull
request** to `esphome/esphome`, accompanied by **one pull request** to `esphome/esphome.io`.

| Version | Branch | Builds on | Content |
| --- | --- | --- | --- |
| v2 | `ld2410s-v2-general-improvements` | `upstream/dev` | bug fixes, robustness, firmware check |
| v3 | `ld2410s-v3-factory-reset` | v2 | factory reset of all parameters and all four threshold sets, calibration status report |
| v4 | `ld2410s-v4-auto-calibration` | v3 | automatic calibration (`0x0009`) |
| v5 | `ld2410s-v5-standard-mode` | v4 | standard output: the plain energy of each gate as the module reports it, detection state, target gate |
| v6 | `ld2410s-v6-manual-calibration` | v5 | manual calibration: all four threshold sets per gate |

Rules (from the user, 5 Dec 2026):

1. **Each version builds on the previous one** and its change is **minimal** compared with that version: only what
   the version needs, no unrelated clean-ups. Shared code a later version needs is added in that later version.
2. **One commit per logical unit** of change (a bug fix, a robustness change, a test, a documentation part).
   **The code review with every available mechanism and all tests run once, after all changes of the version and
   before its PR** ([§3.5](#35-code-review-and-tests-before-the-pr); user, 6 Dec 2026). Their fixes go into the commit
   they belong to while the branch is not pushed, or into a new commit; a finding left unfixed is listed in the report
   to the user with the reason. Each commit must still build and pass the tests at that point.
3. **Commit messages** (English, project rule): title `[ld2410s] <what was done>` up to 72 characters, a blank line,
   then why and the details. **Never** mention Claude, AI, assistants or `Co-Authored-By`, and **never** internal
   labels (K2, L1, R6, F1, E1, D3, O4, p5 …): describe the behaviour instead ("write the nearest gate before the
   farthest gate"). The same applies to PR texts and code comments.
4. **Every finished version is tested in detail on the device** ([§10](#10-device-test-after-every-version)) before
   its push and PR.
5. **Every implemented version is included in `ld2410s-dev-2`** ([§3.3](#33-dev-2)), only after the version passed
   all checks and is committed and pushed (D16).
6. After the user confirms the version works and the branch is pushed, the development session **opens the PR as a
   draft**; the user marks it ready for review by hand ([§11](#11-pull-requests)).
7. Commit and push only as this plan says or when the user asks; a force push only with the user's approval.

## 2. Read first

- [../claude.md](../claude.md): user, working rules, test device, HA, tools, pitfalls (§9 is important: sandbox,
  push, `.git/worktrees`).
- [ld2410s.md](ld2410s.md): the module reference. §2.6 (parameters and valid ranges), §4.1.3–4.1.4 (timing,
  configuration mode, wake-up), §4.4 (firmware limitations and the recommended host behaviour).
- [improvements.md](improvements.md) and [calibration.md](calibration.md): bugs and proposals found on `dev-2`; the
  same problems exist in the new chain unless fixed.
- Repository rules: `CLAUDE.md` in the repository root and the skills `pr-workflow`, `component-tests`,
  `hardware-test`, `config-validation`, `embedded-memory`, `breaking-changes`.
- The old branches v3–v8 and `dev-2` are the **source of working, hardware-tested code** for v3–v6 of the new chain.
  Take their code where it fits, but cut it to the new version's scope and keep the diff minimal.

## 3. Branches, repositories and the workflow of one version

### 3.1. Repositories

| Repository | Local path | Remotes | Base branch |
| --- | --- | --- | --- |
| code | `/home/novaki/Dev/git/github/NovakIRs/esphome` (+ worktrees next to it) | `origin` = `NovakIrs/esphome`, `upstream` = `esphome/esphome` | `upstream/dev` |
| documentation | `/home/novaki/Dev/git/github/NovakIRs/esphome-docs` (to be cloned, [§4](#4-before-the-first-version)) | `origin` = `NovakIrs/esphome-docs`, `upstream` = `esphome/esphome.io` | `upstream/next` |

`ld2410s-v2-general-improvements` already exists (created 5 Dec 2026 from `upstream/dev` `884448b9ff`, no upstream
tracking, not checked out, not pushed). The other branches are created when their version starts.

### 3.2. Workflow of one version

1. `git fetch upstream dev`. For v2 check that the branch still has no own commits; for vN create the branch from the
   finished v(N−1).
2. Make a worktree: `git worktree add ../esphome-<branch> <branch>` (outside the sandbox) and a venv in it
   (`python3 -m venv venv && venv/bin/pip install -e . -r requirements_test.txt -r requirements_dev.txt`), as for
   the old branches.
3. Implement commit by commit ([§1](#1-goal-and-rules) rules 1–3).
4. When all changes of the version are committed: the code review and the tests of
   [§3.5](#35-code-review-and-tests-before-the-pr), then the fixes, then the tests again on every commit
   (`git rebase -x '<tests>' upstream/dev` or the previous version), so each commit builds and passes.
5. Keep the PR size in mind: the old branches kept the code change (without tests) under ~1000 lines; a version that
   grows past that is split, after asking the user.
6. Flash the version branch and run the device test ([§10](#10-device-test-after-every-version)); a fix found there
   is a new commit, followed again by the tests of step 4 and the device test.
7. The documentation change in `esphome-docs` ([§3.4](#34-documentation)).
8. Report to the user with the test results; after the user's confirmation push the branch and the docs branch
   (`git push -u origin <branch>`, outside the sandbox) and open both PRs as drafts ([§11](#11-pull-requests)).
9. Only now include the version in `dev-2` ([§3.3](#33-dev-2)): rebuild, tests, flash, device test, force push (D16).
10. Update [§0 status of plan.md](plan.md), [../claude.md](../claude.md) §2 (branch table) and this file's
   [§13](#13-open-decisions); commit on `ld2410s-doc` with `docs(ld2410s): …` (Serbian description), only own files.

After a PR is open, changes go in **new commits** only (no rewriting of pushed history). A later branch that depends
on an open earlier one is rebased onto it when the earlier one changes; that force push needs the user's approval.

### 3.3. dev-2

`ld2410s-dev-2` is the branch the test device and Home Assistant use
(`github://NovakIrs/esphome@ld2410s-dev-2`). It stays and today holds the old v3–v8 features. The user decided
(6 Dec 2026) that **`dev-2` is rebuilt** after every version, so that after v6, the last version, it is practically the same as v6.

- **Once, before v2:** the `dev-2` worktree (`../esphome-ld2410s-dev-2`) has uncommitted work from 5 Dec 2026 that was
  tested on the device ([../claude.md](../claude.md) §8 point 3). Commit it on `dev-2` (title `[ld2410s] …`, ask the
  user first) and tag the result locally as `ld2410s-dev-2-old`. That tag is the source of the old features from now on.
- **After every version vN, once vN passed all checks (review, tests, device test) and is committed and pushed**
  (user, 6 Dec 2026, D16; not before, so a fix found on vN does not mean rebuilding `dev-2` twice): reset `dev-2` to vN, then add **one** commit `[ld2410s] Add the features not yet in the
  version branches` that ports onto vN the old features the new chain does not have yet (taken from
  `ld2410s-dev-2-old`, adapted to vN's code). Each version shrinks that commit; after v6 it should be empty
  (`git diff ld2410s-v6-manual-calibration ld2410s-dev-2`). The old sensors that are dropped (energy of the last
  second, `energy_min`, `energy_max`, `energy_delta`) are not ported; they disappear from `dev-2` at its first
  rebuild. The Home Assistant "Gates" table uses them (rows highest of the last second, change, max, min): at that
  rebuild remove those rows with `ha-dashboard-gates.py`, with a backup, and tell the user (user, 6 Dec 2026;
  [../claude.md](../claude.md) §7).
- 6 Dec 2026, before D16: `dev-2` was rebuilt locally on v2 (`160543f6bb`, not pushed; HA "Gates" table already
  updated). A presence hold bug found in that device test was fixed on v2 (`4445b1a944`), so `dev-2` is rebuilt again
  once v2 is pushed. HA's own `/config/esphome/…/ld2410s-dev-2.yaml` still lists the dropped sensors and must lose
  them before HA builds the rebuilt `dev-2`.
- Run the unit, integration and build tests on `dev-2`, flash it and run the device test
  ([§10](#10-device-test-after-every-version)).
- Rebuilding needs a force push of `dev-2` (`git push --force-with-lease origin ld2410s-dev-2`). The user approved
  the rebuild; still say in the report to the user that `dev-2` was force-pushed and to which commit.
- The device is flashed from a **local** configuration with `dev-2`'s worktree ([../claude.md](../claude.md) §6),
  not from the HA add-on. HA uses `github://…@ld2410s-dev-2`, so it follows only after the push.

### 3.4. Documentation

- One docs branch per version, with the same name as the code branch, in the `esphome-docs` clone. v2 starts from
  `upstream/next`; each later one builds on the previous docs branch, the same way as the code.
- Find the component page with `grep -ril ld2410s src/` (the page and the component index entry); when the page
  changes, check whether the index needs the same change (repository rule).
- Commits as in [§1](#1-goal-and-rules) rule 3, title `[ld2410s] …`.
- Build or at least lint the docs as the repository's README describes before the push.

### 3.5. Code review and tests before the PR

After all changes of the version are committed, review the whole version (`git diff <base>..<branch>`) with all of
these, then run the tests (`script/cpp_unit_test.py ld2410s`, `pytest tests/integration/test_uart_mock_ld2410s.py`,
`script/test_build_components -e compile -c ld2410s`, `prek run --files <changed files>`, `script/clang-tidy` on the
component files):

| Mechanism | How | Looks for |
| --- | --- | --- |
| `code-review` skill (repository) | Skill tool | the repository's conventions, memory rules, tests, breaking changes |
| `silent-failure-review` skill (repository) | Skill tool | early returns, swallowed errors, ignored results, unsafe assumptions |
| `pr-review-toolkit:review-pr` | Skill tool | project rules, silent failures, test coverage, comments, type design (several agents) |
| `ponytail:ponytail-review` | Skill tool | correctness and safety, load, risky code without a test, lines that are not needed |
| `/code-review` (built in) | only the user can start it: skipped unless the user types it | correctness bugs |
| static checks | `prek run --files …`, `script/clang-tidy` on the component files | format, lint, clang-tidy |

Fix the real findings in the commit they belong to (or in a separate commit if it is a separate logical unit) and run
the tests again. Report the findings and what was done with them to the user in the version's report. The device
test ([§10](#10-device-test-after-every-version)) does not replace the review.

## 4. Before the first version

Do these once, in this order.

1. Commit the uncommitted `dev-2` work and tag it ([§3.3](#33-dev-2)). Done 6 Dec 2026: `259fa7f0bf`, tag
   `ld2410s-dev-2-old`, checked on the device.
2. **Delete the old branches v3–v8 locally and on `origin`** (approved by the user on 6 Dec 2026; `dev-2` stays).
   They have no PRs. Their uncommitted worktree changes were generated from `dev-2` and are in it after step 1:
   - worktrees `../esphome-ld2410s-v3-fw-check`, `-v4-factory-reset`, `-v5-auto-calibration`, `-v6-standard-mode`,
     `-v7-manual-calibration`, `-v8-limits`: `git worktree remove <path>` (outside the sandbox; check `git status` in
     each first, uncommitted work there is listed in [../claude.md](../claude.md) §8 point 3 and is lost otherwise);
   - local branches `ld2410s-v3-fw-check` … `ld2410s-v8-limits` and `ld2410s_v1`: `git branch -D`;
   - remote branches on `origin`: `git push origin --delete <branch>`.
   Done 6 Dec 2026. Only v3 was in the history of `dev-2` and the tag; v4–v8 and the local `ld2410s_v1` are kept as
   local tags `archive/<branch>` (not pushed), so their code stays available as a source.
3. The tools `doc/ld2410s/tools/branch/split.py`, `regen.sh`, `test-branches.sh` and `msg/` belong to the old model
   (branches generated from `dev-2`). Leave them in place; do not use them for the new chain.
4. **Documentation repository:**
   ```bash
   git clone git@github.com:NovakIrs/esphome-docs.git /home/novaki/Dev/git/github/NovakIRs/esphome-docs
   ```
   ```bash
   git -C /home/novaki/Dev/git/github/NovakIRs/esphome-docs remote add upstream git@github.com:esphome/esphome.io.git
   ```
   ```bash
   git -C /home/novaki/Dev/git/github/NovakIRs/esphome-docs fetch upstream
   ```
   Done 6 Dec 2026; the component page is `src/content/docs/components/sensor/ld2410s.mdx`.
   Create the docs branches from `upstream/next`, never from the fork's `current` or `next`. Nothing depends on the
   fork's own `current` and `next` (they are behind upstream and stay as they are); a PR compares the docs branch
   with `esphome/esphome.io` `next`.
5. `gh` 2.106.1 is installed in `~/.local/bin/gh` (6 Dec 2026; that folder is not on `PATH`, call it with the full
   path). Before the first PR the user must log in once: `~/.local/bin/gh auth login`. Check with
   `~/.local/bin/gh auth status`; without a login use compare links ([§11](#11-pull-requests)).
6. Hardware: the radar stays on the logger's UART pins for now; the user moves it later
   ([§12](#12-separating-the-radar-uart-from-the-logger-on-the-esp32)). Until then, flash only over OTA and expect
   that an ESP reset can lock the radar up (power it off and on).

## 5. Version v2: general improvements

Branch `ld2410s-v2-general-improvements`, on `upstream/dev`. Paths below are in `esphome/components/ld2410s/`;
line numbers are from `884448b9ff`. The firmware facts come from [ld2410s.md](ld2410s.md).

Suggested commits (one each, in this order):

### 5.1. Write the nearest gate before the farthest gate

- **Problem:** `PARAMETER_KEYS` (`ld2410s.cpp:36`) sends the farthest gate (`0x05`) before the nearest gate (`0x0A`).
  The module checks each of the two against the **current** value of the other and silently moves the farthest gate
  when it would not be above the nearest one. A range that gets smaller ends wrong: from 8–12 to 2–6 gives 2–9
  (checked on the device).
- **Fix:** send `0x0A` before `0x05` in the write; keep the order of the read answer handling consistent (the read
  answers in key order, so `Parameter` and `PARAMETER_KEYS` must still match one to one; the simplest is to swap the
  two enum values and both tables). Update `tests/components/ld2410s/ld2410s_parameter_write.cpp` and the expected
  frames in `tests/integration/test_uart_mock_ld2410s.py` (`_parameters_write_tx`).

### 5.2. Refuse a distance range whose nearest gate is not below the farthest gate

- In `set_parameter()` (`ld2410s.cpp:126`), when a change to `min_distance` or `max_distance` would give
  nearest ≥ farthest, refuse it with a warning in the log and republish the stored value, so HA does not show a value
  the module will not keep.
- After a successful write, read the parameters back (`0x71`) in the same configuration session
  (`WRITE_SEQUENCE` = `0xFF`, `0x70`, `0x71`, `0xFE`), so the entities show what the module stored.

### 5.3. Number ranges the module accepts

`number.py` today:

| Number | Today | Module ([ld2410s.md §2.6](ld2410s.md#26-configuration-parameters)) | New |
| --- | --- | --- | --- |
| `max_distance` | 0–11.2 m | farthest gate 1–16 | 0.7–11.2 m |
| `min_distance` | 0–11.2 m | nearest gate 0–15 | 0–10.5 m |
| `no_delay` | 1–120 s | 10–120 s (Hi-Link) | 10–120 s |
| frequencies | 0.5–8 Hz | 0.5–8 Hz | unchanged |

Changing a number's range is visible to users (an old value outside it): check with the `breaking-changes` skill
whether it needs a note in the PR description; a value outside the new range read from the module is still shown.

### 5.4. Check the ratio of the two reporting frequencies

- In presence the module measures once every `status / distance` wake-ups (integer division). A distance reporting
  frequency above the status reporting frequency makes the ratio 0 and presence is held for hours; a status frequency
  that is not a whole multiple of the distance frequency makes the hold shorter than the no-presence time.
- In `set_parameter()` refuse a change that breaks "distance ≤ status and status is a whole multiple of distance"
  (the values are tenths of a hertz, so this is an integer check), with a warning and the old value republished.

### 5.5. Wait for the module before the first command after boot

- `loop()` starts the init sequence on its first pass (`ld2410s.cpp:102–104`). When the ESP and the radar get power
  together, the module is deaf for the first 3 s, both tries fail and init waits 15 s (`REINIT_PAUSE_MS`).
- Start the first init only after the first data frame from the module or 3.5 s after boot, whichever comes first
  (one timestamp from `setup()`, or a `set_timeout` with a `static constexpr uint32_t` id).
- An ESP restart without a module restart is not affected: the module is already sending frames.

### 5.6. Treat an unrequested acknowledgement of `0xFF` as a wake-up

- When the module sleeps, the frame that wakes it is lost and the module answers with an acknowledgement of
  `0xFF` instead. After a module restart the first configuration session also ends after its first acknowledgement,
  and the next command gets such a wake-up acknowledgement.
- Today such an acknowledgement is logged as unexpected and the command waits for its 300 ms timeout
  (`handle_command_ack_`, `ld2410s.cpp:306–310`). Change: an acknowledgement of `0xFF` while another command is
  awaited means "the module woke up": resend the awaited command after the usual 110 ms+ pause (use
  `COMMAND_GAP_MS`) without counting it as a timeout.
- Test it in the integration test with the uart mock (a scenario that answers a command with the `0xFF`
  acknowledgement once) and in a C++ unit test if the existing tests make that easy.

### 5.7. Write parameters only when they change, and merge quick changes

- Every write erases 7 flash pages in the module (rated 100 000 cycles), also when nothing changed.
- `set_parameter()`: if the value equals the stored one, do nothing.
- Start the write about 1 s after the last change (one `set_timeout` with a `static constexpr uint32_t` id that a new
  change replaces), so dragging a slider or several changes in a row give one write.
- The checks of [§5.2](#52-refuse-a-distance-range-whose-nearest-gate-is-not-below-the-farthest-gate) and
  [§5.4](#54-check-the-ratio-of-the-two-reporting-frequencies) run at once on every change, against the values stored
  so far (D12); the warning says which value must change first (e.g. lower the distance frequency before the status
  frequency).

### 5.8. Report a module that does not come back

- Today, after 5 s without data or two missed acknowledgements, init starts again every 15 s for ever, with one
  warning each time. A locked-up module (no watchdog in it) recovers only when its power is switched off.
- After a few failed inits in a row (e.g. 4, ≈ 1 min), log one `ESP_LOGE` that the module does not answer and its
  power must be switched off, and set `status_set_error()`; clear it at the next successful init. Keep trying.
- Text the module prints on its UART when it stops (`========= Error State =========`, `PY32_SPI_…`, `Error: …`)
  arrives outside any frame. Recognise it and log one `ESP_LOGE` naming the text, so the user sees why the module went
  quiet instead of only dropped frames (user, 6 Dec 2026: this belongs in v2). Keep it small: match the start of the
  text among the bytes the frame reader throws away, log once per stop, and let the restart logic above handle the
  rest. Integration test: the mock sends the error text, the log shows the error once. Only if the frame reader
  really cannot do it without much code, leave it for a later version and say so in the PR.
- No power-switch option in this version (it would be a new feature with new hardware).

### 5.9. Firmware check

Taken from the old `ld2410s-v3-fw-check` (`82cd6093c0`), cut down to this rule from the user: **on firmware other than
1.1.1 the component only passes on the reports**; it reads the firmware version and nothing else, and writes nothing.

- The init sequence always reads the version (also without the version text sensor), as in the old v3.
- When the version is not 1.1.1: skip the parameter read, refuse every parameter write (`set_parameter()` returns
  false with a warning), leave the numbers and the select without a value, log one warning with the version found.
  The init still ends with the output mode command and `0xFE`.
- "Not 1.1.1" means **any version other than exactly 1.1.1**, older or newer (user, 5 Dec 2026). 1.1.1 is the
  latest firmware known (29 Nov 2026); a newer one must be analysed before the component trusts it.
- Tests: integration test with a mock that reports another version (no `0x71` sent, no write accepted).

### 5.10. Documentation (`esphome-docs`)

On the component page:

- the valid ranges of the numbers ([§5.3](#53-number-ranges-the-module-accepts)) and that the nearest gate must be
  below the farthest gate;
- the rule for the two reporting frequencies ([§5.4](#54-check-the-ratio-of-the-two-reporting-frequencies)) and what
  each one does (how often a report arrives, how often a real measurement is made in presence);
- that settings are stored in the module's flash, so they should not be changed from an automation in a loop;
- that "no presence" comes `no_delay` plus about 6 s after the last movement: when the hold time ends, the module first
  runs its own absence check (factory length about 6 s) before it reports that nobody is there
  ([ld2410s.md §2.4](ld2410s.md#24-detection-states));
- that firmware other than 1.1.1 gives presence and distance only;
- **mandatory, as a warning box:** the radar must not share the UART pins of the logger or of the USB bridge. On the
  ESP32 the logger uses UART0 (GPIO1/GPIO3) at 115 200 baud, the radar's own speed; the boot messages after every
  ESP reset and a USB upload then reach the radar's receive input as one long burst, which can lock the radar up
  until its power is switched off. Give the radar its own UART (on the ESP32 e.g. GPIO16/GPIO17), with a YAML
  example ([§12](#12-separating-the-radar-uart-from-the-logger-on-the-esp32)); `logger: baud_rate: 0` alone does not
  stop the boot messages;
- nothing in front of the radar closer than about 0.7 m; a module that stops answering needs its power switched off.

### 5.11. Keep presence through a configuration session

- Every configuration session the component starts ends with `0xFE`, which sends the module's detection back to
  state 0; the module then reports "no presence" until it confirms presence again (≈ 0.5–1 s with movement, up to
  ≈ 6 s or more with a still person). Automations see a short drop (user's decision, 6 Dec 2026: mask it).
- If the target was present when the component started the session, keep `has_target` (and the last distance) after
  `0xFE` until the first frame with state 2 or 3, or until a timeout (e.g. 10 s, a `static constexpr`), whichever
  comes first; on the timeout publish the module's state. Do not mask anything when presence was off, nor for
  sessions the component did not start (a wake-up by noise).
- Applies to every session: parameter writes in v2, the factory reset, calibration and threshold writes later.
- Test: integration test with the uart mock (presence on, parameter write, state 0 frames, then state 2) and on the
  device (person in front of the radar, change a number, `has_target` must not drop).
- The docs then say only that a settings change restarts the module's detection, without the drop.

### 5.12. Keep the pause before leaving configuration mode after a rejected write

- When the module rejects the parameter write (`handle_command_ack_`, `ld2410s.cpp:312–318`), the component sends
  `0xFE` at once, inside the 100 ms after an acknowledgement in which the module handles no bytes
  ([ld2410s.md §4.1.3](ld2410s.md#413-timing)), so the `0xFE` is probably lost. The init 300 ms later still starts
  with `0xFF` and ends with its own `0xFE`, so nothing breaks, but leaving configuration mode depends on chance.
- Send that `0xFE` only after `COMMAND_GAP_MS` (for example a short sequence `0xFE` followed by the init sequence, or
  the init started with the gap and its last `0xFE` doing the job; pick the smaller change). The path after two missed
  acknowledgements already waits at least 300 ms and stays as it is.
- Test: unit test that no frame is written within `COMMAND_GAP_MS` of the rejecting acknowledgement (user, 6 Dec 2026).

## 6. Version v3: factory reset

Branch `ld2410s-v3-factory-reset`, on v2. Source: old `ld2410s-v4-factory-reset` and `dev-2`
(`USE_LD2410S_FACTORY_RESET`).

- A `button: factory_reset` that writes **every parameter the module itself sets when its settings flash is empty**
  (after a firmware update): all 14 parameter words `0x00`–`0x0D` except the state lock, with the factory values from
  [ld2410s.md §5](ld2410s.md#5-factory-defaults), and **all four** threshold sets (trigger `0x72`, confirm `0x74`,
  hold `0x76`, still `0x78`), in one configuration session, nearest gate before farthest gate, then read everything
  back. The old v4 wrote only the six documented parameters; extend it (90 B frame, still under the module's 108 B
  limit).
- Only on firmware 1.1.1 (v2 firmware check).
- **Calibration status report**: the module's calibration progress report (type 3) as
  `sensor: calibration_progress` (%) and `binary_sensor: calibration_running`, as in `dev-2`. The calibration itself
  comes in v4; here only receiving and publishing the report (a calibration started from Hi-Link's tool is visible).
- Respect the module rules: no command while a calibration runs and for ≥ 5 s after 100 %; the module restarts at the
  end and the next configuration session must start with `0xFF` again (v2 [§5.6](#56-treat-an-unrequested-acknowledgement-of-0xff-as-a-wake-up)).
- Docs: the button, what it restores, that it wears the flash once per press, the two calibration entities.

## 7. Version v4: automatic calibration

Branch `ld2410s-v4-auto-calibration`, on v3. Source: old `ld2410s-v5-auto-calibration` and `dev-2`
(`USE_LD2410S_CALIBRATION`), with the bugs listed in [calibration.md §3.2](calibration.md#32-esphome-component-dev-2-dc9a86271d)
fixed.

- `button: auto_calibration` with `trigger_factor`, `hold_factor` and `scan_time`. The calibration command `0x0009`
  recomputes **all four** threshold sets (threshold = highest energy seen during the scan + factor), but it carries
  only the trigger and hold factors; the confirm factor (`0x04`) and the still factor (`0x09`) are the module's stored
  parameters (factory 2 and 1 dB). They are **not** exposed and not written (user, 6 Dec 2026).
- After calibration the module restarts: run the **whole init** again (parameters, thresholds when v6 exists, output
  mode), not only a threshold read; the first session after the restart needs the wake-up handling of v2.
- Docs: how and when to calibrate (empty room, duration), that the module restarts and reports nothing for ~3 s.

## 8. Version v5: standard mode

Branch `ld2410s-v5-standard-mode`, on v4. Source: old `ld2410s-v6-standard-mode` and `dev-2`
(`USE_LD2410S_STANDARD_OUTPUT`), **cut down** to the user's scope: the plain energy of each gate as the module
reports it, the detection state and the target gate.

- `switch: standard_output` (output mode `0x7A`), restored after an ESP restart.
- `sensor: gate_0 … gate_15: energy` (user, 6 Dec 2026; in `dev-2-old` this behaviour is the `energy_frame` key,
  and `energy` there is the dropped maximum of the last second): the energy of each **new** frame on the module's own
  threshold scale, `dB = 20·log10(v / 100 + 0.001)`, whole dB, as `energy_frame` in `ld2410s-dev-2-old` does it: a frame identical to
  the previous one (the module repeats the last frame between measurements in presence) is not a new reading and is
  skipped, and a gate with 0 dB (raw 0: the signal was cancelled out, e.g. the first frame after a state change) is
  not published (user, 6 Dec 2026).
- `sensor: detection_state` and `text_sensor: detection_state`: the module's state 0 clear, 1 presence check,
  2 presence, 3 absence check (minimal and standard frames both carry it), as in `ld2410s-dev-2-old`.
- `sensor: target_gate`: the gate of the detected target from the standard frame (0 counts as gate 0 only in
  states 2 and 3), `unknown` without standard output, as in `ld2410s-dev-2-old`.
- No maximum, minimum or delta of the energy (dropped, D9).
- **Module restart:** the module returns to minimal output after every restart (calibration, power dip). If
  `standard_output` is on and minimal frames arrive after init, run init again (it sends the output mode).
- Docs: the switch, the energy sensors, the scale and how to compare them with the thresholds.

## 9. Version v6: manual calibration

Branch `ld2410s-v6-manual-calibration`, on v5. Source: old `ld2410s-v7-manual-calibration` and `dev-2`
(`USE_LD2410S_THRESHOLDS`, `USE_LD2410S_THRESHOLD_NUMBERS`).

- Per-gate numbers for **all four** threshold sets: trigger (`0x72`/`0x73`), confirm (`0x74`/`0x75`), hold
  (`0x76`/`0x77`), still (`0x78`/`0x79`, gates 0–7 matter). YAML keys (user, 6 Dec 2026):
  `trigger_threshold`, `confirm_threshold`, `hold_threshold`, `still_threshold`
  ([calibration.md §6.2](calibration.md#62-names-for-0x74-and-0x78)).
- Read the four sets at init; write only the changed gates of the changed sets, merged over ~1 s as in v2
  [§5.7](#57-write-parameters-only-when-they-change-and-merge-quick-changes); never more than 108 B in one frame.
- After automatic calibration (v4) read the thresholds back.
- The undocumented wake-up range extension (`0x01`, gates looked at beyond the farthest gate while
  the room is empty, factory 4) as `number: wake_up_range_extension` in this version, since it tunes false wake-ups
  together with the trigger thresholds.
- Docs: what each set does (wake-up, confirmation, hold, still person), units, valid range, flash wear.

## 10. Device test after every version

Device `esp32-829d5c` ([../claude.md](../claude.md) §6), local configuration in
`doc/ld2410s/tools/work/ha-config/esphome/` (not committed), build with the venv of the worktree, **OTA only**
(`doc/ld2410s/tools/ota-upload.sh` or `esphome run <cfg> --device 192.168.11.186`, outside the sandbox). Logger level
VERY_VERBOSE for `ld2410s` during the test, then back.

Test the **version branch** first (configuration with `github://`-free local source of that worktree), then `dev-2`
after its rebuild, which comes only after the version branch is pushed (D16). For each, record in the report to the user:

1. OTA succeeds; boot log: `Setup done`, firmware version, parameters read (`Parameters: gates …`).
2. Settings: every number and select read back equals the module's value (compare with a `0x71` read in the VV log);
   change each one, check the frame in the VV log (`> …`), the acknowledgement, the read-back, and the value after an
   ESP restart. For v2 in particular: shrinking range 8–12 → 2–6 ends as 2–6; nearest ≥ farthest refused; the
   frequency ratio refused; equal value writes nothing; three quick changes give one write.
3. Measurement: with nobody in front of the radar and with a person moving and sitting still: presence on/off times,
   distance, the VV frames (states 0–3).
4. Restarts: ESP restart (init after the first frame, no 15 s wait), radar power off and on with the ESP running
   (needs the user), ESP and radar power on together (v2 [§5.5](#55-wait-for-the-module-before-the-first-command-after-boot)).
5. Faults: radar TX/RX disconnected for > 5 s (warning, then error after the set number of inits, recovery after
   reconnecting); a wake-up acknowledgement path seen in the VV log.
6. Version-specific checks from the version's section (factory reset values read back, calibration end and init,
   standard output after a radar restart, thresholds written and read back, energy statistics).
7. Use the `hardware-test` skill's report format; the results go into the PR as a comment, not into the description.

Test everything that needs no hands on the hardware (user, 6 Dec 2026); the steps that need the user (radar power off
and on, ESP and radar powered together, TX/RX disconnected) are listed in the report as not checked unless the user
offers to do them. Report the results to the user and wait for the confirmation before the push.

## 11. Pull requests

- Code PR to `esphome/esphome` `dev`, from `NovakIrs:<branch>`, title `[ld2410s] <summary>`, the repository's
  `.github/PULL_REQUEST_TEMPLATE.md` filled in completely (no section removed), the docs PR linked, the breaking
  changes (if any) with a migration note. A version whose earlier version is not merged yet says so at the top
  ("Depends on #…; only the last N commits are new").
- Docs PR to `esphome/esphome.io` `next`, from `NovakIrs:<branch>`, linking the code PR.
- Open both **as drafts**. Without `gh`, give the user the compare links and the prepared title and body (in a file
  under the scratchpad or `doc/ld2410s/tools/work/`), e.g.
  `https://github.com/esphome/esphome/compare/dev...NovakIrs:esphome:ld2410s-v2-general-improvements?expand=1`.
- The user switches each PR to ready for review by hand.
- Do not mention people with `@` in PR texts or comments; no internal labels; no AI attribution.
- The device test results as a comment on the code PR.

## 12. Separating the radar UART from the logger on the ESP32

The user moves the radar later (6 Dec 2026); the warning in the documentation is mandatory from v2 on.

Today the radar is on GPIO1 (TX) and GPIO3 (RX), the pins of UART0, which the logger and the USB bridge use at the
same 115 200 baud. Effects:

- the boot ROM and the bootloader print on GPIO1 at 115 200 after every ESP reset, and a USB upload sends esptool
  traffic there: that is a long burst without pauses into the radar's RX, which can overflow its 128 B buffer and lock
  it up until its power is switched off (this fits "after USB flashing the radar does not respond until power is
  switched off");
- the serial log is unusable (logs only through the API or the web server).

The ESP32 has three UARTs; give the radar its own:

1. Rewire (user): radar TX (OT1) → **GPIO16**, radar RX → **GPIO17**, GND, 3V3. GPIO16/17 are free on the esp32dev
   board with an ESP32-WROOM module (on WROVER modules they belong to the PSRAM; there use e.g. GPIO25/26 or 32/33).
2. YAML:
   ```yaml
   uart:
     id: uart_bus
     tx_pin: GPIO17
     rx_pin: GPIO16
     baud_rate: 115200
   ```
   The logger stays on UART0 (default) and its log becomes usable over USB again.
3. If rewiring is not possible: `logger: baud_rate: 0` stops the logger's own output on GPIO1, but not the boot ROM
   output, so the lock-up risk at every ESP reset stays.

## 13. Open decisions

| # | Question | Status |
| --- | --- | --- |
| D1 | Firmware check | decided 5 Dec 2026: everything except exactly 1.1.1 gets reports only |
| D2 | Short "no presence" after each configuration session | decided 6 Dec 2026: masked in v2 ([§5.11](#511-keep-presence-through-a-configuration-session)) |
| D3 | How versions get into `dev-2` | decided 6 Dec 2026: rebuilt after every version, equal to v6 at the end ([§3.3](#33-dev-2)) |
| D4 | Confirm and still calibration factors in v4 | decided 6 Dec 2026: not exposed, not written |
| D5 | v5 energy | decided 6 Dec 2026: `energy_frame`, each new frame, repeats and 0 dB skipped |
| D6 | v6 keys | decided 6 Dec 2026: `trigger_threshold`, `confirm_threshold`, `hold_threshold`, `still_threshold`, plus `wake_up_range_extension` in v6 |
| D7 | "Max in 1 s" | decided 6 Dec 2026, then dropped the same day with D9 |
| D9 | Extra sensors from `dev-2-old` | decided 6 Dec 2026: `detection_state` and `target_gate` in v5; `energy_delta`, max in 1 s, `energy_min`, `energy_max` dropped |
| D10 | v7 | decided 6 Dec 2026: no v7; its content moved to v5, v6 is the last version |
| D11 | v5 energy key | decided 6 Dec 2026: `energy` |
| D8 | Version numbering | decided: v2–v6 without gaps |
| D12 | When the range and frequency checks run, with writes merged over ~1 s | decided 6 Dec 2026: at once on every change, against the stored values; the log says which value to change first |
| D13 | Code review and tests | decided 6 Dec 2026: once per version, after all its changes and before the PR ([§3.5](#35-code-review-and-tests-before-the-pr)) |
| D14 | Device test steps that need the user | decided 6 Dec 2026: everything else is tested; those steps are reported as not checked |
| D15 | HA "Gates" table at the first `dev-2` rebuild | decided 6 Dec 2026: remove the dropped rows with a backup |
| D16 | When `dev-2` is rebuilt on vN | decided 6 Dec 2026: only after vN passed all checks and is committed and pushed ([§3.3](#33-dev-2)) |
