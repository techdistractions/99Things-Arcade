#!/bin/bash
set -uo pipefail
cd "$(dirname "$0")"
ROOT="$(mktemp -d)"
trap 'rm -rf "$ROOT"' EXIT
mkdir -p "$ROOT"
failed=0; passed=0
for name in test_cross160 test_cross161 test_ui162 test_life158 test_stats155 test_match test_endless test_save100 test_save141 test_save142 test_save144 test_legacy155 test_records146 test_puzzle test_weights111 test_sandbox92 test_custom136 test_custom137 test_distribution109 test_records138 test_rank139 test_stats152 test_stats133 test_ui131 test_ui150 test_ui151 test_ui153 test_pause126 test_scatter test_scatter90 test_collections128 test_variants132 test_replenish104 test_pool103 test_feedback test_hunt test_found63 test_rules72 test_records65 test_random93 test_board75 test_board99 test_min115 test_quality82 test_select102 test_select116 test_variety120 test_weights110 test_custom98 test_preset73 test_hint; do
  dir="$ROOT/$name-run"; mkdir -p "$dir"
  case "$name" in
  test_stats155|test_ui162|test_cross160|test_cross161) extra=();;
  *) extra=(game.c match.c scatter.c);;
  esac
  printf '\n%s: ' "$name"
  if cc -std=gnu11 -O2 "$name.c" "${extra[@]}" -lm -o "$ROOT/$name" >"$dir/compile.log" 2>&1 && (cd "$dir" && timeout 120 "$ROOT/$name") >"$dir/run.log" 2>&1; then
    cat "$dir/run.log"; echo PASS; ((passed+=1))
  else
    cat "$dir/compile.log" "$dir/run.log" 2>/dev/null; echo FAIL; ((failed+=1))
  fi
done
echo "TOTAL: $passed passed, $failed failed"
exit "$failed"
