# WP-107 — Dimension-adaptive refinement R4: Python bindings + docs (first usable release)

Status: PROPOSED · Type: feature · Date: 2026-12-13 · Base commit: 2e09b7c97
Recommendation: accept: the refinement is usable from Python as from C++. `refine`, criteria, statistics, the four built-ins, the closure types and the regular strategy are bound. Python results equal C++ bitwise (9 refinement records at 1 and 16 threads). Docs and CLAUDE.md are updated. Judged C++ is bitwise unchanged and neutral (e2e 0.999x, micro within noise).
Machine: `perf.py calibrate` start e2e 1.008 / 1.004, micro 1.004 / 0.999; end 1.005 / 1.003, 0.998 / 1.000 (foreign load 0.1 %)

## Change
- Owner decisions in-session (`results/WP-107/decisions.md`):
  - D1: `dim_adapt_ref_context.hpp` / `_batch.hpp` leave the umbrella header (reached through `dim_adapt_ref_indicator.hpp`).
  - D2: bind the built-in strategy (`RegularCTCoeffStrategy`, `set/getCTCoeffStrategy`, closure constructors with a strategy).
  - D3: `MIView` → `std::span` not changed (rule recorded in the module reference).
  - D4: a raising Python callable throws after recording its exception.
  - D5: apply the R4 text to CLAUDE.md now.
- New `MIClosure.i`:
  - `MIDownwardsClosure` and `CTCoeffMIClosure` return copies (`LvlMI`, `LvlMIVec`, tuples) instead of views / spans.
  - `idx` / `dim` are checked (`IndexError`, `%typemap(check)`). `insert` / `insertNeighbour` / `find` check what C++ asserts (`RuntimeError`).
  - `[idx]` mirrors C++ `operator[]`; `==` / `sameSet` are bound; `find` / `insert` also take an `LvlMI` (own overloads: SWIG's vector typemap rejects it).
  - Strategies are `%shared_ptr` proxies; an `out` typemap returns the concrete built-in class.
  - Not bound: `permute`, `sortLargestFirst`, `nNonZeroPrefix`, the `assumeDownwardsClosed` flag, the given-coefficient constructors (unchecked in C++).
- New `DimensionAdaptiveRefinement.i`:
  - criteria (`maxLevel` via `%naturalvar`), stop reason, statistics (tuples), the indicator base (no constructor, hooks `%ignore`d) and the four built-ins;
  - keep-alive `_sourceFunc` / `_first` / `_second`; same-object composite → `RuntimeError`;
  - an indicator registry (filled in the constructors' `%exception`, emptied by `%extend` destructors) lets the `SparseGrid::refine` handler re-raise the Python exception of the indicator's function.
- `SourceFunc.i` (D4): `PyCallableHolder::call` / `callVector` throw `python::PythonCallableError` instead of returning NaN. `COMBIGRID_SOURCE_FUNC_EXCEPTION` re-raises the stored exception in its `catch`. Operators now stop at the failure (same Python exception as before).
- `combigrid.i`:
  - `genCTCoeffMIClosure` and `MIVecSGGenInstr(MIDownwardsClosure)` are bound; grids get `getCTCoeffMIClosure()` (a copy, since refine changes the closure).
  - WP-124 review: `getCoefficients([sel])` now returns `std::vector<int>`, so SWIG builds the tuple under the GIL. Same Python result; the manual-GIL helper is removed.
- C++:
  - `DimAdaptRefContext::nodes` → `nodeHandler` (owner TODO);
  - umbrella header (D1);
  - the stale "@note C++ only" is removed from the gain header.
- Docs:
  - `python-bindings.md`: files, exposure, translation, not-exposed, limitations, decisions 1–3, extend step 6;
  - `module-reference.md`: layout, span/MIView rule, refinement remarks (TG order after refine, cache cleared, DSG = R6), backlog-N usage notes (5·d budget verified at d10/d100), limitations;
  - CLAUDE.md §2 / §6 / §7 (draft `results/WP-107/claude-md-draft.md`).
- Example: `examples/python/gauss_func_dimension_adaptive_quadrature.py`. It prints the same table as the C++ example.
- Files:
  - new `.i` files: 276 + 185 lines; changed `combigrid.i`, `SourceFunc.i`, `CachedSourceFunc.i`;
  - C++: `sgpp_combigrid.hpp`, `dim_adapt_ref_context.hpp`, `dim_adapt_ref_{new_points,quad_gain}_indicator.cpp`, `…quad_gain_indicator.hpp`;
  - docs as above; `results/WP-107/*`.

## Gain vs. cost
- Gain: the feature works and is tested (below); judged C++ bitwise unchanged, neutral.
- Memory: e2e geomean B/A 1.010. One MEM+ (`quad/sg/equi-exp/b1/d10/L7` 13.5 → 13.9 MiB): the process floor itself moved 10.2 → 10.4 MiB (library only; no data change).
- API / functionality (agreed): the new Python API. Umbrella header without context / batch (D1). Context field renamed `nodeHandler`. Python operators stop at a raising callable (D4).
- Maintainability: +461 lines of `.i` with comments; one registry; a one-entry strategy downcast typemap (new built-in strategies need an entry).

## Tests
- Pinning (3/3 debug on the unchanged tree): the whole Boost suite incl. `dim_adapt_ref_*`, built-in indicators, `sparse_grid_refine_exceptions`, `operator_exceptions`, closures.
- New: `results/WP-107/python_checks.py`, passing at 1 and 16 threads. It covers:
  - C++ == Python bitwise against `cpp_reference.cpp`: MI sets, coefficients, integrals and all statistics except times, for gain, TG count, new points, the composite (3 repeated calls) and an indicator change on an equi / shifted / `maxLevel` grid;
  - criteria validation (6 cases, grid unchanged);
  - Python exceptions through refine (gain, composite, cached) with the indicator reusable (result == fresh), and operator re-raise;
  - keep-alive (temporaries, parts deleted while in use, callable refcount restored);
  - cached quadrature after refine: 0 new evaluations;
  - closures (lookups, insert checks, coefficients vs. the closed form, `sameSet`, instructions) and strategies.
- Valgrind of the keep-alive / exception / closure / strategy checks: 0 errors.
- Earlier scripts:
  - WP-85 (Python exceptions in every operator, SG / DSG, scalar / vector, serial / parallel) passes at 1 and 16 threads with D4. WP-84, 88, 89, 91–93, 125 and 126 also pass.
  - WP-106 and WP-124 fail only their "not bound yet" asserts, by design; they pass with those lines stripped.
  - WP-17 … 83 and WP-121 fail on API names removed in WP-88 / WP-126: pre-existing failures.
  - 13/13 examples ✓.
- Results: debug `test --repeat 3` ✓ · normal `--repeat 3` ✓ · `SG_PYTHON=1` build ✓ (only the expected SWIG warnings 389 / 509) · ASan n.a. (C++ change = rename; bindings checked with valgrind).

## Reference check
- `perf.py refcheck`: WARN, identical before and after (`interp/dsg/equi/b0/d2/L5/cos-shifted` 4.90e-06 → 7.17e-06). Pre-existing (also in WP-106, 120–126); `perf_reference` bitwise equal (0 / 146 lines at 1 and 16 threads).

## Benchmarks (A = WP-107-before, B = WP-107-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread), all 36 `micro/dim_adapt_ref/` cases:

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| refine d10 / d50 / d100 | 7.98 / 37.26 / 78.49 ms | 8.00 / 38.50 / 78.38 ms | 0.992 / 0.992 / 1.006 | noise |
| refine_steps10 d100 | 157.10 ms | 157.19 ms | 0.998 | [0.992, 1.005] |
| engine d100 | 64.77 ms | 65.03 ms | 0.998 | [0.989, 1.008] |
| closure_insert d100 | 38.83 ms | 38.75 ms | 1.001 | [0.991, 1.011] |

35 cases are within noise; `ct_coeffs_batch/d10` is 1.008 "faster" (untouched code: placement).

L2/L3 e2e (16 threads, `^(quad/sg|mivec)/`, 17 cases): all `total` / `operator` / `generation` within noise (e.g. `quad/sg/cc-uq/b0/d10/L4` 0.998 [0.993, 1.004], `mivec/sg/cc-exp/b1/d10/S12` 0.998).
Sum of medians A = 9.118 s, B = 9.124 s (0.999x) · Reports: `combigrid/perf/results/WP-107/`

Python (report only, `python-refine-threads.md`, OPT=0 pysgpp): d8 refine, budget 40 000 requested points (39 669 used). Plain function: 39 670 calls, 1.9 µs / call at 1 thread vs. 18.3 µs at 16 (9.6x slower). Cached: 14 241 calls (37 %), 6.3 vs. 25.8 µs (4.1x).

## Attempts not kept
- `%extend` constructors for the indicators: the name-based `%ignore` of the C++ constructors also hid them. Registration moved into the constructors' `%exception`.

## Profile shift / follow-ups
- Python callables under refine / operators are GIL-bound (16 t ≈ 10x slower): a batched GIL path needs a vectorized `SourceFunc` interface (fits R5).
- R6 (`refine` → `SparseGridBase`): add `refine` to `COMBIGRID_SPARSE_GRID_BASE_METHODS` and make the `%exception` per grid class. R5: register `VectorSourceFunc`s in the indicator registry (the `raisePendingSourceFuncError` template already handles them).
- Per-WP Python scripts go stale (12 of 23 fail on old names): a maintained Python test suite run by SCons would catch binding breaks.
- The global handler maps every `std::exception` to `RuntimeError`; mapping `invalid_argument` → `ValueError` module-wide is an owner decision.
- The pre-existing refcheck WARN (`cos-shifted`) recurs in every WP: refresh its tolerance / reference (protected; owner).
- Convenience idea: `DimAdaptRefCriteria(**kwargs)` in Python. Doc: Python users with cheap callables should set `OMP_NUM_THREADS=1`.
- Strict aliasing: no pre-WP-14 C++ was touched.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
