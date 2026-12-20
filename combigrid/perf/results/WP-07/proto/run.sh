#!/bin/bash
# WP-07 checkpoint: builds interface_proto against a snapshot and runs it at 1 and 16 threads.
# Usage (repo root): bash combigrid/perf/results/WP-07/proto/run.sh <out-dir> [snapshot]
set -euo pipefail
OUT="${1:?output directory}"; SNAP="combigrid/perf/.work/snapshots/${2:-WP-07-before}"
mkdir -p "$OUT"
g++ -std=c++23 -O3 -DNDEBUG -march=native -fno-semantic-interposition -fopenmp \
  -Ibase/src -Icombigrid/src combigrid/perf/results/WP-07/proto/interface_proto.cpp \
  -L"$SNAP/lib" -lsgppcombigrid -lsgppbase -o "$OUT/interface_proto"
export LD_LIBRARY_PATH="$SNAP/lib"
OMP_NUM_THREADS=1 OMP_PLACES='{4}' "$OUT/interface_proto" 1d
OMP_NUM_THREADS=16 OMP_PROC_BIND=close OMP_PLACES=threads "$OUT/interface_proto"
