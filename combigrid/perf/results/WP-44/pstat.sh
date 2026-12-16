#!/bin/bash
# WP-44 (copy of WP-100's pstat.sh): perf stat of one e2e case (16 threads, N processes) for several snapshots.
# usage: pstat.sh CASE N SNAPSHOT...   (env THREADS=1 for a single thread)
cd "$(dirname "$0")/../../../.."
CASE=$1; N=$2; shift 2
T=${THREADS:-16}
EV=cycles,instructions,op_cache_hit_miss.op_cache_miss,op_cache_hit_miss.all_op_cache_accesses,ic_tag_hit_miss.instruction_cache_miss,L1-dcache-load-misses,l2_cache_req_stat.ic_dc_miss_in_l2,dTLB-load-misses,page-faults,ls_bad_status2.stli_other,ls_stlf
for s in "$@"; do
  S=combigrid/perf/.work/snapshots/$s
  for i in $(seq 1 "$N"); do
    if [ "$T" = 1 ]; then PL='{4}'; else PL=threads; fi
    env OMP_NUM_THREADS=$T OMP_PROC_BIND=close OMP_PLACES=$PL LD_LIBRARY_PATH=$S/lib \
      perf stat -x, -e $EV -o /tmp/claude-1000/wp44_pstat.txt $S/bin/perf_e2e --json --filter "^$CASE\$" \
      --warmups 1 --samples 3 > /tmp/claude-1000/wp44_e2e.json
    med=$(python3 -c "
import json, statistics
for l in open('/tmp/claude-1000/wp44_e2e.json'):
    if l.startswith('{'):
        print(round(statistics.median(json.loads(l)['metrics']['operator']) * 1e3, 1))
")
    printf "%-16s run%-2s op=%s " "$s" "$i" "$med"
    awk -F, '!/^#/ && NF>2 {printf "%s=%s ", $3, $1}' /tmp/claude-1000/wp44_pstat.txt; echo
  done
done
