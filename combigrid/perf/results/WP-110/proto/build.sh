#!/bin/bash
# Builds the WP-110 prototype programs against the in-tree normal build. Usage: build.sh [program ...]
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"; repo="$(cd "$here/../../../../.." && pwd)"
bin="$repo/combigrid/perf/.work/wp110/bin"; mkdir -p "$bin"
for p in "${@:-run_error}"; do
  g++ -std=c++23 -O3 -DNDEBUG -march=native -fopenmp -Wall -Wextra -DUSE_EIGEN=1 -DUSE_ARMADILLO=1 \
    -I"$repo/base/src" -I"$repo/combigrid/src" "$here/$p.cpp" -o "$bin/$p" \
    -L"$repo/combigrid/perf/.work/snapshots/WP-110-before/lib" -lsgppcombigrid -lsgppbase \
    -Wl,-rpath,"$repo/combigrid/perf/.work/snapshots/WP-110-before/lib"
done
