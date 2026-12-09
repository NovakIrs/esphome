# ld2410s — plan of versions, branches and pull requests

Status: 6 Dec 2026. Written by the planning session; the **development session** follows it. This file is the complete
instruction for that session: read it, then the documents in [§2](#2-read-first), then continue from the next step in
[§0](#0-status). Ask the user when something here is unclear or contradicts the code; do not guess.

Links and file paths in this plan are relative to this file (`doc/ld2410s/`); shell commands run from the repository
root.

Contents:

- [0. Status](#0-status)
  - [0.1. Review of 6 Dec 2026](#01-review-of-6-dec-2026)
  - [0.2. Copilot review of 8 Dec 2026](#02-copilot-review-of-8-dec-2026)
  - [0.3. Copilot review of the docs PRs, 8 Dec 2026](#03-copilot-review-of-the-docs-prs-8-dec-2026)
- [1. Goal and rules](#1-goal-and-rules)
- [2. Read first](#2-read-first)
- [3. Workflow of one version](#3-workflow-of-one-version)
- [4. Device test](#4-device-test)
- [5. Pull requests](#5-pull-requests)
- [6. dev-2](#6-dev-2)
- [7. Versions](#7-versions)
  - [7.1. v3: general improvements](#71-v3-general-improvements)
  - [7.2. v4: factory reset](#72-v4-factory-reset)
  - [7.3. v5: automatic calibration](#73-v5-automatic-calibration)
  - [7.4. v6: standard mode](#74-v6-standard-mode)
  - [7.5. v7: manual calibration](#75-v7-manual-calibration)
  - [7.6. v8: absence check length, serial number, confirm and still factors](#76-v8-absence-check-length-serial-number-confirm-and-still-factors)
  - [7.7. v9: engineering report and state lock](#77-v9-engineering-report-and-state-lock)
- [8. Decisions](#8-decisions)
- [9. For later consideration](#9-for-later-consideration)
  - [9.1. Power switch for a locked-up module](#91-power-switch-for-a-locked-up-module)
  - [9.2. After the chain is merged](#92-after-the-chain-is-merged)
  - [9.3. Legacy firmware 1.0.1 and 1.1.0](#93-legacy-firmware-101-and-110)
- [Appendix A. Separating the radar UART from the logger on the ESP32](#appendix-a-separating-the-radar-uart-from-the-logger-on-the-esp32)
- [Appendix B. One-time setup done on 6 Dec 2026](#appendix-b-one-time-setup-done-on-6-dec-2026)

## 0. Status

Checked on 8 Dec 2026. v1 and v2 are the component's PRs already merged into `esphome/esphome` `dev`, so the new
chain starts at v3 and runs to v9 without gaps. v9 also depends on
[#23868](https://github.com/esphome/esphome/pull/23868) `[const] Move CONF_OUTPUT_MODE to the shared constants`
(branch `const-output-mode`, on `upstream/dev` `884448b9ff`, merged into `dev` on 7 Dec 2026 as `20529b44fc`, first release 2027.1), which is shared code and therefore its own PR
([§8](#8-decisions) D22); it has its own row before v9 in the table below and in the version table of every PR
description.

On 7 Dec 2026 upstream [#23915](https://github.com/esphome/esphome/pull/23915) (`4306ed5f55`, derived sub entity
setters) changed the component's `sensor.py`, `text_sensor.py` and `select.py`: v5–v9 got merge conflicts and the
`esphome` bot turned v5 back into a draft (v6–v9 were drafts already). ld2410s Dev merges `upstream/dev` up the chain
and moves the new entities to the derived setters; v3 and v4 merge without conflicts. Done 7 Dec 2026 (also upstream
[#23931](https://github.com/esphome/esphome/pull/23931), which renamed `target_binary_sensor_` to
`has_target_binary_sensor_`), and on 8 Dec 2026 the firmware rule of [§7.1.9](#719-firmware-check) (Copilot review
of v3) was merged up the chain. On 8 Dec 2026 `upstream/dev` `e9a0584480` was merged up the chain (it brings
[#23999](https://github.com/esphome/esphome/pull/23999), the fix of the `SdSpi.WarningFromAnotherTaskIsSetByLoop` unit test
that failed CI on v4–v9, and the squashed [#23868](https://github.com/esphome/esphome/pull/23868)); all heads below
pushed, CI green on every PR (8 Dec 2026, 15:16).

| Version | Branch | Builds on | Content | Code PR | Docs PR | State |
| --- | --- | --- | --- | --- | --- | --- |
| v1 | tag `archive/ld2410s_v1` (branch deleted locally) | — | "Add HLK-LD2410S presence radar component" | [esphome/esphome#10452](https://github.com/esphome/esphome/pull/10452) | — | merged 12 Oct 2026 |
| v2 | `ld2410s` (on `origin`) | v1 | "Add the distance sensor, firmware version and common parameters (Part 2)" | [esphome/esphome#8486](https://github.com/esphome/esphome/pull/8486) | — | merged 13 Oct 2026 |
| v3 | `ld2410s-v3-general-improvements` | `upstream/dev` (`884448b9ff`) | bug fixes, robustness, firmware check | [#23853](https://github.com/esphome/esphome/pull/23853), head `d3e5ebdb65` (Copilot reviews of 7 and 8 Dec 2026 answered, [§0.2](#02-copilot-review-of-8-dec-2026)) | [esphome.io#8374](https://github.com/esphome/esphome.io/pull/8374) | open, ready for review |
| v4 | `ld2410s-v4-factory-reset` | v3 | factory reset of all parameters and all four threshold sets | [#23855](https://github.com/esphome/esphome/pull/23855) | [esphome.io#8376](https://github.com/esphome/esphome.io/pull/8376) | open, ready for review; head `4dd03e6f0c` |
| v5 | `ld2410s-v5-auto-calibration` | v4 | automatic calibration (`0x0009`) and its status report | [#23856](https://github.com/esphome/esphome/pull/23856) | [esphome.io#8377](https://github.com/esphome/esphome.io/pull/8377) | open, ready for review; head `bbfac469d6` |
| v6 | `ld2410s-v6-standard-mode` | v5 | standard output: the plain energy of each gate as the module reports it, detection state, target gate | [#23857](https://github.com/esphome/esphome/pull/23857) (`too-big` until earlier versions merge) | [esphome.io#8378](https://github.com/esphome/esphome.io/pull/8378) | open, ready for review; head `288f23dd4f`; unit 79 |
| v7 | `ld2410s-v7-manual-calibration` | v6 | manual calibration: all four threshold sets per gate | [#23858](https://github.com/esphome/esphome/pull/23858) (`too-big` until earlier versions merge) | [esphome.io#8379](https://github.com/esphome/esphome.io/pull/8379) | open, ready for review; head `f137b1dbf1`; unit 87; device test done except the two checks that need the user (§7.5) |
| v8 | `ld2410s-v8-absence-check` | v7 | absence check length, serial number, confirm and still calibration factors | [#23859](https://github.com/esphome/esphome/pull/23859) (`too-big` until earlier versions merge) | [esphome.io#8380](https://github.com/esphome/esphome.io/pull/8380) | open, ready for review; head `7307f175a7`; unit 92; device test done except what needs an empty room |
| v9 const | `const-output-mode` | `upstream/dev` (`884448b9ff`), not the chain | `CONF_OUTPUT_MODE` moved to `esphome/components/const` (shared code, D22), needed by v9 | [#23868](https://github.com/esphome/esphome/pull/23868) | — (not needed) | merged 7 Dec 2026 (`20529b44fc` in `dev`), not in 2026.12.0b2; first release 2027.1 |
| v9 | `ld2410s-v9-engineering` | v8 + v9 const | engineering report (output mode select, hold and absence check sensors), state lock test actions | [#23860](https://github.com/esphome/esphome/pull/23860) (`too-big` until earlier versions merge) | [esphome.io#8381](https://github.com/esphome/esphome.io/pull/8381) | open, ready for review; head `4b43c62ea2` (includes [#23868](https://github.com/esphome/esphome/pull/23868)); unit 96, integration 4/4, build 4/4, clang-tidy clean; device test done except what needs an empty room |

The v3 branch was first named `ld2410s-v2-general-improvements` with PRs #23852 and esphome.io#8373; the rename
(6 Dec 2026) closed both, and they were replaced by #23853 and esphome.io#8374 with the same commits and text (the old
ones got a comment pointing to the new ones).

**dev-2:** rebuilt on v9 and force-pushed (6 Dec 2026, last rebuild): `449374cd06`, identical to v9; no commit with
old features is left. After the review fixes of 6 Dec 2026 it was fast-forwarded (normal push) to v9's head
`cc782d3f33`. Since 7 Dec 2026 it has one commit of its own, `c5002e0e7d`: the select falls back to a local
`CONF_OUTPUT_MODE` on ESPHome without [#23868](https://github.com/esphome/esphome/pull/23868), so Home Assistant's
build works until that PR is released; v9 is merged into it, not fast-forwarded (head `a669ffc2dc`). Home Assistant's `radar/ld2410s-dev-2.yaml` was replaced by a configuration for v9 (backup
`tools/work/ha-backup/20261206-145010-ha-ld2410s-dev-2-yaml`). Tag `ld2410s-dev-2-old` = `259fa7f0bf` keeps the old
features. From now on `dev-2` follows fixes to the chain (it equals the last version).

**Next step:** all versions v3–v9 are pushed with their PRs, all code and docs PRs ready for review (8 Dec 2026), CI
green, no open review threads; v9 const is merged. No maintainer has reviewed yet; v6–v9 carry `too-big` until the
earlier versions merge. Review goes
one version at a time ([§5.1](#51-opening-the-prs)): when a PR is merged, merge `upstream/dev` into the next branch,
check the size and mark it ready; answer new review comments by [§5.2](#52-review-comments-and-fixes-to-earlier-prs).
Copilot re-reviews cannot be requested from this account (GitHub refuses the request); new Copilot reviews come only
when GitHub starts them. Open device checks that need the user: v7 (energy after a calibration with standard output
on, the confirm and still threshold check), v8 and v9 (the parts that need an empty room).

### 0.1. Review of 6 Dec 2026

The esphbot (Kōan) reviews and CI runs of 6 Dec 2026 (15:15–15:28 UTC) were handled by
[§5.2](#52-review-comments-and-fixes-to-earlier-prs). Every fix has a unit test that fails without it; the branches
were then merged forward (v4 → v5, v4 → v6 directly, v6 → v7 → v8 → v9), pushed normally, and `dev-2` followed v9.
One reply per code PR was posted (texts in `tools/work/pr/reply-<PR>.md`, all in
`tools/work/pr/review-replies-2026-12-06.md`).

| PR | Finding | Result |
| --- | --- | --- |
| v4 #23855 | (requested change) after three rejected factory reset attempts the factory values stayed shown and every later change was refused | fixed `e7b93de65a`: the init's read is skipped only before the first attempt |
| v4 #23855 | a change made after the press is dropped when an attempt is rejected | explained: intended, logged as a warning |
| v4 #23855 | session state spread over several flags | explained: a state enum would touch every later PR under review |
| v6–v9 | CI clang-tidy: unused time update in a unit test | fixed `86eff19daf` (v6), `05c361ca37` (v9) |
| v9 #23860 | CI ci-custom: `CONF_OUTPUT_MODE` defined in three components | fixed by [#23868](https://github.com/esphome/esphome/pull/23868) (`d3e3069069`) merged into v9, and `fb1de5bd36` |
| v7 #23858 | a refused threshold change did not republish | fixed `a3125772b7`: shows unknown |
| v8 #23859 | serial number bytes not checked to be printable | fixed `03ae13f4ba`: ends at the first byte outside 0x20..0x7E; same commit: comments on the 1.03 s unit and the read in every init |
| v9 #23860 | a lock did not end a running presence hold | fixed `cc782d3f33` |
| v3 #23853 | version read in every init; stale distance after the hold | explained |
| v5 #23856 | `USE_LD2410S_CALIBRATION` always defined; `has_target` stale during a scan | explained; define removal for later ([§9.2](#92-after-the-chain-is-merged)), docs to say `has_target` keeps its state |
| v6 #23857 | unlimited re-init on minimal frames; `detection_state` during the hold | explained |
| v7 #23858 | thresholds not in `dump_config`; two sessions for two kinds of change | explained |
| v8 #23859 | serial number pulls in the parameter code; read-back values outside the number ranges | explained |
| v9 #23860 | engineering frames parsed on any firmware | explained; docs to say the layout is checked only on 1.1.1 |

Checks after the fixes: unit tests v4 56, v5 70, v6 75, v7 81, v8 86, v9 89; v9 integration 4/4, builds 4/4,
clang-tidy (ESP32 IDF, with the test file) clean. Not tested on the device.

Done 8 Dec 2026: the docs PRs say that `version` and `serial_number` are read each time the module is set up (v3 and
v8), that `has_target` keeps its last state during a calibration (v5), and that the engineering layout was checked
only on firmware 1.1.1 (v9); the v9 description lists #23868 under "Depends on".

### 0.2. Copilot review of 8 Dec 2026

Copilot reviewed v5–v9 after they were marked ready; 20 threads, all answered and resolved on 8 Dec 2026. CI on
v4–v9 fails only on the upstream test `SdSpi.WarningFromAnotherTaskIsSetByLoop`, which fails on a clean `dev` too
(explained in a comment on each PR; reminder to report it upstream if not fixed).

| PR | Finding | Result |
| --- | --- | --- |
| v3 (seen on v9) | `no_delay` minimum raised from 1 to 10 s breaks automations | fixed `8f3fbcba08`: 1 s again, firmware 1.1.1 keeps lower values; docs of v3–v9 and the v3 PR body updated |
| v5 | two `auto_calibration` buttons share the factors of the last one | fixed `930122411a`: factors passed with the press |
| v5 | presence hold ends during the scan | fixed `930122411a`: no end during the scan, runs again from its end |
| v5 | 10 s silence ends the scan | answered, kept |
| v5 | `scan_time` set by `on_boot` above priority 600 | answered, kept |
| v6–v9 | output mode session does not build without settings entities | fixed `f9064895a8`, new build test `test-standard` |
| v6, v8 | switch restore skipped after a calibration, overwrites `on_boot` | fixed `f9064895a8`: restored in `setup()` |
| v6, v9 | mode change during the init lost | fixed `f9064895a8` |
| v7, v9 | repeated zero energy never unknown | fixed `f9064895a8`: repeats skipped in state 2 only |
| v7 | threshold change after a factory reset press dropped; change written after a bad read | fixed `5f1a6999bd` |
| v9 | `lock_state` lambda outside 0–3 | fixed `57dcb89231` |
| v9 | energy RAM in a timer-only config; unlock during a lock | answered, kept |

The v5 fix reached v6 by cherry-pick (`ec123d71bc`), since v6 holds copies of the v5 commits (D23).

### 0.3. Copilot review of the docs PRs, 8 Dec 2026

Copilot reviewed the docs PRs esphome.io#8374–#8381; 11 threads, all fixed, answered and resolved on 8 Dec 2026
(commits of 14:41 UTC on every docs branch):

- the `uart:` example block removed on v3–v9; the pages link the UART component instead;
- the factory reset text names every parameter it restores and says one press writes the flash five times;
- behaviour on firmware other than 1.1.1; `serial_number` needs firmware 1.1.1;
- the output mode at start follows the switch or select; state 2 during the absence check; `lock_state`.

Docs heads after the fixes: #8374 `53b47ffc0`, #8376 `a5f23c339`, #8377 `382a69dd1`, #8378 `69f299c1d`,
#8379 `2f572d691`, #8380 `4ad5d4eeb`, #8381 `9351677e6`; CI green on all of them (8 Dec 2026, 15:56), no open threads.

## 1. Goal and rules

The ld2410s component in upstream ESPHome is extended in seven versions, v3–v9 ([§0](#0-status)). Each version is
**one branch and one pull request** to `esphome/esphome`, accompanied by **one pull request** to `esphome/esphome.io`.

Rules (from the user, 5–6 Dec 2026):

1. **Each version builds on the previous one** and its change is **minimal** compared with that version: only what
   the version needs, no unrelated clean-ups. Shared code a later version needs is added in that later version.
2. **One commit per logical unit** of change (a bug fix, a robustness change, a test, a documentation part).
   **The code review with the mechanisms of [§3.3](#33-code-review-and-tests) and all tests run once, after all
   changes of the version and before its PR.** Their fixes go into the commit they belong to while the branch is not
   pushed, or into a new commit; a finding left unfixed is listed in the report to the user with the reason. Each
   commit must still build and pass the tests at that point.
3. **Commit messages** (English, project rule): title `[ld2410s] <what was done>` up to 72 characters, a blank line,
   then why and the details. **Never** mention Claude, AI, assistants or `Co-Authored-By`, and **never** internal
   labels (K2, L1, R6, F1, E1, D3, O4, p5 …): describe the behaviour instead ("write the nearest gate before the
   farthest gate"). The same applies to PR texts, PR comments and code comments; do not mention people with `@` in
   them either.
4. **Every finished version is tested in detail on the device** ([§4](#4-device-test)) before its push and PR.
5. **The finished versions are included in `ld2410s-dev-2`** ([§6](#6-dev-2)) after v7, v8 and v9, only once they
   passed all checks and are committed and pushed.
6. After the user confirms the version works, the development session pushes the branch and opens the PRs
   ([§5.1](#51-opening-the-prs)).
7. Commit and push only as this plan says or when the user asks. **A force push only with the user's approval**; the
   user has approved the force push of every `dev-2` rebuild ([§6](#6-dev-2)).
   **Pushing to an open PR follows ESPHome's rules** (user, 6 Dec 2026): once a PR is open, and above all once its
   review has started (any review or review comment, also from Copilot or a bot), its branch only gets **new
   commits**: no rebase, amend, squash, fixup or force push, so reviewers see what changed since their review and
   their comments stay on the right lines. A later branch takes the changes of an earlier one by a **merge**, not a
   rebase: `git merge --no-commit <earlier branch>`, then `git checkout <tested commit> -- .` so the tree equals the
   tested one, then commit. A branch is brought up to date with `dev` the same way, by merging `upstream/dev`.
   ESPHome squash-merges every PR, so the extra commits and merge commits never reach `dev`. A force push is left only
   for branches without an open PR (`dev-2`, a branch before its first push), with the user's approval.
8. **Each version also takes the improvements planned after the firmware analysis that concern its own features**:
   the proposals in [improvements.md](improvements.md), the host rules and recommended host behaviour in
   [ld2410s.md §4.4](ld2410s.md#44-firmware-limitations-the-host-must-respect), the calibration recommendations in
   [calibration.md §4](calibration.md#4-recommendations) and the restore rules in
   [ld2410s.md §5.2](ld2410s.md#52-how-to-restore-them). Only improvements, and only those of the version's
   features; anything that belongs to a later version waits for it. Before starting a version, check these sources
   against its section of this plan and add what is missing.
9. **Text sent outside the machine** (PR titles and descriptions, PR comments, replies to review comments) is shown to
   the user first, exactly as it will be posted, and sent only after the user confirms (company rule).

## 2. Read first

- [../claude.md](../claude.md): user, working rules, test device, HA, tools, pitfalls (§9 is important: sandbox,
  push, `.git/worktrees`).
- [ld2410s.md](ld2410s.md): the module reference. §2.6 (parameters and valid ranges), §4.1.3–4.1.4 (timing,
  configuration mode, wake-up), §4.4 (firmware limitations and the recommended host behaviour).
- [improvements.md](improvements.md) and [calibration.md](calibration.md) §3.2: the labels of the bugs and proposals
  found on `dev-2` (K, R, F, E) with the version of this plan that takes each one; their content is in the version
  sections here. What no version takes is listed in improvements.md §2.
- Repository rules: `CLAUDE.md` in the repository root and the skills `pr-workflow`, `component-tests`,
  `hardware-test`, `config-validation`, `embedded-memory`, `breaking-changes`.
- The local tags `archive/ld2410s-v4-factory-reset` … `archive/ld2410s-v8-limits` (the old branches, old numbering)
  and `ld2410s-dev-2-old` are the **source of working, hardware-tested code** for the new chain. Take their code where
  it fits, but cut it to the new version's scope and keep the diff minimal.

## 3. Workflow of one version

### 3.1. Repositories

| Repository | Local path | Remotes | Base branch |
| --- | --- | --- | --- |
| code | `/home/novaki/Dev/git/github/NovakIRs/esphome` (+ worktrees next to it) | `origin` = `NovakIrs/esphome`, `upstream` = `esphome/esphome` | `upstream/dev` |
| documentation | `/home/novaki/Dev/git/github/NovakIRs/esphome-docs` | `origin` = `NovakIrs/esphome-docs`, `upstream` = `esphome/esphome.io` | `upstream/next` |

Worktrees of the code repository, next to it: `../esphome-ld2410s-v2-general-improvements` (v3, old folder name),
`../esphome-ld2410s-v4-factory-reset`, `../esphome-ld2410s-v5-auto-calibration`, `../esphome-ld2410s-v6-standard-mode`,
`../esphome-ld2410s-v7-manual-calibration`, `../esphome-ld2410s-dev-2`.

`gh` 2.106 is in `~/.local/bin/gh` (not on `PATH`, call it with the full path) and logged in; the system
`/usr/bin/gh` 2.46 fails on `gh pr edit`.

The tools `tools/branch/split.py`, `regen.sh`, `test-branches.sh` and `msg/` belong to the old model (branches
generated from `dev-2`). Leave them in place; do not use them for the new chain.

### 3.2. Steps

1. **Check the earlier PRs** before every new PR: read the state of every PR of the chain that is not yet merged
   upstream and handle what was asked, as [§5.2](#52-review-comments-and-fixes-to-earlier-prs) says. If a change was
   asked for anywhere, the new version waits until it is done.
2. `git fetch upstream dev`; create the branch of vN from the finished v(N−1) (v3 was created from `upstream/dev`).
3. Make a worktree: `git worktree add ../esphome-<branch> <branch>` (outside the sandbox) and a venv in it
   (`python3 -m venv venv && venv/bin/pip install -e . -r requirements_test.txt -r requirements_dev.txt`).
4. Implement commit by commit ([§1](#1-goal-and-rules) rules 1–3).
5. When all changes of the version are committed: the code review and the tests of
   [§3.3](#33-code-review-and-tests), then the fixes, then the tests again on every commit
   (`git rebase -x '<tests>' <previous version>`), so each commit builds and passes; only before the branch's first
   push, never once its PR is open ([§1](#1-goal-and-rules) rule 7).
6. Keep the PR size in mind: the code change outside `tests/` stays under ~1000 lines (the bots label a larger PR
   `too-big` and it is not reviewed); a version that grows past that is split, after asking the user.
7. Flash the version branch and run the device test ([§4](#4-device-test)); a fix found there is a new commit,
   followed again by the tests of step 5 and the device test.
8. The documentation change in `esphome-docs` ([§3.4](#34-documentation)).
9. Report to the user with the test results; after the user's confirmation push the branch and the docs branch
   (`git push -u origin <branch>`, outside the sandbox) and open both PRs ([§5.1](#51-opening-the-prs)).
10. After v7, v8 and v9 only: include the version in `dev-2` ([§6](#6-dev-2)).
11. Update [../claude.md](../claude.md) §2 (branch table) and this file's [§0](#0-status) and
    [§8](#8-decisions); commit on `ld2410s-doc` with `docs(ld2410s): …` (Serbian description), only own files.

After a PR is open, changes go in **new commits** only (no rewriting of pushed history). A later branch that depends
on an open earlier one takes the earlier one's changes by a merge, not a rebase
([§1](#1-goal-and-rules) rule 7, [§5.2](#52-review-comments-and-fixes-to-earlier-prs)).

### 3.3. Code review and tests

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
test ([§4](#4-device-test)) does not replace the review.

Test files (from the old plan of 30 Nov 2026): `tests/components/ld2410s/common.yaml` gets the entities of the
version's features; `common-bare.yaml` keeps only `has_target` of ld2410s plus `template` entities of the platforms
the version adds (`button`, `switch`, `sensor` …), to show that other components' entities do not pull in ld2410s
code; build platforms esp32-idf, esp8266-ard, rp2040-ard and test-bare esp8266-ard; no existing test file is deleted.

### 3.4. Documentation

- One docs branch per version, with the same name as the code branch, in the `esphome-docs` clone. v3 starts from
  `upstream/next`; each later one builds on the previous docs branch, the same way as the code. Never start from the
  fork's own `current` or `next` (they are behind upstream and stay as they are); a PR compares the docs branch with
  `esphome/esphome.io` `next`.
- The component page is `src/content/docs/components/sensor/ld2410s.mdx`; `grep -ril ld2410s src/` also finds the
  component index entry. When the page changes, check whether the index needs the same change (repository rule).
- Commits as in [§1](#1-goal-and-rules) rule 3.
- Build or at least lint the docs as the repository's README describes before the push.

### 3.5. Shared code from `dev-2`

`ld2410s-dev-2-old` already has the pattern the later versions need; each version takes only the part it uses
([§1](#1-goal-and-rules) rule 1):

- A request bit mask `uint8_t pending_` (`enum class Pending : uint8_t`, one bit per kind of work: parameters,
  thresholds, calibration, output mode) generalises `parameters_dirty_`. `loop()` starts the lowest set bit's
  sequence when no sequence runs and init is done (`__builtin_ctz`, the pattern of `dfrobot_sen0609`), keeping the
  pause after the last acknowledgement; `restart_init_()` clears all requests.
- One PROGMEM sequence per kind of work: parameters `FF 70 FE`, thresholds `FF 72 74 76 78 FE` (only the changed sets,
  v7), calibration `FF 09 FE` (v5), output mode `FF 7A FE` (v6), factory reset `FF 70 72 74 76 78 FE` (v4).
- A refused write of `0x70`–`0x78` ends the session and reads the values back, as v3 does for `0x70`.
- `CMD_FRAME_MAX_SIZE` grows to the longest frame, one 16-gate threshold-set write:
  4 + 2 + 2 + 16 × 6 + 4 = 108 B (v4, [§7.2](#72-v4-factory-reset)).
- Thresholds are stored as `uint8_t` dB per set and gate with a "known" flag; a read value above a byte leaves the set
  unknown and its writes refused, as `handle_parameters_()` does; one PROGMEM table `{read command, write command}`
  per set, so reading, writing and publishing go through one loop.

## 4. Device test

Device `esp32-829d5c` ([../claude.md](../claude.md) §6), local configuration in `tools/work/ha-config/esphome/`
(not committed), build with the venv of the worktree, **OTA only** (`doc/ld2410s/tools/ota-upload.sh` or
`esphome run <cfg> --device 192.168.11.186`, outside the sandbox). The radar is still on the logger's UART pins
([Appendix A](#appendix-a-separating-the-radar-uart-from-the-logger-on-the-esp32)): until the user moves it, an ESP
reset can lock the radar up (its power must then be switched off and on). Logger level VERY_VERBOSE for `ld2410s`
during the test, then back.

Test the **version branch** (a local configuration whose `external_components` source is that worktree's path); from
v7 on also `dev-2` after its rebuild ([§6](#6-dev-2)). For each, record in the report to the user:

1. OTA succeeds; boot log: `Setup done`, firmware version, parameters read (`Parameters: gates …`).
2. Settings: every number and select read back equals the module's value (compare with a `0x71` read in the VV log);
   change each one, check the frame in the VV log (`> …`), the acknowledgement, the read-back, and the value after an
   ESP restart. For v3 in particular: shrinking range 8–12 → 2–6 ends as 2–6; nearest ≥ farthest refused; the
   frequency ratio refused; equal value writes nothing; three quick changes give one write.
3. Measurement: with nobody in front of the radar and with a person moving and sitting still: presence on/off times,
   distance, the VV frames (states 0–3).
4. Restarts: ESP restart (init after the first frame, no 15 s wait), radar power off and on with the ESP running
   (needs the user), ESP and radar power on together
   ([§7.1.5](#715-wait-for-the-module-before-the-first-command-after-boot)).
5. Faults: radar TX/RX disconnected for > 5 s (warning, then error after the set number of inits, recovery after
   reconnecting); a wake-up acknowledgement path seen in the VV log.
6. Version-specific checks from the version's section (factory reset values read back, calibration end and init,
   standard output after a radar restart, per-gate energy, `unknown` after zero frames, `detection_state`,
   `target_gate`, thresholds written and read back).
7. Use the `hardware-test` skill's report format; the results go into the code PR as a comment, not into the
   description.

Test everything that needs no hands on the hardware; the steps that need the user (radar power off and on, ESP and
radar powered together, TX/RX disconnected) are listed in the report as not checked unless the user offers to do
them. Report the results to the user and wait for the confirmation before the push.

## 5. Pull requests

### 5.1. Opening the PRs

- Code PR to `esphome/esphome` `dev`, from `NovakIrs:<branch>`, title `[ld2410s] <summary>`, the repository's
  `.github/PULL_REQUEST_TEMPLATE.md` filled in completely (no section removed), the docs PR linked, the breaking
  changes (if any) with a migration note. A version whose earlier version is not merged yet says so at the top
  ("Depends on #…; only the last N commits are new").
- Docs PR to `esphome/esphome.io` `next`, from `NovakIrs:<branch>`, linking the code PR. Its description lists every
  changed document as a GitHub link to the file on the branch
  (`https://github.com/NovakIrs/esphome-docs/blob/<branch>/<path>`); keep the list current when later commits change
  other files.
- Open both **as drafts** (`~/.local/bin/gh pr create --draft`); the user switches each PR to ready for review by
  hand.
- **Review one version at a time** (user, 6 Dec 2026): a PR goes to ready for review only after the PR of the version
  before it is merged into upstream `dev`. Reason: a PR shows the whole branch against `dev`, so a later version
  carries every earlier one and from v6 on goes over the 1000-line limit of the `too-big` label (6 Dec 2026, code
  without tests, net against `dev`: v3 185, v4 368, v5 702, v6 1029, v7 1346). Until then the PR stays a draft, with
  "Depends on #…; only the last N commits are new" at the top. Once the earlier PR is merged, merge `upstream/dev`
  into the branch, no rebase ([§1](#1-goal-and-rules) rule 7; the earlier commits drop out of the diff), check the
  size again, update the description, and tell the user it can go to review. Without a working `gh`, give the user the compare links and the prepared title and body (in a file under the
  scratchpad or `tools/work/`), e.g.
  `https://github.com/esphome/esphome/compare/dev...NovakIrs:esphome:ld2410s-v4-factory-reset?expand=1`.
- Titles, descriptions and comments are shown to the user before they are posted ([§1](#1-goal-and-rules) rule 9)
  and follow rule 3 (no internal labels, no AI attribution, no `@` mentions).
- The device test results go on the code PR as a comment ([§4](#4-device-test) item 7).
- Labels the bots set: `too-big` when the change outside `tests/` is over 1000 lines ([§3.2](#32-steps) step 6);
  `needs-docs` without a linked esphome.io PR; `needs-tests` without changes in `tests/`.
- ESPHome asks not to force-push a PR once its review has started. A change to an earlier PR of the chain reaches the
  later open ones by a merge of the earlier branch, never a rebase ([§1](#1-goal-and-rules) rule 7).

### 5.2. Review comments and fixes to earlier PRs

This runs before every new PR ([§3.2](#32-steps) step 1) and whenever the user asks for it. Read every PR of the chain
that is not yet merged upstream (code PRs into `esphome/esphome` `dev`, docs PRs into `esphome/esphome.io`) with
`~/.local/bin/gh pr view`: review comments, requested changes, CI. Merged PRs are not checked or changed.

Every comment on a PR that is not merged yet, from people and from bots such as Copilot, is answered; none is left
open:

1. check it against the code of that branch and the firmware analysis; decide whether it is right and whether a
   change is worth it (a real fault, or a real gain for the user);
2. **fix** what is right and worth changing, in the earliest PR that needs it: a new commit on that version's branch
   with a test that fails without the fix, the checks of [§3.3](#33-code-review-and-tests), a device test when the
   behaviour changed; then **confirm the fix** in a reply to the comment (what was changed, the commit);
3. **explain** every comment that is not fixed: why it does not hold, or why the change is not worth it (facts from
   the code, the firmware analysis or a device test), in a reply to the comment;
4. show the user the exact text of every reply before it is posted ([§1](#1-goal-and-rules) rule 9); resolve a
   thread only after its reply is posted;
5. **bring every later version in line**, in order: merge the fixed branch into it (no rebase, no force push,
   [§1](#1-goal-and-rules) rule 7), tests on the merge, device test where the behaviour changed, a normal push, the
   "Depends on" text and the chain list ([§5.4](#54-chain-of-versions-in-every-open-pr)); from v7 on also `dev-2`,
   which has no PR and is rebuilt and force-pushed ([§6](#6-dev-2)), or fast-forwarded with a normal push when it
   equals the last version. v6 holds its own copies of the v5 commits (it was rebased before its first push), so a fix
   to v4 is merged into v6 directly; merging v5 into v6 conflicts ([§8](#8-decisions) D23);
6. update the PR description where the fixes change what it says (counts of tests, behaviour).

Only then go on with the new version. Report to the user what was asked and what was changed.

### 5.3. What the code PR description shows

Decided after esphome/esphome#21121; each item only where it tells the reviewer something real, never as a form to
fill in:

1. what each new test drives and which cases and boundaries it covers;
2. that the tests catch the fault: run against the previous version (or `dev`) they fail, with the fix they pass
   (counts), when the change is a fix and such a run is possible;
3. the commit of `dev` (or of the previous version) the checks ran on;
4. the checks run, with their result (unit tests, integration tests, builds, clang-tidy, clang-format, ruff,
   `script/ci-custom.py`, `prek`);
5. what was not run, said plainly;
6. one line that the device test results are in a comment on the PR (the repository rule keeps them out of the
   description).

Only facts from runs of this session or the development session's report.

### 5.4. Chain of versions in every open PR

The description of each open code PR and docs PR ends with a list of all versions v1–v9 (version, one-line content,
link to its PR or "not opened yet", state: draft / ready for review / merged), with the version of that PR in
**bold**; v1 and v2 are the merged PRs of [§0](#0-status). When a PR of the chain is opened, changes state or is
merged, update the list in every PR of the chain that is still open (`~/.local/bin/gh pr edit --body-file`); a merged
PR is no longer edited. Keep the repository template complete; the list goes after its last section.

### 5.5. Reporting the PRs to the user

Each time a version's PRs are opened, or reopened, or get new commits, give the user:

- the link to the code PR and to the docs PR;
- the link to the changed LD2410S documentation page: the Netlify preview of the docs PR
  (`https://deploy-preview-<docs PR>--esphome.netlify.app/components/sensor/ld2410s/`, from the Netlify bot comment)
  and the file on the branch
  (`https://github.com/NovakIrs/esphome-docs/blob/<branch>/src/content/docs/components/sensor/ld2410s.mdx`);
- the number of changed lines: code PR added / removed in total, and split into component code and tests
  (`git diff --shortstat <previous version>...<branch> -- . ':!tests'` and `-- tests`), and docs PR added / removed
  (`~/.local/bin/gh pr view <n> --json additions,deletions`).

## 6. dev-2

`ld2410s-dev-2` is the branch the test device and Home Assistant use (`github://NovakIrs/esphome@ld2410s-dev-2`). It
stays and is rebuilt on the new chain, so that after v9, the last version, it is identical to v9.

- **State:** rebuilt on v9 and force-pushed on 6 Dec 2026 (`449374cd06`, identical to v9; before that on v7,
  `bc1debec29`); after the review fixes of the same day fast-forwarded to `cc782d3f33`, still identical to v9. The earlier local
  rebuild on v3 (`160543f6bb`, never pushed) is dropped.
- **When:** only after v7, after v8 and after v9, each time once the version passed all checks (review, tests, device
  test) and is committed and pushed, so a fix found on it does not mean rebuilding `dev-2` twice. Not after every
  version: the old features would otherwise be ported several times (decided 6 Dec 2026).
- **How:** reset `dev-2` to vN, then add **one** commit `[ld2410s] Add the features not yet in the version branches`
  that ports onto vN the old features the new chain does not have yet (taken from `ld2410s-dev-2-old`, adapted to
  vN's code). After v7 and v8 that commit holds what the later versions will add; after v9 it is empty
  (`git diff ld2410s-v8-absence-check ld2410s-dev-2`).
- **Dropped sensors:** the energy of the last second, `energy_min`, `energy_max` and `energy_delta` are not ported.
  The Home Assistant "Gates" table is already updated (their rows, highest of the last second, change, max, min,
  removed with `tools/ha-dashboard-gates.py`, with a backup); the device's `dev-2` build still has those sensors until
  the v7 rebuild. HA's own `/config/esphome/…/ld2410s-dev-2.yaml` still lists them and must lose them before HA builds
  the rebuilt `dev-2`; tell the user ([../claude.md](../claude.md) §7).
- Run the unit, integration and build tests on `dev-2`, flash it and run the device test ([§4](#4-device-test)).
- Rebuilding needs a force push (`git push --force-with-lease origin ld2410s-dev-2`), approved by the user
  ([§1](#1-goal-and-rules) rule 7); still say in the report that `dev-2` was force-pushed and to which commit.
- The device is flashed from a **local** configuration with `dev-2`'s worktree ([../claude.md](../claude.md) §6),
  not from the HA add-on. HA follows only after the push.
- Fixes to earlier PRs ([§5.2](#52-review-comments-and-fixes-to-earlier-prs)) go into `dev-2` only from v7 on.

## 7. Versions

One subsection per version, in the order they are built; each builds on the one before ([§1](#1-goal-and-rules)
rule 1).

### 7.1. v3: general improvements

Status: implemented in [#23853](https://github.com/esphome/esphome/pull/23853) (docs esphome.io#8374), open; this
section is kept as reference.

Branch `ld2410s-v3-general-improvements`, on `upstream/dev`. Paths below are in `esphome/components/ld2410s/` of the
code repository; line numbers are from `884448b9ff`. The firmware facts come from [ld2410s.md](ld2410s.md).

Suggested commits (one each, in this order):

#### 7.1.1. Write the nearest gate before the farthest gate

- **Problem:** `PARAMETER_KEYS` (`ld2410s.cpp:36`) sends the farthest gate (`0x05`) before the nearest gate (`0x0A`).
  The module checks each of the two against the **current** value of the other and silently moves the farthest gate
  when it would not be above the nearest one. A range that gets smaller ends wrong: from 8–12 to 2–6 gives 2–9
  (checked on the device).
- **Fix:** send `0x0A` before `0x05` in the write; keep the order of the read answer handling consistent (the read
  answers in key order, so `Parameter` and `PARAMETER_KEYS` must still match one to one; the simplest is to swap the
  two enum values and both tables). Update `tests/components/ld2410s/ld2410s_parameter_write.cpp` and the expected
  frames in `tests/integration/test_uart_mock_ld2410s.py` (`_parameters_write_tx`).

#### 7.1.2. Refuse a distance range whose nearest gate is not below the farthest gate

- In `set_parameter()` (`ld2410s.cpp:126`), when a change to `min_distance` or `max_distance` would give
  nearest ≥ farthest, refuse it with a warning in the log and republish the stored value, so HA does not show a value
  the module will not keep.
- After a successful write, read the parameters back (`0x71`) in the same configuration session
  (`WRITE_SEQUENCE` = `0xFF`, `0x70`, `0x71`, `0xFE`), so the entities show what the module stored.

#### 7.1.3. Number ranges the module accepts

`number.py` today:

| Number | Today | Module ([ld2410s.md §2.6](ld2410s.md#26-configuration-parameters)) | New |
| --- | --- | --- | --- |
| `max_distance` | 0–11.2 m | farthest gate 1–16 | 0.7–11.2 m |
| `min_distance` | 0–11.2 m | nearest gate 0–15 | 0–10.5 m |
| `no_delay` | 1–120 s | 10–120 s (Hi-Link) | 10–120 s |
| frequencies | 0.5–8 Hz | 0.5–8 Hz | unchanged |

Changing a number's range is visible to users (an old value outside it): check with the `breaking-changes` skill
whether it needs a note in the PR description; a value outside the new range read from the module is still shown.

#### 7.1.4. Check the ratio of the two reporting frequencies

- In presence the module measures once every `status / distance` wake-ups (integer division). A distance reporting
  frequency above the status reporting frequency makes the ratio 0 and presence is held for hours; a status frequency
  that is not a whole multiple of the distance frequency makes the hold shorter than the no-presence time.
- In `set_parameter()` refuse a change that breaks "distance ≤ status and status is a whole multiple of distance"
  (the values are tenths of a hertz, so this is an integer check), with a warning and the old value republished.

#### 7.1.5. Wait for the module before the first command after boot

- `loop()` starts the init sequence on its first pass (`ld2410s.cpp:102–104`). When the ESP and the radar get power
  together, the module is deaf for the first 3 s, both tries fail and init waits 15 s (`REINIT_PAUSE_MS`).
- Start the first init only after the first data frame from the module or 3.5 s after boot, whichever comes first
  (one timestamp from `setup()`, or a `set_timeout` with a `static constexpr uint32_t` id).
- An ESP restart without a module restart is not affected: the module is already sending frames.

#### 7.1.6. Treat an unrequested acknowledgement of `0xFF` as a wake-up

- When the module sleeps, the frame that wakes it is lost and the module answers with an acknowledgement of
  `0xFF` instead. After a module restart the first configuration session also ends after its first acknowledgement,
  and the next command gets such a wake-up acknowledgement.
- Today such an acknowledgement is logged as unexpected and the command waits for its 300 ms timeout
  (`handle_command_ack_`, `ld2410s.cpp:306–310`). Change: an acknowledgement of `0xFF` while another command is
  awaited means "the module woke up": resend the awaited command after the usual 110 ms+ pause (use
  `COMMAND_GAP_MS`) without counting it as a timeout.
- Test it in the integration test with the uart mock (a scenario that answers a command with the `0xFF`
  acknowledgement once) and in a C++ unit test if the existing tests make that easy.

#### 7.1.7. Write parameters only when they change, and merge quick changes

- Every write erases 7 flash pages in the module (rated 100 000 cycles), also when nothing changed.
- `set_parameter()`: if the value equals the stored one, do nothing.
- Start the write about 1 s after the last change (one `set_timeout` with a `static constexpr uint32_t` id that a new
  change replaces), so dragging a slider or several changes in a row give one write.
- The checks of [§7.1.2](#712-refuse-a-distance-range-whose-nearest-gate-is-not-below-the-farthest-gate) and
  [§7.1.4](#714-check-the-ratio-of-the-two-reporting-frequencies) run at once on every change, against the values
  stored so far (decided 6 Dec 2026); the warning says which value must change first (e.g. lower the distance
  frequency before the status frequency).

#### 7.1.8. Report a module that does not come back

- Today, after 5 s without data or two missed acknowledgements, init starts again every 15 s for ever, with one
  warning each time. A locked-up module (no watchdog in it) recovers only when its power is switched off.
- After a few failed inits in a row (e.g. 4, ≈ 1 min), log one `ESP_LOGE` that the module does not answer and its
  power must be switched off, and set `status_set_error()`; clear it at the next successful init. Keep trying.
- Text the module prints on its UART when it stops (`========= Error State =========`, `PY32_SPI_…`, `Error: …`)
  arrives outside any frame. Recognise it and log one `ESP_LOGE` naming the text, so the user sees why the module went
  quiet instead of only dropped frames (user: this belongs in v3). Keep it small: match the start of the text among
  the bytes the frame reader throws away, log once per stop, and let the restart logic above handle the rest.
  Integration test: the mock sends the error text, the log shows the error once. Only if the frame reader really
  cannot do it without much code, leave it for a later version and say so in the PR.
- No power-switch option in this version (it would be a new feature with new hardware;
  [§9.1](#91-power-switch-for-a-locked-up-module)).

#### 7.1.9. Firmware check

Taken from commit `82cd6093c0` (old `ld2410s-v3-fw-check`, in the history of `ld2410s-dev-2-old`), cut down to this
rule from the user (5 Dec 2026): **on firmware other than 1.1.1 the component only passes on the reports**; it reads
the firmware version and nothing else, and writes nothing.

- The init sequence always reads the version (also without the version text sensor), as in the old v3.
- When the version is not 1.1.1: after the version read send nothing but `0xFE` (leaving configuration mode), not
  even the output mode; refuse every parameter write (`set_parameter()` returns false with a warning), leave the
  numbers and the select without a value, log one warning with the version found. Older and newer firmware differ
  from 1.1.1 ([§9.3](#93-legacy-firmware-101-and-110)), so any other command can do harm (user, 7 Dec 2026, in reply
  to a Copilot review asking to read the version only with the version sensor; commit `82decb0f4b`).
- Every init clears the firmware check first, so a new init reads the version again before any other command. A
  version that cannot be read counts as not 1.1.1.
- Later versions keep the rule: v6 sends no output mode to other firmware, neither from the switch (select in v9)
  nor again when such a module keeps sending minimal frames (`665b3d9f28`); factory reset, calibration, thresholds,
  serial number and state lock are refused.
- "Not 1.1.1" means **any version other than exactly 1.1.1**, older or newer. 1.1.1 is the latest firmware known
  (29 Nov 2026); a newer one must be analysed before the component trusts it.
- Tests: integration test with a mock that reports another version (no `0x71` sent, no write accepted); unit test
  `OtherFirmwareOnlyPassesReports` (only `0xFF`, `0x00`, `0xFE` sent), and in v6 and v9
  `OtherFirmwareGetsNoOutputMode`.

#### 7.1.10. Keep presence through a configuration session

- Every configuration session the component starts ends with `0xFE`, which sends the module's detection back to
  state 0; the module then reports "no presence" until it confirms presence again (≈ 0.5–1 s with movement, up to
  ≈ 6 s or more with a still person). Automations see a short drop (user's decision, 6 Dec 2026: mask it).
- If the target was present when the component started the session, keep `has_target` (and the last distance) after
  `0xFE` until the first frame with state 2 or 3, or until a timeout (e.g. 10 s, a `static constexpr`), whichever
  comes first; on the timeout publish the module's state. Do not mask anything when presence was off, nor for
  sessions the component did not start (a wake-up by noise).
- Applies to every session: parameter writes in v3, the factory reset, calibration and threshold writes later.
- Test: integration test with the uart mock (presence on, parameter write, state 0 frames, then state 2) and on the
  device (person in front of the radar, change a number, `has_target` must not drop).
- The docs then say only that a settings change restarts the module's detection, without the drop.

#### 7.1.11. Keep the pause before leaving configuration mode after a rejected write

- When the module rejects the parameter write (`handle_command_ack_`, `ld2410s.cpp:312–318`), the component sends
  `0xFE` at once, inside the 100 ms after an acknowledgement in which the module handles no bytes
  ([ld2410s.md §4.1.3](ld2410s.md#413-timing)), so the `0xFE` is probably lost. The init 300 ms later still starts
  with `0xFF` and ends with its own `0xFE`, so nothing breaks, but leaving configuration mode depends on chance.
- Send that `0xFE` only after `COMMAND_GAP_MS` (for example a short sequence `0xFE` followed by the init sequence, or
  the init started with the gap and its last `0xFE` doing the job; pick the smaller change). The path after two missed
  acknowledgements already waits at least 300 ms and stays as it is.
- Test: unit test that no frame is written within `COMMAND_GAP_MS` of the rejecting acknowledgement.

#### 7.1.12. Documentation (`esphome-docs`)

On the component page:

- the valid ranges of the numbers ([§7.1.3](#713-number-ranges-the-module-accepts)) and that the nearest gate must be
  below the farthest gate;
- the rule for the two reporting frequencies ([§7.1.4](#714-check-the-ratio-of-the-two-reporting-frequencies)) and
  what each one does (how often a report arrives, how often a real measurement is made in presence);
- that settings are stored in the module's flash, so they should not be changed from an automation in a loop;
- that "no presence" comes `no_delay` plus about 6 s after the last movement: when the hold time ends, the module first
  runs its own absence check (factory length about 6 s) before it reports that nobody is there
  ([ld2410s.md §2.4](ld2410s.md#24-detection-states));
- that firmware other than 1.1.1 gives presence and distance only;
- **mandatory, as a warning box:** the radar must not share the UART pins of the logger or of the USB bridge. On the
  ESP32 the logger uses UART0 (GPIO1/GPIO3) at 115 200 baud, the radar's own speed; the boot messages after every
  ESP reset and a USB upload then reach the radar's receive input as one long burst, which can lock the radar up
  until its power is switched off. Give the radar its own UART (on the ESP32 e.g. GPIO16/GPIO17), with a YAML
  example ([Appendix A](#appendix-a-separating-the-radar-uart-from-the-logger-on-the-esp32)); `logger: baud_rate: 0`
  alone does not stop the boot messages;
- nothing in front of the radar closer than about 0.7 m; a module that stops answering needs its power switched off.

### 7.2. v4: factory reset

Status: implemented in [#23855](https://github.com/esphome/esphome/pull/23855) (docs esphome.io#8376), open; this
section is kept as reference.

Branch `ld2410s-v4-factory-reset`, on v3. Source: tag `archive/ld2410s-v4-factory-reset` and `ld2410s-dev-2-old`
(`USE_LD2410S_FACTORY_RESET`).

- A `button: factory_reset` that writes **every parameter the module itself sets when its settings flash is empty**
  (after a firmware update): all 14 parameter words `0x00`–`0x0D` except the state lock, with the factory values from
  [ld2410s.md §5](ld2410s.md#5-factory-defaults), and **all four** threshold sets (trigger `0x72`, confirm `0x74`,
  hold `0x76`, still `0x78`), in one configuration session, nearest gate before farthest gate, then read everything
  back. The old v4 wrote only the six documented parameters; extend it. The parameter frame is 90 B; the 16-gate
  threshold-set write (108 B) is the longest frame, so v4 sets `CMD_FRAME_MAX_SIZE` to 108
  ([§3.5](#35-shared-code-from-dev-2)).
- Only on firmware 1.1.1 (v3 firmware check, [§7.1.9](#719-firmware-check)).
- If the reset is interrupted (timeout, wake-up acknowledgement in the middle, rejected write), run it again from the
  start in a new session, not from the step that failed ([ld2410s.md §5.2](ld2410s.md#52-how-to-restore-them)).
- The comment of the command frame size says that 108 B (one threshold write) is the longest burst the module takes
  without a pause; longer bursts can lock it up (improvements R5,
  [ld2410s.md §4.4](ld2410s.md#44-firmware-limitations-the-host-must-respect)).
- No calibration in this version: starting it and its status report both come in v5.
- Docs: the button, what it restores, that it wears the flash once per press.

### 7.3. v5: automatic calibration

Status: implemented in [#23856](https://github.com/esphome/esphome/pull/23856) (docs esphome.io#8377), open; this
section is kept as reference.

Branch `ld2410s-v5-auto-calibration`, on v4. Source: tag `archive/ld2410s-v5-auto-calibration` and
`ld2410s-dev-2-old` (`USE_LD2410S_CALIBRATION`), with the bugs listed in
[calibration.md §3.2](calibration.md#32-esphome-component-dev-2-dc9a86271d) fixed. Of that list, v5 fixes E2
(factors 0–10, scan time 10–600 s), E3 (factor 0 allowed), E4 (below), E7 (comment) and E8 (a scan whose 100 % report
was lost is logged at info level, not as stopped at 99 %); E1 belongs to v6, E5 and E9 to v7, E6 to v4.

- `button: auto_calibration` with `trigger_factor` and `hold_factor` (the scan time comes from `number: scan_time`).
  The calibration command `0x0009` recomputes **all four** threshold sets (threshold = highest energy seen during the
  scan + factor), but it carries only the trigger and hold factors; the confirm factor (`0x04`) and the still factor
  (`0x09`) are the module's stored parameters (factory 2 and 1 dB). v5 does not expose or write them
  (decided 6 Dec 2026); v8 adds them as numbers ([§7.6](#76-v8-absence-check-length-serial-number-confirm-and-still-factors)).
- **Scan time as a `number`:** `number: scan_time`, 10–600 s, step 10 s, default 120 s, config category, value kept on
  the ESP across restarts. The calibration button sends the current value in its `0x0009` command; the button keeps
  only `trigger_factor` and `hold_factor` as YAML options. Changing the number writes nothing to the module (no flash
  wear); the module stores the scan time only when a calibration starts.
- Dashboard of the test device: [tools/ha-dashboard-gates.py](tools/ha-dashboard-gates.py) already puts the scan time
  tile with − / + buttons after the calibration progress, as soon as the entity exists in Home Assistant; after
  flashing v5 run it again (dry run, then `--apply`).
- **Calibration status report** (moved here from v4): the module's calibration progress report (type 3) as
  `sensor: calibration_progress` (%) and `binary_sensor: calibration_running`, as in `ld2410s-dev-2-old`; a
  calibration started from Hi-Link's tool is visible too.
- Respect the module rules: no command while a calibration runs and for ≥ 5 s after 100 %; the module restarts at the
  end and the next configuration session must start with `0xFF` again
  ([§7.1.6](#716-treat-an-unrequested-acknowledgement-of-0xff-as-a-wake-up)).
- **A scan already running when the ESP starts** (E4; [§1](#1-goal-and-rules) rule 8): an ESP restart or OTA during a
  scan must not stop it. Any byte sent to the module during the scan stops the radar, and the v3 start-up begins the
  init on the first frame. When the first frames are calibration reports, set the calibration state and send nothing
  until the scan ends (100 % + 5 s, or the module's restart), then run the whole init.
- After calibration the module restarts: run the **whole init** again (parameters, output mode; v7 adds the threshold
  read to init), not only a threshold read; the first session after the restart needs the wake-up handling of v3.
- Device test of v5, in addition to [§4](#4-device-test): a calibration to its end, with the whole init after the
  module's restart in the VV log (the first session after the restart drops out after its first acknowledgement and
  must be retried); an OTA in the middle of a scan, after which the scan goes on to 100 %; a settings change during a
  scan, which is refused or held until the end.
- Docs: how and when to calibrate (empty room, duration), that the module restarts and reports nothing for ~3 s, the
  two calibration entities, and the user advice of [calibration.md §4](calibration.md#4-recommendations): keep the
  factory factors unless detection is too sensitive and change them in steps of 1–3 dB, use 60–120 s, do not
  calibrate from an automation (each calibration wears the flash once), and expect far gates with no energy to get
  higher thresholds (40–41 dB + factor) than the factory ones, so check them afterwards.

### 7.4. v6: standard mode

Status: implemented in [#23857](https://github.com/esphome/esphome/pull/23857) (docs esphome.io#8378), open, ready for review.

Branch `ld2410s-v6-standard-mode`, on v5. Source: tag `archive/ld2410s-v6-standard-mode` and `ld2410s-dev-2-old`
(`USE_LD2410S_STANDARD_OUTPUT`), **cut down** to the user's scope: the plain energy of each gate as the module
reports it, the detection state and the target gate.

- `switch: standard_output` (output mode `0x7A`), restored after an ESP restart.
- `sensor: gate_0 … gate_15: energy`: the key is `energy`, with the behaviour of the `energy_frame` key in
  `ld2410s-dev-2-old` (where `energy` is the dropped maximum of the last second). It publishes the energy of each
  **new** frame on the module's own threshold scale, `dB = 20·log10(v / 100 + 0.001)`, whole dB: a frame identical
  to the previous one (the module repeats the last frame between measurements in presence) is not a new reading and
  is skipped, and a gate with 0 dB (raw 0: the signal was cancelled out, e.g. the first frame after a state change)
  is not published.
- **A gate whose energy stays at 0** (improvements K7): after 3 new frames in a row with raw 0 on a gate, publish
  `unknown` for that gate once; the next non-zero frame publishes a value again. A single zero frame (after a state
  change) still publishes nothing. One small per-gate counter, a `static constexpr` for the 3.
- **Locked states** ([ld2410s.md §4.4](ld2410s.md#44-firmware-limitations-the-host-must-respect) recommended host
  behaviour 5): a report whose state is `0x10`–`0x13` (the module was locked to a state for a test, e.g. from
  Hi-Link's tool) is taken as state 0–3 for presence, distance, detection state and energy, instead of being dropped
  as line noise; any other state above 3 is still dropped. Integration test with the uart mock: a locked frame
  publishes its state.
- `sensor: detection_state` and `text_sensor: detection_state`: the module's state 0 clear, 1 presence check,
  2 presence, 3 absence check (minimal and standard frames both carry it), as in `ld2410s-dev-2-old`.
- `sensor: target_gate`: the gate of the detected target from the standard frame (0 counts as gate 0 only in
  states 2 and 3), `unknown` without standard output, as in `ld2410s-dev-2-old`.
- No maximum, minimum or delta of the energy, and no maximum of the last second (dropped, 6 Dec 2026).
- **Module restart:** the module returns to minimal output after every restart (calibration, power dip). If
  `standard_output` is on and minimal frames still arrive more than about 2 s after the init sent the output mode
  (frames already on the way are not a restart), run init again (it sends the output mode). This also covers the
  end of a calibration (calibration.md E1, improvements K1/R6): check on the device that the energy sensors update
  again after a calibration with `standard_output` on.
- Docs: the switch, the energy sensors, the scale and how to compare them with the thresholds, and from the analysis
  ([ld2410s.md §2.3](ld2410s.md#23-energy-and-db), [§4.2.4](ld2410s.md#424-standard-report-type-1)): the energy is
  reported for all 16 gates, also outside the nearest–farthest range where it is not used for detection; in the
  absence check (state 3) it is a 16-frame average; a gate whose energy stays at 0 (a constant strong reflection,
  e.g. something closer than about 0.7 m) can never detect, and its sensor shows no new value; Hi-Link's `10·log10`
  formula is a different scale and does not match the thresholds.

### 7.5. v7: manual calibration

Status: implemented in [#23858](https://github.com/esphome/esphome/pull/23858) (docs esphome.io#8379), open, ready for review.
Device test done except two checks that need the user: the energy after a calibration with standard output on
(an empty room) and the confirm and still threshold check below (a person).

Branch `ld2410s-v7-manual-calibration`, on v6. Source: tag `archive/ld2410s-v7-manual-calibration` and
`ld2410s-dev-2-old` (`USE_LD2410S_THRESHOLDS`, `USE_LD2410S_THRESHOLD_NUMBERS`).

- Per-gate numbers for **all four** threshold sets: trigger (`0x72`/`0x73`), confirm (`0x74`/`0x75`), hold
  (`0x76`/`0x77`), still (`0x78`/`0x79`, gates 0–7 matter). YAML keys: `trigger_threshold`, `confirm_threshold`,
  `hold_threshold`, `still_threshold` ([calibration.md §6.2](calibration.md#62-names-for-0x74-and-0x78)). The module
  uses the still set only for gates 0–7, so only those gates get a still number
  ([ld2410s.md §2.5](ld2410s.md#25-thresholds)). All threshold numbers are in the config category, as in
  `ld2410s-dev-2-old`.
- **Number range** (calibration.md E9, ld2410s.md §4.4 L6): the module checks nothing, so the numbers keep the values
  valid; whole dB, and the range covers every value a calibration can give (at most about 93 dB + the largest factor
  of v5, 10 → 103 dB), so a calibrated threshold can always be shown and set back.
- Read the four sets at init; write only the changed gates of the changed sets, merged over ~1 s as in
  [§7.1.7](#717-write-parameters-only-when-they-change-and-merge-quick-changes); never more than 108 B in one frame.
- After automatic calibration (v5) and after the factory reset (v4) read **all four** sets back and publish them,
  since both change all four (calibration.md E5).
- The undocumented wake-up range extension (`0x01`, gates looked at beyond the farthest gate while the room is empty,
  factory 4) as `number: wake_up_range_extension` in this version, since it tunes false wake-ups together with the
  trigger thresholds. Range 0–16 gates ([ld2410s.md §2.6](ld2410s.md#26-configuration-parameters)), written like the
  other parameters of v3 (only on change, merged over ~1 s).
- Device check (improvements F1): a high confirm threshold on one gate keeps a movement on that gate from being
  confirmed (the `detection_state` of v6 goes 1 → 0 instead of 1 → 2), and a low still threshold keeps a person
  sitting still in presence; restore the values afterwards.
- Memory: 4 × 16 threshold numbers (still 8) are many entities; check the RAM and flash cost on the ESP8266 build
  (the memory impact comment of the CI on the PR) before the PR, and say it in the PR (calibration.md §5 item 8).
- Docs: what each set does (wake-up, confirmation, hold, still person), units, valid range, flash wear, and from the
  analysis ([ld2410s.md §2.5](ld2410s.md#25-thresholds)): all four are absolute thresholds on the energy scale of v6,
  hold is not an offset from trigger; all four are movement thresholds (the still set is not a static-energy
  threshold as on LD2410, it finds breathing and small shifts in the absence check, gates 0–7 only); a change takes
  effect when the configuration session ends; typical tuning (false presence from a fan or a curtain: raise trigger
  and confirm of that gate; presence lost while someone sits still: lower hold and still of those gates, or raise
  `no_delay`); do not change thresholds from an automation in a loop.

### 7.6. v8: absence check length, serial number, confirm and still factors

Status: implemented and pushed (`099ee6883f`); PRs [#23859](https://github.com/esphome/esphome/pull/23859) and esphome.io#8380, open, ready for review.

Branch `ld2410s-v8-absence-check`, on v7 (v7 is already large, so these go into their own version). Three small
additions, each one or more commits of its own; all only on firmware 1.1.1 (v3 firmware check).

- **Absence check length** (improvements F3, parameter `0x07`): how long the module looks for a still person in the
  absence check (state 3) before it reports that nobody is there ([ld2410s.md §2.6](ld2410s.md#26-configuration-parameters),
  [§2.4.1](ld2410s.md#241-state-machine)). The module's unit is 4 frames of state 3, about 1.03 s (factory 6 =
  24 frames ≈ 6.2 s [HW]).
  - `number: absence_check_time` in whole seconds, 1–60 s, step 1 s, config category. The component writes
    `round(seconds / 1.03)` units (at least 1) and shows the value read back as `round(units × 1.03)` s; the module
    accepts 1–255 units, 60 s keeps the hold that follows `no_delay` reasonable.
  - Read and written with the other parameters (`0x0007` added to the parameter keys of v3: read at init, written only
    on change, merged over ~1 s, read back); the factory reset of v4 already writes the factory 6.
  - During calibration the same parameter is the reset period of the still measurement, so a change also changes the
    still thresholds of the next calibration; say so in the docs.
- **Serial number** (improvements F7, command `0x0011`, [ld2410s.md §4.3.3](ld2410s.md#433-identification)):
  `text_sensor: serial_number`, read once in the init session after the version (length u16 + up to 32 bytes),
  trailing zero bytes cut. A module with an empty serial number page reports `ICL_LP`; publish it as it is. No write
  (`0x0010` rewrites a flash page and nothing needs it).
- **Confirm and still calibration factors** (improvements F2, parameters `0x04` and `0x09`): v5 sends only the trigger
  and hold factors in `0x0009`; calibration takes the other two from the module's stored parameters (factory 2 and
  1 dB). `number: confirm_factor` and `number: still_factor`, 0–10 dB (the same range as v5's factors, so
  calibrated thresholds stay ≤ 103 dB, see [§7.5](#75-v7-manual-calibration)), step 1, config category; read and
  written as parameters like the absence check length; they change nothing until the next calibration. The trigger
  and hold factors stay YAML options of the calibration button as in v5.
- **Tests:** unit tests for the conversion seconds ↔ units (1, 6, 60 s and the round trip), the serial number answer
  (normal, `ICL_LP` with zero bytes, a length above 32 refused), the new keys in the parameter write and read; the
  uart_mock integration test reads the serial number at init.
- **Device test:** absence check length set to 2 s and back to the factory value, the time from the last movement to
  "no presence" changes by the difference; the serial number is shown; confirm and still factors written and read
  back, then a calibration with the changed factors and the confirm and still sets compared with the trigger set
  (needs an empty room, the user), then the factory values restored.
- **Docs:** what the absence check is and that "no presence" comes `no_delay` plus the absence check length after the
  last movement (replaces the fixed "about 6 s" of v3); the serial number; the two factors and that they act only at
  the next calibration.
- Not here: the engineering report and the state lock (v9, [§7.7](#77-v9-engineering-report-and-state-lock)), the
  power switch ([§9.1](#91-power-switch-for-a-locked-up-module)).

### 7.7. v9: engineering report and state lock

Status: implemented and pushed (`449374cd06`); PRs [#23860](https://github.com/esphome/esphome/pull/23860) and esphome.io#8381, open, ready for review.

Branch `ld2410s-v9-engineering`, on v8. Two parts that belong together: the engineering report shows the internal
state, and the state lock holds the detection in one state, which makes the thresholds of that state testable. Both
only on firmware 1.1.1. Source: improvements F5 and [ld2410s.md §2.4.3](ld2410s.md#243-locked-state-test).

**Engineering report** ([ld2410s.md §4.2.5](ld2410s.md#425-engineering-report-type-2)):

- **Why:** report type 2 shows what the standard report hides: the internal state (presence check and absence check
  become visible), the hold timer (frames left in presence), the absence check length and counter, the periods the
  module derived from the settings, and a found-again flag; the best tool to tune `no_delay`, the absence check length
  (v8) and the still thresholds (v7).
- **What:** the output mode as `select: output_mode` (minimal / standard / engineering) instead of the
  `standard_output` switch of v6. If v6 is merged upstream before v9, the switch keeps working with a deprecation
  warning for the usual window (`breaking-changes` skill) and maps to minimal/standard; otherwise v9 replaces it
  in the open PR chain. In engineering mode the v6 sensors (energy, detection state, target gate) work as in standard
  mode, plus `sensor: hold_remaining` (s: the hold timer in frames × the distance period from the same frame) and
  `sensor: absence_check_progress` (%: counter / (length × 4)), both `unknown` outside engineering mode. Field at
  offset 29 has no known meaning and is not used.
- **Cost:** the frame is 99 B (89 B payload), larger than the 96 B receive buffer of v3, so `RX_BUFFER_SIZE` grows to
  at least 100 B on every platform; reports at up to 8 Hz with 16 energies plus the new sensors (the repeated-frame
  skip of v6 applies); check RAM and flash on ESP8266 and say it in the PR.
- **Module rules:** the report type is lost on every module restart like the standard one (v6 sets it again, also for
  engineering), and the locked states `0x10`–`0x13` appear in the internal state field too (read as 0–3 since v6,
  [§7.4](#74-v6-standard-mode)).

**State lock as a test action** ([ld2410s.md §2.4.3](ld2410s.md#243-locked-state-test)):

- **What:** actions `ld2410s.lock_state` (state 0–3) and `ld2410s.unlock_state`, registered as apply actions
  (`automations` skill); no entity, so users do not see it by default. Each writes only parameter `0x0000`
  (`0x10` + state, or 0) in its own session; it is refused while a calibration runs.
- **Risks the docs and a log warning must state:** the lock is not stored and ends with a module restart, but its
  `0x0070` write saves all settings to flash (do not call it in a loop); End configuration does not return a locked
  module to state 0, so presence follows the lock, not the room, until unlock; with a farthest gate below 3, states
  1–3 lower the thresholds of gates 0–5 by 5–6 dB and a low threshold wraps to about 250, which turns the gate off.
  The presence hold of v3 after a session is not applied to a lock or unlock session (the state change is the point).

**Tests:** frame parsing with a recorded type 2 frame and a cut-off one (unit); switching the output mode and its
restore after a module restart (integration); the lock and unlock write frames, refusal during calibration, the lock
ending after a module restart (integration). **Device test:** in engineering mode the hold timer counts down in
presence and the absence check counter runs in state 3; lock state 1 and watch a movement on a gate with a high
confirm threshold not reach state 2, then unlock; output mode back to the previous value.

**Docs:** the output mode select (and the switch's deprecation if it applies), the two new sensors, the two actions
with all risks above.

## 8. Decisions

The decisions of 5–6 Dec 2026 are written into the sections they concern. Numbers used in other documents point
there: D1 → [§7.1.9](#719-firmware-check), D2 → [§7.1.10](#7110-keep-presence-through-a-configuration-session),
D3, D15, D16, D21 → [§6](#6-dev-2), D4 → [§7.3](#73-v5-automatic-calibration), D5, D7, D9, D11, D17, D18 → [§7.4](#74-v6-standard-mode),
D6 → [§7.5](#75-v7-manual-calibration), D8 → [§0](#0-status),
D12 → [§7.1.7](#717-write-parameters-only-when-they-change-and-merge-quick-changes), D13 →
[§3.3](#33-code-review-and-tests), D14 → [§4](#4-device-test), D19 →
[§7.6](#76-v8-absence-check-length-serial-number-confirm-and-still-factors), D20 → [§9.1](#91-power-switch-for-a-locked-up-module).

| # | Question | Status |
| --- | --- | --- |
| D10 | The old plan's extra-sensors version ("v7" before the renumbering) | decided 6 Dec 2026: dropped; what was kept of it (detection state, target gate) is in v6 |
| D22 | `CONF_OUTPUT_MODE` defined in a third component fails ci-custom | decided 6 Dec 2026: moved to `esphome/components/const` in its own PR [#23868](https://github.com/esphome/esphome/pull/23868), which v9 merges and depends on; importing it from another component was rejected |
| D23 | How v6 takes a fix to v4 | decided 6 Dec 2026: merge v4 into v6 directly, since v6 holds copies of the v5 commits; v7–v9 then merge their previous version as usual |

## 9. For later consideration

Not part of any version yet (user, 6 Dec 2026; the engineering report and the state lock moved to v9). It becomes a
version of its own, or joins one, only after the user decides; until then nothing here is implemented. The rules of [§1](#1-goal-and-rules) apply as for any version.

### 9.1. Power switch for a locked-up module

- **Why:** the module has no watchdog and an empty fault handler; after a receive buffer overflow, an error text on
  the UART or a failed flash erase it stays silent until its power is switched off
  ([ld2410s.md §4.4](ld2410s.md#44-firmware-limitations-the-host-must-respect) L1, L9, L12). v3 only reports it
  (error status after 4 failed inits, the error text logged once).
- **What:** an optional `power_switch` on the hub that points to an existing ESPHome `switch` (for example a `gpio`
  switch driving a MOSFET or a load switch on the radar's 3.3 V), so the component handles no pins itself. After the
  v3 error (4 failed inits in a row) or right after the module's error text: switch off, wait about 1 s, switch on,
  wait at least 3 s (the module's boot wait) or the first frame, then the whole init. Limit the power cycles (for
  example once per minute, a few in a row at most) and log each one; a module that does not come back keeps the v3
  error status.
- **Hardware:** the radar powered through the switch; not in v8, to be tested on the test device after the radar is
  rewired (decided 6 Dec 2026;
  [Appendix A](#appendix-a-separating-the-radar-uart-from-the-logger-on-the-esp32)).
- **Tests:** a unit test with a fake switch (power cycle after the fourth failed init, the limit), an integration
  test with a mock that stays silent; on the device: lock the module up on purpose (for example a long burst without
  a pause, L1) and see it come back without anyone touching it.
- **Docs:** wiring, that the switch must not be used by anything else, what the log says.
- Source: improvements R1.

### 9.2. After the chain is merged

Promised in the replies of 6 Dec 2026 ([§0.1](#01-review-of-6-dec-2026)), to be done only once v3–v9 are merged:

- remove `USE_LD2410S_CALIBRATION`, which is always defined since v5, and its `#ifdef` blocks (also in
  `esphome/core/defines.h` and the test override);
- consider one pending-session state instead of the separate flags (factory reset, write, calibration, lock).

### 9.3. Legacy firmware 1.0.1 and 1.1.0

Decided 7 Dec 2026: not a version of the chain now, and v3–v9 are not prepared for it; until then the component
sends nothing to these firmware versions but the version read and leaving configuration mode
([§7.1.9](#719-firmware-check)).

- **Sources:** user manual V1.2 (2023-10-31; the English file named V1.3,
  [hlk-ld2410s-user-manual-v1.3.md](firmware/doc/md/hlk-ld2410s-user-manual-v1.3.md) section 7) describes the
  protocol of firmware 1.1.0; the Operation Guide 3.1 pairs firmware 1.0.1 and 1.1.0 with Hi-Link's tool V1.2.0.15,
  which we have ([firmware/hlk-tools/](firmware/hlk-tools/)); its logs hold no raw frames. No image of the old
  firmware and no module with it. No firmware newer than 1.1.1 found (online search 29 Nov and 7 Dec 2026).
- **Make the component open for more firmware first:** replace the yes/no firmware check with a PROGMEM table of
  known versions, each with a mask of capabilities (parameters, output mode, factory reset, calibration, thresholds,
  serial number, extended parameters, state lock, engineering report), and a table of command to capability that
  `run_sequence_()` checks. The functions ask for the capability, not for the version. A check by command word alone
  is not enough: `0x0070` carries the six basic parameters, the absence check and factors (v8) and the state lock
  (v9), and the old firmware knows only the six. A new firmware is then one row in the table.
- **Commands that match 1.1.1** (same command word, same layout and meaning in manual V1.2): `0xFF` and `0xFE`
  configuration mode, `0x00` version read (status, 4 bytes type, three words; the manual's field names are unclear),
  `0x71` read of the six parameters (same words `0A 05 06 02 0C 0B`), `0x11` serial number read (length plus 8
  bytes; our reader must accept length 8). Only these would be allowed at first.
- **Commands that differ:** to be supported later, each with its own capability:
  - `0x70` write of the six parameters: same words, other ranges (no-one delay 10–120 s, gates up to 16);
  - `0x72`/`0x73`: trigger and hold thresholds of gates 0–7, not the 16-gate tables of 1.1.1;
  - `0x74`/`0x75`: trigger and hold "signal-to-noise" thresholds of gates 8–15;
  - not described for the old firmware, so never sent to it: `0x7A` output mode, `0x09` calibration, factory reset,
    the extended parameters, the state lock, the engineering report.
- **Reports, to settle first:** manual V1.2 describes the report as an `F4F3F2F1` frame with the state as its first
  byte, no type byte, and 34 reserved bytes. The current reader takes the first byte of such a frame as the type: a
  state of 1 would be read as a standard frame, the other states skipped, so presence may not work at all on the old
  firmware. Needs raw frames from a module with the old firmware, or an analysis of the old tool.
- **Tests:** unit tests with a fixture that reports 1.0.1 and 1.1.0 (only the allowed commands sent); a device test
  needs a module with the old firmware (a module cannot be taken back from 1.1.1 without the old image).

## Appendix A. Separating the radar UART from the logger on the ESP32

The user moves the radar later (6 Dec 2026); the warning in the documentation is mandatory from v3 on
([§7.1.12](#7112-documentation-esphome-docs)).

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

## Appendix B. One-time setup done on 6 Dec 2026

1. The uncommitted `dev-2` work of 5 Dec 2026 ([../claude.md](../claude.md) §8 point 3) was committed (`259fa7f0bf`),
   tagged `ld2410s-dev-2-old` and checked on the device.
2. The old branches v3–v8 (`ld2410s-v3-fw-check` … `ld2410s-v8-limits`), their worktrees and the local `ld2410s_v1`
   were deleted locally and on `origin` (approved by the user). Only the old v3 was in the history of `dev-2` and the
   tag; v4–v8 and `ld2410s_v1` are kept as local tags `archive/<branch>` (not pushed).
3. The documentation repository was cloned to `/home/novaki/Dev/git/github/NovakIRs/esphome-docs`, with `upstream` =
   `git@github.com:esphome/esphome.io.git` added and fetched.
4. `gh` 2.106.1 was installed in `~/.local/bin/gh` and logged in ([§3.1](#31-repositories)).
