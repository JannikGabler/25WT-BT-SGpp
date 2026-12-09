# WP-119 — Closure types (`MIDownwardsClosure` + `CTCoeffMIClosure`) + refinement engine on them

Status: PROPOSED · Date: 2026-12-09 · Base commit: 38f4bbb0d
Recommendation: accept — owner's closure design in place (incl. the in-session decisions below), engine 1.08–1.11x
faster (tuned; 1.17–1.63x default allocator), refine results bitwise unchanged; costs: per-call state build 0.70–0.91x
(dense; WP-120 removes it), single insert 1.5–3x slower, no line reduction (code lines 1 423 → 1 449).
Machine: `perf.py calibrate` e2e 1.004 / 1.020 (burst / sustained), micro 1.006 / 1.007.

## Change
- `multiindices/` (namespace `sgpp::combigrid`, umbrella header, not Python-bound yet): `MIDownwardsClosure` (dense
  levels, `operator[](idx)` → `LvlMIView`; find / findNeighbour / forward- / backwardNeighbour; per-dim max; maximal
  flags as meta-value; ONE virtual primitive `insert(mi, hash)` + non-virtual `insert(mi)` / `insertNeighbour`; one-pass
  closure of any set); `CTCoeffMIClosure` (overrides the primitive; owns the coefficients via
  `unique_ptr<CTCoeffStrategy>`; deep copies via `CTCoeffStrategy::clone()`; `coefficients()`, `coefficient(idx)`,
  `tensorGrids(nonZeroOnly)`); `CTCoeffStrategy` (initialize / compute / inserted / coefficients / clone; lazy
  strategies compute in `coefficients`); `RegularCTCoeffStrategy` (Gray-code box on insert, batch d sweeps, known
  coefficients). Helpers in `miscellaneous/hashing/`: `misc::mi_hash` (moved from WP-105), `misc::MIHashIndex` (shared
  open-addressing table). MI parameters of the new code are `std::span<const LvlType>` (views, `MI`s, vectors).
- Engine S1–S9: dense keys only (`SparseMIEntry` / `MIKeyIndex` / `MISet` removed); coefficients only via the subclass;
  no forward lookup before a candidate (invariant asserted); candidates (dim, points), points O(1) from the parent;
  counts from `Lvl2GPCntFunc` + boundary rule, nodes only for the closure's levels (no headroom); active = maximal
  (`reconstructState` → `CTCoeffMIClosure(levels, coefficients)`); `MIRecordMap` on `MIHashIndex` with dense keys,
  lookups by (context, index) / MI; criteria by value, `size_t`, private ops documented, TODOs closed;
  `refinement.{hpp,cpp}` merged (`refine(grid, indicator, criteria)`, no `storesZeroCoeffs`), `RefinementResult` =
  closure + statistics; `TensorGridPointCounter` → `tools::numerics::saturating{Multiply,Add}`; initial point counts:
  exact level-0 product, O(nnz) corrections.
- Internal API (agreed): context `getMISet()` → `getCTCoeffMIClosure()`, `getLevels(idx)` → `getMI(idx)` (owner);
  context = core attributes + closure + node handler + active flags (`nGP` O(d) from the nodes); `getCoefficient` no
  longer `noexcept` (lazy strategies).
- Also: `sparse_grid.cpp` (`refine` assigns `closure.tensorGrids(true)`), `active_queue`, `batch_loop.cpp`,
  `dim_adapt_ref_indicator.hpp` (3 stray `;`), tests, `perf_dim_adapt_ref_micro.hpp` (indicator reads dense levels in A
  and B; new cases `closure_insert`, `closure_neighbours`, `ct_coeffs_{batch,compute}`), `claude/module-reference.md`.
- Owner decisions (in session, after the first proposal): saturating helpers → `tools::numerics`; closure, subclass and
  strategies out of `misc` into `multiindices/`; `levels()` → `operator[]`; deep copies; no template, no class rename,
  no assert instead of the 63-component `length_error`; context stays a class (rename only); `LvlMIView` kept,
  parameters → `std::span` case by case; Python bindings of the closure types with R4. Owner's review edits (layout,
  `nodeHandler_`, the decomposition TODO → `RegularCTCoeffStrategy::inserted` split into `collectSupport` /
  `addToBackwardBox`) kept.

## Gain vs. cost
- Gain: engine from the root 1.098 / 1.084 / 1.108x tuned (d10 / 50 / 100), 1.176 / 1.168 / 1.628x default (d100
  69.5 → 42.7 ms); refine 1.06–1.07x tuned, 1.12–1.43x default. Batch CT coefficients vs. `computeCTCoeffs` (1 t,
  final refinement sets): 2.1 / 6.1 / 9.3x — evidence for WP-120.
- Cost: refine call adding nothing (per-call state) tuned 0.910 / 0.753 / 0.705x (d100 13.6 → 19.3 ms), default 1.11 /
  1.62 / 0.70x: dense O(d) closure construction (`reconstruct_state` tuned 0.98 / 0.75 / 0.59x, default 1.14 / 2.51 /
  2.50x) + O(d) zero scans — predicted (WP-118 §2.2), gone with WP-120. Insert tuned 315 → 469 / 229 → 557 / 271 →
  820 ns per MI; lookups equal (31.2 → 31.3 / 25.4 → 25.9 / 28.0 → 29.1 ns). Judged e2e 0.999x (noise).
- Memory: e2e peak RSS geomean 0.999, 0 flags.
- API / functionality: no public behaviour change; new public C++ types (`multiindices/`, not in Python yet); exception
  guarantee unchanged. Detail: a node generation failing for a level the first round adds now throws after
  `beginRefinement` (before: the start's headroom threw before it); `endRefinement` still skipped, grid unchanged.
- Maintainability: R2 library (WP-118's scope + the new closure / hashing / saturating files) 2 583 → 2 736 lines,
  code lines 1 423 → 1 449, 30 → 30 files: the expected −600 did **not** materialise — the general types (995 lines,
  ≈ 50 % docs, now with copy semantics) replace the sparse machinery one to one; engine 555 → 616. One coefficient
  owner, one hash index, no sparse/dense double storage.

## Tests
- Pinning (pass on the unchanged code, debug ×3): `dim_adapt_ref_sparse_grid_refine` (naive reference, fresh grid,
  operators bitwise), `…_refine_exceptions`, `dim_adapt_ref_mi_set`.
- Adapted (internal API): test tools (`MIRecordMap` by context, `getMI`), DSG engine case (result closure),
  node-generation case (above). `mi_set_test` → `mi_record_map_test`; new `tests/multiindices/`: lookups vs. brute
  force, maximal meta-value vs. brute force while growing (d = 1 … 50), construction == `genMIVecDownwardsClosure`,
  `MIHashIndex`; regular == `computeCTCoeffs` (every prefix d ≤ 5, every 23rd to d = 50), batch == incremental, known
  coefficients, insert through a base reference, `tensorGrids`, deep copies (incl. a cloned lazy strategy), test-only
  lazy strategy (once per burst).
- Refine results bitwise: `results/WP-119/tools/result_check.cpp` (public API, built against each snapshot's headers):
  80 digest lines (tensor grids + coefficients, stop, counts, error-estimate bits, indicator calls; d = 1 … 100, two
  calls) identical.
- Final code: debug `--repeat 3` ✓ · normal `--repeat 3` ✓ · ASan ✓ · Python `SG_PYTHON=1` ✓ (12 examples).

## Reference check
- WARN (1 / 16 t) on the 3 `interp/{sg,dsg}/equi/b0/…/cos-shifted` cases, identical on `WP-119-before` (pre-existing).
  `perf_reference` before / after identical except `quad/dsg/cc/b0/d2/L10/uq-unit` 1 ulp; `WP-104/tools/ccw.cpp`: CC
  weights differ only for n ≥ 257 — the known LTO / FMA placement effect (LESSONS WP-104); DSG code untouched.

## Benchmarks (A = WP-119-before, B = WP-119-after; speedup = A/B, > 1 is faster)
L1 micro (1 t, one case per process; default / tuned allocator; no foreign-load WARN; all CIs exclude 1 except controls):

| case | d10 | d50 | d100 |
|---|---|---|---|
| engine | 1.176 / 1.098 | 1.168 / 1.084 | 1.628 / 1.108 (47.95 → 43.34 ms tun) |
| refine | 1.120 / 1.061 | 1.120 / 1.065 | 1.431 / 1.065 |
| reconstruct | 1.111 / **0.910** | 1.621 / **0.753** | **0.699 / 0.705** |
| reconstruct_state | 1.143 / **0.978** | 2.508 / **0.747** | 2.498 / **0.585** |
| assign_* (unchanged, control) | 0.993–1.037 | 0.986–1.015 | 1.002–1.027 |

L2/L3 e2e (16 t, `^(quad/sg|mivec)/`, 17 cases): all `~ (noise)`. Sum of medians A = 9.083 s, B = 9.091 s (0.999x).
`mivec/sg/cc-exp/b1/d20/S7/n300` (2 ms, runs no WP-119 code): equal medians, sporadic single-process spikes 4–12 ms
(A 1×, B 4× in 29 rounds; 16-round recheck 0.957 [0.871, 1.053]). Peak memory geomean 0.999, 0 MEM flags; floor A = B
= 10.5 MiB. Reports: `results/WP-119/` (`micro/`, `micro-summary.txt`, `micro-renamed-medians.txt`, `e2e*.md`).

## Attempts not kept
- O(d) point-count product per MI (S4 literally): `reconstruct` d100 28.7 ms (0.47x), `nodeCount` 24 % → level-0
  product with O(nnz) corrections (19.3 ms; kept). Hoisting its exactness test: no change (kept for readability).
- Aliasing-safe `append` for views of the own set: unnecessary (such an MI is always present) → plain insert.

## Profile shift / follow-ups
- `reconstruct` d100: closure construction ≈ 35 %, initial point counts ≈ 12 % → WP-120 (grid keeps the closure).
- Insert is now the largest bookkeeping item (micro estimate ≈ 10 of 22.8 ms at d50, ≈ 18 of 43.3 at d100): O(d)
  compares per box member + maximal-flag lookups that duplicate the Gray walk's. Options for WP-122: per-dim max in the
  primitive's backward loop; let the strategy reuse the primitive's backward neighbours; `insertNeighbour` with parent.
- Owner: WP-120 renames `SparseGridBase::getLevels()` (name open); `DimAdaptRefContext` → struct is a follow-up for the
  cleanup after WP-120; inserting several MIs at once (their closure, by increasing |ℓ|₁ through the primitive) is a
  possible extension; Python bindings of the closure types with R4 (spans / `operator[]` / unique_ptr constructors need
  `%extend` / `%ignore`); `MIView` → `std::span` decided case by case.
- Line target missed (docs-heavy general types); WP-122 can trim once WP-120 / 121 use them.
- Default allocator: `closure_insert` d50 52 k vs. 7 k page faults per process (fewer instructions) — LESSONS note
  holds; 2-s micro A/Bs need WARN retries under VS Code load (`tools/ab_micro.sh`).
- Incident: an unbounded, uncapped check program of this session exhausted RAM and crashed the laptop; now bounded
  (`maxLevel` ≤ 12) and run under `systemd-run … MemoryMax=4G` (`tools/run_result_check.sh`).
- STATUS / PLAN / HISTORY: master's pre-session edits, untouched; git staging is the owner's.
- Doc backlog: maximal = closure meta-value, active = maximal at the start; active MIs never have forward neighbours;
  coefficients only through `CTCoeffMIClosure` (lazy: call `coefficients()` serially before concurrent reads; the
  engine does before each batch); a regular-strategy insert costs 2^nnz lookups (nnz ≥ 63 impossible: the closure
  would hold ≥ 2^63 MIs); context `nGP` O(d); dense keys 4·d B per MI.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
