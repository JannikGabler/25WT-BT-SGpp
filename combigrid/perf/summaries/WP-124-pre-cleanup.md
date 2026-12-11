# WP-124 — Pre-cleanup: generation builds the closure (owner point 1)

Status: PROPOSED · Date: 2026-12-10 · Base commit: b988aacd3 (code = b460559e9, WP-120)
Recommendation: accept — the generation API and the closure construction no longer carry the old (MI vector, coefficient vector) layout; results bitwise unchanged, judged code neutral (suite 1.000x).
Machine: `perf.py calibrate` ratios e2e 1.001 / 0.999, micro 1.000 / 0.998 (1.000 = as at baseline time)

## Change
Owner point 1 (the only point stated in the session): generation code still designed around `pair<LvlMIVec, vector<CTCoeffType>>`. Agreed in-session (owner 2026-12-10): "I agree with everything from you except …" (1) `bool assumeDownwardsClosed = false` instead of a tagged constructor, (2) `CompleteSGGenInstr` generates MIs + coefficients together and the closure takes them over; "Generating the default CT coefficients … should probably be only done when the CTCoeffStrategy is the regular one" → "I would prefer a type check in the instructions"; strategy state: "option 1 but … cloneWithoutState()".
- **`SGGenInstr`**: one generation virtual, the pure virtual `genCTCoeffMIClosure()`. Removed `genFullMIVec`, `genReducedMIVec`, `genFull/ReducedMIVecWithCoeffs` (C++ + Python, incl. the pair typemap) and `MIVecSGGenInstr::internalGenMIVecWithCoeffs`. Complete: `genCompleteSGMIs` + `genCompleteSGCoeffs` taken over as closed (no lookups, lazy index) only if `typeid(strategy) == RegularCTCoeffStrategy`, otherwise the strategy computes. MIVec: `downwardsClosure()` taken over as closed + strategy computes.
- **Coefficient strategy in `SGCoreAttributes`**: `setCTCoeffStrategy(shared_ptr<const CTCoeffStrategy>)` (null → `invalid_argument`), `getCTCoeffStrategy()`, `getNewCTCoeffStrategyInstance()`; default = one shared static `RegularCTCoeffStrategy`; `operator==` compares strategy types; grids' empty closure uses it. New pure virtual `CTCoeffStrategy::cloneWithoutState()` (a prototype that has computed leaks no state; plain `clone()` would have broken an empty grid closure's first insert). C++ only (`%ignore`).
- **Closure construction**: `MIDownwardsClosure(nDim)` + `(LvlMIVec mis, bool assumeDownwardsClosed = false)` (buffer taken; closed sets asserted via a closure of a copy, index stays lazy) replace `(const LvlMIVec&)`, the private ctor and `ofDownwardsClosedSet`. `CTCoeffMIClosure`: 5 → 3 ctors (`(nDim, s)`, `(LvlMIVec, bool, s)`, `(closedMIs, coefficients, s)`); `tensorGrids(nonZeroOnly)` removed.
- **Complete-grid helpers**: `genFull…ForCompleteSG` → `genCompleteSGMIs` / `genCompleteSGCoeffs`; reduced variants, `getMinComponentSum`, dead commented block removed; `internalGenCoeffsForForCompleteSG` → `genCoeffsOfSumRange`; TODO docs written; banners / `#pragma once` for the 3 instruction headers + `complete_sparse_grid_generation.hpp`.
- **Python**: new `getCoefficients([selection])` forwarder on both grids (tuple of ints) — **not agreed beforehand, owner decision**: without it Python lost its only bulk access to coefficients; builds the tuple under `PyGILState_Ensure` (`swig -threads`; without it `PyTuple_New` segfaulted).
- Files: src (18): `sparse_grid_generation_instructions/*` (6), `tools/sparse_grid_generation_instructions/complete_sparse_grid_generation.{hpp,cpp}`, `multiindices/{mi_downwards_closure,ct_coeff_mi_closure,regular_ct_coeff_strategy}.{hpp,cpp}`, `ct_coeff_strategy.hpp`, `grids/sparse_grid_core_attributes.{hpp,cpp}`, `sparse_grid_base.cpp`; `build/pysgpp/combigrid.i`; 19 test files; `perf_micro.cpp`, `perf_dim_adapt_ref_micro.hpp`; docs `CLAUDE.md` (§2 / §6 attribute lists), `claude/module-reference.md`, `claude/python-bindings.md`. src +291 −398 lines.

## Gain vs. cost
- Gain: none intended (cleanup). Judged code neutral: e2e suite 35.943 → 35.928 s (1.000x), `expensive/` 1.000x; generation micro within ±1.5 % except placement-level rows (below).
- Memory: unchanged (geomean B/A 1.002, 0 MEM+/MEM-).
- API / functionality: as agreed above (removals in C++ / Python, strategy attribute, closure ctors); plus the Python `getCoefficients` forwarder (owner decision). Results bitwise identical (`perf_reference` diff 0 lines at 1 and 16 t).
- Maintainability: one generation path; no pair types in src (`computeCTCoeffs` stays: protected `perf_reference.cpp`); closure ctors symmetric between base and subclass. Cost: subclasses of a concrete strategy must override `clone` and `cloneWithoutState` (Doxygen `@warning`).

## Tests
- Pinning tests (adapted to `genCTCoeffMIClosure()` / ctors present in both versions, passed 3/3 debug on the unchanged code): `complete_multiindex_vector_generation_test`, `complete_sparse_grid_generation_instruction_test`, `complete_sparse_grid_generation_team_size_test`, `multiindex_vector_sparse_grid_generation_instruction_test`, `full_sparse_grid_generation_test`, `combitech_coefficients_test`, grid tests (`sparse_grid_{storage,closure_storage,construction,tensor_grid_order,core_attributes}_test`, `deltas_sparse_grid_test`), `delta_quadrature_test`, `multiindex_vector_{container,downwards_closure}_test`; closure tests (`ct_coeff_mi_closure`, `mi_closure_order`, `mi_downwards_closure`) pin semantics with call sites changed after.
- New: `SGCoreAttributes_tests/{Coefficient_Strategy_Default_And_Setter, Generation_And_Grids_Use_The_Coefficient_Strategy, New_Strategies_Have_No_State_Of_The_Prototype, Complete_Grids_Hand_Closed_Forms_Only_To_The_Regular_Strategy}`, `ct_coeff_mi_closure/constructors` (replaces `tensor_grids`); `results/WP-124/python_checks.py`.
- Results: debug `test --repeat 3` ✓ · normal `--repeat 3` ✓ · ASan ✓ (state before `cloneWithoutState`, a two-line non-memory change after it; not rerun) · `SG_PYTHON=1` ✓, checks ✓, 12/12 Python examples ✓.

## Reference check
- `perf.py refcheck`: WARN (1 and 16 t) — the same 3 WARNs as `WP-124-before` / WP-120 (pre-existing); `perf_reference` outputs before / after identical (`perf_reference_diff_t{1,16}.txt` empty).

## Benchmarks (A = WP-124-before, B = WP-124-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread, one case per process; default allocator, tuned in parentheses; all 60 rows in `micro-summary.txt`):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| gen/complete_closure/d20/L6 (renamed, below) | 9.40 ms | 9.39 ms | 0.999 (1.002) | [0.994, 1.004] |
| gen/sg/equi/b1/d10/L7 | 2.65 ms | 2.67 ms | 0.992 (0.986) | [0.986, 0.998] |
| gen/dsg/equi/b1/d20/L6 | 21.19 ms | 21.39 ms | 0.989 (0.997) | [0.986, 0.993] |
| gen/dsg/equi/b1/d15/L7 | 12.64 ms | 12.45 ms | 1.034 (1.012) | [0.987, 1.083] |
| gen/mivec_dsg/cc/b1/d20/S10/n300 | 4.65 ms | 4.65 ms | 1.003 (1.002) | [0.989, 1.018] |
| gen/dsg_assign_generated/equi/b1/d20/L6 | 14.67 ms | 14.90 ms | 0.984 (1.002) | [0.974, 0.994] |
| dim_adapt_ref/refine_steps10/d10 · d50 | 15.56 · 81.65 ms | 15.48 · 79.34 ms | 1.004 · 1.030 (1.008 · 1.030) | |
| dim_adapt_ref/refine_steps10/d100 | 162.5 ms | 168.1 ms | 0.965 (1.036) | bimodal (allocator) |
| dim_adapt_ref/ct_coeffs_batch/d50 · d100 | 30.99 · 80.13 ms | 31.66 · 82.13 ms | 0.982 · 0.978 (0.986 · 0.984) | see follow-ups |
| dim_adapt_ref/closure_insert/d10 (untouched control) | 2.89 ms | 2.80 ms | 1.031 (1.015) | placement |

L2/L3 e2e (16 threads, full suite, 5 rounds): 1 `SLOWER` (`interp/dsg/cc/b0/d10/L2/p8` 0.994, operator untouched), 1 `faster` (`mivec/sg/cc-exp/b1/d10/S12/n1000` generation 1.012), rest noise; `mivec/sg` d15 / d20 in the OpenBLAS window (CIs 0.02–17, medians 102 / 15 ms both sides).

Sum of medians (compared cases): A = 35.943 s, B = 35.928 s, saved = 15 ms (1.000x) · `expensive/` 15.682 → 15.681 s · Full reports: `combigrid/perf/results/WP-124/`

Peak memory: geomean B/A = 1.002, largest `quad/sg/cc-uq/b0/d5/L10` 13.2 → 13.4 MiB (1.016x), 0 flags · process floor A = 10.3 MiB, B = 10.4 MiB

Micro case changes: `micro/gen/complete_mis_with_coeffs/…` → `micro/gen/complete_closure/…` (new meaning: `genCTCoeffMIClosure()`, set in both snapshots); `dsg_assign_*` call the new ctor (same work); `micro/dim_adapt_ref/reconstruct_state/…` retired (its ctor is gone).

## Attempts not kept
- `CTCoeffStrategy::computesRegularCoefficients()` (virtual property instead of a type check): replaced by the owner's `typeid` check before measuring.
- Strategy prototype cloned with `clone()`: replaced by `cloneWithoutState()` (owner; stale coefficients would break an empty closure's first insert).

## Profile shift / follow-ups
- Planned items **completed**: WP-121 / WP-120 note "`genFull/ReducedMIVec[WithCoeffs]` → one virtual", "drop `CTCoeffMIClosure(const LvlMIVec&, span)`", "`tensorGrids(nonZeroOnly)` after the generation item" (removed), WP-121 scope "generation (`SGGenInstr::genFull/genReduced…`, `MIVecSGGenInstr`, `CompleteSGGenInstr` closed forms as the regular strategy's initialisation)"; backlog **O** (instruction headers: banner, `#ifndef`, TODO docs); `MIDownwardsClosure` TODO "simplify construction". **Obsolete**: WP-122 TODO "rename `tensorGrids()`". **Partly done** (forced): WP-122 micro retirement — `reconstruct_state` retired; `assign_input_copy`, `ct_coeffs_compute` remain.
- **Changed**: WP-121 "read-only utilities taking `LvlMIVecView`": the closure ctors now take `LvlMIVec` by value (buffer hand-over; a view would force a copy) — still open for `genMIVecDownwardsClosure` / `isDownwardsClosed`. "Closure levels as plain vector": the by-value ctor is the hand-over point. Still open in WP-121: complete-grid generation +7–9 % (split / order vectors / serial maxima), `computeCTCoeffs` / `MIVecLookup` / `isMIVecDownwardsClosed`, DSG `CTCoeffTrie` prefix, test-suite runtime.
- Closing ctor from an lvalue now copies the whole buffer, then hashes it (one more pass over n·d): `ct_coeffs_batch` d50 / d100 0.98x. No judged path uses it (generation takes closed sets over, refinement inserts); an rvalue avoids the copy. Option for WP-121: hash while copying (an overload), if a consumer appears.
- cpplint (rewritten headers re-linted): `MIVecSGGenInstr(const LvlMIVec&)` not `explicit` (public API, = backlog B6 / V). `SGCoreAttributes::operator==` compares strategies by type: a parameterised strategy (Opticom) needs a virtual equality.
- Remaining TODOs: `ct_coeff_strategy.hpp` (`coefficients()` docs / lazy concurrency), `ct_coeff_mi_closure.hpp` (`operator[]` → (MI, coefficient)) → WP-122.
- Documentation backlog: strategy prototype semantics (`cloneWithoutState`, shared by attribute copies, C++ only, complete grids hand closed forms only to the exact regular type); `assumeDownwardsClosed` (asserted, lazy index); SWIG `%extend` returning `PyObject*` must take the GIL (`swig -threads`).

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
