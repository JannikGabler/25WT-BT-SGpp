# WP-144 — options for "f = 0 at the root" (stop for the owner's decision, 2026-12-25)

No library change so far. Prototype: `proto/root_zero.cpp` (the rules are emulated exactly with the public API; `proto/run.sh`, ≈ 20 s); all numbers: `matrix.md`.
Setup: CC nodes, boundary offset 1, cached f, `maxBulk` 16, budget 200 000 requested points, start at the root unless stated otherwise. Quadrature gain × 1/new points with
tolerance 1e-6, interpolation gain with 1e-3. Cells: evaluations / worst relative error, stop: t = tolerance, b = budget.

## Findings

1. **The gap is confirmed**: 1 evaluation, error 100 %, stop reason `Tolerance`; scalar and vector f, both gains, relative and absolute tolerance, SG and DSG.
2. **Master's note 1 is right, and it is worse than written**: with (a), (b) or (c) alone the relative threshold stays 0. The call uses up its budget (48k instead of 4k evaluations),
   and **a call with only `relTolerance` does not end at all** (2.2 million evaluations after 5 s, still running). (a)–(c) need (d).
3. **The same happens today on a larger start grid**: from the complete grid of level 2, f = 0 at the root uses up the budget (48 177 evaluations; 4 009 with d1).
4. **Note 2 is right**: with (b) every later call that already meets the tolerance adds tensor grids again (f = 1: +21, f nonzero at the root: +8 TG / +408 evaluations).
5. **Round-off at the root** (1e-16, e.g. `sin(2 * M_PI * 0.5)` = 1.2e-16) is a separate case: with `absTolerance` it stops at once today with 100 % error, and **(c) does not
   fix that, (a) does**. With `relTolerance` it uses up the budget today; only d3 / d4 change that.
6. **Budget below the root's candidates** (every option): nothing is added, stop reason `MaxEvaluations` / `MaxTensorGrids` instead of `Tolerance`. Budgets are never exceeded.
7. **f == 0** ends after the root's refinement (25 evaluations at d = 6, 121 at d = 30; today 1). **Constant f**: unchanged (already refines the root today).
8. **Not solved by any option**: f also 0 at the first neighbours (e.g. (x₀ − ½)(x₁ − ½) g(x)): 25 evaluations, 100 % error. Such an f can also stop early on a larger grid (level 2:
   289 evaluations, error 2e-2): an active multi-index refined without an admissible candidate leaves the error estimate (general Gerstner–Griebel behavior).

| case | today | (a) = (b) = (c) | (a + d1) = (c + d1) | (a + d2) | (a + d3) | (a + d4) |
|---|---|---|---|---|---|---|
| **quadrature d6, f = 0 at root**, rel | 1 / 1e0 t | 48.2k / 2e-14 **b** | 4.0k / 2e-8 t | 4.0k / 2e-8 t | = d1 | = d1 |
| quadrature d6, 2 outputs, both 0, rel | 1 / 1e0 t | 48.1k / 2e-11 **b** | 5.4k / 3e-6 t | 5.4k / 3e-6 t | = d1 | = d1 |
| **quadrature d30, f = 0 at root**, rel | 1 / 1e0 t | 90.6k / 1e-8 **b** | 54.0k / 3e-8 t | 58.1k / 2e-8 t | = d1 | = d1 |
| **interpolation d6, f = 0 at root**, rel | 1 / 1e0 t | 45.3k / 5e-12 **b** | 969 / 1e-4 t | 969 / 1e-4 t | = d1 | = d1 |
| **interpolation d30, f = 0 at root**, rel | 1 / 1e0 t | 77.8k / 5e-8 **b** | 3.2k / 7e-5 t | 4.0k / 5e-5 t | = d1 | = d1 |
| quadrature d6, f = 0 at root, **abs** | 1 / 1e0 t | 2.6k / 3e-7 t | 2.6k / 3e-7 t | = | = | = |
| quadrature d6, 1e-16 at root, **abs** | 1 / 1e0 t | (a), (b) 2.6k / 3e-7 t; **(c) 1 / 1e0 t** | **a 2.6k / 3e-7 t; c 1 / 1e0 t** | = a | = a | = a |
| quadrature d6, 1e-16 at root, rel | 48.2k b | 48.2k b | 48.2k b | 48.2k b | 4.0k / 2e-8 t | 4.0k / 2e-8 t |
| quadrature d6, f nonzero at root, rel | 2.7k / 1e-7 t | = today | = today | = today | = today | = today |
| quadrature d6, one of 2 outputs 0, rel | 2.8k / 1e-5 t | = today | = today | = today | = today | = today |
| interpolation d6, f small at root, rel | 45.4k / 1e-5 t | = today | = today | = today | = today | **53 / 4e-1 t** |

## Options

- **(a) The tolerance counts only once the root is refined.** One condition in `checkStop`. The reason is simple: the root's "error contribution" is the value of f itself, not an error.
  *Changes existing results* where a call stops at the root today: contribution 0, or a tolerance as large as the root's contribution (`absTolerance` ≥ it or `relTolerance` ≥ 1): d more
  tensor grids once (d = 6: 1 → 25 evaluations).
- **(b) Default `minTensorGrids` = 1.** *Changes* what (a) changes, plus every repeated call that already meets the tolerance (finding 4); a `maxTensorGrids` = 0 would become invalid
  (`minTensorGrids` > `maxTensorGrids`). Not recommended.
- **(c) As (a), only if the root's contribution is 0** (in the output norm). *Changes* only those calls. Needs a test for exactly 0 and leaves the round-off case with 100 % error (finding 5).
- **(d) Another reference of `relTolerance` if the root's contribution is 0.** *Changes*, together with (a) or (c), only calls with contribution 0 at the root (also from larger grids: finding 3).
  - **d1: the first error estimate**, i.e. the norm of the sum of the contributions of the root's forward neighbours (= η after the root's refinement). Depends only on f and the neighbours in
    the grid, not on the call history. On a larger start grid the engine asks the indicator for these (at most d small) multi-indices too, only if the root's contribution is 0. ≈ 20 lines.
  - d2: the largest neighbour instead of the sum. Stricter in high d (d = 30: 4.0k instead of 3.2k evaluations), not simpler.
  - d3: d1 also if the root's contribution is only round-off (≤ 1e-14 of the first estimate). Saves the wasted budget in the round-off case, but needs a magic constant and the neighbours
    in every call on a larger grid.
  - d4: always max(root, first estimate). Would *change many existing results* and stops far too early if f is small at the root (error 4e-1). Rejected.
- **(e) Documentation only.** No result changes. The user's way that works today: `absTolerance` = tolerance × magnitude (`estimateOutputMagnitudes`; × volume for the quadrature) and
  `minTensorGrids` = 1 (2.8k / 3e-7, 1.0k / 1e-4 at d = 6). `minTensorGrids` alone with `relTolerance`, as documented now, runs into the budget (finding 2): the docs have to be corrected in any case.

**Unchanged by every option**: the 17 `^refine/` e2e cases and the reference cases (budget stops only), and calls without a tolerance.

**API / Python**: no option needs a new function or parameter. Python follows automatically (rebuild + checks because public header docs change).

## Decisions needed

1. **Which rule?** Recommended: **(a + d1)**: fixes the gap for both tolerances, also for round-off with `absTolerance`, ends normally with only `relTolerance` when f is exactly 0 at the root (known limit: finding 8), and is the
   simplest wording ("the tolerance counts once the root is refined; if the root's contribution is 0, `relTolerance` refers to the first error estimate"). (c + d1) if no other result may change.
2. **Round-off at the root with `relTolerance`** (d3): recommended: do not implement, document `absTolerance` for it.
3. **Statistics**: `rootErrorNorm` is documented as the reference of the relative tolerance and stays 0 here. Recommended: one new field with the reference really used
   (`relToleranceReference`; also in Python), so that `errorEstimateNorm` / reference is the achieved relative accuracy. Alternative: documentation only.
