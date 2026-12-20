#!/bin/bash
# WP-07 (from WP-136/tsan.sh): builds the Boost tests of the shared cache, the node cache and the
# barycentric weight cache with ThreadSanitizer, without OpenMP, and runs them (memory-capped).
# The caches, the node families, the generic barycentric formula and mapToDomain are compiled
# instrumented into the executable; the rest comes from lib/libsgppcombigrid.so. The OpenMP pragmas
# stay disabled (no -fopenmp); libgomp is linked only for the omp_* functions.
# Usage (repo root, after a debug or normal build of lib/):
#   bash combigrid/perf/results/WP-07/tsan.sh <out-dir> [repetitions]
set -euo pipefail
OUT="${1:?output directory}"
REPS="${2:-3}"
export SGPP_NODE_CACHE_STRESS_ITERATIONS=2000 SGPP_SHARED_CACHE_STRESS_ITERATIONS=20000
mkdir -p "$OUT"
SRC=combigrid/src/sgpp/combigrid; T=combigrid/tests; G=$SRC/operators/global_interpolation/methods
cat > "$OUT/tsan_main.cpp" <<'EOF'
#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE WeightCacheTSan
#include <boost/test/unit_test.hpp>
EOF
g++ -std=c++23 -O1 -g -fsanitize=thread -fno-omit-frame-pointer -Wno-unknown-pragmas \
  -Ibase/src -Icombigrid/src \
  "$OUT/tsan_main.cpp" $T/node_cache/node_cache_test.cpp $T/miscellaneous/shared_cache_test.cpp \
  $T/barycentric_weight_cache/barycentric_weight_cache_test.cpp \
  $SRC/node_cache/*.cpp $SRC/miscellaneous/node_cache/*.cpp $SRC/barycentric_weight_cache/*.cpp \
  $SRC/node_families/*.cpp $SRC/node_families/getter/*.cpp $SRC/tools/data_vector/normalization.cpp \
  $G/interpolation_method.cpp $G/default_methods/barycentric_formula.cpp \
  $G/getters/barycentric_formula_getter.cpp \
  $SRC/tools/operators/global_interpolation/interpolation_methods/default_methods/barycentric_formula.cpp \
  -Llib -lsgppcombigrid -lsgppbase -lboost_unit_test_framework -lgomp -Wl,-rpath,"$PWD/lib" \
  -o "$OUT/tsan_weight_cache"
for i in $(seq 1 "$REPS"); do
  echo "== run $i / $REPS"
  OPENBLAS_NUM_THREADS=1 TSAN_OPTIONS="halt_on_error=1 second_deadlock_stack=1" \
    systemd-run --user --scope -q -p MemoryMax=8G "$OUT/tsan_weight_cache" \
    --run_test="SharedCache_concurrency,SharedCache_errors,SharedCache_retention,NodeCache_concurrency,NodeCache_errors,NodeCache_retention,Barycentric_Weight_Cache*" \
    --log_level=message --report_level=short
done
