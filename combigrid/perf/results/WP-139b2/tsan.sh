#!/bin/bash
# WP-139b2 (from WP-136/tsan.sh, no getters, + custom_family_lifetime): builds the Boost tests of the shared cache and the node storage
# with ThreadSanitizer, without OpenMP, and runs them (memory-capped). The storage, the node families and mapToDomain are compiled instrumented into the executable; everything else they
# reference (quadrature rules, interpolation methods) comes from lib/libsgppcombigrid.so. The OpenMP
# pragmas stay disabled (no -fopenmp); libgomp is linked only for omp_in_parallel (returns 0).
# Usage (from the repo root, after a debug or normal build of lib/):
#   bash combigrid/perf/results/WP-139b2/tsan.sh <out-dir> [repetitions] [node iterations] [cache iterations]
# Without the case that runs an OpenMP operator: TSan does not see the barriers of libgomp (false positive).
set -euo pipefail
OUT="${1:?output directory}"
REPS="${2:-3}"
export SGPP_NODE_STORAGE_STRESS_ITERATIONS="${3:-2000}"
export SGPP_NODE_CACHE_STRESS_ITERATIONS="${3:-2000}"
export SGPP_SHARED_CACHE_STRESS_ITERATIONS="${4:-20000}"
NODES=node_storage; SUITE=NodeStorage
if [ -d combigrid/src/sgpp/combigrid/node_cache ]; then NODES=node_cache; SUITE=NodeCache; fi
mkdir -p "$OUT"
SRC=combigrid/src/sgpp/combigrid
cat > "$OUT/tsan_main.cpp" <<'EOF'
#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE SharedCacheTSan
#include <boost/test/unit_test.hpp>
EOF
g++ -std=c++23 -O1 -g -fsanitize=thread -fno-omit-frame-pointer -Wno-unknown-pragmas \
  -Ibase/src -Icombigrid/src \
  "$OUT/tsan_main.cpp" combigrid/tests/$NODES/*_test.cpp \
  combigrid/tests/miscellaneous/shared_cache_test.cpp \
  $SRC/$NODES/*.cpp $SRC/miscellaneous/$NODES/*.cpp $SRC/node_families/*.cpp \
  $SRC/tools/data_vector/normalization.cpp \
  -Llib -lsgppcombigrid -lsgppbase -lboost_unit_test_framework -lgomp -Wl,-rpath,"$PWD/lib" \
  -o "$OUT/tsan_shared_cache"
for i in $(seq 1 "$REPS"); do
  echo "== run $i / $REPS"
  OPENBLAS_NUM_THREADS=1 TSAN_OPTIONS="halt_on_error=1 second_deadlock_stack=1" \
    systemd-run --user --scope -q -p MemoryMax=8G "$OUT/tsan_shared_cache" \
    --run_test="SharedCache_concurrency,SharedCache_errors,SharedCache_retention,${SUITE}_concurrency,${SUITE}_errors,${SUITE}_retention" \
    --run_test="custom_family_lifetime/Every*,Different*,Thresholds*,Lines*,Node*" \
    --log_level=message --report_level=short
done
