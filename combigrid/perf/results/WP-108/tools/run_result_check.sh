#!/bin/bash
# Runs result_check of a snapshot under a 4 GB memory cap: run_result_check.sh SNAPSHOT > out.txt
here="$(cd "$(dirname "$0")" && pwd)"
repo="$(cd "$here/../../../../.." && pwd)"
export LD_LIBRARY_PATH="$repo/combigrid/perf/.work/snapshots/$1/lib"
exec systemd-run --user --scope -q -p MemoryMax=4G -p MemorySwapMax=0 "$repo/combigrid/perf/.work/WP-108/result_check_$1"
