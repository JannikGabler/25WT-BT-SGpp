#!/bin/bash
# Compares the perf_reference output of two snapshots bitwise at 1 and 16 threads.
# Usage (repo root): reference_diff.sh <snapshot A> <snapshot B>
set -euo pipefail
W=combigrid/perf/.work/snapshots; T=$(mktemp -d)
echo "perf_reference: $1 vs. $2"
for t in 1 16; do
  for s in "$1" "$2"; do
    LD_LIBRARY_PATH="$W/$s/lib" OMP_NUM_THREADS=$t OMP_PROC_BIND=close OMP_PLACES=threads \
      "$W/$s/bin/perf_reference" > "$T/$s.$t"
  done
  if cmp -s "$T/$1.$t" "$T/$2.$t"; then echo "t$t: bitwise identical ($(wc -l < "$T/$1.$t") lines)"
  else echo "t$t: DIFFERENT"; diff "$T/$1.$t" "$T/$2.$t" | cut -c1-300 | head -10; fi
done
