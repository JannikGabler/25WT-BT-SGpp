#!/bin/bash
# WP-128: the gated small cases at 4 / 16 threads, WP-128-before vs. WP-128-after (gate_sweep
# compiled once per snapshot; no gate variable set). 3 process pairs per case, order alternating.
# Usage: run_beforeafter.sh OUTFILE
cd "$(dirname "$0")/../../../../.." || exit 1
out=$1
SN=combigrid/perf/.work/snapshots
T=combigrid/perf/results/WP-128/tools
for s in WP-128-before WP-128-after; do
  g++ -std=c++23 -O3 -march=native -fopenmp -w -I combigrid/src -I base/src "$T/gate_sweep.cpp" \
    -L"$SN/$s/lib" -lsgppcombigrid -lsgppbase -o "$T/gate_sweep-$s" || exit 1
done
export OMP_PROC_BIND=close OMP_PLACES=threads
: > "$out"
i=0
while read -r args; do
  [ -z "$args" ] && continue
  for rep in 1 2 3; do
    if [ $(((i + rep) % 2)) = 0 ]; then order="WP-128-before WP-128-after"; else order="WP-128-after WP-128-before"; fi
    for s in $order; do
      LD_LIBRARY_PATH=$PWD/$SN/$s/lib "$T/gate_sweep-$s" $args threads 4,16 reps 21 prime | sed "s/^/$s /" >> "$out"
    done
  done
  i=$((i + 1))
done <<'EOF'
csg 6 8
sg 10 5 b 1 nodes equi
sg 15 4 b 1 nodes equi
sg 10 6 b 1 nodes equi
dsg 10 6 b 1 nodes equi
sg 2 12 b 0 nodes cc
sg 1 12 b 0 nodes cc
sg 2 6 b 0 nodes cc
mivec 15 6 n 300
mivec 10 6 n 100
dwc 10 5
interp 1 2 b 0 cost cheap
interp 2 3 b 0 cost cheap
interp 2 3 b 0 cost c1us
interp 2 3 b 0 cost c100us
EOF
