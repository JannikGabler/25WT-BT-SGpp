# WP-85 — Exceptions inside the operators' OpenMP regions: generic capture-and-rethrow

Status: PROPOSED · Date: 2026-12-04 · Base commit: fda7bfde9
Recommendation: accept — every operator now rethrows the exception of a user function / node family / allocation after its region instead of calling `std::terminate`; results bitwise unchanged, judged suite 1.010x (placement), helper cost per work item not measurable.
Machine: `perf.py calibrate` ratios e2e 1.006 / 1.000 (burst / sustained), micro 0.995 / 1.001 at start; 1.016 / 0.999, 1.001 / 1.007 before measuring

## Change
- New internal helper `tools::parallel::ParallelExceptionCapture` (`tools/parallel/`, not public): `run(body)` skips once an exception was captured (one relaxed atomic load), else runs `body` in `try`, keeps the first exception (`exception_ptr`, `exchange` on the flag); `construct<T>(args)` builds per-thread scratch into a `std::optional` (empty if it threw); `rethrowIfFailed()` after the region. Not tied to OpenMP; usable by the refinement engine's parallel indicator batches (WP-102 §3).
- Applied per work item, never per point: per TG (SG / DSG quadrature, SG global and linear interpolation, DSG global interpolation), per weight-table row (`QuadWeightTable::computeAllRows(exceptions)`, new parameter), per basis row (DSG global interpolation, pass 1), per chunk (DSG linear interpolation, parallel and serial path share the loop). Every thread still reaches every worksharing construct; no orphaned `omp for` added. Scalar + vector variants. Textbook operators: serial (checked), unchanged. DSG index builds: serial already (throw directly; the cache stores nothing of a failed build). DSG global interpolation serial path: unchanged (direct propagation). `runPasses` split into `runPassesSerially` / `runPassesInParallel` (≤ 30 lines).
- Cross-call cache: nothing partial stays. Weight-table rows whose computation threw stay unpublished (`call_once` retries on the next request); built indices are complete before any region. Tested: the next call gives bitwise the clean result, entry count unchanged.
- DSG linear interpolation: `evaluateChunks` now takes the source function and creates the thread's scratch itself (via `construct`); the driver lost its `vectorValued` / `makeValues` parameters. The chunk body is a named function `evaluateChunk` called inside `run` (see Attempts: as a lambda inside `run`, GCC no longer inlined `evaluateBlock`).
- Files: new `tools/parallel/parallel_exception_capture.{hpp,cpp}`; changed `tools/operators/quadrature/{quadrature_tools.{hpp,cpp},deltas_sparse_grid_quadrature_tools.cpp}`, `tools/operators/global_interpolation/{global_interpolation_tools.cpp,deltas_sparse_grid_global_interpolation_tools.cpp}`, `tools/operators/linear_interpolation/{linear_interpolation_tools.cpp,deltas_sparse_grid_linear_interpolation_tools.{hpp,cpp}}`, `operators/linear_interpolation/deltas_sparse_grid_linear_interpolation.cpp`, `miscellaneous/data_contexts/quadrature_weight_table.{hpp,cpp}`; tests `quadrature_weights_test.cpp`, `thread_count_independent_quadrature_test.cpp` (new `computeAllRows` signature); `perf_micro.cpp` (same + new case). Docs: `module-reference.md` (layout + design rationale "Exceptions in parallel regions"), CLAUDE.md §6 (owner-approved in-session, see follow-ups). Python bindings untouched (no umbrella header changed).

## Gain vs. cost
- Gain: robustness. Before: all six operators (SG / DSG × quad / interp / interplin) `std::terminate` at 1 and 16 threads on a throwing C++ source function; after: the exception arrives unchanged (`results/WP-85/throw_demo.txt`). Runtime: judged suite 36.215 → 35.862 s (1.010x, −353 ms), `expensive/` 15.687 → 15.671 s (1.001x), cached 1.003x. The `faster` cases (11, all `quad/dsg` / `interp/dsg`, 1.4–4.0 %) are placement: `dsg_row_loop` is unchanged code but moved (+`endbr64`, `.lto_priv`, loop head %32 14 → 30; `placement.txt`), the known WP-99/100 mechanism — not a gain of this WP.
- Judged slowdowns, explained: `interp/sg/cc/b0` d5 L6 p64 0.987, d7 L4 p16 0.987, d10 L2 p8 0.980. Same instructions (±0.02 %, after slightly fewer), +1.0–4 % cycles (`interp_sg_perfstat.txt`); ≈ 90 % of the cycles are in the untouched integrand (`__cos_fma`, `cosProd` at the same address in both binaries), profile shares unchanged; the calling loop `sumOverRows` is identical code moved from %64 = 8 to 56. → front-end / placement, not work added by the capture (which costs 16.32 vs. 16.37 ns per item with / without `run`, `micro/parallel/exception_capture`). `quad/sg` (same loop) is neutral.
- Memory: geomean B/A 1.005; 1 `MEM+` `interplin/dsg/equi/b1/d2/L16/p16384` 18.3 → 19.0 MiB (1.039x), 1 `MEM-` `quad/dsg/cc-uq/b0/d7/L10` 29.6 → 28.4 MiB (0.959x); malloc-arena noise range (WP-100), floor 10.5 → 10.8 MiB.
- API / functionality: agreed (owner 2026-11-22): `std::terminate` → the first exception of the region, rethrown after it. Public API unchanged. With several throwing work items, which exception arrives may depend on threads / schedule (with one, not). A failed call skips `finishOperatorCall` (as for exceptions outside the regions before). Results bitwise unchanged (`perf_reference` diff, 1 and 16 threads).
- Maintainability: +1 small class (≈ 60 lines code + docs); per region 3–5 lines (`construct`, `run`, `rethrowIfFailed`). New rule for new parallel code (CLAUDE.md §6, applied).

## Tests
- Pinning tests (passed on the unchanged code, debug 3×): `thread_count_independent_operators`, `thread_count_independent_quadrature`, `grid_storage_pinning`, `quadrature_weights`, `first_type_chebyshev_quadrature` (WP-83 rule / `missing_rule_throws…`), `cross_call_operator_data*`, `repeated_operator_calls`, DSG global / linear interpolation, vector interpolation, caching suites (`finishOperatorCall` path). Bitwise: `perf_reference` before / after identical at 1 and 16 threads.
- New: `parallel_exception_capture` (7 cases: no exception → all items once; first exception rethrown unchanged + later items skipped (bound ≤ item + threads; exact at 1 thread); one of several; non-`std::exception` types; failed `construct` → empty, no item runs; `run` / `construct` `noexcept`; serial use). `operator_exceptions` (7 cases): throwing scalar / vector source function (custom type, message) and `std::bad_alloc` from `evaluate`, × 6 operators × cache on / off × 1 / 16 threads × 3 grids (d4 L4 b0: parallel paths; d2 L1 b1: serial DSG interp / interplin paths; MI-set grid) → the same exception, next call bitwise the clean result; cached source functions (new cache per call; no-library branch prints a message, constructors covered by `cached_source_function_test`); user `NodeFamily` whose `getInterpolationMethod` (SG in-region, DSG index build), `InterpolationMethod::basisValues`, `QuadRule::genWeightsInplace` (SG weight table in-region, DSG index build) throw → `not_implemented_exception`, next call bitwise; a failing call on cached operator data keeps the entries and reuses them. A real `bad_alloc` of per-thread scratch is not safely testable (overcommit: zero-filling a huge buffer triggers the OOM killer, not `bad_alloc`); the helper test covers a throwing constructor in one thread.
- Results: debug `test --repeat 3` ✓ (v1 and final) · normal `--repeat 3` ✓ (final) · ASan full suite ✓ (v1; the final differs only by the named chunk function) · new suites 20/20 in debug · Python `results/WP-85/python_checks.py` ✓ at 1 and 16 threads (6 operators × scalar / vector × cache option × 2 grids: the callable's own exception, function reusable, bitwise result; `SG_PYTHON=1` debug build, which is what `lib/` now holds).

## Reference check
- `perf.py refcheck`: WARN (1 and 16 threads) — only the known `interp/sg/equi/b0/d2/L5/cos-shifted` (x2.34), identical in `WP-85-before`; outputs bitwise equal to before.

## Benchmarks (A = WP-85-before, B = WP-85-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread; 72 operator-level cases: 58 noise, 7 faster, 7 SLOWER; `micro.md`):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| quad/operator/equi/b0/d2/L16 | 99.83 ms | 100.77 ms | 0.991 | [0.987, 0.995] |
| quad/operator/equi/b1/d20/L4 | 106.71 ms | 106.59 ms | 1.001 | [0.995, 1.007] |
| dsg/operator/equi/b0/d5/L8 | 50.61 ms | 49.74 ms | 1.017 | [1.012, 1.023] |
| interp/sg/cc/b0/d1/L6 | 4.36 µs | 4.43 µs | 0.982 | [0.974, 0.990] |
| interplin/sg/equi/b1/d1/L10 | 1.33 µs | 1.36 µs | 0.971 | [0.954, 0.989] |
| interplin/dsg/equi/b1/d2/L16 | 7.60 µs | 7.64 µs | 0.997 | [0.984, 1.010] |
| interplin/dsg_vec/equi/b1/d2/L16/m4 | 15.44 µs | 15.56 µs | 0.991 | [0.981, 1.001] |
| interplin/dsg/equi/b1/d10/L5 | 88.33 ms | 88.46 ms | 0.998 | [0.992, 1.005] |
| expensive/quad_vec/dsg/cc/b1/d7/L4/m4/c1us | 22.28 ms | 22.24 ms | 1.001 | [0.997, 1.005] |

Tiny SG calls pay a fixed ≈ 30–40 ns per call (interplin/sg d1 L10: +115 instructions per call: capture object, optional scratch, rethrow check; `percall_instructions.md`). Helper alone: `micro/parallel/exception_capture/{captured,plain}/n1024` 16.32 / 16.37 ns per item (B only).

L2/L3 e2e (16 threads, full judged suite + `expensive/`; 73 `total`: 59 noise, 11 faster, 3 SLOWER; `e2e.md`):

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.974 s | 6.829 s | 1.021 | [1.015, 1.027] |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.536 s | 5.410 s | 1.026 | [1.019, 1.034] |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.297 s | 1.300 s | 1.010 | [0.975, 1.047] |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.596 s | 1.624 s | 0.980 | [0.965, 0.996] |
| interp/dsg/cc/b0/d10/L2/p8 | total | 400.50 ms | 394.31 ms | 1.016 | [1.012, 1.021] |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 272.24 ms | 273.68 ms | 0.989 | [0.966, 1.013] |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 570.43 ms | 571.50 ms | 1.019 | [0.963, 1.079] |

Sum of medians: suite A = 36.215 s, B = 35.862 s, saved = 353 ms (1.010x, placement, see above); `expensive/` 15.687 → 15.671 s (1.001x); cached 1.003 s → 999.5 ms · Full reports: `combigrid/perf/results/WP-85/`

| case | A | B | B/A | flag |
|---|---|---|---|---|
| interplin/dsg/equi/b1/d2/L16/p16384 | 18.3 MiB | 19.0 MiB | 1.039 | MEM+ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.6 MiB | 28.4 MiB | 0.959 | MEM- |

Geomean B/A = 1.005 · process floor A = 10.5 MiB, B = 10.8 MiB

## Attempts not kept
- v1: DSG interplin chunk body as a lambda inside `run`: GCC 15 kept `evaluateBlock` out of line → +8 % instructions per call (d2 L16: 49.4k → 53.5k scalar, 94k → 99.5k m4), micro `dsg_vec` d2 L16 m4 0.959 SLOWER (`micro-v1.md`). Kept as reports.
- v2: value type built once per thread outside the chunk loop: no change (99.5k).
- v3: `[[gnu::always_inline]]` on `evaluateBlock`: −2 % instructions, but 17 `interplin/dsg` reference values changed by 1 ulp (FMA contraction of `acc += w * v` in the new inlining context) → dropped for bitwise equality.
- v4 (final): named `evaluateChunk` function called inside `run`: inlining as before, instructions ≤ before, reference bitwise equal.

## Profile shift / follow-ups
- CLAUDE.md §6 updated in-session (owner 2026-12-04, "apply both bullets"): the OpenMP-exception gotcha now prescribes `ParallelExceptionCapture` (`run` per TG / row / chunk, `construct`, `rethrowIfFailed`; every thread reaches every worksharing construct; hot-loop body as a named function, compare `perf_reference` bitwise), and a separate bullet replaces the stale pre-WP-84 rule text (`getQuadRule(n, includeBoundary)` is pure virtual; every built-in family has rules with and without boundary nodes).
- Watch: wrapping a hot loop's caller in `run`'s lambda can change GCC's inlining and FMA contraction (v1 / v3); keep the body a named function and compare `perf_reference` bitwise.
- Outside the operator scope (audited after the measurements): `NodeStorage`'s line generation (user `genNodes*`) already captures per line (all lines run, first error by line index, failed lines erased) — deterministic and needs the per-line errors, so the helper does not fit; keep it. The MI-set / generation regions (CT coefficients ×2, `paretoMaxima` ×2, `downwards_closedness` (uses `cancel`), component-wise max, `populateMIVec`, `computeMetaValues`) call no user code; only `bad_alloc` of small scratch could terminate there → not worth wrapping. Future users: refinement indicator batches (WP-105 / 106), WP-80 grid evaluation (f in parallel).
- **Bug found (not exceptions, not fixed)**: `populateMIVec` (`complete_sparse_grid_generation.cpp:208`) maps partitions to thread IDs (`num_threads(part.size() − 1)`, partitions from `omp_get_max_threads()`). Inside a user's parallel region (nested parallelism off, the default) the team has 1 thread → only partition 0 is filled → **silently wrong grid**: `CompleteSGGenInstr(12, 6)` (17640 MIs) built inside `#pragma omp parallel` ≠ outside (`operator==` false, different quadrature); equal with `OMP_MAX_ACTIVE_LEVELS=2`. Fix: worksharing loop over the partitions as in `paretoMaxima` (`results/WP-85/nested_gen.cpp`). Also `multiindex_vector_component_wise_max.tpp` has the same pattern but is included nowhere (stale). Suggest a small bug-fix WP.
- Question for the owner: should a failed operator call still call `finishOperatorCall` (e.g. to flush cache values evaluated before the failure / report deferred cache errors)? Today it is skipped (as before for any exception); deferred cache errors then surface at the next call.
- Refinement (WP-102 / 105): the helper is internal, generic (any threads that join before `rethrowIfFailed`), no OpenMP dependency in its interface — ready for the indicator batches.
- Strict aliasing: the touched loops' cached raw pointers sit around opaque `evaluate` calls (still pay); nothing simplified.
- Master files `PLAN.md` / `STATUS.md` / `HISTORY.md` were modified in the tree at session start (the master's prompt bookkeeping); untouched by this session.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
