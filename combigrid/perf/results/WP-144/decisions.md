# WP-144 — decision record

Stop 1 (2026-12-25), options and numbers in `options.md`. The owner chose a rule of their own (closest option: (d3), with the delay of (a) only for the relative criterion):

1. **The two criteria are a logical OR** on the same error estimate η (norm of the sum of the active multi-indices' contributions):
   - `absTolerance` is set (> 0) and η ≤ `absTolerance`: **as before, checked always**, also while the grid is only the root. That a call stops there if f is ≈ 0 at the root is intended;
     `minTensorGrids` avoids it. 0 means "off" (before, 0 ≤ 0 counted as reached if `relTolerance` was set).
   - `relTolerance` is set (> 0), **the root is refined**, and η ≤ `relTolerance` · reference.
2. **Reference of `relTolerance`**: the root's contribution; if that is unusable, the norm of the sum of the contributions of the root's direct (forward) neighbours, i.e. the error estimate right after the root's
   refinement. Not the first refinement of the call: on a larger start grid that would depend on the call history.
3. **Unusable** = at most 1e-14 of the neighbours' sum (exactly 0 or round-off).
4. **New statistics field** `relToleranceReference` (also in Python).
5. Known consequence, to be documented: with both tolerances set, f = 0 at the root meets the absolute one at once.
6. Owner's additional request: extensive tests with typical user inputs, whether the change introduces unwanted behavior or leaves some.

Accepted cost: with `relTolerance` on a larger start grid the indicator is also asked for the root's direct neighbours (at most d small multi-indices).
