#!/bin/bash
# Usage (repo root): bash combigrid/perf/results/WP-07/proto/cold_large.sh <out-dir> <snapshot>...
# Include path = the working tree; only the public API is used (compile once per snapshot).
set -euo pipefail
OUT="${1:?output directory}"; shift; mkdir -p "$OUT"
for s in "$@"; do
  L="combigrid/perf/.work/snapshots/$s/lib"
  g++ -std=c++23 -O2 -DNDEBUG -march=native -fopenmp -Ibase/src -Icombigrid/src \
    combigrid/perf/results/WP-07/proto/cold_large.cpp -L"$L" -lsgppcombigrid -lsgppbase -o "$OUT/cold_$s"
  for t in 16 1; do
    echo "$s, $t threads"
    LD_LIBRARY_PATH="$L" OMP_NUM_THREADS=$t OMP_PROC_BIND=close OMP_PLACES=threads "$OUT/cold_$s"
  done
done
