# WP-121 — Code-base cleanup around `MIDownwardsClosure` (+ test-suite runtime)

Status: PROPOSED · Type: refactoring / clean-up · Date: 2026-12-12 · Base commit: 6ad876c88
Recommendation: accept — src −1 719 lines net, CT coefficients / closedness / Pareto / tries / sort unified on the closure types, results bitwise, generation of complete grids 1.04–1.66x, test suite −36 % / −42 %; costs (owner to weigh): building a grid from an MI vector +0.1–2.2 ms (setup + generation, generation budget), refinement steps −3…−6 % (micro); the −1.1 % e2e suite total is a code-placement shift of the untouched DSG quadrature loop (same instruction count).
Machine: `perf.py calibrate` 1.021 / 1.017 (e2e), 1.002 / 1.011 (micro) before the final A/Bs (1.017 / 0.999 / 0.997 / 0.997 at start)

## Change
Owner decisions quoted in `results/WP-121/decisions.md` (10 items, incl. the review: "2. Delete computeCTCoeffs(...)", "3. ... take the value directly, then pass it directly to MIDownwardsClosure through a std::move", "4. ... one simple largestFirstOrder ... CTCoeffMIClosure calls this on both parts" → "Also reorder the generator"; protected files "Applied and rehashed"; closedness "Keep it in the header").
- **CT coefficients**: `computeCTCoeffs` / `Naive` / `Single` + `tools/combitech_coefficients/` deleted (also from the umbrella header and `combigrid.i`); `RegularCTCoeffStrategy` (via `CTCoeffMIClosure`) is the only implementation; the owner applied `results/WP-121/protected-files.patch` (`perf_reference.cpp`, `benchmarks/multiindex_vector`) and rehashed. Micro cases `mivec/ct_coeffs`, `dim_adapt_ref/ct_coeffs_compute` retired. Tests use a brute-force oracle (`tests/multiindices/ct_coeff_test_oracle.hpp`).
- **Sort / generation**: `canonicalOrder` → `tools::sparse_grid::largestFirstOrder(levels, nGP, lvlSums)` for one part (empty = already in order); `CTCoeffMIClosure::sortTensorGrids` = stable c ≠ 0 / c = 0 partition (a permute only if needed) + the order of each part. `genCompleteSGMIs` emits the c ≠ 0 sums first (each part sum-lex), so complete grids need neither. Closure ctor maxima serial below `MIN_TG_FOR_CONCURRENCY` MIs; meta pass branchless without zero-init.
- **MI utilities**: `MIVecLookup` (+ functors, `LvlMIVecLookup`, `MIVec::lookup()`) removed → header-only `misc::MIVecNeighbourIndex<T>`: `isMIVecDownwardsClosed<T>` (in its header, the owner's move) d backward lookups / MI instead of 2^d, Pareto maxima d forward lookups; `mi_hash` type-generic (no `type_defs` include: breaks the cycle of the header move).
- **Closure / instruction API**: `CTCoeffMIClosure(MIDownwardsClosure[, coefficients], strategy)`; renames `getMI`, `getCoefficients`, `getCoefficient`; `permuteRows(std::span<T>, order, visited)`. `MIVecSGGenInstr` owns an `MIDownwardsClosure`: `explicit (LvlMIVec)` by value → closing ctor (drops duplicates, appends missing neighbours), `explicit (MIDownwardsClosure)`; set-equality `operator==`; Python `_miVec` keep-alive removed.
- **Tries**: shared `misc::groupByDepth` + `copyColumns` (`miscellaneous/tries/`) for `CTCoeffTrie` (c ≠ 0 prefix) and `ClosureTrie`; `DSGLinInterpIndex::nCombinationTGs()`.
- **Dead code**: node-lookup builder (+ test, alias, constants), `misc::PairHash`, all-comment bodies, stale `multiindices/multiindex_vector.cpp` (owner confirmed).
- Files: src 50 (+787 −2 506), tests 27 (+604 −822), benchmarks + `.i` 6 (+38 −74); docs `CLAUDE.md` §6, `claude/module-reference.md`, `claude/python-bindings.md`, 2 Python examples.

## Gain vs. cost
- Gain: goal met — −3 public functions, −1 container type, −1 MIVec cache, one trie construction, one per-part sort function, owner's renames / span API. Generation: complete grids 1.04–1.12x micro, 1.12–1.66x e2e (WP-120's regression gone).
- Cost 1, MI-vector pipeline (instruction builds and indexes the closure, grid copies it, then sorts an unsorted closure): setup + generation (OpenBLAS = 1) d5 3.22 → 3.58, d10 8.09 → 10.32, d15 2.69 → 3.23, d20 0.90 → 1.03 ms; pre-review variant (instruction closed via `downwardsClosure`) 3.44 / 8.86 / 2.81 / 0.99 ms. e2e totals: `mivec/sg/cc-exp/b1/d20/S7` 0.924x (+170 µs), d15 0.973x, d5 / d10 ≥ 0.993x. Micro `gen/mivec_*` (grid from a ready instruction) 1.07–1.22x.
- Cost 2, refinement: `refine_steps10` d10 0.937 (0.944 tuned), d50 0.966 (0.967), d100 0.992 (0.984): the partition permute (closure, index, flags, coefficients, scratch) runs after every step, then the part order's permute.
- Cost 3, layout: e2e DSG quadrature operator 0.962–0.981x (b0 d3–d10, b1 d15 / d20); its code is untouched, `perf stat` (d5 L12, 1 t): 159.84 G instructions in A and B (±0.01 %), cycles +1.5 %, branch / i-cache misses equal; the pre-review build of the same code measured 0.997–1.000x → code placement (README Pitfalls).
- Memory: geomean B/A 0.997, 0 MEM+, 7 MEM− (largest `quad/dsg/equi-exp/b1/d20/L6` 84.8 → 80.2 MiB, `quad/sg/equi-exp/b1/d20/L5` 18.3 → 16.6 MiB).
- API / functionality: as agreed (above). An `MIVecSGGenInstr` no longer depends on its input; `CTCoeffTrie` requires non-zero coefficients (asserted, internal).

## Tests
- Pinning (passed 3/3 debug on the unchanged tree): grid storage / closure storage / construction / TG order / closure update suites, `ct_coeff_mi_closure`, `mi_closure_order`, `mi_downwards_closure`, generation + equality suites, `multiindex_vector_*`, DSG trie / index, thread-count suites.
- New / changed: `regular_ct_coeff_strategy` (moved from `combitech_coefficients`, vs the oracle), `Tools_genCompleteSGMIs_order/Non_Zero_Part_First_Each_Part_Sum_Lex`, `ct_coeff_mi_closure/constructors`, `SGGenInstr_equality/MIVec_SG_Gen_Instr_From_Closure`, `OutputOrderIsClosureOrder`, oracle checks in 7 suites; thread-count suites on `tests/operators/thread_count_test_tools.hpp`.
- Results (final tree): debug `--repeat 3` ✓ · normal `--repeat 3` ✓ · ASan ✓ · `SG_PYTHON=1` ✓, 12/12 Python examples ✓, `results/WP-121/python_checks.py` ✓.
- **Test-suite runtime** (wall, idle): debug 264.7 → 176.5 s (≈ 169 s without one large time-seeded draw of `Sub_Trie_Of_Delta_Tensor_Grids_High_Dimensions`; 0.64–0.67), normal 83.3 → 47.6 s (0.57); coverage kept (all thread counts, repeats, cache on / off, families, offsets, domains; serial oracle at every thread count); details `results/WP-121/test-runtime.md`.

## Reference check
- `perf.py refcheck`: WARN (1 and 16 t), the same WARN lines as the before snapshot (pre-existing since WP-120). `perf_reference` diff before / after: **0 lines** at 1 and 16 t.

## Benchmarks (A = WP-121-before, B = WP-121-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread, one case per process; default allocator, tuned in parentheses; all 46 in `micro-summary.txt`):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| gen/dsg/equi/b1/d20/L6 | 21.31 ms | 19.06 ms | 1.117 (1.112) | [1.112, 1.121] |
| gen/sg/cc/b1/d20/L5 | 4.63 ms | 4.22 ms | 1.097 (1.090) | [1.090, 1.105] |
| gen/sg/equi/b0/d5/L10 | 197.0 µs | 189.8 µs | 1.041 (1.047) | [1.032, 1.049] |
| gen/dsg_assign_shuffled/equi/b1/d20/L6 | 48.91 ms | 47.18 ms | 1.035 (1.055) | [1.031, 1.039] |
| gen/mivec_sg/cc/b1/d10/S12/n1000 (grid only) | 11.44 ms | 10.69 ms | 1.071 (1.224) | [1.064, 1.078] |
| dsg/prepare/equi/b1/d20/L6 | 98.04 ms | 95.49 ms | 1.027 (0.983 ~) | [1.017, 1.036] |
| mivec/pareto_maxima/d20/S7/n300 | 90.35 µs | 92.74 µs | 0.974 (0.977 ~) | [0.970, 0.977] |
| dim_adapt_ref/refine_steps10 d10 / d50 | 15.25 / 78.92 ms | 16.52 / 81.55 ms | 0.937 / 0.966 | [0.904, 0.972] / [0.960, 0.971] |
| dim_adapt_ref/refine, engine d100 | 57.88, 45.78 ms | 78.00, 64.50 ms | 0.741, 0.708 (1.007, 1.042) | allocator bimodality |

L2/L3 e2e (16 threads, full suite, 5 rounds, no load WARN; `e2e.md`, OpenBLAS = 1 subset `e2e-openblas1.md`):

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b1/d20/L6 | generation / total | 17.26 ms / 1.137 s | 13.15 ms / 1.148 s | 1.302 / 0.990 | [1.264, 1.342] / [0.987, 0.994] |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 9.08 ms | 5.46 ms | 1.656 | [1.418, 1.932] |
| quad/sg/equi-exp/b1/d15/L6 | generation | 5.06 ms | 3.58 ms | 1.414 | [1.262, 1.584] |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.133 s | 1.178 s | 0.963 | [0.959, 0.967] |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.370 s | 5.532 s | 0.970 | [0.967, 0.974] |
| mivec/sg/cc-exp/b1/d20/S7/n300 (OpenBLAS = 1) | total | 2.15 ms | 2.32 ms | 0.924 | [0.915, 0.933] |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 321.7 ms | 324.7 ms | 0.993 | noise |

Sum of medians: suite A = 35.906 s, B = 36.308 s (0.989x; −0.40 s, the DSG b0 operators above) · `expensive/` 15.682 → 15.679 s (1.000x) · OpenBLAS = 1 subset 28.419 → 28.891 s (0.984x). Process floor A = 10.5 MiB, B = 10.4 MiB.

## Attempts not kept
- Sort with one composed permutation (partition order ∘ part orders; parts ordered on gathered copies of levels / counts / sums): vs the final state tuned 1.03–1.08x (refine_steps10 d10 / d50, mivec generation), but default allocator `refine_steps10` d50 0.915x, d100 0.858x (repeated, 8 rounds; a fresh n·d buffer per step) → reverted (library byte-identical to WP-121-after). `results/WP-121/variant-composed/`.
- Trie depth columns read strided: dsg/prepare tuned 0.703x → one column-major copy. Closure maxima parallel from 10 000 entries: +1.2–2 ms generation of small grids (OpenBLAS window) → gated by MIs. Sort always building an order vector: +0.37 G instructions → empty order when canonical. Pre-review reports: `e2e*-pre-review.md`, `micro-run3-pre-review/`.

## Profile shift / follow-ups
- Owner decision: MI-vector pipeline cost (Cost 1). Options: (a) the instruction keeps its closure sorted / partition-free, e.g. sum-lex closure output (generation as pre-review, −1 ms at d10); (b) composed permute with reused scratch (needs a scratch owner, e.g. the grid); (c) accept (generation budget).
- WP-122: refinement sorts after every step (partition + order permutes: `permuteRows` / `MIHashIndex::permute` 5.7 % → 12.1 % of `refine_steps10` d10); default-allocator bimodality of refine / engine d100 as before; owner TODO `sortTensorGrids` → `sortLargestFirst`.
- Consistency: `computeParetoMaxDWC` still in `paretoMaxima.cpp` (closedness now in its header); `multiindex_vector_component_wise_max.hpp` include guard; MIVec caches `componentWiseMax` / `paretoMaxima` could go like `lookup()`.
- Test suite next: `complete_grids_are_exact_on_the_spaces_of_their_rules` (5.1 s debug), golden-value pins, refinement suites.
- Staged result files moved: `results/WP-121/micro/` → `micro-run3-pre-review/`, `e2e{,-openblas1}.*` → `*-pre-review.*` (new runs at the old names): re-stage.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
