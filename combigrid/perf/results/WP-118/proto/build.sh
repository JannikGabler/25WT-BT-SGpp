#!/bin/bash
# Builds the WP-118 prototype bench against a snapshot (default WP-118-before) or lib/.
# usage: build.sh [debug]   (debug: -O0 -g, asserts on, against the in-tree lib/)
set -e
here="$(cd "$(dirname "$0")" && pwd)"
repo="$(cd "$here/../../../../.." && pwd)"
snap="$repo/combigrid/perf/.work/snapshots/WP-118-before"
if [ "$1" = debug ]; then
  g++ -std=c++23 -O1 -g -fopenmp -I"$repo/base/src" -I"$repo/combigrid/src" -I"$repo/combigrid/benchmarks/perf" "$here/bench.cpp" \
    -L"$repo/lib/sgpp" -L"$repo/lib" -lsgppcombigrid -lsgppbase -o "$here/bench_debug"
else
  g++ -std=c++23 -O3 -DNDEBUG -march=native -fno-semantic-interposition -fopenmp \
    -DUSE_EIGEN=1 -DUSE_ARMADILLO=1 -I"$repo/base/src" -I"$repo/combigrid/src" -I"$repo/combigrid/benchmarks/perf" "$here/bench.cpp" \
    -L"$snap/lib" -lsgppcombigrid -lsgppbase -o "$here/bench"
fi
