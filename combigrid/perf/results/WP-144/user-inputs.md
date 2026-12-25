# WP-144 — check with typical user inputs (owner's request at stop 1)

Old = base commit 9ed6a19fa, new = this WP. Files in `user-inputs/`: `user_inputs.cpp` (29 085 call sequences per library, `run.sh` ≈ 30 s), `compare.py` → `compare.txt`, `control.py` → `control.txt`,
`usage_patterns.cpp` (`run_patterns.sh`, ≈ 20 s) → `usage-patterns.txt`.

**Inputs**: 23 functions on their usual domains (Ishigami, sphere, Rastrigin, Griewank, Ackley, Sobol' g, Rosenbrock, 4 Genz families, payoff, ReLU, deviations f − f(center), odd / periodic functions, products, corner
indicator, off-center peak, constants), d = 1 … 30; 6 grids (Clenshaw–Curtis b0 / b1 / none, equidistant, Chebyshev, linear growth); quadrature gain, × new points, interpolation gain; `relTolerance` 1e-2 / 1e-4 /
1e-8, `absTolerance` 1e-4, both, both + `minTensorGrids` = 1, budget only; start at the root and at level 2, one call and 10 calls; SG and DSG. Budget 3 000 – 10 000 points.
**Silent failure** = stopped by a tolerance, but the true error is > 100 times the tolerance or > 1 % of the size of f.

## 1. Nothing else changed
- Calls without a relative tolerance or with a usable root contribution: **0 changed** (stop reason, refined set, estimate, error bitwise). Control: all functions + 1 (never 0 at the root): 0 of 29 085 changed.
- SG and DSG: same sets. 1 / 3 / 16 threads: same sets. f · 2^-40 and f · 2^30: same sets (no dependence on the unit).
- Interpolation gain, `relTolerance`, start at level 2: at most 1.4x, median 1.1x evaluations in 126 calls (the root's neighbours; expected).

## 2. What got better (functions that are 0 or round-off at the root, start at the root)

| criteria | calls | silent failures old → new |
|---|---|---|
| `relTolerance` 1e-2 | 1602 | 999 → 302 |
| `relTolerance` 1e-4 | 1602 | 999 → 270 |
| `relTolerance` 1e-8 | 1602 | 999 → 288 |
| `absTolerance` 1e-4 | 1602 | 1225 → 1225 (as decided) |
| 1e-4 and `absTolerance` 1e-10 | 1602 | 1225 → 1225 (as decided) |
| the same + `minTensorGrids` = 1 | 1602 | 235 → 296 |

- 1538 calls that used up the budget now end by the tolerance with a good result, with 1/8 of the evaluations (median). Tightening the tolerance call by call (1e-2, 1e-4, 1e-6) works; before, 1 evaluation each.
- Two outputs (f, 1e-6 f²): tolerance reported with an error of f > 1 % in 78 → 30 of 180 calls.
- With the new rule these functions behave like the same function + 1 (`control.txt`): the special role of the value 0 is gone.

## 3. New side effects
- **Quadrature with integral 0 by symmetry** (`linear`: Σ w_k x_k on [−1, 1]^d; 296 calls): all contributions are round-off (1e-17), a relative tolerance cannot be met. Before: 1 evaluation, correct because of the
  symmetry. **Now the budget is used up; without a budget the call does not end.** The old library did the same on larger start grids and if the root is 1e-16 instead of 0 (Σ sin 2πx). The engine cannot tell
  1e-17 from a function in small units. Remedy: a budget or `absTolerance` (+ `minTensorGrids` = 1): 4 of 256 calls use up the budget instead of 256.
- **453 calls end with `Tolerance` and a large error instead of `MaxEvaluations`** (section 4). In 297 of them the old result was as bad (error > 1 %), only the stop reason was more honest; in 147 the old library
  had found the missing part by using up the budget. Mainly sin(2πx₀)·exp(x₁…), the g-function, Ishigami (interpolation).
- f ≡ 0 with a budget below the root's candidates (9 calls): `MaxEvaluations` instead of `Tolerance`.

## 4. What is left
1. **`absTolerance` on a root grid** (decided): with both tolerances set, Ishigami, sphere, Rastrigin, Griewank, … end after 1 evaluation. `minTensorGrids` = 1 avoids it.
2. **Multi-indices with contribution 0 are never refined** while others have a value: general property of the ranking, also without a 0 at the root. sin(2πx₀)·exp(x₁) is 0 along x₁ at x₀ = ½, so (0, 1) has the
   value 0, stays active, and (1, 1) is never a candidate: error 20 %, estimate 1e-11. Silent failures with `relTolerance` only (old for f + 1 → new → new with `bulkThreshold` = 0):
   sin·exp interpolation 127 → 125 → 3 of 162, quadrature 95 → 94 → 1 of 324; g-function quadrature 195 → 177 → 43 of 456; Ishigami interpolation 46 → 46 → 0 of 57.
   `bulkThreshold` = 0 costs other functions a median of 1.6x (d = 2), 2.1x (d = 5), 1.4x (d = 10), 9x (d = 30) evaluations: a check, not a default.
3. **f = 0 on all axes through the center** (x₀² x₁², corner indicator): ends after the first refinement; no setting of the tolerance helps, only `minTensorGrids` or a larger start grid.
4. **Interpolation gain with `LinearGrowth`**: symmetric functions (Rastrigin, Σ sin 2πx, ReLU) have increments of exactly 0 on every second level, because the levels are not nested and the increment is
   U_{l−1} applied to the interpolant: tolerance met with errors of 10–40 %, with f + 1 as well. Doubling growth is not affected.
5. A further call on a finished grid may refine again (1 of 135 cases, old and new): multi-indices refined without an admissible candidate count as active again in the next call.

Documented in this WP: 1, 2, 3 and the integral 0 (header of `DimAdaptRefCriteria` with robust settings, module reference, CLAUDE.md). Follow-ups for the master: 2 and 4.
