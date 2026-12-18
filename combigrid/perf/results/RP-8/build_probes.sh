#!/usr/bin/env bash
# RP-8: builds barycentric_scan.cpp against the in-tree headers (HEAD = rp-8) and the rp-8 snapshot libraries, runs it at
# 1 thread (OMP_PLACES={4} as perf.py's micro runs) and writes barycentric-scan.md.
# Usage (repo root): bash combigrid/perf/results/RP-8/build_probes.sh OUT_DIR
set -euo pipefail
OUT="$1"; mkdir -p "$OUT"
SNAP=combigrid/perf/.work/snapshots/rp-8/lib
g++ -std=c++23 -O2 -march=native -fopenmp -I combigrid/src -I base/src -I combigrid/benchmarks/perf \
  combigrid/perf/results/RP-8/barycentric_scan.cpp -L "$SNAP" -lsgppcombigrid -lsgppbase \
  -o "$OUT/barycentric_scan"
LD_LIBRARY_PATH="$SNAP" OMP_NUM_THREADS=1 OMP_PROC_BIND=close OMP_PLACES='{4}' taskset -c 4 "$OUT/barycentric_scan" \
  > combigrid/perf/results/RP-8/barycentric-scan.md
echo "wrote combigrid/perf/results/RP-8/barycentric-scan.md"
