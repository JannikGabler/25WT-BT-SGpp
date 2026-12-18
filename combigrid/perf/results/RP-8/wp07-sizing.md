# RP-8: WP-07 sizing (generic barycentric formula, cached weights)

Snapshot rp-8 (14519d76d). Generic formula = `BarycentricFormula` (equi, cheb1), weights from
`tools::barycentricFormulaWeights` (O(n²) `log`, n `exp`, 2 allocations) on **every** call: SG `fillBasisValues` per
point × TG × dimension, DSG per index row × point, scalar / multi-output `interpolate` per 1D call.

## Cost per call vs. n (`barycentric-scan.md`, probe `barycentric_scan.cpp`, 1 t)

| n | 5 | 9 | 17 | 33 | 65 | 129 | 257 | 513 | 1025 |
|---|---|---|---|---|---|---|---|---|---|
| weights (= generic `basisValues` / `interpolate`) | 0.29 µs | 0.78 µs | 2.6 µs | 9.4 µs | 37 µs | 144 µs | 0.57 ms | 2.25 ms | 9.0 ms |
| cached weights `basisValues` (speed of light) | 18 ns | 23 ns | 42 ns | 79 ns | 155 ns | 321 ns | 632 ns | 1.27 µs | 2.5 µs |
| ratio | 18x | 36x | 64x | 121x | 244x | 450x | 899x | 1774x | 3573x |

Model: generic ≈ **8.6 ns · n²** (n ≥ 17; libm `log` ≈ 65–75 % of it), cached `basisValues` ≈ **2.45 ns · n** (one
division per node), cached scalar `interpolate` ≈ 1.5 ns · n. Equi and cheb1 identical (the cost depends on n only).

## Share in the judged e2e cases (16 t profiles; weights + `log` / `exp` + their PLT stubs + allocation)

| case (rp-8 total) | weights share of samples | ≈ time |
|---|---|---|
| interp/sg/cheb1/b0/d3/L6/p64 (22.3 ms) | 25.1 % (`barycentricFormulaWeights` 6.0, `log` 18.8, `exp` 0.3) | 5.6 ms |
| interp/sg/cheb1/b0/d5/L4/p64 (106 ms) | 1.4 % | 1.5 ms |
| interp/sg/equi/b0/d3/L5/p64 (7.5 ms) | 19.1 % | 1.4 ms |
| interp/dsg/equi/b0/d3/L5/p64 (6.6 ms) | 13.0 % | 0.9 ms |
| **sum** | | **≈ 9 ms ≈ 0.01 s** (RP-4: ≈ 0.003 s; WP-36: 0.42 s before WP-06) |

CPU-sample shares at 16 t (the d3 cases are 19–56 % libgomp / OpenBLAS: short processes); the wall-clock saving is of
the same order. Cases with cc nodes use the optimized formula (unaffected).

## Micro (1 t, `micro-rp-7-vs-rp-8.md` B side, `profiles/micro_interp_*`)

| case | time | weights share | with cached weights (est.) |
|---|---|---|---|
| `barycentric_1d/generic/n9` / `n65` | 829 ns / 37.6 µs | ≈ 97 / 99.8 % | 11 / 84.5 ns (`sol/…/generic_cached_weights`: 75x / 445x) |
| `basis_values_sg/equi/b0/d3/L5` | 294 µs | ≈ 87 % (`log` 66.6, weights 19.3, `exp` 1.7) | ≈ 40 µs (≈ 7x) |
| `basis_values_sg/cheb1/b0/d5/L4` | 306 µs | ≈ 78 % (+ `operator new` / `memalign` 5 %) | ≈ 70 µs (≈ 4.5x) |
| `global_tg/cheb1/b0/d5/L4` | 243 µs | ≈ 4 % | ≈ −10 µs |
| `interp/sg/cheb1/b0/d5/L4` / `interp/dsg/equi/b0/d3/L5` | 18.5 ms / 411 µs | < 1 % / ≈ 34 % | ≈ / ≈ 1.5x |

## Rough model for WP-110 (interpolation indicators on generic families)

Error contribution of a candidate MI ℓ with k active dimensions (ℓ_j > 0; inactive dimensions have one node:
trivial) at P test points: Δ_ℓ I(x) = Σ_{e ∈ {0,1}^k} (−1)^{|e|} I_{ℓ−e}(x) → per test point 2^k tensor grids, each
with k non-trivial basis-value calls and a tensor sum of Π_j n_j terms.
- Basis-value calls per MI: **P · k · 2^k** (k = 3, P = 100: 2,400; with 1,000 candidate MIs: 2.4 M calls).
- Cost per grid and point: generic **8.6 ns · Σ_j n_j²** vs. tensor sum ≈ 0.5–1 ns · Π_j n_j (SG `sumOverRows`
  class). The generic weights dominate whenever 8.6 Σ n_j² > Π n_j: always for k ≤ 2 (k = 2, n₁ = n₂ = n: 17 n² vs.
  n², 17x), for k = 3 below n ≈ 26 (levels ≤ 3 with doubling growth); cached weights make the tensor sum dominant.
- Example (k = 3, all n_j = 65, P = 100): generic weights 100 · 8 · 3 · 37 µs ≈ **89 ms per MI** (1,000 MIs ≈ 89 s,
  serial-equivalent) vs. cached 100 · 8 · 3 · 0.16 µs ≈ 0.38 ms per MI; the tensor sum itself ≈ 100 · 8 · 275k · ~0.7 ns
  ≈ 0.15 s per MI.
- Example (k = 1, n = 1025, i.e. level 9 in one dimension): generic 9 ms per call vs. 2.5 µs cached (3600x).
- Beyond WP-07: the 1D basis values depend only on (dimension, level, test point) — an indicator can compute them once
  per (dimension, level, point) for all MIs and their backward boxes (d · L_max · P calls in total), which removes the
  remaining O(n) part too.

**Conclusion**: judged gain ≈ 0.01 s (no ranking value on the suite); the value is WP-110 (indicator cost dominated by
generic weights by 1–2 orders of magnitude for k ≤ 2) and generic-family users at levels ≥ 6 (≥ 144 µs per call).
A weights cache keyed by the node line (WP-94) gives the 18–3600x per call; the SG `fillBasisValues` path also repeats
the same (dimension, level) line across TGs (per point), so a per-call (dimension, level) basis-value table would add a
further factor on SG interpolation.
