# WP-110 — decision record

Stop 1 (2026-12-25), options and numbers in `options.md`. **Owner: "All as recommended."**

1. **Indicator**: only (c), one generic indicator: the largest |Δ_ℓ f| over fixed points; the docs recommend it without the new-points
   factor. The surplus (a) is not implemented (equally accurate, a second code path for nested nodes only).
2. **Non-nested levels**: allowed, no exception; the increment is the one of the interpolant on ℓ (U_{ℓ−1} applied to the interpolant of ℓ).
3. **Reduction**: maximum over the points for the ranking and the error contribution; the tolerances refer to the estimated maximum
   interpolation error. Several outputs: `setOutputNorm` as for the quadrature gain.
4. **Points**: 64 built-in pseudo-random points, identical on every platform; optionally the user's own points in domain coordinates.
5. **`interpolateLinear`**: not now.
6. **Name** `DimAdaptRefInterpGainIndicator`; a patch for the owner with 2 e2e cases (d50 cached 1 µs, d100 cheap) and 2 reference cases.

Stop 2 (2026-12-25): owner reviewed all files of the implementation: "seems good to me", no changes besides small formatting adjustments; staged.
Remark of the owner: `textbookInterpolate` is a textbook variant, its main purpose is code to read; its underflow for lines of
1025 nodes (found by the new tests) is no issue.
