#!/bin/bash
# Builds usage_patterns.cpp against both snapshots (needs the unpacked headers of run.sh) and prints old | new per result.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"; repo="$(cd "$here/../../../../.." && pwd)"; w="$repo/combigrid/perf/.work/wp144"; snap="$repo/combigrid/perf/.work/snapshots"
export up="$w/up" old_lib="$snap/WP-144-before/lib" new_lib="$snap/WP-144-after/lib"; mkdir -p "$up"; rm -f "$up"/*.txt
build() { g++ -std=c++23 -O2 -march=native -fopenmp -DUSE_EIGEN=1 -DUSE_ARMADILLO=1 $4 -I"$2/base/src" -I"$2/combigrid/src" "$here/usage_patterns.cpp" -o "$up/$1" -L"$snap/$3/lib" -lsgppcombigrid -lsgppbase; }
build old "$w/old-src" WP-144-before "" & build new "$repo" WP-144-after -DNEW_LIBRARY & wait
cat > "$up/one.sh" <<'EOS'
l="$1_lib"; LD_LIBRARY_PATH="${!l}" OMP_WAIT_POLICY=passive OMP_NUM_THREADS=1 "$up/$1" "$2" "$3" > "$up/$1-$2-$3.txt"
EOS
for p in nobudget tighten scale threads vector; do for f in $(seq 0 22); do for v in old new; do echo "$v $p $f"; done; done; done |
  systemd-run --user --scope -q --expand-environment=no -p MemoryMax=8G xargs -P 12 -L1 bash "$up/one.sh"
for v in old new; do cat "$up"/$v-*-*.txt | sort -t'|' -k1,4 > "$up/$v.txt"; done
paste -d'#' "$up/old.txt" "$up/new.txt" | awk -F'#' '{ n = split($1, a, "|"); split($2, b, "|"); print $1 " | " b[n] (a[n] == b[n] ? "" : "  <-- differs") }' > "$here/../usage-patterns.txt"
wc -l "$here/../usage-patterns.txt"
