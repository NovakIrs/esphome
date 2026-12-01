#!/usr/bin/env bash
# Unit and build tests for feature worktrees, using the dev-2 venv but each worktree's own esphome package.
# Usage: test-branches.sh [v4-factory-reset v5-auto-calibration ...]
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
R="$(cd "$HERE/../../../../.." && pwd)"
LOG="$HERE/../work/logs"; mkdir -p "$LOG"
source "$R/esphome-ld2410s-dev-2/venv/bin/activate"
for d in ${@:-v4-factory-reset v5-auto-calibration v6-standard-mode v7-manual-calibration v8-limits}; do
  cd "$R/esphome-ld2410s-$d" || continue
  export PYTHONPATH=$PWD
  u=$(script/cpp_unit_test.py ld2410s 2>&1 | grep -aE 'PASSED|FAILED|error:' | tr '\n' ' ')
  script/test_build_components -e compile -c ld2410s > "$LOG/build-$d.log" 2>&1
  echo "$d | unit: $u | build: $(grep -a 'Test Summary' "$LOG/build-$d.log")"
done
