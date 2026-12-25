#!/bin/bash
# Builds user_inputs.cpp against the snapshots WP-144-before (headers of the base commit) and WP-144-after (working tree), runs both in
# parallel parts (memory-capped; the results do not depend on the thread count because maxBulk is set) and compares them.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"; repo="$(cd "$here/../../../../.." && pwd)"; w="$repo/combigrid/perf/.work/wp144"
base="${BASE:-9ed6a19fa}"; mkdir -p "$w/old-src" "$w/ui"
[ -d "$w/old-src/combigrid" ] || git -C "$repo" archive "$base" base/src combigrid/src | tar -x -C "$w/old-src"
build() { g++ -std=c++23 -O2 -march=native -fopenmp -DUSE_EIGEN=1 -DUSE_ARMADILLO=1 $4 -I"$2/base/src" -I"$2/combigrid/src" "$here/user_inputs.cpp" \
  -o "$w/ui/$1" -L"$repo/combigrid/perf/.work/snapshots/$3/lib" -lsgppcombigrid -lsgppbase -Wl,-rpath,"$repo/combigrid/perf/.work/snapshots/$3/lib"; }
# Options: SHIFT=1 (control: f + 1), THETA=0 (bulkThreshold), STEP=4 (a quarter of the calls), TAG=<suffix of the output files>
export SHIFT THETA; which="${1:-both}"; vs=(old new); [ "$which" = both ] || vs=("$which")
for v in "${vs[@]}"; do [ $v = old ] && build old "$w/old-src" WP-144-before "" & [ $v = new ] && build new "$repo" WP-144-after -DNEW_LIBRARY & done; wait
rm -f "$w"/ui/{old,new}-[0-9]*.txt
# LD_LIBRARY_PATH beats the rpath: set it per version and check that each binary loads its own library
snap="$repo/combigrid/perf/.work/snapshots"; export old_lib="$snap/WP-144-before/lib" new_lib="$snap/WP-144-after/lib"
for v in "${vs[@]}"; do l="${v}_lib"; LD_LIBRARY_PATH="${!l}" ldd "$w/ui/$v" | grep -qF "${!l}/libsgppcombigrid.so" || { echo "wrong library for $v"; exit 1; }; done
export OMP_WAIT_POLICY=passive OMP_NUM_THREADS=1 w
for v in "${vs[@]}"; do for p in $(seq 0 ${STEP:-1} 111); do echo "$v $p"; done; done |
  systemd-run --user --scope -q --expand-environment=no -p MemoryMax=8G xargs -P 14 -I{} bash -c 'set -- {}; l="$1_lib"; LD_LIBRARY_PATH="${!l}" "$w/ui/$1" $2 112 ${SHIFT:-0} ${THETA:-0.5} > "$w/ui/$1-$2.txt"'
for v in "${vs[@]}"; do cat "$w"/ui/$v-[0-9]*.txt | sort > "$w/ui/$v${TAG:-}.txt"; wc -l "$w/ui/$v${TAG:-}.txt"; done
