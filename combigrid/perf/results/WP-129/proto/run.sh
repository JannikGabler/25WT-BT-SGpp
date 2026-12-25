#!/bin/bash
# Builds the WP-129 prototype against the snapshot WP-129-after and runs it (memory-capped).
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"; repo="$(cd "$here/../../../../.." && pwd)"
lib="$repo/combigrid/perf/.work/snapshots/WP-129-after/lib"; bin="$repo/combigrid/perf/.work/wp129"; mkdir -p "$bin"
g++ -std=c++23 -O2 -march=native -fopenmp -DUSE_EIGEN=1 -DUSE_ARMADILLO=1 -I"$repo/base/src" -I"$repo/combigrid/src" \
  "$here/vector_scaling.cpp" -o "$bin/vector_scaling" -L"$lib" -lsgppcombigrid -lsgppbase -Wl,-rpath,"$lib"
# Independent parts side by side, 16 threads in total (the results do not depend on the thread count: maxBulk is set).
export OMP_WAIT_POLICY=passive
run() { OMP_NUM_THREADS=$3 systemd-run --user --scope -q -p MemoryMax=2G "$bin/vector_scaling" "$1" "$2" > "$bin/$1-$2.md"; }
pids=()
for part in "quad 6 2" "interp 6 2" "quad 30 6" "interp 30 4" "probes 6 1" "probes 30 1"; do run $part & pids+=($!); done
for pid in "${pids[@]}"; do wait "$pid"; done
cd "$bin" && cat quad-6.md interp-6.md quad-30.md interp-30.md probes-6.md probes-30.md > "$here/../raw-results.md"
