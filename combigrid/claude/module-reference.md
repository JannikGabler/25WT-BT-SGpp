# combigrid module reference

On-demand reference for [CLAUDE.md](../../CLAUDE.md): directory layout, key classes, design
rationale, vocabulary, base dependencies, known limitations. The code wins over this file —
verify signatures before relying on them.

## Directory layout

Under [combigrid/src/sgpp/combigrid/](../src/sgpp/combigrid/) (`.lint`/`.os`/`.gcda` files without
a matching source are stale build artifacts):

```
constants.hpp          parallelism thresholds per subsystem (mi_vec, sg_gen_instr, ct_coefficients,
                       dim_adapt_ref batch gate); source_func_cache (shards, arena chunk, default limits,
                       spill batch, records per LMDB transaction, ADAPTIVE_* factors / windows)
type_defs.hpp          LvlType, GPCntType, CTCoeffType, MI/MIVec aliases, HyperCubeArea,
                       VectorNorm (WP-108: std::function<double(std::span<const double>)>)
dimension_adaptive_refinement/  public refinement API (WP-105): DimAdaptRefIndicator (base class of
                       the indicators), DimAdaptRefContext (the indicator's read-only view of a
                       call), DimAdaptRefBatch, DimAdaptRefCriteria, DimAdaptRefStatistics,
                       DimAdaptRefStopReason; the entry point is SparseGridBase::refine (pure virtual; SG and DSG override it). Built-in
                       indicators (WP-106): DimAdaptRefQuadGainIndicator, DimAdaptRefNewPointsIndicator,
                       DimAdaptRefTGPointCountIndicator, DimAdaptRefCompositeProductIndicator;
                       DimAdaptRefInterpGainIndicator (WP-110).
                       Vector-valued functions (WP-108): ranking / tolerance norms are VectorNorms
                       (type_defs.hpp, built-ins in functions/norms/).
                       Context and batch are C++-only extension types (for own indicators): not in
                       the umbrella header since WP-107 (owner), reached through
                       dim_adapt_ref_indicator.hpp; everything else is Python-bound (WP-107)
functions/
  growth_functions/                     GrowthFunctionBase, handle GrowthFunction, built-in DoublingGrowth,
                                        LinearGrowth(first, step) (level → #inner nodes; WP-139c)
  norms/                                default_norms: the built-in VectorNorms maxNorm, sumNorm,
                                        euclideanNorm, weightedMaxNorm(w), relativeMaxNorm(s)
                                        (WP-129: max |e_k| / |s_k|) (WP-108; owner: general
                                        concept, not refinement-specific; of absolute values,
                                        owner; a single non-negative value is returned bitwise
                                        unchanged)
  source_functions/                     SourceFunc, VectorSourceFunc (m outputs; virtual
                                        end-of-operator hook); caching/ (always compiled):
                                        SourceFuncCache, SourceFuncCacheConfig, CachePolicy,
                                        AdaptiveCacheMode, CacheStatistics, CachedSourceFunc,
                                        CachedVectorSourceFunc
ct_coeff_strategies/   CTCoeffStrategyBase / handle CTCoeffStrategy: how a CTCoeffMIClosure computes the
                       combination coefficients; built-in RegularCTCoeffStrategy (WP-139d: own directory,
                       before in multiindices/; details: ct_coeff_mi_closure below)
node_families/         NodeFamilyBase (abstract 1D node family) / handle NodeFamily, EquidistantNodes,
                       FirstTypeChebyshevNodes, SecondTypeChebyshevNodes (alias ClenshawCurtisNodes,
                       own header), NodeSet
node_cache/          NodeLineKey (+ NodeLineKeyHash), NodeLine (shared handle), NodeCache (lazy
                       shared 1D node lines), getGlobalNodeCache() (WP-91; grids take their
                       lines from it since WP-92); internals in miscellaneous/node_cache/
                       (NodeLineData = the nodes, NodeLineCachePolicy = cost and retention), on top of
                       misc::SharedCache
global_caches/         clearGlobalCaches(): clears the process-wide data caches (the global node
                       cache; the barycentric weight cache of WP-07 was removed in WP-139b1), not
                       caches owned by objects
grids/
  tensor_grid            stand-alone anisotropic tensor grid (per-dim node lists)
  tensor_grid_view       TensorGridView: a tensor grid of a sparse grid (levels + the grid's node
                         slots; 32 B)
  sparse_grid_base       common base, struct of arrays: the downwards closure with coefficients
                         (CTCoeffMIClosure, c ≠ 0 first; WP-120), default TGSelection,
                         misc::SGNodeHandler (node lines + unit / domain slots, WP-92 / 99), cached maxima,
                         cross-call operator data cache (public clear / entries / bytes); proxy
                         iterator (not SWIG-wrapped)
  cross_call_operator_data_info  CrossCallOperatorDataInfo {operatorName, description, key, bytes}:
                         read-only description of one cache entry (WP-73)
  sparse_grid            CT sparse grid
  sparse_grid_core_attributes  SGCoreAttributes: domain, node families, growth functions, boundary
                         level offset, CT-coefficient strategy (WP-124) (base class of SGGenInstr; copy stored in SparseGridBase, WP-89)
  deltas_sparse_grid     delta representation for the DSG quadrature, global and linear interpolation
                         (every grid point in exactly one delta tensor grid; public, Python-bound
                         since WP-50)
miscellaneous/         (namespace misc)
  dimension_adaptive_refinement/  (misc::dim_adapt_ref) MIRecordMap<T> (per-MI records by content
                         for indicators: dense keys on MIHashIndex, lookups by (context, index) /
                         dense MI; a record = recordWidth values of T, WP-108); data of the
                         built-in indicators (WP-106): NewNodeCounts (per (dim, level) the nodes no lower level has, bitwise),
                         QuadGainScratch (per-thread row loop + backward-box walk; m compensated
                         sums, value buffer for m outputs); of the interpolation gain (WP-110):
                         IncrementWeightTable (per (dim, level) and node the increment weights at P
                         points), InterpGainScratch (its row loop, P weights per node)
  sparse_grid_nodes/     SGNodeHandler (the nodes of a sparse grid: its NodeLines, per (dim, level)
                         a unit and a domain slot = std::span<const double> into a line + the line
                         index (unitLineIdx / domainLineIdx), firstSlotOfDim, maxLvl, NodeCache&
                         (as a pointer); WP-92, WP-99)
  tensor_grid/           TensorGridCTData {mi, coefficient, tensorGrid} (owning copy) and
                         TensorGridCTDataView (what the domain / unit accessors and ranges of a grid yield)
  iterators/             tensor_grid_ct_data_iterator: random-access proxy iterator of the grids
  ct_coefficient_trie/   CTCoeffTrie: prefix tree over the level MIs of the tensor grids with c ≠ 0
                         (built from the grid's NonZeroCoeff prefix; DSG quadrature and global
                         interpolation). Built (WP-109) from the lexicographic order (LSD radix
                         sort, digits = mixed-radix numbers of consecutive dimensions with <= 4096
                         buckets, keys from the rows) and the first difference of neighbours: node
                         counts per depth, one allocation, then the nodes row by row. Replaces the
                         per-parent counting sorts of tries/groupByDepth (ClosureTrie still uses
                         them): 3-6x faster (refined d10 / 50 / 100, complete d20 L6)
  cross_call_operator_data_cache/  CrossCallOperatorDataCache (+ Entry, Descriptor): thread-safe
                         store of query-independent operator data of a grid, one object per
                         (type, key string), build-once per key outside the cache lock, objects
                         handed out as shared_ptr (clear drops only the cache's references);
                         SparseGridBase::getCrossCallOperatorDataCache (internal), so the grid's
                         header names no operator type (WP-73)
  closure_trie/          ClosureTrie: trie over a downwards-closed MI set, MI -> dense rank by one
                         lookup per dimension (DSG linear interpolation; reusable for other DSG
                         operators)
  tries/                 trie_depth_grouping: misc::groupByDepth, the construction shared by both
                         tries (WP-121): depth by depth a stable counting sort of the MIs by the
                         level of the depth's dimension, a callback per node; O(n·d)
  data_contexts/         read-only data of one operator call: NodeWeightTable (WP-139b1, from WP-92's
                         QuadWeightTable): weights per distinct regular NodeSet of a grid (either
                         type), weight function passed in, computed once (per-row mutex; a failed
                         row is recomputed) on first use or eagerly by all threads (computeAllRows,
                         largest row first), shared by all threads; users: SG quadrature,
                         the gain indicator, SG and DSG interpolation (GlobalInterpContext: methods per
                         dimension + table of a grid of either type; for DSG a member of
                         DSGGlobalInterpIndex since WP-139d), DSG
                         quadrature (comp1DWeights);
                         GenericDSGOperatorContext; DSGLinInterpIndex (per grid) and
                         DSGLinInterpContext (per call) of the DSG linear interpolation;
                         DSGGlobalInterpIndex (per grid) of the DSG global interpolation)
  data_scratches/        per-thread scratch: WeightedSumScratch (SG weighted sum: quadrature, gain
                         indicator; IteratedDim = one iterated dimension of its row loop, points to its
                         nodes and 1D weights;
                         few lists on purpose: base's aligned operator new gets slow from the 9th
                         (<= 24 bytes) / 5th (larger) held chunk of a size class on; wrapped by GlobalInterpScratch (basis values; nodes straight from the lines, WP-94)),
                         DeltaWeightedSumScratch (DSG weighted sum: quadrature and global
                         interpolation; its projected sub-trie of ProjectedTrieNode), linear
                         interpolation, DSG linear interpolation (per thread, and
                         DSGLinInterpSlotScratch: per call, shared by the threads, disjoint
                         writes per pass)
  operators/value_types/ ScalarValues / VectorValues: value types the operator kernels are
                         templates over (scalar vs. m outputs)
  flat_nested_vector/    FlatNestedVec(View): ragged nested vectors in one contiguous array;
                         FlatNestedVec<T, D>(n1, ..., nD) builds a rectangular one (exactly D
                         integers, like the nested std::vector size constructors)
  cpp_concepts/          general concepts: OneOf, StrictSubclassOf (slicing protection of the
                         source functions), StdFloatingPoint (float / double / long double),
                         StaticCastableTo, ContiguousRangeCastableTo
  numerics/              DoubleDouble: unevaluated sum hi + lo of two doubles (FMA product,
                         TwoSum), header-inline; the projected coefficients of the DSG sub-tries
                         (ProjectedSubTrieBuilder)
  iterators/             TensorGridConstIterator (grid points + MIs without materializing the grid)
  caching/               boost_point_value_table/: BoostPointValueTable (sharded table of the
                         source-function cache) and its parts in namespace
                         misc::boost_point_value_table: Shard (spin lock, counters, RecordArena,
                         boost::unordered_flat_set of record ids), Probe, RecordHash (XXH3 stored
                         in the record), RecordEqual; lmdb_point_value_store/: LMDBPointValueStore
                         (disk store of the storage policies, LMDB file) and its parts in
                         misc::lmdb_point_value_store (FileInterface = its pimpl, FileHeader,
                         ReadSlot); record_layout.hpp: misc::source_func_caching::RecordLayout.
                         Library-free headers (WP-40): SourceFuncCache, the table and the store
                         forward-declare the next layer (table, store; Shard; FileInterface);
                         only shard, file_interface, read_slot (and tools/caching/lmdb_tools,
                         dependencies_defines) include Boost.Unordered / xxhash.h / lmdb.h or
                         test configuration macros, and only .cpp files include those;
                         adaptive/: AdaptiveCacheController (state machine of
                         CachePolicy::Adaptive) and its parts in misc::adaptive_caching: CostTimer
                         (rdtscp / steady_clock, calibrated), CostSample(Kind), CostSampleWindow
                         (lock-free 64-slot windows, CostSampleSlot = sequence lock),
                         CostEstimate, HitRateTracker, AdaptiveCounters, AdaptiveRuleInput,
                         adaptive_rules (nextAdaptiveMode: pure, tested with injected costs)
  exceptions/            CacheFileException (namespace sgpp::combigrid; file_exception owning
                         its message)
  concurrency/           SpinLock, CopyableOnceFlag
multiindices/          MI<T>, MIVec<T> (flat array ~ matrix; WP-126: a plain container of MI
                       lists — no set operations, no cached values, no moveMI (vec[d] = vec[s]);
                       only the read-only check isDownwardsClosed() on MIVec / MIVecView (MIVec
                       forwards to its view; implemented in tools/multiindex_vector/
                       downwards_closedness.cpp, explicitly instantiated for unsigned int, so the
                       list headers stay free of hashing / OpenMP)), views, references,
                       iterators, lexicographic less. WP-126 (owner): every other set question
                       (closure, maxima, Pareto maxima, lookups, set equality) is answered by
                       MIDownwardsClosure (composition: it stores an LvlMIVec; inheriting MIVec's
                       write interface would break its invariants)
  mi_downwards_closure   MIDownwardsClosure (WP-119; Python-bound since WP-107): growing
                         downwards-closed MI set, dense levels, getMI(idx) / operator[](idx) → LvlMIView,
                         getMIs() → LvlMIVecView (WP-126; was levels() → const LvlMIVec&), find /
                         findNeighbour / forward- / backwardNeighbour (O(1) hash;
                         misc::findNeighbourRow in miscellaneous/hashing/mi_neighbour_lookup.hpp,
                         shared with the closedness check of lists), maxLvl per dim, level
                         sums getLvlSum(idx) / getLvlSums() (WP-126, LvlType; were computed by the
                         grid's meta pass), maximal flags as a meta-value (= Pareto maxima; of a
                         closure of any list = that list's Pareto maxima), sameSet(other) (order-free
                         equality; MIVecSGGenInstr::operator==), one virtual insertion primitive insert(mi,
                         hash) + non-virtual wrappers (parameters std::span<const LvlType>;
                         module rule (owner, WP-107): MI parameters of set / engine code are
                         std::span<const LvlType> (accept MI, MIView, vectors), returned views are
                         LvlMIView (comparisons, nDim); no module-wide MIView → span change),
                         construction (WP-124): (nDim) empty; (LvlMIVec mis, assumeDownwardsClosed =
                         false) takes the buffer, drops duplicates (WP-121), appends the missing backward neighbours in one
                         pass (index built), or with true takes a closed set over (asserted; index
                         lazy); either way one O(n d) pass over the final set for the maxima and level
                         sums (parallel from MIN_TG_FOR_CONCURRENCY = 1000 MIs (WP-128; was 10 000), exact max reduction). Possible extension: inserting
                         several MIs at once (their closure, by increasing |ℓ|₁ through the primitive)
  ct_coeff_mi_closure    CTCoeffMIClosure (WP-119; Python-bound since WP-107, as is
                         RegularCTCoeffStrategy): subclass owning the CT coefficients (WP-125: its
                         own vector; computed by a CTCoeffStrategy = SharedObject<CTCoeffStrategyBase>
                         (ct_coeff_strategies/; WP-139d, before: unique_ptr + clone()), an immutable
                         object shared by closures and copies: compute(closure, coeffs&) const,
                         inserted(closure, idx, coeffs) const → bool (false = lazy: recomputed at the
                         next read, under a CopyableOnceFlag, thread-safe), pure virtual ==):
                         getCoefficients(), getCoefficient(idx),
                         operator[](idx) → pair (MI, coefficient), getMI(idx) (MI only, never computes)
                         (renamed from coefficients / coefficient / mi in WP-121),
                         nNonZeroPrefix() (length of the c ≠ 0 prefix after sortLargestFirst, valid
                         until the next insertion / permutation); ctors = the base's + strategy (default
                         regular; a set: all coefficients computed), plus (closedMIs, known coefficients,
                         strategy) taken over as they are; WP-121: the same two from an
                         MIDownwardsClosure (its index taken over, no rehash; the LvlMIVec ctors
                         delegate to them); regular_ct_coeff_strategy:
                         RegularCTCoeffStrategy = incremental update over the backward box, batch d
                         sweeps; lazy strategies (Opticom) fit the interface. Helpers: miscellaneous/hashing/ (misc::mi_hash additive
                         hash, misc::MIHashIndex open addressing, shared with MIRecordMap)
operators/
  global_interpolation/  interpolate() for SparseGrid (global_interpolation.cpp) and
                         DeltasSparseGrid (deltas_sparse_grid_global_interpolation.cpp); methods/
                         (InterpolationMethodBase / handle InterpolationMethod, BarycentricFormula
                         (generic weights, the one basisValues kernel), closed-form subclasses
                         First/SecondTypeChebyshevBarycentricFormula)
  linear_interpolation/  interpolateLinear() for SparseGrid (linear_interpolation.cpp) and
                         DeltasSparseGrid (deltas_sparse_grid_linear_interpolation.cpp)
  quadrature/            quadrature() for SparseGrid (quadrature.cpp) and DeltasSparseGrid
                         (deltas_sparse_grid_quadrature.cpp); quadrature_rules/ (Clenshaw-Curtis,
                         Fejér's second rule, Fejér's first rule (cheb1), Simpson, trapezoidal,
                         getters; the last three with / without boundary nodes)
  output_magnitudes/     estimateOutputMagnitudes(f, domain[, nPoints]) (WP-129): largest |f_k| per output at
                         fixed points; the only operator without a grid (no SG / DSG variants, no options)
  textbook/              textbookQuadrature(), textbookInterpolate(), textbookInterpolateLinear()
                         for SparseGrid: naive per-tensor-grid reference implementations, one
                         .cpp per operator with all helpers in an anonymous namespace (WP-79)
sparse_grid_generation_instructions/   SGGenInstr, CompleteSGGenInstr, MIVecSGGenInstr
tools/                 (namespace tools; sub-namespaces per operator, e.g. tools::quadrature,
                       and per topic directory, e.g. tools::numerics)
  sparse_grid_generation/               delta node counts / index maps, node keys
  sparse_grid_generation_instructions/  MI generation of the complete sparse grid
  operators/             per-tensor-grid kernels of the operators: weighted_sum/ (the weighted
                         sum over the grid points shared by quadrature (1D quadrature weights) and
                         global interpolation (1D basis values): weighted_sum_tools, namespace
                         tools::weighted_sum (SG row loop sumOverRows);
                         deltas_sparse_grid_weighted_sum_tools, namespace tools::dsg_weighted_sum
                         (DSG global weights: processDeltaTensorGrid, forEachGPWithGlobalWeight,
                         compSubTrie); ProjectedSubTrieBuilder), quadrature/ (quadrature_tools,
                         namespace tools::quadrature: 1D quadrature weights + SG kernel;
                         deltas_sparse_grid_quadrature_tools, namespace tools::dsg_quadrature:
                         comp1DWeights, estimateDeltaTensorGrids; quadrature_rules/
                         clenshaw_curtis_weights: Waldvogel FFT / naive CC weights shared by the
                         CC rule and Fejér's second rule; chebyshev_integrals: ∫T_k and
                         1/(4j²−1) for the CC and Fejér-1 weights), global_interpolation/
                         (global_interpolation_tools, namespace tools::global_interpolation;
                         deltas_sparse_grid_global_interpolation_tools, namespace
                         tools::dsg_global_interpolation; the generic barycentric weights are
                         BarycentricFormula::genWeights(nodes, out) since WP-139d),
                         linear_interpolation/ (linear_interpolation_tools, namespace
                         tools::lin_interpolation; dsg_linear_interpolation_tools, namespace
                         tools::dsg_lin_interpolation)
  dimension_adaptive_refinement/  (tools::dim_adapt_ref) the engine DimAdaptRefEngine, ActiveQueue,
                         criteria validation, and quad_gain_tools of DimAdaptRefQuadGainIndicator
                         (its Q per tensor grid = tools::quadrature::processTensorGrid, the kernel of
                         the SG quadrature, since WP-139d): backwardBoxDifference = compensated
                         sum over the backward box, m values per MI, one walk; of
                         DimAdaptRefInterpGainIndicator (WP-110): increment_weights (basis values and
                         increment weights of a level at the points), interp_gain_tools (built-in points,
                         maxIncrement(s) = the row loop over one tensor grid)
  multiindex/, multiindex_view/   MI helpers; multiindex/backward_box (tools::mi::forEachInBackwardBox,
  WP-139d: the one Gray-code walk over the backward box of a closure's MI, visit(index, sign), at most 62 non-zero
  components; used by RegularCTCoeffStrategy::inserted and backwardBoxDifference); multiindex_vector/downwards_closedness (the check
  behind MIVecView::isDownwardsClosed: temporary MIHashIndex + misc::findNeighbourRow, d lookups
  per MI, parallel from constants::mi_vec::DWC_MIN_MI_FOR_CONCURRENCY = 256; WP-128: was 10 000). WP-126 deleted the colex
  closure generator genMIVecDownwardsClosure, paretoMaxima (incl. the pairwise algorithm for
  non-closed lists), the component-wise max helpers, the dead multiindex_bounding_box_generation /
  multiindex_domination and misc::MIVecNeighbourIndex
  fourier/ (namespace tools::fourier: the only user of the FFT backends (Eigen / Armadillo):
  forwardRealDFT (CC weights), convolveCyclicallyConjugated (Bluestein of Fejér-1), exactly
  reduced reducedAngle / unitRoot, requireFFTBackend (throws base::dependency_exception without
  a backend; every transform calls it))
  math/ (binomial), numerics/ (namespace tools::numerics: compensated summation,
  CompensatedSum + compensatedSum(s) / compensatedDotProduct(s); saturatingMultiply / saturatingAdd), comparison/ (nearly_equal), data_vector/ (normalization
  [0,1]^d ↔ domain; normalizeDataVector throws std::invalid_argument on a point of the wrong size = the size check of all
  interpolation operators; mapToDomain = std::fma, the one unit → domain mapping of all operators),
  collections/ (vectorBytes), node_families/ (equidistant node index maps,
  namespace tools::equidistant_nodes), os/, benchmarking/
  parallel/ (namespace tools::parallel: ParallelExceptionCapture, carries the first exception of
  a parallel region out of it; WP-85; forEachWithScratch(n, makeScratch, body[, beforeLoop]):
  the one parallel loop of the operators and indicators, see "Exceptions in parallel regions"; WP-139d)
```

Benchmarks live outside `src/` in [combigrid/benchmarks/](../benchmarks/) (`perf/` = the
optimization-phase harness, see [combigrid/perf/README.md](../perf/README.md)).

## Key classes / entry points

- `SparseGrid` ([grids/sparse_grid.hpp](../src/sgpp/combigrid/grids/sparse_grid.hpp)): top-level
  container, constructible from an `SGGenInstr` (only used during the construction). Storage in
  `SparseGridBase` (WP-18): `getCoreAttributes()` (WP-89: copy of the instruction's
  `SGCoreAttributes`, not the instruction; the grid does not depend on the instruction or the
  `LvlMIVec` of an `MIVecSGGenInstr` afterwards; `nDim_` is kept beside it for the inline `nDim()`),
  the whole downwards closure with coefficients (WP-120: `CTCoeffMIClosure`, `getCTCoeffMIClosure()`;
  generation hands it over: `SGGenInstr::genCTCoeffMIClosure()` (WP-124: the one generation
  virtual; with the strategy of the core attributes), complete = closed-form MIs +
  coefficients taken over as closed (no lookups, index lazy; only if the
  strategy `== RegularCTCoeffStrategy()`, any other strategy computes), MIVec =
  the instruction's closure (WP-121) + batch d sweeps of `RegularCTCoeffStrategy` (the old
  `tools::computeCTCoeffs` was removed in WP-121); each sweep parallel above
  `constants::ct_coefficients::MIN_MIS_FOR_CONCURRENCY` (256 since WP-128, was 1000), index built
  serially before: a serial sweep cost +2 ms generation at 16 t on `mivec/sg` d15), `getTensorGridMIs()` (`LvlMIVecView`, was `getLevels()`), `getCoefficients()`;
  selections (WP-120, owner): `nTG`, the ranges, `getTensorGridMIs`, `getCoefficients` and the
  by-MI lookups take an optional `TGSelection {NonZeroCoeff, All}`; without it they cover the grid
  type's default (`getDefaultTGSelection()`: SG `NonZeroCoeff`, DSG `All`; overloads, not default
  arguments); index access takes any i < `nTG(All)` (c ≠ 0 is a prefix); meta values cover the
  default selection, node slots the whole closure; `getDomainNodes(dim, lvl)` / `getUnitNodes(dim, lvl)` (spans; per (dim,
  level) the nodes on the domain / on [0,1], levels 0 … `maxLvl(dim)` (0 for an empty MI set),
  `nNodes(dim, lvl)`; SG: regular nodes, DSG: delta nodes), `getNodeCache()` (WP-92). The nodes
  are slots (`misc::SGNodeHandler`, `getSGNodeHandler()`, internal; WP-125: renamed from
  `SGNodesHandler`, one node kind fixed at construction, `update(coreAttributes, maxLvls)` = no-op
  if the levels are unchanged, else rebuilt aside and moved in) into shared `NodeLine`s of a
  `NodeCache` (constructor argument, default `getGlobalNodeCache()`; a custom one must outlive
  the grid): the update (keys / boundary choices from `tools::sparse_grid_node_generation::
  unitLineKey` / `includesBoundary`) collects per (dim,
  level) the unit key — regular `(f, func(l), 0, [0,1])`, boundary view iff `l ≥ offset`; delta
  `(f, func(l), l > 0 ? func(l − 1) : 0, [0,1])`, boundary view iff `l == offset` — and the same key
  on the domain interval, de-duplicates them and queries them in one `getLines` batch; on [0, 1]
  the domain key is the unit key (the same line, no copy). Lines are shared by all dims, grids and
  grid types with the same key (SG + DSG of one family: level 0 only; grids with different offsets:
  all, with different views); every dim has its own 16-byte slots (spans), the grid holds its lines. Every tensor-grid accessor
  names its coordinates, there is no default iteration: `getDomainTensorGrid(i | mi)` /
  `getUnitTensorGrid(i | mi)` (by mi: iterator into the matching range; a hash lookup in the
  closure, whose index is built lazily under a `misc::CopyableOnceFlag` at the first lookup), ranges
  `domainTensorGrids()` / `unitTensorGrids()` (`TensorGridRange` = `std::ranges::subrange` of the
  proxy iterator: range-for, `size`, `[]`); they yield `TensorGridCTDataView`s
  (`toTensorGridCTData()` copies the MI, shares the node lines); kernels take `TensorGridView` (`nGPInDim(dim)`,
  `nodesInDim(dim)`: a span into the grid's lines). Grids are not copyable. Computed with the grid
  (`computeMetaValues`, one parallel pass over the levels): `getMaxTGGPCnt()`,
  `getMaxTGSumOverGPCntsPerDim()`, and nGP / |ℓ|₁ per TG for the sort below.
  **TG order** (WP-117, owner 2026-12-05; replaces WP-77's separate processing index; WP-120: c ≠ 0
  first, then c = 0, each part sorted on its own, its own total): every grid
  stores its TGs in one canonical order, which is also the operators' processing order — first the
  TGs with ≥ total/4096 points (`constants::sparse_grid_storage::SMALL_TG_POINT_SHARE_DIVISOR`) by
  decreasing nGP, then the rest in sum-lex order (|ℓ|₁ ascending, then lexicographic, dim 0 most
  significant); ties sum-lex. Depends only on the MI set and the node counts: complete, MIVec and
  refined grids of the same set are the same sequence (`operator==` compares the closures as
  sequences, O(n·d) + nodes per (dim, level) slot unless the lines are shared); indices are not
  stable across changes. Sorted in `updateClosureDependentData` →
  `computeMetaValues` → `CTCoeffMIClosure::sortLargestFirst(nGP)` (WP-126: renamed from
  `sortTensorGrids`; the level sums come from the closure). WP-127 (incremental re-sort):
  first a check whether the closure is in order already (c ≠ 0 prefix, then per part
  `tools::sparse_grid::headCountIfLargestFirst` on its contiguous rows: heads in front in their
  order, tail sum-lex by the parallel 64-chunk check) → nothing to do (complete grids whose
  generator emits the parts with the heads in front, an unchanged grid). Otherwise one order of the whole set:
  the indices of both parts (stable partition by coefficient, no separate permute), each part
  ordered by `tools::sparse_grid::largestFirstOrder(mis, nGP, sums, sumLexRanges, part)` (in
  place on the index list), then one `permute` (virtual, cycle walk; levels, level sums, built
  hashes / table remap / maximal flags, coefficients in one `tools::permuteRows` walk).
  `largestFirstOrder`: (1) sum-lex order of the part — the closure remembers the index ranges of
  both parts' sum-lex tails from its last sort (`sumLexRanges_`; kept through insertions, which
  append; reset by `permute`; copied with the closure); members of those ranges keep their
  relative order, the others (former heads, inserted MIs; all of them for a fresh closure) are
  checked (parallel chunk check) and else LSD-radix-sorted (digits = levels of dims d−1 … 0, then
  |ℓ|₁; consecutive digits share a counting pass up to `RADIX_MAX_BUCKETS` = 4096 buckets;
  keys per position of the index list), then merged (`std::inplace_merge`, segment by segment);
  (2) heads (≥ part total/4096) moved to the front, tails keep their order, heads stable-sorted
  by decreasing nGP (ties stay sum-lex). Coefficient changes (MIs moving between the parts) and
  floor crossings need no special handling: filtering a sorted run keeps it sorted. Measured
  (WP-127, 1 t micro): `refine_steps10` 1.06 / 1.24–1.31 / 1.30x (d10 / 50 / 100), e2e `update`
  1.6–1.9x on the step-wise `refine/` cases; MI-vector generation 1.06–1.08x (one permute instead of
  partition + order); costs: complete SG grids whose heads are not in front 0.96–0.98x (+5–60 µs:
  two O(n) passes), shuffled DSG assignment 0.91–0.96x (radix through the index list instead of a
  physically partitioned part). Why this order
  (WP-116, 22 e2e-like cases, `results/WP-116/`): largest first balances the dynamic schedules; the
  floor + sum-lex tail keep the many tiny delta TGs of high-d DSGs with their neighbours (shared
  node rows / coefficient paths): colex tail +3.5 %, all sorted by size +1.8 % on DSG b1 d20 L6.
  Grid-type structure (WP-104; WP-125 unified update, owner 2026-12-11): `SparseGridBase` knows
  nothing about node kinds or MI-set structure. Every type has a protected
  `(const SGCoreAttributes&, NodeCache&)` constructor without tensor grids that passes a
  `misc::SGNodeHandler(nodeCache, deltaNodes)` of its kind (SG regular, DSG delta; nestedness: see
  "Nestedness of a `DeltasSparseGrid`") and its default `TGSelection` to the base. Every change of the tensor grids
  (public constructors: `getClosure() = genInstr.genCTCoeffMIClosure()`; `refine` of SG / DSG: the
  engine on the closure in place) ends with the protected virtual `updateClosureDependentData()` (cache
  clear → `nodeHandler_.update(attributes, closure maxima)` → `computeMetaValues()` incl. the sort;
  MIs may be in any order); the constructors call it qualified. Members are grouped (fixed at
  construction / the closure / derived from the closure / operator data); the closure holds the
  coefficients and the c ≠ 0 prefix length (the grid caches neither). Owner 2026-12-05: simple
  code over exception guarantees — an exception from the update (node generation, count
  function, `bad_alloc`) leaves a grid that may only be destroyed or updated again (the node
  handler itself is unchanged then). Types with own closure-dependent state override the update,
  call the parent's first and rebuild their state; pitfall: double construction work if they pass
  the instruction instead of `static_cast<const SGCoreAttributes&>` (CLAUDE.md §6). A grid without
  tensor grids allows only the update, destruction, `nDim`, `nTG`, `getCoreAttributes`,
  `getNodeCache`. A change invalidates tensor-grid views / ranges / iterators and coefficient
  spans; node spans of (dim, level) pairs the new set keeps stay valid (lines never move).
  WP-125 removed `assignTensorGrids`, `setTensorGrids`, `tensorGridsUpdated` (replacing all tensor
  grids = building a new grid, owner).
- `DeltasSparseGrid` ([grids/deltas_sparse_grid.hpp](../src/sgpp/combigrid/grids/deltas_sparse_grid.hpp)):
  constructed from an `SGGenInstr`; `quadrature(const SourceFunc&, const DeltasSparseGrid&)`
  ([deltas_sparse_grid_quadrature.hpp](../src/sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp))
  evaluates every grid point once, with global weights from a `CTCoeffTrie`;
  `interpolateLinear(const SourceFunc&, const DataVector&, const DeltasSparseGrid&)` (+ vector
  overloads; [deltas_sparse_grid_linear_interpolation.hpp](../src/sgpp/combigrid/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation.hpp))
  evaluates every distinct corner of the combination tensor grids once per call (WP-47): a corner
  coordinate is identified by the level at which it first brackets the query coordinate, a corner
  by a slot (one block per closure MI, `DSGLinInterpIndex`, with the fibers of every dimension;
  by default built on the first call and kept in the grid's cross-call operator data cache, see
  below). Per call (WP-49), one global weight per slot,
  `W = Σ_ℓ c_ℓ Π_j v_j(ℓ_j; id_j)`, by sum factorization: d in-place 1D transforms along the fibers
  (each level adds its input to the 2 ids bracketing x_j there, ascending), O(d · slots), with a
  reach flag ("or" instead of sum) that marks exactly the corners of the combination TGs; then the
  reached slots are evaluated and Σ W·f summed per fixed chunk of 16 leaves, chunks added in order
  (thread-count independent). Serial below `DSG_PARALLEL_MIN_CORNER_VISITS` (640): then plain
  loops, no `omp for` (an orphaned worksharing loop would bind to a parallel region of the caller;
  fixed in WP-73). Per-TG / per-MI
  contributions are not formed (refinement indicators would need them, e.g. by the transposed
  transform).
  `interpolate(const SourceFunc&, const DataVector&, const DeltasSparseGrid&)` (+ vector overloads;
  [deltas_sparse_grid_global_interpolation.hpp](../src/sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp))
  evaluates every grid point once per call (WP-45): the CT interpolant regrouped by grid point,
  `Σ_p W_p(x) f(p)` with `W_p = Σ_{ℓ ≥ m(p)} c_ℓ Π_k L_{k,ℓ_k,p_k}(x_k)`, i.e. the DSG quadrature's
  global weights with the 1D quadrature weights replaced by the 1D basis values at x
  (`InterpolationMethodBase::basisValues` from the method's weights, O(n) per row for the built-ins).
  Per grid (`DSGGlobalInterpIndex`, kept by default): `CTCoeffTrie`, the methods per dimension and a
  `misc::NodeWeightTable` of their weights (rows computed on first use, inside the call's region), per (dim, level) the
  regular nodes (spans into the regular unit lines of the grid's `NodeCache`, one batch, WP-92;
  the index holds the `NodeLine` handles, so they survive `NodeCache::clear()`; no copies since
  WP-94, `memoryBytes()` counts handles + spans, not the shared lines), method and
  delta order. Per call, one parallel region: basis values per row
  (largest first), then `dsg_weighted_sum::processDeltaTensorGrid` per delta TG (in the grid's
  order, i.e. largest first, `schedule(dynamic)`; WP-117 dropped the index's own `tgsBySize`, −8 B/TG;
  the DSG quadrature's kernel with the basis values as 1D weights);
  the delta-TG sums are added in grid order (plain sum, not compensated: the only operator whose
  bits depend on the storage order; compensation planned with WP-09) (bitwise independent of the thread count — matters for
  high-Lebesgue rules, e.g. equidistant d2 L5); always parallel (WP-128 dropped the 128-point gate
  and the serial path: expensive functions on tiny grids up to 4.7x faster, cheap ones +3–6 µs).
  Nested nodes only (the DSG constructor throws otherwise). Per-TG sums are
  not formed (refinement indicators would need the `SparseGrid` operator).
  The grid keeps the tensor grids of the whole downwards closure, including those with
  coefficient 0 (unlike `SparseGrid`). The class and all its operators (scalar and
  `DataVector`-returning vector overloads, cached functions) are public and bound in Python
  (WP-50); `getCrossCallOperatorDataCache()` (internal) and the `std::span` overloads are not
  bound.
- **Cross-call operator data cache** (WP-73; `SparseGridBase`, both grid types): query-independent
  data an operator builds for a grid and may keep for later calls. Operators use it only through
  their options (last, defaulted argument; field `useCrossCallOperatorDataCache`; on: reuse if
  present, else build and store; off: neither read nor written, data built per call and dropped):
  `QuadratureOptions` (SG `quadrature`, `NodeWeightTable` of quadrature weights, key `"quadrature
  weights"`; default **off**),
  `DeltasSparseGridQuadratureOptions` (DSG `quadrature`, `DSGQuadIndex` = delta-order 1D weights +
  `CTCoeffTrie`; default **on** since WP-82, before WP-82 the DSG overloads took
  `QuadratureOptions`), `GlobalInterpolationOptions` (DSG `interpolate`, `DSGGlobalInterpIndex`;
  SG `interpolate` since WP-139b1, `NodeWeightTable` of method weights, key `"interpolation
  weights"`; default **on** for both), `LinearInterpolationOptions` (DSG `interpolateLinear`,
  `DSGLinInterpIndex`; default **on**). SG `interpolateLinear` keeps nothing and takes no options.
  All entries depend on the grid only, so scalar and vector overloads share them; the two SG
  tables have the same type and differ by their key (else one operator would get the other's
  weights). User side: `clearCrossCallOperatorDataCache()`, `getCrossCallOperatorDataCacheEntries()`
  (vector of `CrossCallOperatorDataInfo`), `getCrossCallOperatorDataCacheBytes()` (all `const`,
  thread-safe, also in Python). Results are bitwise independent of the option (same computations);
  `operator==` ignores the cache; grids are not copyable (no copy semantics to define); a throwing
  build stores nothing. Concurrency: lookups take one mutex + scan + `shared_ptr` copy (≈ 25 ns at
  1 thread); concurrent first calls of a key build once (per-entry build lock, other keys
  proceed); a clear during a call leaves the call's data alive. Memory per entry: `memoryBytes()`
  of the stored type (capacities; the SG weight table counts all rows, computed or not). Build
  counter for tests: `tools::cross_operator_call::nOperatorDataBuilds()`. Typical sizes (WP-73 inventory):
  SG weight table cc d2 L20 32 MiB (cached call 1.19x faster at 16 t, else ≈ 1.0); DSG quadrature
  data 0.4–2 MiB in the micro cases (cached call 1.04–1.31x faster at 16 t, WP-82), 0.9–18 MiB for
  the e2e DSG quadrature grids, 64 MiB for cc d2 L20 (weights of the full 1D rule of every level,
  like the SG table, plus the trie); DSG interp index ≤ 0.8 MiB (off: d2 L12 2.2x slower); DSG
  lin-interp index 0.2–2 MiB (off: d2 L16 400x, d5 5x, d10 1.26x slower). Adaptive refinement
  (future) builds a new grid per step, so its caches start empty; nothing to invalidate.
- `TensorGrid` ([grids/tensor_grid.hpp](../src/sgpp/combigrid/grids/tensor_grid.hpp)): stand-alone
  tensor grid on node lines (WP-93): per dim a `NodeLine` handle + boundary choice (whole line or
  inner part) + the span of its nodes (`nodesOfDim_`); constructors
  `TensorGrid()` and `TensorGrid(std::vector<NodeLine>, std::vector<bool> includeBoundary)` (throws
  `std::invalid_argument` on a size mismatch / empty handle; no raw-node constructors: custom
  nodes = a user `NodeFamilyBase` class). Node API as the view's: `nGPInDim`, `nodesInDim` (span),
  `getGPCntPerDim` (by value since WP-139d), `getNodesPerDim()` (by value: concatenated copy), `getGridPoint*`,
  plus `getLines()` / `includesBoundaryInDim(dim)`. First-dimension-fastest linear indexing; the
  grid-point iterator (`misc::TensorGridConstIterator`, range `gridPointsImmutable()`; the mutable one was removed in WP-139d)
  reads the per-dim node spans (it caches dim 0's pointer and count). Copies share the lines (no node copy). Not stored in sparse grids:
  `TensorGridView::toTensorGrid()` takes the lines of the view's slots from the grid's
  `misc::SGNodeHandler` (the view holds a cold `const SGNodeHandler*`, 40 B; unit vs. domain
  slots by comparing `slots_` with `unitSlots().data()`; boundary choice = slot size == stored
  nodes), so the copy has the view's node addresses and outlives the grid and its node cache; a view
  without a handler (`nullptr`, synthetic test views) throws `std::logic_error` there.
- `TensorGridCTData`
  ([miscellaneous/tensor_grid/tensor_grid_combination_technique_data.hpp](../src/sgpp/combigrid/miscellaneous/tensor_grid/tensor_grid_combination_technique_data.hpp)):
  `{LvlMI mi, CTCoeffType coefficient, TensorGrid tensorGrid}`.
- `SGCoreAttributes`
  ([grids/sparse_grid_core_attributes.hpp](../src/sgpp/combigrid/grids/sparse_grid_core_attributes.hpp),
  WP-89): domain, per-dim `NodeFamily`, per-dim `GrowthFunction`, boundary level offset with their
  getters / setters, `includesBoundary(dim, lvl)` / `nNodes(dim, lvl)` (regular nodes incl. boundary, `size_t`;
  the one place that knows the offset, WP-139b2), `getVolumeOfDomain`; since WP-139d the list setters (`setDomain`, `setNodeFamilies`,
  `setGrowthFunctions`) need one entry per dimension (`std::invalid_argument`, before: silently the first entries) and the `…ForDim` setters
  check the dimension (`std::out_of_range`); `resize` and `getUniqueNodeFamilies` were removed,
  `operator==` (node families, growths and strategies by the `operator==` of their base classes, domains with `==`);
  the strategy of the CT coefficients (WP-124; since WP-139d a value like the node families:
  `setCTCoeffStrategy(const CTCoeffStrategy&)`, default `RegularCTCoeffStrategy()`, `getCTCoeffStrategy()`; custom ones C++ only;
  the grids' closure and the generated closures share it);
  copyable, virtual destructor. Base class of `SGGenInstr`; the grids
  store a copy (`getCoreAttributes()`); the node-table generation and the operator kernels take it.
- `SGGenInstr`
  ([sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp](../src/sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp)):
  abstract generator = `SGCoreAttributes` + the MI recipe; subclasses implement the pure virtual
  `genCTCoeffMIClosure()` (WP-124 replaced `genFullMIVec` / `genReducedMIVec` (+ `…WithCoeffs`) and
  the pair-based helpers) and the **pure virtual** `operator==(const SGGenInstr&)`
  (an instruction class without it stays abstract; implementations check the exact dynamic type with
  `typeid`, call `SGCoreAttributes::operator==` and compare their own members: `CompleteSGGenInstr` the
  max. level, `MIVecSGGenInstr` its downwards closure as a set (WP-121: sizes + one hash lookup per MI): equal
  ⇔ same grid, independent of order / duplicates / dominated MIs of the inputs). It hides
  `SGCoreAttributes::operator==`; mixed `attributes == instr` compares the attributes. No `clone()` (removed in WP-89: grids no longer copy
  the instruction). A grid rebuilt from stored attributes: assign them to the base-class part of a
  new instruction (`static_cast<SGCoreAttributes&>(instr) = grid.getCoreAttributes()`).
  - `CompleteSGGenInstr(maxLvl, nDim)`: `|ℓ|₁ ≤ maxLvl` (`tools::genCompleteSGMIs`; WP-121: first
    the sums with c ≠ 0 (`maxLvl − (d−1)` … `maxLvl`), then the others, each part sum-lex — the
    grids' storage order up to the heads); closed-form coefficient `(−1)^q · C(d−1, q)` with `q = maxLvl − |ℓ|₁`
    (`tools::genCompleteSGCoeffs`; 0 for `q ≥ d`).
  - `MIVecSGGenInstr`: external MI set (entry point for adaptive schemes). WP-121 (owner): owns
    its downwards closure (`MIDownwardsClosure`, index built in the ctor); `explicit
    MIVecSGGenInstr(LvlMIVec)` (by value, owner) moves the input into the closing
    `MIDownwardsClosure` ctor (duplicates dropped, then the missing backward neighbours appended in
    one hashed pass; order = distinct inputs, then the appended ones; before: `MIVec::downwardsClosure`,
    colex (deleted in WP-126), and a reference to the input that Python kept alive); `explicit MIVecSGGenInstr(MIDownwardsClosure)`
    (C++ only). Generation copies the closure (with its index) into a `CTCoeffMIClosure`, the
    strategy computes the coefficients (regular: batch d sweeps, since WP-120); grids re-sort it.
    `operator==`: set equality of the closures (`MIDownwardsClosure::sameSet`: sizes + one hash
    lookup per MI). The closing cost
    moved from the grid construction into the instruction's ctor (e2e `mivec`: `setup` phase).
- `SourceFunc` ([functions/source_functions/source_function.hpp](../src/sgpp/combigrid/functions/source_functions/source_function.hpp)):
  wraps `std::function<double(const base::DataVector&)>` on the domain (the operators pass domain points: nodes of the domain
  lines or `tools::mapToDomain`; the `evaluateNormalized…` functions were removed in WP-139d). End-of-operator hook: every operator calls the virtual
  `finishOperatorCall()` once at its end (empty for plain functions, overridden by the cached
  classes; never per evaluation). Same for `VectorSourceFunc`. Virtual destructor, defaulted copy /
  move; copying or assigning a subclass object (slicing) is a deleted overload
  (`misc::StrictSubclassOf`, [miscellaneous/cpp_concepts/](../src/sgpp/combigrid/miscellaneous/cpp_concepts/)).
- Caching ([functions/source_functions/caching/](../src/sgpp/combigrid/functions/source_functions/caching/),
  WP-26; works if Boost ≥ 1.81 + xxHash ≥ 0.8 were found when building, see
  `tools/defines/dependencies_defines.hpp`; otherwise the `SourceFuncCache` constructor, and with it
  every cached function, throws `base::dependency_exception` naming the reason):
  `CachedSourceFunc(func, cache | SourceFuncCacheConfig{})` / `CachedVectorSourceFunc(func, m, …)`
  are final subclasses holding the cache (`shared_ptr`): the stored callable looks the point up in
  the `SourceFuncCache` and calls `func` on misses only; `finishOperatorCall()` is overridden to
  notify the cache. Operators and plain functions are unchanged (design W); they must be passed by
  reference (copying into a plain `SourceFunc` does not compile). Keys = bit patterns of the user-domain point (identical across operators, grids,
  refinement steps and calls); one cache per function (m fixed by the first cached function,
  another m throws; d by the first lookup, other d bypass); NaN values are not stored;
  `SourceFuncCacheConfig::memoryLimit` (default 1 GiB) is a soft limit split over `nShards` shards
  (power of two in [1, 64], default 64; at the limit: stop inserting); `statistics()` (lookups,
  hits, inserts, rejectedInserts, entries, bytes, operatorCalls); `clear()`. Misuse throws
  `std::invalid_argument`. Table: `misc::BoostPointValueTable` (8 (d + m + 1) bytes per record +
  index).
  Pays for functions ≳ 0.3 µs (WP-25 break-even) and Python callables (hits skip the GIL).
  Storage policies (WP-28, `SourceFuncCacheConfig::policy` = `CachePolicy::MemoryOnly` (default) |
  `TemporaryStorage` | `PersistentStorage`, fields `file`, `storageSpaceLimit`; need LMDB ≥ 0.9.14,
  linked by SCons if found (`SGppConfigure.detectLMDB` → `SGPP_COMBIGRID_LMDB_LINKED`), else they
  throw `base::dependency_exception`): memory stays primary (records + indices ≤ `memoryLimit`);
  beyond it, values go to an LMDB file (`misc::LMDBPointValueStore`: key = XXH3 of the point,
  value = point + values; per-shard batches of 256 records, found in the shard meanwhile) up to
  `storageSpaceLimit` (then one `std::cerr` warning, `rejectedInserts`); misses read the file only
  once it holds points memory does not. Persistent: `file` created or loaded at construction
  (header magic / version / key scheme / d / m, size vs. last page, every key = hash of its point;
  mismatch or damage → `base::file_exception`; exclusive `flock`; LMDB lock file `file-lock`);
  every `finishOperatorCall()` writes the call's new values (sorted, one transaction per 64Ki
  records, `MDB_NOSYNC`: crash-safe against program crashes); `flush()` also `fsync`s; the
  destructor writes like the hook (no `fsync`). Temporary: unnamed file (created + unlinked at construction in `$TMPDIR`,
  else `/var/tmp`), `config().file = /proc/self/fd/N`, holds only the values beyond memory.
  Points of another d than the file's / first lookup's throw at the end of the operator call.
  `clear(deletePersistentFile = false)`: persistent + false keeps the file (values found from
  disk). Statistics + `diskHits`, `diskEntries`, `loadedEntries`, `fileBytes`. Costs (WP-28, 1
  thread, d5 / d20): disk hit 0.58 / 0.73 µs (memory 0.09 / 0.17), new point persistent 1.0–1.5
  / 2.2–3.2 µs (memory 0.17), spill 3.7 / 4.9 µs, load 0.16 / 0.29 µs per record; LMDB writes are
  serialized. No `functionId`: a file of another function with the same d, m is used silently.
  Adaptive policy (WP-27, `CachePolicy::Adaptive`, decisions:
  [perf/results/WP-27/decisions.md](../perf/results/WP-27/decisions.md)): picks
  `AdaptiveCacheMode` None / MemoryOnly (start) / TemporaryStorage from sampled costs. One point in
  P (hash bits 32.., P = 2^k from the calibrated timer cost: rdtscp 37 ns → 64; steady_clock with
  HPET 1.9 µs → 2048) is timed (hit, miss + function alone, disk); every 64 samples the completing
  thread decides (`try_lock`): c_f vs. E = (h c_hit + (1 − h) o_miss) / h per tier, factors 0.8
  (→ None) / 1.25 (probe stays) / 1.5 (→ TemporaryStorage, memory full) / 1.2 (→ MemoryOnly) in
  `constants.hpp`; h = exact marginal hit rate of the last 2^14 lookups, used from 2^16 lookups on
  (before: bound h = 1, cold start never switches off); while the file is in use only its rule
  applies (chain None ← MemoryOnly ← TemporaryStorage). Switches act at once (also mid-call;
  results bitwise the same). None: the callable checks the mode word and calls the function (cost-0
  integrands incl. probes, steady state: 0.82–0.91x of plain at 1 thread, 0.85–1.09x at 16;
  one fresh call 0.71–0.86x / 0.57–0.82x vs. "always" 0.14–0.30x / 0.07–0.17x; WP-27); left only by probes at the hook (after 1, 2, 4, … 64 calls in
  None; the call that switched off does not count). Each mode uses only its tiers; the temporary
  file is created at the first value beyond memory in TemporaryStorage (inside the parallel region,
  under the cache mutex; failure → MemoryOnly for good and one `base::file_exception` at the end of
  that operator call) and kept until destruction; `config().file` stays empty. Other d bypass
  silently. `CacheStatistics`: `adaptiveMode`, `modeSwitches`, `noneOperatorCalls`,
  `functionCostNs`, `memoryHitCostNs`, `memoryMissOverheadNs`, `diskHitCostNs`,
  `diskMissOverheadNs`. Works without LMDB (never TemporaryStorage). Memory hits stay inline in
  the callable (an out-of-line hit path cost +17 ns per evaluation). Tests force timing of every
  evaluation with `CostTimer::overrideSamplingShift(0)` and test the rules with injected costs.
- `VectorSourceFunc` ([functions/source_functions/vector_source_function.hpp](../src/sgpp/combigrid/functions/source_functions/vector_source_function.hpp)):
  f: Ω → ℝ^m; wraps `std::function<void(const base::DataVector&, std::span<double>)>` + `nOutputs`
  (m ≥ 1; 0 throws `base::data_exception`); `nOutputs()`, `evaluate(point, out)`,
  `out.size()` is only asserted (no per-evaluation
  check). All operators take it through separate overloads; their kernels are templates over
  `ScalarValues` / `VectorValues` (no runtime dispatch, scalar path unchanged). The global
  interpolations of both grid types use the 1D basis values `InterpolationMethodBase::basisValues(x,
  nodes, weights, out)` (SG: per TG and dimension, DSG: per row) and sum the m outputs in the row
  loop. Since WP-139b1 a method has no `interpolate` any more (WP-94 had made all its parameters
  `std::span`s; the operators pass the `NodeCache` lines directly).
  Output k equals the scalar run of component k within round-off (not bitwise). For m = 1 use
  `SourceFunc` (the vector path is slower there). Python: `VectorSourceFunc(callable, nOutputs)`
  (callable returns a sequence of m numbers; [python-bindings.md](python-bindings.md)).
- `NodeFamilyBase` / `NodeFamily`
  ([node_families/node_family_base.hpp](../src/sgpp/combigrid/node_families/node_family_base.hpp); the handle in
  `node_family.hpp`; likewise `quadrature_rule{_base,}.hpp`, `interpolation_method{_base,}.hpp`):
  abstract 1D node family; names the rule and method that fit its nodes (WP-139b1):
  `getQuadRule()` (pure virtual) and `getInterpolationMethod()` (default: the generic
  `BarycentricFormula`) take no arguments, are valid for every node set of the family and return
  handles (`QuadRule` / `InterpolationMethod` = `SharedObject<…Base>`, `miscellaneous/shared_object/`:
  immutable object used as a value; implicit from any derived object; `==` = same object, or `==` of the objects if the
  base class has one (families, growths, strategies). WP-139d: a class without data members (`sizeof` = one pointer) has one
  object for all its handles, never destroyed, held by a `shared_ptr` without a control block: `X()` as a handle neither
  allocates nor counts, copies count nothing (16 threads generating d = 100 grids: 2x the throughput); so two objects of such a
  class are always equal, also without a comparison). Rules and methods are
  stateless: `genWeights(const NodeSet&, out)` (+ `basisValues(x, nodes, weights, out)` for methods);
  `NodeSet` ([node_families/node_set.hpp](../src/sgpp/combigrid/node_families/node_set.hpp)) =
  family (handle), inner count, boundary choice, node cache; `nodes()` fetches the line on the first
  call only (built-in rules use the counts only and never generate nodes; the CC method without
  boundary uses the nodes; the first `nodes()` call of an object is not thread-safe, copies are independent); `==` = equal
  family, count, boundary. Built-ins: equi
  `EquidistantQuadRule` (Simpson / trapezoidal by parity) + generic method; CC (= cheb2)
  `SecondTypeChebyshevQuadRule` (CC / Fejér 2 by boundary) + `SecondTypeChebyshevBarycentricFormula`
  (with boundary (−1)^i halved at the ends, without (−1)^i x_i(1−x_i) from the nodes); cheb1
  `FirstTypeChebyshevQuadRule` (Fejér 1 / its boundary extension) +
  `FirstTypeChebyshevBarycentricFormula` (without boundary (−1)^i sin θ_i, with (−1)^i/(m sin θ_i), ends
  1/2; sines from the angles: from the nodes, 1/sin θ loses accuracy near the ends, 2e-11 at 1025
  nodes, `combigrid/perf/results/WP-139b1/proto/closed_form_accuracy.txt`). The formulas are functions in
  `tools/operators/quadrature/quadrature_rules/` (`genSimpsonWeights`, `genTrapezoidalWeights`,
  `genClenshawCurtisWeights`, `genFejerSecondWeights`, `genFejerFirstWeights` + FFT / naive). The
  rule/method getters `getXxxQuadRule()`, `getBarycentricFormula()`, `getOptBarycentricFormula()` and
  the count-taking family getters (WP-07 / WP-83) are gone.
  Families as values (WP-139b2; before: `NodeFamily*` to singletons from `get*Nodes()`): `NodeFamily` =
  `SharedObject<NodeFamilyBase>`, at most one allocation per wrapped object (none for the built-ins), none per dimension (the setters and
  `SGCoreAttributes(nDim)` copy one handle). `NodeFamilyBase::operator==(const NodeFamilyBase&)` is pure virtual (owner 2026-12-23; simplest way to make
  every custom family define it); built-ins: both objects exactly of the built-in class (an object of a class derived from one, e.g.
  with a parameter, equals only itself unless the class overrides the operator, else its objects would share lines; without data
  members all its handles share one object). Unequal families
  share no lines, have unequal core attributes (→ an indicator drops its data); grids compare nodes, so theirs may still be equal.
  A defaulted `operator==` in a family would call the virtual one for the base part (endless recursion). Compare handles or
  base references (two objects of one derived class: C++20 ambiguity warning). A class derived from a built-in family inherits its
  delta nodes, rule and method; without an own operator the lines of every object stay cached until `clear()`. `cond ?
  ClenshawCurtisNodes() : EquidistantNodes()` needs an explicit `NodeFamily(…)` on one side. Copying a handle of a class
  with data members counts references on a counter shared by all grids with the family: no copies per (dim, level) pair or in parallel loops (pass `const NodeFamily&`;
  `setUnitLineKey` reuses a key). Fetch rule / method handles outside hot loops (operators: once per call, `methodsOfFamilies`).
  Weights are computed only through `genWeights`, so a `NodeSet` can become a cache key later. A rule / method that derives its
  weights from the counts (all built-ins except the generic barycentric formula) is silently wrong for other nodes.
  Per call: `QuadratureOptions` / `DeltasSparseGridQuadratureOptions::rule`, `GlobalInterpolationOptions::method` =
  `DimOverrides<QuadRule / InterpolationMethod>` (`miscellaneous/dimension_overrides/`): none, one for all dimensions, or a list
  with one `std::optional` per dimension (`{MyRule(), std::nullopt}`; `nullopt` = the family's; the weights are built for the call
  and never kept, nor is the kept data of the families used; a list of another length: `std::invalid_argument`, checked by the `getIndex` / `getContext`
  / `getWeightTable` tools). `misc::NodeWeightFuncs` turns them into numbered weight functions (equal handles share one); a
  `NodeWeightTable` row belongs to (node set, function number).
  Node generators take node counts only (WP-91). The one mandatory virtual is `genInnerNodes(std::span<double>)` (count = size of
  the span, ascending; WP-139c); around it (`DataVector`, for users and tests): `genInnerNodes(n)`,
  `genNodes(n, includeBoundary)`, `genDeltaNodes(n, m)`. WP-139d removed the `…WithBoundary` functions, the boundary flag of
  `genDeltaNodes` and the in-place `genNodes`: the framing by 0 and 1 is done in one place, `node_cache.cpp`. A family keeps `using NodeFamilyBase::gen…` lines so the base overloads stay visible through the concrete type.
  **Nested node sets** (WP-139c; before: `isNested(growth)`, a list of known growths, + index maps for the doubling growth):
  `positionsInFinerSet(n, nFiner)` → `std::optional` of the positions of the n nodes in the finer set (no value = not nested),
  `genDeltaNodes(n, m, out)` = the nodes of the set of n not in the set of m, bitwise the regular nodes of n at their positions
  (throws `std::invalid_argument` if not nested); level ℓ of a growth is the pair (n(ℓ), n(ℓ−1)), level 0 (n(0), 0). Both are
  virtual with defaults that compare the nodes (absolute tolerance 4e-15; matched nodes differ by ≤ 2.2e-16, the smallest gap of cc nodes at
  level 20 is 1.7e-12), so a custom family needs neither. Equi / CC override both: nested iff (m+1) | (n+1), position (i+1)·r − 1
  (`tools::uniform_index_nesting`), direct delta generators (no second generation of the nodes). cheb1 uses the defaults: nested iff
  n/m is an odd integer (1, 3, 9, 27; also the first step 1 → 3 of the doubling growth). An override of `genDeltaNodes` must agree with
  the positions and throw for the same pairs. `getSuggestedNodeCacheKeepThreshold()` (virtual, default 0) is the family's S_f
  for the `NodeCache` retention rule (kept by the owner 2026-12-23 against the WP-138 plan: safe with owning keys; for
  expensive custom families, e.g. Leja; called under the cache's lock). Node families, interpolation methods and quadrature rules carry no
  ids (removed in WP-88 with their FNV-1a hashing).
- `NodeCache` ([node_cache/node_cache.hpp](../src/sgpp/combigrid/node_cache/node_cache.hpp),
  WP-91; design: `combigrid/perf/results/WP-90/design.md`): lazy, thread-safe cache of 1D node
  lines keyed by `NodeLineKey` (family (handle: the line keeps it alive), nInnerNodes, nInnerNodesOfCoarserSet (> 0: delta
  line), interval (bitwise; [0, 1] = unit line)); no levels or dimensions. Every line stores
  `[0, inner…, 1]` in one allocation that never moves; `NodeLine::nodes(includeBoundary)` is the
  whole line or its inner sub-span. Domain lines are `tools::mapToDomain` copies of the unit line;
  the [0, 1] key returns the unit line itself. Users hold `NodeLine` handles (`shared_ptr`); the
  cache keeps `{weak, retained}` per key: unit lines with n stored nodes ≤ min{max{K, S_f}, R}
  (K = 4096, R = 2^20: `constants::node_cache`) are retained until `clear()`, domain lines never.
  `clear()` drops only the cache's references (lines in use stay valid and findable); the
  threshold setters re-classify. `NodeCache` (until WP-136: `NodeStorage`) is a thin class around a
  `misc::SharedCache` (below): it adds the generation of unit lines and their mapping to domain lines (`getLines` with domain keys
  first queries the unit lines of all keys, then the keys) and the policy `misc::NodeLineCachePolicy`
  (cost = stored nodes, parallel from `constants::node_cache::MIN_NODES_FOR_CONCURRENCY` (4096
  since WP-128, was 16384; gate 0 measured worse: worker-arena line placement), retention rule).
  The hash covers counts and interval only (equal families may be different objects), so a lookup is linear in the number of
  cached families with the same counts: irrelevant for the three built-ins (d5 L4 construction 17.8 vs. 18.0 µs with one / all
  three cached), 29 → 147 µs → 1.7 ms after 1 / 1,000 / 10,000 custom families (`clearGlobalCaches()` helps; an optional virtual
  `hash()` could be added). A custom family lives until the cache
  drops its last line (at the latest the next `clear()`); keyed by address before WP-139b2, a family at the address of a
  destroyed one got the old nodes and the threshold setters called destroyed families.
  `getGlobalNodeCache()`: function-local `static NodeCache*`, never destroyed. Tests:
  `tests/node_cache/{node_cache,custom_family_lifetime}_test.cpp`; TSan: `combigrid/perf/results/WP-136/tsan.sh`.
- `misc::SharedCache<Key, Value, Hash, Policy>`
  ([miscellaneous/shared_cache/](../src/sgpp/combigrid/miscellaneous/shared_cache/), WP-136; internal):
  generic cache of shared, immutable, lazily generated objects; every cache is its own instance (typed,
  own lock, retention, `clear()`). `getOrGenerate(keys, generate)` → handles (`shared_ptr<const
  SharedCacheItem>` = key, value, state); the generator is passed per call and gets (key, index in the
  batch). One lock pass creates the missing items, the batch generates its own ones outside the lock
  (OpenMP, most expensive first; serial without any parallel region below the policy's gate or inside a
  region), failed ones are removed and the first error rethrown, then it waits (`atomic::wait`) for
  items of other callers (and generates an item itself if its caller failed). Deadlock rule: a
  generator never queries its own cache. `Policy` (concept `SharedCachePolicy`): static `cost`,
  `valueBytes`, `MIN_COST_FOR_CONCURRENCY`; `isRetained`. Not used by `SourceFuncCache` (millions of tiny entries) and
  `CrossCallOperatorDataCache` (few objects of different types per grid). Tests:
  `tests/miscellaneous/shared_cache_test.cpp`.
- Growth functions ([functions/growth_functions/](../src/sgpp/combigrid/functions/growth_functions/), WP-139c; before: function
  pointers `Lvl2GPCntFunc`): `GrowthFunction` = `SharedObject<GrowthFunctionBase>` with `nInnerNodes(lvl)` (inner nodes, without 0
  and 1) and a pure virtual `operator==` (class and parameters, as for `NodeFamilyBase`). Built-in (`final`): `DoublingGrowth`
  (2^{ℓ+1}−1, default), `LinearGrowth(first = 1, step = 1)` (first + step·ℓ; step 0 = constant). No lambdas (owner: accepted
  price); custom ones are small classes, C++ only. Copying a `LinearGrowth` handle counts references (no copies per
  (dim, level) pair or in parallel loops).
- **Nestedness of a `DeltasSparseGrid`** (WP-139c): every pair of consecutive levels up to the maximum level of each dimension
  must be nested, for any family and growth; levels without new nodes, or with new boundary nodes only, are fine. Checked up
  front by `DeltasSparseGrid::updateClosureDependentData` through `positionsInFinerSet`
  (`tools::deltas_sparse_grid_generation::checkNestedNodes`): the levels added since the last update, once for consecutive
  dimensions with equal family and growth; the error names dimension, levels and counts. Not left to the exception of
  `genDeltaNodes`: a custom generator that forgets the check gave a silently wrong `interpolateLinear`. Cost: visible only in the
  generation of long equidistant lines (d2 L20 ≈ +0.4 ms). After an exception in `refine` the grid may only
  be destroyed or assigned. `misc::DeltaNodeOrders` (`miscellaneous/data_contexts/`) = per (dim, level) the regular nodes in the
  order of the delta tensor grids, from the positions level by level; consecutive dimensions with equal family and growth share
  them. Users: `comp1DWeights` (quadrature), `DSGGlobalInterpIndex`; `interpolateLinear` merges the delta lines by value. Tests:
  `tests/grids/nested_growths_test.cpp` (DSG = SG for 16 combinations), `tests/miscellaneous/data_contexts/delta_node_orders_test.cpp`.
- Operators: `interpolate(sourceFunc, point, sg)`, `interpolateLinear(sourceFunc, point, sg)`,
  `quadrature(sourceFunc, sg)` (SparseGrid or DeltasSparseGrid); vector-valued (all operators):
  `interpolate(vectorSourceFunc, point, sg, out)`, `interpolateLinear(…, out)`,
  `quadrature(vectorSourceFunc, sg, out)` (`std::span<double>` of size m, wrong size throws
  `std::invalid_argument`), each also returning a `base::DataVector` (no `out`; the overloads
  Python binds). OpenMP over tensor grids in the drivers (`quadrature.cpp`,
  `deltas_sparse_grid_quadrature.cpp`, `global_interpolation.cpp`, `linear_interpolation.cpp`);
  the per-tensor-grid kernels live in `tools/operators/` (`tools::quadrature::processTensorGrid`,
  `tools::dsg_weighted_sum::processDeltaTensorGrid` (DSG quadrature and global interpolation),
  `tools::global_interpolation::processTensorGrid`,
  `tools::lin_interpolation::processTensorGrid`; scalar and vector overloads around one template
  kernel each); generation and CT coefficients are parallel above the thresholds in
  `constants.hpp`. SG quadrature: each thread first takes weight-table rows
  (`NodeWeightTable::computeAllRows`, largest first, `omp for schedule(dynamic, 1) nowait`), then
  tensor grids (`schedule(dynamic)` over the storage order, largest first; WP-77 / WP-117); a tensor
  grid whose row is still being computed waits for it (per-row mutex since WP-139b1, was
  `call_once`). SG / DSG `interpolate` do the same with the rows of the method weights. The estimate of tensor grid i goes to slot i of a per-call buffer (nTG
  doubles, × m for vector-valued; `tools::quadrature::estimateTensorGrids`), summed serially in
  TG order with compensated summation (`tools::numerics::compensatedDotProduct(s)`,
  [tools/numerics/](../src/sgpp/combigrid/tools/numerics/), header-only: accumulator
  `CompensatedSum<T>` in `compensated_sum.hpp` (`add`, `addProduct`, `value`; Neumaier + FMA
  product errors) and templates `compensatedSum` / `compensatedDotProduct(s)` in
  `compensated_sum_tools.hpp`, with the floating-point type given explicitly
  (`compensatedDotProduct<double>(c, v)`) and the ranges deduced (any contiguous sized range of
  numbers, `misc::ContiguousRangeCastableTo`; the scalar buffer is a `std::vector`, the vector-valued
  one a `misc::FlatNestedVec<double, 2>(nTG, m)`); reusable for other CT combinations, e.g.
  interpolation; WP-61, owner 2026-11-23): SG
  quadrature results are bitwise independent of the thread count and the processing order of the
  TGs, and the combination's round-off is ≈ 1 ulp (plain loop: up to 2e-8 relative at nTG ≈ 5e4,
  condition numbers Σ|c Q| / |Σ c Q| up to 8e5).
  The same pattern in every other driver (WP-48, owner 2026-11-24), with the same names and
  return types (`std::vector<double>` / `FlatNestedVec<double, 2>(nTG, m)` per call): DSG
  quadrature (`tools::dsg_quadrature::estimateDeltaTensorGrids` → slot per delta TG, then
  `compensatedSum(s)`: the global weights already contain the coefficients), SG `interpolate` /
  `interpolateLinear` (`tools::{global,lin}_interpolation::estimateTensorGrids`
  → slot per TG, then `compensatedDotProduct(s)` with the coefficients). `compensatedDotProducts`
  / `compensatedSums` keep up to 8 accumulators on the stack per pass (no heap allocation).
  Every operator is now bitwise thread-count independent (the DSG interpolations were already,
  WP-45 / WP-49). Interplin keeps the full team for small calls: serial or fewer threads lost up
  to 2x on d2 L16 (per-thread cache locality of the node rows, WP-48).
  TG-loop order (WP-77, since WP-117 = the storage order): SG quadrature / mivec, DSG quadrature,
  SG `interpolate` and DSG `interpolate` hand out the TGs one at a time in index order, i.e.
  largest first (`schedule(dynamic)` over 0 … nTG−1; SG `interpolate` was `guided`); results are
  independent of the order (slots + compensated sums; DSG `interpolate` see above). SG interplin: no order
  (uniform 2^d corners per TG), but `schedule(dynamic)` in index order (was `static`) for source
  functions of position-dependent cost: `-ramp` −16 %, at the price of d2 L16 +4 % (static kept
  the node rows in each thread's caches across calls; owner's decision). With a
  `CachedSourceFunc`, largest first makes the largest (overlapping) TGs miss concurrently: SG quad
  d10 L4 evaluated 97–98 k instead of 90.6 k points (+7 % time).
- **Textbook operators** (WP-79; [operators/textbook/](../src/sgpp/combigrid/operators/textbook/)):
  `textbookQuadrature(f, sg)`, `textbookInterpolate(f, point, sg)`,
  `textbookInterpolateLinear(f, point, sg)` on a `SparseGrid` only (no DSG variants: the DSG
  operators are the opposite of the per-TG CT), scalar `SourceFunc` → `double` and
  `VectorSourceFunc` → `std::span` / `DataVector` overloads like the optimized operators, same
  names in Python. Purpose: teaching / reference / test oracle — `Σ_ℓ c_ℓ Op_ℓ(f)` with a plain
  serial loop over the TGs, each TG solved on its own: quadrature = tensor product of the node
  family's 1D rule (`getQuadRule()->genWeights(NodeSet)`, boundary iff `lvl >= offset`), global
  interpolation = tensor-product Lagrange basis written out as the product formula
  `L_i(x) = Π_{k≠i} (x − x_k)/(x_i − x_k)` (O(n²) per dimension; owner 2026-11-19: the textbook
  operators explain the CT, stability / accuracy are secondary. Measured in 1D: CC / cheb1 agree
  with the barycentric `interpolate` to ≤ 1e-13 up to level 8 (513 nodes), wrong (errors ~10) from
  level 9 on (partial products over/underflow; scaling the distances by 4 = capacity 1 fixed level 9
  only, NaN from level 10, dropped for readability); equidistant L4 (33 nodes) differs by ≤ 3e-8
  relative (Runge, both formulas)), multilinear = the cell containing the point (`std::ranges::lower_bound`, the 1e-12 /
  outside-the-hull conventions of `interpolateLinear`) and its 2^d corners. One core per operator:
  the vector-valued computation; the scalar overload wraps `f` as a 1-output `VectorSourceFunc`
  and calls the user's `finishOperatorCall()` once. Rules: no OpenMP, no scratch / caches / weight
  tables / shared kernels, no cross-call cache, no options; helpers in the operator's own `.cpp`
  (exception to the `tools/` rule, so one file reads top to bottom). Results equal the optimized
  operators within round-off and the evaluation points are bitwise the same multiset
  (`getGridPoint` of the domain views, corners via `tools::mapToDomain`); pinned by
  `tests/operators/textbook_operators_test.cpp`. Speed (1 thread, `cosProd` integrand, `micro/textbook/*`, `perf/results/WP-79/micro-textbook-speed.md`): textbook / optimized 1.4x (quadrature), 1.4–1.5x (interpolate), 1.1–1.2x (interpolateLinear); the optimized operators are also parallel.
  Per-TG results `(c_ℓ, Op_ℓ f)` are formed in the loop but not returned (a natural hook for
  refinement indicators of a later dimension-adaptive CT).
- CT coefficients of a downwards-closed set: `CTCoeffMIClosure(set, /*assumeDownwardsClosed=*/true)
  .getCoefficients()` (`tools::computeCTCoeffs` removed in WP-121; tests use
  `tests/multiindices/ct_coeff_test_oracle.hpp`).
- **Dimension-adaptive refinement** (WP-105 engine; built-in indicators WP-106, Python WP-107,
  DSG WP-109): public **pure virtual** `SparseGridBase::refine(DimAdaptRefIndicator&, const
  DimAdaptRefCriteria& = {})` (owner WP-109 D1: each grid type decides whether and how it refines —
  a future type may use another refinement system or throw; no base implementation, no promise
  that every type is refinable; an override keeps the interface, the default argument and the invalidation and exception
  rules, or throws before any change; `results/WP-109/decisions.md`), overridden by `SparseGrid::refine`
  and `DeltasSparseGrid::refine` (the same few lines each, deliberately not shared) →
  `DimAdaptRefStatistics` = `DimAdaptRefEngine(getCoreAttributes(), getClosure(), handler,
  indicator, criteria).run()` on the grid's own closure in place, then, if MIs were added, the
  virtual `updateClosureDependentData()` (nodes of the grid's kind, sort, meta values, cache
  cleared; a call that adds nothing leaves the grid as it is; the engine lives until after the
  update: releasing it earlier moved allocations, −24 % … +2 % per call). Handler: SG its own
  (`getNodeHandler()`, extended in place, so the update's `SGNodeHandler::update` is a no-op), DSG a
  call-local regular `SGNodeHandler` of the grid's node cache ( 12 / 18 / 28 µs at d10 / 50 / 100 with the lines present, ≈ 0.03 % of a d100 call; a
  persistent one was not worth its state). Semantics on a DSG (owner D2): identical to the SG — the
  indicators see regular TGs (the gain computes Q_ℓ on the full regular TG with the SG quadrature
  kernel, Δ_ℓQ over the backward box; nothing of the DSG operators is used), budgets /
  `requestedPoints` count regular points; SG and DSG grow the same set with bitwise equal statistics
  and integrals (tested). A DSG-native indicator from delta points alone would need hierarchical
  surpluses (the per-delta-TG quadrature values depend on the whole set via the global weights);
  with a cached f the regular approach evaluates only the new delta points anyway. Engine
  ([tools/dimension_adaptive_refinement/](../src/sgpp/combigrid/tools/dimension_adaptive_refinement/),
  `DimAdaptRefEngine` in `dim_adapt_ref_engine.{hpp,cpp}`, one object per call, serial;
  independent of the grid type since WP-122: inputs = core attributes, closure and a handler of
  regular nodes (asserted) — a DSG (WP-109) passes a fresh regular handler, as the DSG test and the
  `engine` micro case do): active = the closure's maximal flags (`getMaximalFlags()`, copied; index
  built at a grid's first refinement, then kept and remapped by the sorts); point counts per call
  in O(nnz) per MI (exact level-0 product with corrections; saturating). WP-122 measured keeping the
  grid's meta-pass counts for the engine (`results/WP-122/decisions.md`): `refine_steps10`
  +7–10 %, but every grid keeps 8 B per tensor grid and DSG generation at 16 threads got 1.2–1.3x
  slower (the kept array makes the following allocations touch fresh pages) → owner: not kept.
  Gerstner–Griebel
  with bulk marking (queue by ranking value, ties lexicographic; θ, maxBulk = 4 × threads by
  default), admissibility (all backward neighbours old; no forward lookup: an active MI never has
  a forward neighbour, asserted), candidates = (dimension, points) with points O(1) from the parent
  (n_k(ℓ+1) / n_k(ℓ), saturating) and inserted all-or-nothing (budget exceeded → it stays active,
  the call stops; `maxTensorGrids` / `maxEvaluations` never exceeded, both per call), `maxLevel` per
  component (MIs beyond it are not refined), `minTensorGrids` delays only the tolerances (either one stops; see
  "Tolerances" below) with η = Σ of the active MIs' error contributions per output and
  ‖·‖ = `criteria.outputNorm` (WP-108, owner D4: a criteria field, default max; until WP-108 every
  output separately, which the max norm reproduces when the outputs scale like the root; owner
  12-08: no tolerance on ranking values; the norm is checked like an indicator value and called on
  nErr zeros in the validation, so a wrong-size `weightedMaxNorm` throws before any change;
  statistics `errorEstimateNorm` / `relToleranceReference` = the compared values), `maxSeconds` between
  rounds; nodes extended after a
  round that raised a maximum level (no headroom); counts of new levels from the count functions +
  boundary rule (no nodes needed). `DimAdaptRefContext` (WP-122, owner: plain struct; C++ only —
  Python gets built-in indicators, owner D2 11-30) = public fields `coreAttributes`, `closure`
  (lookups, neighbours, coefficients, hashes), `nodeHandler` (WP-107, was `nodes`), `active` (span of flags), `nGP` (span of
  saturating point counts, O(1)) + `getDomainTensorGrid` / `getUnitTensorGrid` / `getNodeCache`;
  the engine builds it per hook (the spans move). Statistics: `preparationSeconds` (WP-122, was
  `reconstructionSeconds`), `initialBatchSize` kept (owner). Indicator contract:
  hooks `beginRefinement` / `computeBatch` (largest first; values ≥ 0, not NaN, else
  `runtime_error`) / `markedOld` / `endRefinement` (not on exceptions, like `finishOperatorCall`),
  `memoryBytes` / `clear`; `adoptCoreAttributes` (non-virtual) clears the indicator's data when
  the grid's core attributes change. Context indices are per call (data across calls keyed by
  content: `MIRecordMap`). Batches run through `tools::parallel::forEachWithScratch` (WP-139d, was `forEachInBatch`; always one parallel
  region, no work gate since WP-128 (`refine/ expensive` 1.64 → 0.82 s), dynamic, per-thread
  scratch, `ParallelExceptionCapture`). Exceptions (owner D4, WP-120): invalid criteria throw
  before any change; an exception of the indicator or the node generation leaves a grid that may
  only be destroyed or assigned again (it works in place). After a call that added MIs the grid
  is re-sorted into the canonical TG order (c ≠ 0 first, largest first, …): tensor-grid indices,
  views, ranges and `getTensorGridMIs()` results taken before are stale (Python's copies stay
  valid but describe the old grid), and the cross-call operator data cache is cleared (as on every
  closure change); a call that adds nothing changes nothing (`stats.addedTensorGrids == 0`).
  On a DSG the cleared cache holds the quadrature index (`DSGQuadIndex`) and the interpolation
  indices; the next operator call rebuilds them (owner D3: no incremental update; the index build was
  made several times faster instead, see `CTCoeffTrie`). Tests: `tests/dimension_adaptive_refinement/` (naive reference
  implementation in `dim_adapt_ref_test_tools.hpp`; grid-type templates in `grid_refine_test_tools.hpp`;
  DSG: `deltas_sparse_grid_refine_test.cpp`; hand-over of the nodes, point counts of huge
  tensor grids; WP-108: `vector_refinement_test.cpp`; the norms: `tests/functions/norms/`),
  `tests/miscellaneous/dimension_adaptive_refinement/` (record map),
  `tests/multiindices/` (closure, coefficient strategies, order).
- **`DimAdaptRefCriteria`**: tolerances (relative, absolute; norm `outputNorm`), per-call budgets (`maxTensorGrids`,
  `maxEvaluations` = requested points, `maxSeconds`), `maxLevel`, bulk marking (`bulkThreshold` = θ, `maxBulk`; 0 = 4 × threads,
  set it for thread-count-independent results); at least one bounding criterion is required. Repeated calls (also with another
  indicator) give the same grid as one built from the same MI set.
- **Tolerances** (WP-144, owner's rule: `results/WP-144/{options,decisions,user-inputs}.md`): a logical OR on the same ‖η‖; 0 = off.
  - `absTolerance`: ‖η‖ ≤ abs, checked always. On a grid with only the root, η is the size of f at the root's points: f ≈ 0 there ends the call without a refinement,
    also with a relative tolerance next to it (intended; `minTensorGrids` = 1 for the first call avoids it).
  - `relTolerance`: ‖η‖ ≤ rel · reference, not checked before the root is refined (an estimate of 0 at the root would meet every relative tolerance). Reference =
    ‖e_root‖, or, if that is ≤ `UNUSABLE_ROOT_RATIO` (1e-14) times it, the norm of the sum over the root's forward neighbours (= the estimate right after the root's
    refinement; statistics `relToleranceReference`). It depends only on f and these neighbours, not on the call history: on a larger grid the initial batch therefore
    contains them too (with a relative tolerance only; at most d small MIs).
  - Checked with 29 085 call sequences of 23 typical test functions and further usage patterns (`results/WP-144/user-inputs.md`). Behavior worth knowing:
    - Many usual test functions are 0 at the center of their domain (Ishigami, sphere, Rastrigin, Griewank, Sobol' g with a₀ = 0; payoffs). They now behave like the same function + 1.
    - Quadrature with integral 0 by symmetry (x on [−1, 1]): all contributions are round-off, a relative tolerance is never met → budget or `absTolerance`.
    - Robust settings: `relTolerance`, a small `absTolerance`, `minTensorGrids` = 1 for the first call, a budget.
    - A multi-index with contribution 0 is refined last (below θ times the best), so interactions with its dimension may never be seen: sin(2πx₀)·exp(x₁), Ishigami and the g-function
      (interpolation) report the tolerance with errors of 10–100 %. General property of the ranking, not of the reference (f + 1 behaves the same). `bulkThreshold` = 0 finds most of them (evaluations
      of other functions: median 1.0–2.1x for d ≤ 10, 9x for d = 30).
  - Rejected: the first refinement of the call as reference (stricter with every call), always the larger of root and neighbours (stops far too early if f is small at
    the center: error 40 %), a delay of both tolerances (the absolute one should mean what it says), a default `minTensorGrids` = 1 (counts per call: a further call on a
    finished grid refines again).
- **Rules for indicators**: values ≥ 0, not NaN, depending only on the MI and its backward box (the engine re-asks: cache by
  content, `MIRecordMap`); one virtual call per batch, never per point; batches run through `tools::parallel::forEachWithScratch`. The built-ins hold f,
  composites their parts **by reference** (they must outlive the indicator; no slicing of a `CachedSourceFunc`). Output norms run
  serially (ranking: after the batch's parallel loop; tolerance: engine), are checked like indicator values and must not depend on
  the call history; every built-in norm without weights / magnitudes returns a single non-negative value bitwise unchanged (scalar results stay bitwise).
- **Built-in refinement indicators** (WP-106; names and semantics owner 12-13,
  `results/WP-106/decisions.md`; names may change in the hygiene backlog). Convention: every
  indicator ranks the better MI higher (larger = refine first), so each is usable alone; cost
  indicators rank the cheapest first (1 / cost) and a gain / cost profit is the product of both:
  - `DimAdaptRefQuadGainIndicator(const SourceFunc&)` / `(const VectorSourceFunc&)` (WP-108, owner
    D1: overloads; also the cached variants): error contributions e_k = |Δ_ℓ Q_k| · |Ω| per output
    (`nErrorContributions()` = m, 1 for a scalar f), ranking = `setOutputNorm` norm of (e_k)
    (default max; owner D3: a `std::function` with built-ins, set by a setter; validated at once on
    m zeros; takes effect at the next call), so for m = 1 ranking = error contribution with every
    built-in. Q_ℓ (unit cube, m values) per MI kept across calls in a `MIRecordMap<double>` with
    record width m; per call a dense `qOfIdx_` (closure index × m → Q, NaN in slot 0 = unknown). `beginRefinement`: one record lookup per closure
    MI, Q of all unknown ones in one parallel batch (largest first): the first call on a grid the
    indicator has not seen computes its whole closure, also c = 0 MIs. `computeBatch`: Q of the
    unknown batch members + Δ in one work item (a batch member is never in another's backward box,
    so no ordering is needed; one dispatch scalar / vector per TG, the per-point loops are the
    scalar / vector kernels), then serially the ranking norm per MI (user norms need not be
    thread-safe) and the record inserts. Δ by a compensated sum over
    the backward box (`forEachInBackwardBox`: 2^nnz closure lookups with O(1) hash updates, like the incremental
    CT coefficients). Q per TG = the SG quadrature kernel (`weighted_sum::sumOverRows`) on the
    context's domain tensor grid with its own weights per (dim, level) (a `misc::NodeWeightTable` that
    grows with the levels: `extend` takes over the computed rows, `computeAllRowsSerially` before the region
    (computed lazily by the threads, long rules left their FFT buffers in the thread arenas: +30 % memory); vector f: the kernel of the
    vector `quadrature`, `misc::VectorValues`) → `getIntegral()` (`base::DataVector` of m values,
    owner D2: always a vector, also for scalar f; Σ c_ℓ Q_ℓ per output, compensated, in
    `endRefinement`, which also calls `finishOperatorCall`; NaN before the first call) equals
    `quadrature` (scalar / vector) within round-off; values do not depend on the thread count.
    Output k equals the scalar indicator on output k within round-off (the vector and scalar row
    loops may differ in the last bits under FMA contraction); for m = 1 the walk does the same
    additions as before (scalar refinement bitwise unchanged, WP-108 digest). Exceptions of f: rethrown by
    `forEachWithScratch`; the kept records stay valid (the indicator stays usable; the grid may only
    be destroyed, `SparseGridBase::refine`).
  - `DimAdaptRefInterpGainIndicator(const SourceFunc&[, points])` / `(const VectorSourceFunc&[, points])` (WP-110;
    `results/WP-110/{options,decisions}.md`): for `interpolate`. e_k = max over P fixed points x of |Δ_ℓ f_k(x)|, ranking =
    `setOutputNorm` norm, as the quadrature gain. Points: 64 built-in ones (`uniformUnitPoints`, SplitMix64, the same on every
    platform; `constants::dim_adapt_ref::N_INTERP_GAIN_POINTS`) or the user's in domain coordinates (f is not evaluated there).
    - Increment without backward box and stored Q_ℓ-like values: Δ_ℓ f(x) = Σ_j f(p_j) Π_k d_{k,ℓ_k,j_k}(x_k), one weighted sum over
      the tensor grid ℓ, with 1D weights of (U_l − U_{l−1}) U_l (`IncrementWeightTable`). Nested levels: exactly the
      alternating sum over the backward box (a node also on level l − 1 loses its basis value there; bitwise node match, O(P)
      per node). Other levels: U_{l−1} applied to the interpolant on ℓ instead of f; O(P n²) per level once; the refined
      grids were as good as with the exact increment (cheb1: mean errors within 5 %), which would need the interpolants of the whole
      backward box at all points kept per MI.
    - Kept across calls: only the m error contributions per MI (`MIRecordMap`) and the 1D weights (8 P bytes per node). A first
      call on a grid it has not seen computes the active MIs and the root, not the whole closure as the quadrature gain.
      NaN results are not kept.
    - Kernel (`maxIncrements`): the row loop of the weighted sum with P weights per node instead of one, values added node by
      node; P = 64 costs ≈ 17 ns per grid point and output. Buffering a row and summing blocks of points in registers was 3x slower
      (GCC does not vectorize it).
    - Rejected: the surplus on the new points of ℓ (nested nodes only, needs all values of ℓ in memory, weights quadratic
      in the line length; equally good grids); the RMS over the points (equally good, estimate less cautious).
  - `DimAdaptRefTGPointCountIndicator`: ranking = 1 / `context.nGP` (saturated counts as 1.8e19).
  - `DimAdaptRefNewPointsIndicator`: ranking = 1 / Π_k m_k(ℓ_k) (+inf if 0), m_k(l) = domain nodes of (k, l) not
    bitwise present at a lower level of k (`NewNodeCounts`, recomputed per dimension when a level
    is added; kept across calls). Owner decision (12-13): this generic count instead of
    a nestedness-based n(ℓ) − n(ℓ−1) with a fallback / throw for non-nested families: equal for
    nested families (equi / CC with doubling: their lines are bitwise nested at offsets 0 / 1 / 2,
    unit and shifted domains), exact cache misses for every family / growth (cheb1 doubling shares
    the middle node, the boundary nodes and the nodes of levels whose counts divide, e.g. 3 | 15).
  - `DimAdaptRefCompositeProductIndicator(first, second)` (by reference): product of the ranking
    values (0 if one factor is 0, also 0 · inf), forwards the first one's error contributions
    (pass the gain first) and every hook to both; `beginRefinement` calls both parts'
    `adoptCoreAttributes` (non-virtual) first. Alone, a cost indicator refines cheapest first
    (function-independent; baseline or warm-up; budgets only, no error contributions).
  - Evidence (`results/WP-106/`): with a `CachedSourceFunc` the refinement evaluates 33–37 % (d10) /
    42–57 % (d100) of the plain function's evaluations (Genz, root start); new candidates of one round never share an
    unevaluated point (their meet is older), so concurrent cache misses (WP-87) occur only in a
    first call that computes a whole closure (≤ 1 %). The batch gate (2048 points, tuned with one
    `exp`) costs 1.1–1.3x with cheap / 1 µs and 3.3–5.5x with 100 µs integrands vs. no gate (R8).
    No value store (owner D3).
  - Usage notes (documentation backlog N, WP-106 / WP-107):
    - Recommended for quadrature: `DimAdaptRefCompositeProductIndicator(DimAdaptRefQuadGainIndicator(cachedF),
      DimAdaptRefNewPointsIndicator())` with a `CachedSourceFunc` (every point evaluated once,
      across calls and later operator calls: `quadrature(cachedF, grid)` afterwards evaluates
      nothing). Gain alone vs. gain × 1 / cost is case-dependent (which needs fewer evaluations
      for an error depends on the function); cost indicators alone refine the cheapest TGs first,
      independently of the function (baseline / warm-up; budgets only, no tolerance).
    - Recommended for interpolation (WP-110): `DimAdaptRefInterpGainIndicator(cachedF)` alone; times
      `DimAdaptRefNewPointsIndicator` the error at equal points was 1.2–1.5x larger (Genz, d ≥ 10).
      `DimAdaptRefQuadGainIndicator` is **not** a substitute: effects that are linear or point-symmetric about the domain's
      center have increments with integral 0, are never refined and are missing in the error estimate (borehole function,
      d = 8: error stuck at 36 of a range of 300, with the interpolation gain 0.005 at the same 30 000 points; estimate /
      true maximum error: median 0.015 vs. 2.7).
    - Tolerance with the interpolation gain = estimated maximum error of `interpolate` (mostly 0.5–20 times the true one, median 3–5; grows
      with d: up to 44 times at d = 100).
    - Equidistant nodes: where the interpolant diverges (Runge), the interpolation gain follows the divergence. Not made for
      `interpolateLinear` (its own interpolant; the same weights with hat functions would give its increments).
    - `maxEvaluations` counts **requested** points (Σ nGP of the added TGs), not real evaluations:
      with a cache the real ones are ≈ 35–55 % of it. A per-call budget below the points of the
      best MI's candidates adds nothing (stop `MaxEvaluations`, `addedTensorGrids == 0`): the
      root's bulk at d = 100 (CC, doubling, offset 1) requests 5 · d points; the examples use
      20 000 per call.
    - The first call of a gain indicator on a grid it has not seen (e.g. a complete grid) computes
      Q_ℓ of the whole closure (also c = 0 MIs); later calls compute only new MIs.
    - After an exception (of f, the indicator or the node generation) the indicator stays usable
      (its kept values are valid; the failed batch is not stored), the grid may only be destroyed.
    - Python (WP-107, `python-bindings.md`): the four built-ins, criteria, statistics, the closure
      types and the regular strategy are bound; a Python callable that raises ends the call with
      its exception (the binding throws a C++ exception after recording it); no Python indicators
      (D2), context / batch not bound. WP-108: vector functions, the built-in norms (no norms from
      Python callables).
    - Vector-valued functions (WP-108; examples `vector_func_dimension_adaptive_quadrature.{cpp,py}`):
      one evaluation serves all m outputs (`CachedVectorSourceFunc` + new points recommended as for
      scalar f). The default max norm judges every output at the scale of the largest: a small
      output (e.g. 1e-4 of the largest) gets only an absolute accuracy of relTol · ‖e_root‖.
      A unit weight vector reproduces the scalar run of one output.
      Ranking and tolerance norm are independent (indicator setter vs. criteria field).
    - Outputs of very different magnitudes (WP-129; `results/WP-129/{options,decisions}.md`): `const VectorNorm norm =
      relativeMaxNorm(estimateOutputMagnitudes(f, domain))` in **both** places (opt-in; engine and indicators unchanged).
      Example of WP-108: worst relative error 3.4e-6 → 2.5e-7 (10 801 → 13 521 evaluations).
      - Only the stop: the ranking keeps refining for the largest output (39 k instead of 23 k evaluations); only the
        ranking: may stop too early.
      - Magnitude = max |f_k| at 64 fixed pseudo-random points (those of the interpolation gain): depends only on f and the domain,
        so values stay comparable across calls. Rejected references: the root's contribution (≈ 0 by round-off at the center → the
        budget goes into that output, the others get worse than with the default norm) and the current |Q_k| (integral ≈ 0;
        depends on the history).
      - `absTolerance` t = relative accuracy t of every output (quadrature: t · volume). `relTolerance` stays relative to the root's
        contribution: stricter if f is small there.
      - Magnitude 0 (output exactly 0 at all points) → scale of the largest output. An output of pure round-off (≈ 1e-17) is *not*
        recognized (a tiny magnitude may just be another unit): it takes the whole budget and the other outputs get worse than with
        the default norm (d = 6: quadrature 8e-6 → 9e-5, interpolation 4e-3 → 3e-1). Set its magnitude to 0.
      - Alternative without new evaluations: a first call with a small budget and no tolerance, then
        `relativeMaxNorm(gain.getIntegral())` on the same grid and indicator (not for integrals ≈ 0).
    - Increments near round-off: with large budgets the deep increments reach |Δ_ℓ Q| ≈ 1e-16 · |Q|
      (cancellation of Q values of similar size); their ranking is then round-off. Runs that differ
      only in the last bits of Q (e.g. scalar vs. vector kernel, other compilers) may then pick
      other MIs; runs stopped by a tolerance well above round-off agree (WP-108 tests).

## Design rationale (thesis §5)

- **Two domains**: weights and interpolation math live on [0,1]^d. The user domain Ω = ∏[a_k, b_k]
  enters (1) in the domain nodes (`getDomainNodes()` = `tools::mapToDomain(u, a_k, b_k−a_k)` =
  `std::fma` of the unit nodes of `getUnitNodes()`, bitwise the evaluated points; on [0, 1] the
  same line; weights, basis values and interpolation cells are computed from the unit nodes) and (2) as the
  factor |Ω| of quadrature results. `SourceFunc` + `SGCoreAttributes::setDomain()` handle it.
- **Node generation**: a node family receives the number of *inner* nodes (delta nodes: the counts
  of the pair of node sets, WP-91); the node-table generation
  (from the `SGCoreAttributes`) appends
  boundary nodes per `boundaryLevelOffset`. Level → count (`GrowthFunction`) and node positions are
  independent abstractions.
- **On-demand assembly**: tensor grids store only 1D node lists (O(d·n) instead of O(n^d); since
  WP-18 shared by all tensor grids of a sparse grid); d-dim
  points are assembled on demand (`getGridPoints(DataMatrix&)`, iterators). Main memory advantage over
  other frameworks.
- **Global interpolation**: barycentric formula of the 2nd kind per dimension. On a tensor grid
  (`SparseGrid`, WP-06) the interpolant is Σ_p Π_k L_{k,p_k}(x_k) f(p) with the 1D basis values
  (`InterpolationMethodBase::basisValues`, once per tensor grid and dimension), summed by the quadrature
  row loop (`weighted_sum::sumOverRows`, shared with the quadrature; basis values in place of the
  quadrature weights). The DSG overload
  combines the basis values across tensor grids (global weights, WP-45). Barycentric weights: both
  Chebyshev families in closed form (O(n), accurate to round-off for any n; WP-139b1), equidistant
  nodes generic in log space (O(n²), round-off growing with n); computed once per node set and grid
  (`NodeWeightTable`, kept in the grid's cross-call cache by default). The global
  `BarycentricWeightCache` of WP-07 was removed. Kernel: w_i/(x − x_i) times the inverse of their
  sum; a point on a node (`nearlyEqual`) gives the unit vector, n ≤ 2 the linear interpolant.
- **Quadrature rules** per dimension by node type and parity, each for the node set with and
  without the boundary nodes (one rule class per family since WP-139b1, distinction inside; the
  formulas are functions `tools::quadrature::gen…Weights`):
  equidistant odd → composite Simpson, even → trapezoidal. Without boundary nodes (levels below an
  offset ≥ 2; WP-84, owner 2026-12-02: composite, i.e. ∫ of the piecewise interpolant like the
  closed rules, not open Newton–Cotes, whose Σ|w| is 1.1e3 at n = 15 and 3e7 at n = 31) Simpson
  keeps the panels [2ih, 2(i+1)h] and extends the quadratic through the 3 nearest nodes to the end
  panels: h/3·(7, −1, 5, 2, 4, …, 5, −1, 7), exact for cubics, Σ|w| = 1 + 4h/3 (n = 3: Milne);
  the panel boundaries nest across levels and across the offset, so the CT stays exact on the
  rules' spaces. Trapezoidal without boundary: linear end extension, h·(2, ½, 1, …, 1, ½, 2).
  Neither equi rule is ∫ of `interpolate` (global polynomial) for n ≥ 5, with or without boundary.
  Chebyshev 2nd kind → Clenshaw–Curtis with boundary nodes (`genClenshawCurtisWeights`),
  Fejér 2 without (`genFejerSecondWeights`; (interpolatory, positive; = the CC weights of
  n + 2 nodes minus a closed-form alternating correction, WP-84)). Both get the CC weights from
  `tools::quadrature::genClenshawCurtisWeights` (`tools/operators/quadrature/quadrature_rules/`;
  `…FFT` / `…Naive` for the tests). Clenshaw-Curtis: Waldvogel's method as one real FFT
  of length n − 1 with `USE_EIGEN` / `USE_ARMADILLO`, else O(n²) direct sums over a table of
  exactly reduced cosines, compensated, as accurate as the FFT (≤ 3 eps / m; the former Chebyshev
  cosine recurrence reached 1.4e4 eps / m at m = 2048); the tests check the weights against a
  long double evaluation of the closed form, not bitwise); Chebyshev 1st kind → `genFejerFirstWeights`
  (WP-83; `includeBoundary`): without boundary nodes Fejér's first rule
  (positive, exact to degree n − 1), with them the interpolatory rule on {0, n − 2 cheb1 nodes, 1}
  = Fejér's weights of the inner nodes + a closed-form correction (owner 2026-11-22: interpolatory,
  i.e. ∫ of the interpolant; endpoint weights −O(1/m²), inner weights positive, Σ|w| = 1 + O(1/m²)).
  Fejér's sums are a length-n DFT, computed by Bluestein's algorithm (3 complex FFTs of the next
  power of two; n = 2^{ℓ+1} − 1 is often prime-heavy, e.g. 131071 prime), else O(n²) direct sums.
  Result × |Ω|. Since WP-139b1 the weight tables obtain a row's rule when they compute the row
  (inside the region, through `ParallelExceptionCapture`): a family without a rule throws a
  catchable exception (WP-83 had moved it before the region; before WP-83, cheb1 called
  `std::terminate` from inside the OpenMP region); a kept table keeps the failed row uncomputed.
- **Exceptions in parallel regions** (WP-85): an exception that leaves an OpenMP region calls
  `std::terminate`. Every operator region runs its work items through
  `tools::parallel::ParallelExceptionCapture` ([tools/parallel/](../src/sgpp/combigrid/tools/parallel/)), all but the DSG linear
  interpolation through the shared loop `tools::parallel::forEachWithScratch` (WP-139d: region, scratch per thread, optional first
  pass (weight-table rows, basis values), `schedule(dynamic) nowait` in index order, rethrow):
  `run(body)` per tensor grid (SG / DSG quadrature, SG global and linear interpolation, DSG global
  interpolation), per weight-table row (`NodeWeightTable::computeAllRows(exceptions)`), per basis
  row (DSG global interpolation) and per chunk (DSG linear interpolation; also on its serial path,
  which shares the loop); per-thread scratch via `construct<T>(…)` (`std::optional`, empty if it
  threw). The first exception (in time) is captured (`std::exception_ptr`), later work items skip
  (one relaxed atomic load each), every thread still reaches every worksharing construct, and the
  caller rethrows after the region (`rethrowIfFailed`), unchanged (type, message). Sources: user
  `SourceFunc::evaluate` / vector `evaluate`, user `NodeFamilyBase::getInterpolationMethod` (called
  serially before the region, throws directly), user `InterpolationMethodBase::basisValues` /
  `genWeights` and user `QuadRuleBase::genWeights` (weight tables; threads waiting for a failing row
  get its exception, the row stays uncomputed), `bad_alloc`. With one throwing work item, the
  same exception arrives at every thread count; with several, which one arrives first may depend
  on the threads. No `try` inside hot loops (per work item; the non-throwing path costs nothing).
  Index builds of the DSG operators (`DSG*Index`, cross-call data) are serial and throw directly;
  the cache stores nothing of a failed build, and the weight-table rows a failed call did not
  finish stay unpublished (`call_once` retries them), so a failed call leaves no partial operator
  data and the next call gives the result of a clean call. A failed call skips
  `finishOperatorCall` of its source function (as before for exceptions outside the regions); the
  source-function cache stores only values of evaluations that returned. Python callables never
  throw into the operators (the bindings store the Python exception and re-raise after the call).
  The DSG linear interpolation's transforms (no allocation, no user code) are not wrapped. Generation
  (CT coefficients, node cache, MI-set helpers) is outside WP-85's scope.

## Vocabulary

| Concept | Code | Notes |
|---|---|---|
| level multi-index | `LvlMI` = `MI<LvlType>` | 0-based; `|ℓ|₁` = 1-norm |
| grid-point multi-index | `GPMI` = `MI<GPCntType>` | position within a tensor grid |
| downwards-closed set | `MIDownwardsClosure` (any list: `LvlMIVec`, check `LvlMIVec::isDownwardsClosed`) | all component-wise predecessors present |
| Pareto maximum | `MIDownwardsClosure::isMaximal(idx)` (of the closure of a list) | no other MI ≥ it component-wise |
| CT coefficient | `CTCoeffType` = `int` | can be negative; `TensorGridCTData::coefficient` |
| boundary level offset | `setBoundaryLevelOffset(k)` | boundary nodes in dim j only if ℓ[j] ≥ k; 0 = always |

Integer types (`LvlType`, `GPCntType`, `CTCoeffType`) are `unsigned int` / `int` in
[type_defs.hpp](../src/sgpp/combigrid/type_defs.hpp); widen for higher levels / dimensions.

## Base-module dependencies

`combigrid/SConscript` declares only `sgppbase`. Used: `base::DataVector` (points, node lists),
`base::DataMatrix` (`TensorGrid::getGridPoints`), `base::not_implemented_exception`; tests also use
`base::RandomNumberGenerator` (deterministic fuzz tests). None of base's hierarchical grid / basis /
operation machinery.

## Known limitations (future work, thesis §8)

- **Dimension-adaptive refinement**: engine + `refine` (WP-105; both grid types since WP-109), the built-in
  quadrature indicators (WP-106) and their Python bindings (WP-107; built-ins only, no Python
  subclasses of `DimAdaptRefIndicator`) exist; scalar and vector-valued functions (WP-108; norms
  over the outputs: built-ins only from Python, no per-output automatic scaling),
  an indicator for the global interpolation (WP-110), none for `interpolateLinear`. Doubling growth: refining one dimension deeply needs node lines
  of 2^(ℓ+1) nodes — bound such runs with `maxLevel`.
- **Vector-valued source functions in Python** (WP-29d): `VectorSourceFunc` and the
  `DataVector`-returning overloads of all three operators are bound, for `SparseGrid` and
  `DeltasSparseGrid` (WP-50); the `std::span` overloads are C++ only. Python callables run
  serially under the GIL; a vector callable needs one call per grid point for all m outputs.
- **Source-function caching** (WP-26, WP-28, WP-27): policy "always" (`CachedSourceFunc`; "none"
  = plain `SourceFunc`) in memory or with a temporary / persistent LMDB file, or adaptive
  (`CachePolicy::Adaptive`: None / MemoryOnly / TemporaryStorage from measured costs; not the
  default; never persistent; decisions are myopic: a function at hit rate 0 in the current
  operator (DSG quadrature) is switched off even if later calls would reuse its values). Unavailable (constructors throw) without Boost ≥ 1.81 +
  xxHash ≥ 0.8 (storage policies: also LMDB). Disk writes cost µs per new point and are
  serialized (one LMDB writer), so files pay only for expensive functions. Without a cache,
  shared points are re-evaluated across tensor grids and operator calls. Python misses still run
  serially under the GIL.
- **Reduced representation**: `SparseGrid` operators process full tensor grids, so shared points are
  evaluated repeatedly (Tasmanian / SGMK win at d ≳ 7 for this reason); the DSG quadrature and
  global interpolation evaluate every point once per call, the DSG linear interpolation every
  distinct corner once per call (nested nodes only).
- One global `boundaryLevelOffset` for all dimensions; no Leja nodes.
- `USE_DAKOTA` is declared combigrid-only in SConstruct but unused in `combigrid/src/` (dormant).

## Thesis

Markdown conversion in [bachelor-thesis/](bachelor-thesis/) (read-only; its
[README.md](bachelor-thesis/README.md) has a "what to read for which task" table). It predates
refactors; known discrepancies (code is truth): `setBoundaryUsage()` → `setBoundaryLevelOffset(LvlType)`;
`MIVecSGGenInstr` takes `const LvlMIVec&` (not `shared_ptr`); `NodeGenFunc` / `get*NodeGenFunc()` / `setNodeGenFunc` / `sg_gen_instruction.hpp` are
`NodeFamily` (a value) / `XNodes()` / `setNodeFamily` / `sparse_grid_generation_instruction.hpp` (WP-88).
