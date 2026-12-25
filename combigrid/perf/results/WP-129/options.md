# WP-129 — options for outputs of very different magnitudes (stop 1, 2026-12-25)

No library change so far. Prototype: `proto/vector_scaling.cpp` (a wrapper around the gain indicators; `proto/run.sh`, ≈ 75 s).
The rows "API …" in `matrix.md` are the implemented functions (added after stop 1). All numbers: `matrix.md` (evaluations / worst relative error per case and variant), `raw-results.md` (every output).

Setup: 10 cases of 2–4 outputs, d = 6 and d = 30, CC nodes, boundary offset 1, start at the root, cached f, `maxBulk` 16,
budget 200 000 requested points. Quadrature gain × 1/new points with tolerance 1e-6; interpolation gain alone with 1e-3.
Errors: relative to the exact integral / to max |f_k| over 200 random points. Results do not depend on the thread count.

## Findings

1. **The problem is confirmed for both gains.** Worst relative error today, d = 6: quadrature 3e-6 (example), 9e-5 (9 decades);
   interpolation 8e-2 (both) at tolerance 1e-3.
2. **Ranking and stop have to be scaled together.** Only the stop: small outputs do reach the tolerance, but the ranking keeps refining
   for the large output (example: 39 k evaluations instead of 23 k; 9 decades: budget exhausted). Only the ranking: the stop comes too early
   if the outputs differ in difficulty but the largest is easy (moments u, u², u⁴: 4e-6 instead of 2e-7).
3. **The root's contribution is a bad reference** (master's note 3, measured). Where an output is ≈ 0 at the center by round-off
   (1e-17), its weight explodes, the budget is spent on it, and the other output becomes *worse than today*:
   d = 6 interpolation 3e-3 vs. 5e-5, d = 30 quadrature 4e-3 vs. 7e-7. An output that is merely small at the center (off-center peak) also
   uses up the budget. An output that is exactly 0 there gets no scale and stays as today. A floor cannot separate "small output" from "small at the center".
4. **The current integral |Q_k| is a bad reference for outputs with integral ≈ 0** (values 1e-3): 40 k evaluations or the whole budget
   instead of 13 k. It also depends on the call history. In the other cases it is about as good as the true magnitudes.
5. **max |f_k| over 64 fixed pseudo-random points is a good reference in all cases** (the points the interpolation gain has already):
   within a factor 0.46–1 of the maximum over 200 000 points (20 seeds, both d; 16 points: down to 0.05). It depends only on f and the
   domain: same value in every call and from any start grid. Cost: 64 evaluations of f, once.
   **Correction after the implementation** (this case was missing at stop 1): not good for an output that is pure round-off everywhere
   (values ≈ 1e-17 instead of 0). Its magnitude is tiny, the budget goes into it, and the other outputs get worse than today (d = 6:
   quadrature 8e-6 → 9e-5, interpolation 4e-3 → 3e-1). Every reference without prior knowledge has this problem; the user has to set the
   magnitude of such an output to 0 (documented as a warning).
6. **Not solved by any scaling:**
   - f = 0 at the root in *all* outputs: stops after 1 evaluation with error 100 % (known gap, scalar functions too).
     Only a pilot call without a tolerance gets past it.
   - A narrow off-center peak (interpolation, d = 6): error 9e-2 even with true magnitudes; the gain's 64 points do not see the peak.

Main numbers (evaluations / worst relative error over the outputs; b = budget exhausted):

| case | today | root | current Q | pilot call | 64 points, existing norms | true magnitudes |
|---|---|---|---|---|---|---|
| quad d6, example | 10.8k / 3e-6 | 23.0k / 6e-8 | 23.9k / 1e-8 | 24.2k / 1e-8 | 17.3k / 1e-7 | 24.2k / 1e-8 |
| quad d6, equal magnitudes | 16.0k / 1e-7 | 23.0k / 6e-8 | 23.9k / 1e-8 | 22.3k / 6e-8 | 17.3k / 1e-7 | 24.2k / 1e-8 |
| quad d6, 9 decades | 9.1k / 9e-5 | 21.1k / 5e-8 | 23.8k / 4e-8 | 23.8k / 4e-8 | 16.8k / 2e-7 | 23.8k / 4e-8 |
| quad d6, one output exactly 0 | 9.0k / 8e-6 | 16.0k / 2e-8 | 16.6k / 2e-8 | 16.6k / 2e-8 | 12.8k / 9e-8 | 16.6k / 2e-8 |
| quad d6, small output 0 at root | 9.0k / 6e-6 | 9.0k / 6e-6 | 15.3k / 2e-8 | 16.3k / 1e-8 | 16.3k / 1e-8 | 16.3k / 1e-8 |
| quad d6, 1e-17 at root | 16.2k / 3e-8 | 46.0k b / 5e-7 | 15.5k / 3e-8 | 16.0k / 3e-8 | 18.0k / 5e-9 | 16.0k / 3e-8 |
| quad d6, integral 0 | 9.0k / 3e-6 | 18.1k / 8e-9 | 44.8k b / 2e-7 | 39.6k / 3e-9 | 12.9k / 7e-8 | – |
| quad d30, 9 decades (all b) | 83k / 1e-4 | 87k / 6e-7 | 87k / 8e-7 | 87k / 8e-7 | 87k / 4e-7 | 87k / 8e-7 |
| interp d6, example | 4.5k / 8e-2 | 8.0k / 5e-5 | 6.7k / 2e-4 | 6.7k / 2e-4 | 6.7k / 2e-4 | 6.7k / 2e-4 |
| interp d6, 1e-17 at root | 8.3k / 5e-5 | 46.3k b / 3e-3 | 5.7k / 1e-4 | 5.7k / 1e-4 | 9.8k / 4e-5 | 5.7k / 1e-4 |
| interp d30, 9 decades | 20.0k / 7e-2 | 59.7k / 5e-5 | 28.5k / 2e-4 | 35.2k / 2e-4 | 30.1k / 2e-4 | 30.3k / 2e-4 |

"64 points, existing norms" = `weightedMaxNorm(1 / magnitude)` in both places with `relTolerance`; the 64 evaluations are not counted.

## Options

### A. Two small helpers, existing norms (recommended)

```cpp
const VectorNorm norm = relativeMaxNorm(estimateOutputMagnitudes(f, domain));  // both new
gain.setOutputNorm(norm);       // ranking
criteria.outputNorm = norm;     // stop
```

- `estimateOutputMagnitudes(f, domain)`: per output the largest |f_k| at 64 built-in points.
- `relativeMaxNorm(magnitudes)`: max_k |e_k| / magnitude_k; an output with magnitude 0 is judged at the scale of the largest one (today
  the user has to handle 1/0). Also takes known magnitudes or those of a pilot call.
- \+ No change of engine, indicators, criteria or default results; scalar bitwise by construction; norm stays stateless with one argument (D3),
  criteria norm stays independent (D4). ≈ 60 lines plus tests and docs.
- \+ Python: two more functions; a raising callable needs the usual handler.
- − The user has to set the norm in two places; forgetting one gives finding 2.
- − `relTolerance` stays relative to the root's (scaled) contribution, so it is stricter than asked if f is small at the center (interpolation,
  d = 30, small output 0 at the root: 44 k instead of 15 k evaluations). `absTolerance` = 1e-3 instead means "1e-3 of every output's
  magnitude" exactly; for the quadrature gain the magnitudes then have to include the domain volume.

### B. Built into the gain indicators and the engine (one switch)

`gain.setOutputScaling(true)`: the indicator measures the 64 points itself and ranks by e_k / s_k; the engine asks it for s_k and stops when
η_k ≤ max(relTol · s_k, absTol) for every k.

- \+ One line for the user, ranking and stop cannot disagree, exact meaning of `relTolerance`, volume handled.
- − New virtual hook of `DimAdaptRefIndicator` (forwarded by the composite), a second stop rule in the engine, more statistics. **Reopens D4**: with the
  switch on, `criteria.outputNorm` has no effect or a different meaning. ≈ 200–300 lines. The common base of the two gains (≈ 25 duplicated lines)
  would come with it.
- Same accuracy as A ("probe max" in `matrix.md`: example 13.3k / 3e-7, interpolation 6.7k / 2e-4).

### C. Norm with a context argument (reference per output)

- **Reopens D3.** Changes the public type `VectorNorm` for one use; with the root as reference it has the defects of finding 3, with 64 points it is
  option A with a more complicated type. Not recommended.

### D. Only a per-output relative tolerance in the criteria

- Needs no new data in the engine (master's note 1 is right), but it is finding 2: 39 k instead of 23 k evaluations or the whole budget. Not recommended alone.

### E. Documentation only: pilot call on the same grid

- `refine` with `maxEvaluations` = 1000, weights 1 / |`getIntegral()`|, continue on the same grid and indicator. Nothing is evaluated twice
  (24.2 k evaluations = the same as with true magnitudes).
- − Fails for integral ≈ 0 (finding 4), and the interpolation gain offers no magnitudes. 1/0 is left to the user.
- Worth documenting next to A in any case.

Default: opt-in in every option. "Equal magnitudes" shows no accuracy gain from scaling (1e-7 today and with A), and a changed default would alter existing
results. WP-111 is not affected.

## Decisions needed

1. **Which option?** Recommended: **A**, plus the pilot call (E) in the docs. B if one switch is worth the extra engine code.
2. **Names** (A): `relativeMaxNorm`, `estimateOutputMagnitudes`. Number of points: fixed at 64, or an optional argument? Recommended: optional, default 64.
3. **Implementation in this session or a follow-up?** Recommended: this session (A is small).
4. **Separate gap, f = 0 at the root in all outputs** (scalar too): the engine could ignore the tolerance until the root is refined. It changes scalar results only
   where a call stops at the root today (root value 0, or a tolerance as large as the root's contribution); cost: d more tensor grids there. It does not
   help functions that are also 0 at the first neighbours. Recommended: yes, as its own small WP, not here.
