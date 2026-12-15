#!/usr/bin/env bash
# RP-7: builds dsg_index_probe.cpp against the in-tree headers (HEAD = rp-7) and the rp-7 snapshot libraries, runs it
# (16-thread placement as perf.py) and writes dsg-index.md.
# Usage (repo root): bash combigrid/perf/results/RP-7/build_probes.sh OUT_DIR
set -euo pipefail
OUT="$1"; mkdir -p "$OUT"
SNAP=combigrid/perf/.work/snapshots/rp-7/lib
g++ -std=c++23 -O2 -march=native -fopenmp -I combigrid/src -I base/src -I combigrid/benchmarks/perf \
  combigrid/perf/results/RP-7/dsg_index_probe.cpp -L "$SNAP" -lsgppcombigrid -lsgppbase \
  -o "$OUT/dsg_index_probe"
LD_LIBRARY_PATH="$SNAP" OMP_NUM_THREADS=16 OMP_PROC_BIND=close OMP_PLACES=threads "$OUT/dsg_index_probe" \
  > combigrid/perf/results/RP-7/dsg-index.md
echo "wrote combigrid/perf/results/RP-7/dsg-index.md"
