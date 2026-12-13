#!/bin/bash
# Feature benchmarks of WP-106 (perf_dimension_adaptive_refinement of the in-tree normal build):
# pipeline cases at 16 and 1 threads, N(eps) traces, OMP_WAIT_POLICY passive vs. the default.
# Usage: run_feature.sh OUTDIR [pipelines|traces|waitpolicy]...
cd "$(dirname "$0")/../../../../.." || exit 1
out=$1
shift
mkdir -p "$out"
export LD_LIBRARY_PATH=$PWD/lib OMP_PROC_BIND=close OMP_PLACES=threads OPENBLAS_NUM_THREADS=1
B=combigrid/benchmarks/perf/perf_dimension_adaptive_refinement
for what in "$@"; do
  case $what in
    pipelines)
      $B --threads 16 --samples 5 --warmups 1 --json > "$out/pipelines-t16.jsonl"
      $B --threads 1 --samples 3 --warmups 1 --json --filter '/(cheap|c1us)/' > "$out/pipelines-t1.jsonl"
      ;;
    traces)
      for d in 10 50 100; do
        for g in gauss osc ppeak; do
          $B trace $g $d cheap 16 1000000 > "$out/trace-$g-d$d-cheap-t16.jsonl"
        done
        $B trace gauss $d c1us 16 1000000 > "$out/trace-gauss-d$d-c1us-t16.jsonl"
      done
      ;;
    waitpolicy)
      for policy in default passive; do
        if [ $policy = passive ]; then export OMP_WAIT_POLICY=passive; else unset OMP_WAIT_POLICY; fi
        $B --threads 16 --samples 5 --warmups 1 --json \
          --filter '/(cheap|c1us)/.*/n[0-9]+$' > "$out/waitpolicy-$policy-t16.jsonl"
      done
      unset OMP_WAIT_POLICY
      ;;
  esac
done
