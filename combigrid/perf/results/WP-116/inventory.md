# WP-116 — Inventory: where the tensor-grid order matters

Base: commit f71df85b4 + WP-104 (staged; committed during the session as f4f749d20, same tree). Verified in the code on 2026-12-05.
Two orders exist today:
- the **storage order**: index `i` of `getLevels()`, `getCoefficients()`, `getDomainTensorGrid(i)` / ranges;
- the **processing order** (WP-77): `SparseGridBase::getTGProcessingOrder()`, a permutation of the storage indices
  (largest first by size class, stable; TGs below total/4096 points share the last class and keep storage order),
  8 B per TG, computed in `computeMetaValues` with every assignment.

## 1. Where the storage order comes from

| Source | Order today | Note |
|---|---|---|
| `CompleteSGGenInstr` (SG: reduced, DSG: full) | \|ℓ\|₁ ascending; within a sum lexicographic, dimension 0 most significant (stars-and-bars bar positions in lexicographic order; parallel population writes by index → deterministic) | canonical for (L, d) |
| `MIVecSGGenInstr`, `SparseGrid` | downwards closure in colex order (WP-03), c = 0 dropped (stable) | then `partitionForExtensiveSG` — a no-op for the order (all c ≠ 0) but copies every MI into a temporary `LvlMIVec` and back (wasted O(nTG·d)) |
| `MIVecSGGenInstr`, `DeltasSparseGrid` | colex closure, **stable-partitioned: c = 0 MIs first**, then c ≠ 0 | partition is a leftover of the removed "extensive sparse grid" (its only other user, `populateExtensiveSG`, is commented out); a complete DSG is **not** partitioned → the two DSG sources disagree |
| `assignTensorGrids(mis)` (WP-104, protected) | as passed | refinement (WP-103 plan §4.1): old grid's order, then MIs turned c ≠ 0, then new MIs in insertion order → **history-dependent** |

## 2. Uses of the order

| Use | Reads | Depends on storage order? (measured: `bits.txt`) |
|---|---|---|
| SG quadrature / mivec (scalar + vector), `tools::quadrature::estimateTensorGrids` | processing order (`schedule(dynamic)`), slot per storage index, `compensatedDotProduct(s)` in storage order | results: **no** (0 of 102 × 5 permutations differ, see §3); scheduling: tail ties only |
| DSG quadrature, `estimateDeltaTensorGrids` | processing order, `compensatedSum(s)` in storage order; `misc::DSGQuadIndex` (coefficient trie "levels in any order", 1D weights per (dim, level)) | results: **no** (0 / 68 × 5) |
| SG `interpolate`, `forEachTensorGrid` | processing order, `compensatedDotProduct(s)` | **no** (0 / 306 × 5) |
| SG `interpolateLinear` | `schedule(dynamic)` in **storage** order (uniform 2^d corners, no processing order; WP-77 owner decision), compensated | results **no** (0 / 306 × 5); scheduling/locality: storage order |
| DSG `interpolate` | **own** `DSGGlobalInterpIndex::tgsBySize_` (full `stable_sort` by nGP, no size classes, **no floor**; 8 B/TG in the cross-call cache) — duplicates the grid's processing order and ignores WP-77's floor; serial path (`< DSG_PARALLEL_MIN_GRID_POINTS`) in storage order; **plain** `std::accumulate` (scalar) / plain `+=` (vector) over the TGs in storage order | **yes**: 941 of 1020 results differ under a permutation; CC median 2.4e-15, max 4.7e-12 relative; equidistant high levels up to 100 % (round-off-dominated: high Lebesgue constants) |
| DSG `interpolateLinear` | `ClosureTrie` (sorts, "any order"), leaf order; chunk sums in leaf order; `combinationTGs()` only for the parallel gate | **no** (0 / 204 × 5) |
| Textbook operators (oracles, serial) | storage order, plain sums | yes (round-off level); tests compare with tolerances |
| `computeMetaValues` | maxima (order-free), processing order | tie-breaks of the processing order only |
| Node slots (`misc::SGNodesHandler`) | per (dim, level) | no; the TG order does not touch the node layout |
| `operator==` | order-insensitive, O(nTG²) | no |
| Public access: `getDomainTensorGrid(i)` / `getUnitTensorGrid(i)`, ranges, `getLevels()`, `getCoefficients()`; Python `getDomainTensorGrid(i)`, `getDomainTensorGrids()`, `getLevels()`, `len` | storage order | documented only as "in their order" (`sparse_grid_base.hpp`); module reference states the generation orders (colex closure) |
| Cross-call operator data, per-MI data | DSG indices keyed by storage index; WP-103: indicator data keyed by **MI content**, engine indices per call | no stable-index requirement anywhere |
| `CachedSourceFunc` concurrency (WP-87) | concurrent misses follow the **processing** order | not the storage order |
| Generation cost | counting sort O(nTG) + 8 B/TG (WP-77: DSG d20 L6 +2.1 ms at 1 t) | — |

## 3. Tests / references that pin an order

| Test | Pins |
|---|---|
| `grids/sparse_grid_storage_test` `Struct_Of_Arrays_And_Views` | grid levels / coefficients == generation output, **in order** |
| `sparse_grid_generation_instructions/complete_sparse_grid_generation_team_size_test` | grid levels == generator output incl. order (team sizes) |
| `…/multiindex_vector_sparse_grid_generation_instruction_test` | MIVec output = colex closure + `partitionForExtensiveSG` (order) |
| `…/complete_multiindex_vector_generation_test` | `areTGsCorrectlyPartitionedForExtensiveSG` / partition helpers |
| `grids/sparse_grid_assign_tensor_grids_test` | assigned grid == fresh grid incl. `getLevels()` order and processing order |
| `tools/sparse_grid/tensor_grid_processing_order_test` | processing orders of concrete grids (incl. "index order on DSG b1 d15 L7") |
| `operators/thread_count_independent_*` | result == compensated combination **in the grid's** storage order (order-agnostic: uses the grid's order) |
| `grids/grid_storage_pinning` | order-independent point hash, results with tolerance → order-free |
| `perf_reference` (protected) | structure hash order-independent; result bits: only DSG `interpolate` would move under another order |

Bit test: `proto/order_proto bits` (`bits.txt`): 102 grids (complete d1–d10, MIVec d3–d8; equi / cc / cheb1;
b0 / b1; unit / shifted), all operators (quadrature, 3 interpolation points, 3 multilinear points), orders lf, lfc,
colex, rev, rand vs. the given order, 16 threads.
