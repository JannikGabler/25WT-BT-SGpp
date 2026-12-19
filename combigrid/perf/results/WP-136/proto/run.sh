#!/bin/bash
# WP-136 phase 1: builds proto_bench against a snapshot and runs it. Usage (repo root):
#   bash combigrid/perf/results/WP-136/proto/run.sh <out-dir> [snapshot]
set -euo pipefail
OUT="${1:?output directory}"; SNAP="combigrid/perf/.work/snapshots/${2:-WP-136-before}"
DIR=combigrid/perf/results/WP-136/proto
mkdir -p "$OUT"
g++ -std=c++23 -O3 -DNDEBUG -march=native -fopenmp -Ibase/src -Icombigrid/src "$DIR/proto_bench.cpp" \
  -L"$SNAP/lib" -lsgppcombigrid -lsgppbase -o "$OUT/proto_bench"
LD_LIBRARY_PATH="$SNAP/lib" OMP_NUM_THREADS=16 OMP_PROC_BIND=close OMP_PLACES=threads \
  systemd-run --user --scope -q -p MemoryMax=6G "$OUT/proto_bench"
