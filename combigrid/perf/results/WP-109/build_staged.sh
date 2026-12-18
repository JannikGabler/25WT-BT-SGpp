#!/usr/bin/env bash
# WP-109: builds the staged (patched) perf_e2e.cpp / perf_reference.cpp of staged/ with the judged
# flags against the libraries of a snapshot (headers from the working tree, which must match the
# snapshot's sources; perf_harness.hpp / perf_problems.hpp from combigrid/benchmarks/perf).
# Usage (repo root): bash combigrid/perf/results/WP-109/build_staged.sh SNAPSHOT OUTDIR
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../../../.." && pwd)"
SRC="$HERE/staged/combigrid/benchmarks/perf"
LIB="$ROOT/combigrid/perf/.work/snapshots/$1/lib"
mkdir -p "$2"
for prog in perf_e2e perf_reference; do
  g++ -march=native -flto=auto -O3 -DNDEBUG -funroll-loops -fno-semantic-interposition -fno-omit-frame-pointer -g -fopenmp \
    -mavx2 -mfma -mfpmath=sse -std=c++23 -DUSE_EIGEN=1 -DUSE_ARMADILLO=1 -DUSE_GSL=1 -DZLIB=1 -DSGPP_COMBIGRID_LMDB_LINKED=1 \
    -I"$ROOT/base/src" -I"$ROOT/combigrid/src" -I"$ROOT/combigrid/benchmarks/perf" "$SRC/$prog.cpp" -o "$2/$prog" \
    -L"$LIB" -lsgppcombigrid -lsgppbase -Wl,-rpath,"$LIB" &
done
wait
