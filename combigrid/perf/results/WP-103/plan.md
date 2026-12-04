# WP-103 (R0) — Dimension-adaptive refinement: grid architecture and engine / indicator interface

Date: 2026-12-05 · Base commit 6390d5ca9 · Status: **final** — owner's checkpoint 2026-12-05: all four recommendations accepted (§8).
Inputs: `results/WP-102/plan.md` (current plan; §3.3 / §3.6 are the questions answered here), `results/WP-102/decisions.md`,
`results/WP-62/plan.md` §2.3 (old evidence). Prototypes and raw numbers: `proto/`, `raw/`. Every number below: judged build
(`perf.py build normal`), boost off, CC nodes, doubling growth, boundary offset 1, [0, 1]^d; "16 t" = 16 threads
(`OMP_PROC_BIND=close OMP_PLACES=threads`), "1 t" = 1 thread (`OMP_PLACES={4}`); median of 5–9 repetitions.

## 1. Recommendation in short

| Question | Recommendation | Main reason |
|---|---|---|
| In-place vs. new grid | **In-place API, per-call replacement** (variant 1b): `grid.refine(indicator, criteria)` runs the engine on its own structures and, at the end of the call, replaces the grid's tensor-grid state (levels, coefficients, node slots, meta values) in one step and clears its cross-call operator data | same per-call cost as a new grid (O(nTG), 0.2–4.4 ms), the owner's preferred end-user API, no copy / move problem (grids are neither copyable nor movable today), strong exception guarantee; the judged grid code gets one small protected primitive instead of per-round surgery |
| First grid type | **`SparseGrid`** | all node families / growths incl. non-nested (first-release scope); its operator data rebuilds in 0.03 ms, the DSG quadrature index in up to 105 ms after every growth |
| API form | member `SparseGrid::refine(DimAdaptRefIndicator&, const DimAdaptRefCriteria& = {})` → `DimAdaptRefStatistics` (D4c) | follows from 1b |
| Engine state | **reconstructed per call** ("maximal MIs = active") from the grid | 0.8–48 ms at the end of the runs (1–9 % of the call's own work at 1 t); keeps the grid free of refinement state (D4a); keeping it later (in the grid's cross-call cache) stays possible without interface change |
| Indicator interface | batch call on MI indices of an engine-owned **context** (set, coefficients, node slots with headroom), indicator **independent of the grid's layout**; 4 lifecycle hooks; per-MI data keyed by MI content | an indicator must evaluate MIs the grid does not have (candidates with new levels; c = 0 MIs of a `SparseGrid`): shown to work with today's per-TG quadrature kernel at the operator's speed |
| Naming | keep **`DimAdaptRefIndicator`** | standard term (error / refinement indicator); cost indicators are not "targets" |
| Internal namespaces | `tools::dim_adapt_ref` (algorithms), `misc::dim_adapt_ref` (data structures) | snake_case of the C++ prefix, as WP-102 proposed |

## 2. Measurements (prototype `proto/bench_architecture.cpp`, raw: `raw/architecture.txt`)

Synthetic Gerstner–Griebel run (profit = |Δ| / new points, |Δ_ℓ| = Π_{ℓ_k>0} (k+1)^{-1} · 0.25^{ℓ_k−1}, bulk θ = 0.5,
≤ 64 per round, until 1e6 new points; sets of WP-62's size and shape): d = 10: 4 892 MIs, 44 rounds, mean nnz 3.25;
d = 50: 17 794 MIs, 52 rounds, nnz 2.74; d = 100: 22 033 MIs, 58 rounds, nnz 2.55 (99 % of the MIs have c ≠ 0).
Every prefix of the insertion order is downwards closed; columns are per refinement call at the end of the run (ms):

| d (MIs) | threads | rebuild today¹ | of which `computeCTCoeffs` | new SG² | new DSG² | node slots³ | reconstruct from SG⁴ | from DSG⁴ | SG weight table⁵ | DSG quad index⁵ |
|---|---|---|---|---|---|---|---|---|---|---|
| 10 (4 892) | 16 | 3.42 | 0.41 | 0.21 | 0.16 | 0.013 | 2.32 (0.97 + 0.75) | 0.78 | 0.04 | 1.04 |
| 10 (4 892) | 1 | 6.20 | 3.74 | 0.18 | 0.16 | 0.009 | 2.02 (0.95 + 0.76) | 0.76 | 0.03 | 0.88 |
| 50 (17 794) | 16 | 42.7 | 14.3 | 0.89 | 0.61 | 0.029 | 21.4 (5.9 + 5.4) | 5.17 | 0.03 | 17.3 |
| 50 (17 794) | 1 | 194.7 | 188.7 | 1.68 | 1.56 | 0.022 | 21.4 (5.9 + 5.3) | 5.18 | 0.02 | 17.1 |
| 100 (22 033) | 16 | 109.9 | 50.4 | 1.71 | 1.17 | 0.047 | 47.9 (13.7 + 11.7) | 11.3 | 0.03 | 102.5 |
| 100 (22 033) | 1 | 726.8 | 659.6 | 4.39 | 4.04 | 0.031 | 47.8 (13.9 + 11.4) | 11.3 | 0.02 | 104.8 |

¹ `SparseGrid(MIVecSGGenInstr)`: closure + `computeCTCoeffs` + nodes + meta values (what a user loop pays today; WP-62's
73.7 ms at d = 100 / 15 950 MIs on old code). ² Grid from (MIs, coefficients) through an owning instruction without
closure / `computeCTCoeffs` (`PrecomputedGenInstr`, zero library changes): = the work of variant 2 **and** of 1b's
replacement. ³ `genSGNodesHandler` alone (slot re-layout). ⁴ Closure of the stored MIs (library
`downwardsClosure`) + the prototype's hash index + maximal MIs; in parentheses closure + index measured separately (the
combined number is higher by allocator / first-touch effects of the dense prototype; R2's sparse index should be
below the parts). ⁵ Operator data a grown grid must rebuild (cleared cross-call cache): `misc::QuadWeightTable` (+ all
rows) and `misc::DSGQuadIndex` (serial).

Checks (18 / 18 OK): incremental coefficients == `tools::computeCTCoeffs` at every prefix; new SG == rebuilt SG
(sorted MIs + coefficients) and `quadrature` bitwise equal; new DSG == DSG of `MIVecSGGenInstr` (`quadrature` bitwise);
DSG vs. SG 7e-14 … 8e-13. `SparseGrid` / `DeltasSparseGrid`: `std::is_move_constructible_v` = false.

Engine bookkeeping of the prototype (dense MIs, additive hash; insert + incremental coefficients + admissibility +
synthetic priority, serial): 1.3 / 2.1 / 3.7 µs per MI = 6.2 / 38 / 80 ns per new point at d = 10 / 50 / 100 (1 t;
WP-62: 10.5 / 28 / 47.5 ns per evaluation). In a 16-thread process the same serial code ran 2.7x / 2.4x slower at
d = 10 / 50 (1.0x at d = 100) — not investigated (thread placement of the master thread?); R2 should re-measure.

Grid-free indicator (`proto/indicator_proto.cpp`, raw: `raw/indicator.txt`, 1 t): engine-owned node slots up to
max + 1 (`genSGNodesHandler` from one MI of the maximal levels) + indicator-owned 1D weights
(`getQuadRule(n, lvl ≥ offset)`), today's per-TG kernel (`weighted_sum::setUpIterDims` + `sumOverRows`) on
`TensorGridView`s into those slots: Q_ℓ of all 4 892 / 17 794 / 22 033 MIs in 283 / 271 / 439 ms vs. `quadrature(f, sg)`
280 / 270 / 440 ms (same kernel, same speed; setup 0.3–0.7 ms). Σ c_ℓ Q_ℓ in extended precision vs. `quadrature`:
2.8e-15 / 6.3e-14 / 1.1e-12 (vs. `textbookQuadrature` 8.5e-13 / 2.0e-11 / 8.2e-10 — the library's two operators differ
by that much); with a plain double sum 5e-11 … 2e-9 → the estimate needs the compensated sums (`tools/numerics`).

Reading: (1) the rebuild that WP-62 found unaffordable is ≥ 95 % closure + `computeCTCoeffs` at high d; the engine
has the coefficients incrementally, so a grid from (MIs, coefficients) costs 0.2–4.4 ms per call — 16–166x less, and
≪ the call's own work (bookkeeping 6–81 ms, evaluations ≥ 2.3e6 requested points). (2) The node-slot re-layout
that in-place growth needs is 0.01–0.05 ms. (3) Per call, the two variants cost the same; the decision is about API,
semantics and code complexity (§3). (4) The largest per-call item is the engine-state reconstruction from a
`SparseGrid` (closure); it is O(nMI) per call and matters only for many small calls (§5).

## 3. Architecture comparison

Variants: **1a** in-place growth per round (append TGs, patch coefficients, SG c ≠ 0 membership, TG order, slots inside
the grid as the engine runs); **1b** in-place API, per-call replacement (engine works on its own set; one replacement
at the end); **2** new grid per call (free `refine(grid, …)` returning a new grid).

| Aspect | 1a incremental in place | 1b per-call replacement | 2 new grid |
|---|---|---|---|
| CT coefficients | engine (incremental, 2^{nnz} entries per MI) + patch into the grid per round | engine; written once | engine; written once |
| SG "only c ≠ 0" | TGs appear / disappear every round (an MI of the closure can turn c ≠ 0, a stored one c = 0); grid must know the closure | filter c ≠ 0 once at the end (engine has the closure) | as 1b |
| TG order (WP-77) | depends on the total point count (floor class) → recompute O(nTG) anyway; incremental merge not exact | recompute O(nTG) with the meta values (part of the 0.2–4.4 ms) | as 1b |
| `SGNodesHandler` slots | re-layout per new level; every view dangles mid-call | rebuilt once (0.01–0.05 ms); lines never move, old node spans stay valid | new handler; old grid untouched |
| Cross-call operator data | invalidate per round | clear once at the end (SG weight table 0.03 ms to rebuild; DSG quad index ≤ 105 ms) | new grid starts empty; old keeps its data (memory) |
| DSG indices / tries | immutable → rebuild (= clear) | clear | none |
| Views, spans, iterators | dangle during the call | dangle after the call (documented: all views / ranges / `getLevels` / `getCoefficients` / `getTGProcessingOrder`; node spans stay valid) | stay valid (old grid) |
| `const` / threads | operators must not run on the grid during the call | same (non-const member; documented like any modification) | old grid usable concurrently |
| Copy / move | n/a | n/a | grids are neither copyable nor movable → `std::unique_ptr` return or new move semantics (cross-call cache, `const` members) |
| Exceptions (user f throws) | grid half-grown unless rolled back | **strong guarantee**: grid unchanged; the indicator keeps the values it computed (a retry re-evaluates only the failed batch) | strong |
| Python | grid identity kept | grid identity kept; `getLevels()` proxy (into the grid's member) shows the new content | new object; `%newobject` / `unique_ptr` typemap |
| Indicator compatibility | same grid object | same grid object (core attributes unchanged) | content check against a different object |
| Judged code touched (R1) | many structures, per-round paths | one protected `assignTensorGrids(…)` in `SparseGridBase` (+ tests) | a public constructor from (attributes, MIs, coefficients) or an owning instruction (none needed: §2 footnote 2) |
| Per call cost (d = 100, 1 t) | ≈ meta values per round + patches | 4.4 ms + reconstruction | 4.4 ms + reconstruction |
| Owner's wish (WP-102 D4) | in-place | in-place | – |

1a buys nothing over 1b: the indicator never needs the grid during the call (§4.2 — it must evaluate MIs the grid
does not have anyway), and the per-call replacement is cheaper than the call's bookkeeping. 2 differs from 1b mainly
in semantics (old grid kept) at the price of the copy / move problem and a second API form.
→ **1b.** A public "add tensor grids" API (owner's idea for later features) fits 1b as a thin member on the same primitive
(`grid.addTensorGrids(mis)`: closure + incremental coefficients + replacement); not needed by refinement → follow-up.

## 4. Design for R1 / R2 (exact interface; names provisional where marked)

### 4.1 Grid side (R1, judged code)

```cpp
class SparseGridBase {
 protected:
  /// Replaces the tensor grids (levels + coefficients) by @p mis: regenerates the node slots from the grid's
  /// NodeStorage, recomputes the meta values (max sizes, TG order) and clears the cross-call operator data cache.
  /// Strong exception guarantee (new state built first, then swapped in). Invalidates views, ranges, iterators and
  /// the spans of getLevels / getCoefficients / getTGProcessingOrder; node spans of existing (dim, level) pairs
  /// stay valid as long as the new set keeps those levels.
  void assignTensorGrids(std::pair<LvlMIVec, std::vector<CTCoeffType>> mis, bool deltaNodes);
};
class SparseGrid : public SparseGridBase {
 public:
  DimAdaptRefStatistics refine(DimAdaptRefIndicator& indicator,
                               const DimAdaptRefCriteria& criteria = DimAdaptRefCriteria());  // R2
};
```

The constructor and `assignTensorGrids` share the slot / meta code; the construction path stays as it is (neutral).
`refine` = `auto [mis, coeffs, stats] = tools::dim_adapt_ref::refine(*this, /*storesZeroCoeffs=*/false, indicator,
criteria); assignTensorGrids({mis, coeffs}, false); return stats;`. Order of the new TGs: the old grid's in their order,
then MIs that became c ≠ 0, then new MIs in insertion order (deterministic for a fixed batch sequence).

### 4.2 Engine context (R2; what the indicator sees)

The engine owns, for one call: the set (dense flat MIs + per-MI additive hash + open-addressing index: neighbour
lookups O(1) hash + one compare; coefficients; old / active flags), and a node-slot table
(`misc::SGNodesHandler` via `genSGNodesHandler`) up to max + 1 per dimension (grown between batches). The indicator gets a
read-only view, valid during the call:

```cpp
class DimAdaptRefContext {  // public (user indicators are C++ subclasses); members inline getters
 public:
  size_t nDim() const;
  const SGCoreAttributes& getCoreAttributes() const;   // of the grid
  NodeStorage& getNodeStorage() const;                  // of the grid
  size_t nMI() const;                                   // MIs of the set (index = engine order)
  LvlMIView getLevels(MIIdx idx) const;
  CTCoeffType getCoefficient(MIIdx idx) const;          // current (after the batch's insertion)
  bool isActive(MIIdx idx) const;
  MIIdx find(LvlMIView mi) const;                       // NONE if absent
  MIIdx backwardNeighbour(MIIdx idx, size_t dim) const; // O(1) hash; NONE at level 0
  TensorGridView getDomainTensorGrid(MIIdx idx) const;  // into the engine's slots (valid until the next batch)
  TensorGridView getUnitTensorGrid(MIIdx idx) const;
};
struct DimAdaptRefBatch {           // engine-owned buffers
  std::span<const MIIdx> mis;       // candidates, already inserted (coefficients current), largest first
  std::span<double> rankingValues;  // one per MI (scalar, also for vector-valued f: the indicator's norm)
  std::span<double> errorContributions;  // nOutputs() per MI (row-major) if providesErrorContributions()
};
```

### 4.3 Indicator (R2 interface, R3 built-ins, R5 vectors, R7 interpolation)

```cpp
class DimAdaptRefIndicator {
 public:
  virtual ~DimAdaptRefIndicator() = default;
  virtual size_t nOutputs() const = 0;                       // m (1 for SourceFunc); design T from the start
  virtual bool providesErrorContributions() const { return false; }  // tolerance variant (i)
  /// Start of a call (serial): compatibility check — core attributes differ from the stored ones → clear() and
  /// report it in the statistics; MIs it has data for but the set lacks are harmless (data depends on ℓ only).
  virtual void beginRefinement(const DimAdaptRefContext& context) = 0;
  /// Values for a batch (serial call; parallel inside with ParallelExceptionCapture, largest first;
  /// may chunk large TGs, R8). Also called once at the start for the reconstructed active MIs it lacks.
  virtual void computeBatch(const DimAdaptRefContext& context, const DimAdaptRefBatch& batch) = 0;
  /// MIs the engine moved from active to old (optional; e.g. a GG safeguard or D9 variants).
  virtual void markedOld(const DimAdaptRefContext&, std::span<const MIIdx>) {}
  /// End of the call, also when it ends by an exception: calls f.finishOperatorCall() once.
  virtual void endRefinement(const DimAdaptRefContext& context) = 0;
  virtual size_t memoryBytes() const = 0;                    // per-MI data kept across calls
  virtual void clear() = 0;                                  // drops it
};
```

- No per-point virtuals: one virtual call per batch / hook; per-point loops are templates inside the built-ins
  (scalar / vector, design T), plain `SourceFunc` branch-free.
- Per-MI data across calls: keyed by MI content (engine indices change per call), helper
  `misc::dim_adapt_ref::MIRecordMap<T>` (same additive hash as the engine). `QuadratureGain` stores Q_ℓ (m doubles); it
  needs Q of the whole backward box: on a grid not built by refinement it computes Q for every MI of the closure once
  (the first call's `computeBatch` over the reconstructed set), later only for candidates.
- Built-ins (R3) evaluate any MI through `context.getDomainTensorGrid(idx)` + own weights per (dim, level) + today's
  per-TG kernel (§2: operator speed); Δ_ℓ Q by the Gray-code walk over the backward box; estimates with compensated sums.
- Composite `DimAdaptRefRatio(gain, cost)`: forwards the hooks, calls both on the same batch with its own buffers,
  ranking = gain / cost, error contributions = gain's.
- Engine flow per call: reconstruct (closure of the stored MIs for a `SparseGrid`, coefficients known: stored or 0;
  active = maximal) → `beginRefinement` → `computeBatch(missing actives)` → rounds (select, `markedOld`, insert
  admissible neighbours, `computeBatch`) → `endRefinement` → return (MIs, coefficients, statistics) → grid replacement.

## 5. Engine-state placement

Reconstructed per call ("maximal MIs = active"): at the end of the runs 0.76 / 5.2 / 11.3 ms (DSG, index only) and
2.0 / 21 / 48 ms (SG: closure 0.95 / 5.9 / 13.9 ms + index 0.76 / 5.3 / 11.4 ms) at d = 10 / 50 / 100, 1 t. Against a
call's own work at that size (bookkeeping 6 / 38 / 81 ms + 5.0e6 / 2.4e6 / 2.3e6 requested points ≈ 0.28 / 0.27 / 0.44 s
of kernel time for a cheap f, 1 t): 1 / 7 / 9 % for one big call (SG; parts only: 0.6 / 4 / 5 %), worse for many small calls (O(nMI) per call: 100 calls of
1 % each at d = 100 ≈ 100 × ~25 ms on average ≈ 2.5 s). Options: (a) **reconstruct** (recommended; R2 makes it cheaper
with a sparse MI key — mean nnz 2.5–3.3 of d = 10 … 100 — and a hash-based closure); (b) keep the engine's index with
the grid in its cross-call operator data cache (an entry that `refine` updates instead of clearing; memory ≈ 9 MB dense /
≈ 1 MB sparse at d = 100 / 22k MIs) — revisit in R8 if iterative many-call use matters. No interface change either way.

## 6. R1 (WP-104) exact scope

- **Change**: `SparseGridBase::assignTensorGrids` (protected, as §4.1), constructor and it share one helper (slots +
  meta); `nodeHandler_` built into a local and swapped in (strong guarantee); cross-call cache `clear()`. Nothing public.
  Files: `grids/sparse_grid_base.{hpp,cpp}` (judged), docs of `SparseGridBase` (view validity).
- **Tests** (new `tests/grids/sparse_grid_assign_tensor_grids.cpp` through a test subclass that exposes the protected
  method): assign == fresh grid of the same set (levels, coefficients, `maxLvl`, `nNodes`, node spans, `getMaxTGGPCnt`,
  `getMaxTGSumOverGPCntsPerDim`, `getTGProcessingOrder`, `operator==`, `quadrature` / `interpolate` bitwise) for
  growth (new levels, MIs turning c = 0 / ≠ 0), SG (`deltaNodes` false) and DSG (true), d = 1, offsets 0 / 1 / 2, non-unit
  domain, cheb1 + equi + CC, custom `NodeStorage`; node spans taken before stay valid; cross-call cache empty afterwards
  (`nOperatorDataBuilds` grows on the next DSG call); an exception in the node generation leaves the grid unchanged.
  Pinning first: the existing grid / generation tests (`tests/grids/`, `tests/sparse_grid_generation*`).
- **Benchmarks**: refcheck; `ab e2e` on `mivec/` + `quad/sg/` + `quad/dsg/` (construction path; neutral expected,
  ±3 % on `quad/dsg/` may be placement, WP-100); no micro case needed (the primitive is benchmarked in R2's feature suite).
- Size: small (≈ 60 lines + tests). Could be folded into R2, but a separate judged-code A/B keeps R2 free of judged code.

## 7. Proposed PLAN.md updates (WP-104 … 111) — for the master

- WP-104 (R1): scope = §6 (instead of "what WP-103 decides"); first grid type `SparseGrid`.
- WP-105 (R2): `SparseGrid::refine` member (1b), `tools::dim_adapt_ref::refine` engine, context + batch + indicator
  interface of §4.2 / §4.3, reconstruction per call (§5), sparse MI keys + additive hash (prototype `proto/engine_proto.hpp`:
  Gray-code backward-box walk, O(1) neighbour hashes), `MIRecordMap`; benchmarks: reconstruction / replacement per call
  vs. §2, bookkeeping per MI vs. §2 (also in a 16-thread process: §2 slowdown); tests also: strong exception guarantee
  of `refine`, TG order of the refined grid, indicator reset on changed core attributes.
- WP-106 (R3): built-ins evaluate through the context (no grid, no `QuadratureContext` change: own weights per (dim,
  level) + `weighted_sum` kernel); compensated sum of Σ Δ_ℓ Q (plain double: up to 2e-9 off at d = 100); first call on a
  non-refined grid computes Q of the whole closure.
- WP-107 (R4): `SparseGrid.refine` bound directly (member of a wrapped class); indicators keep f / children alive
  (`%pythonappend`); document that `getLevels()` proxies show the refined content and C++ views are invalidated.
- WP-109 (R6): `DeltasSparseGrid::refine` = same engine with `storesZeroCoeffs = true` (no closure; reconstruction
  11.3 ms vs. 48 ms at d = 100) + nested check; note the DSG index rebuild after every call (≤ 105 ms at d = 100 / 22k MIs;
  `misc::DSGQuadIndex` is serial — a candidate for parallel construction).
- WP-111 (R8): add "engine state kept in the cross-call cache" (§5 b) if many-call use matters; serial bookkeeping at
  16 threads (§2).

## 8. Owner's decisions at the checkpoint (2026-12-05)

| Question | Options presented | Owner |
|---|---|---|
| Architecture | in-place, per-call replacement (1b) · new grid per call (2) · in-place growth per round (1a) | **1b** — member `grid.refine(indicator, criteria)` |
| First grid type | `SparseGrid` · `DeltasSparseGrid` | **`SparseGrid`** (DSG in R6 / WP-109) |
| Engine state | reconstructed per call ("maximal MIs = active") · kept in the grid's cross-call cache | **reconstructed per call** (keeping it: R8 option) |
| Naming | `DimAdaptRefIndicator` · `DimAdaptRefTarget` | **`DimAdaptRefIndicator`** |

Not asked (follow-ups, §3 / §7): a public "add tensor grids" member on the same primitive; parallel `DSGQuadIndex`
construction.
