# WP-107 — CLAUDE.md text for R4 (first usable release of the refinement)

Completes the WP-122 draft (`results/WP-122/claude-md-draft.md`) with the state after WP-106 / WP-107
(built-in indicators, Python bindings, owner decisions D1–D4 of WP-107). CLAUDE.md is the owner's file.

## §2 Module essentials — new paragraph after the operators (before "Examples:")

```markdown
**Dimension-adaptive refinement**: `SparseGrid::refine(indicator, criteria)` grows the grid in
place (Gerstner–Griebel with bulk marking) and returns `DimAdaptRefStatistics` (stop reason,
added MIs, requested points, error estimate, times). A `DimAdaptRefIndicator` ranks candidate MIs
per batch (larger = refine first); built-in: `DimAdaptRefQuadGainIndicator(f)` (|Δ_ℓ Q|, with
error contributions; `getIntegral()` == `quadrature` of the refined grid within round-off), the
cost indicators `DimAdaptRefNewPointsIndicator` (1 / points no coarser TG has = the cache misses)
and `DimAdaptRefTGPointCountIndicator` (1 / points), and `DimAdaptRefCompositeProductIndicator(first,
second)` (product, error contributions of the first). Recommended: gain(cachedF) × new points with
a `CachedSourceFunc`. Indicators keep their data across calls keyed by MI content
(`misc::dim_adapt_ref::MIRecordMap`; a first call on an unseen grid computes its whole closure).
`DimAdaptRefCriteria` = tolerances (relative to the root's error contribution, per output), per-call
budgets (`maxTensorGrids`, `maxEvaluations` = requested points, `maxSeconds`; never exceeded),
`maxLevel`, bulk parameters (`bulkThreshold`, `maxBulk`; 0 = 4 × threads, set it for
thread-count-independent results); at least one bounding criterion is required. Calls can be
repeated (a user loop), also with another indicator; the result equals a grid built from the same
MI set. C++ users may subclass `DimAdaptRefIndicator` (`DimAdaptRefContext` / `DimAdaptRefBatch`,
reached through `dim_adapt_ref_indicator.hpp`, not in the umbrella header); Python gets the
built-ins only. The engine (`tools::dim_adapt_ref::DimAdaptRefEngine`) works on the grid's closure
and regular nodes and is independent of the grid type (`DeltasSparseGrid::refine`: WP-109).
```

## §2 — one sentence to add to the pipeline paragraph (closure types)

```markdown
The closure types are public (also in Python): `MIDownwardsClosure` (set questions: closure,
lookups, maxima, maximal MIs, `sameSet`) and `CTCoeffMIClosure` (+ coefficients of a
`CTCoeffStrategy`, default `RegularCTCoeffStrategy`); MI parameters are `std::span<const LvlType>`,
returned views `LvlMIView` (owner, WP-107: no module-wide change).
```

## §6 Gotchas — replace the "Not implemented" line and add three gotchas

Replace

```markdown
- Not implemented (details: module reference): dimension-adaptive refinement (caller builds the loop
  on `MIVecSGGenInstr`), dimension-wise boundary offsets, Leja nodes.
```

with

```markdown
- Not implemented (details: module reference): `DeltasSparseGrid::refine` (WP-109), vector-valued
  refinement indicators (WP-108), interpolation indicators (WP-110), dimension-wise boundary
  offsets, Leja nodes.
- `refine` that adds MIs re-sorts the grid into the canonical TG order: it invalidates views,
  ranges, iterators and tensor-grid indices (node spans of kept (dimension, level) pairs stay
  valid) and clears the cross-call operator data cache; a call that adds nothing leaves the grid
  unchanged (`stats.addedTensorGrids`; e.g. a `maxEvaluations` below the points of the best MI's
  candidates). Indices of the indicator's `DimAdaptRefContext` are per call.
- `refine` works in place: invalid criteria throw before any change, but an exception of the
  indicator, its source function or the node generation (or `bad_alloc`) leaves a grid that may
  only be destroyed or assigned again (owner D4); the indicator stays usable.
- Refinement indicators: values ≥ 0 and not NaN (else `runtime_error`); a value may depend only on
  the MI and its backward box (the engine re-asks for MIs: cache by content); one virtual call per
  batch, never per point; run batches through `tools::dim_adapt_ref::forEachInBatch` (work gate,
  exception capture). Built-in indicators hold the source function and composites their parts
  **by reference** (they must outlive the indicator; a `CachedSourceFunc` is not sliced); a
  composite forwards every hook and calls its parts' `adoptCoreAttributes` in `beginRefinement`.
```

## §6 Gotchas — existing "New grid types" bullet (one sentence to add)

```markdown
  … A refinable grid type with regular nodes hands its node handler to the engine (protected
  `getNodeHandler()`, as `SparseGrid::refine`); a type with delta nodes passes the engine its own
  regular handler.
```

## §7 Python bindings — two essentials to add

```markdown
- Refinement and closure types (`DimensionAdaptiveRefinement.i`, `MIClosure.i`):
  `SparseGrid.refine(indicator, criteria)` with the four built-in indicators (keep-alive of the
  source function / parts on the proxies; no Python subclasses, context / batch C++ only);
  `MIDownwardsClosure` / `CTCoeffMIClosure` / `RegularCTCoeffStrategy` with copies instead of views
  and checked indices. A function that evaluates a source function held by another object (as
  `refine` via the indicator) needs a handler that finds it (indicator registry).
- A raising Python callable: the binding records the exception and throws
  `python::PythonCallableError`; the operators / `refine` pass it out of their parallel regions and
  the handlers re-raise the Python exception. Forwarders that build Python objects take the GIL
  (`swig -threads`) — prefer returning wrapped containers (`std::vector` → tuple).
```
