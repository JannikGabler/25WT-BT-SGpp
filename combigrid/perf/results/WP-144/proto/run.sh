#!/bin/bash
# Builds the WP-144 prototype against a snapshot (default WP-144-before = unchanged library) and runs all tables, one process per
# table and case (independent; results do not depend on the thread count because maxBulk is set), memory-capped.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"; repo="$(cd "$here/../../../../.." && pwd)"
lib="$repo/combigrid/perf/.work/snapshots/${1:-WP-144-before}/lib"; bin="$repo/combigrid/perf/.work/wp144"; mkdir -p "$bin/parts"
g++ -std=c++23 -O2 -march=native -fopenmp -DUSE_EIGEN=1 -DUSE_ARMADILLO=1 -I"$repo/base/src" -I"$repo/combigrid/src" \
  "$here/root_zero.cpp" -o "$bin/root_zero" -L"$lib" -lsgppcombigrid -lsgppbase -Wl,-rpath,"$lib"
export OMP_WAIT_POLICY=passive OMP_NUM_THREADS=1 bin
tables=("quad 6 rel" "quad 6 abs" "quad 6 big" "quad 6 l2" "quad 6 twice" "quad 6 small" "quad 6 dsg" "quad 6 user" "quad 6 nobudget" \
  "interp 6 rel" "interp 6 abs" "interp 6 l2" "interp 6 twice" "interp 6 dsg" "interp 6 user" "quad 30 rel" "interp 30 rel")
for t in "${tables[@]}"; do for c in 0 1 2 3 4 5 6 7 8; do echo "$t $c"; done; done > "$bin/list"
systemd-run --user --scope -q -p MemoryMax=8G xargs -a "$bin/list" -P 14 -I{} bash -c 'set -- {}; "$bin/root_zero" "$@" > "$bin/parts/$1-$2-$3-$4.md"'
{ echo "# WP-144 prototype: evaluations / worst relative error, stop (t = tolerance, b = budget 200 000 requested points, n = no candidates)"
  while read -r g d w c; do cat "$bin/parts/$g-$d-$w-$c.md"; done < "$bin/list"; } > "$here/../matrix.md"
