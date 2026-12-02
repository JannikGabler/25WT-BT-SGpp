#!/bin/bash
# WP-100: incremental build time (one combigrid .cpp edited -> recompile + LTO relink of the library
# and the perf binaries) per LTO flag variant, in the HEAD worktree of variant.py.
cd "$(dirname "$0")/../../../.."
WT=combigrid/perf/.work/worktrees/wp100-head
F=combigrid/src/sgpp/combigrid/operators/quadrature/quadrature.cpp
for flags in "" "-flto-partition=one" "-flto-partition=1to1"; do
  args=(scons -j16 SG_ALL=0 SG_BASE=1 SG_COMBIGRID=1 OPT=1 ARCH=avx2 USE_EIGEN=1 USE_ARMADILLO=1
        "CPPFLAGS=-march=native -flto=auto $flags" "LINKFLAGS=-march=native -flto=auto $flags"
        COMPILE_BOOST_TESTS=0)
  (cd "$WT" && git checkout -q --force HEAD -- . && "${args[@]}" > /dev/null 2>&1)   # full build
  for i in 1 2; do
    echo "// incremental build-time probe $i" >> "$WT/$F"
    s=$(date +%s.%N); (cd "$WT" && "${args[@]}" > /dev/null 2>&1); e=$(date +%s.%N)
    printf "flags='%s' incremental rebuild %d: %.0f s\n" "$flags" "$i" "$(echo "$e - $s" | bc)"
  done
  (cd "$WT" && git checkout -q --force HEAD -- .)
done
