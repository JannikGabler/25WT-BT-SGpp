#!/bin/bash
# Usage (repo root): cold_warm.sh <snapshot> <binary>; prints the tables for 1 and 16 threads
D="$PWD/combigrid/perf/.work/snapshots/$1/lib"
export LD_LIBRARY_PATH="$D" OPENBLAS_NUM_THREADS=1
for t in 1 16; do
  if [ $t = 1 ]; then export OMP_PLACES={4}; else export OMP_PLACES=threads OMP_PROC_BIND=close; fi
  export OMP_NUM_THREADS=$t
  for args in "1 -1 4 17" "2 -1 4 15" "2 3 10 12"; do
    echo "== $1, $t thread(s), d / offset / levels: $args"
    systemd-run --user --scope -q -p MemoryMax=6G "$2" $args
  done
done
