#!/bin/bash
# WP-139c: runs the Boost suite of the current build with one process per top-level suite, JOBS (8) at a time.
# Usage (repo root): ptest.sh [repeat]. OMP_WAIT_POLICY=passive: same tests and thread counts, but waiting threads do not spin; with
# the default policy the oversubscription made the run about 7 times slower.
R="$PWD"; T="$R/combigrid/tests/test_combigrid_boost"; D=$(mktemp -d); export LD_LIBRARY_PATH="$R/lib" OPENBLAS_NUM_THREADS=1 OMP_WAIT_POLICY=passive T D r
"$T" --list_content 2>&1 | grep -E '^[^ ]' | tr -d '*' > "$D/suites"
for r in $(seq "${1:-1}"); do
  xargs -a "$D/suites" -P "${JOBS:-8}" -I{} bash -c '"$T" --run_test="{}" > "$D/{}.$r.log" 2>&1; echo "{} $?" >> "$D/status.$r"'
  echo "run $r: suites $(wc -l < "$D/suites"), ok $(grep -c ' 0$' "$D/status.$r"), logs in $D"
  grep -v ' 0$' "$D/status.$r" | while read -r s c; do echo "FAILED $s ($c)"; grep -h error "$D/$s.$r.log" | head -8; done
done
