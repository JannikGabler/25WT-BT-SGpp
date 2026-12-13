# WP-106 — owner decisions (in-session, 2026-12-13)

## Names of the built-in indicators

Question: final names of the four built-in indicators (provisional in WP-102 D2: `QuadratureGain`,
`TensorGridPointCount`, `NewPointCount`, `Ratio`); base class stays `DimAdaptRefIndicator` (WP-122).

Options: (a) plan names `DimAdaptRefQuadratureGain`, `DimAdaptRefTensorGridPointCount`,
`DimAdaptRefNewPointCount`, `DimAdaptRefRatio` (recommended) · (b) shorter names with the module's
abbreviations `DimAdaptRefQuadGain`, `DimAdaptRefTGPointCount`, `DimAdaptRefNewPoints`,
`DimAdaptRefRatio` · (c) role wording `…QuadratureGain`, `…TensorGridCost`, `…NewPointCost`,
`…GainPerCost`.

**Owner: (b) shorter names** (superseded the same day, see the last section). Files: `dim_adapt_ref_quad_gain`, `dim_adapt_ref_tg_point_count`,
`dim_adapt_ref_new_points`, `dim_adapt_ref_ratio` (`.hpp` / `.cpp`).

## `DimAdaptRefNewPoints` on non-nested node families

Evidence (session check on the grid's domain nodes, doubling growth, 1D, levels 0 … 7, new nodes /
nodes per level, i.e. nodes not bitwise present at any lower level):

| family | offset 0 | offset 1 | offset 2 |
|---|---|---|---|
| equi, cc (unit and [-0.5, 1.5]) | 3/3 2/5 4/9 8/17 … 128/257 | 1/1 4/5 4/9 8/17 … | 1/1 2/3 6/9 8/17 … |
| cheb1 (unit and [-0.5, 1.5]) | 3/3 2/5 6/9 12/17 30/33 56/65 126/129 243/257 | 1/1 4/5 6/9 12/17 … | 1/1 2/3 8/9 12/17 … |

equi / CC lines are bitwise nested (= n(ℓ) − n(ℓ − 1)); cheb1 with doubling growth shares the
middle node, the boundary nodes and every node of a level whose inner count divides the finer one
(3 | 15, 7 | 63, …).

Options: (a) generic exact count: per (dimension, level) the nodes not bitwise present at any
lower level of the dimension, cost = product over the dimensions (= the misses of a cached source
function warm with the coarser tensor grids, for every family / growth / offset, incl. custom C++
growth where `NodeFamily::isNested` throws) (recommended) · (b) nested dims n(ℓ) − n(ℓ − 1),
non-nested dims n(ℓ) (cheb1 over-estimated, e.g. 17 vs. 12) · (c) throw for non-nested dims.

**Owner: (a) generic exact count.**

## Ranking convention and final names (owner, 2026-12-13, after the first summary)

Owner's finding: the cost indicators ranked the most expensive tensor grid first, so they were
unusable as indicators on their own. Question: should every indicator rank the "better" multi-index
higher (cost indicators: cheapest first)? Options: (A) cost indicators return 1 / cost, the
composite multiplies ranking values (gain × 1/cost) · (B) costs as a separate interface, `Ratio`
unchanged, an adapter for direct use · (C) cheapest-first ranking plus a raw-cost accessor for the
ratio. Recommendation (session): A.

**Owner: option A.** Names: suffix `Indicator` for all built-ins (consistency), the composite
`DimAdaptRefCompositeProductIndicator`; the cost indicators keep their words:
`DimAdaptRefQuadGainIndicator`, `DimAdaptRefNewPointsIndicator`, `DimAdaptRefTGPointCountIndicator`,
`DimAdaptRefCompositeProductIndicator` (files `dim_adapt_ref_*_indicator.{hpp,cpp}`). The owner may
change the names later as part of the hygiene backlog. Rejected along the way: `DimAdaptRefProduct`
(does not say what is multiplied), `DimAdaptRefRankingProduct` (best of the short ones, owner not
fully satisfied), a `DAR` prefix (opaque; would rename all refinement types and the Python API).
