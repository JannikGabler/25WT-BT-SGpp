# WP-144 — Refinement: f = 0 at the root stops the call at once

Status: PROPOSED · Type: feature (fix of a stopping rule; owner's decision in the session) · Date: 2026-12-25 · Base commit: 9ed6a19fa
Recommendation: accept — a relative tolerance now works for functions that are 0 or round-off at the center; no other call changes. One side effect to accept (integral 0 by symmetry, below).
Machine: `perf.py calibrate` ratios e2e 1.001 / 0.999 (burst / sustained), micro 1.010 / 1.012

## Change
- Tolerances are a logical OR on the same error estimate η. `absTolerance`: as before, checked always. `relTolerance`: only once the root is refined; reference = the root's contribution or, if that is ≤ 1e-14 of it
  (0, round-off), the summed contributions of the root's forward neighbours (= the estimate after the root's refinement). With a relative tolerance the initial batch contains these neighbours too.
- New statistics field `relToleranceReference` (C++ and Python). New constant `UNUSABLE_ROOT_RATIO`.
- Owner's decisions: `results/WP-144/decisions.md`; options with numbers: `options.md`, `matrix.md` (the owner's rule = option d3 with the delay for the relative criterion only).
- All three of the master's notes are confirmed. Note 1 is worse than written: a delay alone (options a – c) makes a call with only `relTolerance` run without an end.
- Files: `dim_adapt_ref_engine.{hpp,cpp}`, `constants.hpp`, docs in `dim_adapt_ref_{criteria,statistics,stop_reason,interp_gain_indicator}.hpp`; module-reference ("Tolerances"), python-bindings, CLAUDE.md §6.

## Gain vs. cost
- `relTolerance`, f = 0 at the root, evaluations / relative error: quadrature d6 1 / 100 % → 4 009 / 2e-8, d30 1 / 100 % → 54 001 / 3e-8; interpolation d6 → 969 / 1e-4, d30 → 3 213 / 7e-5.
- Owner's request, typical user inputs (`user-inputs.md`: 29 085 call sequences, 23 functions, old vs. new library):
  - calls with a usable root or without a relative tolerance: **0 changed**; control f + 1: 0 of 29 085 changed.
  - functions that are 0 at the root (Ishigami, sphere, Rastrigin, Griewank, payoffs, …), `relTolerance` 1e-4: calls that report the tolerance with a large error 999 → 270 of 1602; 1538 calls that used up the budget now
    end with a good result and 1/8 of the evaluations.
- **New side effect**: quadrature with integral 0 by symmetry (x on [−1, 1]) has only round-off contributions. Before 1 evaluation (right by luck), now the budget is used up, and without a budget the call does not end.
  Remedy, documented: a budget or a small `absTolerance` with `minTensorGrids` = 1.
- **453 calls** now report the tolerance with a large error instead of "budget used up"; 297 of them were as bad before. Cause: next section, item 1.
- By decision unchanged: with an `absTolerance` (also a tiny one next to `relTolerance`) f = 0 at the root ends the call after 1 evaluation (1225 of 1602 calls); `minTensorGrids` = 1 avoids it.
- Performance: neutral. Memory: geomean B/A 1.001, no flag. API: one new field (agreed). ≈ 45 lines of code.

## Tests
- Pinning (unchanged code): the refinement suites, all suites debug 3x ✓, normal 1x ✓.
- New: `root_zero_refinement_test.cpp` (10 cases: comparison with the naive reference for a zero / negligible / small root, every gain × SG / DSG, reference = estimate after the first refinement from any start grid,
  repeated calls, absolute tolerance, vector f, budgets below the root's candidates, constants, documented limit). The naive reference engine follows the rule independently; it compares `relToleranceReference`.
- Results: debug 3x ✓ · normal 3x ✓ · ASan ✓ (160 suites each, run in parallel processes) on the final state.
- Python (public headers changed; normal configuration + `SG_PYTHON=1`): `python_checks.py` ✓ (results == C++ bitwise), WP-129's checks ✓, the three refinement examples ✓. `lib/` is the normal build again.

## Reference check
- `perf.py refcheck`: OK (197 / 0 / 0, 1 and 16 threads); `perf_reference` output byte-identical to before at 1 and 16 threads.

## Benchmarks (A = WP-144-before, B = WP-144-after)
| level | cases | speedup | sum A → B |
|---|---|---|---|
| L1 micro (1 t) | 13 `dim_adapt_ref/{refine, refine_steps10, engine, gain}` | 0.982–1.006, all noise | 1.489 → 1.488 s (1.000x) |
| L2 / L3 e2e (16 t) | 17 `^refine/`, `total` | 0.982–1.086, all noise | `refine/` 1.403 → 1.400 s (1.002x), `refine/ expensive` 1.397 → 1.397 s (1.000x) |
| the same, passive | 17 | 0.989–1.014, all noise | 1.303 → 1.305 s (0.999x), 1.366 → 1.373 s (0.995x) |
| tolerance check (`tolerance_cost.cpp`, d100, 20 000 MIs, 1 t) | 1 / 10 calls with a tolerance that is never met | – | 51.3 → 50.2 ms, 112.3 → 111.4 ms |

One flag `SLOWER`: `generation` of one case, 40.0 → 41.1 µs (code not touched). The suite's cases stop by budget, so the last row measures the new check itself. Reports: `micro`, `e2e`, `e2e-passive`.
After the A/B only comments in public headers changed: the disassembly of the final library (`WP-144-final`) is identical to `WP-144-after`.

## Attempts not kept (prototype outside the library, `proto/`)
- Delay without a new reference (a – c): budget used up, 48k instead of 4k evaluations (quadrature d6). Largest neighbour instead of the sum: 4.0k instead of 3.2k (interpolation d30).
- Always the larger of root and neighbours: error 40 % for an off-center peak (interpolation d6). First refinement of the call: not measured; would become stricter with every call.

## Profile shift / follow-ups
1. **Multi-indices with contribution 0 are never refined** while others have a value (general, also with f ≠ 0 at the root): sin(2πx₀)·exp(x₁) reports the tolerance with 20 % error (interpolation), likewise the g-function
   and Ishigami. `bulkThreshold` = 0 finds it (127 → 3 of 162 calls) for a median of 1.4–2.1x (d ≤ 10) / 9x (d30) evaluations elsewhere. Worth an exploration: e.g. Gerstner–Griebel's weight between gain and cost.
2. **Interpolation gain × `LinearGrowth`**: symmetric functions have increments of 0 on every second level (levels not nested) → tolerance met with 10–40 % error. At least a `@warning`; not done here.
3. Integral 0: the quadrature gain could report the round-off level of its values (Σ w |f| · 2^-52), so that the engine recognizes contributions without information. Costs work in the hot kernel.
4. A further call on a finished grid may refine again (1 of 135, old and new): multi-indices refined without an admissible candidate count as active again.
5. Documentation backlog: robust settings (`relTolerance` + small `absTolerance` + `minTensorGrids` = 1 + budget), items 1 and 2, "many textbook functions are 0 at the center".
6. `results/WP-139c/ptest.sh` is not executable (call it with `bash`). An exported `LD_LIBRARY_PATH` overrides the rpath of ad-hoc programs built against a snapshot (cost one void comparison here).

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`)
