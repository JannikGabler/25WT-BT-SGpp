# WP-138 — Node families, interpolation methods, quadrature rules: re-design exploration

Status: PROPOSED · Type: exploration · Date: 2026-12-20 · Base commit: 43671da60
Recommendation: accept; implement as four WPs in this order: 139a (bug fix) → 139b (concepts, weight table) → 139c (nestedness, growth functions) → 139d (simplification review), then WP-110.
Agreement: the owner agreed to every design point and to `plan.md` as a whole (2026-12-20, `decisions.md`).
Machine: `envcheck` ok, judged build; prototype timings are exploratory (one run, no A/B), no `calibrate`.

## Change
- None in library, tests, bindings or benchmarks. New: `results/WP-138/` (`owner-points.md`, `analysis.md`, `proposal.md`, `code-overview.md`, `decisions.md`, **`plan.md`** = the result, `proto/`).

## Agreed design
- Three separate, stateless concepts (family, rule, method), used as plain objects through one handle template (`setNodeFamily(ClenshawCurtisNodes())`). `getQuadRule()` / `getInterpolationMethod()` without arguments; distinctions by parity / boundary inside the rule or method.
- Weights are computed only through `genWeights(NodeSet, out)` and passed to the formula as an argument. One table per grid, (dimension, level) → weights, replaces `InterpMethodTable`, `QuadWeightTable` and probably `QuadWeightsPerLevel`.
- The global barycentric weight cache of WP-07 is removed (revisited with the owner). Future weight caches wrap a rule or method, as `CachedSourceFunc` wraps a function; the design is prepared for it.
- Rule / method selectable per operator call (C++).
- Cache keys own their family → both halves of the custom-family bug disappear by construction.
- Nestedness: positions of a coarser set in a finer one, by default from comparing the nodes; no assumption about the growth.
- Growth functions become a fourth concept of the same shape: `GrowthFunction` (`DoublingGrowth`, `LinearGrowth(first, step)`, custom classes with parameters) replaces `Lvl2GPCntFunc` (139c). No custom classes from Python (owner).

## Findings
- **Bug (existing): `interpolate` with cc nodes is wrong on levels ≥ 2 without boundary nodes** (offset ≥ 3 or no boundary): `SecondTypeChebyshevNodes::getInterpolationMethod` ignores `includeBoundary`. A cubic is off by up to 4.8e-4, the textbook operator by 1e-17. Verified for the SG; the DSG uses the same method. The oracle tests stop at offset 2. → 139a.
- One basis-value kernel with the weights as argument: cc bitwise, about the same speed.
- Closed-form weights: more accurate and O(n), but **not for equidistant nodes**: from level 5 on (useless results already) errors grow up to 366x → equi keeps the generic weights.
- Today's DSG operators already work for unusual nested growths (43 combinations equal the SG within round-off); only the nestedness interface blocks them. cheb1 is nested for 1, 3, 9, 27.
- Passing node positions to every rule would cost the DSG up to 11 % of a first call (cc d2) → `NodeSet` fetches them on request.

## Gain vs. cost
- Gain: simpler, extensible code; rough estimate −1000 lines. Performance expected neutral, to be shown in 139b.
- API: breaking for custom families / rules / methods and every `NodeFamily*` (C++, Python). Growth functions: every `setLvl2GPCntFunc` call (139c). Six protected benchmark files need small patches by the owner in 139b, two of them again in 139c.
- Results: last bits of equi / cheb1 interpolation change; quadrature and cc interpolation with boundary bitwise.

## Tests / reference check / benchmarks
- Not run (no code change). `perf.py verify` ok.

## Attempts not kept
- Weights as functions of the family (draft 1; fewest classes): not modular, one subclass per rule × nodes combination.
- Nestedness by a divisibility rule with default "not nested": rejects valid combinations.

## Profile shift / follow-ups
- PLAN entries: WP-63 absorbed by 139c, WP-60 mostly by 139b; WP-137 keep (low); WP-98, WP-112 independent; WP-09, WP-110 enabled; hygiene N, AE (139b), R (139b / c).
- WP-110: its prompt should be written against 139b / c; the indicator keeps its own weight table across `refine` steps.
- Optional later: a generic interpolatory quadrature rule (custom families would need their nodes only; Leja).
- Measurement: `steady_clock` costs ≈ 1.9 µs per read on this machine (HPET) → ad-hoc timers must subtract it.
- Documentation backlog: which nodes a rule / method fits; equidistant interpolation is usable up to about level 4; "growth" counts inner nodes; SWIG: no trailing `requires` on members, `%ignore` only the template constructor of a handle.

## Revert
Nothing to revert (only `summaries/` and `results/WP-138/`).
