#!/bin/bash
# Usage (repo root): pin.sh <snapshot> <out-dir> [build]: pin_operators at 1 and 16 threads on the libraries of a snapshot.
# With "build" the program is compiled first against the headers of the working tree (do it while they belong to the snapshot).
set -euo pipefail
SNAP="$PWD/combigrid/perf/.work/snapshots/$1/lib"; OUT="$2"; BIN="$OUT/pin-$1"
[ "${3:-}" = build ] && g++ -std=c++23 -O2 -march=native -fopenmp -Ibase/src -Icombigrid/src \
  combigrid/perf/results/WP-139b1/pin/pin_operators.cpp -L"$SNAP" -lsgppcombigrid -lsgppbase -o "$BIN"
export LD_LIBRARY_PATH="$SNAP" OPENBLAS_NUM_THREADS=1
for t in 1 16; do OMP_NUM_THREADS=$t "$BIN" > "$OUT/pin-$1-t$t.txt"; done
