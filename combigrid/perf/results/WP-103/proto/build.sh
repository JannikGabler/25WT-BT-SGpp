#!/bin/bash
# Builds the WP-103 prototype against the in-tree libraries (lib/ of the repository; use the
# judged build: perf.py build normal). Usage: bash build.sh
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
repo="$(cd "$here/../../../../.." && pwd)"
mkdir -p "$here/bin"
for program in bench_architecture indicator_proto; do
  g++ -std=c++23 -O3 -DNDEBUG -march=native -fopenmp -Wall -Wextra \
    -I"$repo/base/src" -I"$repo/combigrid/src" -I"$here" \
    "$here/$program.cpp" -o "$here/bin/$program" \
    -L"$repo/lib" -lsgppcombigrid -lsgppbase -Wl,-rpath,"$repo/lib"
  echo "built bin/$program"
done
