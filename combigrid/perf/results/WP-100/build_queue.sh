#!/bin/bash
# WP-100: sequential variant builds (name|base|flags|patches); used for the static placement matrix.
cd "$(dirname "$0")/../../../.."
R=combigrid/perf/results/WP-100
PD=$R/patches
OLD=45640c71f  # WP-99-before (row loop .lto_priv + endbr64 with default flags)
while IFS='|' read -r name base flags patches; do
  [ -z "$name" ] && continue
  [ -d combigrid/perf/.work/snapshots/$name ] && { echo "skip $name"; continue; }
  pargs=(); for p in $patches; do pargs+=("$PD/$p.diff"); done
  [ "$base" = old ] && base=$OLD
  echo "=== $name base=$base flags='$flags' patches='$patches'"
  .venv/bin/python $R/variant.py "$name" --base "$base" --flags="$flags" ${pargs:+--patch "${pargs[@]}"} 2>&1 | tail -2
  .venv/bin/python $R/placement.py "$name"
done < "$1"
