# WP-138: analysis of today's design (2026-12-20)

Code at 43671da60; paths relative to `combigrid/src/sgpp/combigrid/`. Line counts incl. Doxygen. Timings: exploratory, one run,
judged build, no A/B; clock overhead subtracted; `proto/run.sh`, raw outputs `proto/*.txt`.

## 1. What exists

| concept | types | files / lines | handed out as | valid for | data cached where |
|---|---|---|---|---|---|
| node family | `NodeFamily` + 3 classes + 4 getters | 18 / 1357 | raw non-const pointer to a singleton | all node sets | nodes: `NodeCache` (key holds the address) |
| quadrature rule | `QuadRule` + 5 classes + 5 getters + weight tools | 25 / 1415 | raw non-const pointer, per (n, boundary) | some node sets (parity, boundary) | per call in `misc::QuadWeightTable`, or kept in the grid (option, default off); again in `QuadWeightsPerLevel` (refinement); again in `comp1DWeights` (DSG) |
| interpolation method | `InterpolationMethod` + 2 classes + 2 getter files + weight tool | 12 / 997 | `shared_ptr` per (n, boundary), partly without ownership | exactly one node set, or all (depends on the object) | weights: `BarycentricWeightCache` (8 / 383; address in the key); objects: `misc::InterpMethodTable` per call / DSG index |
| tables per (dim, level) | `InterpMethodTable`, `QuadWeightTable`, `QuadWeightsPerLevel` | 6 / 535 | | | |

## 2. Problems

**A. Three polymorphic concepts where one is used.**
1. Nobody chooses a rule or a method: only node families hand them out, and all 4 users of `getQuadRule` only call `genWeights*` on the
   result (`textbook_quadrature.cpp:46`, `deltas_sparse_grid_quadrature_tools.cpp:120`, `quadrature_weight_table.cpp:68`,
   `quad_weights_per_level.cpp:36`). `QuadRule` is an indirection around a function (n, boundary) -> n doubles.
2. The two barycentric classes differ only in where the weights come from. One kernel with the weights as an argument gives
   **bitwise** the results of `OptBarycentricFormula::basisValues` at about the same speed, up to ~35 % faster for n <= 9, one
   slower point at n = 17 (`unified_kernel.txt`).
   For equi / cheb1 it differs in the last bit (multiplying by the inverse sum instead of dividing).
3. Operators call only `basisValues`. Both `interpolate` overloads, their overrides and the two `hasTrivialResult` (about half of the
   method code) are used by tests and benchmarks only (hygiene AE).

**B. Ownership and identity** (P1).
4. Raw pointers to singletons, `shared_ptr` with ownership, `shared_ptr` without ownership (aliasing constructor), pointers to mutable
   objects although everything is const in use.
5. Identity = address, in `NodeLineKey` and `BarycentricWeightKey` -> the known bug (stale nodes after address reuse; threshold
   setters call destroyed families). `NodeFamily::operator==` (pure virtual, `typeid`) exists but no cache uses it.
6. `getSuggestedNodeCacheKeepThreshold` (the reason for the second half of the bug) is overridden by a test only.

**C. Counts and the boundary** (P2, P4).
7. Two conventions: total node count (`genNodes`, `getQuadRule`, `getInterpolationMethod`) and inner count (delta generators, both
   keys). `? 2 : 0` appears at 8 places, the rule `lvl >= offset` too.
8. `genWeights(n)` / `genWeightsInplace(span)`: the count comes once as argument, once from the span; the comment documents
   parameters that do not exist (`quadrature_rule.hpp`).

**D. The same job several times** (P5).
9. "For every (dim, level), get something from the family once per distinct node set": `InterpMethodTable` (compares with the previous
   dimension), `QuadWeightTable` (hash of line + count), `QuadWeightsPerLevel` (hash of rule pointer + count), `comp1DWeights` (no sharing:
   every dimension recomputes). Four implementations, three ways of sharing.
10. `comp1DWeights` and `DSGGlobalInterpIndex::addRowsOfDim` contain the same delta-order loop.
11. SG `quadrature` can keep its data in the grid (option), SG `interpolate` cannot, the weights of one go to a global cache, of the
    other not.

**E. Nestedness.**
12. `isNested(f)` and the two index-map getters know only two function pointers and throw for others; 6 near-identical `if` chains.
    `getNodeIdxMapBetweenLvls` is used by tests only. The delta generators already answer the question from the counts.

**F. Bug found (existing, not in the plan): wrong interpolation with Clenshaw-Curtis nodes without boundary nodes.**
`SecondTypeChebyshevNodes::getInterpolationMethod` ignores `includeBoundary` and returns weights that are right only with boundary nodes.
From level 2 on (7 inner nodes) the result is not the polynomial interpolant. Cubic, d = 1, no boundary: errors 4.8e-4 (L2) to 4.3e-6
(L5), `textbookInterpolate` 1e-17 (`inner_cc_interpolation.txt`). Affected: `interpolate` with cc and offset >= 3 or no boundary, SG
verified, DSG uses the same method (by reading). Not affected: offsets 0 - 2 with doubling growth, quadrature, cheb1. WP-84 fixed the
same gap for quadrature. `textbook_operators_test.cpp` (the oracle) covers offsets 0 - 2 only, where the weights happen to be right.

## 3. Measurements behind the proposal

- **Closed-form barycentric weights** (`closed_form_weights.txt`): O(n) for all three families; error <= 1.4e-15 vs. up to 2e-11 of
  the generic log sums (n = 513); cheb1 n = 129: 3 - 4 us vs. 151 us.
- **But not for equidistant nodes** (`closed_form_end_to_end.txt`): up to level 4 the error is equal or up to 53x smaller; from level 5
  on (65 nodes, Lebesgue constant about 1e16, results useless already: errors 0.2 - 2.6) it grows up to 460. Exact weights cancel fully
  there, inexact ones do not. The reference cases at these levels would probably fail -> equi keeps the generic weights.
- **Generic weights once per grid are affordable**: 11 us at n = 33, 151 us at n = 129 (1 thread). The e2e suite clears the caches per
  run, so it computes them once per run already today.
- **SG weight table** (`data_layer.txt`; includes a parallel region of its own that the operator shares): a batch of cache hits costs
  0.3 - 5 us, today's table 3 - 14 us on small grids. d2 L12: 457 of 2743 us per call at 1 thread are weights, 305 of 511 at 16.
- **Family ownership in a cache key** (shared pointer instead of raw): at most +0.1 us per batch on small grids, +0.4 us at d2 L12.
- **Large rows must stay inside the operator's region**: the cc weights of level 20 take 140 ms on one thread; a barrier before the tensor-grid
  loop would idle the other threads.
- **Python**: a value handle works with SWIG 4.4 (`setNodeFamily(CCNodes())`, `==`; lists need explicit handles; `swig_handle.txt`).
