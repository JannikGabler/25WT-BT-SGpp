# WP-139a — Bug fix: global interpolation with Clenshaw-Curtis nodes without boundary nodes

Status: PROPOSED · Type: bug fix (functional change agreed by the owner; judged like a refactoring) · Date: 2026-12-20 · Base commit: ce44ad9d9
Recommendation: accept — `interpolate` is now the polynomial interpolant on every level without boundary nodes (SG and DSG), judged cases neutral; at high levels without boundary the first call is O(n²) and loses accuracy at the ends of the domain until WP-139b1 brings the closed-form weights (table below).
Machine: `perf.py calibrate` ratios e2e 1.001 / 0.998, micro 0.994 / 0.998 (burst / sustained)

## Change
- `SecondTypeChebyshevNodes::getInterpolationMethod`: node sets without boundary nodes get `getBarycentricFormula(*this, nNodes, false)`; sets with boundary nodes keep `getOptBarycentricFormula()`.
- `misc::InterpMethodTable` checked: it shares a method only between dimensions with the same family **and** growth, at the same level, and the boundary choice depends on the level only → no wrong sharing possible, no change; now pinned by a test.
- The bug is confirmed for the `DeltasSparseGrid` too (before: by reading only), scalar and vector-valued.
- Docs: `OptBarycentricFormula` + getter (`@warning`: not for node sets without boundary nodes), `SecondTypeChebyshevNodes`, module-reference.md (4 places), CLAUDE.md §6.
- Files: `node_families/second_type_chebyshev_nodes.{cpp,hpp}`; comments only: `optimized_barycentric_formula.hpp`, `optimized_barycentric_formula_getter.hpp`; CLAUDE.md, module-reference.md; 5 test files (below).

## Gain vs. cost
- Gain: correctness. Before, d = 1, smooth f: error 2.2e-6 at L4, 2.9e-8 at L6; after: 3e-15 at L4. Performance of all judged cases: neutral.
- **Cost, only for many inner nodes without boundary** (no boundary at all, or a large offset; offset 3 has at most 7 such nodes and stays at ≈ 1e-14 and the old speed). SG, d = 1, cc, no boundary; d = 2 and the DSG cost the same (`cold-warm-{before,after}.txt`). Warm calls are unchanged. Errors: max. over 4 points incl. x = 1, f = exp(0.7 x):

| level (inner nodes) | cold before, 1 / 16 t | cold after, 1 t | cold after, 16 t | warm after, 1 / 16 t | error before | error after |
|---|---|---|---|---|---|---|
| L7 (255) | 0.010 / 0.014 ms | 0.80 ms | 0.22 ms | 0.009 / 0.013 ms | 5.3e-9 | 7.3e-14 |
| L9 (1023) | 0.022 / 0.031 ms | 12.0 ms | 1.5 ms | 0.021 / 0.030 ms | 3.9e-11 | 6.8e-12 |
| L10 (2047) | 0.039 / 0.052 ms | 47.6 ms | 5.6 ms | 0.037 / 0.053 ms | 8.7e-12 | 1.7e-11 |
| L12 (8191) | 0.22 / 0.19 ms | 761 ms | 85 ms | 0.14 / 0.19 ms | 1.6e-13 | 2.4e-10 |
| L14 (32767) | 0.74 / 0.76 ms | 12.2 s | 1.35 s | 0.54 / 0.76 ms | 2.2e-14 | **2.0e-8** |
| L16 (131071) | 3.1 / 3.5 ms | not run (> 10 s) | 21.6 s | – / 3.2 ms | 2.8e-14 | 1.9e-7 |

- **Accuracy at high levels** (not expected in the plan): for smooth f the fixed version is *less* accurate than the wrong formula from L10 on, because the wrong one still converges with n. Cause: round-off of the O(n²) log sums; compensated summation lowers it 2.0e-8 → 9.0e-11 at n = 32767. It shows at the ends of the domain (outside the inner nodes); inside, the error stays ≤ 4.2e-12 (`proto/weight_accuracy.txt`). The closed form (−1)^i sin²θ_i gives ≤ 3.2e-14 everywhere in ≈ 1 ms instead of 1.0 s.
- **Owner decision in the session (2026-12-20)**: keep the agreed change, the closed form comes with WP-139b1 (alternative offered: an `includeBoundary` version of `OptBarycentricFormula` now). Reasons: levels up to ≈ L12 stay usable (85 ms once per process at 16 t, error ≤ 4e-10), and WP-139b1 introduces the closed form anyway.
- Memory: unchanged (geomean B/A 1.001, no flag); the global weight cache now also keeps 8 B per node for these node sets.
- API / functionality: interpolation results for cc without boundary nodes corrected (agreed). At offset 2 (3 inner nodes) only last bits can change.
- Maintainability: +4 code lines, no new structure.

## Tests
- Pinning (unchanged code, debug ×3): the whole suite without the new cases.
- Extended: `textbook_operators` — offsets 0–3 and no boundary, mixed families per dimension, anisotropic grids without boundary (applies to all its operator comparisons); new case `global_interpolation_equals_optimized_on_deltas_sparse_grids`. The fixed tolerance for 33 equidistant nodes became a bound from the interpolation's condition number (computed in the test).
- New: `interpolation_without_boundary_nodes_test.cpp` — polynomials of the highest degree n − 1 per level (L0–L6, offsets 0–5 and none) and on tensor grids, SG and DSG, scalar and vector; equal node counts with / without boundary nodes via custom growths (cc, equi, cheb1). None of them uses the classes WP-139b1 removes.
- They fail on the unchanged code (2804 failed checks, all with cc at offsets ≥ 3, 5 or none, or in the equal-count case; `new-tests-before.txt`) and pass now. Tolerance margin ≈ 10x.
- Adapted: `node_family_singletons_test` asserted the bug (cc always returns the closed-form method); `barycentric_weight_cache_test` covers cc without boundary; `user_interpolation_method_test` kept a raw pointer to a method it does not own (would dangle for such node sets) and now holds the `shared_ptr`.
- Results: debug `--repeat 3` ✓ · normal ×3 ✓ · ASan ✓ (the 6 affected suites) · Python ✓ (`SG_PYTHON=1`, 14 / 14 examples, `python-check.txt`)

## Reference check
- `perf.py refcheck`: WARN, 3 known `cos-shifted` cases (equi: `dsg d1/L6`, `sg d2/L5`, `dsg d2/L5`), none caused by this change: `perf_reference` before vs. after is **bitwise identical** at 1 and 16 threads (`reference-diff.txt`).

## Benchmarks (A = WP-139a-before, B = WP-139a-after; speedup = A/B, > 1 is faster)
L1 micro `^micro/interp/` (`micro.md`, 1 thread; `micro-t16-openblas1.md`, 16 threads): sums 1.000x / 0.998x. `SLOWER` verdicts, all ≤ 1.2 %, also on untouched equi cases (code placement / noise level):

| case | t | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| interp/sg/cc/b0/d1/L6 | 1 | 4.53 µs | 4.58 µs | 0.988 | [0.982, 0.994] |
| interp/sg/equi/b0/d2/L1 | 1 | 3.62 µs | 3.64 µs | 0.995 | [0.991, 0.999] |
| interp/dsg_fresh_index/equi/b0/d3/L2 | 1 | 25.72 µs | 25.84 µs | 0.992 | [0.985, 1.000] |
| interp/sg/cc/b0/d2/L1 | 16 | 4.82 µs | 4.83 µs | 0.988 | [0.977, 0.999] |
| interp/global_tg_scalar_x_m/cc/b0/d10/L2/m32 | 16 | 1.313 s | 1.320 s | 0.990 | [0.983, 0.997] |
| interp/global_tg_scalar_x_m/cc/b0/d2/L12/m32 | 16 | 30.04 ms | 30.26 ms | 0.995 | [0.991, 0.998] |

L2/L3 e2e `^interp/` (16 threads, `e2e.md`): all 14 cases `~ (noise)` in `total` and `operator`:

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| interp/sg/cc/b0/d10/L2/p8 | total | 1.611 s | 1.616 s | 1.000 | [0.993, 1.006] |
| interp/sg/cc/b0/d7/L4/p16 | total | 969.6 ms | 969.7 ms | 0.998 | [0.985, 1.011] |
| interp/dsg/cc/b0/d10/L2/p8 | total | 391.6 ms | 391.0 ms | 1.000 | [0.997, 1.004] |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 104.4 ms | 104.4 ms | 0.997 | [0.984, 1.010] |

Sum of medians: A = 4.866 s, B = 4.871 s (0.999x) · peak memory geomean B/A 1.001, 0 flags, floor 10.8 / 10.6 MiB · reports: `combigrid/perf/results/WP-139a/`

## Attempts not kept
- none in the library. Prototype only: compensated log sums (accuracy better, still O(n²) and worse than the closed form).

## Profile shift / follow-ups
- **WP-139b1**: the closed-form weights are more than a speedup here, they restore the accuracy at high levels. Suggested acceptance test: error ≤ ~1e-12 at L12–L14 without boundary, at x = 0 and 1. The weights also follow from the nodes alone, (−1)^i x_i (1 − x_i) (= sin²θ_i / 4, no sines): equally accurate, ≤ 3.2e-14 up to n = 32767 (`proto/weights_from_nodes.txt`). Note for the judging: 139b1 changes the results for cc without boundary nodes (more accurate), not only the last bits at high levels. If 139b1 is postponed, the closed form for this node set alone is a small separate fix.
- The same log sums serve cheb1 (and equi) at high levels: probably the same loss near the ends for cheb1 (not measured); 139b1's closed form would cover it.
- No judged or reference interpolation case has inner-only levels with more than 1 node, which is why the bug stayed unnoticed. Suggest one `interp/…/bnone` reference case (protected file, owner).
- Custom families derived from `SecondTypeChebyshevNodes` now also enter the global weight cache by address (the documented lifetime rule applies to them, too).
- Documentation backlog: without boundary nodes, interpolation near the ends is an extrapolation (the condition grows with n); first-call cost of generic weights; `getOptBarycentricFormula()` only with boundary nodes.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply --keep combigrid/perf/PLAN.md combigrid/perf/STATUS.md combigrid/perf/HISTORY.md` (keeps `summaries/` and `results/`; the three files are the master session's staged edits)
