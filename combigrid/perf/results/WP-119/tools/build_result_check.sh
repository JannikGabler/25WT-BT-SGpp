#!/bin/bash
# Builds result_check against a snapshot's libraries: build_result_check.sh SNAPSHOT [SRC_ROOT]
# SRC_ROOT: a tree whose headers match the snapshot (default: this repository; for the "before"
# snapshot an export of its commit, e.g. git archive HEAD base/src combigrid/src combigrid/benchmarks/perf).
set -e
mkdir -p "$(cd "$(dirname "$0")" && pwd)/../../../.work/WP-119"
here="$(cd "$(dirname "$0")" && pwd)"
repo="$(cd "$here/../../../../.." && pwd)"
src="${2:-$repo}"
snap="$repo/combigrid/perf/.work/snapshots/$1"
g++ -std=c++23 -O2 -fopenmp -I"$src/base/src" -I"$src/combigrid/src" \
  -I"$src/combigrid/benchmarks/perf" "$here/result_check.cpp" \
  -L"$snap/lib" -lsgppcombigrid -lsgppbase -o "$repo/combigrid/perf/.work/WP-119/result_check_$1"
