#!/bin/bash
# Builds result_check against a snapshot's libraries with the in-tree headers:
# build_result_check.sh SNAPSHOT [extra g++ flags, e.g. -DWP108_AFTER]
set -e
here="$(cd "$(dirname "$0")" && pwd)"
repo="$(cd "$here/../../../../.." && pwd)"
snap="$repo/combigrid/perf/.work/snapshots/$1"
shift
mkdir -p "$repo/combigrid/perf/.work/WP-108"
g++ -std=c++23 -O2 -fopenmp "$@" -I"$repo/base/src" -I"$repo/combigrid/src" \
  -I"$repo/combigrid/benchmarks/perf" "$here/result_check.cpp" \
  -L"$snap/lib" -lsgppcombigrid -lsgppbase -o "$repo/combigrid/perf/.work/WP-108/result_check_$(basename "$snap")"
