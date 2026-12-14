#!/usr/bin/env bash
# Builds the WP-95 prototype drivers (perf_e2e.cpp / perf_reference.cpp of this directory, with
# the prototype perf_harness.hpp / perf_problems.hpp) with the judged flags against the libraries
# of a snapshot (headers from the working tree, which must match the snapshot's sources).
# Usage: build_proto.sh SNAPSHOT OUTDIR [SOURCEDIR (default: this directory)]
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../../../../.." && pwd)"
SRC="${3:-$HERE}"
LIB="$ROOT/combigrid/perf/.work/snapshots/$1/lib"
mkdir -p "$2"
for prog in perf_e2e perf_reference; do
  g++ -march=native -flto=auto -O3 -DNDEBUG -funroll-loops -fno-semantic-interposition -fno-omit-frame-pointer -g -fopenmp \
    -mavx2 -mfma -mfpmath=sse -std=c++23 -DUSE_EIGEN=1 -DUSE_ARMADILLO=1 -DUSE_GSL=1 -DZLIB=1 -DSGPP_COMBIGRID_LMDB_LINKED=1 \
    -I"$ROOT/base/src" -I"$ROOT/combigrid/src" "$SRC/$prog.cpp" -o "$2/$prog" \
    -L"$LIB" -lsgppcombigrid -lsgppbase -Wl,-rpath,"$LIB" &
done
wait
