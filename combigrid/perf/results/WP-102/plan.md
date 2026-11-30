# Dimension-adaptive refinement — consolidated implementation plan (WP-102)

Date: 2026-11-30 · Base commit 0470d14ce · Supersedes `results/WP-62/plan.md` (2026-11-17) and its WP-101 notes
as the **current plan**; WP-62's plan stays the evidence base (measurements, prototypes, literature). Every decision
below was taken by the owner in WP-102; question, options, evidence and the owner's answer are in
[decisions.md](decisions.md). Self-contained for later prompts: read this file first, then decisions.md where a
rationale is needed, then WP-62's plan for raw evidence.

Names are provisional where marked; file / type prefixes are decided (§3.9).

## 1. Goal and evidence in short

Grow the multi-index (MI) set of a combination-technique grid step by step where the error is, instead of the
complete CT that spends points evenly over all dimensions. Today the caller builds such a loop on
`MIVecSGGenInstr` and rebuilds the grid per step (closure + `computeCTCoeffs`: 73.7 ms per rebuild at d = 100,
≈ 114 s over one run; WP-62 §2.3).

Evidence (WP-62 prototype; CC nodes, doubling growth, offsets 0 / 1, quadrature on [0, 1]^d):
- Gerstner–Griebel with profit |Δ| / new points (`ggp`): 8.5–42x fewer evaluations than the complete CT at
  d = 10; d = 100: complete CT level 2 = 80 001 points for error 4.0e-3, `ggp` 7.5e-8 with 2e5 points.
- Profit vs. plain |Δ|: 0.40–1.20, no clear winner. Value reuse (new points only) vs. whole tensor grids: 2.0–2.8x
  fewer evaluations.
- Bulk marking θ = 0.5, ≤ 64 per round: 16–31x fewer rounds at −1 … +12 % evaluations; 6.8x (d = 10) / 7.7x
  (d = 50) at 16 threads with a 1 µs integrand. One index per round: 1.06x. Cheap integrands: 16 threads slower than
  one (work gate needed).
- Stopping at η ≤ tol (η = sum of the active error contributions): true error ≤ tol in 71–100 % of the runs, worst
  23·tol.
- Incremental bookkeeping (sparse set + incremental coefficients): 10.5 / 28 / 47.5 ns per evaluation at
  d = 10 / 50 / 100 (1 thread).

## 2. Decisions (owner, 2026-11-30; details in decisions.md)

| Topic | Decision |
|---|---|
| D1 selection | Verified (Gerstner–Griebel) only. Lazy / predicted + exploration share: future work, unplanned. |
| D2 indicators | Built-ins `QuadratureGain`, `TensorGridPointCount`, `NewPointCount`, composite `Ratio(gain, cost)`; docs recommend `Ratio(QuadratureGain, NewPointCount)` + a cached function. GG safeguard: future. |
| D3 value reuse | **No value store.** Function values are stored only in a cached source function, if the user passes one. |
| D4 architecture | Generic **engine** + exchangeable **indicator** (one per engine; the operator is chosen through the indicator). Indicator data lives **in the indicator object** (option A). In-place growth vs. new grid per call: decided by the **architecture study R0** (autonomous, may ask the owner). API: member `grid.refine(…)` for in-place growth, free `refine(grid, …)` if a new grid is returned. Refinement starts from any grid. Both grid types intended, one first. |
| D5 bulk marking | θ = 0.5, maxBulk = 4 × threads (configurable); fixed vs. thread-dependent and the exact numbers are benchmarked in the tuning WP R8 (incl. a 256-core machine). |
| D6 buffering | Not supported; future work, unplanned. |
| D7 growth | Keep the current growth functions (no built-in standard CC growth); WP-63 (count-based nestedness) optional, independent; growth-function docs → hygiene. |
| D8 stopping | Tolerance (relative + absolute), minTensorGrids, maxTensorGrids, maxEvaluations (requested points, never overshot), max run time of the refinement call, maxLevel per component ℓ_k. Tolerance variants (i) optional error contribution and (ii) tolerance on the ranking value: **both implemented in R2, owner decides in that session.** |
| D9 interpolation indicator | Deferred to R7; the core must support every indicator kind. |
| Scope of first release | Quadrature, one grid type, all families / growths / offsets, cached functions, Python (built-ins). Vector values right after (R5), **the first release is designed for them**. |
| Offsets ≥ 2 | **WP-84 is a prerequisite** (before any refinement implementation). |
| Naming | Files / directories: `dimension_adaptive_refinement`; C++ prefix `DimAdaptRef`. |
| Reproducibility | Nice-to-have only (CLAUDE.md §5): deterministic sums where easy, no guarantee, no required tests; document where it does not hold (default maxBulk, run time). |
| Old WPs | WP-71 dropped; WP-69, 70, 72 future / unplanned; non-nested part of WP-66 obsolete; split and order of §5 accepted. |
| Load balance | Measure per-thread load (R3); if insufficient, chunk large tensor grids (R8); the interface must allow it. |

## 3. Design

### 3.1 Concepts and state ownership

| Concept | Role |
|---|---|
| **Grid** | Holds the MI set and the CT coefficients (as today). Grows in place or is replaced by a new grid per refinement call (R0). |
| **Engine** | Generic management: candidates, admissibility, selection + bulk marking, stopping, inserting MIs, statistics. Knows nothing about operators or f. |
| **Indicator** | Computes one ranking value per candidate MI (+ optionally an error contribution). Owns f (plain or cached) and its own derived data per MI across refinement calls. Chooses the operator implicitly (quadrature, later interpolation). User-defined indicators: C++ subclasses (not Python). |
| **Criteria** | Plain struct of stopping criteria and bulk parameters (last, defaulted argument, options style of the operators). |
| **Statistics** | Returned per call: rounds, MIs added, requested points, stop reason, error estimate, times, bytes (indicator `memoryBytes()`). |

State layers:

| Layer | Content | Owner | Lifetime |
|---|---|---|---|
| Set | MIs, coefficients, nodes | grid | as long as the grid |
| Engine state | old / active split, candidate priorities | reconstructed per call from the grid ("maximal MIs = active"), or kept with the grid's set if R0 says so | per call (or with the grid) |
| Indicator data | e.g. Q_ℓ per MI (8·m bytes) | indicator object (keyed by MI) | while the user keeps the indicator; dies with an indicator change |
| Function values | – | only a cached source function, if the user passes one | as the cache |

Rationale (decisions.md D4a): data lives where its meaning is known; a new indicator starts empty; the grid stays
free of refinement data; works for both growth strategies. The indicator must check that it is used with a
compatible grid (same core attributes; MIs it knows are in the set) and reset or throw otherwise (R2 / R0 decide).

### 3.2 Algorithm (one refinement call)

```
reconstruct state: A = maximal MIs of the grid's set (a root-only grid: A = {root}), O = the rest
indicator: compute values for A that it has no data for yet (batch)
loop:
  stop if a criterion holds (§3.4; minTensorGrids blocks the tolerance stop until reached)
  B = active MIs with priority ≥ θ · best, at most maxBulk (ties broken by MI order)
  move B to O; N = admissible forward neighbours of B (all backward neighbours in O, ℓ_k ≤ maxLevel_k)
  cut N so that the requested points stay within maxEvaluations (never overshot)
  indicator: compute values for N (one batch call; parallel inside)
  insert N into the set (coefficients updated incrementally) → A
end: indicator finishes the call (calls f.finishOperatorCall() once); statistics
```

- Result = O ∪ A (Gerstner–Griebel: everything evaluated is used); O ∪ A stays downwards closed.
- "Maximal MIs = active" is exact for active MIs (every active MI is maximal) and conservative for old maximal MIs
  (they re-enter A; re-accepting them adds no neighbour that is not admissible; η may be slightly overestimated).
  For a complete grid it gives the top layer.
- A `SparseGrid` stores only c ≠ 0, but the closure of its stored MIs is the full set (maximal MIs have c = 1), so
  starting from a `SparseGrid` works; a `DeltasSparseGrid` keeps every MI.
- Incremental coefficients: adding ℓ changes c_{ℓ−z} by (−1)^{|z|} for z ∈ {0, 1}^d, ℓ − z ≥ 0 (2^{nnz(ℓ)} entries).
  Test oracle: `tools::computeCTCoeffs`.

### 3.3 Indicator contract (requirements for R0 / R2)

- **Batch call**: the engine passes a batch of candidate MIs (+ read access to the set / grid setup); the indicator
  returns one ranking value per MI and optionally one error contribution per MI (variant (i)); it may parallelize
  inside and may split large tensor grids into chunks (load balance, R8).
- **Vector-aware from the start** (design T): values per output inside the indicator; the ranking value is a scalar
  (norm over outputs, default max of the relative increments); error contributions per output for a per-output
  tolerance. Implemented in R5; R2 / R3 must not need an interface change for it.
- **Lifecycle hooks** (names open): compute(batch) · accepted(batch) (optional) · coefficients changed (optional) ·
  end of call (`finishOperatorCall()` of f) · `memoryBytes()` · compatibility check with the grid.
- **Per-MI derived data** stays in the indicator across calls (owner: yes).
- **Exceptions**: user f may throw inside the parallel batch → WP-85's capture-and-rethrow helper; quadrature rules
  etc. obtained serially before the region (CLAUDE.md §6).
- **No hot-path virtual calls**: virtual calls per MI / batch (≈ µs) are free; per-point loops are templates inside
  the indicators (scalar / vector, design T); plain `SourceFunc` stays branch-free.
- Composite indicators hold other indicators (`Ratio(gain, cost)` forwards the gain's error contribution).
- Naming: `DimAdaptRefIndicator` vs. `DimAdaptRefTarget` (owner: "RefinementTarget"-like name worth considering; decide
  later, at the latest in R2).

### 3.4 Stopping criteria and tolerance

| Criterion | Semantics |
|---|---|
| `relTolerance`, `absTolerance` | stop when η ≤ max(relTol · \|first increment\|, absTol) per output (variant (i): η = Σ error contributions of A; first increment = the root's). Variant (ii): tolerance on the ranking value (e.g. largest value < tol). Both in R2; owner decides there. |
| `minTensorGrids` | do not stop (on any criterion except hard budgets — R2 clarifies with the owner) before at least this many MIs were added **by this call** |
| `maxTensorGrids` | at most this many MIs (R2 asks the owner: added by this call or total set size) |
| `maxEvaluations` | requested points (tensor-grid points the indicator will request), never overshot; real evaluations of a cached f are reported via the cache statistics |
| `maxSeconds` | wall time of the refinement call (not reproducible by nature) |
| `maxLevel` | per component ℓ_k (scalar or per-dimension vector) |
| bulk | `bulkThreshold` θ = 0.5, `maxBulk` = 4 × threads (0 = auto); configurable |

### 3.5 Built-in indicators (first release: scalar quadrature)

- `QuadratureGain(f)`: Q_ℓ = tensor-product quadrature on the full tensor grid ℓ (any node family / growth; rules
  `getQuadRule(n, includeBoundary)`, consistent at offsets ≥ 2 after WP-84); Δ_ℓ Q = Σ_{z ∈ {0,1}^d, ℓ−z ≥ 0}
  (−1)^{|z|} Q_{ℓ−z} over the stored Q of the backward box (all in the set). Ranking value and error contribution =
  |Δ_ℓ Q| (relative / absolute per §3.4). Stores Q_ℓ per MI. Reuse the SG quadrature's per-TG kernel
  (`tools/operators/quadrature/`) on a `TensorGrid(lines, includeBoundary)` (WP-93) or the grid's view; the estimate
  Σ Δ_ℓ Q equals `quadrature(f, grid)` within round-off (test oracle, also `textbookQuadrature`).
- `TensorGridPointCount`: points of tensor grid ℓ (cost without a cache / non-nested).
- `NewPointCount`: Π_k (n(ℓ_k) − n(ℓ_k − 1)) total counts (incl. boundary nodes at the offset level) for nested
  dimensions; nestedness from `NodeFamily::isNested(Lvl2GPCntFunc)` today (doubling / linear), custom growth with
  WP-63; non-nested dimensions: R3 decides (fall back to n(ℓ_k) or throw) and documents.
- `Ratio(gain, cost)`: gain / cost; forwards the gain's error contribution.
- Without a cached f, every candidate evaluates its full tensor grid (WP-62: 2.0–2.8x the evaluations of value
  reuse); docs and examples recommend `CachedSourceFunc` for refinement.

### 3.6 Grid integration (R0 decides; requirements)

R0 compares (1) in-place growth and (2) a new grid per refinement call, for `SparseGrid` and `DeltasSparseGrid`:
- Structures touched by in-place growth: incremental CT coefficients; SG "only c ≠ 0" invariant (TGs appear /
  disappear; adding ℓ changes up to 2^{nnz(ℓ)} coefficients); WP-77 TG processing order (size-class buckets);
  `misc::SGNodesHandler` slot re-layout (views dangle; lines never move); cross-call operator data (WP-73:
  invalidation); immutable DSG indices / tries (`DSGQuadIndex`, `CTCoeffTrie`, lin-interp fibers WP-49); `const`
  and thread safety (grid mutated while an operator runs); copy semantics; Python.
- New grid per call: constructor from (MIs, coefficients) or an owning generation instruction (pure-virtual
  `operator==` and all four `gen*` methods, WP-89) — no closure / `computeCTCoeffs`.
- Measure both at d = 10 / 50 / 100 on today's code (per call, with incremental coefficients).
- Deliver: recommendation, preparatory changes (e.g. public "add tensor grids" API), first grid type, the engine /
  indicator interface in detail, where engine state lives (reconstructed vs. kept with the grid).

### 3.7 Parallelism

- Parallel over the candidates of a batch, largest first (WP-77 helpers `tools::sparse_grid::sizeClassOf` /
  `largestFirstOrder` on the candidates' point counts), `schedule(dynamic)`; inside an indicator.
- Work gate: own threshold in `constants.hpp`, measured (WP-48's operator gate was refuted). No orphaned `omp for`
  on serial paths (CLAUDE.md §6).
- Per-thread load measured in R3 (busy time / evaluations per thread, WP-76 style); chunking of large TGs in R8 if
  needed (WP-77's split model: `results/WP-77/split-sim.md`; dropped for the operators 11-25, different trade-off
  here: few large candidates late in a run).
- Python callables: serialized by the GIL (WP-34); the gain in Python is the evaluation count.
- Reproducibility: nice-to-have; index-addressed slots + ordered compensated sums (`tools/numerics/compensated_sum*`)
  where easy; document that the default maxBulk and `maxSeconds` make results thread / run dependent.

### 3.8 Caching (design W)

- The indicator takes `const SourceFunc&` / `const VectorSourceFunc&` by reference (cached functions do not slice);
  points come from the grid's domain node lines (`tools::mapToDomain` images: bitwise the operators' points → keys
  shared with later operator calls).
- Candidates of one batch share points of common backward neighbours; today's cache evaluates concurrent misses of
  the same key twice (WP-77: ≈ 7 % duplicates on cached SG quad c100us) → R3 counts duplicates; WP-87 (wait on
  in-flight keys) is placed after that number.

### 3.9 Naming and files

- Directories / files: `dimension_adaptive_refinement` (e.g. `src/sgpp/combigrid/dimension_adaptive_refinement/`
  public, `tools/dimension_adaptive_refinement/` internals, `miscellaneous/dimension_adaptive_refinement/` data
  structures, `tests/dimension_adaptive_refinement/`, examples `examples/c++/dimension_adaptive_refinement/`).
- C++ types: prefix `DimAdaptRef` (`DimAdaptRefCriteria`, `DimAdaptRefStatistics`, `DimAdaptRefIndicator` / `…Target`,
  built-ins e.g. `DimAdaptRefQuadratureGain`; exact names in R0 / R2). Internal namespaces (session's proposal):
  `tools::dim_adapt_ref`, `misc::dim_adapt_ref`. Method / function `refine`.
- Feature benchmarks: new unprotected `combigrid/benchmarks/perf/perf_dimension_adaptive_refinement.cpp`.
- Housekeeping (owner): untracked leftovers `src/sgpp/combigrid/{,tools/,miscellaneous/}refinement/` (empty dirs) and
  `tests/refinement/` (stale `.os` / `.lint`) → delete before R2.

### 3.10 API sketch (provisional; R0 fixes the form)

```cpp
// in-place growth (D4c: member)
CachedSourceFunc f(myFunc, cacheConfig);                  // recommended
DimAdaptRefQuadratureGain gain(f);                        // keeps Q_ℓ across calls
DimAdaptRefNewPointCount cost;
DimAdaptRefRatio profit(gain, cost);
SparseGrid grid(CompleteSGGenInstr(/*maxLvl=*/0, d));     // or any existing grid
DimAdaptRefStatistics s1 = grid.refine(profit, {.relTolerance = 1e-6, .maxEvaluations = 100000});
DimAdaptRefStatistics s2 = grid.refine(profit, {.relTolerance = 1e-8});   // continues
double q = quadrature(f, grid);                           // operators as today (cache hits)
// new grid per call (D4c: free function): auto [grid2, stats] = refine(grid, profit, criteria);
```

```python
gain = pysgpp.DimAdaptRefQuadratureGain(f)        # built-ins only; Python keeps f alive
crit = pysgpp.DimAdaptRefCriteria(); crit.relTolerance = 1e-6
stats = grid.refine(pysgpp.DimAdaptRefRatio(gain, pysgpp.DimAdaptRefNewPointCount()), crit)
```

## 4. Prerequisites

| WP | Why | Status |
|---|---|---|
| WP-100 | LTO placement: ±3 % on `quad/dsg/` would blur R1's neutrality A/B | ready (prompt written; owner placed after WP-102) |
| WP-84 | equi / CC rules below offsets ≥ 2 (owner: before any refinement implementation) | ready |
| WP-85 | capture-and-rethrow: indicators evaluate user f in parallel batches | ready |
| WP-94 | `basisValues` on spans, before R7 (interpolation indicators) | planned, needs decision (public interface) |
| not prerequisites | WP-63 (optional nestedness), WP-87 (after R3's numbers), WP-09 (optional for R7), hygiene O (`SGCoreAttributes::resize()`: refinement does not copy attributes, d fixed) | – |

## 5. Work packages (order = accepted order; labels provisional, the master numbers them)

| # | WP | Scope | Files (main) | Tests | Benchmarks | Depends | Decisions | Risk |
|---|---|---|---|---|---|---|---|---|
| 1 | WP-84 | §4 | – | as planned | as planned | – | offsets | low |
| 2 | WP-85 | §4 | – | as planned | full suite | – | – | low |
| 3 | **R0** architecture study (autonomous; may ask the owner any time) | §3.6 deliverables; engine / indicator interface (§3.3); state placement; first grid type; API form per D4c; prototypes allowed in a scratch area | `results/R0/` (plan), prototypes | prototype checks vs. `computeCTCoeffs` / operators | per-call cost in-place vs. new grid, d = 10 / 50 / 100 | 84, 85 | D4 | medium (design quality) |
| 4 | **R1** preparatory changes | what R0 decides (e.g. in-place growth support of the first grid type, or grid constructor from (MIs, coefficients)) | grids / generation instructions (judged code) | pinning tests of the touched grid code; new tests for the new API | refcheck + `ab e2e` on affected groups (neutral) | R0, WP-100 | D4 | medium (judged code) |
| 5 | **R2** engine core (old WP-64) | state reconstruction, admissibility, incremental coefficients, candidate selection + bulk marking, all criteria (§3.4) incl. tolerance variants (i) + (ii) (owner decides in-session), indicator interface (§3.3, vector-aware), statistics, `refine` API, work gate, WP-77 batch order, WP-85 helper | `dimension_adaptive_refinement/*`, `tools/…`, `miscellaneous/…`, umbrella header | coefficients == `computeCTCoeffs` on random admissible sequences (d = 1 … 50); synthetic indicators (known rankings, budgets never overshot, maxLevel, minTensorGrids, start from complete / root-only grid, set downwards closed); exceptions at 1 / 16 t | micro: insert / neighbours / coefficients vs. WP-62 §2.3 numbers | R1, 84, 85 | D1, D4, D5, D8 | medium (kernel) |
| 6 | **R3** quadrature indicators (old WP-65) | §3.5 built-ins, example, C++ docs, CLAUDE.md §6 / module reference "not implemented" removed | `…/dimension_adaptive_refinement/*indicator*`, examples | estimate == `quadrature` / `textbookQuadrature` on the result (SG and DSG); evaluation counts (plain vs. cached); all families incl. cheb1, offsets 0 / 1 / 2, non-unit domains, d = 1; indicator data reused across calls; indicator change | `perf_dimension_adaptive_refinement.cpp`: Genz d = 10 / 50 / 100, cheap / 1 µs / `expensive/` (`perf::expensive`, WP-76), plain / cached, N(ε), wall time 1 / 16 t, per-thread load, cache duplicates | R2 | D2, D3, D8 | medium |
| 7 | **R4** Python + docs (old WP-68) → **first usable release** | built-in indicators, criteria, statistics, `refine`; Python keeps f / indicators alive; `python-bindings.md`, module reference (refinement remarks: TG order, DSG per-MI contributions, cross-call cache) | `combigrid.i` (+ new `.i`), `examples/python/` | fresh Python check script: results == C++, exceptions, cached f → 0 extra calls | evaluation counts with Python callables | R3 | D4 | low |
| 8 | **R5** vector values (old WP-66 vector part) | design T in indicators; output norms; per-output tolerance | indicator files | component k == scalar run k (round-off); norms | vector vs. m scalar runs | R4 | design T | low–medium |
| 9 | WP-95 | judged refinement cases + per-sample `NodeStorage` reset | protected files by patch | as planned | – | R4 | – | low |
| 10 | **R6** second grid type | the other grid type refinable | per R0 | as R2 / R3 for it | as R3 | R4 (R5) | D4 | medium |
| 11 | WP-94 → **R7** interpolation indicators (old WP-67) | surplus / indicator points / quadrature-based for interpolation; **D9 decided in-session** | indicator files | surplus == difference of library interpolants (`textbookInterpolate` oracle); validation-point errors | error vs. points | R4, WP-94 | D9 | medium (surplus cost) |
| 12 | **R8** tuning (end; 256-core machine) | θ / maxBulk (fixed vs. 4 × threads), load balance + chunking of large TGs, work-gate threshold; current machine + 256-core machine | engine / indicators | unchanged results for fixed parameters | `perf_dimension_adaptive_refinement` at 16 / 256 t | R3 (+ R5, R7 as available) | D5, load balance | low–medium |

Independent / optional: WP-63 (count-based `isNested(n, m)` + index maps; benefit: DSG and `NewPointCount` for custom
C++ growth), WP-87 (after R3's duplicate count). Future, unplanned: lazy selection + exploration share (old WP-69),
dimension buffering (old WP-70), resume / persistence (old WP-72; a persistent cache + rebuilding covers most),
GG safeguard composite, further indicators (e.g. sensitivity-based, Farcaş et al.). Dropped: old WP-71 (operators on
stored values — no value store), the non-nested part of old WP-66 (one path for all families).

## 6. Impact on the judged suite and other WPs

- Judged code is touched only by R1 (grid changes) and by WP-84 (results at b ≥ 2; no judged case has b ≥ 2) and
  WP-85 (all operator regions). R2–R8 add new code paths; refinement benchmarks are unprotected until WP-95.
- WP-73 / 82: handed-over or grown grids and cross-call operator data — R0 decides invalidation (in-place) or none
  (new grid; every live DSG keeps its index: cc d2 L20 64 MiB).
- WP-77: TG order of a grown grid (in-place: incremental merge; new grid: O(nTG) recompute).
- WP-49 / 74: DSG lin-interp index immutable → in-place DSG growth must rebuild / invalidate it.
- WP-34: Python callables and parallel batches. WP-42: refinement is a "values are reused later" case for the
  adaptive cache (note for R3's cached benchmarks).
- CLAUDE.md §6 "Not implemented: dimension-adaptive refinement" and module reference "Known limitations": updated by
  R3 / R4.

## 7. Open points (where they are decided)

| Point | Where |
|---|---|
| In-place growth vs. new grid per call, first grid type, API form, engine-state placement, exact interface | R0 (owner at checkpoints) |
| Tolerance variant (i) vs. (ii) | R2 (owner in-session) |
| `minTensorGrids` vs. hard budgets; `maxTensorGrids` per call or total | R2 (ask the owner) |
| Indicator vs. "Target" naming; internal namespace names | R0 / R2 |
| `NewPointCount` on non-nested dimensions | R3 |
| D9 interpolation indicator | R7 |
| maxBulk fixed vs. thread-dependent, θ, chunking | R8 |

## 8. Risks and caveats

- Evidence is from a quadrature prototype on [0, 1]^d with smooth (near-)product test functions; interpolation
  indicators exist only as a NumPy model (R7 carries the most uncertainty).
- Without value reuse, refinement without a cached f costs 2.0–2.8x evaluations (WP-62); the cache adds
  170–480 ns per looked-up point and evaluates concurrent misses twice until WP-87.
- In-place growth touches many judged structures (§3.6) — R0 may conclude that a new grid per call is the better
  first step; the API form follows that outcome.
- Default maxBulk = 4 × threads makes results thread-count dependent (documented; R8 revisits with data).
- The WP-62 prototypes no longer build (WP-88 names + removed `getQuadRule(n)`; renames + `getQuadRule(n, boundary)`
  suffice); they are evidence, not a code base.
