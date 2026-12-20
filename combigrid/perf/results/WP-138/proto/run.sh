#!/bin/bash
# WP-138 prototypes against the in-tree normal build. Usage (repo root): bash .../proto/run.sh <out-dir> <name> [threads]
set -euo pipefail
OUT="${1:?}"; NAME="${2:?}"; T="${3:-1}"; mkdir -p "$OUT"
[ -n "${NOBUILD:-}" ] || g++ -std=c++23 -fext-numeric-literals -O3 -DNDEBUG -march=native -fno-semantic-interposition -fopenmp -Ibase/src -Icombigrid/src \
  "combigrid/perf/results/WP-138/proto/$NAME.cpp" -Llib -lsgppcombigrid -lsgppbase -lquadmath -o "$OUT/$NAME"
export LD_LIBRARY_PATH="$PWD/lib" OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS="$T"
if [ "$T" = 1 ]; then export OMP_PLACES='{4}'; else export OMP_PROC_BIND=close OMP_PLACES=threads; fi
"$OUT/$NAME" "${@:4}"
