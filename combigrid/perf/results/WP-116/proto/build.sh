#!/bin/bash
# Builds order_proto against a snapshot of the judged build (default: WP-116-base). Run from the repo root.
# Usage: bash combigrid/perf/results/WP-116/proto/build.sh [snapshot]
set -e
SNAP=${1:-WP-116-base}
D=combigrid/perf/results/WP-116/proto
S=combigrid/perf/.work/snapshots/$SNAP
g++ -std=c++23 -O3 -DNDEBUG -march=native -flto=auto -fno-semantic-interposition -funroll-loops -mavx2 -mfma \
    -fopenmp -DUSE_EIGEN=1 -DUSE_ARMADILLO=1 -DSGPP_COMBIGRID_LMDB_LINKED=1 -Ibase/src -Icombigrid/src \
    "$D/order_proto.cpp" -o "$D/order_proto" -L"$S/lib" -lsgppcombigrid -lsgppbase
echo "run with: LD_LIBRARY_PATH=$S/lib $D/order_proto bits | ref | list | sortcost <case> | time <case> <order> <samples>"
