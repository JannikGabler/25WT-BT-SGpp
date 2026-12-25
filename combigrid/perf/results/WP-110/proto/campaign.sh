#!/bin/bash
# WP-110: error-vs-points campaign (accuracy only; one thread per process). Usage: campaign.sh <out-dir> [jobs]
R="$(cd "$(dirname "$0")/../../../../.." && pwd)"; export B="$R/combigrid/perf/.work/wp110/bin/run_error" O="$1" OMP_NUM_THREADS=1 OPENBLAS_NUM_THREADS=1
mkdir -p "$O"; NEST="quad surpmax surprms surpl2 pmax16 pmax64 pmax256 prms16 prms64 prms256 kmax64 krms64"
ANY="quad pmax16 pmax64 pmax256 prms64 xmax64 xmax256 xrms64"
gen() { # d nodes off budget maxLevel modes funcs
  for f in $7; do for m in $6; do for s in "" "+n"; do echo "$f $1 $2 $3 $m$s $4 $5"; done; done; done; }
F="osc gauss ppeak cont corner expc tanh"
{ gen 100 cc 1 300000 6 "$NEST" "$F"; gen 50 cc 1 300000 6 "$NEST" "$F"; gen 20 cc 1 200000 6 "$NEST" "$F"
  gen 10 cc 1 200000 7 "$NEST" "$F"; gen 8 cc 1 100000 7 "$NEST" borehole; gen 5 cc 1 100000 8 "$NEST" "$F"
  gen 5 cc 0 100000 8 "$NEST" "$F"; gen 5 cc none 100000 6 "$NEST" "$F"; gen 2 cc 0 30000 9 "$NEST" "$F"
  gen 2 equi 1 3000 4 "$NEST" "$F"; gen 5 equi 1 30000 4 "$NEST" "$F"; gen 10 equi 1 100000 4 "$NEST" "$F"
  gen 2 cheb1 1 10000 7 "$ANY" "$F"; gen 5 cheb1 1 50000 7 "$ANY" "$F"; gen 10 cheb1 1 100000 6 "$ANY" "$F"
} | xargs -P "${2:-8}" -L1 bash -c 'nice -n 5 "$B" "$@" > "$O/$(echo "$*" | tr " " _).jsonl" 2> >(tee -a "$O/errors.txt" >&2)' _
