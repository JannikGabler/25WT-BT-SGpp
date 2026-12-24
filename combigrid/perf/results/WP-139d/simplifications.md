# WP-139d — Simplification candidates (list for the owner)

State: HEAD 4aebad9b6, 35,401 lines in `combigrid/src` (17,034 without comments / blank lines). Read: all of `src`, the bindings, and tests /
benchmarks / examples where a candidate touches them. No library change yet. Lines = estimated net saving in `src` incl. documentation
(tests extra). **API** = public C++ interface, **Py** = Python, **P** = protected file. Risk = performance risk. Effort S < M < L.

Results stay bitwise equal for every item (checked for 5, 6, 7 by prototype: 195 / 195 reference records at 1 and 16 threads; 9: 127 grids identical).

## Recommended now (≈ −3,000 lines)

### Dead code
| # | What, where | Why | Lines | API / Py / P | Risk | Effort | Rec. |
|---|---|---|---|---|---|---|---|
| 1 | **Files without a user**: `multiindices/multiindex.cpp`, `tools/iterators.hpp`, `miscellaneous/concurrency/concurrent_task_queue.hpp` (all three completely commented out), `vector_map.hpp`, `kway_unique_merge_sorted_collections.hpp`, `tools/math/ceil.hpp`, `bounding_boxes/` (4 files; one test loop uses `DiscRectBB`) | nothing includes them | 1,300 | – | none | S | do |
| 2 | (h) `tools/math/power.hpp` | only an unused include in `template_complete_dsg_quadrature.hpp` | 80 | **P** (patch, 1 line) | none | S | do |
| 3 | **Internal functions without a library caller**: `ScalarValues` / `VectorValues` `evaluateNormalizedInPlace`, `evaluateInto`, `valueAt`; `DSGLinInterpContext::idShift`; `nearlyEqual` for `float` and vectors; `compBasisValues`; the two `processTensorGrid` overloads without scratch (interpolation) | tests / benchmarks only, or nobody | 150 | – | none | S | do |
| 4 | **Public functions without a library caller** (choose per line): | | | | | | |
| 4a | (e) `SGCoreAttributes::resize`, `getUniqueNodeFamilies` | `resize` can break `MIVecSGGenInstr` | 35 | API, Py | none | S | do |
| 4b | (j, D4) `TensorGrid::getNeighborsForLinInterpolation` (2) | operators have own versions; test + 2 exploration benchmarks get a local copy | 70 | API | none | S | do |
| 4c | `TensorGrid::gridPointsMutable` + `TensorGridMutableIterator` / `…Range` | only tests and one micro case; the const iterator covers reading | 175 | API | none | S | do |
| 4d | `SourceFunc::evaluateNormalized{InPlace,OutOfPlace}`, `VectorSourceFunc::evaluateNormalizedInPlace`, then `denormalizeDataVector` (2) and the in-place `normalizeDataVector` | the operators evaluate at the domain nodes of the grid, nothing maps points any more | 100 | API, Py (the 2 of `SourceFunc`) | none | S | do |
| 4e | `MI::toLinearIndex` | no caller at all, not even a test. **Wrong** for extents that differ (checked after the first version of this list: 12 of 15 indices of a 3 x 5 grid) | 0 | API, Py | none | S | fix + test instead of delete |

### Merged concepts
| # | What, where | Why | Lines | API / Py / P | Risk | Effort | Rec. |
|---|---|---|---|---|---|---|---|
| 5 | (g) **Handles without reference count** (`SharedObject`): an object without data members (`sizeof(T) == sizeof(void*)`) is kept once per class, never destroyed, not counted. No list of built-ins: a generic rule, custom classes included. The `static const` copies in the 6 rule / method getters and in `SGCoreAttributes` become plain `return X();` | removes the costs of 139b2 + 139c: 16 t on one shared d100 instruction **6.13 → 3.05 ms (2.02x)** SG, 1.94x DSG; d100 L0 1.13x, L1 1.03–1.04x (`proto/micro-t16.md`) | 10 | behavior: two handles of the same class *without data* and without own `==` become equal (today: unequal, although interchangeable) | gain | S | do |
| 6 | (d, f, AA) **One SG quadrature kernel** for operator and gain indicator: `processTensorGrid(f, tg, weightTable, scratch)`. Goes away: `QuadratureContext`, `QuadratureScratch` (wraps one member), both `tensorGridQuadrature`, `getWeights`, `prepareTensorGrid`, `WeightedSumScratch::weightsOfDim`. The weights reach `setUpIterDims` through a callable, so (unlike WP-141's v2) nothing is overwritten in place | two copies of one kernel; contexts that only pass data on | 200 | – | measured neutral: quad 0.99–1.01x, tiny interp 1.00–1.03x | M | do |
| 7 | (a) **`CTCoeffStrategy` as a value** like families and rules: `SharedObject<CTCoeffStrategyBase>`, const methods, pure virtual `==`. Goes away: `clone`, `memoryBytes`, `getNewCTCoeffStrategyInstance`, `defaultStrategy`, the hand-written copy operations of `CTCoeffMIClosure`, `%shared_ptr` + typemap in Python. `typeid` checks → `==` (your TODO); a subclass of the regular strategy still never gets the closed form. Solves the open Opticom point (strategies with parameters need an own `==`) | one ownership concept instead of three (`shared_ptr`, `unique_ptr`, clone) | 120 + 70 in `.i` | API (`setCTCoeffStrategy(MyStrategy())`), Py: same call, `getCTCoeffStrategy` returns the handle | see note 1 | M | do |
| 8 | **One parallel loop** for "region, scratch per thread, dynamic loop, rethrow": today `forEachInBatch` + 5 copies (SG / DSG quadrature scalar + vector, both SG interpolations) | the OpenMP / exception rules of CLAUDE.md §6 in one place | 90 | – (`forEachInBatch` changes its name for custom indicators, C++) | placement ±3 % | M | do |
| 9 | **Complete-SG generator rewritten** (your TODO "Complete re-write"): successor of a multi-index directly instead of "bar positions"; `tools/concurrency.{hpp,cpp}` has no user then | 78 lines (without documentation) instead of 457 + 97, 12 internal helpers → 3; same sequence. 16 t 1.0–1.3x, 1 t mostly 1.05–1.5x; slower: d1 (+1–4 µs), d5 L10 at 1 t 0.81x (+10 µs) (`proto/complete_generation.txt`) | 400 | – (15 test calls to internals are replaced by comparisons of the result) | low | M | do |
| 10 | **Gray-code walk over the backward box** once instead of twice (`RegularCTCoeffStrategy`, `quad_gain_tools`) | identical 20-line algorithm; WP-110 needs it a third time | 45 | – | low | S | do |
| 11 | (i) **`NodeFamilyBase`: 12 → 5 generating functions**: the virtuals `genInnerNodes(out)`, `genDeltaNodes(n, m, out)` + one `DataVector` version each + `genNodes(n, includeBoundary)`. The two `…WithBoundary` ones move into `node_cache.cpp`, their only user | names differ only in where the boundary is decided; custom families see 3 virtuals and little else | 130 | API, Py (`gen…WithBoundary`, `genDeltaNodes(…, bool)`) | none | S | do |
| 12 | (b) **Methods + their weight table** as one class for both grid types: `GlobalInterpContext` without its grid reference, member of `DSGGlobalInterpIndex` | same two members and constructor code twice | 30 | – | none | S | do |
| 13 | Small ones: `SGNodeHandler::build` without the `vector<bool>` detour · generic barycentric weights into `BarycentricFormula` (own file pair, 5 directories deep, for one function) · `TensorGrid`: spans instead of pointers + counts (your TODO) · `beginRefinement` of the new-points indicator (repeats `computeBatch`) · `SourceFunc` / `VectorSourceFunc`: one constructor by value instead of two · internal headers included by `quadrature.hpp` / `linear_interpolation.hpp` | leftovers | 110 | `TensorGrid::getGPCntPerDim` by value | none | S | do |

Note 1 (item 7): without scratch members every insertion allocates two short lists: pure insertion (`closure_insert`) 0.93–1.00x, whole refinement steps 0.96–1.00x (d50 the
worst), engine 0.98–0.99x, with glibc's threshold fixed; d10 / d100 with default settings 0.99 / 1.00x for the steps (`proto/micro-t1*.md`). The support has ≤ 62 entries, so it fits on
the stack → one allocation less than in the prototype; to be measured. The 2.06x of `closure_insert` and 1.44x of `engine` at d100 in `micro-t1.md` are **not** gains: 61k vs. 13k page faults, allocator state (gone with the fixed threshold).

## Recommended as a follow-up WP (containers; ≈ −600 lines)
| # | What | Why | Lines | API / Py / P | Risk | Effort | Rec. |
|---|---|---|---|---|---|---|---|
| 14 | **`MI` / `MIView` / `MIRef`**: one set of comparisons (today 18 friends + 10 helpers in `MI`, 6 templates + 3 helpers for the views), concepts instead of `enable_if`, no pre-C++20 branches, `static_assert` lists into the tests | same semantics written twice | 200 | API: comparisons with `std::vector` | low | M | later |
| 15 | **`FlatNestedVec`**: the library uses shape constructor, `appendSubVec`, `reserve…`, `[]`, `flat`, sizes; not: nested-vector conversion, `push_back` / `emplace_back` / `append_range` / `pop_back`, reverse iterators, depth 1 | 1,010 lines for ≈ 10 used functions; if it is meant to be a general container, keep it → your choice | 250 + tests | – | placement | M | later |
| 16 | **One radix sort of level rows** (your TODO in `tensor_grid_order.cpp`) for the tensor-grid order, `CTCoeffTrie` and `ClosureTrie` (= WP-135; `tries/` goes away) | three sorts of the same rows | 150 | – | judged code (`index_build`, generation) | L | later, as WP-135 |

## Recommended against (reason, so they are not proposed again)
- (b) **One class for `DSGQuadIndex` and `DSGGlobalInterpIndex`**: they share the trie only. Quadrature keeps finished weights, interpolation keeps what it needs to compute them per point;
  one class would have unused members in each use. Item 12 takes the common part. The trie as an own cache entry for both operators would save one build when both are called, but adds a visible cache entry.
- (c) **`SharedCache` → plain node cache**: *for* it: one user, ≈ 150 lines less (policy concept, 4 helper types, template headers). *Against*: the difficult part (concurrent generation, failures, waiting)
  stays the same size; it is tested on its own; a weight cache (keys `NodeSet`) or WP-137 would need it again. → keep; look again if WP-110 / 137 bring no second user.
- `shared_ptr` handles replaced by copy-on-write attributes: item 5 reaches the goal with 10 lines.
- De-templating `MI<T>` / `MIVec<T>` (Z): needed as soon as `LvlType` ≠ `GPCntType` (the documented way to higher levels); touches everything.
- DSG `interpolateLinear`: `omp parallel if(…)` instead of the serial / parallel flag: 15 lines, but a one-thread region costs ≈ 1.2 µs per call (WP-136) on calls of a few µs.
- `SGNodeHandler` without removing duplicate keys: a counted handle per (dimension, level) (WP-139b2: 0.26x).
- Incremental sort of the tensor grids (347 lines): gives the 1.6–1.9x of WP-127. Engine's point counts: O(nnz) per multi-index, WP-122.
- One options struct for both quadratures: different defaults on purpose (WP-82). Accessor pairs with / without `TGSelection`, `refine` override twice, `initialBatchSize`: your decisions (WP-120, 109, 122).
- `CachedSourceFunc` / `CachedVectorSourceFunc` as one: the inline hit path matters (+17 ns, WP-27); WP-78 / 130 change this code anyway.
- `MIRecordMap` functions used only by tests: interface for custom indicators; decide after WP-110. Setters of the `NodeCache` thresholds: the only way to configure the global cache.
- `TensorGrid::getGridPoints`, `getGridPointAndMI`: no library caller, but the only way to get all points in Python.

## Found on the way (behavior, no simplification; needs your decision)
- F1 **DSG `interpolate` / `interpolateLinear` do not check the size of the point** (only `assert`), the SG versions throw `std::invalid_argument`. In an optimized build a short point is read out of bounds. → same exception? (recommended)
- F2 **`setDomain`, `setNodeFamilies`, `setGrowthFunctions` with a list of the wrong length** silently use the first entries and keep the rest. `DimOverrides` throws in this case. → throw? (recommended; also makes the three setters simpler). `setGrowthFunctionForDim` uses `.at`, the other `…ForDim` do not (O).

Separate analysis of a family hash: [family-hash.md](family-hash.md).
