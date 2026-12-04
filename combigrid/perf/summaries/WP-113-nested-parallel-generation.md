# WP-113 — Complete-SG generation inside a caller's OpenMP parallel region (bug fix)

Status: PROPOSED · Date: 2026-12-04 · Base commit: 862b364e9
Recommendation: accept — fixes a silently wrong grid when a complete SG is generated in a caller's parallel region; outside such regions results are bitwise unchanged and runtime is neutral.
Machine: `perf.py calibrate` ratios e2e 1.005 (burst) / 1.001 (sustained), micro 1.003 / 1.005 (1.000 = as at baseline time)

## Change
- `complete_sparse_grid_generation.cpp: populateMIVec`: before, `#pragma omp parallel num_threads(nPartitions)` mapped partition k to `omp_get_thread_num() == k`. Now `#pragma omp parallel for num_threads(nPartitions) schedule(static) if (nPartitions > 1)` loops over the partitions. Every partition is filled for any team size: inside a caller's region with nested parallelism off (team of 1), with `max-active-levels` 0, or under a thread limit. Each MI is written at its own index, so order and content do not depend on the team. Outside parallel regions the mapping is the same as before (static schedule, team = number of partitions).
- Audit (every `#pragma omp` in `combigrid/src`): no other live code maps work to thread IDs or relies on the requested team size. Generation / MI-set tools (`paretoMaxima.hpp`, `downwards_closedness.hpp`, `combitech_coefficients.cpp`, `multiindex_vector_component_wise_max.hpp`), operators, `NodeStorage` (serial inside parallel regions) and `SparseGridBase` all use worksharing loops with per-index / per-partition storage. Orphaned `omp for` (DSG linear interpolation, `QuadWeightTable::computeAllRows`) runs only inside the operator's own region or behind its serial guard. Removed the stale `multiindex_vector_component_wise_max.tpp`: the same bug pattern, included nowhere and never built (no `.os` / `.lint`). The only other thread-ID uses are in commented-out code (see follow-ups).
- Same file: removed the now unused `<omp.h>`; added the missing copyright banner and final newline (cpplint flagged both once the file was re-linted). CLAUDE.md §6: new gotcha "never map work to `omp_get_thread_num()` assuming the requested team size".
- Files: `combigrid/src/sgpp/combigrid/tools/sparse_grid_generation_instructions/complete_sparse_grid_generation.cpp`, deleted `combigrid/src/sgpp/combigrid/tools/multiindex_vector/multiindex_vector_component_wise_max.tpp`, new `combigrid/tests/sparse_grid_generation_instructions/complete_sparse_grid_generation_team_size_test.cpp`, `combigrid/benchmarks/perf/perf_micro.cpp` (+1 case), `CLAUDE.md`.

## Gain vs. cost
- Gain: correctness. WP-85 reproducer (`results/WP-113/nested_gen_before_after.txt`): `CompleteSGGenInstr(12, 6)` inside `#pragma omp parallel` gave `equal=0`, quad 1.49999999999921 before the fix; after it gives `equal=1` and quad 1.5000000000420393, bitwise equal to outside. Runtime neutral: e2e suite sum 1.002x, `generation` sum over all 73 cases 178.8 → 174.8 ms (single cases within the ±20 ms / bimodal ms noise, none flagged).
- Memory: unchanged (geomean B/A 1.004, 0 `MEM+` / `MEM-`).
- API / functionality: none outside parallel regions (`perf_reference` output bitwise identical at 1 and 16 threads); inside a caller's region the grid is now correct (agreed bug fix, owner 2026-12-04).
- Maintainability / readability: simpler (no thread-ID arithmetic, −1 stale file); same pattern as `paretoMaxima.hpp`.

## Tests
- Pinning tests (passed on the unchanged code before the change): `CompleteSGGenInstr_full_multiindex_vector/*` (incl. `Large_Grid_Uses_Parallel_Generation`), `complete_sparse_grid_generation_instruction_test.cpp`, `grid_storage_pinning_test.cpp`; whole suite green on unchanged code.
- New: suite `complete_sparse_grid_generation_team_size`. It compares full / reduced MIs + coefficients, `SparseGrid` levels + coefficients and `DeltasSparseGrid` levels (in order, bitwise) with the generation outside any region, for (L, d) ∈ {(0,1), (7,1), (0,3), (3,2), (6,4), (8,6), (20,2), (9,5), (12,6)}. Cases: `Generation_Inside_Parallel_Region_Equals_Outside` (2-thread region, nested off, both threads generate concurrently); `…_Inside_Nested_Parallel_Region_…` (max-active-levels 2); `…_With_Inactive_Parallel_Regions_…` (`omp_set_max_active_levels(0)`: team 1, `omp_get_max_threads()` unchanged = more partitions than threads outside any region); `…_At_Fewer_Threads_…` (1, 2, 3 threads). On the unchanged code the first and third cases **failed** (36 checks: (8,6), (9,5), (12,6)), the other two passed. Portable: at 1 thread / without nesting they compare serial generations.
- Results: debug `test --repeat 3` ✓ · normal `test --repeat 3` ✓ · ASan n.a. (no memory / lifetime change).

## Reference check
- `perf.py refcheck`: WARN (1 and 16 threads), only the known accepted case `interp/sg/equi/b0/d2/L5/cos-shifted` (STATUS.md, also in WP-113-before). `perf_reference` output of before vs. after: bitwise identical at 1 and 16 threads (146 cases).

## Benchmarks (A = WP-113-before, B = WP-113-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread, `^micro/gen/`, 12 cases: all ~ noise, sum 335.47 → 335.03 ms, 1.001x); at 16 threads (`--threads 16`, report `micro_t16`) the parallel path:

| case | threads | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| micro/gen/complete_mis_with_coeffs/d20/L6 | 1 | 45.16ms | 45.27ms | 0.999 | [0.989, 1.009] |
| micro/gen/complete_mis_with_coeffs/d6/L12 (new) | 1 | 1.01ms | 1.01ms | 1.000 | [0.993, 1.006] |
| micro/gen/complete_mis_with_coeffs/d20/L6 | 16 | 42.22ms | 42.41ms | 0.994 | [0.987, 1.002] |
| micro/gen/complete_mis_with_coeffs/d6/L12 (new) | 16 | 2.47ms | 2.58ms | 1.105 | [0.904, 1.351] |

L2/L3 e2e (16 threads, full suite `.`, 0 `SLOWER`; 2 `faster` rows are DSG operator rows of untouched code = placement / noise):

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b1/d20/L5 | total | 213.85ms | 214.60ms | 1.004 | [0.984, 1.024] |
| quad/sg/equi-exp/b1/d20/L5 | generation | 7.63ms | 7.66ms | 0.956 | [0.707, 1.292] |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.139s | 1.138s | 1.003 | [0.996, 1.011] |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.30ms | 13.28ms | 0.994 | [0.947, 1.044] |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.299s | 1.302s | 0.996 | [0.987, 1.006] |
| quad/sg/cc-uq/b0/d10/L4 | generation | 3.96ms | 2.13ms | 1.356 | [0.854, 2.153] |

Sum of medians (total): suite A = 35.862 s, B = 35.803 s (1.002x); `expensive/` 15.677 → 15.674 s; cached 1.001 → 1.001 s · Full reports: `combigrid/perf/results/WP-113/` (`micro`, `micro_t16`, `e2e`, `refcheck.txt`)

Peak memory: no flagged case; largest B/A `interplin/dsg/equi/b1/d2/L16/p16384` 18.2 → 18.6 MiB (1.019x, within spread).
Geomean B/A = 1.004 · process floor A = 10.4 MiB, B = 10.7 MiB

## Attempts not kept
- none

## Profile shift / follow-ups
- Refinement (WP-103 …): complete-SG generation is now safe from callers' threads; the `MIVecSGGenInstr` path (closure, Pareto maxima, CT coefficients, DWC check) already was. Nothing blocks incremental MI-set growth.
- Parallel threshold too low: `CSG_MIN_MI_FOR_CONCURRENCY = 1000`, but `complete_mis_with_coeffs/d6/L12` takes 1.0 ms at 1 thread and 2.5 ms at 16 threads. `d20/L6` gains only 45 → 42 ms from 16 threads (population is not the bottleneck). Retune or drop the parallel population (small WP; only ms per generation).
- `populateMIVec`'s region is not wrapped in `ParallelExceptionCapture`: only `bad_alloc` (small `barPos` vectors) could escape and terminate. Pre-existing, no user code (as in WP-85's audit); low priority.
- Dead code: `multiindex_vector_component_wise_max.cpp` (entirely commented out) and the commented-out blocks in `paretoMaxima.cpp` / `sparse_grid_generation_node_lookup.cpp` still contain the thread-ID pattern; candidates for a cleanup.
- 61 of 297 tracked `combigrid/src` `.cpp`/`.hpp` files lack the copyright banner; cpplint reports it only when a file is re-linted (it appeared here). A one-off cleanup would avoid surprise warnings in later WPs.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
