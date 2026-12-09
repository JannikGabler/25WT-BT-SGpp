#!/bin/bash
# L1 A/B of WP-119: every common micro/dim_adapt_ref case alone (one case per process), with the
# glibc default allocator and the tuned one (trim / mmap thresholds raised; LESSONS WP-105 / 118).
cd "$(dirname "$0")/../../../../.." || exit 1
out=combigrid/perf/results/WP-119/micro
mkdir -p "$out"
TUNED=glibc.malloc.trim_threshold=1073741824:glibc.malloc.mmap_threshold=33554432
for d in "d10/n4892" "d50/n17794" "d100/n22033"; do
  for kind in ${KINDS:-engine refine reconstruct reconstruct_state assign_unsorted assign_sorted assign_input_copy}; do
    for alloc in default tuned; do
      case=micro/dim_adapt_ref/$kind/cc/b1/$d
      name="$kind-${d%%/*}-$alloc"
      if [ $alloc = tuned ]; then export GLIBC_TUNABLES=$TUNED; else unset GLIBC_TUNABLES; fi
      for attempt in 1 2 3 4; do  # a report with foreign CPU load (WARN) is repeated
        python3 combigrid/perf/scripts/perf.py ab micro WP-119-before WP-119-after \
          --filter "^${case}\$" --save "$out" --name "$name" > "$out/$name.log" 2>&1
        grep -q "WARN: other processes" "$out/$name.log" || break
      done
      grep -E "^\| micro" "$out/$name.log" | head -1 | sed "s|^|$alloc |"
    done
  done
done
