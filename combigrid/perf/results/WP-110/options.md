# WP-110 — options for stop 1 (interpolation indicators)

Prototype only (`proto/`, on the public indicator interface; no library change). Error = max |f − interpolant| at 500–1000 fixed-seed
validation points (other seed than the indicator points), values cross-checked against the library's `interpolate` at two points per
run (no mismatch in about 2200 runs). maxBulk 64, doubling growth. Full tables: `error-vs-points-prototype.md`; raw: `raw/`.

Candidates: (a) `surpmax` = max of the surplus over all new points (nested only); (b) `quad` = existing quadrature gain;
(c) `pmax<P>` = max of |Δ_l f| over P fixed random points; `xmax<P>` = (c) with the exact increment over the backward box.
`+n` = times 1 / new points.

## Findings
1. (c) needs neither the backward box nor stored values: Δ_l f(x) = Σ_j f(x_j) Π_k d_k(j_k; x_k) with the 1D difference weights
   d_k = L^{l_k} − L^{l_k−1}. One weighted sum over tensor grid l gives the increment at all P points. For non-nested levels the same
   formula with U_{l−1} applied to the interpolant of l is an approximation: cheb1 mean errors within about 5 % of those with
   the exact increment (with `+n` on the centred functions up to 15 %).
2. (b) fails for functions with (nearly) linear or point-symmetric effects: their increments integrate to 0. Borehole function (d = 8):
   error stays 36 (range about 300) from 237 to 27,000 points; (a) and (c) reach 0.003–0.006.
3. Tolerance: estimate / true max error, median over all cc runs: (b) 0.015–0.018 (10 % quantile about 1e-15: stops far too early),
   (c) 64 points 2.7 (10–90 %: 0.5–12), (a) `+n` 5.4 (0.8–36).
4. Points: 16 / 32 / 64 / 128 random points: median final error 1.10 / 1.05 / 1.00 / 1.00 (relative to 128); spread over 6 seeds about 1.4x.
5. Cost at 16 threads (cheap integrand, ns per requested point): d10 (b) 7.3, (c) 64 points 9.9, (a) 9.8; d100 26.0 / 25.5 / 35.1.
   Deep 1D lines (d = 2, level 13, 1e6 points): (b) 25 ms, (c) 131 ms, of which 96 ms the serial 1D tables. Non-nested tables are
   quadratic in the line length: cheb1 up to 2049 / 8193 nodes 55 / 880 ms once per dimension (serial).
   Vector-valued f: accumulation about 53 / 209 ns per grid point for m = 4 / 16 at 64 points (kernel loop alone).
6. Equidistant nodes: where interpolation converges (gauss, corner) (a) / (c) are 2–8x better; where it diverges (Runge: ppeak, cont)
   every indicator fails and (a) / (c) follow the divergence.
7. Any gain indicator: f = 0 at the root point gives estimate 0 = threshold 0, so a relative tolerance stops at once (use minTensorGrids).
