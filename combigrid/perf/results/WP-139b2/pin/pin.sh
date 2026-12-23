#!/bin/bash
# Usage (repo root): pin.sh <snapshot> <out-dir> [build]: pin_operators at 1 and 16 threads on the libraries of a snapshot.
# PIN_FLAGS=-DOLD_API for libraries before WP-139b2.
# With "build" the program is compiled first against the headers of the working tree (do it while they belong to the snapshot).
set -euo pipefail
SNAPNAME="$1"; SNAP="$PWD/combigrid/perf/.work/snapshots/$1/lib"; OUT="$2"; BIN="$OUT/pin-$1"
[ "${3:-}" = build ] && g++ -std=c++23 -O2 -march=native -fopenmp -Ibase/src -Icombigrid/src ${PIN_FLAGS:-} \
  combigrid/perf/results/WP-139b2/pin/pin_operators.cpp -L"$SNAP" -lsgppcombigrid -lsgppbase -o "$BIN"
export LD_LIBRARY_PATH="$SNAP" OPENBLAS_NUM_THREADS=1
run() { OMP_NUM_THREADS=$2 "$BIN" "$1" > "$OUT/pin-$1.t$2.part"; }
NODES=(cc equi cheb1 cc+equi cc+cheb1+equi)
for n in "${NODES[@]}"; do run "$n" 1 & done; wait  # One process per node configuration
for n in "${NODES[@]}"; do run "$n" 16; done
for t in 1 16; do
  for n in "${NODES[@]}"; do cat "$OUT/pin-$n.t$t.part"; rm "$OUT/pin-$n.t$t.part"; done > "$OUT/pin-$SNAPNAME-t$t.txt"
done
