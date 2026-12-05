# WP-104 — Refinement R1: grid-type structure with a virtual `assignTensorGrids`

Status: PROPOSED · Date: 2026-12-05 · Base commit: f71df85b4
Recommendation: accept. The owner re-scoped the design in this session (below). E2E and micro are neutral, and memory is unchanged. One reference case moves by 1 ulp: this is LTO codegen in the untouched CC-weight FFT, not the grid code (refcheck OK).
Machine: `perf.py calibrate` ratios e2e 1.049 / 0.999, micro 0.995 / 0.999 (burst / sustained)

## Owner's decisions in the session (2026-12-05; they replace the WP-103 §4.1 interface)
- `SparseGridBase` stays general: it knows MIs, coefficients and nodes per (dim, level), but not the node kind and not the MI-set structure. So `deltaNodes` is not a parameter.
- `assignTensorGrids(mis)` is protected **virtual**. Each grid type overrides it, and subtypes chain to their parent's override.
- Every grid type has a protected `(const SGCoreAttributes&, NodeStorage&)` constructor that leaves the grid without tensor grids. Its public constructors are "that constructor + its own `assignTensorGrids`". No tag type: the overload is chosen by `static_cast<const SGCoreAttributes&>(genInstr)`.
- **Simple code over exception guarantees** (also: no `clearTensorGrids()`; a grid type whose own state fails to rebuild just lets the exception propagate). `computeMetaValues()` stays a member that updates the meta values from the current members after they are set (as before the WP). If the checks or the node generation throw, the grid is unchanged (both run before anything is set). A later exception (only `bad_alloc` in `computeMetaValues`) leaves a grid that may only be destroyed or assigned again. Rationale (owner): easier maintenance; failures are not silent because the exception propagates.
- Coefficients stay an argument: their sources compute them cheaply (closed form, incremental engine), and a future type may use other combination schemes.

## Change
- `SparseGridBase` (`grids/sparse_grid_base.{hpp,cpp}`):
  - Public virtual destructor.
  - Protected constructor that leaves the grid without tensor grids. In that state only assignment, destruction, `nDim`, `nTG` (= 0), `getCoreAttributes` and `getNodeStorage` are allowed.
  - Pure virtual `assignTensorGrids(mis)`.
  - Non-virtual `setTensorGrids(mis, SGNodesHandler)`: clears the cross-call cache, moves levels / coefficients / nodes in (new handler first, so kept node lines stay put), then calls `computeMetaValues()`. That member function is unchanged apart from a debug assert that every level has a node slot.
  - The class Doxygen documents view validity after an assignment, the exceptions and the rules for new grid types, including the pitfall.
- `SparseGrid` / `DeltasSparseGrid`: the protected empty constructor and the override (`genSGNodesHandler` with regular / delta nodes from the grid's own `NodeStorage`, then `setTensorGrids`). SG asserts that no coefficient is 0. DSG does the nested check in its empty constructor (as before: before the MI generation); the closure is not checked. Public constructors are unchanged.
- `misc::SGNodesHandler(NodeStorage&)`: empty handler (inline, noexcept).
- Docs: `CLAUDE.md` §6 (new rule for grid types + the **double-assignment pitfall**), `claude/module-reference.md` (key classes, the owner's exception decision), Doxygen.
- Files: 7 src files (+227 / −68 vs. HEAD), `CLAUDE.md`, `module-reference.md`, test `tests/grids/sparse_grid_assign_tensor_grids_test.cpp` (9 cases).

## Gain vs. cost
- Gain: none intended. This is the preparatory structure for WP-105 `refine` and for later grid types.
- E2E (`e2e-v4.md`): sum 26.714 → 26.677 s (1.001x). Flags of ≤ 0.8 % both ways in hot loops this WP doesn't touch: `quad/sg/equi-exp/b0/d10/L4` total / operator 1.007 / 1.008, `quad/dsg/cc-uq/b0/d5/L12` total / operator 0.996. That is placement; v3 had shown other ±0.8 % flags. All other rows are within noise.
- Micro `gen/` (`micro-v4.md`): sum 1.003x, all within noise.
  - In v2, `gen/dsg/equi/b1/d15/L7` was reproducibly 0.990. The time had moved between `addBarPosAsMI` / `populateMIVecSerial`, which have identical code in A and B, only at other alignments (`profile-gen-dsg-d15.txt`). In v4 it is 0.996 (CI [0.990, 1.001]) → placement.
- Placement of the hot loops (`placement-v4.txt`): DSG row loop and SG `sumOverRows` identical (same hash, `lto_priv` / `endbr64`; DSG loop offset unchanged, SG loop mod 32 24 → 8).
- Memory: geomean B/A 1.001, 0 `MEM+` / `MEM-`; largest `quad/dsg/equi-exp/b0/d10/L7` 27.2 → 28.4 MiB (1.045, not flagged). Each grid object grows by 8 B (vptr).
- API / functionality: nothing public changes (owner-decided protected interface). Python is unaffected.
- Maintainability: the base is free of grid-type details, and a new grid type follows a documented recipe. `computeMetaValues` is back to its original form. It costs one virtual table and a rule (the cast) that the compiler cannot enforce.

## Tests
- Pinning (passed 3× in debug on the unchanged code): `tests/grids/*` (construction, storage, pinning, outlives-instruction), `tensor_grid_processing_order`, `cross_call_operator_data`, `sparse_grid_generation_instructions/*`.
- New `SparseGridBase_assignTensorGrids` (9 cases):
  - After grow / shrink the grid equals a fresh grid: structure, span addresses, maxima, order, `==`, `quadrature` / `interpolate` bitwise. Covered: cheb1 / equi / CC × b0–2 × unit / non-unit × d = 1–3, SG and DSG.
  - Coefficients turning 0 ↔ ≠ 0.
  - Custom `NodeStorage`.
  - Kept node spans stay valid (`NodeStorage(0)`).
  - Cross-call cache empty afterwards, and the next DSG call rebuilds.
  - A failing node generation (throwing node family at 1 and all threads; throwing count function) leaves SG / DSG unchanged.
  - **Derived grid type with its own state** (`OwnStateSG : SparseGrid`, per-TG point counts read from the new slots): built through its own override, state rebuilt with every assignment, and after a failing rebuild (exception propagates) usable again after a new assignment.
  - The double-assignment pitfall itself is not testable from outside: the parent's qualified call bypasses the subtype's override.
- Mutation checks (design v1, same assignment logic): without the cache clear the tests see stale operator data (wrong results, SIGSEGV); committing coefficients before node generation fails the failure-leaves-unchanged cases.
- Results (final code): debug `--repeat 3` ✓ · normal `--repeat 3` ✓ · ASan ✓ on v2 (memory-capped); v3 / v4 only reorder `setTensorGrids` (same moves / lifetimes) and remove an unused function, not re-run under ASan.
- Python (`python-checks-v2.txt`, on v2; v3 / v4 change only protected / private members and Doxygen in the headers, not re-run): scratch `pysgpp` build (only the known SWIG warnings 389 / 509), 12 / 12 examples, `results/WP-89` + `WP-85` `python_checks.py` 0 failures at 1 and 16 threads, protected methods not wrapped.

## Reference check
- `perf.py refcheck` (`refcheck-v4.txt`): WARN, only the known owner-accepted `interp/sg/equi/b0/d2/L5/cos-shifted` (×2.34), the same as on `WP-104-before`.
- `perf_reference` (`reference-diff-v4.txt`): v4 is bitwise identical to v3 and v2. Against before, 145 / 146 cases are bitwise equal at 1 and 16 threads; the exception is `quad/dsg/cc/b0/d2/L10/uq-unit` …886 → …875 (1 ulp, exact …892; grid structure, node checksum and `nEvals` equal).
- Cause (`cc-weights-v2.txt`, `tools/`): LTO compiled `tools::fourier::forwardRealDFT` / Eigen kissfft differently (FMA 7 → 1). The CC weights for n ≥ 257 differ in 0.2 % of the values, by ≤ 1.9e-13 relative (v3 / v4: same weight hash as v2). Design v1 was bitwise identical. This is a codegen side effect in untouched code, within the refcheck tolerances.

## Benchmarks (A = WP-104-before (= `snapshot --commit HEAD`), B = WP-104-after-v4; speedup = A/B)
L1 micro (1 thread; sanity check, `micro-v4.md`):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| micro/gen/sg/cc/b1/d20/L5 | 11.26 ms | 11.23 ms | 0.994 | [0.975, 1.014] |
| micro/gen/dsg/equi/b1/d20/L6 | 15.87 ms | 15.79 ms | 1.005 | [0.999, 1.011] |
| micro/gen/dsg/equi/b1/d15/L7 | 9.25 ms | 9.31 ms | 0.996 | [0.990, 1.001] |
| micro/gen/complete_mis_with_coeffs/d20/L6 (untouched control) | 45.29 ms | 44.98 ms | 1.007 | [0.998, 1.016] |

L2/L3 e2e (16 threads, 5 rounds, `^(mivec/|quad/sg/|quad/dsg/)`, 26 cases; `e2e-v4.md`):

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.838 s | 6.845 s | 0.993 | [0.973, 1.014] |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.385 s | 5.387 s | 0.998 | [0.989, 1.008] |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.38 ms | 13.36 ms | 1.001 | [0.971, 1.031] |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.301 s | 1.303 s | 0.997 | [0.986, 1.009] |
| quad/sg/cc-uq/b0/d2/L20 (FFT weights) | total | 428.8 ms | 443.3 ms | 0.949 | [0.857, 1.052] |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 2.36 ms | 2.38 ms | 0.492 | [0.069, 3.49] |

Sum of medians (total, 26 cases): A = 26.714 s, B = 26.677 s, saved = 37 ms (1.001x) · Full reports: `combigrid/perf/results/WP-104/`

Peak memory: no flagged case; largest B/A `quad/dsg/equi-exp/b0/d10/L7` 27.2 → 28.4 MiB (1.045) · Geomean B/A = 1.001 · floor A = 10.4 MiB, B = 10.4 MiB

## Attempts not kept
- **Design v1** (as agreed in WP-103 §4.1): non-virtual protected `assignTensorGrids(mis, bool deltaNodes)` in the base, also used by the base constructor, strong guarantee. It was bitwise identical (146 / 146), e2e 1.000x (`e2e.md`), micro `gen/` 0.999x (`micro.md`) and memory 1.005. The owner replaced it: the base should not know the node kind, and grid types should be extensible by overriding.
- **Design v3** = v4 + a protected `clearTensorGrids()` that subtypes called before rethrowing when their own state failed to rebuild. Same reference outputs, e2e 1.002x (`e2e-v3.md`), micro 1.003x (`micro-v3.md`). The owner removed it for simpler code.
- **Design v2** = v3 with a static `computeMetaValues(levels, handler, out maxima) → order` computed into locals before the swap (strong guarantee for SG / DSG). Same reference outputs as v3 / v4, e2e 1.001x (`e2e-v2.md`), micro 0.999x (`micro-v2*.md`). The owner chose the simpler member form (v3).
- Considered and rejected with the owner: virtual hooks (`usesDeltaNodes`, `selectMIs`) in the base (they leak grid-type details into the base), a tag type `EmptyGrid` for the protected constructors (the `SGCoreAttributes` overload suffices), and a member `computeMetaValues(newLevels, newHandler)` that writes only at its end (strong guarantee at no cost, but the owner preferred the original form).

## Profile shift / follow-ups
- **For the master: external documentation.** The rules for new grid types (override `assignTensorGrids`, protected empty constructor, public constructor = empty + own assignment; after an exception the grid may only be destroyed or assigned again) and the **double-assignment pitfall** are now in `CLAUDE.md` §6 and the `SparseGridBase` Doxygen. They can go into the external (developer) documentation later. The pitfall: a subtype that passes the instruction instead of `static_cast<const SGCoreAttributes&>(genInstr)` to its parent selects the parent's public constructor, so the tensor grids are assigned twice. Results stay correct, construction work doubles, and nothing warns.
- WP-105: `SparseGrid::refine` = engine → `SparseGrid::assignTensorGrids({mis, coeffs})`. The engine filters c = 0 itself (debug assert only). WP-109 (DSG) must pass the whole closure (not checked).
- The CC-weight FFT is sensitive to LTO codegen (FMA contraction): any change that moves LTO partitions can change the weights in the last bits (here ≤ 1.9e-13 relative). If bitwise stability across builds matters, `-ffp-contract=off` for `tools/fourier/` (or keeping the FFT in its own TU without cross-TU inlining) would pin it (flag change = owner decision).
- Pre-existing cpplint findings surfaced in debug builds after re-linting and were left untouched: TODO in `operator==`, quotes include in `textbook_global_interpolation.cpp`, the public `SparseGrid(const SGGenInstr&, NodeStorage& = …)` "should be explicit" (changing it would be a public API change).
- `CLAUDE.md` §6 names `tools::cross_call::getOperatorData`, the code has `tools::cross_operator_call` (known hygiene item, untouched).
- At the session start the master's bookkeeping edits (`PLAN.md` / `STATUS.md` / `HISTORY.md`) were already in the tree. They are untouched; the owner staged part of the WP-104 output during the session.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
