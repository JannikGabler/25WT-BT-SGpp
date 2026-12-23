# CLAUDE.md — Working on the SG++ /combigrid/ module

Scope: editing, building and testing the Combination Technique (CT) module in [combigrid/](combigrid/).
Other SG++ modules, bindings and framework internals matter only insofar as they affect `combigrid/`.

Read on demand:

| Topic | File |
|---|---|
| Directory layout, key classes (grids, operators, caches, node cache, MI sets, refinement), design rationale, vocabulary, base dependencies, known limitations, thesis discrepancies | [combigrid/claude/module-reference.md](combigrid/claude/module-reference.md) |
| SCons internals, flag sources, optional deps (Eigen/Armadillo/Dakota), test options, CI matrix | [combigrid/claude/build-and-ci.md](combigrid/claude/build-and-ci.md) |
| Python bindings (pysgpp) | [combigrid/claude/python-bindings.md](combigrid/claude/python-bindings.md) |
| Thesis (math, proofs, algorithms, benchmarks) | [combigrid/claude/bachelor-thesis/README.md](combigrid/claude/bachelor-thesis/README.md) |
| Development phase (`combigrid/perf/`) | §8 |

---

## 1. Overview

SG++ is a C++ HPC framework for **sparse grids** ([README.md](README.md)). This module implements the
**dimensionally-adaptive sparse-grid combination technique**: `f ≈ Σ_ℓ c_ℓ · f_ℓ`, `f_ℓ` on the
(anisotropic) full tensor grid of level multi-index `ℓ`, CT coefficient `c_ℓ ∈ ℤ`. Only [base/](base/)
is a dependency (`DataVector`, `DataMatrix`, exceptions).

- Level multi-indices `ℓ ∈ ℕ^d` are **0-based**; nodes per dimension from `Lvl2GPCntFunc`
  (`doublingLvl2GPCntFunction`: 2^{ℓ+1}−1 inner nodes).
- **Complete sparse grid** (max level L): ℓ kept iff `L−(d−1) ≤ |ℓ|₁ ≤ L`, coefficient
  `(−1)^{L−|ℓ|₁} · C(d−1, L−|ℓ|₁)`.
- **Downwards-closed** MI set: every component-wise predecessor of a member is a member.
- The CT is **exact** on the span of the hierarchical increments of its tensor grids (thesis §2.4).

## 2. Module essentials

Pipeline: generation instruction (`CompleteSGGenInstr(maxLvl, nDim)`, or `MIVecSGGenInstr(miVec)` for
custom / adaptive MI sets; always closed) → grid → operators `interpolate`, `interpolateLinear`,
`quadrature`. Everything public is also in Python (§7). Details of everything below: module
reference.

- **Grids** (`SparseGridBase`, struct of arrays): the whole downwards closure with coefficients as a
  `CTCoeffMIClosure` (`getCTCoeffMIClosure()`), a `misc::SGNodeHandler` (per (dim, level) a span into
  a shared 1D node line) and a copy of the instruction's `SGCoreAttributes` (domain, node families,
  count functions, boundary offset, coefficient strategy (C++ only); `getCoreAttributes()`).
  `SparseGrid` = standard CT; `DeltasSparseGrid` (nested nodes only) has own operator overloads that
  evaluate every grid point / distinct corner once per call (thread-count independent). Accessors (`nTG()`, `getTensorGridMIs()`
  → `LvlMIVecView`, `getCoefficients()`, ranges) take an optional `TGSelection {NonZeroCoeff, All}`
  (default SG `NonZeroCoeff`, DSG `All`). Tensor grid i = view `TensorGridCTDataView {mi,
  coefficient, tensorGrid}`: `getDomainTensorGrid(i)` / `getUnitTensorGrid(i)`, ranges
  `domainTensorGrids()` / `unitTensorGrids()` (no default iteration); `toTensorGridCTData()` copies
  (sharing the node lines).
- **Nodes**: weights, basis values and interpolation cells live on [0,1]^d (`getUnitNodes(dim, lvl)`);
  f is evaluated at `getDomainNodes(dim, lvl)` (via `tools::mapToDomain`, bitwise the points of all
  operators). `NodeCache` (default `getGlobalNodeCache()`, process-wide, never destroyed; grids
  take a `NodeCache&`) hands out shared, lazily generated `NodeLine`s keyed by `NodeLineKey`
  (family, inner count, coarser inner count (> 0: delta line), interval); `clear()` keeps lines in
  use valid. `clearGlobalCaches()` clears all process-wide data caches (today the node cache). New
  global caches are instances of the internal template `misc::SharedCache` (module reference).
- **Node families** are values: `NodeFamily` = `SharedObject<NodeFamilyBase>` (handle owning an immutable object; implicit
  from any derived object: `setNodeFamily(ClenshawCurtisNodes())`). Built-ins: `EquidistantNodes`,
  `FirstTypeChebyshevNodes`, `SecondTypeChebyshevNodes` (alias `ClenshawCurtisNodes`). `==` uses
  `NodeFamilyBase::operator==` (pure virtual: every custom family defines it); built-ins by exact class. Lines, node sets,
  tables and grids own their family. Delta generators take counts (`genDeltaNodes*(n, m, …)`; span and out-of-place overloads only).
- **Rules / methods** (C++ only for custom ones): `NodeFamilyBase::getQuadRule()` / `getInterpolationMethod()`
  (no arguments, valid for every node set of the family; built-ins return copies of one static handle)
  return a `QuadRule` / `InterpolationMethod` = `SharedObject<QuadRuleBase / InterpolationMethodBase>`
  (immutable object used as a value). Both compute `genWeights(const NodeSet&, out)` (a `NodeSet` =
  family, inner count, boundary choice; `nodes()` fetches the line only on request); methods add
  `basisValues(x, nodes, weights, out)`. Built-ins: one rule per family (`EquidistantQuadRule`,
  `SecondTypeChebyshevQuadRule`, `FirstTypeChebyshevQuadRule`; formulas in
  `tools/operators/quadrature/quadrature_rules/`), `global_interpolation::BarycentricFormula` (default,
  generic O(n²) weights; equi) + closed-form subclasses for both Chebyshev families. Operators keep the
  weights per distinct node set in a `misc::NodeWeightTable` (see cross-call cache); no global weight
  cache. Per call: options' `rule` (quadrature) / `method` (`interpolate`), C++ only: a `DimOverrides<QuadRule / InterpolationMethod>`
  = one for all dimensions (`options.rule = MyRule()`) or a list per dimension (`{MyRule(), std::nullopt}`; `nullopt` = the
  family's; wrong length throws); the weights are built for the call and never kept (nor is the kept data of the families used).
- **Textbook operators** `textbookQuadrature` / `textbookInterpolate` / `textbookInterpolateLinear`
  (`SparseGrid` only, [operators/textbook/](combigrid/src/sgpp/combigrid/operators/textbook/)): naive
  serial reference versions and test oracles (same results within round-off, same evaluation
  points); not for production.
- **Source functions**: `SourceFunc`, `VectorSourceFunc` (f: Ω → ℝ^m). Caching: `CachedSourceFunc` /
  `CachedVectorSourceFunc` on a shared `SourceFuncCache` (policies `MemoryOnly` (default),
  `TemporaryStorage` / `PersistentStorage` (LMDB), `Adaptive`); needs Boost ≥ 1.81 + xxHash ≥ 0.8
  (+ LMDB for storage), else the constructors throw `base::dependency_exception`.
- **Cross-call operator data cache** (`SparseGridBase`): per-grid operator data kept across calls,
  switched by the options' `useCrossCallOperatorDataCache` (last, defaulted argument; on for the
  three DSG operators and SG `interpolate` (its `NodeWeightTable` of method weights), off for SG
  `quadrature`; SG `interpolateLinear` keeps nothing);
  `clearCrossCallOperatorDataCache()`, `getCrossCallOperatorDataCacheEntries()` / `…Bytes()`.
- **MI sets**: `MIDownwardsClosure` (closure, lookups, maxima, `sameSet`), `CTCoeffMIClosure` (+
  coefficients of a `CTCoeffStrategy`, default `RegularCTCoeffStrategy`); MI parameters are
  `std::span<const LvlType>`, returned views `LvlMIView`.
- **Dimension-adaptive refinement**: `refine(indicator, criteria)` (pure virtual in
  `SparseGridBase`, overridden by both grid types) grows the grid in place (Gerstner–Griebel, bulk
  marking) → `DimAdaptRefStatistics`. Indicators see regular tensor grids on both types (a DSG hands
  the engine call-local regular nodes), so SG and DSG grow the same set with the same statistics;
  budgets count regular points. Built-in indicators (larger = refine
  first): `DimAdaptRefQuadGainIndicator(f)` (f scalar or `VectorSourceFunc` (m outputs): error
  contributions |Δ_ℓ Q_k| per output, ranking = their norm (`setOutputNorm`, default max),
  `getIntegral()` → `DataVector` of m values, also m = 1), `DimAdaptRefNewPointsIndicator`
  (1 / new points = cache misses), `DimAdaptRefTGPointCountIndicator` (1 / points),
  `DimAdaptRefCompositeProductIndicator(first, second)`; recommended: gain(cached f) × new points.
  Norms: `VectorNorm` (`type_defs.hpp`, `std::function` over a vector of values; built-ins
  `maxNorm` / `sumNorm` / `euclideanNorm` / `weightedMaxNorm` (of absolute values) in
  `functions/norms/default_norms.hpp`; a single non-negative value is returned bitwise unchanged).
  `DimAdaptRefCriteria`: tolerances (‖η‖ ≤ max(rel · ‖root's contributions‖, abs), ‖·‖ =
  `outputNorm`, default max), per-call budgets (`maxTensorGrids`, `maxEvaluations` = requested
  points, `maxSeconds`;
  never exceeded), `maxLevel`, bulk (`bulkThreshold`, `maxBulk`; 0 = 4 × threads, set it for
  thread-count-independent results); at least one bounding criterion. Repeated calls (also with
  another indicator) equal a grid built from the same MI set. Custom indicators: C++ only (subclass
  `DimAdaptRefIndicator`; context / batch via `dim_adapt_ref_indicator.hpp`, not in the umbrella
  header). The engine (`tools::dim_adapt_ref::DimAdaptRefEngine`) is grid-type independent.

```cpp
CompleteSGGenInstr genInstr(/*maxLvl=*/10, /*nDim=*/3);
genInstr.setDomain({0, 1});
genInstr.setNodeFamily(ClenshawCurtisNodes());
genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
genInstr.setBoundaryLevelOffset(0);
const SparseGrid sg(genInstr);
const double val = interpolate(SourceFunc(myFunc), point, sg);
```

Examples: [combigrid/examples/c++/](combigrid/examples/c++/). Umbrella header
[combigrid/src/sgpp_combigrid.hpp](combigrid/src/sgpp_combigrid.hpp) = exactly the public API (Python-bound,
except the interfaces of custom rules / methods: `NodeSet`, `QuadRuleBase`, `InterpolationMethodBase`,
`SharedObject`); internal helpers are included directly. Parallelism thresholds:
[constants.hpp](combigrid/src/sgpp/combigrid/constants.hpp); integer types:
[type_defs.hpp](combigrid/src/sgpp/combigrid/type_defs.hpp).

---

## 3. Build

SCons, combigrid only. Wrapper scripts in the repo root:
- [compileDebug.sh](compileDebug.sh): `scons -j16 SG_ALL=0 SG_BASE=1 SG_COMBIGRID=1 OPT=0` — **default**
  (asserts enabled).
- [compileNormal.sh](compileNormal.sh): `OPT=1 ARCH=avx2 USE_EIGEN=1 USE_ARMADILLO=1` + `-march=native
  -flto=auto` in `CPPFLAGS` / `LINKFLAGS` — for anything runtime-relevant.
- [compileASan.sh](compileASan.sh): debug + `-fsanitize=address -fno-omit-frame-pointer`.

`VERBOSE=1` shows commands, `-c` cleans, `scons -h` lists all variables. `SG_ALL=0` needs both
`SG_BASE=1` and `SG_COMBIGRID=1`. Libraries land in [lib/](lib/); run binaries with
`export LD_LIBRARY_PATH=<repo>/lib:$LD_LIBRARY_PATH`.

**Performance configuration** (judged; benchmarks must use it; = `perf.py build normal`):
`compileNormal.sh` = `-O3 -DNDEBUG`, GCC `-fno-semantic-interposition` (from `OPT=1`; inlining of
exported functions despite `-fPIC`), LTO, `-march=native`, Eigen + Armadillo, 16 threads. Strict
aliasing is on (only the SWIG Java wrapper gets `-fno-strict-aliasing`): no type punning via pointer
casts — use `std::bit_cast` / `memcpy`. `ARCH=avx2` matches the benchmarking machine; optimizations for
it are fine if they cost nothing significant elsewhere.

## 4. Testing

Boost.Test; all of [combigrid/tests/](combigrid/tests/) builds into one executable that SCons runs after
building (`RUN_BOOST_TESTS=0` / `COMPILE_BOOST_TESTS=0` to skip). Re-run:
`./combigrid/tests/test_combigrid_boost --log_level=test_suite` (`--run_test=Suite/Case`,
`--list_content`).

New test: a `*.cpp` in the matching subdirectory (picked up automatically) with
`#define BOOST_TEST_DYN_LINK`, `#include <boost/test/unit_test.hpp>`, `BOOST_AUTO_TEST_SUITE` /
`BOOST_AUTO_TEST_CASE`, the copyright banner; **no** `BOOST_TEST_MODULE` (in
[test_base.cpp](combigrid/tests/test_base.cpp)).

**Portability**: tests must pass on every machine, architecture, compiler and build option (flags,
optional libraries) and should test in every environment; scope or method may adapt (e.g. larger sizes
only with an FFT backend). Exception: functionality that itself depends on a library or flag — then
every branch of the case distinction (e.g. with / without the library) is tested.

---

## 5. Conventions

- **New files** under the matching subdirectory of
  [combigrid/src/sgpp/combigrid/](combigrid/src/sgpp/combigrid/) (picked up automatically); public API
  headers go into the umbrella header (required for Python).
- **Internal helpers** (guideline): single caller, small, not worth exposing → anonymous namespace in
  the caller's `.cpp`. Otherwise its own files under [tools/](combigrid/src/sgpp/combigrid/tools/)
  (operator internals per operator, e.g.
  [tools/operators/quadrature/](combigrid/src/sgpp/combigrid/tools/operators/quadrature/)) or
  `miscellaneous/`, or a class member of suitable visibility.
- **C++23** (no older standards needed), `#pragma once`.
- **Namespaces**: `sgpp::combigrid` (public), `::tools` (`tools/`), `::misc` (`miscellaneous/`),
  `::constants`, per-operator namespaces for internals (e.g. `tools::quadrature`), topic
  sub-namespaces for directories under `tools/` (e.g. `tools::numerics`), anonymous namespaces for
  TU-local helpers. No `using namespace` in headers.
- **Copyright banner** — every `.cpp` / `.hpp` starts with exactly:
  ```
  // Copyright (C) 2008-today The SG++ project
  // This file is part of the SG++ project. For conditions of distribution and
  // use, please see the copyright notice provided with SG++ or at
  // sgpp.sparsegrids.org
  ```
- **Includes**: angle brackets + absolute paths only (`#include <sgpp/combigrid/...>`); enforced.
- **Formatting**: `.clang-format` (Google, `ColumnLimit: 100`, `IncludeBlocks: Preserve`);
  `clang-format -i <file>`. cpplint runs in the build (line length 100).
- **Doxygen**: Javadoc blocks (`/** */`, `@brief`, `@param`, `@return`, `@note`, `@f$…@f$`) for public
  API; new files get `@file` + `@brief`.
- **Comments stay general** (sources, tests, benchmarks, `.i`, examples): written for every SG++
  reader; optimization reasoning / measurements welcome but self-contained (what was compared, on
  what, outcome); no WP- / RP- ids, owner decisions, session / summary / `perf/results/` references
  or dates — those belong in `combigrid/perf/` and `combigrid/claude/`.
- **Naming**: `PascalCase` types, `camelCase` functions / members (or trailing `_`),
  `SCREAMING_SNAKE_CASE` constexpr constants, `snake_case` files.
- **Declarations / definitions** (guideline): documented declaration in the header, definition in the
  `.cpp` (comments explain complex parts, not a copy of the docs); header-inline only where measurably
  faster even with LTO.
- **One type per file**: no multiple or nested structs / classes in one file.
- **Renames / moves** of tracked files with `git mv` (not delete + create); change content afterwards.
- **Methods > 30 lines** get decomposed (rare exceptions for optimization).
- **Extending existing code** (guideline): prefer adjusting existing code over adding code on top
  whenever the new code would make the old one obsolete.
- **Errors**: `assert` for internal invariants; otherwise throw an exception.
- **Parallelism**: OpenMP in the operator drivers and internally (gated by `constants.hpp`).
- **Reproducibility** (guideline, nice-to-have): results bitwise independent of thread count / timing.
  Suggest it where easy or important; document where it does not hold.

## 6. Gotchas

Grids, MI sets, nodes:
- `MIVecSGGenInstr` owns the closure of its input (`explicit` ctors from a `LvlMIVec`, closed once,
  or an `MIDownwardsClosure`). Grids copy only the instruction's `SGCoreAttributes` and depend on
  neither afterwards.
- `NodeFamilyBase::operator==` of a custom family must compare its class and every parameter: equal families share lines and
  weights, a forgotten parameter gives silently wrong nodes. No `= default` (recursion). Compare handles or base references
  (two objects of one derived class: C++20 ambiguity warning). A class derived from a built-in family equals only itself unless
  it overrides the operator (then: no shared lines, unequal core attributes, lines of every object kept until `clear()`), and
  inherits delta nodes, rule and method. The cache's hash ignores the family: lookups are linear in the number of cached
  families with the same counts (sweeps over hundreds of parameters: `clearGlobalCaches()` now and then). `cond ?
  ClenshawCurtisNodes() : EquidistantNodes()` needs an explicit `NodeFamily(…)` on one side.
- Copying a handle counts references on a counter shared by all grids with the family: no copies per (dim, level) pair or in
  parallel loops (pass `const NodeFamily&`; `setUnitLineKey` reuses a key).
- Ask the core attributes (`includesBoundary(dim, lvl)`, `nNodes(dim, lvl)`), do not compare with the offset yourself.
- Rules and methods compute weights from a `NodeSet` and store nothing; a rule / method that derives
  its weights from the counts (all built-ins except the generic barycentric formula) gives silently
  wrong results for other nodes. Weights are computed only through `genWeights` (`NodeSet` can be a
  cache key later). Fetch handles outside hot loops (operators: once per call, `methodsOfFamilies`).
- `setBoundaryLevelOffset(k)`: boundary nodes in dimension j only if ℓ[j] ≥ k (0 = always).
- Both grid types store the whole closure (also c = 0 MIs); they differ in nodes (regular / delta)
  and default `TGSelection` (what `nTG()`, ranges, `getTensorGridMIs()`, `getCoefficients()` and the
  operators cover). The closure owns the coefficients (strategies only compute them; lazy ones at the
  next read, thread-safe) and builds its hash index lazily (thread-safe) at the first lookup /
  refinement. `closure[i]` = (MI, coefficient); `closure.getMI(i)` never computes coefficients.
- **Tensor-grid order**: every TG change sorts into one canonical order
  (`CTCoeffMIClosure::sortLargestFirst`) = the operators' processing order: c ≠ 0 first, then c = 0;
  each part: TGs with ≥ part total/4096 points by decreasing point count, the rest by |ℓ|₁, then
  lexicographically (dim 0 most significant). Index i = position in that order (same TG in both
  selections), not the caller's order, not stable across refinement. Same MI set → same sequence;
  `operator==` compares closures as sequences. Results do not depend on the input order (DSG
  `interpolate`: round-off differences until it gets the compensated combination).
- **New grid types**: a protected `(const SGCoreAttributes&, NodeCache&)` constructor passes a
  `misc::SGNodeHandler(nodeCache, deltaNodes)` and its default `TGSelection` to the base; public
  constructors = that one + `getClosure() = genInstr.genCTCoeffMIClosure();` + a qualified call of its
  own `updateClosureDependentData()`. Every closure change goes through the protected `getClosure()`
  and ends with the protected virtual `updateClosureDependentData()` (cache cleared, node update,
  sort, meta values; overrides call the parent's first; after an exception the grid may only be
  destroyed or updated again). **Pitfall**: pass `static_cast<const SGCoreAttributes&>(genInstr)` to
  the parent — the instruction itself selects the parent's public constructor and builds the grid
  twice (no warning). `SparseGridBase::refine` is pure virtual: a type refines in its own way (keep
  the interface, default argument, invalidation and exception rules) or throws before any change;
  SG and DSG run the engine (SG on its own handler, DSG on call-local regular nodes), then the
  virtual update.
- A custom `NodeCache` must outlive its grids (Python keeps it alive). Views (`TensorGridView`,
  `getUnitNodes` / `getDomainNodes` spans) are valid while the grid lives; a `TensorGrid` copy
  (`toTensorGrid()`) holds line handles and outlives grid and cache.
- Operators get 1D quadrature weights from `NodeFamilyBase::getQuadRule()->genWeights(NodeSet)` (pure
  virtual). Built-in rules distinguish inside: equi Simpson (odd n) /
  trapezoidal (even n), without boundary with extended end panels; CC (= cheb2) Clenshaw–Curtis /
  Fejér 2; cheb1 interpolatory / Fejér 1.
- `misc::NodeWeightTable`: one row per distinct regular node set of a grid (both grid types) and weight function; functions
  passed in (`misc::NodeWeightFuncs`: one for all dimensions or, with a per-call list, others for some), rows computed on first use or by `computeAllRows` (orphaned `omp for nowait`,
  largest first; per-row mutex, a failed row is recomputed by the next request). The refinement's gain indicator keeps one
  across calls and grows it (`extend`: computed rows are taken over, not moved; then `computeAllRowsSerially`). Cross-call keys:
  SG quadrature `"quadrature weights"`, SG interpolation `"interpolation weights"` (same type: the keys
  must differ).

OpenMP:
- Orphaned worksharing (`#pragma omp for` outside the function's own `parallel`) must not run on a
  serial path that skips the operator's region: it would bind to a caller's region.
- Never map work to `omp_get_thread_num()` assuming the requested team size (`num_threads` /
  `omp_get_max_threads()` are requests; inside a caller's region without nesting the team has one
  thread): distribute partitions with a worksharing loop, store results by partition index (e.g.
  `populateMIVec` in `tools/sparse_grid_generation_instructions/complete_sparse_grid_generation.cpp`).
- Never shrink the team (`num_threads(k)` below the default): libgomp ends the surplus pool threads
  and the next full-team region recreates them (≈ +1 ms at 16 t, landing in whatever region follows;
  WP-128). Hand fewer partitions than threads to the full team instead.
- Work gates (`constants.hpp`) only on passes with a fixed, cheap cost per item (generation,
  closures, nodes); loops that call the source function have none (exception: DSG
  `interpolateLinear`, one sum chunk below its gate).
- An exception leaving an OpenMP region calls `std::terminate`: run every work item through
  `tools::parallel::ParallelExceptionCapture` — `run(body)` per TG / row / chunk (never per point),
  per-thread scratch via `construct<T>(…)` (empty `optional` if it threw), `rethrowIfFailed()` after
  the region. Every thread must reach every worksharing construct and barrier (no early `return` /
  `break`). Keep hot loop bodies named functions, not lambdas inside `run` (GCC may stop inlining or
  change FMA contraction; compare `perf_reference` bitwise). Obtain throwing inputs serially before
  the region where possible.

Caches, dependencies:
- Cross-call operator data cache: an operator touches it only with its option on (off = no read, no
  write, no lock); new per-grid data goes through `tools::cross_operator_call::getOperatorData` and
  reports `memoryBytes()`; results must not depend on the option; hold the returned `shared_ptr` for
  the whole call.
- Source-function cache: keys are user-domain bit patterns → every unit → domain mapping uses
  `tools::mapToDomain`; every operator calls its source function's virtual `finishOperatorCall()` once
  at its end; cached functions are passed by reference (slicing does not compile). Pays only for
  functions ≳ 0.3 µs.
- Optional libraries (Boost.Unordered, xxHash, LMDB) are detected only in
  [tools/defines/dependencies_defines.hpp](combigrid/src/sgpp/combigrid/tools/defines/dependencies_defines.hpp);
  public classes stay unconditional and throw without them; public headers include no library header
  (build-and-ci.md).

Refinement:
- `refine` that adds MIs re-sorts the grid: views, ranges, iterators and TG indices become invalid
  (node spans of kept (dim, level) pairs stay valid), the cross-call cache is cleared. A call that adds
  nothing leaves the grid unchanged (`stats.addedTensorGrids`; e.g. `maxEvaluations` below the best
  MI's candidates). Context indices are per call. DSG: the cleared cache includes the quadrature index
  (rebuilt by the next call; `CTCoeffTrie` built from the lexicographic order + common prefixes).
- `refine` works in place: invalid criteria throw before any change; an exception of the indicator,
  its source function, node generation or `bad_alloc` leaves a grid that may only be destroyed or
  assigned again (the indicator stays usable).
- Indicators: values ≥ 0, not NaN (else `runtime_error`), depending only on the MI and its backward
  box (the engine re-asks: cache by content, `misc::dim_adapt_ref::MIRecordMap`); one virtual call per
  batch, never per point; run batches through `tools::dim_adapt_ref::forEachInBatch` (parallel region,
  exception capture). Built-ins hold f and composites their parts **by reference** (must outlive the
  indicator; no slicing of a `CachedSourceFunc`); a composite forwards every hook and calls its parts'
  `adoptCoreAttributes` in `beginRefinement`. Output norms run serially (ranking: after the batch's
  parallel loop; tolerance: engine), are checked like indicator values and must not depend on the
  call history; scalar results must stay bitwise (every built-in returns a single non-negative value
  unchanged).

Misc:
- `.lint` / `.os` / `.gcda` files without a matching source are stale — do not resurrect sources.
- Combigrid is only built in CI's **linux-full** job.
- The thesis predates refactors: never copy its code without checking the API (code wins).
- Not implemented: interpolation indicators (WP-110), vector
  norms from Python callables, dimension-wise boundary offsets, Leja nodes.

## 7. Python bindings (pysgpp)

Read [combigrid/claude/python-bindings.md](combigrid/claude/python-bindings.md) before changing the
bindings or a bound C++ API. Essentials:
- SWIG interface in [combigrid/build/pysgpp/](combigrid/build/pysgpp/) (`combigrid.i`); one flat module
  `pysgpp`, namespaces dropped, names as in C++.
- Build: `scons -j8 OPT=0 SG_ALL=0 SG_BASE=1 SG_COMBIGRID=1 SG_PYTHON=1 COMPILE_BOOST_TESTS=0
  RUN_PYTHON_TESTS=0`, then `export LD_LIBRARY_PATH=<repo>/lib:$LD_LIBRARY_PATH` and
  `PYTHONPATH=<repo>/lib:<repo>/lib/pysgpp:$PYTHONPATH`; verify with
  [combigrid/examples/python/](combigrid/examples/python/).
- **C++ API changes can break the bindings even when C++ build and tests pass**: new internal helpers
  in umbrella-header headers need `%ignore`; methods moved into unwrapped bases (e.g.
  `SparseGridBase`) and types without typemap (`std::unique_ptr`, `std::span`, iterators) need
  `%extend` forwarders. Rebuild with `SG_PYTHON=1` after such changes.
- **Never run clang-format on `.i` files** (also not format-on-save): SWIG then fails with
  `Unknown SWIG preprocessor directive`.
- Node families (`Functions.i`): `pysgpp.ClenshawCurtisNodes()`; converted implicitly as a single argument, but lists need
  `NodeFamily(…)` elements (`setNodeFamilies([NodeFamily(EquidistantNodes()), …])`).
- Refinement / closures (`DimensionAdaptiveRefinement.i`, `MIClosure.i`): `refine` on both grids
  (`%extend` forwarder + `%exception` in `COMBIGRID_SPARSE_GRID_BASE_METHODS`) with the four built-ins (proxies keep f / parts alive; no Python subclasses; the gain's constructor is
  overloaded for `SourceFunc` / `VectorSourceFunc`: `%pythonappend` reads `args[0]`), the built-in
  vector norms (`Norms.i`: opaque `VectorNorm` proxy, no Python callables); closure types and
  `RegularCTCoeffStrategy` with copies instead of views and checked indices. A function evaluating a
  source function held by another object (`refine` via the indicator) needs a handler that finds it
  (indicator registry).
- A raising Python callable: the binding records the exception and throws
  `python::PythonCallableError`; operators / `refine` pass it out of their parallel regions, the
  handlers re-raise it. Forwarders that build Python objects must take the GIL (`swig -threads`) —
  prefer returning wrapped containers (`std::vector` → tuple).

## 8. Development phase

WPs are optimizations, refactorings / clean-ups, features, explorations or re-profilings. Performance is
measured on every code change and must not regress significantly without the owner's consent; only
optimization WPs need a gain. Benchmarks (micro / phase / end-to-end), A/B comparisons, reference check,
protected files and all commands: [combigrid/perf/README.md](combigrid/perf/README.md); status and plan:
[STATUS.md](combigrid/perf/STATUS.md), [PLAN.md](combigrid/perf/PLAN.md). The master session follows the
skill `perf-master`, work sessions follow `perf-work`. Protected files (baseline, reference results,
tolerances, `perf.py`, the e2e / reference benchmarks, pre-existing benchmarks) must not be edited; a
hook blocks it.
