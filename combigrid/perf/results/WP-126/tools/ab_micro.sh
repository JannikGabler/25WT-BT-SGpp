#!/bin/bash
# L1 A/B of WP-126: every listed micro case alone (one case per process), with the glibc default
# allocator and the tuned one (trim / mmap thresholds raised; LESSONS WP-105 / 118).
# Usage: [B=snapshot] [OUT=subdir] ab_micro.sh CASE... (full case names; B defaults to WP-126-after,
# OUT to micro)
cd "$(dirname "$0")/../../../../.." || exit 1
out=combigrid/perf/results/WP-126/${OUT:-micro}
mkdir -p "$out"
TUNED=glibc.malloc.trim_threshold=1073741824:glibc.malloc.mmap_threshold=33554432
for case in "$@"; do
  for alloc in default tuned; do
    name="$(echo "${case#micro/}" | tr '/' '_')-$alloc"
    if [ $alloc = tuned ]; then export GLIBC_TUNABLES=$TUNED; else unset GLIBC_TUNABLES; fi
    for attempt in 1 2 3 4; do  # a report with foreign CPU load (WARN) is repeated
      python3 combigrid/perf/scripts/perf.py ab micro WP-126-before "${B:-WP-126-after}" \
        --filter "^${case}\$" --save "$out" --name "$name" > "$out/$name.log" 2>&1
      grep -q "WARN: other processes" "$out/$name.log" || break
    done
    grep -E "^\| micro" "$out/$name.log" | head -1 | sed "s|^|$alloc |"
  done
done
