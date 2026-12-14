# WP-108 — CLAUDE.md draft (owner's file; apply on acceptance)

Three edits. Old text → new text.

## §2, bullet "Dimension-adaptive refinement"

Old:
```
  first): `DimAdaptRefQuadGainIndicator(f)` (|Δ_ℓ Q|, error contributions, `getIntegral()`),
  `DimAdaptRefNewPointsIndicator` (1 / new points = cache misses), `DimAdaptRefTGPointCountIndicator`
  (1 / points), `DimAdaptRefCompositeProductIndicator(first, second)`; recommended: gain(cached f) ×
  new points. `DimAdaptRefCriteria`: tolerances (relative to the root's error contribution, per
  output), per-call budgets (`maxTensorGrids`, `maxEvaluations` = requested points, `maxSeconds`;
```
New:
```
  first): `DimAdaptRefQuadGainIndicator(f)` (f scalar or `VectorSourceFunc` (m outputs): error
  contributions |Δ_ℓ Q_k| per output, ranking = their norm (`setOutputNorm`, default max),
  `getIntegral()` → `DataVector` of m values, also m = 1), `DimAdaptRefNewPointsIndicator`
  (1 / new points = cache misses), `DimAdaptRefTGPointCountIndicator` (1 / points),
  `DimAdaptRefCompositeProductIndicator(first, second)`; recommended: gain(cached f) × new points.
  Norms: `VectorNorm` (`type_defs.hpp`, `std::function` over a vector of values; built-ins
  `maxNorm` / `sumNorm` / `euclideanNorm` / `weightedMaxNorm` in `functions/norms/default_norms.hpp`;
  a single value is returned unchanged). `DimAdaptRefCriteria`: tolerances (‖η‖ ≤
  max(rel · ‖root's contributions‖, abs), ‖·‖ = `outputNorm`, default max), per-call budgets
  (`maxTensorGrids`, `maxEvaluations` = requested points, `maxSeconds`;
```

## §6 Refinement, bullet "Indicators"

Old:
```
  exception capture). Built-ins hold f and composites their parts **by reference** (must outlive the
  indicator; no slicing of a `CachedSourceFunc`); a composite forwards every hook and calls its parts'
  `adoptCoreAttributes` in `beginRefinement`.
```
New:
```
  exception capture). Built-ins hold f and composites their parts **by reference** (must outlive the
  indicator; no slicing of a `CachedSourceFunc`); a composite forwards every hook and calls its parts'
  `adoptCoreAttributes` in `beginRefinement`. Output norms run serially (ranking: after the batch's
  parallel loop; tolerance: engine), are checked like indicator values and must not depend on the
  call history; scalar results must stay bitwise (every built-in returns its single value).
```

## §6 Misc, "Not implemented"

Old:
```
- Not implemented: `DeltasSparseGrid::refine` (WP-109), vector-valued refinement indicators (WP-108),
  interpolation indicators (WP-110), dimension-wise boundary offsets, Leja nodes.
```
New:
```
- Not implemented: `DeltasSparseGrid::refine` (WP-109), interpolation indicators (WP-110), vector
  norms from Python callables, dimension-wise boundary offsets, Leja nodes.
```

## §7, bullet "Refinement / closures"

Old:
```
- Refinement / closures (`DimensionAdaptiveRefinement.i`, `MIClosure.i`): `SparseGrid.refine` with the
  four built-ins (proxies keep f / parts alive; no Python subclasses); closure types and
```
New:
```
- Refinement / closures (`DimensionAdaptiveRefinement.i`, `MIClosure.i`): `SparseGrid.refine` with the
  four built-ins (proxies keep f / parts alive; no Python subclasses; the gain's constructor is
  overloaded for `SourceFunc` / `VectorSourceFunc`: `%pythonappend` reads `args[0]`), the built-in
  vector norms (`Norms.i`: opaque `VectorNorm` proxy, no Python callables); closure types and
```
