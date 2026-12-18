# WP-109 — owner decisions (in session, 2026-12-17)

Context numbers (exploratory probes against the `WP-128-after` snapshot = HEAD, 1 thread unless noted):
- Call-local regular `misc::SGNodeHandler` (construct + `update` to the closure's levels, lines already in the
  storage): 12 / 18 / 28 µs at d10 / 50 / 100 (refined sets of 1.5k / 11.4k / 16.0k MIs) ≈ 0.03 % of a d100 refine
  call.
- DSG quadrature index phases (`DSGQuadIndex` = 1D weights + `CTCoeffTrie`): weights ≤ 0.12 ms everywhere; trie
  0.21 / 16.7 / 55.7 ms on refined d10 / d50 / d100 sets (3.3k / 241k / 837k trie nodes for 1.0k / 11.0k / 15.5k
  leaves), 0.94 / 2.55 / 11.3 ms on complete cc b1 d10 L6 / d15 L5 / d20 L5. The trie build (`groupByDepth`: one
  counting sort per parent) is ~100 % of the index.

| # | Question | Options presented | Decision |
|---|---|---|---|
| D1 | Placement of `refine`; how a DSG gives the engine regular nodes | (a) public non-virtual `SparseGridBase::refine`, branches on the handler's kind (own handler if regular, else a call-local regular handler) — recommended; (b) NVI: non-virtual + protected virtual hook returning the handler; (c) DSG keeps a persistent regular handler (saves ≈ 28 µs per call at d100; more state / memory). Owner asked for an opinion on a **public virtual** `refine`; answer: works, but the DSG difference is data, not behaviour, post-refine specifics already have `updateClosureDependentData`, and a public virtual makes the whole refinement contract an override point (NVI preferred) | **Revised 2026-12-18: pure virtual `SparseGridBase::refine`**, overridden by `SparseGrid` (engine on its own handler, = HEAD's code) and `DeltasSparseGrid` (engine on a call-local regular handler); no base implementation, no shared helper (the duplicated ~10 lines are accepted). (First decision 12-17: public virtual with the handler-branch default implementation, no overrides.) |
| D2 | Indicators, budgets, statistics on a DSG | (a) identical to the SG: the context has regular tensor grids, `maxEvaluations` / `requestedPoints` = regular points of the new TGs, same MI set as the SG for the same start / indicator / criteria — recommended; (b) count delta points on a DSG (grid-type parameter in the engine, different sets) | **(a) same as `SparseGrid`** |
| D3 | Cross-call operator data cache after a refine call that adds TGs | (a) clear (as every closure change), faster rebuild by the WP-115 part — recommended; (b) incremental index update | **(a) clear + faster rebuild** |
| D4 | WP-115: how to speed up the index build | (a) new serial trie construction from the lexicographically sorted MIs and the common-prefix lengths of neighbours (same trie, bitwise), parallelize only if still dominant — recommended; (b) parallelize the existing per-depth grouping; (c) both | **(a) new serial build** (`ClosureTrie`, which shares `groupByDepth`, = follow-up) |

## Owner questions in session (2026-12-17)

- "Would one realistically refine a DSG, does it make sense?" Answer given: mathematically it is the same
  combination (same set, same coefficients), so refining a DSG = refining the set + the DSG representation; the
  benefit is after refinement (further quantities / operator calls on the adapted set without a cache: each distinct
  point once). Consequence: the judged DSG cases are realistic pipelines (refine, then a second quantity on the DSG)
  instead of pure copies of the SG refine cases (D5 below).
- "Does refining a DSG rely on the non-DSG operator?" Answer given: on its kernel, not on the operator: the gain
  indicator computes Q_l on regular tensor grids with the SparseGrid quadrature kernel and Delta_l Q over the backward
  box; nothing of the DSG operators (delta nodes, index, global weights) takes part. Documented in
  `DeltasSparseGrid::refine` and the module reference.

## D1 revision (2026-12-18)

- Owner: declare `SparseGridBase::refine` abstract and override it in both grid types — the base should stay
  independent of the grid structure (the default implementation branched on the node kind).
- Owner: the promise "every grid type is refinable" is not made: a grid type may be unrefinable (`refine` throws
  before any change). The base documents the contract of the built-in types and that another type may use another
  refinement or throw (e.g. `base::not_implemented_exception`).
- Offered: a protected non-virtual helper with the shared engine call (engine lifetime through the update in one
  place). Owner: no helper — duplicating the small `refine` body is fine, and future grid types may not use the same
  refinement system (a helper in the base would tie the base to the engine).
- Python: both classes declare `refine` again, so SWIG wraps it as declared; the `%extend` forwarder was removed,
  the `%exception` stays in `COMBIGRID_SPARSE_GRID_BASE_METHODS`.

## D5 — judged DSG cases (session choice, protected patches for the owner)

`dsg-refine-cases.patch` (perf_e2e.cpp, perf_reference.cpp, reference.jsonl 155 -> 158) and `noise-dsg-refine.patch`
(baseline/noise_e2e.json 75 -> 78, from the 8-round A/A `e2e-dsg-refine-aa-r8.md`: 23 / 24 metrics within noise,
1 us-scale `setup` outlier). Cases (`refine/dsg/.../then-quad-osc/<cost>`): DSG counterparts of
- cheap d100 s10 n2M (bookkeeping: the DSG update with delta nodes ten times; the operator phase rebuilds the d100
  quadrature index), group `refine/`;
- c1us cached d50 s10 n1M (the recommended pipeline; operator phase: a second, uncached c1us quantity: distinct
  points once), group `refine/ expensive`;
- c100us d10 s1 n10k (evaluation-dominated), group `refine/ expensive`.
Each adds phase `operator` = DSG quadrature of Genz osc (same cost, plain SourceFunc) after the loop. Reference cases:
DSG counterparts of the d100 s10, d50 cached and cont d2 references (+ the osc quadrature value); they equal the SG
references in closure, coefficients, requested points and integrals (bitwise). Not chosen: pure DSG copies of all SG
cases (engine and indicator work are identical: they would measure the same thing twice).
