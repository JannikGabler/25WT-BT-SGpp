#!/bin/bash
# Usage (repo root): bash combigrid/perf/results/WP-136/proto/run_use_cases.sh <out-dir> [snapshot]
set -euo pipefail
OUT="${1:?output directory}"; SNAP="combigrid/perf/.work/snapshots/${2:-WP-136-before}"
mkdir -p "$OUT"
g++ -std=c++23 -O3 -DNDEBUG -march=native -fopenmp -Ibase/src -Icombigrid/src \
  combigrid/perf/results/WP-136/proto/use_cases.cpp \
  -L"$SNAP/lib" -lsgppcombigrid -lsgppbase -o "$OUT/use_cases"
LD_LIBRARY_PATH="$SNAP/lib" "$OUT/use_cases"
