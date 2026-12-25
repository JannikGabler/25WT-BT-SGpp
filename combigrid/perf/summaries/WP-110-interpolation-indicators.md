# WP-110 — Refinement R7: indicator for interpolation (`DimAdaptRefInterpGainIndicator`)

Status: PROPOSED · Type: feature · Date: 2026-12-25 · Base commit: 20d2bf33d
Recommendation: accept — one generic indicator, works for every node family; up to four orders of magnitude smaller interpolation error where the quadrature gain
fails, 1.6x smaller on Genz functions; existing code neutral and bitwise unchanged. Owner: apply the two patches (below) and rehash.
Machine: `perf.py calibrate` ratios e2e 1.003 / 1.001 (burst / sustained), micro 0.997 / 0.998

## Change
- New public `DimAdaptRefInterpGainIndicator(f[, points])` (scalar / vector f; SG and DSG; `setOutputNorm`): error contribution = ranking =
  max over P points of |Δ_ℓ f|; P = 64 built-in pseudo-random points (SplitMix64, same on all platforms) or the user's own (domain coordinates).
- Key idea: Δ_ℓ f(x) = Σ_j f(p_j) Π_k d_k(j_k; x_k) with 1D **difference weights** of (U_l − U_{l−1}) U_l. One weighted sum over tensor grid ℓ: no backward box, no
  kept interpolants, no engine change. Nested: exactly the alternating sum. Non-nested: U_{l−1} applied to the interpolant of ℓ (approximation).
- Kept across calls: m values per MI + 1D weights (512 B per node and (dim, level)). First call on an unknown grid: only active MIs + root.
- Owner's decisions (stop 1 "all as recommended", stop 2 reviewed): `results/WP-110/{options,decisions}.md`.
- Python binding (one macro for both gains), C++ + Python example (borehole function), docs (CLAUDE.md §2 / §6 / §7, module-reference, python-bindings).
- Files (new): `dimension_adaptive_refinement/dim_adapt_ref_interp_gain_indicator.*`, `miscellaneous/dimension_adaptive_refinement/{increment_weight_table.*,
  interp_gain_scratch.hpp}`, `tools/dimension_adaptive_refinement/{increment_weights,interp_gain_tools}.*`, test, 2 examples. Changed: `constants.hpp`, umbrella header, two
  doc comments, `DimensionAdaptiveRefinement.i`, `perf_dim_adapt_ref_micro.hpp`, `perf_dimension_adaptive_refinement.cpp`.
- **After the owner's review** I changed one doc paragraph (header + module-reference): the final runs showed larger estimate factors at high d than stated.

## Gain vs. cost
- Max error of `interpolate` at 200 random points, cached f, CC, geometric mean relative to quadrature gain × 1/new points (`error-vs-points.md`):
  Genz (d = 2–100): quadrature gain 0.74, **interp gain 0.47**, interp × 1/new 0.60. So 1.6x better than the best quadrature variant; single rows vary (osc d10 / d50: equal or worse).
- Borehole (d = 8, 42 000 evaluations): quadrature gain **27 (stuck)**, interp gain **1.3e-3**: exactly linear effects integrate to 0 and are never refined.
- Tolerance: estimate / true max error median 3–5 (d = 100: 4–8, max 44): conservative. Quadrature gain: median 0.015, i.e. stops far too early.
- Refine time vs. quadrature gain (`pipelines.md`, 16 t): cheap f d10 1.40x, d50 1.15x, d100 0.67x; 1 µs f 0.87–1.22x. Deep 1D lines (d2, 1M points) 54 vs. 25 ms.
- Weak spots: non-nested weights O(P n²) per level once (2049 nodes: 75 ms serial, 13 ms at 16 t); vector f ≈ 0.2 µs per grid point for m = 16; equidistant nodes: follows
  the Runge divergence; a fixed sample of points can miss local features.
- Memory: indicator 0.16 / 1.35 / 2.3 MiB at d10 / 50 / 100 (quadrature gain 0.04 / 0.9 / 3.4); d2 with 13 levels 24 MiB. Existing cases: geomean B/A 1.003, no flag.
- API / functionality: one new class (agreed). Maintainability: ≈ 1000 new lines in src (about half docs); no special case per node family.

## Tests
- Pinning (unchanged code): all existing refinement suites, debug 3x + normal 1x ✓; they are unchanged.
- New `interp_gain_indicator_test.cpp` (12 cases): values == differences of `textbookInterpolate` interpolants for every family × offset 0 / 1 / 2 / none × domain × growth, d = 1–3
  (non-nested d = 3 only runs, no oracle: too slow); vector == scalar, SG == DSG, reuse / reset / copy, cached f once per point, threads 1 / 3 / 16 bitwise, exceptions, NaN.
- Results: debug 3x ✓ (reviewed code before the owner's formatting) · normal 3x ✓ · ASan full suite ✓ · Python: 5 scenarios bitwise == C++, keep-alive, raising callable ✓.

## Reference check
- `perf.py refcheck`: OK (195 / 0 / 0, 1 and 16 threads); `perf_reference` output byte-identical to before.

## Benchmarks (A = WP-110-before, B = WP-110-after)
L1 micro (1 thread; no source file on these paths changed, 1 % = code placement):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| dim_adapt_ref/refine_steps10 d10 / d50 / d100 | 14.62 / 71.35 / 119.6 ms | 14.96 / 70.54 / 118.6 ms | 0.983 / 1.011 / 1.008 | d10 [0.964, 1.003] |
| dim_adapt_ref/engine d10 / d50 / d100 | 7.18 / 32.8 / 65.1 ms | 7.10 / 32.7 / 64.4 ms | 1.004 / 1.005 / 1.009 | d10 [0.992, 1.017] |
| dim_adapt_ref/closure_insert d10 / d50 / d100 | 2.36 / 19.7 / 38.8 ms | 2.36 / 19.7 / 38.7 ms | 0.996 / 0.995 / 1.000 | noise |

L2/L3 e2e `^refine/` (16 threads): all 15 cases within noise or faster (total 0.990–1.017). Sums: `refine/` 1.237 → 1.230 s (1.006x), `refine/ expensive` 1.216 → 1.215 s (1.000x).
New micro cases (no "before"): `gain/{interp,quad}`, `interp_gain_weights` (`micro-new-cases.md`). No shared kernel changed → no full suite.
Peak memory: no MEM+ / MEM-; process floor A 10.5, B 11.0 MiB.

## Attempts not kept
- (a) surplus at the new points × 1/new: equally accurate (prototype 0.64 vs. 0.65), nested only, needs all values of ℓ, not faster. RMS over the points: equal, estimate less cautious (median 1.0).
- Exact increments for cheb1 by the backward box: errors within ≈ 5 %. 16 / 32 / 128 points: 1.11 / 1.05 / 1.00x the error of 128.
- Row buffer with block sums: 3x slower (GCC does not vectorize). Level-sized temporaries for the weights: d2 126 instead of 54 ms (serial page faults).

## Profile shift / follow-ups
- **For the owner**: `results/WP-110/interp-refine-cases.patch` (2 e2e, 2 reference cases, README lines) and `noise-interp-refine.patch`; tried on copies (`patched-cases.md`): spread ≤ 4.4 %,
  reference records equal at 1 / 16 threads. `reference-values.patch` adds their two records
  to `reference.jsonl` (195 → 197, refcheck 197 OK with it). After applying: `perf.py protect --authorized-by-owner`.
- WP-129: both gain indicators now have the same `setOutputNorm` and scalar / vector handling (≈ 25 lines); a common base fits there.
- Prompt question 1: the `MIRecordMap` functions `find(mi)`, non-const `find`, both single-value `insert`s, `size`, `recordWidth` are still used by tests only; both gains use `find(context, idx)` and
  `insert(context, idx, span)`. They could go (tests' `SyntheticIndicator` needs adapting).
- Prompt question 2: no second user for `misc::SharedCache`: the weights depend on the indicator's points and live as long as the indicator.
- Possible later: indicator for `interpolateLinear` (same weights with hat functions; not measured).
- Documentation backlog: why the quadrature gain fails for interpolation (borehole example); a function that is 0 at the root's points meets any relative tolerance at once (all gain indicators);
  the difference-weight formula; `textbookInterpolate` underflows from 1025 nodes per line (owner: no issue, code to read).

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`)
