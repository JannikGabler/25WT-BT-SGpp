#!/usr/bin/env bash
# RP-8 (copied from RP-7, + refine/dsg and the c100us cases): 1-thread profiles (self time) of the refine/ cases on snapshot rp-8 + inline-chain split. At 16 threads
# libgomp's spinning pool threads (67-81 % of the samples) hide the serial engine; 1 thread shows its composition.
# Usage (repo root): bash combigrid/perf/results/RP-8/run_profiles_t1.sh [CASE:SAMPLES ...]
set -euo pipefail
PERF=".venv/bin/python combigrid/perf/scripts/perf.py"
OUT=combigrid/perf/results/RP-8/profiles
LIB=combigrid/perf/.work/snapshots/rp-8/lib
mkdir -p "$OUT"
CASES=("$@")
if [ ${#CASES[@]} -eq 0 ]; then
  CASES=(
    refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap:2 refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap:3
    refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap:2 refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap:3
    refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap:1 refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap:2
    refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached:1
    refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap:2
    refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached:1
    refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us:1 refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us:1
  )
fi
for spec in "${CASES[@]}"; do
  c=${spec%%:*}; n=${spec##*:}
  stem=$(echo "$c" | sed 's/[^A-Za-z0-9]\+/_/g')-t1
  log=$($PERF profile "^${c}\$" --snapshot rp-8 --threads 1 --samples "$n" --top 40 2>&1)
  data=$(echo "$log" | sed -n 's/^perf data: \(.*\.data\) .*/\1/p')
  echo "$log" | sed '/^perf data:/d' > "$OUT/$stem.txt"
  echo "samples per process: 1 warm-up + $n" >> "$OUT/$stem.txt"
  .venv/bin/python combigrid/perf/results/RP-3/profile_split.py "$data" "$LIB" 40 > "$OUT/$stem-split.txt"
  echo "done $c ($data)"
done
