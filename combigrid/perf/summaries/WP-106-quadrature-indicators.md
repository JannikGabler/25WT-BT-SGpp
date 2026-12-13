# WP-106 — Dimension-adaptive refinement R3: built-in quadrature indicators + example + feature benchmarks

Status: PROPOSED · Type: feature · Date: 2026-12-13 · Base commit: 5ed9fbc80
Recommendation: accept: the four built-in indicators work on `SparseGrid::refine`, are tested (10 cases) and documented, and an example and feature benchmarks exist. Every indicator ranks the better multi-index higher, so the cost indicators are usable alone (owner's review). Judged code is bitwise unchanged and neutral (e2e `^quad/sg/` 1.000x; refinement micro ±3.5 % placement).
Machine: `perf.py calibrate` start e2e 1.004 / 1.003, micro 0.998 / 1.002; end 1.008 / 1.003, 1.000 / 1.004 (foreign load 0.1–0.2 %)

## Change
- Owner decisions (in-session, `results/WP-106/decisions.md`):
  - **ranking convention** (owner's review finding): every indicator ranks the better MI higher, so each built-in is usable alone. Cost indicators rank the cheapest first (ranking = 1 / cost); the composite multiplies two ranking values (gain × 1/cost = profit). Option A of three; B = separate cost interface, C = raw-cost accessor;
  - **names**: suffix `Indicator` for all built-ins (consistency): `DimAdaptRefQuadGainIndicator`, `DimAdaptRefTGPointCountIndicator`, `DimAdaptRefNewPointsIndicator`, `DimAdaptRefCompositeProductIndicator`. **Note: the owner may change these names as part of the hygiene backlog** (rejected: `…Product`, `…RankingProduct`, a `DAR` prefix). The first round's names (`DimAdaptRefQuadGain`, …, `DimAdaptRefRatio`) are superseded;
  - `DimAdaptRefNewPointsIndicator` counts with the **generic exact count**: per (dim, level) the domain nodes not bitwise present at a lower level, product over dims. That is the cache's misses for every family / growth / offset; no `isNested`, no throw / fallback. Evidence: equi / CC lines bitwise nested (b0/1/2, unit + shifted); cheb1 doubling shares nodes (level 3: 12 of 17 new).
- `DimAdaptRefQuadGainIndicator(const SourceFunc&)` (by reference; rvalue ctor deleted):
  - ranking = error contribution = |Δ_ℓ Q|·|Ω|;
  - Q_ℓ per MI kept across calls (`MIRecordMap<double>`); the first call on an unseen grid computes the whole closure (`beginRefinement`, one parallel batch);
  - Δ by a compensated Gray-code walk over the backward box (like the incremental CT coefficients);
  - Q per TG = the SG quadrature kernel `weighted_sum::sumOverRows` with own weights per (dim, level) (`getQuadRule(n, lvl >= offset)`, obtained serially);
  - `getIntegral()` = Σ c_ℓ Q_ℓ (compensated) in `endRefinement`, which also calls `finishOperatorCall`.
- `DimAdaptRefTGPointCountIndicator` (1 / `context.nGP`); `DimAdaptRefNewPointsIndicator` (1 / new points, +inf for none).
- `DimAdaptRefCompositeProductIndicator(first, second)`: product of the ranking values (0 if one factor is 0, also 0 · inf). It forwards the first indicator's error contributions (pass the gain first) and all hooks, and calls the parts' `adoptCoreAttributes` in `beginRefinement`.
- Alone, a cost indicator refines cheapest first: function-independent, e.g. a baseline or a warm-up before a gain; budgets only.
- Docs:
  - Doxygen of the 4 classes;
  - `SparseGrid::refine` and `DimAdaptRefIndicator` point to the built-ins and the recommendation;
  - `claude/module-reference.md` (layout, refinement section, limitations);
  - R4 draft `results/WP-122/claude-md-draft.md` extended (built-ins, by-reference gotcha).
- Python: no bindings (WP-107); SWIG does not see the new headers. `SG_PYTHON=1` build ✓, 12/12 examples ✓, `results/WP-106/python_checks.py` + WP-126's ✓.
- Files (new):
  - `dimension_adaptive_refinement/dim_adapt_ref_{quad_gain,tg_point_count,new_points,composite_product}_indicator.{hpp,cpp}`;
  - `miscellaneous/dimension_adaptive_refinement/{quad_weights_per_level.{hpp,cpp},new_node_counts.{hpp,cpp},quad_gain_scratch.hpp}`;
  - `tools/dimension_adaptive_refinement/quad_gain_tools.{hpp,cpp}` (src 1 097 lines incl. Doxygen);
  - tests `builtin_indicators_test.cpp` + `builtin_indicator_test_tools.hpp`;
  - example `examples/c++/dimension_adaptive_refinement/gauss_func_dimension_adaptive_quadrature.cpp`;
  - benchmark `benchmarks/perf/perf_dimension_adaptive_refinement.cpp`.
- Files (changed): `sgpp_combigrid.hpp`, `grids/sparse_grid.hpp` (docs), `dim_adapt_ref_indicator.hpp` (docs).

## Gain vs. cost
- Gain: the feature (below). Performance of existing code: neutral. Judged results are bitwise unchanged (`perf_reference` 0/146 lines differ, 1 and 16 t).
- Memory: e2e peak RSS geomean 1.004, largest 1.017x, 0 MEM+/MEM−. Indicator data: 0.04 MiB (d10, ~400 MIs), 0.9 MiB (d50, ~2.4k), 3.4 MiB (d100, ~5.7k MIs ≈ 600 B per MI, dense keys 400 B).
- API: 4 new public classes (agreed D2; ranking convention and names in-session, names possibly revised in the hygiene backlog); nothing existing changed.
- Maintainability: small classes, methods ≤ 30 lines; reuses the SG kernel, `forEachInBatch`, `MIRecordMap`, `CompensatedSum`.

## Tests
- Pinning: `dim_adapt_ref_*` suites + whole suite passed 3x (debug) on the unchanged code.
- New `dim_adapt_ref_builtin_indicators` (10 cases):
  - integral == `quadrature` / `textbookQuadrature` / DSG of the same closure (nested) for equi / CC / cheb1 × b0/1/2 × unit/shifted × d1–3 × root / complete starts × gain / product(new) / product(all), two calls each;
  - tolerance stop + error vs. exact;
  - evaluation counts: plain = Σ nGP of the start closure + requested, later calls only requested, nothing added → 0;
  - data reuse after an indicator change; reset on other core attributes;
  - cached (1 t): evaluations == distinct points after each call, `quadrature` afterwards adds 0;
  - `NewPoints` == 1 / brute-force new points (all families / offsets / domains) and == 1 / Π(n(ℓ)−n(ℓ−1)) for nested families; `TGPointCount` == 1 / nGP;
  - cost indicators alone refine in order of non-decreasing cost (sequential, CC b1);
  - composite product: hooks / clears forwarded, error contributions = first's, values = gain × 1/nGP, positive × inf = inf, 0 × inf = inf × 0 = 0;
  - thread independence 1 / 3 / 16 t (set, integral and estimate bitwise);
  - exception of f in the first call / in a round at 1 / 16 t → propagates, indicator usable on a new grid.
- Results: debug `--repeat 3` ✓ · normal `--repeat 3` ✓ · ASan ✓ (`dim_adapt_ref*` suites, memory-capped).

## Reference check
- `perf.py refcheck`: WARN at 1 and 16 t: the same 3 pre-existing `interp/{sg,dsg}/equi/b0/…/cos-shifted` lines as `WP-106-before` (no judged code changed).

## Benchmarks (A = WP-106-before, B = WP-106-after; speedup = A/B, > 1 is faster)
L1 micro (1 t, one case per process, default allocator; tuned in parentheses; `micro-summary.txt`):

| case | d10 | d50 | d100 |
|---|---|---|---|
| refine | 0.986 (0.995) | 1.006 (1.026) | 1.008 (1.018) |
| refine_steps10 | 0.992 (0.988) | 1.002 (1.000) | 0.999 (1.005) |
| engine | 0.991 (0.991) | 1.007 (1.014) | 1.017 (1.027) |
| refine_adds_nothing | 0.996 (0.992) | 1.005 (1.004) ¹ | 1.003 (1.004) |
| closure_insert | 0.989 (0.989) | 1.014 (1.034) | 1.018 (1.035) |

Final tree (after the ranking / naming change; snapshot `WP-106-after` re-taken). No code of these cases changed. The ±1–3.5 % shifts in both directions (d10 slightly slower, d50/d100 faster) are code placement (new library TUs under LTO); the first round on the earlier variant gave the same pattern (0.975–1.031). ¹ re-run (the first run had 3.5 % foreign load in one round).

L2/L3 e2e (16 t, `^quad/sg/`, 13 cases, 5 rounds; `e2e.md`): all noise except `equi-exp/b0/d10/L4` 1.008 (faster, untouched code). Sum of medians A = 8.036 s, B = 8.035 s (1.000x) · peak memory geomean 1.006, largest `cc-uq/b0/d2/L20` 1.033x (within its spread), 0 flags. (Earlier variant: 1.004x, 1.004.)

Feature benchmarks (`results/WP-106/feature/*.md`, 16 t unless stated; Genz gauss / osc / ppeak, CC b1, root start, maxEvaluations 1e5 (d10) / 2e5). Re-run on the final tree: the product version refines the same sets with the same evaluations and results as the earlier ratio version (`feature/v1-ratio/`) in all 74 root-start cases and at every ε of the traces. The gate and wait-policy tables were measured on the ratio version (same rankings):
- Evaluations, cached vs. plain: 33–37 % (d10), 39–48 % (d50), 42–57 % (d100). This matches WP-62's 2.0–2.8x.
- Duplicates of concurrent cache misses: **0 from a root start**: new candidates of one round never share an unevaluated point (their meet is older). Only a first call that computes a whole closure has them: d10 L3 352 / 43 489 (0.8 %), d50 L2 174 / 63 887 (0.3 %; first run 432 and 236: concurrency-dependent) → WP-87 low priority.
- N(ε) vs. complete CT (`traces.md`):
  - gauss d100, ε 1e-3: 20.8 M evaluations / 0.34 s (complete) vs. 2 865 / 6 ms (`gain-cached`);
  - osc d100, ε 1e-6: 20.8 M vs. 14 k;
  - d10, ε 1e-6: complete 2.3 M vs. 66–69 k cached.
  - Gain vs. product (gain × 1/cost): mixed (as WP-62).
- Shares of a refine call: indicator batches 0.34–0.97, `beginRefinement` ≤ 0.007 (root start; 0.15–0.25 from a complete start), preparation ≤ 0.003. Grid update afterwards (per-step sort + meta) 0.4–6 % at d10, 3–11 % at d50, **4–17 %** at d100 (input for WP-127).
- 1 → 16 t: 2.2–5.3x (cheap), 3.9–8.2x (1 µs), 5.8–6.8x (complete start). Per-thread load of parallel batches (mean / max evaluations): 0.40–0.69 (d10), 0.75–0.96 (d50), 0.82–0.99 (d100) → input for WP-111.
- **Batch gate re-check** (temporary env override, reverted; `gate.md`): gate 1 (parallel whenever ≥ 2 MIs) is best or within 5 % in every case. Versus it, the current 2048 costs 1.10–1.17x on cheap d10, 1.19–1.33x on 1 µs d10, 1.0–1.17x on d100 and 3.3x / 5.5x on 100 µs (plain / cached: 529 vs. 162 ms, 339 vs. 62 ms). Not changed here: recommend ≤ 256; goes to the planned WP on all parallelism thresholds (follow-ups).
- `OMP_WAIT_POLICY=passive` (`threads-and-waitpolicy.md`): the serial engine part gets 1.15–1.2x faster at d50/d100 (whole call 1.02–1.10x), but d10 cheap calls get 0.81–0.94x → R8.

## Attempts not kept
- Gate override via `SGPP_DAR_GATE` (measurement only, reverted; `lib` bitwise = `WP-106-after` afterwards).

## Profile shift / follow-ups
- Profile d100 cheap plain, 1 t: integrand 46 %; indicator overhead small (`setUpIterDims` 3.1 %, backward-box walk 1.5 %, batch 0.7 %, record lookups < 0.7 %). Cached: hashing / table of the cache dominate.
- **Parallelism thresholds (owner 12-13: a later WP reviews all parallelism thresholds of the module)**: input from this WP:
  - `constants::dim_adapt_ref::MIN_BATCH_POINTS_FOR_CONCURRENCY` (2048, tuned with one `exp` per point) is too high for the real indicators: gate 1 (parallel whenever ≥ 2 MIs) best or within 5 % everywhere; 2048 costs 1.10–1.33x (cheap / 1 µs) and 3.3–5.5x (100 µs) (`results/WP-106/feature/gate.md`). Options: ≤ 256, or count only the MIs of a batch that need evaluations (the initial batch counts known ones too).
  - The gate counts points, but what it costs depends on the cost per evaluation (2048 costs ~1.1x with cheap and 3.3–5.5x with 100 µs integrands): consider a cost-aware or adaptive gate there.
  - `OMP_WAIT_POLICY=passive` vs. default (`threads-and-waitpolicy.md`): serial engine part 1.15–1.2x faster at d50/d100, d10 cheap calls 0.81–0.94x; relevant for every threshold measured right after a parallel region.
  - Reuse `perf_dimension_adaptive_refinement` (env override technique of this WP: `SGPP_DAR_GATE`, reverted) for the refinement part of that WP.
- **Hygiene backlog (owner 12-13)**: the names of the built-in indicators (`DimAdaptRefQuadGainIndicator`, `DimAdaptRefNewPointsIndicator`, `DimAdaptRefTGPointCountIndicator`, `DimAdaptRefCompositeProductIndicator`) are provisional; the owner may change them as part of the hygiene backlog, at the latest before WP-107 freezes the Python names.
- **Docs gotcha**: a per-call `maxEvaluations` below the candidates of the best MI adds nothing (stop `MaxEvaluations`). From a root grid at d = 100 the root's candidates need 5·d points; a loop with small budgets stalls → document in R4 (example uses 20 000).
- `maxEvaluations` counts requested points; with a cache the real evaluations are ~35–55 % of them → users may want a budget on real evaluations (cache statistics) later.
- Indicator memory ≈ 600 B per MI at d100 (dense keys in `MIRecordMap`): sparse keys would cut it (R8 / later).
- Documentation backlog: indicator by reference + deleted rvalue ctor; first call on an unseen grid computes the whole closure (also c = 0); `getIntegral()` vs. `quadrature`; `NewPoints` is bitwise (= cache misses); equi = piecewise-polynomial rule integral (WP-84); exception → indicator still usable, grid destroy-only.
- Observation: `PLAN.md` / `STATUS.md` / `HISTORY.md` were staged by the master at session start; during the session the owner staged further files incl. review TODOs (e.g. `dim_adapt_ref_context.hpp`: "Rename to nodeHandler"): left as staged. The first-round feature results moved to `results/WP-106/feature/v1-ratio/` with `git mv` (they were staged).

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
