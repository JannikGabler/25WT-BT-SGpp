#!/bin/bash
# WP-119: the set-operation cases have new names (WP-105 mi_set_insert / neighbours on MISet ->
# closure_insert / closure_neighbours on CTCoeffMIClosure), and ct_coeffs_* exist only in B: each
# case alone in its own process (perf.py run), 3 runs per snapshot and allocator; medians in the log.
cd "$(dirname "$0")/../../../../.." || exit 1
out=combigrid/perf/results/WP-119/micro-renamed.txt
: > "$out"
TUNED=glibc.malloc.trim_threshold=1073741824:glibc.malloc.mmap_threshold=33554432
for d in "d10/n4892" "d50/n17794" "d100/n22033"; do
  for pair in "WP-119-before:mi_set_insert" "WP-119-after:closure_insert" \
              "WP-119-before:neighbours" "WP-119-after:closure_neighbours" \
              "WP-119-after:ct_coeffs_batch" "WP-119-after:ct_coeffs_compute"; do
    snap=${pair%%:*}; kind=${pair#*:}
    for alloc in default tuned; do
      if [ $alloc = tuned ]; then export GLIBC_TUNABLES=$TUNED; else unset GLIBC_TUNABLES; fi
      for run in 1 2 3; do
        python3 combigrid/perf/scripts/perf.py run micro --snapshot "$snap" \
          --filter "^micro/dim_adapt_ref/$kind/cc/b1/$d\$" 2>&1 |
          grep -E "^\| micro|WARN" | sed "s|^|$snap $alloc run$run |" >> "$out"
      done
    done
  done
done
