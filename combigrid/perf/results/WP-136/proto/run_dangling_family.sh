#!/bin/bash
# Usage (repo root): bash combigrid/perf/results/WP-136/proto/run_dangling_family.sh <out-dir> [snapshot]
set -uo pipefail
OUT="${1:?output directory}"; SNAP="combigrid/perf/.work/snapshots/${2:-WP-136-before}"
SRC=combigrid/src/sgpp/combigrid; mkdir -p "$OUT"
g++ -std=c++23 -O1 -g -fopenmp -fsanitize=address -fno-omit-frame-pointer -Ibase/src -Icombigrid/src \
  combigrid/perf/results/WP-136/proto/dangling_family.cpp $SRC/node_storage/*.cpp \
  $SRC/node_families/*.cpp $SRC/node_families/getter/*.cpp $SRC/tools/data_vector/normalization.cpp \
  -L"$SNAP/lib" -lsgppcombigrid -lsgppbase -o "$OUT/dangling_family" || exit 1
LD_LIBRARY_PATH="$SNAP/lib" systemd-run --user --scope -q -p MemoryMax=4G "$OUT/dangling_family"
