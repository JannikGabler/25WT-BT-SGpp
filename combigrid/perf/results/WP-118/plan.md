# WP-118 — Downwards-closure type + simplification of the refinement internals (plan)

Status: final (2026-12-09), after the owner checkpoint — decisions in §7; WP-119 / WP-120 scopes in §6.
Evidence: prototypes `proto/` (dense hash set `dense_closure.hpp`, engine `proto_engine.hpp`, bench + checks
`bench.cpp`, `run_all.sh`), raw outputs `raw/`. All timings 1 thread (CPU 4), one case per process, median of 11,
snapshot `WP-118-before` (= 381e0c597, judged configuration). "default" = glibc defaults (what a user gets), "tuned" =
`GLIBC_TUNABLES=…trim_threshold=1 GiB:…mmap_threshold=32 MiB` (freed memory stays in the process: separates the
algorithm from first-touch page faults of large vectors).

## 1. Inventory: closure / lookup / coefficient structures

| # | Structure (file) | Stores | Cost | Guarantees | Consumers |
|---|---|---|---|---|---|
| 1 | `tools::genMIVecDownwardsClosure` (`tools/downwards_closedness.hpp`) | — (generator → closure `MIVec`, colex order) | output-sensitive, no index | canonical order, no duplicates | `MIVec::downwardsClosure` → `MIVecSGGenInstr` (generation, `operator==`) |
| 2 | `misc::MIVecLookup` (`miscellaneous/multiindex_vector_lookup*`) | `std::unordered_map<const T*, size_t>` over an `MIVec`, FNV over all d entries | O(d) hash per lookup, node-based map | lazily cached per `MIVec` (`MIVec::lookup()`) | `computeCTCoeffs`, `computeCTCoeffsNaive`, `computeCTCoeffSingle`, `isMIVecDownwardsClosed` |
| 3 | `tools::computeCTCoeffs` (`tools/combitech_coefficients/`) | — | d sweeps × nMI lookups in #2 (parallel above a threshold) | needs a closed set | `MIVecSGGenInstr` (judged generation) |
| 4 | `tools::isMIVecDownwardsClosed` | — | **2^d** lookups per MI (unit box; d backward lookups suffice) | — | public `MIVec::isDownwardsClosed` only (no library caller) |
| 5 | Complete SG closed forms (`genFull/ReducedMIVecForCompleteSG`, binomial coefficients) | — | O(output) | — | `CompleteSGGenInstr` (judged) |
| 6 | DSG whole closure = the grid's own `LvlMIVec` (incl. c = 0) | levels + coefficients | — | closed (by construction) | DSG operators, R6 |
| 7 | `misc::ClosureTrie` | prefix trie, dense leaf rank by d array lookups | build O(nMI·d) | needs closed set | `DSGLinInterpIndex` (judged) |
| 8 | `misc::CTCoeffTrie` | trie of c ≠ 0 MIs + maxSuffixLvlSum | build O(nMI·d) | — | `DSGQuadIndex`, `DSGGlobalInterpIndex` (factorized weight sums; judged) |
| 9 | `misc::dim_adapt_ref::SparseMIEntry` + `mi_hash` (additive Zobrist hash) | — | O(nnz) hash, O(1) neighbour hash | — | #10–#12 |
| 10 | `misc::dim_adapt_ref::MIKeyIndex` | sparse keys + offsets + hashes + open-addressing table | 25–31 ns per lookup | insert-only | #11, #12 |
| 11 | `misc::dim_adapt_ref::MISet` | #10 **+ a dense copy of every MI** + int coefficients + per-dim max | insert + Gray-code backward box 230–1 180 ns per MI | closed if inserts are | engine, context (`getMISet()`), micro indicator |
| 12 | `misc::dim_adapt_ref::MIRecordMap<T>` | own #10 + records | O(nnz) per lookup | content-keyed (robust across calls / grids) | R3 indicators (planned; none yet) |
| 13 | `tools::dim_adapt_ref::reconstructState` | — | closure of the grid's MIs + "maximal" per call | — | engine (every call) |
| 14 | `DimAdaptRefEngine` candidate buffers + `TensorGridPointCounter` (lvl-0 product) + headroom `SGNodesHandler` | candidate keys / offsets / hashes / points, per-dim count tables, one extra node level | headroom lines regenerated every call | — | engine |

Overlaps: #2/#10 (two hash indices over MIs, two hash functions); #11 stores every MI twice (sparse + dense);
#13 rebuilds #11 each call; #3 and #11 compute the same coefficients two ways; #12 duplicates #10 per indicator.
Not overlapping (different access pattern, keep): #1 (generator closure, output-sensitive), #5, #7, #8 (tries for
factorized operator sums), #6 (grid storage).

## 2. Measurements

### 2.1 Engine: sparse keys (production) vs. dense hash set (prototype), whole call from the root (synthetic run of WP-103 / WP-105)

Prototype = same algorithm, checked bit-for-bit (`raw/check.txt`, 70 / 70 OK): final set + coefficients == production
engine == `computeCTCoeffs`, from root / complete L3 / MIVec grids, d = 1 … 50, budgets, maxLevel, θ = 1 / maxBulk = 1;
`closureOf` == `reconstructState` (set, coefficients, maximal flags) at d = 2 … 100.

| d (MIs) | production tuned (default) | dense proto tuned (default) | prod / proto tuned | proto + forward lookups | forward-lookup share |
|---|---|---|---|---|---|
| 2 (150, maxLevel 16) | 4.57 (6.30) ms | 4.48 (4.48) | 1.02 | 4.49 | 0 % |
| 3 (800) | 5.20 (7.02) | 5.00 (6.74) | 1.04 | 5.06 | 1 % |
| 5 (3 000) | 4.34 (4.80) | 3.43 (3.64) | 1.26 | 3.69 | 7 % |
| 10 (4 892) | 6.45 (7.56) | 5.14 (6.02) | 1.26 | 5.70 | 10 % |
| 20 (10 000) | 13.41 (16.84) | 10.98 (13.81) | 1.22 | 12.47 | 12 % |
| 50 (17 794) | 23.19 (35.89) | 19.64 (19.69) | 1.18 | 22.37 | 12 % |
| 100 (22 033) | 46.13 (46.11) | 39.77 (60.5 median, 43.2 min: bimodal) | 1.16 | 47.04 | 15 % |

- The prototype's indicator scans d dense levels (3.5 vs. 0.9 ms at d = 100); bookkeeping alone is 1.25x faster at
  d = 100. With dense keys the "forward lookups dominate at d = 100" reading of WP-105 does not hold: they are
  10–15 % at d ≥ 10, and **redundant**: an active multi-index never has a forward neighbour in the set (candidates are
  inserted only when all backward neighbours are old; reconstruction activates maximal MIs) — asserted in the debug
  check runs, never violated.
- **Allocator first-touch dominates the noise**: default vs. tuned production d = 50: 35.9 vs. 23.2 ms; the dense
  prototype at d = 100 is bimodal (60.5 / 43.2 ms; 61k vs. 5.8k page faults) because its 8.8 MB level vector grows by
  reallocation across glibc's dynamic mmap threshold (production has the same vector plus the sparse keys; its
  pattern happens to stay below). A kept state, or `reserve` from the grid size, removes the re-growth.

### 2.2 Per refine call on the final grid (d = 10 / 50 / 100; ms, tuned (default))

| | d = 10 | d = 50 | d = 100 |
|---|---|---|---|
| reconstruction, production (sparse) | 0.96 (1.54) | 4.23 (12.97) | 6.40 (26.28) |
| reconstruction, dense prototype | 1.04 (1.48) | 6.69 (15.53) | 13.73 (33.32) |
| call adding nothing, production | 1.59 (2.53) | 7.08 (15.95) | 11.68 (32.46) |
| call adding nothing, prototype, reconstructing | 1.70 (2.33) | 11.34 (20.25) | 24.16 (43.36) |
| call adding nothing, prototype, **kept state** | 0.62 (0.62) | 4.56 (4.59) | 9.74 (10.04) |

- Kept-state remainder = initial batch over the actives + the result `LvlMIVec` + point counts (recomputed in the
  prototype; keepable).
- Low d: d = 2 (150 MIs, levels to 16) costs 2.18 ms per call in production, 82 % `cos`: the engine's **headroom
  node lines** (one level above the set, 2^17 CC nodes) are not retained by the storage and are regenerated on every
  call; kept 0.016 ms. Point counts can come from `Lvl2GPCntFunc` + the boundary rule without nodes.
- Dense reconstruction is 1.1–2.1x slower than sparse at d ≥ 50 (O(d) scans, 400-byte copies: `LvlType` is 4 bytes);
  irrelevant if the state is kept (reconstruction then runs once per grid, at its first refine).

### 2.3 Set operations (insert with incremental coefficients; neighbour lookups)

| d | insert + coefficients, prod / proto (µs per MI) | lookups (fwd all d + bwd nnz), prod / proto (ns) |
|---|---|---|
| 2 | 0.14 / 0.12 | 23.8 / 22.9 |
| 5 | 0.39 / 0.36 | 32.5 / 32.8 |
| 10 | 0.31 / 0.30 | 31.4 / 31.5 |
| 50 | 0.23 / 0.39 | 25.3 / 22.9 |
| 100 | 0.28 / 0.60 | 28.1 / 25.3 |

The dense backward-box walk compares 4·d bytes per hit; it loses at d ≥ 50 in isolation but the whole engine still
wins (no candidate keys, no sparse/dense double bookkeeping, O(1) candidate point counts).

### 2.4 Eager index on judged generation (default allocator; construction of the grid = 100 %)

| grid (nTG) | construction | dense index / closure | sparse (`MISet` path) |
|---|---|---|---|
| DSG d20 L6 equi b1 (230 230) | 20.6 ms | +15.6 (+76 %; 68 ns/MI) | +110 |
| DSG d15 L7 (170 544) | 12.6–20.0 | +9.3 (+47–74 %) | +55.8 |
| DSG d3 L16 (969) | 0.068 | +0.030 (+44 %) | +0.145 |
| MIVec DSG d10 S12 n1000 (7 955) | 17.9 | +0.67 (+4 %) | +4.4 |
| MIVec DSG d20 S10 n300 (1 839) | 11.6 | +0.26 (+2 %) | +1.3 |
| SG d20 L5 cc b1 (53 130; closure needed) | 4.8 | +14.5 (+300 %) | +13.4 |
| SG d10 L7 (19 448) | 1.16 | +4.6 (+390 %) | +6.6 |
| MIVec SG d10 S12 n1000 (2 724 c ≠ 0 of a 14 384-MI closure) | 16.8 | +3.9 (+23 %) | +4.3 |

→ eager is not acceptable for `SparseGrid` (it stores only c ≠ 0: the closure must be built) and costly for complete
DSGs; **lazy** (first `refine`) costs judged generation nothing.

### 2.5 Later judged-code candidate: `computeCTCoeffs`

Same d-sweep algorithm on the dense hash set (O(1) neighbour hash) instead of `MIVecLookup` (`raw/ctcoeffs_t1.txt`,
1 t, closure of `anisotropicMIs`): d5 S16 n1000 1.67 → 0.96 ms, d10 S12 n1000 12.1 → 5.6, d15 S10 n300 5.3 → 2.1,
d20 S10 n300 9.1 → 2.3, d20 S7 n300 1.72 → 0.37 (1.7–4.7x, coefficients identical). Production is parallel above a
threshold: a separate WP must measure at 16 t (`micro/mivec/ct_coeffs`, e2e `mivec/`).

## 3. Target design (owner's vision, checkpoint 2026-12-09)

1. **`misc::MIDownwardsClosure`** — a downwards-closed set of level multi-indices, independent of coefficients:
   contiguous dense levels, additive hash (`mi_hash`), open-addressing index; `find`, `findNeighbour` /
   forward / backward neighbour (O(1) hash), insertion (one **virtual** insertion primitive; the other variants,
   e.g. `insertNeighbour`, are non-virtual wrappers around it), per-dimension maximum, and the **maximal
   multi-indices as a meta-value** maintained incrementally (a new MI is maximal, its backward neighbours stop being
   maximal: nnz lookups the coefficient update visits anyway). Construction from any MI set (one-pass closure).
2. **Coefficient subclass** (name open, e.g. `misc::CTCoeffMIClosure`) — derives from (1), overrides the virtual
   insertion (calls the base, then informs its strategy) and owns all combination-coefficient management:
   coefficient of an MI, all MIs with coefficients, the non-zero ones, and (WP-120) the tensor grids in the
   canonical largest-first order. **Strategy** (`std::unique_ptr<CTCoeffStrategy>`): regular CT (incremental
   backward-box update on insertion, batch computation by d sweeps on the index — measured 1.7–4.7x faster than
   `computeCTCoeffs` at 1 t; initialisation from known coefficients), Opticom later (marks itself dirty on insertion,
   recomputes **lazily** on access; needs a data provider, §5). Coefficients are read through the subclass, so a lazy
   strategy computes them once per access burst (at the latest once per refine call), never per insertion.
3. **Grids store (2)** as their storage (WP-120, V1): canonical largest-first order over the whole closure with the
   non-zero tensor grids as a contiguous prefix and the zero-coefficient MIs after it; a `SparseGrid` exposes the
   prefix, a `DeltasSparseGrid` everything; tensor-grid storage / access unified in `SparseGridBase`. Sorting permutes
   levels, hashes, coefficients and the maximal flags together; the index is built lazily and remapped through the
   permutation after a sort (no rehash). `refine` grows the grid's closure in place (appends; sort + node slots once
   at the end); an exception during the call leaves a grid that may only be destroyed (owner: acceptable for every
   non-const grid operation, as documented for `assignTensorGrids`; criteria are still validated before any change).
4. **Refinement engine** on (2): no state of its own beyond a call (active = maximal at the start of each call,
   today's semantics), candidates as (dimension, points), point counts from the count functions, no headroom nodes.

5. **WP-105's set machinery** (`miscellaneous/dimension_adaptive_refinement/`, `tools/…/state_reconstruction`,
   `tensor_grid_point_counter`) after WP-119 / WP-120:

| WP-105 piece | Becomes | When |
|---|---|---|
| `SparseMIEntry` (sparse key component) | removed (dense keys only) | 119 |
| `mi_hash.hpp` (additive hash, `componentHash` / `changedHash`) | kept, moves with the closure (general, not refinement-specific) | 119 |
| `MIKeyIndex` (sparse keys + open addressing) | its open-addressing table becomes the internal table / hash helper of `MIDownwardsClosure` and `MIRecordMap`; the sparse-key part is removed | 119 |
| `MISet` (keys + dense copy + coefficients + max levels) | `MIDownwardsClosure` (levels, index, max levels, maximal MIs) + coefficient subclass with the regular strategy (its Gray-code backward-box update moves into the strategy) | 119 |
| `MIRecordMap<T>` | kept (indicator data, content-keyed across calls / grids), on the shared table with dense keys; lookups by (context, index) or dense MI | 119 |
| `reconstructState` (closure + maximal per call) | closure construction from the grid's MIs (WP-119); removed when the grid stores the closure (WP-120) | 119 → 120 |
| `TensorGridPointCounter` (lvl-0 product) | point counts from the count functions + O(1) per candidate; class removed or reduced to the saturating helpers | 119 |
| `mi_set_test` | closure / coefficient-subclass tests (same oracles) | 119 |
| directory `miscellaneous/dimension_adaptive_refinement/` | only `MIRecordMap` remains (or moves next to the closure) | 119 |

## 4. Simplification list (from the WP-105 review) and where it goes

R2 today: 2 583 lines in 30 files (≈ 1 830 without comments). Net library lines estimated.

| # | Change | Effect (measured §2) | Lines | WP |
|---|---|---|---|---|
| S1 | (1) + (2) replace `SparseMIEntry`, `MIKeyIndex`, `MISet` (dense keys only; keep `mi_hash`) | no sparse/dense double storage, no zero-component probes / `equalsProbe` / `equalsNeighbour` / `buildCandidateKey`; engine 1.02–1.26x faster (d = 2 … 100, tuned allocator) | −640 +≈ 400 (types incl. strategy) | 119 |
| S2 | Coefficients only through the subclass + strategy (`insertWithCoefficient` gone; initialisation from known coefficients) | one place for coefficient management | incl. in S1 | 119 |
| S3 | No forward lookup before a candidate (invariant: an active MI has no forward neighbour; assert) | 10–15 % of the engine at d ≥ 10 | −1 | 119 |
| S4 | Candidates = (dimension, points); a candidate's count O(1) from its parent (n_k(ℓ_k+1) / n_k(ℓ_k), saturating) | candidate key / offset / hash buffers and the lvl-0 product of `TensorGridPointCounter` gone | −90 | 119 |
| S5 | Point counts from `Lvl2GPCntFunc` + boundary rule; nodes only for the set's levels (no headroom) | per-call node regeneration gone (2.2 ms per call at d = 2 / L16) | −20 | 119 |
| S6 | Maximal MIs from the closure's meta-value (`reconstructState` → closure construction from the grid's MIs) | maximal pass gone; per-call closure construction stays until WP-120 | −40 | 119 |
| S7 | `MIRecordMap<T>` on the shared open-addressing table (its keys are not downwards closed: it reuses the internal table / hash helper, not the closure class) | one index implementation | −30 | 119 |
| S8 | Engine tidy-up: criteria by value; `size_t` in the public context; context refers to the closure + nodes (not 5 references); documentation of the private operations (open TODOs) | engine 555 → ≈ 350 lines | −150 | 119 |
| S9 | Merge `refinement.{hpp,cpp}` (one-line wrapper) into the engine; `RefinementResult` → statistics + the grown closure | 2–3 files fewer | −60 | 119 |
| S10 | Grid stores the closure (V1); `storesZeroCoeffs`, per-call reconstruction and `RefinementResult`'s MI copy disappear; in-place refine | per call: reconstruction 1.0 / 4.2 / 6.4 ms (tuned) — 1.5 / 13 / 26 ms (default) at d = 10 / 50 / 100 → 0; + sort / remap as today's assignment | net − (grid code shrinks too) | 120 |

WP-119 total ≈ −600 net lines (≈ 2 580 → ≈ 2 000 incl. docs and the new general types), ≈ 30 → 24 files. Not proposed:
dropping `ActiveQueue`, `criteria_validation`, `batch_loop` (small, used by R3).

## 5. Opticom requirements

- Needs the whole closure with a dense index per MI (rows of the Gram system; stable between two sorts — a recompute runs on one state), `find` of arbitrary dense MIs
  (e.g. component-wise minima / maxima of two MIs), iteration in index order — all in `MIDownwardsClosure` (§3.1).
- Coefficients are `double`, recomputed globally after the set changes (no incremental update; zero coefficients
  rare) → a lazy strategy of the coefficient subclass (recompute on access when dirty), not an incremental update; regular CT coefficients stay available as a start / fallback.
- Its coefficients depend on the function (Gram data of the tensor-grid approximations), not only on the set: the
  strategy needs a data provider (e.g. the indicator's / operator's per-MI results), passed at construction.
- Not in this type: grids store `CTCoeffType = int` coefficients and every operator multiplies by them; Opticom needs
  `double` coefficients in the grid → a separate interface decision when Opticom is planned.

## 6. Migration order and scopes

### WP-119 — closure types + refinement engine on them (no judged code)
- New internal types (1) + (2) with the regular strategy (incremental + batch + initialisation from known
  coefficients); the shared table / hash helper; `MIRecordMap` on it (S7). Strategy interface designed for a lazy
  Opticom strategy (§5) but only the regular one implemented (no user-given strategy: no grid has non-CT coefficients).
- Engine rebuilt on (2): S1–S9. Per call the engine still builds the closure from the grid (as today; WP-120 removes
  it); active = maximal from the meta-value.
- **No behaviour change**: results bitwise as WP-105's tests' oracles (naive reference, `computeCTCoeffs`); exception
  guarantee unchanged until WP-120.
- Internal API changes: `DimAdaptRefContext::getMISet()` → access to the closure (name with the type); `MIRecordMap`
  lookups by (context, index) / dense MI. Public refine API unchanged.
- Tests: closure (lookups, maximal meta-value == brute force, construction == `genMIVecDownwardsClosure` set, virtual
  insertion through a base reference keeps coefficients in sync), regular strategy == `computeCTCoeffs` at every prefix
  (d = 1 … 50) and batch == incremental, a test-only lazy strategy (computes once per access burst); WP-105's refine
  tests unchanged. Benchmarks: `micro/dim_adapt_ref/…` (engine, reconstruct, refine keep names; `mi_set_insert` /
  `neighbours` → new names), allocation-heavy cases in their own process (LESSONS.md), e2e neutrality
  `^(quad/sg|mivec)/`.
- Expected: engine ≈ 1.2x faster bookkeeping; ≈ −600 lines; risk low–medium (new types, prototype passes the oracles).

### WP-120 — grids store the closure (judged code)
- `SparseGridBase` stores (2) (V1 layout, §3.3); `SparseGrid` / `DeltasSparseGrid` differ only in the exposed
  tensor grids and their node slots; refine stays on `SparseGrid` (owner: DSG refine and moving `refine` to the base
  belong to WP-109 / R6).
- Generation through the strategy: complete grids hand over the whole closure with their closed-form coefficients
  (initialisation); `MIVecSGGenInstr` hands over its closure and the regular strategy computes the coefficients (the
  batch d-sweep replaces `computeCTCoeffs` there: 1.7–4.7x at 1 t, measure at 16 t).
- `SparseGrid::refine` in place: no reconstruction; sort + node slots once at the end. An exception from the
  indicator or the node generation leaves a grid that may only be destroyed (**owner**; documented guarantee changes
  from "grid unchanged"; invalid criteria still throw before any change). WP-119 keeps today's guarantee (the engine
  still works on its own copy).
- **Tensor-grid operations** (owner: decide per operation whether it sees the non-zero tensor grids, all MIs, or
  both) — proposal, see the table below.
- **Owner decision at WP-120's start**: `getLevels()` returns `const LvlMIVec&` (Python-bound, ≈ 28 call sites in src /
  tests / examples); with zero-coefficient MIs in the storage a `SparseGrid` cannot return its non-zero tensor grids
  as an `LvlMIVec`. Options: (a) `getLevels()` → `LvlMIVecView` of the exposed tensor grids (+ Python `%extend`
  returning a copy) — recommended; (b) `getLevels()` = whole closure + a new getter for the exposed tensor grids
  (silent semantic change for SG users); (c) keep a separate `LvlMIVec` of the non-zero tensor grids (2x levels).
  Also: `operator==` (closure + coefficients vs. exposed sequence), `getCoefficients` span of the prefix.
- Judged A/B: `micro/gen/…`, full e2e suite (tensor-grid access of every operator), memory. Expected: operators
  neutral (same prefix layout); generation + zero-coefficient MIs stored and sorted (MIVec SG d10 S12 2 724 → 14 384
  MIs, ≈ +0.6 ms on 16.8 ms; complete SG at d ≥ 10 unchanged; owner accepts reasonable generation / memory
  increases); refine per call −1.5 / −13 / −26 ms (default allocator, d = 10 / 50 / 100).
- Risk: medium–high (judged storage, public getters, Python bindings).

#### Which tensor grids each operation sees (WP-120 proposal)

Principle: a grid's **tensor grids** are the ones it combines — `SparseGrid`: c ≠ 0 (the prefix), `DeltasSparseGrid`:
all (its delta formulation uses every MI, as today). The **whole closure** is reachable through one accessor
(`getMIClosure()`-like, const reference to the coefficient subclass) for consumers that need c = 0 MIs. No operation
gets two variants unless a consumer needs both. Constraint: the protected `perf_reference` / `perf_e2e` read `nTG()`
and iterate `unitTensorGrids()` / `domainTensorGrids()`; the reference check compares nTG, Σ points and the
(MI, coefficient) hash exactly → these must keep today's meaning for `SparseGrid`.

| Operation | Today (SG / DSG) | Proposal | Kind |
|---|---|---|---|
| `nTG()`, `getDomainTensorGrid(i)` / `getUnitTensorGrid(i)`, `domainTensorGrids()` / `unitTensorGrids()`, iterators, `toTensorGridCTData` | c ≠ 0 / all | unchanged: the grid's tensor grids (SG prefix, DSG all) | (i) SG, (ii) DSG |
| `getDomainTensorGrid(mi)` / `getUnitTensorGrid(mi)` (by MI) | linear search O(nTG) | hash lookup in the closure (lazy index), `end()` for a c = 0 MI of an SG | (i) SG, (ii) DSG |
| `getLevels()`, `getCoefficients()` | c ≠ 0 / all | the grid's tensor grids (return type: owner decision above) | (i) / (ii) |
| whole closure with all coefficients | — (SG: not stored) | new const accessor to the coefficient subclass (internal first; public / Python with R4 or Opticom) | (ii) |
| `operator==` | sequence of (MI, coefficient) | whole closure + coefficients (canonical sequence, O(n·d)); for regular CT equivalent to today | (ii) |
| `getMaxTGGPCnt`, `getMaxTGSumOverGPCntsPerDim` (operator scratch sizes) | over the stored TGs | over the grid's tensor grids; for regular CT identical to the closure's (every MI lies below a maximal one, maximal MIs have c = 1) | (i) |
| `maxLvl`, `nNodes`, node spans, node slots | levels of the stored TGs | unchanged: the closure's per-dimension maximum equals that of its c ≠ 0 MIs (regular CT) → same node lines and slots | — |
| SG operators `quadrature`, `interpolate`, `interpolateLinear`, textbook variants | c ≠ 0 | c ≠ 0 (the prefix: same layout, same results bitwise) | (i) |
| DSG operators + indices (`DSGQuadIndex`, `DSGGlobalInterpIndex`, `DSGLinInterpIndex`; `CTCoeffTrie` skips c = 0 itself, `ClosureTrie` needs all) | all | all | (ii) |
| Cross-call operator data (weight tables per (dim, level), DSG indices) | per grid | unchanged; cleared on every assignment as today | — |
| Refinement engine / `DimAdaptRefContext` (tensor grids of c = 0 MIs, candidates) | own copy of the closure | the grid's closure in place; c = 0 MIs use the grid's node slots | (ii) |
| Python bindings | c ≠ 0 / all | unchanged; the closure accessor with R4 if needed | (i) / (ii) |

Open check for WP-120: with a non-regular strategy (Opticom) a maximal MI can get c = 0, so "SG node slots / meta
values from the c ≠ 0 MIs = from the closure" would no longer hold — compute them from the exposed tensor grids
(cheap) and keep node slots for the whole closure (the refinement needs them).

### WP-121 — code-base cleanup around `MIDownwardsClosure` (after WP-120; number provisional, master assigns)
- **Why** (owner 2026-12-09): once the grids store the closure (WP-120), much code that manages levels, coefficients,
  closures and lookups on its own becomes redundant or simpler. Same kind as WP-122, but centred on the closure type
  and the whole module instead of the refinement. Order: WP-119 → WP-120 → **WP-121** → WP-122 → WP-106 → WP-107.
- **Kind**: review + cleanup on the state after WP-120; internal items implemented in the session, public-API items
  as owner decisions with options; results unchanged (reference check OK, structure bitwise).
- **Scope** — everything that can now use or delegate to the closure / coefficient subclass:
  - grids: `SparseGridBase` / `SparseGrid` / `DeltasSparseGrid` storage and sorting code (WP-117's sort, permutation,
    sortedness check now on the closure), `assignTensorGrids` / `setTensorGrids` signature (pair of `LvlMIVec` +
    coefficients → closure), `operator==`, `computeMetaValues`, lookup by MI, `TensorGridCTDataIterator` / views;
  - generation: `SGGenInstr::genFull/genReducedMIVecWithCoeffs`, `MIVecSGGenInstr` (closure + coefficients + zero
    filtering, `operator==` via closures), `CompleteSGGenInstr` closed forms as the regular strategy's initialisation,
    `deltas_sparse_grid_generation`, node generation from the closure's per-dimension maxima;
  - MI utilities: `MIVec::lookup` / `MIVecLookup` (+ hash / equality functors), `computeCTCoeffs` / `Naive` /
    `Single`, `isMIVecDownwardsClosed` (2^d → d lookups or the closure), `genMIVecDownwardsClosure`, `paretoMaxima`
    for closed sets (= the closure's maximal MIs), `downwards_closedness`;
  - operators and their data: SG / DSG operators' tensor-grid access, textbook operators, DSG indices (`ClosureTrie`,
    `CTCoeffTrie`: keep the tries for their access pattern, but check construction / `findLeaf` against the closure),
    cross-call operator data keyed per grid;
  - Python bindings (`combigrid.i`): exposed MI utilities that become redundant or should forward to the closure;
  - tests, micro benchmarks (`micro/mivec/…`, `micro/gen/…`), examples, module reference / Doxygen.
- **Output**: prioritized list (lines, risk, judged impact) and its implementation; public-API items (e.g. `MIVec`
  members, generation-instruction getters, `getLevels`) as owner decisions.
- **Evidence**: tests unchanged and passing; `perf.py refcheck` OK (structure bitwise); judged A/B: `micro/gen/…`,
  `micro/mivec/…` and the full e2e suite if grid / operator code changes; `SG_PYTHON=1` + Python examples if the
  umbrella header changes.
- **Expected**: less duplicated level / coefficient / lookup code across grids, generation and MI utilities; judged
  performance neutral or better (e.g. generation without `MIVecLookup`). Risk: medium (judged code, public API).

### WP-122 — final cleanup of the refinement code (after WP-121; number provisional, master assigns)
- **Why** (owner 2026-12-09): WP-119 and WP-120 change the refinement in two steps, each with transition code; a last
  review on the complete, final state removes what the end state no longer needs before R3 (WP-106) builds on the
  context / `MIRecordMap` and before R4 (WP-107) freezes the Python API. Suggested order: WP-119 → WP-120 → WP-121 →
  **WP-122** → WP-106 → WP-107.
- **Kind**: review + cleanup (like WP-118 §4, but on the final code); behaviour unchanged; owner checkpoint for any
  public-API item.
- **Scope** — every file of the refinement and of the types it uses, as they are after WP-120:
  - public API (`dimension_adaptive_refinement/`): `DimAdaptRefContext` (accessors still needed with the grid's
    closure; index type; internal accessors), `DimAdaptRefIndicator` (hooks, `adoptCoreAttributes`), `DimAdaptRefBatch`,
    `DimAdaptRefCriteria`, `DimAdaptRefStatistics` (fields made obsolete, e.g. `reconstructionSeconds` once nothing is
    reconstructed; `initialBatchSize`), `DimAdaptRefStopReason`, `SparseGrid::refine` and its documentation;
  - engine and helpers (`tools/dimension_adaptive_refinement/`): leftovers of WP-119's per-call closure construction,
    `RefinementResult`, `criteria_validation`, `ActiveQueue`, `batch_loop`, constants; methods > 30 lines, open TODOs;
  - closure types (`MIDownwardsClosure`, coefficient subclass, strategy, table / hash helper, `MIRecordMap`): members
    without a consumer in the final code (keep the types no more general than their users need), the virtual insertion
    path, naming and directory / namespace layout (`misc::dim_adapt_ref` vs. the closure's own directory);
  - grid side: `SparseGridBase` / `SparseGrid` refinement-related members and docs after the storage change;
  - tests (`tests/dimension_adaptive_refinement/`, closure tests): duplicated helpers, the naive reference, cases that
    only covered transition code; micro benchmarks `micro/dim_adapt_ref/…`: cases whose meaning disappeared;
  - documentation: module reference, Doxygen, the CLAUDE.md text drafted for R4 (§6 "Not implemented" → implemented;
    gotchas: refine invalidates views, exception leaves an unusable grid), documentation-backlog items of WP-105 / 118.
- **Output**: prioritized list (lines, risk) and its implementation in the same session where it is internal; public
  API items (context, statistics, criteria) as owner decisions with options.
- **Evidence / tests**: WP-105's and WP-119 / 120's tests unchanged and passing (results bitwise); `micro/dim_adapt_ref/…`
  and `micro/gen/…` neutral; e2e `^(quad/sg|mivec)/` neutral if grid code is touched; `SG_PYTHON=1` build if an
  umbrella-header type changes.
- **Expected**: smaller, consistent refinement code (line count to be measured); no performance change. Risk: low.

### Later
- `isMIVecDownwardsClosed`: d backward lookups instead of 2^d (public `MIVec::isDownwardsClosed` only; small WP).
- `MIVecLookup` (`std::unordered_map`) is then used only behind `MIVec::lookup()` / `computeCTCoeffsNaive` /
  `computeCTCoeffSingle`; retire or keep as public utility (owner).
- WP-109 (R6): DSG refine on the unified storage; moves `refine` to `SparseGridBase`.
- Opticom: a lazy strategy (§5) + `double` coefficients in the grid (operators multiply by `int` today) — own design WP.
- Not migrated: `ClosureTrie` / `CTCoeffTrie` (operator tries), `genMIVecDownwardsClosure` (output-sensitive generator),
  complete-SG closed forms (become the initialisation of the regular strategy).

## 7. Owner decisions (checkpoint 2026-12-09)

- **D1 Type split**: a coefficient-independent `MIDownwardsClosure` (fast neighbour lookups, insertion) + an
  extension that manages all CT coefficients (centralised: grids and refinement no longer manage coefficients) with
  exchangeable coefficient implementations (regular, Opticom later); lazy computation for non-incremental strategies.
- **D2 Extension**: subclass + strategy; desync protection by a **virtual insertion** primitive overridden by the
  subclass (session recommended a non-virtual interface with a post-insert hook; owner chose virtual insert).
- **D3 Storage**: V1 — the closure is the grids' storage in canonical largest-first order, non-zero tensor grids as a
  prefix; both grid types store all MIs; tensor-grid storage unified in `SparseGridBase` (storage only; refine stays
  on `SparseGrid`, DSG refine + moving refine up in WP-109).
- **D4 Exceptions** in an in-place refine: the grid may be left unusable (only destroyable), as for every non-const
  grid operation (owner, after the checkpoint; replaces "keep what was added" — no catch / finalize / rethrow).
- **D8 Tensor-grid operations** (owner request): every operation is reviewed for non-zero vs. all tensor grids;
  proposal in §6 (WP-120 table) — the grid's tensor grids = the ones it combines, plus one accessor to the whole
  closure; no doubled variants without a consumer. To be confirmed at WP-120's start.
- **D5 Active flags**: maximal MIs as a meta-value of the closure; active = maximal at the start of every call
  (today's semantics; no refinement state in the grid).
- **D6 Split**: WP-119 (types + engine, no judged code) → WP-120 (grid storage, judged A/B) → WP-121 (code-base
  cleanup around the closure type) → WP-122 (final cleanup review of the complete refinement code on the final state);
  both owner requests after the checkpoint.
- **D7 Budget**: reasonably higher grid generation times and memory are acceptable (generation is cheap today).
- Not decided (WP-119 / 120 sessions): names (`MIDownwardsClosure` proposed by the owner; the subclass's name),
  `getLevels()` return type (WP-120, options above).
- Superseded by the vision: the draft's kept refinement state in the grid (S6 of the draft) and Option A/B of the
  draft interface (one hash set vs. closure class).
