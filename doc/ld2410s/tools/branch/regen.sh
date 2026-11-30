#!/usr/bin/env bash
# Regenerate the v4-v7 worktrees from the dev-2 worktree on top of the given v3 commit, then format them.
# Usage: regen.sh V3_COMMIT        (worktrees are ../esphome-ld2410s-<branch> next to the main checkout)
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
R="$(cd "$HERE/../../../../.." && pwd)"   # the folder that holds the esphome* checkouts
V="$R/esphome-ld2410s-dev-2/venv/bin"
BASE="$1"
for f in v4:factory-reset v5:auto-calibration v6:standard-mode v7:manual-calibration; do
  v=${f%%:*}; d="$R/esphome-ld2410s-$v-${f#*:}"
  git -C "$d" checkout -q -- . && git -C "$d" clean -qfd esphome tests
  python3 "$HERE/split.py" "$R/esphome-ld2410s-dev-2" "$d" "$BASE" "$v"
  (cd "$d" && "$V/ruff" check -q --fix esphome/components/ld2410s >/dev/null || true
   "$V/ruff" format -q esphome/components/ld2410s tests/components/ld2410s
   "$V/clang-format" -i esphome/components/ld2410s/*.cpp esphome/components/ld2410s/*.h tests/components/ld2410s/*.cpp)
  echo "== $v $(git -C "$d" diff --stat | tail -1)"
done
