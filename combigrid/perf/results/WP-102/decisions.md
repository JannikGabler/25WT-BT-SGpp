# WP-102 — Dimension-adaptive refinement: decision record

Session: 2026-11-30 · Base commit 0470d14ce (+ the master's staged `PLAN.md` / `STATUS.md` WP-102 entries) ·
Inputs: `results/WP-62/plan.md` (§5 = D1–D9, + WP-101 notes), `results/WP-62/{literature,progress}.md`,
summaries WP-62 / WP-101, PLAN.md WP-62 / WP-63 … 72. Evidence numbers are from the WP-62 prototype
(CC nodes, doubling growth, offsets 0 / 1, quadrature on [0, 1]^d) unless stated otherwise.

Each entry: question · options · evidence · recommendation · **owner's answer (date)** · consequences.

---

## Decisions taken before this session (verified in STATUS.md / PLAN.md)

| Date | Decision |
|---|---|
| 2026-10-29 | Dimension-adaptive refinement is a future feature; APIs must not block it (PLAN.md header note). |
| 2026-10-30 | Vector-valued functions: design T (component k == scalar k within round-off). |
| 2026-10-30 … 11-02 | Caching: design W (bitwise user-domain keys, …). |
| 2026-11-17 | Operators on a plain `SparseGrid` implement the standard CT; DSG variants are the performance alternative. |
| 2026-11-17 | WP-62 autonomous exploration; D1–D9 left open; WP-63 … 72 unranked, placed by the owner. |
| 2026-11-22 | WP-84 (equi / CC rules below an offset ≥ 2; results at b ≥ 2 change) agreed, unplaced. WP-85 (generic capture-and-rethrow in OpenMP regions) agreed. |
| 2026-11-28 | `NodeStorage` (WP-90 … 93) before the refinement (done). Judged refinement benchmarks + per-sample `NodeStorage` reset = WP-95, after WP-63 … 72. |
| CLAUDE.md §5 | Reproducibility across thread counts / runs: nice-to-have guideline, document where it does not hold. |
| 2026-11-30 | WP-100 (LTO placement) runs after D1–D9 (= after WP-102). |

---

## D1 — Default selection of new multi-indices

- **Question**: are candidates (admissible forward neighbours) evaluated before they can be selected?
- **Options**: (a) verified, Gerstner–Griebel (every candidate evaluated; real |Δ_ℓ| decides) · (b) predicted
  ("lazy": product extrapolation of Δ from evaluated backward neighbours; evaluated only when the prediction
  tops the queue) · (c) lazy + exploration share x (x of all evaluations go to the cheapest unevaluated
  candidates).
- **Evidence**: lazy 0.19–0.84x of GG's evaluations (plan §2.1); hidden pair interaction at d = 50: lazy never
  finds it (error 0.22, estimate 2.2e-8 — silent failure); x = 0.25 finds it at 2.8x GG's cost (plan §2.2).
- **Recommendation (plan)**: (a) default, (c) option with x = 0.1, limitation documented.
- **Owner (2026-11-30)**: "(a) for now and (c) potentially later."
- **Consequences**: only the verified selection is implemented. WP-69 (B1, lazy + exploration) becomes
  **future work, unplanned**. The core (A2 / A3) should not block it (a predicted-candidate state P and a
  second priority source are additive; no extra implementation now).

## D5 — Bulk marking defaults

- **Question**: per round accept every candidate with priority ≥ θ · best, at most maxBulk; which defaults?
- **Evidence**: θ = 0.5, maxBulk = 64: 16–31x fewer rounds, −1 … +12 % evaluations, 6.8x (d = 10) / 7.7x (d = 50)
  at 16 threads with a 1 µs integrand; θ = 0.1 up to +50 % evaluations; θ = 0 (fixed batches) up to 7.6x the
  evaluations at small budgets; θ = 1 = sequential algorithm (plan §2.1 / §2.3).
- **Recommendation (plan)**: θ = 0.5, maxBulk = 4 × threads. Session's concern: a thread-dependent maxBulk
  makes the selected set (and the result) depend on the thread count; a fixed default (64) would not.
- **Owner (2026-11-30)**: follow the plan's recommendation (θ = 0.5, maxBulk = 4 × threads) for now. The exact
  numbers, and fixed vs. thread-dependent maxBulk, should be benchmarked. A much more powerful machine
  (256 cores) will be available at the end for exploration / final tweaks; include it in this benchmarking.
- **Consequences**: default maxBulk = 4 × threads (θ and maxBulk configurable; an explicit maxBulk makes the
  set thread-count independent). A tuning WP (θ, maxBulk fixed vs. thread-dependent; current machine + the
  256-core machine) is added near the end of the refinement series.

## D6 — Dimension buffering (SGMK)

- **Options**: (a) not at all · (b) option, off by default · (c) on by default for large d.
- **Evidence**: helps only below ≈ 4·d evaluations (d = 1000, budget 300: error 1.9e-5 vs. 1.4); wrong dimension
  order → error 1.0 with estimate 8e-7 (plan §2.2).
- **Recommendation (plan)**: (b), documented with the ordering caveat.
- **Owner (2026-11-30)**: not supported for now; add it to future (unplanned) work.
- **Consequences**: WP-70 (B2) → future work, unplanned. No buffering hooks in the core.

## D9 — Interpolation indicator

- **Options**: (a) surplus on the new points / work (nested) · (b) quadrature indicator |ΔQ| · (c) indicator
  points (extra evaluations; needed for non-nested, e.g. cheb1).
- **Evidence**: NumPy model only (d = 2 / 4 / 8): all within ≈ 5x; (a) best or near-best (d = 8: 3.8e-5 vs.
  1.9e-4 for (b)).
- **Recommendation (plan)**: (a) nested, (c) non-nested, (b) selectable.
- **Owner (2026-11-30)**: start with the core refinement structure so that it allows all the different
  indicators (their requirements on the core must be considered); the indicators themselves are implemented,
  and the choice made, later.
- **Consequences**: the D9 choice is deferred to the interpolation WP (WP-67 / A5). A2 / A3 must provide what
  every indicator needs (see plan: "indicator interface").

## D7 — Standard CC growth + generic nestedness (in progress)

- Owner (2026-11-30): "I would like to stick to the current growth functions." Question: is 1, 3, 5, 9, 17, …
  not simply a level shift?
- Answer (session): almost. Doubling returns 2^{ℓ+1} − 1 **inner** nodes; the offset adds the two boundary
  nodes. Totals: offset 0 → 3, 5, 9, 17 (no 1-point level; coarsest TG 3^d points); offset 1 → 1, 5, 9, 17
  (no 3-point level: first look at a dimension costs 4 new points instead of 2). Standard CC = 1, 3, 5, 9, 17 =
  `ℓ == 0 ? 1 : doubling(ℓ − 1)` with offset 1 (both levels). d = 100 evidence: 1.0e-3 vs. 1.4 at 400
  evaluations (offset 1 needs 401 points to touch every dimension once), 5.5x / 48x lower error at 1e4 / 1e5.
  A user can write it in C++ today; `SparseGrid` accepts it, but `NodeFamily::isNested` throws for any growth
  other than doubling / linear → no `DeltasSparseGrid`, and the driver's value store would hit the same check.
- Owner (2026-11-30, D7a): new growth functions are not expected to be written in Python. Asked what
  "generic count-based nestedness" (WP-63) means exactly → explained (pending decision).

## D8 — Stopping criteria (in progress)

- Owner (2026-11-30): wants a wide range of termination criteria: tolerances, minTensorGrids (?),
  maxTensorGrids, maximum run time (of the whole refinement), maximum level.
- Owner (2026-11-30): **maxLevel is a cap on each component ℓ_k.**
- Owner (2026-11-30): reproducibility (bitwise thread-count independence of set / estimate / stopping) will
  probably be influenced by later choices → **revisit at the end of the session** (open).
- Owner (2026-11-30, D8 answers):
  1. **minTensorGrids** = "do not stop before at least minTensorGrids were added by the refinement" (counted per
     refinement call, not the total set size).
  2. **maxEvaluations**: yes, keep it (never overshot).
  3. **Tolerance**: η ≤ max(relTol · |first increment|, absTol) per output, both configurable: "sounds good".
- Criteria so far (stop as soon as any holds; minTensorGrids blocks the tolerance stop until reached): tolerance
  (rel / abs), minTensorGrids, maxTensorGrids, maxEvaluations, max run time of the whole refinement, maxLevel per
  component ℓ_k. Open: reproducibility (end of session); callback / `step()` follow from the API decision.

## Owner's vision (2026-11-30) — input to D4, D2, D9, D7

**D4 (architecture), quoted / paraphrased**: "From an end-user perspective, I would prefer an in-place growable
sparse grid." Whether growing is triggered by a separate driver class (holding all refinement-related but
grid-instance-unrelated attributes) or by an operation on the sparse grid itself: whichever fits better. Not a
hard requirement, a wish of what end users would like more. End users may perform **multiple refinements on one
grid in an iterative manner**. New grid vs. in-place growth both have advantages and disadvantages to weigh
carefully: new grids need fewer code changes and give simpler code; in-place growth needs preparatory changes and
complicates other things, but would bring a sparse-grid API to add tensor grids (useful for future functionality).
Housekeeping is hard (a `SparseGrid` stores only TGs with c ≠ 0; adding one TG changes more than that TG). "To
answer this question, it would probably need a preparation work package on its own."

**D2 (indicators), paraphrased**: depends on the architecture. Operators other than quadrature are more complex:
interpolation gives no single global value per TG (it depends on the evaluation points). Some indicators depend on
one TG only (e.g. cost = number of points), others on the "results" of previous TGs. Idea: a **general refinement
engine** that makes all management decisions (which TGs to refine, inserting them into the sparse grid, …) and
ranks by **one indicator value per tensor grid**, obtained by calling a specified **indicator** with the tensor
grid; how the value is computed is left entirely to the indicator. The operator (quadrature, interpolation) is
thereby specified indirectly by the chosen indicator. Open problem: how everything is managed, e.g. how the
relevant values are passed between consecutive refinement calls.

### Owner's answers to the vision clarifications (2026-11-30)
Session's questions: (1) indicator contract (composable; engine asks for priority + optional error contribution?),
(2) who owns function values (shared store recommended), (3) iterative refinement: change of indicator between
calls? start from a grid not built by refinement?, (4) which grid types are refinable, (5) user-defined indicators
in C++ / Python?
1. **One indicator per engine.** A gain / cost composite is realized as a **default indicator that takes two other
   indicators** (one for the gain, one for the cost) and returns e.g. gain / cost.
2. **Function values are stored only in a cached source function, if the end user uses one.** (→ D3: no index
   value store in the engine / indicators.)
3. Changing the indicator between refinement calls on the same grid: **yes**. Starting the refinement from a grid
   that was not built by refinement (e.g. a complete grid): **yes**.
4. One refinable grid type is enough at first, but **both** (`SparseGrid`, `DeltasSparseGrid`) are intended.
5. User-defined indicators: **yes in C++** (subclasses), **not in Python** (Python gets the built-in indicators only).

## D3 — Value reuse → decided by the owner's answer 2 (2026-11-30)

- **Options (plan)**: (a) index value store (9–73 ns per covered point, 8·m B / point; each point evaluated once) ·
  (b) only `CachedSourceFunc` (+170–480 ns per looked-up point, 8(d + m + 1) B / point) · (c) none (2.0–2.8x the
  evaluations of (a) for quadrature).
- **Recommendation (plan)**: (a) for nested nodes, switchable off.
- **Owner (2026-11-30)**: function values are stored only in a cached source function, if the user uses one →
  **(b) when the user passes a cached function, else (c)**. No value store in the engine.
- **Consequences**: refinement without a cached function re-evaluates points that earlier tensor grids had
  already evaluated (quadrature: 2.0–2.8x evaluations, WP-62); the docs / examples recommend a cached function
  for refinement. Indicator-derived data per tensor grid (e.g. Q_ℓ, Δ_ℓ) is not function values (see follow-up
  question). Concurrent misses of the same key are evaluated twice by today's cache (WP-77 finding; WP-87 "wait on
  in-flight keys" optional, owner 11-25 "not important") — candidates of one batch share backward-neighbour points,
  so this matters for refinement (see plan).

## D8 (cont.) — tolerance with one indicator, budget semantics (2026-11-30)

- **Question**: the engine ranks on one value; a gain / cost composite does not give an error, but the tolerance
  needs η = Σ of error contributions of the active MIs. (i) the indicator interface has the ranking value + an
  *optional* error contribution (composite forwards its gain indicator's; tolerance criterion only available when
  the indicator provides one) · (ii) tolerance on the ranking value itself (e.g. max value < tol, as SGMK).
- **Owner (2026-11-30)**: first **(i)** ("because it's simpler, or is this very problematic?"). Session: not
  problematic — one optional virtual (default "no error estimate"); (ii) would have been slightly less interface but
  gives the tolerance an indicator-dependent meaning. **Owner, revised (2026-11-30)**: consider **both (i) and (ii)**:
  the implementing work package implements both variants and the owner decides together with that work session.
- **maxEvaluations with a cached function**: (a) counts the requested points (known before a batch: TG sizes), never
  overshot · (b) counts real evaluations (misses), may overshoot by one batch. **Owner: (a)**; real evaluations are
  reported in the statistics (cache statistics).
- **Derived data**: an indicator may keep its own derived data per tensor grid (e.g. Q_ℓ) across calls — **owner:
  yes**; *where* it is stored across refinement calls is open (→ D4 / state ownership).

## D7 — decided (2026-11-30)

- **Owner**: keep the current growth functions (no built-in standard CC growth); growth functions are not expected
  from Python. With D3 (no value store) the refinement core does not need nestedness (inclusion–exclusion over the
  Q_ℓ of the backward box works for any family / growth). **WP-63 leaves the prerequisites**: it becomes an optional,
  independent WP (count-based `isNested(n, m)` + index maps; benefit: `DeltasSparseGrid` and a "new points" cost
  indicator for custom C++ growth functions). The wrong growth-function docs (doubling documented as 2^{ℓ−1} + 1,
  linear as ℓ) go to the hygiene backlog. **Owner: "Yes."**

## D4a — Where indicator results live across refinement calls (2026-11-30)

- **Options**: A in the indicator object (user keeps it alive; keyed by MI; engine state reconstructed from the grid
  — "maximal MIs = active" — or kept with the grid's set if the preparation WP says so) · B in a refiner object per
  grid (indicator + data + engine state) · C in the grid (mechanism like the cross-call operator data cache) · D
  nowhere (recompute per call).
- **Recommendation (session)**: A (data lives where its meaning is known; dies with an indicator change; grid free of
  refinement state; works with in-place growth and with a new grid per call; `memoryBytes()` for transparency).
- **Owner (2026-11-30)**: **option A.** Side note: consider renaming the indicator classes to something like
  "RefinementTarget"; decide later (less important).

## D4 — Architecture: preparation WP, API form, how the preparation WP runs (2026-11-30)

- **Settled by earlier answers** (WP-101 sub-decisions): refinement starts from a grid (also one not built by
  refinement; a fresh start = root-only grid, e.g. `CompleteSGGenInstr(0, d)`) → no separate setup type
  (`SGCoreAttributes` vs. `SGGenInstr`); no `NodeStorage&` parameter (the grid's storage is used); the Python return
  type of `genInstr()` / the owning instruction matter only if a refinement call returns a new grid (→ preparation WP).
- **D4b — scope of the preparation WP** (session's proposal): (1) list every structure in-place growth touches, for
  `SparseGrid` and `DeltasSparseGrid`, and how it would be updated (incremental CT coefficients; SG "only c ≠ 0"
  invariant; WP-77 TG order; node slots / dangling views; cross-call operator data; immutable DSG indices / tries;
  const / thread safety; Python); (2) compare with a new grid per refinement call built from set + incremental
  coefficients (grid constructor from (MIs, coefficients) or an owning instruction); (3) measure the per-call cost
  of both at d = 10 / 50 / 100 on today's code; (4) deliver a recommendation, the preparatory changes (e.g. a public
  "add tensor grids" API), the grid type to make refinable first, and the engine / indicator interface in enough
  detail for the implementation WPs. **Owner: "sounds good".**
- **D4c — API form**: (a) free function `refine(grid, indicator, criteria)` · (b) member `grid.refine(indicator,
  criteria)`. **Owner: (b) for in-place growth ("makes it clearer that the sparse grid itself changes"), (a) if a
  new sparse grid is returned.** → follows from the preparation WP's in-place / new-grid outcome.
- **D4d — how the preparation WP runs**: (a) autonomous like WP-62 · (b) interactive. **Owner: (a) autonomous, but
  the session can ask the owner at any time about any decision or concern.**

## D2 — Built-in indicators and the recommended combination (2026-11-30)

- **Proposal (session)**: first release ships `QuadratureGain` (|Δ_ℓ Q| from the stored Q of the backward box, with
  error contribution), cost indicators `TensorGridPointCount` (all points of ℓ: real cost without a cache /
  non-nested) and `NewPointCount` (points not in a coarser TG: real cost with a cache + nested nodes; needs
  nestedness: doubling / linear today, custom growth with optional WP-63), composite `Ratio(gain, cost)` (forwards the
  gain's error contribution). Docs recommend `Ratio(QuadratureGain, NewPointCount)` with a cached function (= WP-62's
  `ggp`); plain `QuadratureGain` stays valid (profit vs. |Δ| 0.40–1.20, no clear winner); GG safeguard (w < 1) =
  future composite (4–6x worse on the interaction case). Names provisional ("RefinementTarget" naming open).
- **Owner (2026-11-30)**: "D2 sounds good."

## Scope of the first usable release (2026-11-30)

- Proposal: quadrature only; one grid type (preparation WP chooses); all node families / growths (incl. custom C++);
  all boundary offsets like the operators (WP-84 not a prerequisite); vector values in a WP right after the first
  release; cached functions yes; Python yes (built-in indicators only).
- **Owner (2026-11-30)**: vector values as a follow-up to the first release, **but the first release must be aware
  that they will definitely come** (design T interfaces in the engine / indicator contract from the start). Asked
  what "offsets ≥ 2 allowed without WP-84" means → explained (below; pending).
- Remaining old-plan pieces: WP-71 (C1, operators reading the driver's value blocks) **dropped** (obsolete without a
  value store; a cached function does it); WP-72 (C2, resume / persistence) → **future work, unplanned** (largely
  covered by a persistent cache + rebuilding the grid). **Owner: "Agree."**

## Load balancing across threads (owner's addition, 2026-11-30)

- **Owner**: benchmark / explore at some point how well the load is distributed across threads; if the balance is
  not good enough, consider parallelizing the processing of a single tensor grid (conceptually splitting tensor
  grids into chunks).
- **Session's notes**: (1) WP-77 already analysed a TG split for the operators (model `results/WP-77/split-sim.md`:
  with largest-first order only two judged grids stayed above the balanced share; cost: row-range entry into
  `weighted_sum::sumOverRows`, task list, partial buffers, round-off change; the owner dropped it on 11-25 for the
  operators). Refinement batches differ: few, large candidate TGs per round late in a run, so the trade-off must be
  re-measured there. (2) The engine / indicator batch interface must not prevent chunking (the indicator gets the
  whole batch and may split large TGs internally) → requirement for the preparation WP. (3) Measurement: per-thread
  load (busy time / evaluations per thread, WP-76 style) in the engine WP's feature benchmarks; the exploration and
  any chunking go into the tuning WP (with D5, incl. the 256-core machine).

## Offsets ≥ 2 / WP-84 (2026-11-30)

- **Question**: below an offset k ≥ 2, equi / CC `getQuadRule(n, includeBoundary = false)` ignores the flag (rule
  for nodes with boundary on inner-only nodes; e.g. Simpson weights on {¼, ½, ¾}: ∫x² off by 0.0625); offsets 0 / 1
  unaffected (offset 1: level 0 = 1 node, weight 1, exact). `QuadratureGain` uses the same rules as `quadrature`.
  Options: (a) allow all offsets, WP-84 independent · (b) only offsets 0 / 1 until WP-84 · (c) WP-84 as a
  prerequisite of the first release.
- **Recommendation (session)**: (a).
- **Owner (2026-11-30)**: **(c)** — "WP-84 should be a small change that has to be done anyway", so it is done
  **before the implementation of the refinement functionality**.

## Naming (2026-11-30)

- **Question**: "adaptive" is taken by the adaptive cache (`CachePolicy::Adaptive`, `misc::adaptive_caching`,
  `miscellaneous/caching/adaptive/`). Options: (a) "refinement" · (b) "dimension_adaptive".
- **Owner (2026-11-30)**: prefix **`dimension_adaptive_refinement`** for files (and directories), a shorter prefix
  **`DimAdaptRef`** for C++ code (e.g. classes).
- **Session's derivation (for the plan; owner may adjust)**: directories `dimension_adaptive_refinement/` under the
  matching subdirectories (e.g. `tools/dimension_adaptive_refinement/`); types `DimAdaptRefCriteria`,
  `DimAdaptRefStatistics`, `DimAdaptRefIndicator` (or `…Target`, open); namespace for internals
  `tools::dim_adapt_ref` / `misc::dim_adapt_ref` (snake_case of the C++ prefix); member / function name `refine`.
  The empty untracked `refinement/` directories under `src/sgpp/combigrid/{,tools/,miscellaneous/}` are leftovers →
  delete (owner housekeeping).

## WP split, prerequisites and order (2026-11-30)

- **Proposal (session)**: WP-100 (already next) → WP-84 → WP-85 → R0 architecture study (autonomous, may ask the
  owner) → R1 preparatory changes → R2 engine core (old 64) → R3 quadrature indicators + feature benchmarks (old 65)
  → R4 Python + docs (old 68) = **first usable release** → R5 vector values (old 66) → WP-95 → R6 second grid type →
  WP-94 → R7 interpolation indicators (old 67; D9 decided there) → R8 tuning (θ / maxBulk, load balance + chunking,
  256-core machine, reproducibility revisited) at the end. Independent / optional: WP-63 (count-based nestedness),
  WP-87 (after R3's duplicate-evaluation numbers). Future, unplanned: lazy + exploration (old 69), buffering (old 70),
  resume / persistence (old 72), GG safeguard composite, further indicators. Dropped: old 71, non-nested part of old
  66. Hygiene: growth-function docs; empty `refinement/` dirs; hygiene O no longer a prerequisite.
- **Owner (2026-11-30)**: "The split and order looks good to me."

## Reproducibility (revisited at the end, 2026-11-30)

- **Sources**: default maxBulk = 4 × threads (D5) → batches, set and result depend on the thread count (an explicit
  maxBulk removes that); the run-time criterion (inherent); η / priorities / Q_ℓ / coefficients are independent if
  built like the operators (index-addressed slots, ordered compensated sums; ≈ 0 cost); ties broken by MI order (free);
  later chunking with thread-count-independent boundaries; cached f has no effect on values; user indicators are the
  user's responsibility.
- **Options**: (a) guarantee with documented exceptions (explicit maxBulk + no time limit → set, coefficients,
  estimates, statistics except times bitwise independent of threads and runs; tested at 1 / 2 / 3 / 16 t) · (b)
  nice-to-have only, no guarantee (deterministic sums where easy, nothing tested or promised) · (c) stronger:
  thread-independent default maxBulk (would reverse D5 for now).
- **Recommendation (session)**: (a).
- **Owner (2026-11-30)**: **(b)** — nice-to-have only, as the CLAUDE.md §5 guideline; no guarantee, no tests
  required. Where it does not hold (default maxBulk, run time), document it (CLAUDE.md §5).
