#!/bin/bash
# WP-128 crossover sweeps with the temporary sweep snapshot (gates from SGPP_GATE_<NAME>).
# Usage: run_sweeps.sh OUTDIR [csg|tg|ct|dwc|nodes|dsgglob|dsglin]...
# Every group runs at 1, 4 and 16 threads, with a small quadrature before every timed run
# ("prime": the OpenBLAS / spin-wait window after an operator call, as in perf_e2e), with the
# default OpenBLAS configuration and with OPENBLAS_NUM_THREADS=1.
# Needs the driver binary $B, built from the repo root against the sweep snapshot (not kept in git):
#   g++ -std=c++23 -O3 -march=native -fopenmp -w -I combigrid/src -I base/src \
#     combigrid/perf/results/WP-128/tools/gate_sweep.cpp -Lcombigrid/perf/.work/snapshots/WP-128-sweep/lib \
#     -lsgppcombigrid -lsgppbase -o combigrid/perf/results/WP-128/tools/gate_sweep
cd "$(dirname "$0")/../../../../.." || exit 1
out=$1
shift
mkdir -p "$out"
SNAP=combigrid/perf/.work/snapshots/WP-128-sweep
export LD_LIBRARY_PATH=$PWD/$SNAP/lib OMP_PROC_BIND=close OMP_PLACES=threads
B=combigrid/perf/results/WP-128/tools/gate_sweep
S=1000000000000
T=1,4,16

run() {  # file args...
  local f=$1
  shift
  for blas in default 1; do
    if [ $blas = 1 ]; then export OPENBLAS_NUM_THREADS=1; else unset OPENBLAS_NUM_THREADS; fi
    "$B" "$@" threads $T prime | sed "s/^/blas=$blas /" >> "$out/$f"
  done
  unset OPENBLAS_NUM_THREADS
}

for what in "$@"; do
  case $what in
    csg)
      for c in "6 8" "6 12" "10 8" "20 6" "50 4" "100 3"; do
        run csg.txt csg $c gate SGPP_GATE_CSG 1000,$S reps 21
      done ;;
    tg)
      for k in sg dsg; do
        for c in "10 5" "10 7" "20 5" "20 6" "50 4" "100 3"; do
          run tg.txt $k $c b 1 nodes equi gate SGPP_GATE_TG 1000,2500,10000,$S reps 15
        done
      done ;;
    ct)
      for c in "5 16 n 1000" "10 12 n 1000" "15 10 n 300" "20 7 n 300" "20 10 n 300" "15 6 n 300"; do
        run ct.txt mivec $c gate SGPP_GATE_CT 250,1000,10000,$S reps 15
      done ;;
    dwc)
      for c in "10 6" "10 8" "20 6" "100 3"; do
        run dwc.txt dwc $c gate SGPP_GATE_DWC 1000,10000,$S reps 15
      done ;;
    nodes)
      for c in "2 20 nodes cc b 0" "2 20 nodes equi b 0" "5 10 nodes cc b 0" "3 16 nodes cheb1 b 0" "2 14 nodes cc b 0"; do
        run nodes.txt sg $c gate SGPP_GATE_NODES 0,16384,$S reps 15
      done ;;
    dsgglob)
      for cost in cheap c1us c100us; do
        for c in "1 2" "1 4" "1 6" "2 2" "2 3" "2 4" "3 2" "3 3" "5 2"; do
          r=41; [ $cost = c100us ] && r=11
          run dsgglob.txt interp $c b 0 cost $cost gate SGPP_GATE_DSGGLOB 0,128,$S reps $r
        done
      done ;;
    dsglin)
      for cost in cheap c1us c100us; do
        for c in "1 3" "1 6" "2 2" "2 4" "2 6" "3 3" "4 2" "5 3" "8 2"; do
          r=41; [ $cost = c100us ] && r=11
          run dsglin.txt interplin $c b 1 nodes equi cost $cost gate SGPP_GATE_DSGLIN 0,640,$S reps $r
        done
      done ;;
    tg2)  # sweep build 2 (full-team population)
      for k in sg dsg; do
        for c in "10 3" "10 4" "5 8" "10 5" "15 4" "10 6" "10 7"; do
          run tg2.txt $k $c b 1 nodes equi gate SGPP_GATE_TG 500,1000,2500,10000,$S reps 21
        done
      done ;;
    nodes2)  # sweep build 2
      for c in "2 20 nodes cc b 0" "5 10 nodes cc b 0" "3 16 nodes cheb1 b 0" "2 14 nodes cc b 0" "2 12 nodes cc b 0" "3 10 nodes cc b 0"; do
        run nodes2.txt sg $c gate SGPP_GATE_NODES 0,4096,16384,$S reps 21
      done ;;
    ct2)
      for c in "15 6 n 300" "10 6 n 100" "10 5 n 100" "5 8 n 100" "20 5 n 100" "10 8 n 300"; do
        run ct2.txt mivec $c gate SGPP_GATE_CT 100,250,500,1000,$S reps 21
      done ;;
    dwc2)
      for c in "10 3" "10 4" "5 8" "10 5" "10 6"; do
        run dwc2.txt dwc $c gate SGPP_GATE_DWC 250,1000,2500,10000,$S reps 21
      done ;;
    nodes3)  # sweep build 2: small batches (cc: cos per node, equi: cheapest)
      for c in "2 3 nodes cc b 0" "2 6 nodes cc b 0" "2 8 nodes cc b 0" "2 10 nodes cc b 0" "1 12 nodes cc b 0" "2 8 nodes equi b 0" "2 10 nodes equi b 0" "5 5 nodes cc b 0"; do
        run nodes3.txt sg $c gate SGPP_GATE_NODES 0,1024,2048,4096,16384,$S reps 21
      done ;;
    csg3)  # sweep build 2 (full team): below the gate
      for c in "10 4" "4 12" "6 8"; do  # fewer than 2 x 500 MIs: one partition anyway
        run csg3.txt csg $c gate SGPP_GATE_CSG 1000,$S reps 31
      done ;;
  esac
done
