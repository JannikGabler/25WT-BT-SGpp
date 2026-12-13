#!/bin/bash
# L1 A/B of WP-106 (copy of WP-122's script): every listed micro case alone (one case per process), with the glibc default
# allocator and the tuned one (trim / mmap thresholds raised; LESSONS WP-105 / 118).
# Usage: ab_micro.sh A B OUTDIR CASE... (snapshots, output directory, full case names)
cd "$(dirname "$0")/../../../../.." || exit 1
a=$1 b=$2 out=$3
shift 3
mkdir -p "$out"
TUNED=glibc.malloc.trim_threshold=1073741824:glibc.malloc.mmap_threshold=33554432
for case in "$@"; do
  for alloc in default tuned; do
    name="$(echo "${case#micro/}" | tr '/' '_')-$alloc"
    if [ $alloc = tuned ]; then export GLIBC_TUNABLES=$TUNED; else unset GLIBC_TUNABLES; fi
    for attempt in 1 2 3 4; do  # a report with foreign CPU load (WARN) is repeated
      python3 combigrid/perf/scripts/perf.py ab micro "$a" "$b" \
        --filter "^${case}\$" --save "$out" --name "$name" > "$out/$name.log" 2>&1
      grep -q "WARN: other processes" "$out/$name.log" || break
    done
    grep -E "^\| micro" "$out/$name.log" | head -1 | sed "s|^|$alloc |"
  done
done
