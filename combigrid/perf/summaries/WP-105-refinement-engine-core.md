# WP-105 — Dimension-adaptive refinement R2: engine core + `SparseGrid::refine`

Status: PROPOSED · Date: 2026-12-08 / 09 · Base commit: a1b4b3138
Recommendation: accept — feature complete and tested against a naive reference implementation; bookkeeping 1.6–2.1 µs per
MI (1.2–1.8x below the WP-103 prototype at d = 50 / 100); judged code bitwise unchanged and neutral (e2e / micro 1.001x).
Machine: `perf.py calibrate` (12-09) 1.005 / 1.000 (e2e burst / sustained), 0.999 / 0.999 (micro), 0.3 % foreign load
(12-08 had 4 % from a local IDE: owner postponed all measurements to 12-09).

## Change
- Engine `tools::dim_adapt_ref::RefinementEngine` / `refine(grid, storesZeroCoeffs, …)`: state rebuilt per call (closure +
  "maximal = active" in one hash pass), Gerstner–Griebel + bulk marking (ties lexicographic), admissibility, candidates of a
  selected MI inserted all-or-nothing (a budget stop leaves it active), own node slots with one level of headroom, O(nnz)
  point counts. Set (`misc::dim_adapt_ref`): sparse keys + additive (Zobrist) hash, `MIKeyIndex` (open addressing,
  fingerprints, O(1) neighbour hashes), `MISet` (incremental CT coefficients, Gray-code backward box), `MIRecordMap<T>`.
- Public API (umbrella header): `SparseGrid::refine(DimAdaptRefIndicator&, const DimAdaptRefCriteria& = {})` →
  `DimAdaptRefStatistics`; `DimAdaptRefIndicator` (hooks begin / computeBatch / markedOld / end — not on exceptions, like
  `finishOperatorCall` —, memoryBytes, clear; `adoptCoreAttributes` clears data on changed core attributes),
  `DimAdaptRefContext`, `DimAdaptRefBatch`, `DimAdaptRefStopReason`. Batch helper `tools::dim_adapt_ref::forEachInBatch`
  (gate `constants::dim_adapt_ref::MIN_BATCH_POINTS_FOR_CONCURRENCY` = 2048 points, `ParallelExceptionCapture`).
- Owner decisions (12-08): budgets win over `minTensorGrids`; `maxTensorGrids` per call; **tolerance only (i)** (Σ active
  error contributions ≤ max(rel · root's, abs) per output) — (ii) "largest ranking ≤ tol" dropped after measuring η / max
  = 644 / 2 845 / 3 683x (d = 10 / 50 / 100, gain rankings) and 1.6–2.1e5x (gain / cost); addable later without API break.
- Engine choices beyond the plans: `maxLevel` bounds every component of new MIs; `maxEvaluations` counts the MIs added by
  the call, not the initial batch (actives + root; `initialBatchSize`); a bounding criterion is required; indicator values
  ≥ 0 and not NaN (`runtime_error`); empty grids rejected.
- Python: `combigrid.i` declares the three types opaque + namespace-qualified (else SWIG emits unqualified names → compile
  error); nothing `%ignore`d; `SG_PYTHON=1` ✓, 12 Python examples ✓; `refine` usable from Python in R4.
- Files: new `dimension_adaptive_refinement/` (8), `tools/…/` (15), `miscellaneous/…/` (7); changed
  `grids/sparse_grid.{hpp,cpp}`, `constants.hpp`, `sgpp_combigrid.hpp`, `combigrid.i`, `claude/module-reference.md`;
  benchmarks `perf_micro.cpp` + new `perf_dim_adapt_ref_micro.hpp` (`micro/dim_adapt_ref/…`).

## Gain vs. cost
- Gain: feature. Judged code bitwise unchanged, e2e `^(quad/sg|mivec)/` 9.046 → 9.040 s (1.001x), `micro/gen` 1.001x.
- Memory: e2e peak RSS geomean B/A = 0.993, largest 1.011x (`quad/sg/equi-exp/b0/d7/L7`), 0 MEM+ / MEM-.
- API: new refinement API as planned (WP-102 … 117) + decisions above; existing API unchanged (one new member).
- Maintainability: ≈ 2 600 lines incl. Doxygen in 30 small files (methods ≤ 30 lines); ≈ 1 200 lines of tests.

## Tests
- Pinning (passed 3x on the unchanged code): whole suite incl. `sparse_grid_assign_tensor_grids_test`,
  `sparse_grid_tensor_grid_order_test`, `sparse_grid_storage_test`.
- New: `mi_set_test` (coefficients == `computeCTCoeffs` on random admissible sequences d = 1 … 50, lookups, record map);
  `sparse_grid_refine_test` (engine == naive reference for 8 criteria variants from root / complete / MIVec grids,
  d = 1 … 50, equi / cc / cheb1 × offsets 0 / 1 / 2 × unit / shifted; refined == fresh grid incl. quadrature + interpolate
  bitwise; budgets, minTensorGrids, maxLevel, tolerance per output, data reuse, 1 vs. 16 t, whole-set / DSG path);
  `sparse_grid_refine_exceptions_test` (invalid criteria; indicator throws incl. parallel batches at 1 / 16 t; NaN; node
  generation throws → grid unchanged; indicator reset). The test indicator checks the context in every batch.
- Results: debug `--repeat 3` ✓ · normal `--repeat 3` ✓ · ASan ✓ (all memory-capped).

## Reference check
- WARN (1 / 16 t) on 3 `interp/{sg,dsg}/equi/b0/…/cos-shifted` cases — pre-existing (identical on `WP-105-before`);
  `perf_reference` before vs. after: 0 of 146 lines differ at 1 and 16 t.

## Benchmarks (A = WP-105-before, B = WP-105-after; speedup = A/B, > 1 is faster)
L1 new (B only; WP-103 synthetic run from the root, CC b1, θ 0.5, maxBulk 64; 45 / 52 / 58 rounds, sets ≈ WP-103's):

| d (MIs) | engine call 1 t | per MI | per req. / new pt | WP-103 proto per MI (new pt) | WP-62 per eval | 16-t process |
|---|---|---|---|---|---|---|
| 10 (4 892) | 7.7 ms | 1.57 µs | 1.6 / 7.6 ns | 1.30 µs (6.2 ns) | 10.5 ns | 7.9 ms |
| 50 (17 794) | 35.8 ms | 2.01 µs | 15 / 36 ns | 2.13 µs (38 ns) | 28 ns | 36.3 ms |
| 100 (22 033) | 46 ms ¹ | 2.09 µs | 20 / 46 ns | 3.68 µs (80 ns) | 47.5 ns | 66.6 ms ¹ |

¹ 46 ms alone in every process, 62–66 ms after other cases: `perf stat` ~220 vs. ~5 400 page faults per call (≈ 21 MB
first-touched memory glibc returned to the OS) — allocator state, not bookkeeping (`refine` likewise 60 / 80 ms).
- Per call on the final grid, 1 t (WP-103 §2): reconstruction 1.3 / 3.9 / 6.2 ms (2.0 / 21.4 / 47.8 → 1.5 / 5.5 / 7.7x
  faster); refine adding nothing 2.1 / 7.1 / 11.5 ms; the grid's `assignTensorGrids` 0.48 / 6.0 / 15.9 ms (new SG 0.18 /
  1.7 / 4.4), of which the canonical sort 0.27 / 4.0 / 9.8 ms (16 t: 0.35 / 3.8 / 8.7) ≈ 3 / 10 / 12–16 % of a refine call.
  MISet insert 466 / 230 / 267 ns per MI; neighbour lookup 25–31 ns.
- 16-thread process: WP-103's 2.7x / 2.4x not reproduced (1.0x). Right after an OpenMP region the serial engine is 1.20x
  (d10) / 1.05x (d50) slower: libgomp workers spin-wait (gone with `OMP_WAIT_POLICY=passive`; not placement).
- Batch gate (16 t, one `exp` per point): region start ≈ 4.5 µs; break-even 600–1 000 points (k ≥ 8 MIs), ≈ 3 000 (k = 2);
  at 2048: k = 2 ≈ 0.8–1.2x, k = 8 1.5–3x, k = 32 up to 9x; 1 024 would make k = 2 0.68x → 2048.
- Neutrality: `ab micro '^micro/gen/'` 18 / 19 noise, 1 faster (`complete_mis_with_coeffs/d6/L12` 1.014, untouched code);
  sum 486.87 → 486.23 ms. `ab e2e '^(quad/sg|mivec)/'` (23 cases × 3 metrics) all noise except `mivec/sg/cc-exp/b1/d20/S7`
  total 0.983 (2.18 → 2.19 ms); 8-round re-run 1.007 [0.865, 1.173] → not reproduced.

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| quad/sg/cc-uq/b0/d10/L4 | total | 1.309 s | 1.300 s | 1.006 | [1.000, 1.011] |
| quad/sg/equi-exp/b0/d10/L4 | total | 900.6 ms | 898.7 ms | 1.003 | [0.997, 1.009] |
| quad/sg/equi-exp/b1/d20/L5 | total | 212.7 ms | 213.2 ms | 1.022 | [0.957, 1.092] |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 322.3 ms | 322.2 ms | 1.000 | [0.984, 1.016] |

Sum of medians A = 9.046 s, B = 9.040 s (1.001x). Peak memory geomean 0.993, 0 flags. Reports: `results/WP-105/`.

## Attempts not kept
- Tolerance variant (ii) (largest ranking value): implemented + tested, removed by the owner's decision (numbers above).

## Profile shift / follow-ups
- d = 100 bookkeeping: forward lookups in all d dimensions per refined MI (d × 28 ns) dominate; the engine's dense level
  copy (8.8 MB at d = 100) causes most first-touch faults → R8 candidates (no dense copy, reserve from the grid size).
- Spin-wait after parallel batches (1.05–1.2x on the following bookkeeping) and the gate (cheap f only) → R3 / R8.
- Canonical sort 10–16 % of a refine call at d = 50 / 100 (evidence for the not-planned WP-117 follow-up 1).
- Deep 1D refinement with doubling growth needs lines of 2^(ℓ+1) nodes (an unbounded d = 1 test variant hit OOM) →
  document `maxLevel` for such runs (R3 docs).
- CLAUDE.md (owner): §6 "Not implemented: dimension-adaptive refinement" → engine + `SparseGrid::refine` exist
  (indicators R3, Python R4, DSG R6); gotcha: `refine` invalidates views, grid unchanged on exceptions.
- Documentation backlog: indicator contract (values depend on ℓ and its backward box only; per-call indices; data by
  content), why (ii) was dropped, budgets per call, `maxLevel` semantics, `endRefinement` not on failure.
- Observation: files were staged in the index during the session (+ a comment in `sparse_grid.hpp`); left as is.
- **Owner idea (12-09) → exploration WP before R3: a general downwards-closure type** (`MIDownwardsClosure`: closure
  with hash-based neighbour lookups, + coefficients). Session's view:
  - Pros: today closure / lookup / coefficient machinery exists several times (`genMIVecDownwardsClosure`,
    `MIVecSGGenInstr`, `MIVecLookup`, `ClosureTrie`, `CTCoeffTrie`, `computeCTCoeffs`, DSG whole closure, now `MISet`);
    a grid that keeps (or lazily builds) its closure removes the per-call reconstruction (1.3 / 3.9 / 6.2 ms at
    d = 10 / 50 / 100) and the `storesZeroCoeffs` split; Opticom fits as another coefficient strategy.
  - Design: coefficients by **composition** (closure + coefficient policy: CT incremental on insert, Opticom global
    recompute, user-given) rather than a derived class — insertion semantics differ (Opticom: no incremental update,
    zero coefficients rare).
  - Cautions: keep the grids' judged layout (contiguous `LvlMIVec`, canonical largest-first order, WP-117) and add the
    closure beside it, not as the storage; eager index construction ≈ 270 ns per MI (≈ 60 ms for a DSG d20 L6 with ~230k
    MIs vs. ~20 ms construction today) → lazy (first `refine` / operators that profit); keep it internal until refinement
    and Opticom have used it (`MIVec` is public + Python-bound); sparse keys pay off at high d — measure d ≤ 5 too.
  - Scope: (1) inventory of all closure / lookup / coefficient structures and their consumers (generation, DSG
    operators, refinement, R3 indicators via `MIRecordMap`, Opticom); (2) interface proposal (keys, index, optional dense
    levels, insert / neighbours + coefficient policy); (3) eager vs. lazy closure in grids on judged generation and
    refinement per-call cost, d = 2 … 100; (4) Opticom requirements; (5) migration order, judged code last.
  - Timing: accept WP-105 as is (its public API does not depend on `MISet`; only the internal
    `DimAdaptRefContext::getMISet()` and `MIRecordMap` would change); run the exploration before R3 (first heavy user of
    context / record map) and before R4 freezes the Python API.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
