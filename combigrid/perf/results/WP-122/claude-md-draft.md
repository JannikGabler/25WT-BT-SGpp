# WP-122 — draft of the CLAUDE.md text for R4 (WP-107)

CLAUDE.md is the owner's file: this is a proposal to apply with R4 (first usable release), when the
built-in indicators (WP-106) and the Python bindings (WP-107) exist. WP-106 filled in the built-in
indicators (names: owner 12-13). Wording follows the current
CLAUDE.md style (dense, one line per fact). Items marked *(after WP-106 / 107)* depend on those WPs.

## §2 Module essentials — new paragraph after the operators

```markdown
**Dimension-adaptive refinement**: `SparseGrid::refine(indicator, criteria)` grows the grid in
place (Gerstner–Griebel with bulk marking) and returns `DimAdaptRefStatistics` (stop reason,
added MIs, requested points, error estimate, times). The `DimAdaptRefIndicator` ranks candidate
MIs per batch (built-in, WP-106: `DimAdaptRefQuadGainIndicator(f)` = |Δ_ℓ Q| with error contributions and
`getIntegral()` (== `quadrature` of the refined grid within round-off), cost indicators ranking
the cheapest first (1 / cost) `DimAdaptRefNewPointsIndicator` (points no coarser TG has, bitwise:
the cache misses, any family) / `DimAdaptRefTGPointCountIndicator`, and
`DimAdaptRefCompositeProductIndicator(first, second)` (product of the ranking values, error
contributions of the first); every indicator ranks the better MI higher, so each is usable alone;
recommended: the product of `DimAdaptRefQuadGainIndicator(cachedF)` and
`DimAdaptRefNewPointsIndicator` with a `CachedSourceFunc`; C++ users may subclass it, Python gets the
built-in ones only); it keeps its data across calls keyed by MI content
(`misc::dim_adapt_ref::MIRecordMap`; `DimAdaptRefQuadGainIndicator`: Q_ℓ per MI, so a first call on an
unseen grid computes its whole closure).
`DimAdaptRefCriteria` = tolerances (relative to the root's error contribution, per output),
per-call budgets (`maxTensorGrids`, `maxEvaluations`, `maxSeconds`; never exceeded), `maxLevel`,
bulk parameters (`bulkThreshold`, `maxBulk`; 0 = 4 × threads, set it for thread-count-independent
results); at least one bounding criterion is required. Calls can be repeated (a user loop), also
with another indicator; the result equals a grid built from the same MI set. The engine
(`tools::dim_adapt_ref::DimAdaptRefEngine`) works on the grid's closure and regular nodes and is
independent of the grid type (`DeltasSparseGrid::refine`: WP-109).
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
  refinement indicators (WP-108), dimension-wise boundary offsets, Leja nodes.
- `refine` that adds MIs invalidates views, ranges, iterators and tensor-grid indices of the grid
  (as every closure change; node spans of kept (dimension, level) pairs stay valid) and clears the
  cross-call operator data cache; a call that adds nothing leaves the grid unchanged (check
  `stats.addedTensorGrids`). Indices of the indicator's `DimAdaptRefContext` are per call (not the
  grid's tensor-grid indices).
- `refine` works in place: invalid criteria throw before any change, but an exception of the
  indicator or the node generation (or `bad_alloc`) leaves a grid that may only be destroyed or
  assigned again (owner D4).
- Refinement indicators: values ≥ 0 and not NaN (else `runtime_error`); a value may depend only on
  the MI and its backward box (the engine re-asks for MIs, e.g. the root and the active ones at
  the start of every call: cache by content); one virtual call per batch, never per point; run
  batches through `tools::dim_adapt_ref::forEachInBatch` (work gate, exception capture).
  Built-in indicators hold the source function and composites hold their parts **by reference**
  (they must outlive the indicator; a `CachedSourceFunc` is not sliced); a composite forwards every
  hook and calls its parts' `adoptCoreAttributes` in `beginRefinement` (it is not virtual).
```

## §6 Gotchas — existing "New grid types" bullet (one sentence to add)

```markdown
  … A refinable grid type with regular nodes hands its node handler to the engine (protected
  `getNodeHandler()`, as `SparseGrid::refine`); a type with delta nodes passes the engine its own
  regular handler.
```

## §7 Python bindings *(after WP-107)*

```markdown
- Refinement in Python: `SparseGrid.refine(indicator, criteria)` with the built-in indicators;
  `DimAdaptRefContext` / `DimAdaptRefBatch` are C++-only (no Python indicators, owner D2 11-30).
```
