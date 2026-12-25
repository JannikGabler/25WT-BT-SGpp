#!/bin/bash
# WP-110: error of interpolate vs. evaluations with the library indicators (perf_dimension_adaptive_refinement trace-interp).
# Usage (repo root, normal build): run_traces.sh <out.jsonl>. 16 threads, one run at a time.
B=combigrid/benchmarks/perf/perf_dimension_adaptive_refinement; export LD_LIBRARY_PATH="$PWD/lib" OPENBLAS_NUM_THREADS=1 OMP_PROC_BIND=close OMP_PLACES=threads; : > "$1"
for f in gauss osc ppeak expc; do for c in "2 cheap 16 4000 8" "5 cheap 16 30000 8" "10 cheap 16 60000 8" "50 cheap 16 100000 6" "100 cheap 16 100000 6"; do "$B" trace-interp $f $c >> "$1"; done; done
"$B" trace-interp borehole 8 cheap 16 30000 8 >> "$1"
