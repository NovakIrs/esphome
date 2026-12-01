#!/usr/bin/env bash
# Regenerate the v4-v8 worktrees from the dev-2 worktree on top of the given v3 commit, then format them.
# v8 needs v6: its worktree sits on the v6 commit and gets the features v6,v8.
# Usage: regen.sh V3_COMMIT        (worktrees are ../esphome-ld2410s-<branch> next to the main checkout)
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
R="$(cd "$HERE/../../../../.." && pwd)"   # the folder that holds the esphome* checkouts
V="$R/esphome-ld2410s-dev-2/venv/bin"
BASE="$1"
for f in v4:factory-reset:v4 v5:auto-calibration:v5 v6:standard-mode:v6 v7:manual-calibration:v7 v8:limits:v6,v8; do
  IFS=: read -r v name features <<<"$f"; d="$R/esphome-ld2410s-$v-$name"
  [[ -d "$d" ]] || { echo "== $v: no worktree $d"; continue; }
  git -C "$d" checkout -q -- . && git -C "$d" clean -qfd esphome tests
  python3 "$HERE/split.py" "$R/esphome-ld2410s-dev-2" "$d" "$BASE" "$features"
  (cd "$d" && "$V/ruff" check -q --fix esphome/components/ld2410s >/dev/null || true
   "$V/ruff" format -q esphome/components/ld2410s tests/components/ld2410s
   "$V/clang-format" -i esphome/components/ld2410s/*.cpp esphome/components/ld2410s/*.h tests/components/ld2410s/*.cpp)
  echo "== $v $(git -C "$d" diff --stat | tail -1)"
done
