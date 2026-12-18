# WP-94 — `InterpolationMethod` on spans (`basisValues`, extended in-session to `interpolate`)

Status: PROPOSED · Type: refactoring / clean-up · Date: 2026-12-18 · Base commit: 7f51fd3eb
Recommendation: accept. All node / value / output parameters of `InterpolationMethod` are now views: the SG per-TG node copy and the DSG index's node copies are gone. Results are bitwise identical and performance is neutral or slightly better (suite 1.010x, no significant regression).
Machine: `perf.py calibrate` ratios e2e 1.002 / 0.999, micro 0.995 / 0.999 (burst / sustained)
Scope: as prompted (`basisValues`), plus the owner's in-session decision (2026-12-18) to move `interpolate` (both overloads) and `hasTrivialResult` to spans as well, and to remove the unused value-type helpers. The first variant (`basisValues` only, snapshot `WP-94-after-v1`, reports `*-v1`) measured the same.

## Change
- **Public interface** (owner 2026-12-18: option (a) for `basisValues`, extension in-session): every parameter of `InterpolationMethod` that was a vector or a raw pointer is now a `std::span`:
  - `interpolate(double pos, std::span<const double> nodes, std::span<const double> values)`;
  - multi-output `interpolate(pos, nodes, values, size_t nOutputs, std::span<double> out)` (`out` was `double*`; size asserted);
  - `basisValues(pos, std::span<const double> nodes, std::span<double> out)`;
  - protected `hasTrivialResult` (both) and `hasTrivialBasisValues`.

  Both barycentric formulas follow, including the private `evaluateFormula` / `barycentricFormula`, as does the internal `tools::barycentricFormulaWeights`. The arithmetic is unchanged. The default `basisValues` now probes `interpolate` directly on the span (WP-94's first variant needed one node copy). The default multi-output `interpolate` still gathers the strided values of each output into a buffer (necessary: node-major layout); its `TODO` is replaced by that explanation.
- Class docs: a brief intro, a `@warning` (views valid only during the call, no keeping pointers, concurrent calls), the conversion note (vectors convert; braced lists do not before C++26) and an `@code` subclass example. The `hasTrivialResult` doc now lists the cases it actually handles (0 / 1 / 2 nodes, on a node).
- SG `global_interpolation::fillBasisValues` passes `unitTG.nodesInDim(dim)` (the `NodeStorage` line) directly. `GlobalInterpScratch::nodes1D` is removed.
- `DSGGlobalInterpIndex` holds the `NodeLine` handles of its rows (`rowLines_`) plus one span per row (`rowNodes_`) instead of `std::vector<std::vector<double>>` copies:
  - `nodes(row)` returns `std::span<const double>`;
  - `memoryBytes()` counts handles + spans; the shared lines are not counted (documented);
  - the lines stay valid after `NodeStorage::clear()`;
  - this completes D5.
- Removed: `misc::ScalarValues::interpolate` / `misc::VectorValues::interpolate` (no callers since WP-06), with their interface bullet and include.
- Also: copyright banners added to `tools/.../barycentric_formula.{hpp,cpp}`, which had none; the `.cpp` now includes its own header.
- Python: nothing to change, because `InterpolationMethod` is not wrapped (`getInterpolationMethod` is `%ignore`d). Docs: `claude/module-reference.md` (signature, value types, DSG index, scratch; also corrects the outdated claim that the global interpolation calls the multi-output `interpolate`). CLAUDE.md does not mention these signatures.
- Files:
  - interface: `operators/global_interpolation/methods/{interpolation_method,default_methods/barycentric_formula,default_methods/optimized_barycentric_formula}.{hpp,cpp}`;
  - operators: `tools/operators/global_interpolation/{global_interpolation_tools,deltas_sparse_grid_global_interpolation_tools}.cpp`, `tools/.../interpolation_methods/default_methods/barycentric_formula.{hpp,cpp}`;
  - data structures: `miscellaneous/data_contexts/deltas_sparse_grid_global_interpolation_index.{hpp,cpp}`, `miscellaneous/data_scratches/global_interpolation_scratch.hpp`, `miscellaneous/operators/value_types/{scalar,vector}_values.hpp`;
  - `benchmarks/perf/perf_micro.cpp`, tests (below), `claude/module-reference.md`.

## Gain vs. cost
- Goal reached: no node copy left on the SG / DSG global-interpolation paths, and no vector copy left anywhere in `InterpolationMethod` except the inherent per-output gather. The index holds no node vectors. Less code: −1 scratch member, −1 parameter, −2 unused helpers.
- **Copy share of `interp/sg`** (L1, 1 thread, per call = `basis_values_sg` A − B against `micro/interp/sg`):

  | case | copy cost per call | `interp/sg` per call | share |
  |---|---|---|---|
  | cc d8 L2 | 6.1 µs | 126.6 ms | 0.005 % |
  | cc d5 L5 | 18.8 µs | 62.7 ms | 0.03 % |
  | cc d2 L12 | 12.7 µs | 12.9 ms | 0.10 % |
  | cc d2 L4 | 0.25 µs | 26.7 µs | 0.9 % (matches the operator's 1.010–1.016x) |

  So the copy is negligible except on tiny grids.
- Performance:
  - e2e suite (`^(expensive/)?interp/`) 4.938 → 4.891 s (1.010x); `interp/sg/cc/b0/d5/L6` 1.014x (faster), all other cases within noise; `expensive/` 1.000x.
  - L1: SG basis-value fill on cc 1.09–1.47x, DSG index build 1.06–1.13x.
  - Two reproducible micro `SLOWER`s, neither on a judged path:
    - `basis_values_sg/equi` 0.990: code placement, see "Attempts not kept".
    - `barycentric_1d/opt_cc/n9` 0.984 (+0.5 ns per call), the scalar `interpolate` in isolation. `perf stat`: ≈ +3 % instructions. GCC no longer inlines `hasTrivialResult` there (the function shrank from 0x6da to 0x1f2 B). No operator calls `interpolate` (since WP-06), so the operators and e2e do not see it.
- Memory:
  - e2e peak RSS geomean 1.000. One `MEM-`: `interp/sg/cc/b0/d2/L12/p64` 15.0 → 14.4 MiB (0.959). That is the per-thread `nodes1D` scratch: 16 threads × up to 8195 doubles.
  - Kept DSG index (real heap incl. the lines it now holds, `micro/crosscall/interp_dsg/build` counter, first-variant run, same index code): cc d2 L12 834 → 672 KB (−19 %), cc d7 L4 32.7 → 28.2 KB (−14 %), equi d3 L5 17.8 → 15.3 KB (−14 %), cc d10 L2 13.2 → 12.8 KB (−3.5 %). One line per (family, level) is shared across dimensions, instead of a copy per (dim, level).
- API / functionality: the owner-agreed changes (above):
  - User subclasses must change the parameter types of their overrides (compile error with `override`, no silent breakage).
  - Callers passing `std::vector`s are unaffected. Braced lists (`{0.5}`) no longer convert, and multi-output calls with `out.data()` must pass the vector / a span.
  - Python unaffected.
- Maintainability: one consistent, copy-free interface. Convenient for WP-110: per-TG / per-MI basis values or interpolants straight from the grid's lines, no scratch vectors. Nothing blocks it.

## Tests
- Pinning tests (passed on the unchanged code, debug ×3):
  - `basis_values` (all), `barycentric_formula` / `optimized_barycentric_formula` (scalar `interpolate`), `vector_interpolation` (multi-output default + overrides, user `LagrangeMethod`), `interpolation_kernel_pinning`;
  - `deltas_sparse_grid_global_interpolation` (all, incl. `Index_Rows_*`), `grid_nodes_pinning/DSG_Global_Interp_Index_Has_The_Regular_Nodes` (index nodes bitwise), `operator_exceptions` (user method throwing in `basisValues`), the thread-count / textbook-oracle interpolation tests.
- New, written before the change:
  - `user_interpolation_method/{Forwarding_User_Method_Gives_The_Built_In_Results, User_Method_With_Default_Basis_Values}`: user family + method in SG and DSG `interpolate`, scalar + vector, d 1–3, b0 / b1, unit / shifted. The forwarding method gives bitwise the built-in results and is called; the probing default matches within 1e-12.
  - `deltas_sparse_grid_global_interpolation/Kept_Index_Survives_Clearing_The_Node_Storage` (custom storage cleared between calls: bitwise equal).
- New after the change:
  - `user_interpolation_method/Methods_Take_Views_Of_Node_Lines_And_Buffers`: scalar / multi-output `interpolate` and `basisValues` on a storage line and on a subspan of a larger buffer give bitwise the vector results; the output span's neighbours stay untouched; cc + equi, n = 3–17.
  - `Index_Memory_Holds_No_Node_Copies` (d1 L12 cc b0 / b1: (sizeof(GPCntType) + 8) · Σn ≤ `memoryBytes()` < that + 8 · Σn; fails with copies).
  - `DSG_Global_Interp_Index_Has_The_Regular_Nodes` also checks that `index.nodes(row).data()` equals the storage line's data (no copy).
- Adapted to the signatures: the user methods in `operator_exceptions_test`, `vector_interpolation_test`, `basis_values_test`, `user_interpolation_method_test`; `out.data()` → `out` in `vector_interpolation_test`; braced lists → `std::vector` in `basis_values_test`.
- Results (final state): debug `test --repeat 3` ✓ · normal `--repeat 3` ✓ · ASan ✓ (memory-capped) · Python: `SG_PYTHON=1` rebuild ✓, all 14 `examples/python/` ✓ (no binding change: `InterpolationMethod` is not wrapped)

## Reference check
- `perf.py refcheck`: WARN (1 and 16 threads). These are the 3 **pre-existing** `cos-shifted` WARNs (`interp/dsg/equi/b0/d1/L6` ×1.45, `interp/sg/equi/b0/d2/L5` ×2.34, `interp/dsg/equi/b0/d2/L5` ×1.46), identical for `WP-94-before`. `perf_reference` outputs before / after are **bitwise identical** at 1 and 16 threads (158 cases; `reference-diff.txt`; also for the first variant).

## Benchmarks (A = WP-94-before, B = WP-94-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread; 45 cases `micro.md`, 8-round recheck `micro-recheck.md`):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| interp/basis_values_sg/cc/b0/d8/L2 (new) | 19.06us | 13.04us | 1.469 | [1.457, 1.481] |
| interp/basis_values_sg/cc/b0/d5/L5 (new) | 73.84us | 55.26us | 1.333 | [1.323, 1.344] |
| interp/basis_values_sg/cc/b0/d2/L12 (new) | 147.65us | 135.13us | 1.092 | [1.088, 1.096] |
| interp/basis_values_sg/cc/b0/d2/L4 (new) | 1.33us | 1.13us | 1.173 | [1.156, 1.190] |
| interp/basis_values_sg/equi/b0/d3/L5 (new; 8 rounds) | 292.50us | 295.28us | 0.990 | [0.985, 0.996] |
| interp/basis_values_sg/cheb1/b0/d5/L4 (new; 8 rounds) | 306.92us | 306.17us | 1.003 | [0.998, 1.009] |
| interp/barycentric_1d/opt_cc/n9 (8 rounds) | 31.9ns | 32.4ns | 0.984 | [0.982, 0.987] |
| interp/barycentric_1d/opt_cc/n65 (8 rounds) | 196.5ns | 196.5ns | 1.001 | [0.999, 1.004] |
| interp/sg/cc/b0/d2/L4 | 26.58us | 26.31us | 1.010 | [1.006, 1.013] |
| crosscall/interp_dsg/build/cc/b0/d2/L12 | 1.04ms | 914.95us | 1.131 | [1.122, 1.140] |
| crosscall/interp_dsg/build/cc/b0/d7/L4 | 30.41us | 28.70us | 1.059 | [1.044, 1.075] |
| other 34 (sg / dsg / vec operators, global_tg, generic barycentric_1d, crosscall calls / builds) | | | 0.992–1.087 | noise or faster (builds) |

L2/L3 e2e (16 threads, `total`; `operator` equal within 0.001; 5 rounds, `e2e.md`):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| interp/sg/cc/b0/d10/L2/p8 | 1.623s | 1.616s | 1.009 | [0.992, 1.027] |
| interp/sg/cc/b0/d7/L4/p16 | 990.38ms | 969.26ms | 1.031 | [0.979, 1.086] |
| interp/sg/cc/b0/d5/L6/p64 | 1.119s | 1.105s | 1.014 | [1.009, 1.020] |
| interp/sg/cheb1/b0/d3/L6/p64 | 22.19ms | 22.28ms | 0.992 | [0.961, 1.023] |
| interp/dsg/cc/b0/d10/L2/p8 | 392.02ms | 391.72ms | 0.998 | [0.982, 1.014] |
| other 12 suite + 6 `expensive/` cases | | | 0.997–1.035 | noise |

Sum of medians: suite A = 4.938 s, B = 4.891 s, saved = 46.8 ms (1.010x) · `expensive/` 2.211 → 2.210 s (1.000x) · cached 72.14 → 72.22 ms · Full reports: `combigrid/perf/results/WP-94/` (first variant: `*-v1`)

Peak memory: geomean B/A = 1.000, 0 MEM+, 1 MEM− (`interp/sg/cc/b0/d2/L12/p64` 15.0 → 14.4 MiB, 0.959: the removed per-thread node scratch); largest B/A `interp/sg/cc/b0/d5/L6/p64` 12.7 → 12.9 MiB (1.018x, inside its spread) · process floor A 10.5 MiB, B 10.7 MiB

## Attempts not kept
- First variant (`basisValues` only), extended on the owner's decision. Same results: suite 1.008x, bitwise reference, the same placement effect on the generic formula (`*-v1`).
- Generic-formula slowdown checked (both variants): `perf stat` on `basis_values_sg/equi`: B runs 0.3–0.7 % fewer instructions but +1.2 % cycles and +45 % branch misses. `perf record -e branch-misses`: the extra misses are in libm's `__ieee754_log_fma` with identical inputs, i.e. branch-predictor aliasing from moved code (placement), not a codegen change in the WP's loops (`barycentricFormulaWeights` got smaller: 0x9e4 → 0x863 B). e2e `interp/sg/cheb1/b0/d3/L6`: first variant 0.993 / 0.995 (8 rounds), final 0.992 (noise).
- `opt_cc/n9` +0.5 ns: not chased. Forcing the inlining back (attributes / header-inline `hasTrivialResult`) would only serve a 1D call that no operator makes.

## Profile shift / follow-ups
- Generic formula (equi / cheb1): `barycentricFormulaWeights` recomputes O(n²) log-space weights per `basisValues` / `interpolate` call. In `micro/interp/basis_values_sg/equi` it takes ≈ 85 % of the cycles (`perf record`: libm `log` ≈ 62 %, the function itself 23 %). Caching the weights per (family, n), e.g. in the node line or the method, would remove it from interpolation and from WP-110's per-MI basis values (existing TODO in the code). Candidate WP.
- The SG basis-value fill is ≤ 0.1 % of `interp/sg` from d ≥ 2 L ≥ 5 (RP-6 confirmed). Only tiny grids (d2 L4, d3 L3: ≈ 1 %) gain.
- The multi-output `interpolate` keeps `nOutputs` next to the sized `out` span (redundant, asserted equal). Dropping it would be a further interface change, left as it is.
- Docs (backlog): all `InterpolationMethod` inputs are read-only views valid only during the call, and calls may run concurrently; braced lists do not convert to `std::span` before C++26. The DSG index keeps its regular unit lines alive (shared with SGs of the same family, not counted in `memoryBytes()`). `interpolate` is not on any operator path since WP-06 (only `basisValues` is).

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep combigrid/tests/operators/global_interpolation/interpolation_methods/user_interpolation_method_test.cpp` to keep the user-method test; with the old signatures, its overrides must take `const std::vector<double>&` again and `Methods_Take_Views_Of_Node_Lines_And_Buffers` must go)
