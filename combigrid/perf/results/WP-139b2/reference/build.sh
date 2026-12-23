#!/usr/bin/env bash
# WP-140: compiles one source file (perf_reference.cpp with the patch applied, or oracle.cpp) with the judged
# flags against the headers of a source tree and the libraries of a snapshot built from the same sources.
# Usage: build.sh SOURCE TREE SNAPSHOT_DIR OUTPUT [extra flags]
# (perf_harness.hpp / perf_problems.hpp come from TREE)
set -euo pipefail
src="$1" tree="$2" lib="$3/lib" out="$4"
shift 4
g++ -march=native -flto=auto -O3 -DNDEBUG -funroll-loops -fno-semantic-interposition \
  -fno-omit-frame-pointer -g -fopenmp -mavx2 -mfma -mfpmath=sse -std=c++23 -DUSE_EIGEN=1 \
  -DUSE_ARMADILLO=1 -DUSE_GSL=1 -DZLIB=1 -DSGPP_COMBIGRID_LMDB_LINKED=1 "$@" -I"$tree/base/src" \
  -I"$tree/combigrid/src" -I"$tree/combigrid/benchmarks/perf" "$src" -o "$out" \
  -L"$lib" -lsgppcombigrid -lsgppbase -Wl,-rpath,"$lib"
