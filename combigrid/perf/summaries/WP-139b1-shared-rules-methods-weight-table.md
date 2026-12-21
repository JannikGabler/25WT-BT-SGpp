# WP-139b1 — Re-design part 1: shared handle, `NodeSet`, stateless rules / methods, one kernel, `NodeWeightTable`

Status: PROPOSED · Type: refactoring / clean-up (agreed breaking changes, WP-138 plan) · Date: 2026-12-21 · Base commit: 2cc8d103c
Recommendation: accept — design of plan §4 steps 1–2 implemented, src −856 / tests −417 lines, all tests green, Python builds; cc without boundary nodes accurate and fast again at high levels; suite 0.997x with no judged case beyond 1 %; owner decision needed on two allocator-state effects (below).
Machine: `perf.py calibrate` ratios e2e 1.001 / 0.998, micro 1.001 / 1.001 (start); e2e 0.999 / 0.999, micro 0.996 / 0.997 (before the final A/B)

## Change
- **Concepts** (plan §2): `SharedObject<Base>` (`miscellaneous/shared_object/`; implicit from a derived object, `==` = same object; `equals` comes with families in 139b2); `NodeSet` (`node_families/node_set.*`: family pointer, inner count, boundary choice, node cache; `nodes()` fetches the line on the first call only, `==`); `QuadRuleBase` / `InterpolationMethodBase` with `genWeights(const NodeSet&, out)`, methods also `basisValues(x, nodes, weights, out)`; handles `QuadRule` / `InterpolationMethod`. `NodeFamily::getQuadRule()` (pure) / `getInterpolationMethod()` (default: generic formula) take no arguments; built-ins return copies of one function-local static handle.
- **Rules**: one class per family (`EquidistantQuadRule`, `SecondTypeChebyshevQuadRule`, `FirstTypeChebyshevQuadRule`); the formulas and their docs moved (`git mv`) to functions `tools::quadrature::gen{Simpson,Trapezoidal,FejerSecond,FejerFirst[FFT|Naive]}Weights` next to `genClenshawCurtisWeights`. Quadrature weights bitwise unchanged.
- **Methods / kernel**: `BarycentricFormula` (generic O(n²) weights, `tools::genBarycentricWeights(nodes, out)`; equidistant nodes) holds the one `basisValues` kernel (trivial cases, w_i/(x−x_i), × inverse of the sum); `SecondTypeChebyshevBarycentricFormula` (with boundary (−1)^i halved at the ends, without (−1)^i x_i(1−x_i) from the nodes) and `FirstTypeChebyshevBarycentricFormula` (closed forms from the angles) override `genWeights` only. Measured choice (`proto/closed_form_accuracy.txt`): cheb1 with boundary from nodes loses accuracy (2.2e-11 at 1025, 1.5e-5 at 2^20 nodes vs. ≤ 7.9e-13 from sines); cc without boundary from nodes is as accurate as sines and needs no sine.
- **`misc::NodeWeightTable`** (from `QuadWeightTable`, `git mv`): rows per distinct regular `NodeSet` of a grid of either type (linear search, few rows), weight function passed in, all rows in one block allocated by the constructing thread, largest row first via `computeAllRows` (`omp for nowait`, skipped when all rows are computed), per-row mutex instead of `call_once` (a failed row is recomputed; `call_once` hangs after an exception on some platforms, GCC PR 66146). Users: SG quadrature (key `"quadrature weights"`), SG `interpolate` (`misc::GlobalInterpContext` = methods per dimension + table, key `"interpolation weights"`), DSG `interpolate` (in `DSGGlobalInterpIndex`), DSG quadrature (`comp1DWeights`: rows shared by dimensions). No barrier before the TG loops.
- **Options**: SG `interpolate` takes `GlobalInterpolationOptions` (last, defaulted; on by default; also the vector overloads); SG quadrature stays off, DSG on.
- **Removed**: `misc::InterpMethodTable`, `BarycentricWeightCache` + getter + key + hash + policy + its constants, `InterpolationMethod::interpolate` / `hasTrivial*`, the 7 rule / method getters (`getXxxQuadRule`, `getBarycentricFormula`, `getOptBarycentricFormula`). `clearGlobalCaches()` and `misc::SharedCache` stay. `QuadWeightsPerLevel` keyed by `NodeSet` (linear search). `perf_micro.cpp` / `perf_interp_{explore.cpp,sol.hpp}` adapted (no protected or pre-existing benchmark uses the changed API — checked: grep over all protected files); new micro cases `micro/interp/sg_fresh_table/…`, `micro/crosscall/interp_sg/…` (after only); `sg_cold` now passes option off (meaning kept: no data from earlier calls).
- Docs: CLAUDE.md (§2 rules / methods, cross-call cache, §6 gotchas), `claude/module-reference.md`, `claude/python-bindings.md`, `combigrid.i` (span overload `%ignore` with the new option, comment). The owner edited during the session (kept): parameter rename `nodes` → `nodeHandler` in `QuadWeightsPerLevel::extend`, a `TODO` question in `global_interpolation_tools.hpp`.
- Files: 97 files under `src/` (15 fewer files: 337 → 322), 30 test files, 3 benchmark files; list: `git status`.

## Gain vs. cost
- **Code**: src +1628 / −2484 (net **−856**), tests +1158 / −1575 (net −417), benchmarks +138 / −85 (`.cpp` / `.hpp`, `git diff --numstat`). Operators fetch one object per call; one kernel instead of three `basisValues` / six `interpolate` variants.
- **Accuracy / first calls** (`cold-warm-{before,after}.txt`, d1, error max over x ∈ {0, 1, 4e-4, 0.32, 0.77}; 16 t): cc without boundary L12 85 ms / 2.4e-10 → **0.30 ms / 5.6e-15**, L14 1.35 s / 2.0e-8 → **1.0 ms / 1.6e-14**, L16 21.6 s → 5.4 ms / 6.7e-14; cheb1 with boundary L13 1.2e-10 → 8.4e-15 (cold 339 → 2.5 ms); warm calls unchanged (L12 0.18 ms). DSG at the domain ends stays at 1.6e-11 (L12) / 1.4e-10 (L14) / 1.5e-9 (L16): its delta-order plain sum (follow-ups).
- **Memory**: e2e geomean B/A 1.002; MEM+ `refine/sg/cc-gauss/b1/d100/…/s10/n2M/cheap` 30.3 → 35.4 MiB, `…/bnone/…/n1M` 51.7 → 54.8 MiB, `quad/dsg/equi-exp/b0/d3/L16` 45.4 → 46.8 MiB. heaptrack of the d100 case: identical peak heap (18.13 MB) and allocation count (21,965 vs. 21,959) → arena layout, not data. Kept by SG `interpolate` (`kept-bytes.txt`): cc d10 L2 1.0 KB, d7 L4 1.6 KB, d5 L6 3.3 KB, d3 L9 18 KB, d2 L12 133 KB, d2 L20 33.6 MB; DSG index +25 % (d2 L12 528 → 661 KB).
- **API** (agreed in WP-138): breaking for custom rules / methods / the families' getters; `InterpolationMethod::interpolate` and the weight cache gone; new SG option, on. Python: unchanged usage + the option.
- **Results**: quadrature of all families, multilinear interpolation and cc interpolation with boundary nodes **bitwise unchanged** (pin program: 11,900 values × 2 thread counts; `perf_reference` 1 / 16 t). Changed: cc without boundary (more accurate), equi / cheb1 interpolation in the last bits — amplified where the interpolant is ill-conditioned (equi extrapolation, error ~1: 1.9 → 3.6; `pin-errors.txt`; errors keep their order everywhere, cc bnone / cheb1 improve).

## Tests
- Pinning (unchanged code, debug ×3): the whole suite; `pin/pin_operators.cpp` (all operators, SG / DSG, scalar / vector, offsets 0–3 + none, linear growth, mixed families, unit / shifted; hexfloat, 1 / 16 t identical) + `pin-compare.txt`, `pin-errors.txt`.
- New: `node_weight_table_test` (rows shared, eager / lazy from 16 threads, a failing row releases 8 waiting threads and is recomputed), `custom_rule_and_family_test` (family with nodes + custom interpolatory rule only, default method; `NodeSet` generates no nodes for the built-in rules, lazy / shared `nodes()`; `==`), `high_level_interpolation_accuracy_test` (cc bnone L12–14 SG ≤ 1e-12 incl. x = 0 / 1, DSG ≤ 1e-9; cheb1 L12–13), cases in `cross_call_operator_data_test` (both SG tables kept, both orders, after `refine`, on / off bitwise, distinct keys), `operator_exceptions_test` (method `genWeights` throwing in the region; SG interpolate with the option), `generic_formula_operators_test` (SG option off), `clear_global_caches_test` (kept SG weights survive).
- Replaced: `barycentric_weight_cache_test` (removed with the class; weights bitwise those of the nodes → `basis_values_test` / `barycentric_formula_test` closed form = generic, `grid_nodes_pinning_test`; computed once per node set → `node_weight_table_test`; outlives clearing → `clear_global_caches_test`); `optimized_barycentric_formula_test` + `barycentric_formula_test` (copies per family) → one table-driven `barycentric_formula_test` (trivial cases, nodes, polynomial reproduction incl. extrapolation, closed = generic weights); `user_interpolation_method_test` (forwarding method bitwise; piecewise-linear method = `interpolateLinear`); multi-output `interpolate` suite in `vector_interpolation_test` removed (function removed); rule tests use the formula functions + family-rule-equals-formula cases.
- Results: debug `--repeat 3` ✓ · normal `--repeat 3` ✓ · ASan ✓ (24 affected suites, `asan.txt`) · Python ✓ (`SG_PYTHON=1`, `python-check.txt`: option on / off equal, both tables, L14 3.3e-14; 14 / 14 examples).

## Reference check
- `perf.py refcheck`: WARN (1 and 16 t), the 3 known `cos-shifted` equi cases (x1.45 / x1.95 / x1.56; before x1.45 / x2.34 / x1.46), no FAIL. `perf_reference` before vs. after: 12 of 158 cases changed, all equi / cheb1 interpolation (cheb1 ≤ 1.2e-13 rel.), quadrature and cc bitwise (`reference-diff.txt`).

## Benchmarks (A = WP-139b1-before, B = WP-139b1-after; speedup = A/B, > 1 is faster)
L1 micro, 206 cases `quad/ interp/ quadrule/ node_storage/ gen/` (`micro.md` 1 t, sum 1.000x; `micro-t16-openblas1.md` 16 t, sum 0.999x):

| case | t | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| interp/basis_values_sg/cc/b0/d5/L5 | 1 | 51.4 µs | 45.4 µs | 1.130 | [1.068, 1.194] |
| interp/basis_values_sg/cheb1/b0/d5/L4 | 1 | 19.8 µs | 21.4 µs | 0.917 | [0.897, 0.937] |
| interp/sg/equi/b0/d2/L1 | 1 / 16 | 3.67 / 5.34 µs | 3.34 / 6.74 µs | 1.099 / 0.803 | [1.092, 1.107] / [0.769, 0.840] |
| interp/sg/cc/b0/d1/L0 | 1 / 16 | 1.66 / 7.18 µs | 1.66 / 7.28 µs | 0.994 / 0.982 | noise / noise |
| interp/sg/cc/b0/d2/L1 | 16 | 4.75 µs | 6.84 µs | 0.692 | [0.659, 0.726] |
| interp/sg_fresh_table/equi/b0/d2/L7 (option off) | 1 / 16 | 274 / 45 µs | 1040 / 936 µs | 0.259 / 0.048 | [0.248, 0.270] / [0.047, 0.050] |
| interp/barycentric_1d/opt_cc/n9 (weights per call) | 1 | 32.6 ns | 72.1 ns | 0.451 | [0.449, 0.453] |
| quad/operator/cc/b0/d2/L16 | 16 | 18.7 ms | 17.2 ms | 1.094 | [1.051, 1.139] |
| quad/operator/cc/b0/d3/L8 (recheck, 8 rounds) | 16 | 383 µs | 398 µs | 0.970 | [0.952, 0.987] |
| quad/process_tg_scalar_x_m/equi/b0/d2/L16/m4 | 1 | 25.07 ms | 25.29 ms | 0.991 | [0.987, 0.995] |

L2/L3 e2e, full suite (16 t, `e2e.md`; refine d100 recheck 8 rounds `e2e-refine-d100-r8.md`):

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| quad/sg/cc-uq/b0/d7/L7 | total | 695.7 ms | 690.9 ms | 1.007 | [1.001, 1.013] |
| quad/sg/equi-exp/b0/d10/L4 | total | 904.3 ms | 910.3 ms | 0.994 | [0.988, 1.000] |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.609 s | 1.612 s | 0.999 | [0.994, 1.004] |
| interp/dsg/cc/b0/d10/L2/p8 | total | 392.2 ms | 395.7 ms | 0.991 | [0.988, 0.995] |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 104.3 ms | 104.2 ms | 1.001 | [0.988, 1.014] |
| quad/sg/cc-uq/b0/d2/L20 (no barrier before the TG loop) | total | 442.0 ms | 443.3 ms | 1.015 | [0.876, 1.176] |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap (8 rounds) | refine | 155.5 ms | 164.2 ms | 0.940 | [0.906, 0.975] |

Sums: suite 35.247 → 35.340 s (0.997x) · `expensive/` 15.678 → 15.680 s (1.000x) · `expensive/ cached` 0.998x · `refine/` 1.239 → 1.257 s (0.986x) · `refine/ expensive` 0.993x · peak memory geomean 1.002, 3 MEM+ (above), floor 10.8 / 10.8 MiB · reports: `combigrid/perf/results/WP-139b1/`

## Attempts not kept
- Rows allocated by the computing threads (as `QuadWeightTable`) and a per-call `std::vector` of methods: kept by design changes that also simplify (one block; methods inside the cached object), not for speed — neither removed the tiny-grid effect below.
- Barycentric weights of cheb1 with boundary computed from the nodes: up to 1.5e-5 error at 2^20 nodes → sines.

## Profile shift / follow-ups
- **Owner decision: tiny SG grids at ≥ 2 threads** (+1.4–2.5 µs on 3–8 µs calls, e.g. cc d2 L1 16 t 4.75 → 6.84 µs; 1 t neutral or faster). Same effect as WP-07's unexplained "slow mode", now explained (`proto/tiny_call_split.txt`): the calls make fewer allocations than before (20 vs. 23 per call, `count.so`), but they overflow glibc's tcache (7 chunks per size class) for SG++'s global aligned `operator new` and fall to the slow `_int_memalign` path (callgrind: 2.3x instructions, all in malloc). With `GLIBC_TUNABLES=glibc.malloc.tcache_count=64` B is faster than A (2.85 vs. 2.99 µs, 2 t); without tcache A is the slow one. Proposed WP: allocation-free per-thread scratch of the SG global interpolation (thread-local reuse), which removes the mode for both binaries.
- `refine/sg/…/d100/…/s10` 0.94x and +5 MiB RSS: same heap and allocations (heaptrack), only arena layout; also recorded in WP-07 / WP-136 for these cases. Re-measure with the scratch WP above.
- Option off / cleared caches on equi grids: weights per call (O(n²)), e.g. `sg_fresh_table/equi/d2/L7` 0.27 → 1.04 ms (16 t 45 µs → 0.94 ms: one row per thread at most); the default (kept) path is unaffected. A wrapper rule with a cache (plan "weight caches later") would restore sharing across grids.
- DSG `interpolate` at the domain ends without boundary nodes: plain sum in delta order loses ~n·eps (1.4e-10 at L14 vs. SG 1.6e-14): the known "compensated combination" item of the DSG interpolate (CLAUDE.md §6).
- `micro/gen/mivec_dsg/cc/b1/d20/S10/n300` 16 t 1.03 → 1.63 ms (reproducible in the micro process, generation code untouched; e2e generation of the same set neutral 1.69 → 1.72 ms): process mode of the micro binary.
- WP-60: DSG quadrature now computes each distinct row once (shared by dimensions, `comp1DWeights` on the table); what remains is the per-(dim, level) gather into delta order (one copy per dimension) → close WP-60 or reduce it to "share the gathered rows" (expected gain < 0.02 s as before).
- 139b2: `NodeSet` / kept tables hold `NodeFamily*` (interim); `SharedObject::operator==` gets `Base::equals` for families; `QuadWeightsPerLevel` → table rows.
- Documentation backlog: per rule / method the fitting node sets (now in the headers); `NodeSet::nodes()` first call not thread-safe (copies are); custom rules / methods C++ only; why DSG is less accurate at the ends; the tcache / aligned-new interaction (measurement note for LESSONS.md).

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply --keep combigrid/perf/PLAN.md combigrid/perf/STATUS.md combigrid/perf/HISTORY.md` (keeps `summaries/` and `results/`; the three files are the master session's staged edits)
