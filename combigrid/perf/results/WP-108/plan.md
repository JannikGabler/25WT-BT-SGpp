# WP-108 — implementation plan: vector-valued source functions in the dimension-adaptive refinement

Planning session 2026-12-13 (no source changes). Decisions with options and reasons: [decisions.md](decisions.md)
(D1–D7). The implementing session follows the skill `perf-work` with this plan as its design: the
API questions of the prompt are **decided**. Ask the owner only about what this plan leaves open, which is
marked "(implementer)". Names are provisional (hygiene AA: the owner renames later, C++ and Python together).

## 1. Starting point (verified 2026-12-13, HEAD da2a4a678)

- Engine (`tools/dimension_adaptive_refinement/dim_adapt_ref_engine.{hpp,cpp}`) is already per output:
  `nErr_ = indicator.nErrorContributions()`, `errors_` (nErr per MI), `errorEstimate()` (per-output sum
  over the active MIs, index order), `toleranceReached()` (every k: η_k ≤ max(rel · e_root,k, abs)),
  statistics `errorEstimate` / `rootErrorContributions` (vectors), `validateCriteria(criteria, nDim, nErr)`.
- `DimAdaptRefBatch::errorContributions` already has nErr values per MI. The composite forwards
  `first_.nErrorContributions()` and writes the first's contributions directly into the batch (unchanged by
  this WP). The cost indicators do not depend on f (unchanged).
- Only `DimAdaptRefQuadGainIndicator` is scalar: `const SourceFunc& sourceFunc_`,
  `MIRecordMap<double> values_`, `qOfIdx_` (1 double per MI, NaN = unknown), kernels
  `tools::dim_adapt_ref::tensorGridQuadrature` (`misc::ScalarValues` + `weighted_sum::sumOverRows`) and
  `backwardBoxDifference` (Gray-code walk, one `CompensatedSum`), `QuadGainScratch(nDim)`.
- The vector machinery exists (WP-29): `misc::VectorValues` (buffer in `WeightedSumScratch(nDim, nOutputs)`),
  `weighted_sum::sumOverRows<VectorValues>`; reference for the vector TG call:
  `tools::quadrature::processTensorGrid(context, const VectorSourceFunc&, tg, scratch, out)`.

## 2. Public API (C++)

1. **New** `dimension_adaptive_refinement/dim_adapt_ref_output_norm.{hpp,cpp}` (umbrella header):
   `using DimAdaptRefOutputNorm = std::function<double(std::span<const double>)>;` maps the m non-negative
   per-output values of a multi-index / an estimate to a scalar ≥ 0 (not NaN; the engine's checks apply).
   Built-in factories (D5; names provisional): `maxOutputNorm()` (L∞, **default**), `sumOutputNorm()` (L1),
   `euclideanOutputNorm()` (L2), `weightedMaxOutputNorm(std::vector<double> weights)` (max_k w_k e_k).
   Requirements:
   - every built-in returns **exactly e for m = 1** (scalar runs bitwise unchanged):
     - sum: start from the first value;
     - euclidean: scaled, s = max_k e_k, return s if s is 0 or inf, else s · sqrt(Σ (e_k/s)²) (no overflow; for m = 1 gives s);
     - weightedMax: terms with w_k = 0 skipped (0 · inf);
   - weights are checked in the factory (non-empty, finite, ≥ 0, else `std::invalid_argument`);
   - a size mismatch at call time → `std::invalid_argument`.
   Document: a user norm must be deterministic and must not depend on the call history (ranking values are
   compared across rounds and calls); it is called serially, never per point.
2. **`DimAdaptRefCriteria::outputNorm`** (D4), default `maxOutputNorm()`; tolerance doc becomes:
   stop when norm(η) ≤ max(relTolerance · norm(e_root), absTolerance), η = per-output sum of the active MIs'
   error contributions, e_root = the root's. For one error contribution every built-in is the identity, so
   the scalar behaviour is unchanged. Empty function → `std::invalid_argument` (validation, grid unchanged).
3. **`DimAdaptRefStatistics`**: keep the per-output vectors `errorEstimate` / `rootErrorContributions`; add
   `double errorEstimateNorm`, `double rootErrorNorm` (= `criteria.outputNorm` of both vectors; 0 if the
   indicator provides no contributions) — the two values the tolerance compares.
4. **`DimAdaptRefQuadGainIndicator`** (D1, D2, D3):
   - `explicit DimAdaptRefQuadGainIndicator(const VectorSourceFunc&)` + deleted `VectorSourceFunc&&`
     (as the scalar pair). `CachedVectorSourceFunc` works through the base reference.
   - `nErrorContributions()` = m (1 for a `SourceFunc`). Error contributions e_k = |Ω| · |Δ_ℓ Q_k| per
     output; ranking value = `rankingNorm_(e)`.
   - `void setOutputNorm(DimAdaptRefOutputNorm norm)`, default `maxOutputNorm()`; validates immediately (empty
     → `invalid_argument`; call it once on m zeros so a wrong-size `weightedMax` throws here). Takes effect at
     the next call (no kept data depends on it: Q is kept, rankings are recomputed per call).
   - `base::DataVector getIntegral() const` (**scalar API change**, D2): m values (= vector `quadrature` of the
     refined grid within round-off), NaN-filled before the first successful call. By value (m small; avoids a
     dangling Python proxy).
   - Composite / cost indicators: no change. The composite's ranking is the product of the gain's normed
     ranking value and the cost value.
5. Docs in the headers: the indicator base class's "Vector-valued functions" paragraph (ranking = a norm chosen by the
   indicator, contributions per output, tolerance = `criteria.outputNorm`); criteria and statistics fields;
   gain class block (vector example in `@code`).

## 3. Implementation notes (gain indicator)

- **Function**: two pointers `const SourceFunc*` / `const VectorSourceFunc*` (exactly one set) + `nOutputs_`.
  Dispatch once per tensor grid (not per point): `tensorGridQuadrature` scalar overload unchanged (returns
  `double`), new vector overload writing m values into a span (`misc::VectorValues(f,
  scratch.rows.valueBuffer)`, `store(sumOverRows(...), out)`), as `tools::quadrature::processTensorGrid`.
  `QuadGainScratch(nDim, nOutputs)` → `rows(nDim, nOutputs)` (0 for scalar = no value buffer, as today).
- **Storage**: Q per MI with m values. `qOfIdx_` becomes MI-major with stride m (NaN in slot 0 = unknown).
  Kept values (implementer): either a fixed-width variant of `MIRecordMap` (records of m doubles) or a
  position lookup on `MIRecordMap` + a flat `std::vector<double>`. Requirement: the scalar layout stays 1 double per MI
  (memory, `memoryBytes`), and the number of lookups is unchanged. `mi_record_map_test.cpp` covers the change.
- **Increment** `backwardBoxDifference`: one Gray-code walk (the lookups are shared by all outputs), m compensated sums
  (scratch, per thread), values with stride m, output written to a span. For m = 1 the same additions in the
  same order, so bitwise as today. If the runtime-m inner loop shows in the scalar `dar/gain/...` cases, make
  the width a template parameter (scalar = 1) — measure first.
- **computeBatch**: the parallel work item writes Q (fresh MIs) and e_k = |Ω| · |Δ_k| directly into
  `batch.errorContributions[pos · m + k]`. Then a **serial** loop sets `batch.rankingValues[pos] =
  rankingNorm_(span of pos)` (no thread-safety requirement on user norms; O(batch · m)). Scalar: max of one
  value = the value, so bitwise as today; check the `dar/gain` micro for the extra `std::function` call per MI
  (expected ns vs. µs per TG).
- **endRefinement**: per output a compensated dot product of the coefficients with column k of `qOfIdx_`
  (strided helper or gather into a scratch column). Same order, so m = 1 is bitwise as today.
- **Engine**: `toleranceReached` = `norm(errorEstimate()) <= max(rel * rootNorm_, abs)` with `rootNorm_`
  computed once after the initial batch (root fixed within a call). `validateCriteria`: empty norm →
  invalid_argument; with nErr > 0 call it once on nErr zeros (wrong-size weights fail before any change).
  `finishStatistics` fills the two normed scalars.

## 4. Python (`DimensionAdaptiveRefinement.i`, `SourceFunc.i` registry parts)

- Gain constructor overload:
  - `%ignore` both rvalue constructors.
  - The proxy's `__init__` becomes overloaded (`*args`), so the keep-alive `%pythonappend` must use `args[0]` (WP-107 note in
    `python-bindings.md` §2).
  - Registration: `IndicatorSources` gets `const VectorSourceFunc* vectorSourceFunc`. The ctor
    `%exception` must compile for both overloads (`arg1` has two types): use an overloaded helper
    `sourcesOf(const SourceFunc*)` / `sourcesOf(const VectorSourceFunc*)`.
  - `raisePendingIndicatorError` calls the template `raisePendingSourceFuncError` for the vector pointer too.
- Norms (D6, required): wrap `DimAdaptRefOutputNorm` as an opaque proxy (e.g. a minimal `std::function`
  declaration + `%template(DimAdaptRefOutputNorm)`, or a thin `%inline` wrapper) and bind the four factories,
  `DimAdaptRefCriteria.outputNorm` (assignable from them) and `DimAdaptRefQuadGainIndicator.setOutputNorm`.
  `weightedMaxOutputNorm` takes a Python sequence. `getIntegral()` returns a `DataVector`. Statistics:
  the two new scalars.
- Nice-to-have, only if it stays in the `.i` (C++ untouched): a norm from a Python callable. It is called serially on the
  calling thread inside `refine` (GIL via `PyGILState_Ensure`, `PyCallableHolder`). A raising callable must
  be re-raised by `refine`'s handler: the criteria norm is not reachable through the indicator registry, so
  it needs its own pending-error path. If that needs C++ changes → follow-up.
- Rebuild with `SG_PYTHON=1`; fresh check script `results/WP-108/python_checks.py` (like WP-107's).

## 5. Tests (pin first on the unchanged code, then extend)

Pins / existing: all of `tests/dimension_adaptive_refinement/`, `tests/miscellaneous/dimension_adaptive_refinement/`,
`tests/multiindices/`, the vector operator tests. Record a scalar refinement digest before the change (MI sequence,
coefficients, statistics bit patterns, `getIntegral` for gain / product, plain / cached, 1 / 16 t) and compare
it after (bitwise within one build; as the WP-122 refinement digest). Adapt the uses of `getIntegral()` (→ `[0]`)
and `tolerance_holds_per_output_at_the_end` (synthetic 2-output indicator: now normed; keep a per-output
variant via `absTolerance` + max norm = every output ≤ absTol).

New tests:
1. m = 1 vector run == scalar run: MI sets, coefficients, statistics, integral. Bitwise if the instantiations agree, else round-off; state which.
2. Component k of Q / error contributions / `getIntegral()` == scalar indicator on output k (round-off);
   `getIntegral()` == vector `quadrature` of the refined grid (round-off).
3. `weightedMaxOutputNorm(e_k)` as ranking norm and criteria norm reproduces the scalar run of output k (same
   MI sequence; if the vector kernel is not bitwise equal to the scalar one, pick functions without near-ties
   or compare with tolerance and say so).
4. Tolerance on the norm: max norm + absTol stops when every output meets absTol; relTol relative to
   norm(e_root); sum / euclidean / weighted variants; the two statistics scalars equal the norm of the vectors.
5. Built-in norms: m = 1 identity (bitwise, incl. 0, denormals, inf for max / sum), euclidean scaling (no
   overflow at 1e300), weighted zero weight × inf, invalid weights / size mismatch / empty function
   → `invalid_argument` with the grid unchanged.
6. Cached vector f: `quadrature` after `refine` needs 0 new evaluations; repeated calls reuse Q.
7. Exceptions of a vector f at 1 / 16 threads (grid destroy-only, indicator reusable); a throwing user norm
   (ranking: the serial loop of `computeBatch`; tolerance: engine) — same contract.
8. All families incl. cheb1, offsets 0 / 1 / 2, non-unit domain, d = 1, m ∈ {1, 2, 5}.
9. Python (`results/WP-108/python_checks.py`, 1 and 16 threads):
   - C++ == Python bitwise (vector refinement records);
   - built-in norms settable;
   - a raising vector Python f is re-raised through the registry;
   - keep-alive of the vector f;
   - the overloaded constructor accepts both function types.

## 6. Benchmarks

- L1 micro: the 36 `micro/dim_adapt_ref/` cases (synthetic indicator: engine only; must stay unchanged:
  tolerance path now one norm call per round), plus the scalar `dar/gain|product/...` pipeline cases of
  `perf_dimension_adaptive_refinement.cpp` (scalar gain path: must stay as fast; method as WP-106 / WP-107).
- New vector cases in `perf_dimension_adaptive_refinement.cpp` (not protected):
  - setup: refine d10 / d50 with m = 4 and m = 16 (e.g. m Genz functions with shifted parameters), plain and cached, cheap and c1us;
  - compare against m scalar runs of the same outputs (wall time, evaluations, MIs);
  - also the m = 1 vector vs. scalar overhead.
- L2/L3: `ab e2e '^(quad/sg|mivec)/'` (neutrality; the operators are not touched); `perf_reference` diff 0
  lines (1 / 16 t); refcheck OK.

## 7. Docs and example

`combigrid/claude/module-reference.md` (refinement / built-in indicator sections), `python-bindings.md`
(norms, overload keep-alive, `getIntegral` → `DataVector`), header Doxygen. CLAUDE.md §2 (gain indicator line:
vector f, `setOutputNorm`, `criteria.outputNorm`, `getIntegral` vector) and §6 / "Not implemented" (remove
"vector-valued refinement indicators (WP-108)"): owner's file, so either a draft `results/WP-108/claude-md-draft.md` or
an in-session edit with consent. Example welcome: a vector variant of
`examples/c++/dimension_adaptive_refinement/gauss_func_dimension_adaptive_quadrature.cpp` (and Python), and
update the existing examples / benchmark for `getIntegral()` → `DataVector`.

## 8. Risks

- Scalar bitwise behaviour: the ranking moves to a serial `std::function` loop and the kernels gain a stride m.
  Guard with the digest of §5 and the `dar/gain` micro.
- Vector kernel vs. scalar kernel last bits (FMA contraction per instantiation): affects only test 3's
  "same MI sequence"; WP-29 established round-off equality.
- SWIG: the overloaded `__init__` (keep-alive by `args`), `std::function` proxy, and `DataVector` return of
  `getIntegral`. Never run clang-format on `.i` files.
- `getIntegral()` API change breaks the example, benchmark and tests that read a double (compile errors, intended).

## 9. Follow-ups (not in WP-108)

- D7: hard / soft split of the criteria. The hard budgets stay in the engine; the soft ones (tolerance, minTensorGrids,
  maxSeconds) go to a pluggable termination checker with a simple user API (sketch in decisions.md D7).
- Automatic per-output scaling ("relative to the root's increment"; the one-argument norm cannot express it, see D3).
- Python norm callables if not done here; vectorized `SourceFunc` for the GIL path (WP-34).
