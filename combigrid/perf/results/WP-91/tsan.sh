#!/bin/bash
# WP-91: builds the node-storage Boost tests (combigrid/tests/node_storage/node_storage_test.cpp)
# with ThreadSanitizer, without OpenMP, and runs them (memory-capped). The storage, the node
# families and mapToDomain are compiled instrumented into the executable; everything else they
# reference (quadrature rules, interpolation methods) comes from lib/libsgppcombigrid.so. The OpenMP
# pragmas stay disabled (no -fopenmp); libgomp is linked only for omp_in_parallel (returns 0).
# Usage (from the repo root, after a debug or normal build of lib/):
#   bash combigrid/perf/results/WP-91/tsan.sh <out-dir> [repetitions] [stress iterations per thread]
set -euo pipefail
OUT="${1:?output directory}"
REPS="${2:-3}"
export SGPP_NODE_STORAGE_STRESS_ITERATIONS="${3:-2000}"
mkdir -p "$OUT"
SRC=combigrid/src/sgpp/combigrid
cat > "$OUT/tsan_main.cpp" <<'EOF'
#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE NodeStorageTSan
#include <boost/test/unit_test.hpp>
EOF
g++ -std=c++23 -O1 -g -fsanitize=thread -fno-omit-frame-pointer -Wno-unknown-pragmas \
  -Ibase/src -Icombigrid/src \
  "$OUT/tsan_main.cpp" combigrid/tests/node_storage/node_storage_test.cpp \
  $SRC/node_storage/*.cpp $SRC/node_families/*.cpp $SRC/node_families/getter/*.cpp \
  $SRC/tools/data_vector/normalization.cpp \
  -Llib -lsgppcombigrid -lsgppbase -lboost_unit_test_framework -lgomp -Wl,-rpath,"$PWD/lib" \
  -o "$OUT/tsan_node_storage"
for i in $(seq 1 "$REPS"); do
  echo "== run $i / $REPS"
  OPENBLAS_NUM_THREADS=1 TSAN_OPTIONS="halt_on_error=1 second_deadlock_stack=1" \
    systemd-run --user --scope -q -p MemoryMax=8G "$OUT/tsan_node_storage" \
    --run_test='NodeStorage_concurrency,NodeStorage_errors,NodeStorage_retention' \
    --log_level=message --report_level=short
done
