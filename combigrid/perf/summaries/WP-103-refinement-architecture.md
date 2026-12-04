# WP-103 — Refinement R0: architecture study (in-place vs. new grid, first grid type, engine / indicator interface)

Status: PROPOSED · Date: 2026-12-05 · Base commit: 6390d5ca9 (+ the master's uncommitted `PLAN.md` / `STATUS.md` / `HISTORY.md` WP-103 entries)
Recommendation: accept — the owner decided all four checkpoint questions as recommended (2026-12-05); the plan fixes R1's scope and the engine / indicator interface for R2–R7.
Machine: `perf.py calibrate` ratios e2e 1.000 / 0.999 (burst / sustained), micro 0.996 / 1.000; `verify` OK at start and end

## Change
- Design study, **no production source change**. New: `results/WP-103/plan.md` (recommendation, measurements, variant comparison, exact interface §4, R1 scope §6, PLAN.md proposals §7, owner's decisions §8); prototypes `results/WP-103/proto/` (`engine_proto.hpp`: dense MI set + additive (Zobrist) hash + Gray-code incremental coefficients; `synthetic_run.hpp`: GG run; `bench_architecture.cpp`, `indicator_proto.cpp`, `build.sh`); raw output `results/WP-103/raw/{architecture,indicator}.txt`.
- Procedure steps for code changes skipped (pinning tests, before / after snapshots, refcheck, A/B): nothing in the library changed. The judged build was rebuilt (`perf.py build normal`, tests skipped) only to link the prototypes.

## Decisions (owner, checkpoint 2026-12-05; options and numbers in plan §1–§5, §8)
- **Architecture: in-place API with per-call replacement (1b)**: `SparseGrid::refine(DimAdaptRefIndicator&, const DimAdaptRefCriteria& = {})`; the engine works on its own set, then one protected `SparseGridBase::assignTensorGrids` swaps levels / coefficients / slots / meta values in and clears the cross-call cache (strong exception guarantee; views invalidated, node spans stay valid). Rejected: new grid per call (grids are neither copyable nor movable → `unique_ptr` / move semantics, Python `%newobject`); per-round in-place growth (no gain, most judged-code complexity).
- **First grid type: `SparseGrid`** (all families incl. non-nested; operator data rebuild 0.03 ms vs. DSG quad index ≤ 105 ms). DSG in R6.
- **Engine state: reconstructed per call** ("maximal MIs = active"); keeping it in the grid's cross-call cache = R8 option.
- **Name: `DimAdaptRefIndicator`**; internal namespaces `tools::dim_adapt_ref`, `misc::dim_adapt_ref`.

## Gain vs. cost (prototype numbers; synthetic GG sets of 4 892 / 17 794 / 22 033 MIs at d = 10 / 50 / 100, CC, doubling, b1)
- Per refinement call at the end of the run, 1 t (16 t): today's rebuild `SparseGrid(MIVecSGGenInstr)` 6.2 / 195 / 727 ms (3.4 / 43 / 110 ms), ≥ 90 % closure + `computeCTCoeffs` at d ≥ 50; grid from (MIs, incremental coefficients) **0.18 / 1.7 / 4.4 ms** (0.21 / 0.89 / 1.7 ms) — 16–166x less; slot re-layout 0.01–0.05 ms; state reconstruction from SG 2.0 / 21 / 48 ms (closure + index measured apart: 1.7 / 11.2 / 25.3 ms), from DSG 0.8 / 5.2 / 11.3 ms.
- Grid-free indicator: Q_ℓ of every MI via engine-owned slots + today's per-TG kernel 283 / 271 / 439 ms = `quadrature` 280 / 270 / 440 ms; Σ c Q (extended precision) vs. `quadrature` 2.8e-15 / 6.3e-14 / 1.1e-12 (plain double sum: up to 2e-9 → compensated sums needed).
- Checks 18 / 18 OK: incremental coefficients == `computeCTCoeffs`; new SG == rebuilt SG (`quadrature` bitwise); new DSG == old-path DSG (bitwise).
- Memory / API / functionality: none now. Maintainability: R1 adds one protected primitive (~60 lines) instead of per-round grid surgery.

## Tests
- None (no production change). Prototype checks above; prototypes build against the judged libraries (`proto/build.sh`).

## Reference check
- Not run (no library change).

## Benchmarks
- No A/B (no library change). Prototype timings: plan §2 (configuration of every number stated there).

## Attempts not kept
- First state-reconstruction prototype checked maximality by d forward lookups with a 400-byte copy each and re-ran the coefficient walk: 100 ms at d = 100 → replaced by "mark every backward neighbour" (O(nnz) lookups): 11.3 ms (DSG). Numbers in the plan are from the kept version.

## Profile shift / follow-ups
- **PLAN.md (for the master)**: WP-104 … 111 updates in plan §7 (R1 scope = plan §6; R2 interface / reconstruction / sparse keys; R3 through the context, compensated sums, no `QuadratureContext` change; R4 binds `SparseGrid.refine` directly; R6 = same engine with stored zero coefficients; R8 kept-state option + serial bookkeeping at 16 t).
- R1 is small (≈ 60 lines + tests); it can stay separate (clean judged-code A/B) or be folded into R2 — master's / owner's choice.
- Serial prototype bookkeeping ran 2.7x / 2.4x slower in a 16-thread process at d = 10 / 50 (1.0x at d = 100) — not investigated; R2 should re-measure (thread placement of the master thread?).
- `misc::DSGQuadIndex` construction is serial (105 ms at d = 100 / 22k MIs): relevant after every DSG refine (R6) and for large DSGs generally → candidate WP (parallel build).
- Possible later public API on the same primitive: `grid.addTensorGrids(mis)` (owner's idea in WP-102; not asked here).
- Docs: CLAUDE.md §6 names `tools::cross_call::getOperatorData`; the code's namespace is `tools::cross_operator_call` → hygiene fix.

## Revert
Nothing to revert in the library; delete `combigrid/perf/results/WP-103/` and this summary to drop the study.
