# WP-125 — Pre-cleanup 2: unified closure update, node handler update, coefficients in the closure

Status: PROPOSED · Type: refactoring / clean-up · Date: 2026-12-11 · Base commit: 7b8be9c95 (+ the owner's uncommitted `DimAdaptRefEngine` edits)
Recommendation: accept — grids update everything that depends on the closure in one place, the node handler updates itself, the closure owns its coefficients (simpler strategy interface); results bitwise unchanged, suite 1.000x.
Machine: `perf.py calibrate` ratios e2e 1.002 / 1.001, micro 0.998 / 1.003 (1.000 = as at baseline time)

## Change
Owner point 2 (in-session, 2026-12-11). Owner's idea `addTensorGrids` per batch rejected by the owner after the cost estimate (re-sorting per round: 45–58 rounds per call → est. 2.5–7x slower refine, quadratic for maxBulk = 1). Agreed: "I would like to keep the current way that the closure is passed to the DimAdaptRefEngine but … have one internal, unified, protected method that updates all internal data"; decisions 1–5 "settled"; "I would pass a SGNodeHandler directly instead of bool deltaNodes"; "move both attributes to CTCoeffMIClosure"; "Please also implement the CTCoeffMIClosure::operator[] TODO" ("I agree with the mi(idx) getters but i would prefer a std::pair"); refcheck round-off: option "A".
- **Grids**: protected virtual `SparseGridBase::updateClosureDependentData()` (cache clear → `nodeHandler_.update` → sort + meta) replaces `assignTensorGrids` (base, SG, DSG), `setTensorGrids`, `tensorGridsUpdated` (+ their TODO). Ctors: `getClosure() = genInstr.genCTCoeffMIClosure();` + qualified update; `refine` = engine on `getClosure()` + update. Base ctor takes `(attributes, misc::SGNodeHandler, TGSelection)`. Members grouped (fixed / closure / derived / operator data) with notes. Grid getters read coefficients unchecked (`currentCoefficients()`, below).
- **`SGNodesHandler` → `SGNodeHandler`** (file `sparse_grid_node_handler.*`, getters `getSGNodeHandler()`; C++ only): ctor `(storage, deltaNodes)` without levels, `update(coreAttributes, maxLvls)` = no-op if unchanged, else built aside and moved in (handler unchanged on exceptions). `genSGNodesHandler` + helpers moved into it; `tools::sparse_grid_node_generation` keeps `unitLineKey` / `includesBoundary`. The engine uses the same `update`.
- **Coefficients in `CTCoeffMIClosure`**: own vector + `CopyableOnceFlag` (lazy strategies recompute at the next read, thread-safe); `nNonZeroPrefix()` (set by `sortTensorGrids`, invalid after insert / permute; empty set = 0); `operator[]` → `std::pair<LvlMIView, CTCoeffType>`; `mi(idx)` on both closures (never computes); `currentCoefficients()` (unchecked, asserted; added after the e2e A/B, see attempts). `CTCoeffStrategy` = `compute(closure, vector&)`, `bool inserted(closure, idx, span)` (false = lazy), `memoryBytes`, `clone` — removed `initialize`, `permute`, `coefficients`, `cloneWithoutState`. Closure from a set computes in the ctor (as before); known coefficients taken over as given.
- **Engine** (owner's rename to `DimAdaptRefEngine`, wrapper `tools::dim_adapt_ref::refine` removed): finished — files → `dim_adapt_ref_engine.{hpp,cpp}`, commented-out code removed, docs, callers (refine test, micro); **bug fixed**: the ctor validated the moved-from `criteria` (an invalid `maxLevel` size was no longer rejected; caught by `sparse_grid_refine_exceptions`).
- Files: src 33 (+740 −669 incl. the owner's engine edits); tests 16; `perf_micro.cpp`, `perf_dim_adapt_ref_micro.hpp`; `combigrid.i` (comment); docs `CLAUDE.md` §2 / §6 (owner agreed), `claude/module-reference.md`, `claude/python-bindings.md`.

## Gain vs. cost
- Gain: the agreed clean-up; one update path, no node-kind code in SG / DSG, strategies without closure state (no prototype-state pitfall). Performance: e2e suite 35.859 → 35.860 s (1.000x), `expensive/` 1.000x; realistic refine calls `refine_steps10` tuned 0.998 / 1.009 / 1.016x (d10 / 50 / 100), empty calls 1.03–1.09x faster.
- Cost: single `engine` / `refine` calls tuned 0.97–0.98x: +2.5 % instructions per call (perf stat, same call count), the insertion path (`CTCoeffMIClosure::insert` wrapper + strategy call through a span, ≈ +100 of ≈ 7000 instructions per insert); `closure_insert` tuned 0.965–0.99x.
- Memory: unchanged (geomean B/A 1.003, 0 MEM+/MEM-).
- API / functionality: as agreed (protected grid API, strategy interface, closure accessors, handler rename; C++ only, Python unchanged). Behaviour: a failed re-assignment no longer leaves the grid unchanged (only the protected update path exists; the node handler stays unchanged, the grid may be updated again).

## Tests
- Pinning (passed 3/3 debug on the unchanged tree): whole suite, notably `dim_adapt_ref_sparse_grid_refine{,_exceptions}`, grid suites (storage, closure storage, construction, order, core attributes, assign), `ct_coeff_mi_closure`, `mi_closure_order`, `mi_downwards_closure`, generation suites, `mi_record_map`; new pin `refine/node_spans_of_kept_levels_stay_valid`.
- New / changed: `ct_coeff_mi_closure/{elements_and_non_zero_prefix, lazy_computation_is_thread_safe}`, lazy test (known coefficients taken over); `sparse_grid_assign_tensor_grids_test` → `sparse_grid_closure_update_test` (same cases via `getClosure` + update; two strong-guarantee cases → "keeps nodes, can be updated again"); test strategies ported; `results/WP-125/python_checks.py`.
- Results: debug `--repeat 3` ✓ · normal `--repeat 3` ✓ · ASan ✓ (before the last two small changes: eager ctor, unchecked getter) · `SG_PYTHON=1` ✓, checks ✓, 12/12 Python examples ✓.

## Reference check
- `perf.py refcheck`: WARN (1 and 16 t) — the same 3 WARNs as WP-124 / WP-120 (pre-existing). `perf_reference` diff before / after: **0 lines** at 1 and 16 t (final build).

## Benchmarks (A = WP-125-before = HEAD, B = WP-125-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread, one case per process; default allocator, tuned in parentheses; 44 cases in `micro-summary.txt`):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| gen/mivec_sg/cc/b1/d10/S12/n1000 | 11.50 ms | 11.48 ms | 1.001 (1.003) | [0.998, 1.005] |
| gen/dsg/equi/b1/d20/L6 | 21.35 ms | 21.39 ms | 0.995 (1.002) | [0.980, 1.010] |
| dim_adapt_ref/refine_steps10 d10 / d50 / d100 | 15.22 / 79.56 / 170.7 ms | 15.23 / 78.86 / 154.9 ms | 0.998 / 1.008 / 1.090 (0.998 / 1.009 / 1.016) | |
| dim_adapt_ref/refine d10 / d50 / d100 | 7.80 / 38.25 / 67.42 ms | 8.08 / 34.27 / 58.17 ms | 0.971 / 1.120 / 1.160 (0.979 / 0.980 / 0.981) | default bimodal |
| dim_adapt_ref/engine d50 | 32.59 ms | 33.28 ms | 0.979 (0.971) | [0.967, 0.991] |
| dim_adapt_ref/reconstruct (adds nothing) d100 | 8.79 ms | 8.07 ms | 1.089 (1.090) | [1.085, 1.093] |
| dim_adapt_ref/closure_insert d50 | 19.36 ms | 19.44 ms | 0.995 (0.965) | [0.988, 1.003] |
| dim_adapt_ref/ct_coeffs_batch d100 | 82.02 ms | 80.61 ms | 1.018 (1.015) | [1.008, 1.028] |

L2/L3 e2e (16 threads, full suite, 5 rounds, no load WARN): 1 `SLOWER` (`mivec/sg/cc-exp/b1/d5/S16/n1000` generation 2.70 → 2.73 ms, 0.981), 1 `faster` (`interplin/sg/equi/b1/d10/L5/p32` generation 1.133), rest noise; `quad/sg/equi-exp/b1/d20/L5` operator 0.998; `mivec/sg` d20 in the OpenBLAS window (CI 0.70–4.2).

Sum of medians (compared cases): A = 35.859 s, B = 35.860 s, saved = −1 ms (1.000x) · `expensive/` 15.680 → 15.682 s · Full reports: `combigrid/perf/results/WP-125/`

Peak memory: geomean B/A = 1.003, largest `expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached` 13.5 → 13.9 MiB (1.031x), 0 flags · process floor A = 10.4 MiB, B = 10.5 MiB

## Attempts not kept
- `addTensorGrids` per batch (owner's first idea): not implemented — estimated from WP-120 numbers + measured rounds (45 / 52 / 58): +12 / 150 / 420 ms on 7.8 / 38 / 68 ms refine calls; owner agreed.
- Closure from a set computing lazily at the first read: bitwise identical, but `gen/mivec_{sg,dsg}` d10 0.893x default allocator (35 k vs 1.2 k page faults, 196 vs 15 `brk`: the sweep's temporary freed at the heap top, trimmed every call); tuned 1.011x → eager ctor restored.
- Grid getters through the checked `coefficients()` (atomic load + branch + call per `getDomainTensorGrid(i)`): e2e SG equi quadrature operator 0.981–0.993x (`b1/d20/L5` [0.976, 0.987]), suite 0.998x → `currentCoefficients()`. That intermediate build also moved 9 CC quadrature values by 1–4 ulp (LTO codegen of `FejerSecondQuadRule::genWeightsInplace` / `forwardRealDFT`, untouched); owner accepted ("A"); the final build is bitwise identical again.

## Profile shift / follow-ups
- Planned items **done**: WP-122 "merge the one-line `refine()` wrapper" (owner), TODOs `ct_coeff_strategy.hpp` (`coefficients()` docs, lazy concurrency → once flag) and `ct_coeff_mi_closure.hpp` (`operator[]` → pair), `cloneWithoutState` review (removed); WP-121 "`assignTensorGrids` / `setTensorGrids` signature" (removed); `SparseGridBase` TODOs (rename setTensorGrids, virtual computeMetaValues → virtual update); WP-122 micro: `assign_*` re-implemented (same work, same names). **Still open** (WP-122): nodes twice per refine (engine handler + grid update; `update` is a no-op only for unchanged levels), point counts twice, context → struct, insert cost (+ this WP's ≈ 100 instructions per insert: wrapper / span call; option: let `RegularCTCoeffStrategy` append itself, or a non-virtual fast path), `reconstructionSeconds` naming; `ct_coeffs_compute` micro.
- **Reproducibility finding**: CC / Fejér weights (`genWeightsInplace`, `fourier::forwardRealDFT`) change by 1–4 ulp with unrelated code layout under LTO (FMA contraction / inlining). Option: `-ffp-contract=off` locally (function attribute / pragma) for the weight generators → layout-independent (changes results once). Also a lesson for LESSONS.md (refcheck diffs can come from untouched code).
- Gotcha for docs: lazy strategies are thread-safe now (once flag); the grid relies on current coefficients after its update (`currentCoefficients`, asserted).
- The tree's index contains staged changes of this session's files (not staged by the session apart from `git add -N` of the new files).

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
