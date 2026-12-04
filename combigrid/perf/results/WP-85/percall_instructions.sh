#!/bin/bash
# WP-85: user-space instructions per call of a micro case (see percall_instructions.md).
# Usage (repo root): percall_instructions.sh <case-regex> <snapshot>
case_re="$1"; snap="$2"; S=combigrid/perf/.work/snapshots/$snap
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
run() {
  OMP_NUM_THREADS=1 OMP_PLACES='{4}' OMP_PROC_BIND=close LD_LIBRARY_PATH=$S/lib \
    perf stat -x, -e instructions:u -o "$tmp/ps.txt" $S/bin/perf_micro --filter "$case_re" \
    --threads 1 --samples $1 --json 2>/dev/null > "$tmp/js.txt"
  echo "$(grep instructions "$tmp/ps.txt" | cut -d, -f1) $(grep -o '"batch":[0-9]*' "$tmp/js.txt" | cut -d: -f2)"
}
read i1 b1 < <(run 10); read i2 b2 < <(run 60)
python3 -c "print('$case_re $snap batch', $b1, $b2, 'instr/call %.0f' % (($i2-$i1)/(50*$b1)))"
