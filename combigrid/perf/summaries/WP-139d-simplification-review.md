# WP-139d — Simplification review of the complete combigrid module

Status: PROPOSED · Type: refactoring / clean-up (list agreed with the owner first, then implemented in three groups, each reviewed) · Date: 2026-12-24 · Base commit: 4aebad9b6 (groups 1 and 2 are committed: 0dfaa77f3, e21a9896e; group 3 is in the working tree)
Recommendation: accept — 2,982 lines (8 %) less in `src`, fewer concepts, all results bitwise unchanged, no regression; d = 100 grids are generated 1.1–1.2x faster, 2.0–2.2x with many threads generating at once.
Machine: `perf.py calibrate` ratios e2e 1.006 / 1.000, micro 0.997 / 1.000

## Change
Item numbers: [simplifications.md](../results/WP-139d/simplifications.md) (the list with reasons); decisions and details per group: [decisions.md](../results/WP-139d/decisions.md).
- **Group 1, dead code and fixes** (1–4, F1, F2): files and functions without a user removed (among them `bounding_boxes/`, `power.hpp`, the mutable grid-point iterator, `evaluateNormalized…`, `resize`, `getUniqueNodeFamilies`, `getNeighborsForLinInterpolation`). `MI::toLinearIndex` was wrong for unequal extents: fixed. Points of the wrong size (DSG) and lists of the wrong length throw `std::invalid_argument`.
- **Group 2, grid definition and generation** (5, 7, 9–11): objects without data members exist once per class and are not counted (`SharedObject`); `CTCoeffStrategy` is a value like `NodeFamily` (no `clone`, prototype, `unique_ptr`, `%shared_ptr`); complete-grid generator rewritten (`tools/concurrency` gone); one Gray-code walk over the backward box (`tools/multiindex/backward_box.hpp`); `NodeFamilyBase` has 5 instead of 12 generating functions.
- **Group 3, operators** (6, 8, 12, 13): one SG quadrature kernel for the operator and the gain indicator (`QuadratureContext`, `QuadratureScratch`, `tensorGridQuadrature` gone); one parallel loop `tools::parallel::forEachWithScratch` for all operators but the DSG linear interpolation and for the indicators (`forEachInBatch` gone); `GlobalInterpContext` used by both grid types; small leftovers (`TensorGrid` stores spans, one constructor for `SourceFunc` / `VectorSourceFunc`, …).
- **Owner, after the review of group 2**: strategies moved to `ct_coeff_strategies/`; tolerance of a too strict test fixed.
- Documentation: CLAUDE.md §2 / §6, module-reference.md, python-bindings.md, Doxygen. Protected patch `results/WP-139d/power/` (one unused include): applied and rehashed by the owner, committed with group 1.

## Gain vs. cost
| `*.cpp` + `*.hpp` | files before → after | lines | without comments / blank lines |
|---|---|---|---|
| `src` | 325 → 310 | 35,401 → 32,419 (−2,982) | 17,034 → 15,851 (−1,183) |
| `tests` | 104 → 109 | 35,022 → 35,190 (+168) | 27,051 → 27,154 (+103) |

- Performance: e2e neutral (sums 0.998x–1.004x). Generation faster (table below); the interpolation on some small grids up to 1.12x (micro).
- Memory: geomean B/A 0.989; 3 MEM−, no MEM+.
- API (agreed): C++ and Python `setCTCoeffStrategy(MyStrategy())`; `getCTCoeffStrategy()` returns a `CTCoeffStrategy` (Python: compare with `==`, not `isinstance`). `genNodesWithBoundary`, `genDeltaNodesWithBoundary` and the boundary flag of `genDeltaNodes` are gone, as are the functions of item 4. Custom indicators (C++): `forEachWithScratch` instead of `forEachInBatch`.
- Behavior: two objects of a custom class **without data members** are now always equal, also if its `==` compares addresses. Tensor grids of different dimensionality compare as unequal (before: exception).

## Tests
- Pinned before the change: whole suite, 195 reference records at 1 and 16 threads, the operator pin of WP-139c.
- New: `multiindex_test`, `invalid_arguments_test`, `shared_object_test`, `backward_box_test`, `for_each_with_scratch_test`; the generator against handwritten orders and 1 vs. 2 / 3 / 8 / 16 threads. Removed with their functions: tests of deleted internals.
- Results on the final code (774 cases in 156 suites): debug ×3 ✓ · normal ×3 ✓ · ASan ×1 ✓ (no reports) · Python ✓ (`python_check.py`, 14 / 14 examples).
- Fixed on request: `barycentric_formula/trivial_cases` failed for 3 % of the clock seeds, before this work package too (the same 44 of 1501 seeds): relative tolerance 1e-14 on a value that may be close to 0.

## Reference check
- `perf.py refcheck`: OK (1 and 16 threads, 195 records). All records **bitwise equal** to the state before; so are the 12,860 results of the operator pin (all operators, families, boundary offsets, both grid types).

## Benchmarks (A = WP-139d-before, B = WP-139d-after; speedup = A/B, > 1 is faster)
L1 micro (reports `micro-t1`, `micro-t16`, `micro-t16-gen`, `micro-t16-repeat*`):

| case | threads | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| gen/sg_concurrent/cc/b1/d100/L1 | 16 | 6.17 ms | 2.80 ms | 2.200 | [2.146, 2.255] |
| gen/dsg_concurrent/cc/b1/d100/L1 | 16 | 6.30 ms | 2.97 ms | 2.047 | [1.875, 2.235] |
| gen/sg/cc/b1/d100/L0 · L1 | 16 | 15.8 · 55.1 µs | 13.2 · 49.7 µs | 1.185 · 1.108 | [1.156, 1.215] · [1.091, 1.125] |
| gen/complete_closure d6/L12 · d20/L6 | 16 | 98.6 µs · 2.40 ms | 68.7 µs · 2.10 ms | 1.449 · 1.141 | [1.414, 1.486] · [1.093, 1.190] |
| interp/dsg/equi/b0 d2/L1 · d3/L2 | 16 | 8.47 · 12.2 µs | 7.62 · 11.3 µs | 1.117 · 1.104 | [1.101, 1.133] · [1.070, 1.140] |
| quad/process_all_tgs/cc/b1/d10/L5 | 1 | 43.9 ms | 43.4 ms | 1.022 | [0.992, 1.054] |
| dim_adapt_ref/closure_insert/cc/b1/d100 | 1 | 38.6 ms | 38.1 ms | 1.009 | [0.999, 1.019] |
| quad/operator/equi/b0/d2/L16 (repeat, 12 rounds) | 16 | 11.86 ms | 12.13 ms | 0.982 | [0.976, 0.988] |
| interp/dsg_fresh_index/equi/b0/d2/L1 (repeat) | 16 | 37.3 µs | 40.1 µs | 0.941 | [0.909, 0.974] |

The last two and `quad/operator/cc/b2/d2/L16` (0.989x) are the only slowdowns that repeated at 16 threads; `gen/complete_closure/d6/L12` at 1 thread is 0.96x (+16 µs; 1.05x with a fixed mmap threshold; measured for group 2). The instruction counts of the last two at 1 thread are unchanged (≤ 0.2 %), so they are code placement and thread timing, not work; the neighbours of the second one (d1, d3) are 1.04–1.05x.

L2/L3 e2e (16 threads, 5 rounds, report `e2e`):

| group (`total`) | A | B | speedup |
|---|---|---|---|
| suite | 35.210 s | 35.285 s | 0.998 |
| expensive/ · cached | 15.669 · 1.008 s | 15.665 · 1.006 s | 1.000 · 1.001 |
| refine/ · expensive | 1.227 · 1.201 s | 1.226 · 1.197 s | 1.001 · 1.004 |

Significant single cases, `total`: 0.994x–0.996x (`quad/dsg/equi-exp/b0/d3/L16`, `quad/dsg/cc-uq/b0/d7/L10`) to 1.024x (`refine/sg/cc-gauss/b1/d100/…/s1/n1M/c1us`). `mivec/sg/…/d15/S10` (20.6 → 101 ms in the report, CI [0.18, 1.57]) is the known bimodal case (LESSONS: a stall of ≈ 75 ms in the first parallel region of some processes): 15 rounds (`e2e-repeat-mivec`) give 7 of 15 stalled processes before and 8 of 15 after, operator 0.998x.

Peak memory: geomean B/A = 0.989; MEM−: `refine/sg/cc-gauss/b1/d100/…/s1/n1M/c1us` 31.3 → 28.1 MiB, `refine/dsg/…/d100/…/then-quad-osc` 48.8 → 46.4 MiB, `interp/dsg/cc/b0/d2/L12/p64` 16.0 → 15.2 MiB.

## Attempts not kept
- Coefficient strategy with a new scratch vector per insertion: `closure_insert` 0.93–0.96x, engine 0.96–0.98x; one `thread_local` vector: 0.99–1.01x.
- `hash()` for node families (asked in the prompt): not recommended, [family-hash.md](../results/WP-139d/family-hash.md).

## Not done from the list
- 14 (`MI` / `MIView` / `MIRef`: one set of comparisons, ≈ −200 lines): own small work package. 15 (`FlatNestedVec`): stays a general container (owner). 16 (one radix sort of level rows): WP-135.
- Recommended against, with reasons: section "Recommended against" of the list.

## Profile shift / follow-ups
- WP-110 can use `forEachInBackwardBox` and `NodeWeightTable::extend` as they are.
- LESSONS candidate: a `shared_ptr` made by the aliasing constructor from an empty owner has no control block: sharing without a counter.

## Revert
Groups 1 and 2 are commits (`git revert e21a9896e 0dfaa77f3`); group 3: `python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`).
