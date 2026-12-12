# WP-126 — Pre-cleanup 3: one landscape for multi-index lists (`MIVec`) and sets (`MIDownwardsClosure`)

Status: PROPOSED · Type: refactoring / clean-up · Date: 2026-12-12 · Base commit: 94aae41d2
Recommendation: accept: the owner's points are implemented as agreed. `MIVec` is a plain container whose only set property is the read-only `isDownwardsClosed()` (also on `MIVecView`); everything else about sets is a member of `MIDownwardsClosure`; the closure stores the level sums; the sort is renamed `sortLargestFirst`. src −991 lines net, results bitwise, e2e neutral (suite 1.000x, `expensive/` 1.000x, OpenBLAS = 1 subset 1.000x). Cost: shuffled DSG assignment 0.96x tuned, and +0.6 MiB on some small e2e cases (level sums kept per MI).
Machine: `perf.py calibrate` 1.011 / 1.000 (e2e), 0.997 / 0.998 (micro) before the final A/Bs (1.003 / 0.999 / 1.002 / 1.006 at the start)

## Change
Owner points and decisions are quoted in `results/WP-126/decisions.md`. The owner's inheritance question (closure derived from `MIVec`?) was settled as composition: `MIVec`'s write interface would break the closure's invariants. Owner answers: Python option (i) (methods removed, closure bindings with WP-107), level sums as `LvlType`, colex generator deleted, `moveMI` removed, `levels()` → `getMIs()` returning a view, `CTCoeffMIClosure`'s `LvlMIVec` constructors kept. After the review, the owner moved the closedness check from a static of the closure to the list types ("technically more related to MIVec / MIVecView"; Python `LvlMIVec.isDownwardsClosed()` kept). The owner applied `results/WP-126/protected-files.patch` (`perf_reference.cpp`, `benchmarks/multiindex_vector`) and `protected-files-2.patch` (`benchmarks/multiindex_vector`) and rehashed.
- **`MIVec` = container**: removed `downwardsClosure`, `componentWiseMax`, `paretoMaxima`, `moveMI` (use `vec[d] = vec[s]`) and the cache machinery: no cache clearing on every non-const access, copy is `= default`; it got the copyright banner. The read-only check `MIVecView::isDownwardsClosed()` (d lookups per MI on a temporary index, parallel ≥ 10 000; `MIVec` forwards) calls `tools::isDownwardsClosed`, implemented in `tools/multiindex_vector/downwards_closedness.cpp` and explicitly instantiated for `unsigned int`, so the list headers include no hashing or OpenMP code.
- **`MIDownwardsClosure` answers every set question**:
  - new `sameSet(other)` (used by `MIVecSGGenInstr::operator==`);
  - new level sums `getLvlSum(idx)` / `getLvlSums()`, `LvlType`;
  - `levels()` → `getMIs()` returning `LvlMIVecView`;
  - one neighbour lookup, `misc::findNeighbourRow` (`miscellaneous/hashing/mi_neighbour_lookup.hpp`), shared by the closure's lookups and the closedness check of lists (`misc::MIVecNeighbourIndex` deleted);
  - the closing constructor computes maxima and level sums in one pass over the final set (serial below `MIN_TG_FOR_CONCURRENCY`, array-section max reduction above it).
- **Sort**: `CTCoeffMIClosure::sortTensorGrids(nGP, lvlSums)` → `sortLargestFirst(nGP)`. `computeMetaValues` no longer computes level sums, and `largestFirstOrder` takes `span<const LvlType>`.
- **`tools::permuteRows(order, visited, arrays...)`** moves several arrays in one cycle walk. The closure permutes levels, level sums and maximal flags together, which keeps the extra array cheap (see "Attempts not kept").
- **Deleted**:
  - `tools/downwards_closedness.hpp` (including the colex generator `genMIVecDownwardsClosure`), `tools/paretoMaxima.hpp` (including the pairwise algorithm for non-closed lists), the component-wise max helpers;
  - the dead `multiindex_bounding_box_generation.*`, `multiindex_domination.*` and `multiindex_hash.hpp`;
  - `constants::mi_vec::CWM_*` / `PM_*`.
- Files: src 24 changed + 3 new (+422 −1 413), tests 17 changed + 1 new (+746 −878; 2 suites moved with `git mv` to `tests/multiindices/`), benchmarks 2 non-protected + 2 protected (owner), `MultiIndex.i` (−19), docs `claude/module-reference.md`, `claude/python-bindings.md`. `CLAUDE.md` §6 (2 lines, owner-agreed).

## Gain vs. cost
- Gain: the goal is met. One type per concept (list vs. set); 10 files and 4 MIVec members fewer; one neighbour lookup, one closing algorithm, one closedness check; the sort and the meta pass are simpler. Generating complete grids is faster: micro 1.15–1.22x at d15 / d20 (1 thread), 1.09–1.13x at 16 threads (`micro-gen-t16-v3.txt`).
- Cost: every permutation now also moves the level sums.
  - `gen/dsg_assign_shuffled` d20 / d15: 0.958 / 0.951x tuned (+1.9 / +1.4 ms; default allocator 0.900 / 1.102x). This is the worst case of the sort: a fully shuffled closure.
  - refinement: `assign_unsorted` d100 0.975x tuned, `refine` d100 0.991x tuned, `refine_steps10` 0.993–1.015x, `closure_insert` 0.994–0.999x tuned.
  - moving the closedness check to the list types (the lookup is now a shared header template instead of TU-local): `closing_ctor` d5 / d10 0.975x and `gen/mivec_sg` d10 0.993x vs. the TU-local variant, with the same calls (lookup out of line in both) and 2–3.4x the i-cache misses → placement (`micro-lookup-move.txt`). Against the before snapshot `closing_ctor` is 0.97–1.15x and `gen/mivec_*` 0.99–1.02x.
  - `gen/complete_closure/d6/L12` 0.93–0.94x (+21 µs): the level sums moved from the grid's meta pass into the closure. The grid-level small cases are neutral.
- Memory: geomean B/A 1.007 (full suite) and 1.013 (OpenBLAS = 1 subset). MEM+ flags: `mivec/sg/cc-exp/b1/d5` 13.2 → 13.8 MiB (full suite), `quad/sg/equi-exp/b1/d15/L6` 14.4 → 15.0 MiB (subset); the earlier runs flagged `d20/L5` and `mivec/…/d10` (+0.4…0.5 MiB) instead. Cause: the persistent 4 B per MI of the level sums, replacing a temporary 8 B per MI in `computeMetaValues`. No MEM−.
- API / functionality (as agreed): `MIVec` and Python `LvlMIVec` lose `downwardsClosure`, `componentWiseMax`, `paretoMaxima`, `moveMI` and `clearCachedValues` (`isDownwardsClosed` stays, now also on `MIVecView`). Renames: `levels()` → `getMIs()` and `sortTensorGrids` → `sortLargestFirst`. New: `sameSet`, `getLvlSum(s)`. Pareto maxima of a list = the maximal MIs of its closure.
- Maintainability: `multiindex_vector.hpp` 736 → 546 lines. The closure's docs now state that it is *the* set type.

## Tests
- Pinning (3/3 debug on the unchanged tree): `multiindex_vector_*` (container, algorithms, view, closure, closedness, component-wise max / Pareto), `mi_downwards_closure`, `ct_coeff_mi_closure`, `mi_closure_order`, `regular_ct_coeff_strategy`, the grid closure-storage / storage / construction / order suites, generation and equality suites, refine tests.
- Moved / new:
  - `MIVec_isDownwardsClosed` (same file and cases; checks `MIVec` and `MIVecView` agree; new subview case);
  - `mi_downwards_closure_construction` (closing constructor vs. a brute-force closure, its documented order, maxima / level sums at 1 / 3 / all threads);
  - `mi_downwards_closure_max_lvls` / `_pareto_maxima` (Pareto maxima of lists = maximal MIs of their closures, against brute force);
  - `permute_and_same_set`;
  - `MIVec_copy_and_move` (`vec[d] = vec[s]` replaces `moveMI`);
  - `tools_permute_rows` (several arrays, widths and types in one walk);
  - level sums checked in `checkMetaValues`; the CT test oracle now takes views.
- Results (final tree): debug `--repeat 3` ✓ (≈ 170 s per run, before 173 s) · normal `--repeat 3` ✓ (≈ 48 s) · ASan ✓ · `SG_PYTHON=1` ✓, 12/12 Python examples ✓, `results/WP-126/python_checks.py` ✓ (WP-121's script now fails on the removed `LvlMIVec.paretoMaxima`, as intended).

## Reference check
- `perf.py refcheck`: WARN at 1 and 16 threads, the same 3 `cos-shifted` interpolation lines as the before snapshot (pre-existing since WP-120). `perf_reference` diff before / after: **0 lines** at 1 and 16 threads (146 records; the patched reference computes the same closure hash).

## Benchmarks (A = WP-126-before, B = WP-126-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread, one case per process; default allocator, tuned in parentheses; all 44 in `micro-summary.txt`):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| gen/complete_closure/d20/L6 | 8.78 ms | 7.23 ms | 1.211 (1.210) | [1.197, 1.226] |
| gen/dsg/equi/b1/d20/L6 | 19.00 ms | 16.44 ms | 1.155 (1.162) | [1.147, 1.163] |
| gen/sparse_grid/cc/b1/d20/L5 | 4.22 ms | 3.66 ms | 1.153 (1.146) | [1.142, 1.163] |
| gen/mivec_sg/cc/b1/d10/S12/n1000 | 10.67 ms | 10.49 ms | 1.017 (1.017) | [1.006, 1.028] |
| gen/dsg_assign_shuffled/equi/b1/d20/L6 | 47.09 ms | 52.51 ms | 0.900 (0.958) | [0.894, 0.905] |
| gen/complete_closure/d6/L12 | 355.0 µs | 376.7 µs | 0.942 (0.942) | [0.936, 0.948] |
| mivec/closing_ctor/d20/S7/n300 (new) / d5/S16/n1000 | 243.9 µs / 1.46 ms | 220.0 µs / 1.50 ms | 1.107 / 0.971 (1.153 / 0.986) | [1.095, 1.118] / [0.965, 0.976] |
| dim_adapt_ref/refine_steps10 d10 / d50 / d100 | 15.96 / 81.34 / 154.7 ms | 16.16 / 81.89 / 155.9 ms | 0.993 / 0.996 / 0.994 (1.015 / 0.993 / 0.995) | noise |
| dim_adapt_ref/assign_unsorted d100 | 14.95 ms | 15.89 ms | 0.943 (0.975) | [0.936, 0.951] |
| dim_adapt_ref/closure_insert d50 / d100 | 19.28 / 38.33 ms | 19.49 / 38.31 ms | 0.979 / 1.003 (0.998 / 0.994) | noise |
| dsg/prepare/equi/b1/d20/L6 | 95.84 ms | 95.64 ms | 1.002 (1.002) | noise |

L2/L3 e2e (16 threads, full suite, 5 rounds, no load WARN; `e2e.md`, OpenBLAS = 1 subset `e2e-openblas1.md`; 10 / 16-round generation checks on the code before the closedness move: `e2e-gen16t-r10-v3final.md`, `e2e-dsg-gen-r16-v3final.md`):

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d7/L7 | generation | 477.4 µs | 395.6 µs | 1.221 | [1.149, 1.298] |
| mivec/sg/cc-exp/b1/d20/S7/n300 (OpenBLAS = 1) | total / generation | 2.32 ms / 589.3 µs | 2.13 ms / 455.0 µs | 1.097 / 1.262 | [1.087, 1.107] / [1.217, 1.310] |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 4.51 ms | 4.36 ms | 1.038 | [1.025, 1.050] |
| mivec/sg/cc-exp/b1/d5/S16/n1000 (full / OpenBLAS = 1) | generation | 1.61 / 1.51 ms | 1.49 / 1.59 ms | 1.083 / 0.950 | [1.063, 1.103] / [0.937, 0.964] |
| quad/dsg/equi-exp/b1/d20/L6 | generation / total | 12.67 ms / 1.147 s | 13.29 ms / 1.151 s | 0.940 / 0.996 | [0.889, 0.993] / [0.993, 1.000] |
| quad/dsg/equi-exp/b1/d15/L7 (16 rounds, v3) | generation | 5.17 ms | 5.44 ms | 0.941 | [0.834, 1.061] |

Sum of medians: suite A = 36.407 s, B = 36.393 s (1.000x, +14 ms) · `expensive/` 15.687 → 15.691 s (1.000x) · OpenBLAS = 1 subset 28.886 → 28.893 s (1.000x). No operator metric changed in these runs (in the v3 runs two untouched operators read 0.993x with equal instruction counts: `perf-stat-operators.txt`). 16-thread generation of the large DSG grids stays noisy around 0.94–0.98x in single runs; 16 rounds and the 16-thread micro (1.09–1.13x faster, `micro-gen-t16-v3.txt`) put it within noise. Process floor 10.1 / 10.6 MiB (full suite) and 9.7 / 10.0 MiB (subset).

## Attempts not kept
- v1, a separate permutation walk for the level sums plus an array-section reduction also on the serial path: `dsg_assign_shuffled` d15 / d20 tuned 0.861 / 0.875x, small-grid generation 0.95–0.97x (`micro-summary-v1.txt`). → one multi-array walk, plus a serial path.
- v2, per-partition maxima side by side in one array: 16-thread generation `gen/dsg/equi/b1/d15/L7` 0.765x and e2e b1 d15 / d20 generation 0.79–0.97x, caused by false sharing of the 60-byte rows (profile 17.6 % vs. 5.7 %; `*-v2` reports). → private per-thread copies (array-section reduction).

## Profile shift / follow-ups
- **CLAUDE.md** (owner agreed 12-12, done): §6 "Tensor-grid order" → `CTCoeffMIClosure::sortLargestFirst`; §6 OpenMP partition example `paretoMaxima.hpp` (deleted) → `populateMIVec` in `tools/sparse_grid_generation_instructions/complete_sparse_grid_generation.cpp`.
- **WP-122 update**:
  - done: the owner TODO `sortTensorGrids` → `sortLargestFirst`; hygiene C (dead bounding-box / domination files), the WP-121-mentioned parts of T, all of Y; WP-118 §6 "not migrated: `genMIVecDownwardsClosure`" (deleted);
  - changed: the per-step sort cost now includes the level sums, in the same walk as the levels and flags. Option (b), the composed permutation with reused scratch, can build on the multi-array `permuteRows`;
  - unchanged: point counts twice, nodes twice, insert cost (`closure_insert` 0.98–0.99x tuned from the extra level sum per insert).
- Opportunity (optimization WP, not done here): `permuteRows` copies 1-entry rows through `memmove` calls with a runtime width. A width-1 fast path would also speed up the coefficient and hash walks (shuffled assignment: walk + memmove ≈ 18 % of the call).
- Consistency, for later: `MI<T>`, `MIVec<T>` and the views are templates instantiated only with `unsigned int` (`LvlType` = `GPCntType`); `constants::mi_vec` now holds only the closedness threshold (rename together with the `TODO: Rename namespace` of `sparse_grid_storage`?). `MIDownwardsClosure(LvlMIVec(0, k))` (zero-dimensional) keeps one empty MI; the deleted colex generator returned none (no user, untested).
- Stale result scripts: `results/WP-121/python_checks.py` uses removed `LvlMIVec` set methods (results only).
- Placement: the shared header lookup costs the closing constructor ≈ 2.5 % vs. a TU-local copy (i-cache misses); not worth a second copy of the lookup, but a candidate if the MI-vector pipeline (WP-122 options (a) / (b)) is optimized.
- LESSONS: per-partition maxima of a few entries side by side in one array → false sharing at 16 threads (3x the pass time); use private copies (an array-section reduction) or pad to cache lines. An extra per-element array costs one more cycle walk per permutation unless it rides in the same walk.
- Docs backlog: `MIVec` / `MIVecView` = list (order, duplicates; read-only `isDownwardsClosed`), `MIDownwardsClosure` = set (closure, maxima, Pareto maxima, lookups, set equality); the Pareto maxima of a list are the maximal MIs of its closure (manual: advanced / developer).

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests). The protected-file patches are reverted with the rest (rehash needed: owner).
