# WP-07 — Generic barycentric formula: global weight cache, methods bound to a node set

Status: PROPOSED · Type: optimization · Date: 2026-12-20 · Base commit: 008322cbf
Recommendation: accept — generic (equi / cheb1) basis values 15–48x, whole calls up to 12.5x (1 t) / 30x (16 t), outputs bitwise unchanged, suite neutral; cost: a fixed overhead on tiny grids (below) and a breaking change for custom node families.
Machine: `perf.py calibrate` ratios e2e 1.000 / 0.999, micro 1.001 / 1.001 (burst / sustained)

## Change
- **Owner decisions in the session** (`results/WP-07/decisions.md`, options + numbers `interface-options.md`): caching is hidden in `BarycentricFormula`, `InterpolationMethod` is unchanged; `NodeFamily::getInterpolationMethod(nNodes, includeBoundary)` **replaces** the one-argument version and returns `std::shared_ptr<const InterpolationMethod>`, valid for exactly that node set; cache public in C++ (not in Python); adjustable keep threshold, default keep all; key = three own fields.
- **Cache**: `BarycentricWeightCache` (`SharedCache` instance, key family / inner count / boundary choice), `getGlobalBarycentricWeightCache()`, cleared by `clearGlobalCaches()`. Weights come from the family's own nodes (bitwise those of the node lines), so grids on a custom `NodeCache` share them.
- **Formula**: `getBarycentricFormula(family, n, includeBoundary)` returns a formula holding cached weights (n ≤ 2: the shared instance); `getBarycentricFormula()` still computes them per call for any nodes.
- **Operators**: `misc::InterpMethodTable` ((dimension, level) → method) is built once per SG call / DSG index, before the parallel loop; no lock, virtual getter or O(n²) work in the loops.
- **Weights of one node set in parallel** from 100 nodes on (rows; thread-count independent). Without it, cold calls were up to 1.35x slower at 16 t (`cold-large-v1.txt`).
- Files: new `barycentric_weight_cache/*`, `miscellaneous/barycentric_weight_cache/*`, `miscellaneous/data_contexts/interpolation_method_table.*`, 2 test files; changed: node families, barycentric formula + getter + weights, SG / DSG interpolation tools and index, `constants.hpp`, `clear_global_caches.*`, umbrella header, `combigrid.i` (comment), 9 tests, `perf_micro.cpp`, `perf_interp_{explore.cpp,sol.hpp}`; docs CLAUDE.md, `claude/module-reference.md`, `claude/python-bindings.md`.

## Gain vs. cost
- Gain: the four judged generic cases 142.6 → 125.0 ms (−17.6 ms); suite otherwise neutral. Main value: WP-110 and equi / cheb1 users at higher levels.
- Memory: geomean B/A 0.998, 0 `MEM+`, 2 `MEM-` (`refine/sg` d100, allocator states as in WP-136).
- **Cost on tiny grids** (1–10 tensor grids, also cc): 1 t +0.06–0.16 µs per call (cc d1 L6 4.38 → 4.54 µs). 16 t: mostly +0.2–0.5 µs, but cc d1 L0 **4.3 → 7.2 µs**; in stand-alone harnesses tiny cc calls took 6.2–6.4 instead of 4.4–5.3 µs, in another one with the same library 4.5 instead of 4.4. A driver copy that keeps its table between calls is slow too, so the table explains only 0.1–0.3 µs; the slower mode depends on the process and allocator state (smaller gap without tcache), its cause is not found, and the old library never showed it (`tiny-*.txt`).
- First call of a program on a tiny generic grid: +0.1–0.6 µs (1 t), +1.3–3.2 µs (16 t).
- API: breaking for custom node families (one override). Python unchanged.
- Maintainability: ≈ 500 new lines in `src/` incl. Doxygen; one more global cache, but the operators get simpler kernels.

## Tests
- Pinning (unchanged code, debug ×3): whole suite + new `generic_formula_operators_test` (cold / warm / cleared caches, custom `NodeCache`, offsets 0 / 1 / 2 / none, mixed families, concurrent user threads; bitwise against a family without cached weights).
- New: `barycentric_weight_cache_test`, a case in `clear_global_caches_test`. Adapted to the new getter: the custom families of 2 existing tests and of the new pinning test (custom *methods* unchanged, except one test wrapper that now owns its method), `node_family_singletons_test` (equi / cheb1 no longer return the singleton for n ≥ 3), `grid_nodes_pinning_test` (compares basis values instead of pointers), 4 others.
- Results: debug `--repeat 3` ✓ · normal ×3 ✓ · ASan ✓ · TSan ✓ (`tsan.sh`, 3 runs, 30 cases) · Python ✓ (`SG_PYTHON=1`; `python-checks.txt`, 14 / 14 examples). After the debug ×3 / ASan / TSan runs one constant moved into the cache policy (no behavior change); rerun since: 19 affected debug cases, the normal suite ×3.

## Reference check
- `perf.py refcheck`: WARN (1 and 16 threads), the 3 known `cos-shifted` cases with the values of WP-07-before. `perf_reference` before vs. after bitwise identical at 1 and 16 threads (`reference-diff.txt`).

## Benchmarks (A = WP-07-before, B = WP-07-after; speedup = A/B)
L1 micro (1 thread, `micro.md`; 16 threads, `micro-t16-openblas1.md`, with `OPENBLAS_NUM_THREADS=1`):

| case | t | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| basis_values_sg/equi/b0/d3/L5 | 1 | 294 µs | 6.16 µs | 47.9 | [47.5, 48.2] |
| basis_values_sg/cheb1/b0/d5/L4 | 1 | 305 µs | 19.8 µs | 15.2 | [14.4, 16.1] |
| interp/sg/equi/b0/d2/L7 | 1 / 16 | 2.21 ms / 998 µs | 274 / 45.5 µs | 8.04 / 22.2 | [7.98, 8.11] / [21.6, 22.9] |
| interp/dsg/equi/b0/d2/L7 | 1 / 16 | 1.67 ms / 982 µs | 133 / 32.1 µs | 12.5 / 29.7 | [12.5, 12.6] / [28.1, 31.3] |
| interp/sg/equi/b0/d2/L1 (3 tensor grids) | 1 | 4.71 µs | 3.64 µs | 1.292 | [1.270, 1.314] |
| interp/sg/cc/b0/d1/L6 | 1 | 4.38 µs | 4.54 µs | 0.965 | [0.959, 0.971] SLOWER |
| interp/sg/cc/b0/d1/L0 | 16 | 4.34 µs | 7.20 µs | 0.595 | [0.581, 0.609] SLOWER |
| interp/sg_cold/equi/b0/d1/L0 | 1 | 1.89 µs | 2.50 µs | 0.755 | [0.736, 0.774] SLOWER |
| interp/sg_cold/equi/b0/d3/L2 | 16 | 12.6 µs | 15.1 µs | 0.832 | [0.792, 0.875] SLOWER |
| interp/sg_cold/equi/b0/d2/L7 | 16 | 1.00 ms | 226 µs | 4.41 | [4.17, 4.66] |

`barycentric_1d/generic/n65` (plain nodes) 1.024, other `barycentric_1d` and `micro/node_storage/*` neutral (`lookup_hit_concurrent/n1` 0.976, code not touched).

L2/L3 e2e (16 threads, full suite, cold caches, `e2e.md`; nothing SLOWER):

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.71 ms | 2.68 ms | 2.391 | [2.196, 2.604] |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.40 ms | 12.59 ms | 1.777 | [1.767, 1.787] |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.52 ms | 5.42 ms | 1.359 | [1.111, 1.661] |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 106.00 ms | 104.29 ms | 1.018 | [1.005, 1.031] |

Sums: suite 35.233 → 35.315 s (0.998x), of which +78 ms is one noisy cc quadrature case (`mivec/sg/cc-exp/b1/d15`, OpenBLAS pool; repeated with one OpenBLAS thread: 20.12 vs. 20.07 ms) · `expensive/` 1.000x · `refine/` 1.011x (d100 cases, allocator states).

## Attempts not kept
- `prepareFor` on `InterpolationMethod`, opaque data + overloads, weights vector (prototypes, same speed): owner wants caching out of that interface.
- Lookup inside every 1D call: locked 6.5 µs at 16 t; with a thread-local table +8 ns (1 t) / +28 ns (16 t) and weights kept alive after `clear()`.
- Batch query per call: not faster than one query per node set (a hit costs ≈ 75 ns, not 0.25 µs). No cache for n ≤ 3 / 5 / 9: never faster.

## Profile shift / follow-ups
- **WP-110**: fetch `getInterpolationMethod(n, includeBoundary)` once per (dimension, level) — or build an `InterpMethodTable` on the refinement's node handler — and evaluate many points. Weights are kept across `refine` steps; nothing blocks refinement.
- **WP-138**: two keys now hold the family's address (`NodeLineKey`, `BarycentricWeightKey`); the restriction is documented at both.
- **WP-137**: with two real users still no contention in a library path; hits 74–77 ns → stays low priority.
- Tiny grids at 16 t: the 4.4 / 6.4 µs modes are unexplained (try `perf c2c`-like tools, aligned per-thread scratch). A serial path for 1–2 tensor grids cannot see the cost of f (gate rule).
- SG `interpolate` builds the table for all levels 0 … L, also those without a tensor grid with c ≠ 0 (d = 1: cold weights 4/3 of the needed work).
- `micro/sol/interp_tg/cheb1` now uses cached weights (it takes the production rule): not comparable with older snapshots.
- 16 t micro runs need `OPENBLAS_NUM_THREADS=1`: without it, calls of a few µs measured ≈ 2 ms. Worth a README note.
- Documentation backlog: which method is valid for which nodes; custom families should return `getBarycentricFormula(*this, n, includeBoundary)`.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply --keep combigrid/perf/PLAN.md combigrid/perf/STATUS.md combigrid/perf/HISTORY.md` (keeps `summaries/` and `results/`; the three files are the master session's staged edits).
