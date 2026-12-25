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

- Level multi-indices `ℓ ∈ ℕ^d` are **0-based**; nodes per dimension from the
  `GrowthFunction` (`DoublingGrowth`: 2^{ℓ+1}−1 inner nodes).
- **Complete sparse grid** (max level L): ℓ kept iff `L−(d−1) ≤ |ℓ|₁ ≤ L`, coefficient
  `(−1)^{L−|ℓ|₁} · C(d−1, L−|ℓ|₁)`.
- **Downwards-closed** MI set: every component-wise predecessor of a member is a member.
- The CT is **exact** on the span of the hierarchical increments of its tensor grids (thesis §2.4).

## 2. Module essentials

Only the overview; read the entry in the [module reference](combigrid/claude/module-reference.md) before changing or relying on
the details of a class.

Pipeline: generation instruction (`CompleteSGGenInstr(maxLvl, nDim)`, or `MIVecSGGenInstr(miVec)` for
custom / adaptive MI sets; always closed) → grid → operators `interpolate`, `interpolateLinear`,
`quadrature`. Everything public is also in Python (§7).

- **Grids** (`SparseGridBase`): `SparseGrid` = standard CT; `DeltasSparseGrid` (nested nodes only; any family × growth that is nested
  on the used levels, else `std::invalid_argument` naming the levels) has own operator overloads that
  evaluate every grid point / distinct corner once per call. Both store the whole downwards closure with coefficients
  (`getCTCoeffMIClosure()`) and a copy of the instruction's `SGCoreAttributes` (domain, node families, growth functions, boundary
  offset, coefficient strategy). Accessors and ranges take an optional `TGSelection {NonZeroCoeff, All}` (default SG `NonZeroCoeff`,
  DSG `All`). Tensor grids are views, always with named coordinates: `getDomainTensorGrid(i)` / `getUnitTensorGrid(i)`, ranges
  `domainTensorGrids()` / `unitTensorGrids()`.
- **Nodes**: weights, basis values and interpolation cells live on [0,1]^d (`getUnitNodes(dim, lvl)`); f is evaluated at
  `getDomainNodes(dim, lvl)`. The 1D `NodeLine`s come from a shared, lazy `NodeCache` (default `getGlobalNodeCache()`; grids take a
  `NodeCache&`); `clearGlobalCaches()` clears all process-wide data caches.
- **Node families, rules, methods**: `NodeFamily`, `QuadRule`, `InterpolationMethod` = `SharedObject<…Base>`, an immutable object used
  as a value, implicit from any derived object (`setNodeFamily(ClenshawCurtisNodes())`); a class without data members has one object
  for all its handles. Built-in families: `EquidistantNodes`,
  `FirstTypeChebyshevNodes`, `SecondTypeChebyshevNodes` (alias `ClenshawCurtisNodes`). A family names its rule and method; both compute
  `genWeights(const NodeSet&, out)` and store nothing. Per call the options' `rule` / `method` override them (`DimOverrides`: one for
  all dimensions or a list per dimension). Custom rules / methods and overrides: C++ only.
- **Growth functions**: `GrowthFunction` = `SharedObject<GrowthFunctionBase>` (`nInnerNodes(lvl)`: without 0 and 1); built-in
  `DoublingGrowth()` (default), `LinearGrowth(first = 1, step = 1)`. No lambdas; custom ones C++ only.
- **Textbook operators** `textbookQuadrature` / `textbookInterpolate` / `textbookInterpolateLinear` (`SparseGrid` only): naive serial
  reference versions and test oracles; not for production.
- **Source functions**: `SourceFunc`, `VectorSourceFunc` (f: Ω → ℝ^m); caching: `CachedSourceFunc` / `CachedVectorSourceFunc` on a shared
  `SourceFuncCache` (in memory by default, optionally LMDB storage or adaptive; optional libraries, see §6).
- **Cross-call operator data cache** (`SparseGridBase`): per-grid operator data kept across calls, switched by the options'
  `useCrossCallOperatorDataCache` (on by default for the DSG operators and SG `interpolate`, off for SG `quadrature`).
- **MI sets**: `MIDownwardsClosure`, `CTCoeffMIClosure` (+ coefficients of a `CTCoeffStrategy` =
  `SharedObject<CTCoeffStrategyBase>`; default `RegularCTCoeffStrategy()`); MI parameters are
  `std::span<const LvlType>`, returned views `LvlMIView`.
- **Dimension-adaptive refinement**: `refine(indicator, criteria)` grows the grid in place (Gerstner–Griebel, bulk marking; SG and DSG
  grow the same set) → `DimAdaptRefStatistics`. Built-in indicators (larger = refine first): `DimAdaptRefQuadGainIndicator(f)`,
  `DimAdaptRefInterpGainIndicator(f[, points])` (for `interpolate`: largest |Δ_ℓ f| over 64 built-in or the given points),
  `DimAdaptRefNewPointsIndicator`, `DimAdaptRefTGPointCountIndicator`, `DimAdaptRefCompositeProductIndicator(first, second)`;
  recommended with a cached f: quadrature gain × new points; interpolation gain alone. `DimAdaptRefCriteria`: tolerances, per-call budgets (never exceeded), `maxLevel`, bulk; at
  least one bounding criterion. Output norms: `VectorNorm`; outputs of very
  different magnitudes: `relativeMaxNorm(estimateOutputMagnitudes(f, domain))`. Custom indicators: C++ only (`dim_adapt_ref_indicator.hpp`).

```cpp
CompleteSGGenInstr genInstr(/*maxLvl=*/10, /*nDim=*/3);
genInstr.setDomain({0, 1});
genInstr.setNodeFamily(ClenshawCurtisNodes());
genInstr.setGrowthFunction(DoublingGrowth());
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

Mistakes that stay unnoticed or crash; the mechanisms behind them are in the module reference.

Grids, MI sets:
- `setBoundaryLevelOffset(k)`: boundary nodes in dimension j only if ℓ[j] ≥ k (0 = always). Ask the core attributes
  (`includesBoundary(dim, lvl)`, `nNodes(dim, lvl)`), do not compare with the offset yourself.
- Both grid types also store c = 0 MIs: what `nTG()`, ranges, `getTensorGridMIs()`, `getCoefficients()` and the operators cover depends
  on the default `TGSelection`. `closure.getMI(i)` never computes (lazy) coefficients, `closure[i]` may.
- **Tensor-grid order**: every TG change sorts into one canonical order (largest first, c ≠ 0 before c = 0) = the operators'
  processing order. Index i = position in that order (same TG in both selections), not the caller's order, not stable across
  refinement. Same MI set → same sequence.
- **`refine` that adds MIs** invalidates views, ranges, iterators and TG indices (node spans of kept (dim, level) pairs stay valid) and
  clears the cross-call cache; a call that adds nothing changes nothing (`stats.addedTensorGrids`). Invalid criteria throw before any
  change; after any other exception the grid may only be destroyed or assigned again (the indicator stays usable).
- **New grid types** (recipe: module reference, "Grid-type structure"): every closure change ends with the protected virtual
  `updateClosureDependentData()` (constructors: qualified call of their own). **Pitfall**: pass
  `static_cast<const SGCoreAttributes&>(genInstr)` to the parent — the instruction itself selects the parent's public constructor
  and builds the grid twice (no warning).

Lifetimes:
- A custom `NodeCache` must outlive its grids. Views (`TensorGridView`, `getUnitNodes` / `getDomainNodes` spans) are valid while the grid
  lives; a `TensorGrid` copy (`toTensorGrid()`) outlives grid and cache.
- Built-in indicators hold f, composites their parts **by reference**: they must outlive the indicator.

Node families, rules, methods:
- `NodeFamilyBase::operator==` of a custom family must compare its class and every parameter: equal families share lines and
  weights, a forgotten parameter gives silently wrong nodes. No `= default` (recursion). An object of a class derived from a
  built-in family equals only itself unless the class overrides the operator, and inherits positions, delta nodes, rule and method.
- Nestedness: `NodeFamilyBase::positionsInFinerSet` / `genDeltaNodes` compare the nodes by default; an override of one has to agree
  with the other (the grid checks the positions only, not the generated delta nodes).
- A rule / method that derives its weights from the counts (all built-ins except the generic barycentric formula) gives silently
  wrong results for other nodes; one override for all dimensions likewise on grids with mixed families.
- Copying a handle counts references on a counter shared by all grids with the object (except classes without data members, i.e. all
  built-ins but `LinearGrowth`): no copies per (dim, level) pair or
  in parallel loops (pass `const NodeFamily&`, `const GrowthFunction&`). Fetch rule / method handles once per call.
- Cache lookups are linear in the number of cached custom families with the same counts (sweeps over hundreds of parameters:
  `clearGlobalCaches()` now and then).

OpenMP:
- Orphaned worksharing (`#pragma omp for` outside the function's own `parallel`) must not run on a
  serial path that skips the operator's region: it would bind to a caller's region.
- Never map work to `omp_get_thread_num()` assuming the requested team size (`num_threads` /
  `omp_get_max_threads()` are requests; inside a caller's region without nesting the team has one
  thread): distribute partitions with a worksharing loop, store results by partition index (e.g.
  `genCompleteSGMIs` in `tools/sparse_grid_generation_instructions/complete_sparse_grid_generation.cpp`).
- Never shrink the team (`num_threads(k)` below the default): libgomp ends the surplus pool threads
  and the next full-team region recreates them (≈ +1 ms at 16 t, landing in whatever region follows;
  WP-128). Hand fewer partitions than threads to the full team instead.
- Work gates (`constants.hpp`) only on passes with a fixed, cheap cost per item (generation,
  closures, nodes); loops that call the source function have none (exception: DSG
  `interpolateLinear`, one sum chunk below its gate).
- Loops over tensor grids / multi-indices with a scratch per thread go through `tools::parallel::forEachWithScratch(n, makeScratch, body[,
  beforeLoop])` (region, scratch, dynamic schedule, exceptions).
- An exception leaving an OpenMP region calls `std::terminate`: in an own region, run every work item through
  `tools::parallel::ParallelExceptionCapture` — `run(body)` per TG / row / chunk (never per point),
  per-thread scratch via `construct<T>(…)` (empty `optional` if it threw), `rethrowIfFailed()` after
  the region. Every thread must reach every worksharing construct and barrier (no early `return` /
  `break`). Keep hot loop bodies named functions, not lambdas inside `run` (GCC may stop inlining or
  change FMA contraction; compare `perf_reference` bitwise). Obtain throwing inputs serially before
  the region where possible.

Caches, dependencies:
- Cross-call operator data cache: an operator touches it only with its option on (off = no read, no write, no lock); new per-grid
  data goes through `tools::cross_operator_call::getOperatorData` and reports `memoryBytes()`; two entries of one type need
  different keys (else one operator gets the other's data); results must not depend on the option; hold the returned `shared_ptr` for
  the whole call.
- Source-function cache: keys are user-domain bit patterns → every unit → domain mapping uses `tools::mapToDomain`; every operator
  calls its source function's virtual `finishOperatorCall()` once at its end; cached functions are passed by reference (slicing does
  not compile). Pays only for functions ≳ 0.3 µs.
- Optional libraries (Boost.Unordered ≥ 1.81, xxHash ≥ 0.8, LMDB) are detected only in
  [tools/defines/dependencies_defines.hpp](combigrid/src/sgpp/combigrid/tools/defines/dependencies_defines.hpp); public classes stay
  unconditional and throw `base::dependency_exception` without them; public headers include no library header (build-and-ci.md).
- New global caches are instances of the internal template `misc::SharedCache`; a generator never queries its own cache (deadlock).

Refinement indicators:
- Values ≥ 0, not NaN (else `runtime_error`), depending only on the MI and its backward box (the engine re-asks: cache by content,
  `misc::dim_adapt_ref::MIRecordMap`), never keyed by context indices (per call). One virtual call per batch, never per point; run
  batches through `tools::parallel::forEachWithScratch`. A composite forwards every hook and calls its parts' `adoptCoreAttributes` in
  `beginRefinement`.
- `maxBulk` = 0 means 4 × threads: set it for thread-count-independent results. `maxEvaluations` counts requested points; below the best
  MI's candidates nothing is added.
- The quadrature gain is not a substitute for interpolation: effects linear or symmetric about the domain's center integrate to 0, are
  never refined and are missing in the error estimate.
- Tolerances (either one stops): `absTolerance` also counts on a grid with only the root, so f ≈ 0 at the center ends the call at once (`minTensorGrids` = 1 for the first
  call); `relTolerance` counts once the root is refined and refers to the root's neighbours if f is 0 there. Integrals that are 0 by symmetry never meet it: set a budget.
- Multi-indices with contribution 0 are refined last: interactions can be missed although a tolerance is reported (check: `bulkThreshold` = 0).
- Output norms must not depend on the call history; scalar results must stay bitwise (a single non-negative value is returned
  unchanged).
- `relativeMaxNorm` belongs in both places, `setOutputNorm` and `criteria.outputNorm`: setting only one wastes evaluations or stops too
  early.

Misc:
- `.lint` / `.os` / `.gcda` files without a matching source are stale — do not resurrect sources.
- Combigrid is only built in CI's **linux-full** job.
- The thesis predates refactors: never copy its code without checking the API (code wins).
- Not implemented: an indicator for `interpolateLinear`, vector norms from Python callables, dimension-wise boundary offsets, Leja nodes.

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
- Node families and growths (`Functions.i`): `pysgpp.ClenshawCurtisNodes()`, `pysgpp.DoublingGrowth()`; converted implicitly as a
  single argument, but lists need `NodeFamily(…)` / `GrowthFunction(…)` elements (`setNodeFamilies([NodeFamily(EquidistantNodes()), …])`).
- Refinement: `refine` on both grids with the five built-in indicators and built-in norms (no Python subclasses, no norms from
  Python callables); closure types return copies instead of views. A function evaluating a source function held by another object
  (`refine` via the indicator) needs a handler that finds it (indicator registry).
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
