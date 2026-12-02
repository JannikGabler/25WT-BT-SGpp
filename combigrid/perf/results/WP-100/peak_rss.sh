#!/bin/bash
# WP-100 part B: peak RSS of one e2e case per snapshot over N processes, with the default malloc
# configuration and with environment overrides (e.g. MALLOC_ARENA_MAX=1).
# usage: peak_rss.sh CASE N SNAPSHOT... ; env EXTRA="MALLOC_ARENA_MAX=1" for an override
cd "$(dirname "$0")/../../../.."
CASE=$1; N=$2; shift 2
for s in "$@"; do
  S=combigrid/perf/.work/snapshots/$s
  vals=()
  for i in $(seq 1 "$N"); do
    env OMP_NUM_THREADS=16 OMP_PROC_BIND=close OMP_PLACES=threads LD_LIBRARY_PATH=$S/lib $EXTRA \
      /usr/bin/time -f %M -o /tmp/claude-1000/wp100_rss.txt $S/bin/perf_e2e --json --filter "^$CASE\$" \
      --warmups 1 --samples 1 > /dev/null
    vals+=("$(cat /tmp/claude-1000/wp100_rss.txt)")
  done
  echo "$s ${EXTRA:-default}: ${vals[*]} KiB"
done
