# WP-139c, part C: protected patch 2 (growth functions as objects)

Renames only: `setLvl2GPCntFunc(doublingLvl2GPCntFunction)` → `setGrowthFunction(DoublingGrowth())` (likewise linear) and the includes in
`benchmarks/perf/perf_problems.hpp` and `benchmarks/multiindex_vector/multiindex_vector_benchmark.cpp`. The benchmarks do not compile
without it. It belongs to the change of the library: rejecting WP-139c has to undo it, too (`perf.py reject --apply` does).

From the repo root, in a terminal outside of Claude Code:

```bash
git apply combigrid/perf/results/WP-139c/growth/protected.patch
python3 combigrid/perf/scripts/perf.py verify    # must list exactly these two files as modified
python3 combigrid/perf/scripts/perf.py protect --authorized-by-owner
```

Do not commit it on its own: without the rest of the change the old library has no `setGrowthFunction`.
