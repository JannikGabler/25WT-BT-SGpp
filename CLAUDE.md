# CLAUDE.md — Working on the SG++ /combigrid/ module

Scope: editing, building and testing the Combination Technique (CT) module in
[combigrid/](combigrid/). Other SG++ modules, bindings and framework internals matter only insofar as
they affect `combigrid/`.

Read on demand:

| Topic | File |
|---|---|
| Directory layout, key classes (incl. DSG operators, cross-call operator data cache, source-function caching, node storage), design rationale, vocabulary, base dependencies, known limitations, thesis discrepancies | [combigrid/claude/module-reference.md](combigrid/claude/module-reference.md) |
| SCons internals, flag sources, optional deps (Eigen/Armadillo/Dakota), test options, CI matrix, other pointers | [combigrid/claude/build-and-ci.md](combigrid/claude/build-and-ci.md) |
| Python bindings (pysgpp) | [combigrid/claude/python-bindings.md](combigrid/claude/python-bindings.md) |
| Thesis (math, proofs, algorithms, benchmarks) | [combigrid/claude/bachelor-thesis/README.md](combigrid/claude/bachelor-thesis/README.md) |
| Development phase (optimizations, clean-ups, features; `combigrid/perf/`) | §8 |

---

## 1. Overview

SG++ is a C++ HPC framework for **sparse grids** ([README.md](README.md)). This module implements
the **dimensionally-adaptive sparse-grid combination technique**: `f ≈ Σ_ℓ c_ℓ · f_ℓ`, where `f_ℓ`
lives on the (anisotropic) full tensor grid of level multi-index `ℓ` and `c_ℓ ∈ ℤ` is the CT
coefficient. Only [base/](base/) is a dependency (`DataVector`, `DataMatrix`, exceptions); all other
modules are irrelevant.

- Level multi-indices `ℓ ∈ ℕ^d` are **0-based**. Nodes per dimension come from `Lvl2GPCntFunc`;
  `doublingLvl2GPCntFunction`: 2^{ℓ+1}−1 inner nodes.
- **Complete sparse grid** (max level L): tensor grid ℓ kept iff `L−(d−1) ≤ |ℓ|₁ ≤ L`, coefficient
  `(−1)^{L−|ℓ|₁} · C(d−1, L−|ℓ|₁)`.
- **Downwards-closed** MI set: every component-wise predecessor of a member is a member.
  `MIVecSGGenInstr` always computes the closure.
- The CT is **exact** on the span of the hierarchical increments of its tensor grids (thesis §2.4).

## 2. Module essentials

Pipeline: a generation instruction (`CompleteSGGenInstr(maxLvl, nDim)` or `MIVecSGGenInstr(miVec)`
for custom / adaptive MI sets) → `SparseGrid` (struct of arrays in `SparseGridBase`: the whole
downwards closure with coefficients as a `CTCoeffMIClosure` (`getCTCoeffMIClosure()`, c ≠ 0 first;
`getTensorGridMIs()` → `LvlMIVecView`, `getCoefficients()`; accessors take an optional
`TGSelection {NonZeroCoeff, All}`, default = the grid type's: SG `NonZeroCoeff`, DSG `All`),
`misc::SGNodeHandler` (one node kind, `update(attributes, maxLvls)`) = per (dim, level) a slot (span) into a shared 1D node line of
a `NodeStorage`, on the domain and on [0,1] (on [0,1] the same line), a copy of the instruction's
`SGCoreAttributes` (its base class: domain, node families,
count functions, boundary offset, coefficient strategy (C++ only, default regular CT, closures
get clones); `getCoreAttributes()`); TGs in a canonical largest-first order
(sorted on every change, §6); tensor grid i is a view `TensorGridCTDataView {mi, coefficient, tensorGrid}` with domain or unit
nodes: `getDomainTensorGrid(i)` / `getUnitTensorGrid(i)`, ranges `domainTensorGrids()` /
`unitTensorGrids()`, no default iteration; `toTensorGridCTData()` copies, sharing the node lines)
→ operators `interpolate`, `interpolateLinear`, `quadrature`. A `DeltasSparseGrid` (nested nodes
only) has its own overloads of all three operators that evaluate every grid point / distinct corner
once per call (thread-count independent); the `SparseGrid` operators implement the standard CT.
`textbookQuadrature` / `textbookInterpolate` / `textbookInterpolateLinear` (`SparseGrid` only,
[operators/textbook/](combigrid/src/sgpp/combigrid/operators/textbook/)) are naive, serial
per-tensor-grid reference versions for reading and as test oracles (same results within
round-off, same evaluation points); not for production.
User functions are wrapped in `SourceFunc` (f: Ω → ℝ^m: `VectorSourceFunc`); weights, basis values
and interpolation cells live on [0,1]^d (`getUnitNodes(dim, lvl)`), the source function is evaluated
at the domain nodes (`getDomainNodes(dim, lvl)`, mapped with `tools::mapToDomain`, bitwise the points
of all operators; `nNodes`, `maxLvl`, `getNodeStorage`). Everything public is also in Python. Details of the following in the module
reference:
- **Cross-call operator data cache** (`SparseGridBase`): per-grid operator data kept across calls,
  controlled by the operator's options (last, defaulted argument, field
  `useCrossCallOperatorDataCache`; default on for the three DSG operators, off for `SparseGrid`
  quadrature: `QuadratureOptions` vs. `DeltasSparseGridQuadratureOptions`; SG interpolations keep
  nothing); public `clearCrossCallOperatorDataCache()`,
  `getCrossCallOperatorDataCacheEntries()`, `getCrossCallOperatorDataCacheBytes()`.
- **Source-function caching**: `CachedSourceFunc` / `CachedVectorSourceFunc` look points up in a
  shared `SourceFuncCache` (`SourceFuncCacheConfig`; policies `MemoryOnly` (default),
  `TemporaryStorage` / `PersistentStorage` (LMDB), `Adaptive`). Needs Boost ≥ 1.81 + xxHash ≥ 0.8 at
  build time (LMDB for the storage policies), else the constructors throw
  `base::dependency_exception`.
- **Node storage**: `NodeStorage` (`getGlobalNodeStorage()` = process-wide, never destroyed) hands
  out shared, lazily generated 1D node lines (`NodeLine`) keyed by `NodeLineKey` (family, inner
  count, inner count of the coarser set (> 0: delta line), interval; no levels); retains small unit
  lines, never domain lines; `clear()` keeps lines in use valid. Grids take their lines from it
  (`SparseGrid` / `DeltasSparseGrid(genInstr, NodeStorage& = getGlobalNodeStorage())`) and hold
  them. `NodeFamily` delta generators take counts: `genDeltaNodes*(n, m, …)`; the generators have
  span and out-of-place overloads (no in-place `DataVector&` ones).

```cpp
CompleteSGGenInstr genInstr(/*maxLvl=*/10, /*nDim=*/3);
genInstr.setDomain({0, 1});
genInstr.setNodeFamily(getClenshawCurtisNodes());
genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
genInstr.setBoundaryLevelOffset(0);
const SparseGrid sg(genInstr);
const double val = interpolate(SourceFunc(myFunc), point, sg);
```

Examples: [combigrid/examples/c++/](combigrid/examples/c++/). Umbrella header
[combigrid/src/sgpp_combigrid.hpp](combigrid/src/sgpp_combigrid.hpp) = exactly the public
(Python-bound) API; internal helpers are included directly. Parallelism thresholds:
[constants.hpp](combigrid/src/sgpp/combigrid/constants.hpp); integer types:
[type_defs.hpp](combigrid/src/sgpp/combigrid/type_defs.hpp).

---

## 3. Build

SCons, combigrid only. Wrapper scripts in the repo root:
- [compileDebug.sh](compileDebug.sh): `scons -j16 SG_ALL=0 SG_BASE=1 SG_COMBIGRID=1 OPT=0` —
  **default** (asserts enabled).
- [compileNormal.sh](compileNormal.sh): `OPT=1 ARCH=avx2 USE_EIGEN=1 USE_ARMADILLO=1` +
  `-march=native -flto=auto` in `CPPFLAGS`/`LINKFLAGS` — for anything runtime-relevant.
- [compileASan.sh](compileASan.sh): debug + `-fsanitize=address -fno-omit-frame-pointer`.

`VERBOSE=1` shows commands, `-c` cleans, `scons -h` lists all variables. `SG_ALL=0` needs both
`SG_BASE=1` and `SG_COMBIGRID=1` ("You must enable at least one module"); `SG_ALL=1` builds every
module. Libraries land in [lib/](lib/); run binaries with `export LD_LIBRARY_PATH=<repo>/lib:$LD_LIBRARY_PATH`.

**Performance-relevant configuration** (judged): `compileNormal.sh` flags = `-O3 -DNDEBUG` (no
asserts), GCC `-fno-semantic-interposition` (from `OPT=1`; inlining of exported functions despite
`-fPIC`), LTO, `-march=native`, Eigen + Armadillo (= `combigrid/perf/scripts/perf.py build normal`),
16 threads. Strict aliasing is on for all SG++ code (only the SWIG Java wrapper gets
`-fno-strict-aliasing`): type punning via pointer casts is UB — use `std::bit_cast` / `memcpy`.
Benchmarks must use this configuration. `ARCH=avx2` matches the benchmarking machine and may be
missing elsewhere: optimizations for it are fine if they cost nothing significant on other
architectures.

## 4. Testing

Boost.Test; all of [combigrid/tests/](combigrid/tests/) builds into one executable that SCons runs
after building (`RUN_BOOST_TESTS=0` to skip running, `COMPILE_BOOST_TESTS=0` to skip building).
Re-run directly: `./combigrid/tests/test_combigrid_boost --log_level=test_suite`
(`--run_test=Suite/Case`, `--list_content`).

New test: a `*.cpp` in the matching subdirectory (picked up automatically) with
`#define BOOST_TEST_DYN_LINK`, `#include <boost/test/unit_test.hpp>`, `BOOST_AUTO_TEST_SUITE` /
`BOOST_AUTO_TEST_CASE`, the copyright banner; **no** `BOOST_TEST_MODULE` (defined in
[test_base.cpp](combigrid/tests/test_base.cpp)).

**Portability**: tests must pass regardless of machine, architecture, compiler and build options
(flags, optional libraries, ...) and should generally be portable (i.e. test in every environment). 
Their scope or method may adapt to such characteristics where that helps (e.g. larger sizes only with 
an FFT backend). Exceptions are tests of functionality that itself depends on a specific library or 
build flag; where this is a case distinction (e.g. with / without a library), every branch must be 
covered by tests.

---

## 5. Conventions

- **New files**: under the matching subdirectory of
  [combigrid/src/sgpp/combigrid/](combigrid/src/sgpp/combigrid/) (picked up automatically). Public
  API headers go into the umbrella header (required for Python exposure).
- **Internal helpers** (style guideline, not a hard rule): a helper
  with a single caller that is not worth exposing, stays small and can be defined TU-locally goes
  into an anonymous namespace in the caller's `.cpp`. Otherwise (several callers, larger, hardly 
  templated or worth exposing) it goes where it fits best: its own files under
  [tools/](combigrid/src/sgpp/combigrid/tools/) (operator internals per operator, e.g.
  [tools/operators/quadrature/](combigrid/src/sgpp/combigrid/tools/operators/quadrature/) for
  `quadrature`) or `miscellaneous/`, or a class member of suitable visibility.
- **C++23** (combigrid need not compile with older standards). `#pragma once`.
- **Namespaces**: `sgpp::combigrid` (public), `::tools` (under `tools/`), `::misc` (under
  `miscellaneous/`), `::constants`, per-operator namespaces for internals (e.g.
  `tools::quadrature`), topic sub-namespaces under `tools/` where a directory groups related
  helpers (e.g. `tools::numerics` in `tools/numerics/`), anonymous namespaces for TU-local
  helpers (placement: "Internal helpers" above). No `using namespace` in headers.
- **Copyright banner** — every `.cpp`/`.hpp` starts with exactly:
  ```
  // Copyright (C) 2008-today The SG++ project
  // This file is part of the SG++ project. For conditions of distribution and
  // use, please see the copyright notice provided with SG++ or at
  // sgpp.sparsegrids.org
  ```
- **Includes**: angle brackets + absolute paths only (`#include <sgpp/combigrid/...>`); enforced.
- **Formatting**: `.clang-format` (Google, `ColumnLimit: 100`, `IncludeBlocks: Preserve`); run
  `clang-format -i <file>`. cpplint runs in the build (line length 100).
- **Doxygen**: Javadoc blocks (`/** */`, `@brief`, `@param`, `@return`, `@note`, `@f$…@f$`) for
  public API; new files get `@file` + `@brief`.
- **Comments stay general**: code comments / Doxygen (sources, tests, benchmarks, `.i`, examples)
  are written for every SG++ reader. Optimization reasoning and measurements are welcome but
  self-contained (what was compared, on what, the outcome); no WP- / RP- ids, "owner decided …",
  session / summary / `perf/results/` references or decision dates — those belong in
  `combigrid/perf/` and `combigrid/claude/`.
- **Naming**: `PascalCase` types, `camelCase` functions / members (or trailing `_`),
  `SCREAMING_SNAKE_CASE` constexpr constants, `snake_case` files.
- **Declarations / definitions** (guideline): documented declaration in the header, definition in
  the `.cpp` (comments explain complex parts, not a copy of the docs). Header-inline only where
  measurably faster even with LTO.
- **One type per file** avoid multiple or nested structs, classes, etc. in a single file.
- **Renames / moves**: rename or move tracked files with `git mv` (not delete + create) so the
  history follows them; change the content afterwards.
- **Methods > 30 lines** get decomposed (rare exceptions for optimization).
- **Extending existing code** (guideline, not a hard rule): when extending existing functionality
  (e.g. adding a parameter to an operation), prefer adjusting the existing code over adding new code
  on top of it whenever the new code would make the existing code obsolete / unnecessary (e.g. the
  new code could completely replace the existing one).
- **Errors**: `assert` for internal invariants; otherwise throw an exception
- **Parallelism**: OpenMP in the operator drivers and internally (gated by `constants.hpp`).
- **Reproducibility** (guideline): results that do not depend on runtime environment factors such as
  the number of threads or timing (bitwise equal across thread counts and runs) are appreciated, a
  nice-to-have property, but not required. Suggest it where it is easy to achieve and / or important
  to have; Document it where it does not hold.

## 6. Gotchas

- `MIVecSGGenInstr` owns the downwards closure of its input (`explicit` ctors from a `LvlMIVec`,
  closed once, or an `MIDownwardsClosure`); the input is not referenced afterwards. Grids copy only
  the instruction's `SGCoreAttributes` (domain, node families, `Lvl2GPCntFunc`s, boundary level
  offset, coefficient strategy; `getCoreAttributes()`) and depend on neither afterwards.
- Node getters return raw `NodeFamily*` to static singletons — never delete or wrap them.
  `getClenshawCurtisNodes()` and `getSecondTypeChebyshevNodes()` are the **same**
  singleton.
- `setBoundaryLevelOffset(k)`: boundary nodes in dimension j only if ℓ[j] ≥ k (0 = always).
- Both grid types store the whole downwards closure (also the c = 0 MIs); they differ in the
  nodes (regular / delta) and the default `TGSelection` (what `nTG()`, the ranges,
  `getTensorGridMIs()`, `getCoefficients()` and the operators cover: SG c ≠ 0, DSG all). The
  closure's hash index (lookups by MI, maximal flags) is built lazily (thread-safe) at the first
  lookup or refinement, then kept. The closure owns the coefficients (a strategy only computes
  them; lazy ones at the next read, thread-safe) and the length of the c ≠ 0 prefix
  (`nNonZeroPrefix()`); `closure[i]` = (MI, coefficient), `closure.getMI(i)` = the MI alone (never
  computes coefficients), `getCoefficients()` / `getCoefficient(i)`.
- Tensor-grid order: every change of the TGs sorts them into one canonical order
  (`CTCoeffMIClosure::sortLargestFirst`), which is also the operators' processing order — c ≠ 0
  first, then c = 0, each part: TGs with ≥ part total/4096 grid points first by decreasing point
  count, the rest by |ℓ|₁, then lexicographically (dim 0 most significant). Index i is a position
  in that order (the same TG in both selections), not in the generator's / caller's MI order, and
  is not stable across changes (refinement). Same MI set → same sequence from any source;
  `operator==` compares the closures as sequences (O(n·d)). Results do not depend on the input
  order (DSG `interpolate`: round-off-level differences until it gets the compensated combination).
- New grid types (derived from `SparseGridBase`, `SparseGrid`, …): a protected
  `(const SGCoreAttributes&, NodeStorage&)` constructor without tensor grids passes a
  `misc::SGNodeHandler(storage, deltaNodes)` of its node kind and its default `TGSelection` to the
  base; public constructors = that one + `getClosure() = genInstr.genCTCoeffMIClosure();` + its
  own `updateClosureDependentData()` (qualified call). Every change of the closure (constructors,
  refine) goes through the protected `getClosure()` and ends with the protected virtual
  `updateClosureDependentData()` (cache cleared, `SGNodeHandler::update`, sort, meta values; a type
  with own closure-dependent state overrides it and calls the parent's first; after an exception
  the grid may only be destroyed or updated again). **Pitfall**: a derived type must pass
  `static_cast<const SGCoreAttributes&>(genInstr)` to its parent — passing the instruction itself
  selects the parent's public constructor, which already fills and updates the grid, so that
  happens twice (correct results, double construction work, no warning).
- A custom `NodeStorage` passed to a grid must outlive the grid (it is queried later, e.g. by
  operator data; Python keeps it alive). Views (`TensorGridView`, `getUnitNodes` / `getDomainNodes`
  spans) point into the grid's node lines and are valid while the grid lives; a `TensorGrid` copy
  (`toTensorGrid()`) holds handles of those lines (same node addresses) and stays valid after the
  grid (and its storage) are gone.
- Cross-call operator data cache: an operator touches it only with its option on (off = no read,
  no write, no lock); per-grid data of a new operator goes through
  `tools::cross_operator_call::getOperatorData` and reports `memoryBytes()`; results must not depend on the
  option; hold the returned `shared_ptr` for the whole call.
- Orphaned OpenMP worksharing (`#pragma omp for` outside the function's own `parallel`) must not
  run on a serial path that skips the operator's parallel region: it would bind to a caller's
  parallel region and split the call's work across the caller's team.
- Never map work to `omp_get_thread_num()` assuming the team has the requested size
  (`num_threads` / `omp_get_max_threads()` are only requests; inside a caller's parallel region
  with nested parallelism off the team has one thread): distribute partitions with a worksharing
  loop and store per-partition results by partition index (e.g. `populateMIVec` in
  `tools/sparse_grid_generation_instructions/complete_sparse_grid_generation.cpp`).
- An exception that leaves an OpenMP region (or a worksharing construct in it) calls
  `std::terminate`: run every work item of a parallel region through
  `tools::parallel::ParallelExceptionCapture` — `run(body)` per tensor grid / row / chunk (never
  per point: no `try` in hot loops), per-thread scratch via `construct<T>(…)` (empty `optional`
  if it threw), `rethrowIfFailed()` after the region. Every thread must still reach every
  worksharing construct and barrier (no early `return` / `break` out of the region). Keep a
  hot loop's body a named function, not a lambda inside `run`: GCC may stop inlining or change
  FMA contraction there (compare `perf_reference` bitwise). Obtaining throwing inputs serially
  before the region (e.g. quadrature rules) stays good practice.
- Operators get 1D quadrature rules from `NodeFamily::getQuadRule(n, includeBoundary)`
  (`includeBoundary` = `lvl >= offset`; pure virtual). Every built-in family has a rule for the
  node set with and without the boundary nodes (WP-84): equi composite Simpson (odd n) /
  trapezoidal (even n), without boundary nodes with extended end panels; CC (= cheb2)
  Clenshaw-Curtis / Fejér's second rule; cheb1 interpolatory / Fejér's first rule.
- `.lint` / `.os` / `.gcda` files without a matching source are stale artifacts — do not resurrect
  sources from them.
- Combigrid is only built in CI's **linux-full** job.
- The thesis predates refactors: never copy its code without checking the API (code wins).
- Source-function cache: keys are the user-domain bit patterns → any new unit → domain mapping
  must use `tools::mapToDomain`; every operator calls the virtual `finishOperatorCall()` of its
  source function once at its end; cached functions are passed by reference (slicing into the base
  class does not compile). It pays only for functions ≳ 0.3 µs.
- Optional libraries (Boost.Unordered, xxHash, LMDB) are detected only in
  [tools/defines/dependencies_defines.hpp](combigrid/src/sgpp/combigrid/tools/defines/dependencies_defines.hpp);
  public classes stay unconditional and throw without them, public headers include no library
  header (details, fallback flags and the header check: build-and-ci.md).
- Not implemented (details: module reference): dimension-adaptive refinement (caller builds the loop
  on `MIVecSGGenInstr`), dimension-wise boundary offsets, Leja nodes.

## 7. Python bindings (pysgpp)

Read [combigrid/claude/python-bindings.md](combigrid/claude/python-bindings.md) before changing the
bindings or a bound C++ API. Essentials:
- SWIG interface in [combigrid/build/pysgpp/](combigrid/build/pysgpp/) (`combigrid.i`); one flat
  module `pysgpp`, namespaces dropped, names as in C++.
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

## 8. Development phase

WPs are optimizations, refactorings / clean-ups, features, explorations or re-profilings. Performance is measured
on every code change and should not regress significantly without the owner's consent. Only optimization WPs need a
gain. Tooling keeps its names (`combigrid/perf/`, `perf.py`, skills `perf-master` / `perf-work`).

Benchmarks (micro / phase / end-to-end), A/B comparisons, reference check, protected files and
all commands: [combigrid/perf/README.md](combigrid/perf/README.md). Status and plan:
[combigrid/perf/STATUS.md](combigrid/perf/STATUS.md), [PLAN.md](combigrid/perf/PLAN.md). The
master session follows the skill `perf-master`, work sessions follow the skill `perf-work`.
Protected files (baseline, reference results, tolerances, `perf.py`, the e2e/reference
benchmarks, pre-existing benchmarks) must not be edited; a hook blocks it.
