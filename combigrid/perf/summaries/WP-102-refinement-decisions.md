# WP-102 — Dimension-adaptive refinement: decisions with the owner + updated implementation plan

Status: PROPOSED · Date: 2026-11-30 · Base commit: 0470d14ce (+ the master's staged `PLAN.md` / `STATUS.md` WP-102 entries)
Recommendation: accept — every decision of WP-62 §5, its WP-101 sub-decisions, scope, prerequisites and order are now owner decisions; the consolidated plan is ready for the R0 prompt.
Machine: n.a. (interactive design session; no measurement, `calibrate` not run)

## Change
- New: `results/WP-102/decisions.md` (decision record: question, options, evidence, recommendation, owner's answer, date; owner's questions + answers), `results/WP-102/plan.md` (consolidated, self-contained plan: design, algorithm, indicator contract, criteria, API sketch, prerequisites, WP split, open points).
- `results/WP-62/plan.md`: one pointer note at the top (+6 lines); text and WP-101 notes unchanged.
- No source, test, benchmark or protected file changed.

## Gain vs. cost
- Gain: decision basis for all refinement WPs. The architecture changed substantially from WP-62's plan (owner's vision): generic engine + exchangeable indicator, no value store, grid-centred API.
- API / functionality: none now; the decisions define the later API.

## Decisions taken (owner, 2026-11-30; details `results/WP-102/decisions.md`)
- **D1**: verified (Gerstner–Griebel) only; lazy + exploration share → future, unplanned.
- **D2**: built-ins `QuadratureGain`, `TensorGridPointCount`, `NewPointCount`, `Ratio(gain, cost)`; docs recommend `Ratio(QuadratureGain, NewPointCount)` + cached f; GG safeguard → future.
- **D3**: **no value store**; function values only in a cached source function if the user passes one (cost without cache: 2.0–2.8x evaluations, WP-62). Plan rec. (index store) not taken.
- **D4**: **generic engine + one indicator per engine** (indicator chooses the operator; composites hold other indicators); indicator data lives **in the indicator object** (option A); user-defined indicators in C++, not Python; refinement starts from **any grid**; indicator may change between calls; both grid types intended, one first. In-place growth (owner's wish) vs. new grid per call → **architecture study R0** (autonomous, may ask the owner any time). API: member `grid.refine(…)` if in place, free `refine(grid, …)` if a new grid is returned. WP-101 sub-decisions (setup type, `NodeStorage&`, Python `genInstr()` type) dissolved by "start from a grid".
- **D5**: θ = 0.5, maxBulk = 4 × threads (plan rec.); benchmark fixed vs. thread-dependent later, incl. a 256-core machine (tuning WP R8).
- **D6**: buffering not supported → future, unplanned.
- **D7**: keep current growth functions (no built-in standard CC growth); WP-63 optional / independent; growth-function docs → hygiene.
- **D8**: criteria relTol + absTol (η ≤ max(relTol·|first increment|, absTol) per output), minTensorGrids (added by this call), maxTensorGrids, maxEvaluations (requested points, never overshot), max run time, maxLevel per ℓ_k. Tolerance variant (i) optional error contribution vs. (ii) tolerance on the ranking value: **both implemented, owner decides in R2**.
- **D9**: deferred to the interpolation WP (R7); the core must support every indicator kind.
- **Scope of first release**: quadrature, one grid type, all families / growths / offsets, cached f, Python (built-ins); vector values right after (R5) but designed in from the start. **WP-84 is a prerequisite** (owner; plan rec. was "independent").
- **Naming**: files / dirs `dimension_adaptive_refinement`, C++ prefix `DimAdaptRef`.
- **Reproducibility**: nice-to-have only (option b; session rec. was a guarantee with explicit maxBulk).
- **Old WPs**: WP-71 dropped; WP-69 / 70 / 72 future, unplanned; non-nested part of WP-66 obsolete.
- **Load balance** (owner's addition): measure per-thread load (R3); chunk large TGs if needed (R8); interface must allow it.
- **Split and order** (below): accepted.

## Open points left (decided later, plan §7)
- R0: in-place vs. new grid, first grid type, API form, engine-state placement, exact interface. R2: tolerance (i) / (ii); `minTensorGrids` vs. hard budgets, `maxTensorGrids` per call or total; indicator vs. "Target" naming, internal namespaces (`tools::dim_adapt_ref` proposed). R3: `NewPointCount` on non-nested dims. R7: D9. R8: maxBulk, θ, chunking.

## Proposed PLAN.md changes (for the master)
- **Order** (owner-accepted): WP-100 (already next) → **WP-84** → **WP-85** → **R0** architecture study → **R1** preparatory grid changes → **R2** engine core → **R3** quadrature indicators + feature benchmarks → **R4** Python + docs (**first usable release**) → **R5** vector values → **WP-95** → **R6** second grid type → **WP-94** → **R7** interpolation indicators → **R8** tuning (end; 256-core machine). Scopes / files / tests / benchmarks / risks: `results/WP-102/plan.md` §5.
- **WP-63 … 72 entries / table**: WP-63 → optional, independent (count-based nestedness only; no standard CC growth; doc fix → hygiene); WP-64 → R2, WP-65 → R3, WP-66 → R5 (vector only), WP-67 → R7, WP-68 → R4 (re-scope in place or retire the IDs and number R0–R8 freshly — master's choice); WP-69 / 70 / 72 → future, unplanned; WP-71 → dropped. New: R0, R1, R6, R8. Common note: "needs decision (D1–D9)" → decided (WP-102); the WP-62 plan is evidence, the WP-102 plan is current.
- **Prerequisites**: WP-84 and WP-85 placed before R0 (owner-placed); WP-94 before R7; WP-100 before R1's A/B; hygiene O **no longer** a refinement prerequisite; WP-87 placed after R3's duplicate count; WP-09 optional for R7.
- **STATUS.md**: remove the D1–D9 / WP-101 sub-decision items from "Open decisions" (settled); WP-84 placement settled (before the refinement); record the reproducibility choice for refinement (nice-to-have).
- **Header note "Future feature"**: point to `results/WP-102/plan.md`; mention engine + indicator design and "no value store".
- **Hygiene backlog**: growth-function docs (`level_to_grid_point_count_functions.hpp`: doubling documented as 2^{ℓ−1} + 1 "standard CC", linear as ℓ; code returns 2^{ℓ+1} − 1 / ℓ + 1 inner nodes); `NodeFamily::isNested` / `getNodeIdxMap*` "TODO: Document".
- **Owner housekeeping**: empty untracked `src/sgpp/combigrid/{,tools/,miscellaneous/}refinement/` + stale `tests/refinement/*.os|.lint` → delete before R2 (new name is `dimension_adaptive_refinement`).

## Tests
- n.a. (no source change). `perf.py verify` ✓ at start and end.

## Attempts not kept
- none.

## Profile shift / follow-ups
- **WP-62 plan partly obsolete**: its rule table / difference weights / value store / non-nested result-store split (§3.2), owning-instruction hand-over (§3.3), `AdaptiveCombination` API and WP split A1–C2 are superseded by the engine + indicator design (no value store → one inclusion–exclusion path for all families). Prompts must point to WP-102's plan first.
- **Risk to watch**: with D3 (no value store) an uncached refinement re-evaluates full TGs; R3's benchmarks should report plain vs. cached evaluation counts and wall time so the docs' "use a cached function" advice is backed by numbers; WP-87 may become worthwhile for refinement (concurrent misses within a batch).
- **Stopping semantics to clarify in R2**: whether `minTensorGrids` also overrides hard budgets (maxEvaluations / time); per-call vs. total `maxTensorGrids`.
- **Reproducibility**: default maxBulk = 4 × threads makes results thread-count dependent; documented (CLAUDE.md §5); R8 revisits with data.
- **Interpolation (R7)** remains the least validated part (NumPy model only); WP-79's `textbookInterpolate` is the oracle.

## Revert
`git checkout -- combigrid/perf/results/WP-62/plan.md` (pointer note) and delete `combigrid/perf/results/WP-102/` + this summary; `PLAN.md` / `STATUS.md` keep the master's staged edits (or `perf.py reject --apply --keep combigrid/perf/PLAN.md --keep combigrid/perf/STATUS.md`).
