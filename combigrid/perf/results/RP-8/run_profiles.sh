#!/usr/bin/env bash
# RP-8 (copied from RP-7, + the 3 refine/dsg cases and the 4 generic-family interpolation cases for WP-07): perf.py profile (16 threads, self time) of the top cases per group on snapshot rp-8, then
# the inline-chain split (RP-3 method, ../RP-3/profile_split.py). Cases shorter than ~0.5 s get more
# samples so that every profile covers >= ~1 s of the measured pipeline.
# Usage (repo root): bash combigrid/perf/results/RP-8/run_profiles.sh [CASE:SAMPLES ...]
set -euo pipefail
PERF=".venv/bin/python combigrid/perf/scripts/perf.py"
OUT=combigrid/perf/results/RP-8/profiles
LIB=combigrid/perf/.work/snapshots/rp-8/lib
mkdir -p "$OUT"
CASES=("$@")
if [ ${#CASES[@]} -eq 0 ]; then
  CASES=(
    quad/dsg/cc-uq/b0/d10/L7:2 quad/dsg/equi-exp/b0/d10/L7:2 quad/dsg/cc-uq/b0/d7/L10:2
    quad/dsg/equi-exp/b0/d7/L10:2 quad/dsg/equi-exp/b1/d20/L6:2 quad/dsg/equi-exp/b1/d15/L7:2
    quad/dsg/equi-exp/b0/d3/L16:12
    quad/sg/equi-sin/b0/d7/L7:2 quad/sg/cc-uq/b0/d10/L4:2 quad/sg/equi-exp/b0/d10/L4:2
    quad/sg/equi-exp/b1/d20/L5:6 quad/sg/cc-uq/b0/d2/L20:2 quad/sg/equi-exp/b0/d2/L20:3
    interp/sg/cc/b0/d10/L2/p8:2 interp/sg/cc/b0/d7/L4/p16:2 interp/sg/cc/b0/d5/L6/p64:2
    interp/sg/cheb1/b0/d5/L4/p64:10 interp/sg/cc/b0/d2/L12/p64:10
    interp/dsg/cc/b0/d10/L2/p8:4 interp/dsg/cc/b0/d7/L4/p16:8 interp/dsg/cc/b0/d5/L6/p64:8
    interp/dsg/cc/b0/d2/L12/p64:25
    interplin/sg/equi/b1/d10/L5/p32:2 interplin/sg/equi/b1/d8/L5/p256:2
    interplin/sg/equi/b1/d5/L8/p1024:4
    interplin/dsg/equi/b1/d10/L5/p32:4 interplin/dsg/equi/b1/d8/L5/p256:4
    interplin/dsg/equi/b1/d5/L8/p1024:8 interplin/dsg/equi/b1/d2/L16/p16384:8
    mivec/sg/cc-exp/b1/d5/S16/n1000:2 mivec/sg/cc-exp/b1/d10/S12/n1000:3
    mivec/sg/cc-exp/b1/d15/S10/n300:10 mivec/sg/cc-exp/b1/d20/S7/n300:10
    expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us:1 expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us:1
    expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us:2 expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us:3
    expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us:2 expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp:1
    expensive/quad/sg/cc-exp/b1/d15/L5/c1us:1 expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us:1
    expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached:2 expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached:1
    refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap:10 refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap:15
    refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap:6 refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap:15
    refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap:5 refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap:20
    refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us:10 refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached:8
    refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us:3 refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached:3
    refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached:20 refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached:8
    refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap:8
    refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached:6
    refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us:3
    interp/sg/cheb1/b0/d3/L6/p64:20 interp/sg/equi/b0/d3/L5/p64:60 interp/dsg/equi/b0/d3/L5/p64:150
  )
fi
for spec in "${CASES[@]}"; do
  c=${spec%%:*}; n=${spec##*:}
  stem=$(echo "$c" | sed 's/[^A-Za-z0-9]\+/_/g')-t16
  log=$($PERF profile "^${c}\$" --snapshot rp-8 --samples "$n" --top 40 2>&1)
  data=$(echo "$log" | sed -n 's/^perf data: \(.*\.data\) .*/\1/p')
  echo "$log" | sed '/^perf data:/d' > "$OUT/$stem.txt"
  echo "samples per process: 1 warm-up + $n" >> "$OUT/$stem.txt"
  .venv/bin/python combigrid/perf/results/RP-3/profile_split.py "$data" "$LIB" 40 > "$OUT/$stem-split.txt"
  echo "done $c ($data)"
done
