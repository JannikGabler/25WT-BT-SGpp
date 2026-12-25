#!/bin/bash
# WP-110: dependence on the indicator points (seeds). Usage: seeds.sh <out-dir> [jobs]
R="$(cd "$(dirname "$0")/../../../../.." && pwd)"; export B="$R/combigrid/perf/.work/wp110/bin/run_error" O="$1" OMP_NUM_THREADS=1 OPENBLAS_NUM_THREADS=1; mkdir -p "$O"
for cfg in "50 cc 1 200000 6" "10 cc 1 100000 7" "5 cc 1 50000 8"; do set -- $cfg; for f in osc gauss ppeak cont corner expc tanh; do for m in pmax16 pmax32 pmax64 pmax128; do for s in 1 2 3 4 5 6; do echo "$f $1 $2 $3 $m $4 $5 $s"; done; done; done; done |
  xargs -P "${2:-14}" -L1 bash -c '"$B" "$@" > "$O/$(echo "$*" | tr " " _).jsonl"' _
