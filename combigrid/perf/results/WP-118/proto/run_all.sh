#!/bin/bash
# Runs every WP-118 measurement case in its own process (1 thread, CPU 4), as perf.py's micro runs.
here="$(cd "$(dirname "$0")" && pwd)"
repo="$(cd "$here/../../../../.." && pwd)"
export LD_LIBRARY_PATH="$repo/combigrid/perf/.work/snapshots/WP-118-before/lib"
export OMP_NUM_THREADS=1 OMP_PROC_BIND=true OMP_PLACES='{4}'
run() { taskset -c 4 "$here/bench" "$@"; }
# TUNED=1: glibc keeps freed memory (no mmap / trim): separates allocator first-touch effects
[ "$TUNED" = 1 ] && export GLIBC_TUNABLES=glibc.malloc.trim_threshold=1073741824:glibc.malloc.mmap_threshold=33554432
for d in 2 3 5 10 20 50 100; do
  for k in engine_prod engine_proto engine_proto_fwd; do run $k $d; done
done
for d in 2 5 10 50 100; do
  for k in recon_prod recon_proto call0_prod call0_proto call0_kept insert_prod insert_proto nbr_prod nbr_proto; do run $k $d; done
done
for g in sg_d20_L5 sg_d10_L7 sg_d5_L10 sg_d2_L20 dsg_d20_L6 dsg_d15_L7 dsg_d3_L16 mivec_sg_d10_S12 mivec_dsg_d10_S12 mivec_dsg_d20_S10; do
  run gen $g 7
done
