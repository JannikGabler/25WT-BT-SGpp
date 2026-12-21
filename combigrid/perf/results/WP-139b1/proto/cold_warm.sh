#!/bin/bash
# Usage (repo root): cold_warm.sh <snapshot> <binary> <max level>; compile cold_warm.cpp against the headers of the snapshot.
export LD_LIBRARY_PATH="$PWD/combigrid/perf/.work/snapshots/$1/lib" OPENBLAS_NUM_THREADS=1
for t in 1 16; do
  if [ $t = 1 ]; then export OMP_PLACES={4}; else export OMP_PLACES=threads OMP_PROC_BIND=close; fi
  export OMP_NUM_THREADS=$t
  for args in "cc 1 -1 4 $3" "cheb1 1 -1 4 $3" "cheb1 1 0 4 $3"; do
    echo "== $1, $t thread(s), nodes / d / offset / levels: $args"
    systemd-run --user --scope -q -p MemoryMax=6G "$2" $args
  done
done
