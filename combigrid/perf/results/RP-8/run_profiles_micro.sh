#!/usr/bin/env bash
# RP-8: 1-thread profiles (self time) of micro cases on snapshot rp-8 + inline-chain split (RP-3 method).
# Usage (repo root): bash combigrid/perf/results/RP-8/run_profiles_micro.sh [CASE ...]
set -euo pipefail
PERF=".venv/bin/python combigrid/perf/scripts/perf.py"
OUT=combigrid/perf/results/RP-8/profiles
LIB=combigrid/perf/.work/snapshots/rp-8/lib
mkdir -p "$OUT"
CASES=("$@")
if [ ${#CASES[@]} -eq 0 ]; then
  CASES=(
    micro/interp/basis_values_sg/equi/b0/d3/L5 micro/interp/basis_values_sg/cheb1/b0/d5/L4
    micro/interp/global_tg/cheb1/b0/d5/L4 micro/interp/sg/cheb1/b0/d5/L4 micro/interp/dsg/equi/b0/d3/L5
    micro/gen/dsg/equi/b0/d3/L16
    micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d100/n22033
    micro/dim_adapt_ref/refine/cc/b1/d100/n22033 micro/dsg/index_build/refined/cc/b1/d100/n22033
    micro/crosscall/quad_dsg/build/equi/b1/d15/L5
  )
fi
for c in "${CASES[@]}"; do
  stem=$(echo "$c" | sed 's/[^A-Za-z0-9]\+/_/g')-t1
  log=$($PERF profile "^${c}\$" --suite micro --snapshot rp-8 --threads 1 --top 40 2>&1)
  data=$(echo "$log" | sed -n 's/^perf data: \(.*\.data\) .*/\1/p')
  echo "$log" | sed '/^perf data:/d' > "$OUT/$stem.txt"
  .venv/bin/python combigrid/perf/results/RP-3/profile_split.py "$data" "$LIB" 40 > "$OUT/$stem-split.txt"
  echo "done $c ($data)"
done
