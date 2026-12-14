# WP-108 — Dimension-adaptive refinement R5: vector-valued source functions

Status: PROPOSED · Type: feature · Date: 2026-12-14 · Base commit: da2a4a678
Recommendation: accept (owner D8: the scalar runtime loss is acceptable) — feature complete and tested in C++ and Python; scalar results bitwise unchanged; scalar refinement pipeline 0.991× (sum, 16 threads; 0.998× with passive waiting), +0.8 % instructions of real work.
Machine: `perf.py calibrate` start e2e 1.011 / 1.011, micro 1.014 / 1.014; end 1.006 / 1.002, 1.004 / 1.003 (foreign load 0.1 %)

## Change
- Design: `results/WP-108/plan.md` and `decisions.md` (D1–D7, planning session). Implementer choices I1–I5 are in `decisions.md`.
- API (owner D1–D5):
  - `DimAdaptRefQuadGainIndicator(const VectorSourceFunc&)` overload (+ deleted rvalue overload); `nErrorContributions()` = m.
  - `setOutputNorm(VectorNorm)`: ranking = norm of the m contributions |Δ_ℓ Q_k|·|Ω|; default max.
  - `getIntegral()` → `base::DataVector` of m values, also for scalar f (D2: scalar API change).
  - New `VectorNorm` = `std::function<double(std::span<const double>)>` in `type_defs.hpp`; built-ins `maxNorm` / `sumNorm` / `euclideanNorm` / `weightedMaxNorm(w)` in `functions/norms/default_norms.{hpp,cpp}` (owner D9 after the first result: a general concept; renamed from `DimAdaptRefOutputNorm` / `*OutputNorm`). Every built-in returns its single value unchanged for m = 1.
  - `DimAdaptRefCriteria::outputNorm`: tolerance ‖η‖ ≤ max(rel·‖e_root‖, abs). It was per output before; for one output the same.
  - `DimAdaptRefStatistics::errorEstimateNorm` / `rootErrorNorm`.
- Internals:
  - `MIRecordMap` gets a record width (I1).
  - One Gray-code walk serves m compensated sums (I2).
  - A vector `tensorGridQuadrature` overload, with one scalar / vector dispatch per tensor grid.
  - The ranking norm runs serially after the parallel loop (I3).
  - The engine checks the norm like an indicator value; validation calls it on nErr zeros, so a wrong size throws before any change.
- Python: overloaded gain constructor (`args[0]` keep-alive; registry `sourcesOf` + `vectorSourceFunc`), opaque `VectorNorm` proxy (factories, `__call__`; own `Norms.i`), `criteria.outputNorm` (`%naturalvar`). No Python-callable norms (I4).
- Examples: `vector_func_dimension_adaptive_quadrature.{cpp,py}` (max vs. weighted norm; identical output). The Gauss examples, the benchmark and the tests now use `getIntegral()[0]`.
- Docs: Doxygen (indicator base, gain, criteria, statistics, `SparseGrid::refine`, norms); `module-reference.md`; `python-bindings.md`; CLAUDE.md §2 / §6 / §7 (applied on the owner's request from `results/WP-108/claude-md-draft.md`). Owner D10: the built-in norms take absolute values.
- Files:
  - new `functions/norms/default_norms.{hpp,cpp}`, `Norms.i`, `vector_refinement_test.cpp`, `tests/functions/norms/default_norms_test.cpp`, the 2 examples; `type_defs.hpp` (alias);
  - changed: gain indicator, criteria, statistics, indicator, `sparse_grid.hpp`, record map, scratch, `quad_gain_tools`, engine, `criteria_validation`, umbrella header, 4 tests, `DimensionAdaptiveRefinement.i`, `perf_dimension_adaptive_refinement.cpp` (+48 vector cases), docs.

## Gain vs. cost
- Feature: one vector run replaces m scalar runs (`results/WP-108/dar/vector-t16.md`, 16 threads, same per-run budget, the same or lower max relative error): m = 4 2.3–3.7× faster, m = 16 3.5× (cheap, plain, d10) to 11× (c1us, cached, d50); evaluations 1 vs. m times the budget; m = 1 vector vs. scalar 0.96–1.10× (single-process numbers).
- Scalar refinement: bitwise unchanged (digest `result_check`, 260 lines: 1/16 threads, plain/cached, gain/product, budget/tolerance stops, synthetic 2-output engine). Performance (`scalar-overhead-analysis.md`): dar pipelines (74 cases, 16 t) 0.991 default / 0.998 passive; callgrind d100: refine +1.2 % instructions (indicator +0.8 %, layout-dependent hash probes +0.4 %); engine micro: same instructions, cycles +3.5 %, untouched control cases ±2–2.5 % both ways (placement); at 16 threads the serial engine part slows down while its SMT sibling spins.
- Memory: e2e geomean B/A 0.999, 0 flags (largest `quad/sg/cc-uq/b0/d2/L20` 1.045, inside its spread). Indicator: m doubles per MI.
- API / functionality: the agreed feature; `getIntegral()` is a vector (D2, breaks callers that read a double: C++ compile error; Python `TypeError` in arithmetic, e.g. WP-107's checks).
- Maintainability: src +372 / −105 lines in tracked files plus ≈ 140 for the norms (incl. Doxygen), `.i` +53 / −12. One walk for both cases; a `std::function` type in the public API.

## Tests
- Pinning (3/3 debug on the unchanged tree): the whole suite incl. `dim_adapt_ref_*`, built-in indicators, refine exceptions, record map, `tests/multiindices/`; plus the bitwise digest.
- New:
  - `vector_refinement_test.cpp` (11 cases): m = 1 == scalar (1/16 t, gain/product); output k == scalar indicator and == vector `quadrature` (18 settings × d1–3 × m 1/2/5); ranking = norm(contributions); unit weight vector == scalar run of output k (same MI sequence); normed tolerance (4 norms, rel/abs) and statistics; thread independence; plain evaluation counts; cached: 0 new evaluations; vector-f exceptions (1/16 t); throwing / NaN / invalid norms (setter, criteria; grid unchanged).
  - `default_norms_test.cpp` (identity for m = 1 incl. denormal / inf, scaling, NaN propagation, invalid weights).
  - Record map with width 3; criteria `outputNorm` sum vs. max in `sparse_grid_refine_test`.
- Results: debug `test --repeat 3` ✓ · normal `--repeat 3` ✓ · ASan ✓ · `SG_PYTHON=1` build ✓ (only the known SWIG warnings 389 / 509).
- Python (`results/WP-108/python_checks.py`, 1 and 16 threads ✓): C++ == Python bitwise (7 records incl. normed tolerance stops); norms, overloads, re-raise through the registry (plain / cached / composite), keep-alive (refcount restored). WP-107 checks pass with `getIntegral()[0]`; 14/14 Python examples ✓. No valgrind run of the bindings (ASan covers C++).

- After the D9 rename (snapshot `WP-108-final`; the measurements below are of `WP-108-after`, same code apart from file / name moves): debug and normal `--repeat 3` ✓, Python checks 1/16 t ✓, 14/14 examples ✓, digest and `perf_reference` identical to before; `dar/` d100 plain cases after vs. final 1.003 (12 cases, all within noise, `results/WP-108/dar/after-vs-final-t16.md`).

## Reference check
- `perf.py refcheck`: WARN at 1 and 16 threads, the same 3 `cos-shifted` interpolation lines as the before snapshot (pre-existing). `perf_reference` before / after: 0 of 146 records differ (1 and 16 threads).

## Benchmarks (A = WP-108-before, B = WP-108-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread, all 60 `micro/dim_adapt_ref/` cases; 45 within noise):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| refine d10 / d100 | 8.00 / 78.64 ms | 7.97 / 79.63 ms | 0.996 / 0.984 | noise / [0.970, 0.998] |
| engine d100 | 64.49 ms | 66.09 ms | 0.976 | [0.972, 0.980] |
| refine_adds_nothing d100 | 7.71 ms | 7.96 ms | 0.968 | [0.962, 0.974] |
| closure_insert d100 (untouched) | 38.58 ms | 39.57 ms | 0.974 | [0.966, 0.982] |
| closure_neighbours d100 (untouched) | 70.21 ms | 68.50 ms | 1.023 | [1.015, 1.032] |

Scalar dar pipelines, 16 threads (`dar/scalar-t16*.md`):

| case | A | B | speedup | 95% CI | passive policy |
|---|---|---|---|---|---|
| gain/osc/cheap/plain/d100 | 25.64 ms | 26.51 ms | 0.966 | [0.961, 0.970] | 0.983 |
| gain/gauss/c1us/plain/d100 | 38.59 ms | 39.22 ms | 0.987 | [0.979, 0.996] | 0.992 |
| gain/osc/c1us/cached/d100 | 49.89 ms | 50.15 ms | 0.984 | noise | 0.998 |
| sum of 74 cases | 2.609 s | 2.632 s | 0.991 | | 0.998 |

L2/L3 e2e (16 threads, `^(quad/sg|mivec)/`, 17 cases; the operators are untouched). `total` is within noise except `quad/sg/equi-exp/b0/d10/L4` 0.994 [0.988, 0.999] and `quad/sg/cc-uq/b0/d10/L4` 0.991 [0.984, 0.999], both placement (`perf_reference` is bitwise equal). Sum A 9.149 s, B 9.133 s (1.002×). Peak memory geomean 0.999, 0 MEM flags, floor 10.4 / 10.4 MiB.

## Attempts not kept
- v2, a separate scalar walk (compensated sum in a register): 0.975 vs. v1's 0.980 on the cheap d50/d100 pipelines (noise). LTO stopped inlining `find` into `isAdmissible` (+0.9 M instructions). Reverted.
- Tuned glibc allocator as the explanation: the gap stays (0.976), so it is not allocator state.

## Profile shift / follow-ups
- D7 (owner): split hard / soft criteria; pluggable termination checker (sketch in `decisions.md`).
- Python-callable output norms (D6 nice-to-have): need a pending-error path for the criteria norm in `refine`'s handler.
- Automatic per-output scaling (relative to the root's per-output increment): the one-argument norm cannot express it. `weightedMax(1 / magnitude)` covers known magnitudes.
- Measurement method: refinement A/Bs at 16 threads are sensitive to libgomp spin-waiting next to serial engine code (passive: 0.998 vs. 0.991). Consider passive-policy A/Bs, or reducing serial work right after parallel batches (WP-128 gate retune is related).
- Docs: deep increments reach |ΔQ| ≈ 1e-16 |Q|, so with large budgets the ranking is round-off. The default max norm gives small outputs only absolute accuracy (example: rel. error 3.4e-6 vs. 1.2e-7 with weights). Both are in `module-reference.md`.
- `perf_dimension_adaptive_refinement` is not in `perf.py` snapshots: `results/WP-108/tools/ab_dar.py` does interleaved A/Bs of its cases (candidate for `perf.py`).

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
