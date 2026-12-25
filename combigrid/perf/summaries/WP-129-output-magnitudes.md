# WP-129 — Vector refinement: outputs of very different magnitudes

Status: PROPOSED · Type: exploration, then feature (owner's decision in the session) · Date: 2026-12-25 · Base commit: 33b250c00
Recommendation: accept — two small opt-in helpers give every output the same relative accuracy without prior knowledge; engine, indicators and all existing results unchanged.
Machine: `perf.py calibrate` ratios e2e 0.999 / 1.000 (burst / sustained), micro 0.995 / 1.003 (first calibration of the session: micro 1.39 in both, not reproducible,
cause unknown; all A/B runs came after the good one)

## Change
- `relativeMaxNorm(magnitudes)`: max_k |e_k| / |s_k|; magnitude 0 → scale of the largest output. `estimateOutputMagnitudes(f, domain[, nPoints = 64])`: per output the largest
  |f_k| at fixed pseudo-random points. Use: one norm in **both** places, `gain.setOutputNorm(norm)` and `criteria.outputNorm = norm`.
- Owner's decisions (stop 1: option A, names, implementation in this session, root gap as its own WP) and my choices: `results/WP-129/{options,decisions}.md`.
  WP-108's D3 and D4 stay. **Default behavior unchanged**, so WP-111 is not affected.
- Files (new): `operators/output_magnitudes/estimate_output_magnitudes.{hpp,cpp}`, 2 tests. Changed: `functions/norms/default_norms.*`, `constants.hpp`, umbrella header, doc comments
  (`type_defs.hpp`, criteria, both gains), `Norms.i`, `combigrid.i`, the C++ and Python vector example, CLAUDE.md §2 / §6, module-reference, python-bindings.

## Gain vs. cost
- Evaluations / worst relative error over the outputs (`matrix.md`: 11 cases, d = 6 and 30, both gains, 15 variants; b = budget exhausted; the 64 extra evaluations are included
  except in the first row):

| case (tolerance: quadrature 1e-6, interpolation 1e-3) | default norm | new, `relTolerance` | true magnitudes |
|---|---|---|---|
| WP-108's example program, quadrature d6 | 10.8k / 3.4e-6 | 13.5k / 2.5e-7 | – |
| quadrature d6, 9 decades | 9.1k / 9e-5 | 13.7k / 2e-7 | 23.8k / 4e-8 |
| quadrature d30, 9 decades | 83k b / 1e-4 | 87k b / 5e-7 | 87k b / 8e-7 |
| interpolation d6, example | 4.5k / 8e-2 | 6.7k / 2e-4 | 6.7k / 2e-4 |
| interpolation d30, 9 decades | 20.0k / 7e-2 | 30.5k / 2e-4 | 30.3k / 2e-4 |
| **one output only round-off (1e-17)**, interpolation d6 | 4.1k / 4e-3 | **41.5k b / 3e-1** | – |

- **Weak spot, found only after stop 1**: an output that is pure round-off gets the whole budget and the others become worse than with the default norm (last row; quadrature d6
  8e-6 → 9e-5). My options text said "good in all cases"; corrected there. It cannot be told apart from an output in small units; documented as `@warning` (set its magnitude to 0).
- Other limits: the norm has to be set in two places; `relTolerance` stays relative to the root, i.e. stricter where f is small there (44k instead of 15.5k evaluations
  with `absTolerance`, interpolation d30); narrow peaks missed by the interpolation gain's 64 points stay inaccurate (also with true magnitudes).
- Performance: neutral. Memory: geomean B/A 1.001, no flag. Maintainability: ≈ 60 lines of code plus docs; no change of hot code.
- API: two public functions (agreed), bound in Python.

## Tests
- Pinning (unchanged code): the refinement and norm suites; debug 3x ✓, normal ✓. They are unchanged except `default_norms_test.cpp` (3 cases added).
- New: `relative_norm_refinement_test.cpp` (7: accuracy per output for both gains, SG == DSG, composite, zero outputs, repeated calls, start from L2, 1 / 3 / 16 threads bitwise, one
  output, wrong size), `estimate_output_magnitudes_test.cpp` (5), `default_norms_test.cpp` (+3).
- Results: debug 3x ✓ (820 cases) · normal 3x ✓ (821) · ASan ✓. The repeats ran suite by suite in a process pool (same cases, 56 instead of ≈ 200 s in debug).
- Python: `python_checks.py` ✓ (results == C++ bitwise, raising callable, invalid arguments), example output == C++; WP-110's checks ✓, WP-108's ✓ with updated names (the
  script still uses names removed in WP-138 / 139c). Built on the normal configuration + `SG_PYTHON=1`, not `OPT=0`.
- After the owner's review: `estimateOutputMagnitudes` moved from `functions/source_functions/` to `operators/output_magnitudes/` (reasons: `decisions.md`). Repeated on
  this final state: debug 3x ✓, normal 3x ✓, refcheck ✓, this WP's Python checks ✓, both examples ✓. Only before the move: ASan (function body unchanged), the WP-108 / 110 checks.

## Reference check
- `perf.py refcheck`: OK (197 / 0 / 0); `perf_reference` output byte-identical to before at 1 and 16 threads.

## Benchmarks (A = WP-129-before, B = WP-129-final; vector pipelines: B = WP-129-after, before the move)
| level | cases | speedup | sum A → B |
|---|---|---|---|
| L1 micro (1 t) | 13 `dim_adapt_ref/{refine, refine_steps10, engine, gain}` | 0.995–1.009 noise; `engine` d10 1.030 [1.008, 1.053] (code placement) | 1.490 → 1.489 s (1.000x) |
| L2 / L3 e2e (16 t) | 17 `^refine/`, `total` | 0.997–1.019, all noise | `refine/` 1.397 → 1.396 s (1.001x), `refine/ expensive` 1.403 → 1.399 s (1.003x) |
| vector pipelines (16 t) | 8 `dar/vec/gauss/cheap`, d10 / d50, m4 / m16 | 0.982–1.006, all noise | 0.1360 → 0.1367 s (0.995x) |

Reports: `micro-final`, `e2e-final`, `e2e-final-passive`, `vector-t16`; before the move `micro`, `e2e`, `e2e-passive` (also neutral). The move changes the LTO partitions: a few functions
get other sizes, so it was measured again. Phase `update` (no code changed there): single cases marked 0.964–0.994 with the default wait policy; passive: all
within noise (before the move 0.997–1.005; final, the cached d50 cases: wide intervals, e.g. `interp` 6.73 → 6.59 ms, 0.933 [0.695, 1.253]).

## Attempts not kept (prototypes outside the library)
- Scale from the root's contribution: output ≈ 1e-17 at the center → budget exhausted, the other output worse than today (interpolation d6 3e-3 vs. 5e-5, quadrature d30 4e-3 vs. 7e-7).
- Scale from the current |Q_k|: integral ≈ 0 → 40k evaluations or budget exhausted instead of 13k; depends on the call history.
- Only the stop per output: 39k instead of 23k evaluations (example). Only the ranking: may stop too early (moments: 4e-6 instead of 2e-7).
- 16 points for the magnitudes: down to 0.05x of the true maximum (64: 0.46x, 256: 0.69x).

## Profile shift / follow-ups
- **New small WP (owner, stop 1)**: f = 0 at the root in *all* outputs → a tolerance stops the call after one evaluation with 100 % error, scalar functions too. Idea: ignore the tolerance
  until the root is refined (d more tensor grids; changes scalar results only where a call stops at the root today; no help if f is also 0 at the first neighbours).
- Possible later: per-output scaling built into the engine (option B), if setting two norms proves error-prone.
- `results/WP-108/python_checks.py` / `cpp_reference.cpp` need the new names (`ClenshawCurtisNodes()`, `setGrowthFunction`) to run again.
- Documentation backlog: relative accuracy per output (two places, `absTolerance` = relative accuracy, quadrature × volume), pilot call as the alternative without extra evaluations,
  the round-off output, the interpolation gain's tolerance is an estimate (true error 1.6x the tolerance in a new test).
- Tooling: running the test suites in a process pool cuts a debug run from ≈ 200 to 56 s; could go into `perf.py test` (protected, owner).

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`; it also resets the master's uncommitted STATUS / PLAN / HISTORY edits: ask first)
