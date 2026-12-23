#!/bin/bash
# WP-141: builds the probes against a snapshot (public API only). Usage: build.sh <out-dir> [snapshot]
set -e
cd "$(dirname "$0")/../../../../.."
S="combigrid/perf/.work/snapshots/${2:-WP-141-before}"
for p in list_allocations tiny_calls; do
  g++ -std=c++23 -O2 -march=native -fopenmp -Icombigrid/src -Ibase/src combigrid/perf/results/WP-141/proto/$p.cpp \
      -L"$S/lib" -lsgppcombigrid -lsgppbase -ldl -Wl,--allow-shlib-undefined -o "$1/$p"
done
gcc -O2 combigrid/perf/results/WP-141/proto/tcache_knee.c -o "$1/tcache_knee"
