# WP-139c — Re-design part 3: nestedness by node positions, growth functions as objects

Status: PROPOSED · Type: feature + clean-up (agreed breaking changes, WP-138 plan §2, §4) · Date: 2026-12-24 · Base commit: 2064fe69c (part A, committed by the owner; before it 748f6cb2e)
Recommendation: accept — the DSG works for every nested family × growth, the listed code is gone, results bitwise unchanged, e2e 1.001x; one small known cost (second shared handle per dimension) at d = 100.
Machine: `perf.py calibrate` ratios e2e 1.003 / 0.999, micro 0.996 / 0.998

## Change
- **Part A** (committed): `perf_reference` 188 → 195: `quad/sg/{equi,cc,cheb1}-linear/…/d2` (even node counts: trapezoidal rule, the other parity of the Chebyshev weights). More than the equidistant cases asked for, as Clenshaw-Curtis has its own branches there. Details: `results/WP-139c/reference/README.md`.
- **Nestedness**: `NodeFamilyBase::positionsInFinerSet(n, nFiner)` → optional positions, default compares the nodes (4e-15); equi / cc by the counts (`tools/node_families/uniform_index_nesting`). `genInnerNodes(out)` and `genDeltaNodes(n, m, out)` replace the `…WithoutBoundary` names; `genDeltaNodes` has a default, so a custom family needs nodes, rule and `==` only. cheb1 uses the defaults.
- **Delta order**: `misc::DeltaNodeOrders` (`miscellaneous/data_contexts/`) builds it level by level, shared by consecutive dimensions with equal nodes; replaces the loops in `comp1DWeights` and `addRowsOfDim`.
- **Growths** (`functions/growth_functions/`): `GrowthFunctionBase` (`nInnerNodes`, pure virtual `==`), `GrowthFunction`, `DoublingGrowth`, `LinearGrowth(first, step)` (both `final`); `set/getGrowthFunction(s)(ForDim)`. `SGCoreAttributes::resize` fills with doubling growth (was a null pointer).
- **Python**: growths bound like families, function-pointer typemaps and `%callback` gone; `positionsInFinerSet` → tuple or `None`. Examples, CLAUDE.md, module-reference.md, python-bindings.md, Doxygen updated.
- **Removed**: `isNested`, both `getNodeIdxMap…`, `NodeIdxLvlMapFunc`, `areNodesOfAllDimsNested`, `Lvl2GPCntFunc` and its two functions; also `getDeltaNodeCnt`, `compNodeIdxLvlMapFuncs`, `mapDeltaNodeIdxToRegular`, `equidistant_nodes_utilities`.
- **Check** (as in the plan): `DeltasSparseGrid::updateClosureDependentData` compares every pair of consecutive levels up front (construction and `refine`; new levels only; once for consecutive dimensions with equal family and growth).
- **Owner's review 2026-12-24**: the first version left the check to the exception of `genDeltaNodes` to save generation time. A custom family with an own generator that forgets it was then accepted: `quadrature` / `interpolate` threw only when called, `interpolateLinear` returned 0.233 instead of 0.180 without an error. Owner decided: back to the check up front; test `Delta_Generator_Without_Check`.
- Protected patch 2 `results/WP-139c/growth/` (2 files, renames only): applied and rehashed by the owner, not committed; belongs to this change.
- Files: src 41 (+904 / −731, mostly documentation of the new interfaces), tests 51 (+1071 / −685), examples 22, bindings 2, benchmarks 3.

## Gain vs. cost
- Gain: standard CC growth (1, 3, 5, 9 points), slow growths, tripling, cheb1 with 1, 3, 9, 27, … now work on the DSG; errors name the levels: "… in dimension 1 the inner nodes of level 0 (count 1) are not all inner nodes of level 1 (count 2) …".
- Performance: e2e neutral; long 1D node sets on the DSG faster (the weights are allocated once): `quad/dsg/equi-exp/b0/d3/L16` 1.14x.
- Costs, micro only: the check on long 1D node sets, DSG generation `equi/b0/d2/L20` 1.36 → 1.80 ms, `cc` 34.5 → 35.1 ms, `equi/b0/d3/L16` 151 → 178 µs (< 0.1 % of that e2e case); ≈ +1.5 µs per d100 grid (L0 0.89x, L1 0.95–0.97x, L2 within noise); 16 threads building d100 L1 grids from *one shared* instruction 0.68x (SG) / 0.71x (DSG), on top of the 0.72x of WP-139b2.
- Memory: geomean B/A 1.000; MEM−: `quad/dsg/equi-exp/b0/d3/L16` 46.7 → 39.9 MiB; MEM+: `refine/sg/…/bnone/d100` 46.1 → 55.3 MiB, `refine/dsg/…/b1/d100` 46.6 → 48.8 MiB: glibc's adaptive mmap threshold, with a fixed one 38.4 / 38.2 and 40.0 / 40.0 MiB.
- Behavior: a DSG checks only the levels it has. So cheb1 with doubling growth is accepted up to level 1 (1 → 3 is nested) and throws from level 2 on; non-nested growths are fine at level 0.

## Tests
- Pinned before the change: whole suite (normal build, 782 cases ×1; not repeated ×3 and not in debug on the unchanged code), `perf_reference`, the operator pin of WP-139b2 (12,860 lines).
- New: `nested_growths` (16 family × growth combinations × d1 / d3 × 4 boundary offsets, DSG = SG within 1e-11; mixed dimensions; messages; a delta generator without a check; `refine` with custom growths and into a level that is not nested), `delta_node_orders`, `growth_functions`, `NodeFamily_positions_in_finer_set` (overrides = default, brute force). Removed with their functions: delta node counts, node index maps, `isNested`.
- Results on the final code (C++ examples: first version): debug ×3 ✓ · normal ×3 ✓ · ASan ✓ (no reports), 787 cases each · Python ✓ (`python_check.py`, 14 / 14 examples) · C++ examples 14 / 15 (`forward_uq_electron_beam` stopped after 60 s, no result).

## Reference check
- `perf.py refcheck`: OK, 195 OK / 0 WARN / 0 FAIL (1 and 16 threads). All 195 records (final version) and all 12,860 pin lines (first version) bitwise equal before / after at 1 and 16 threads.

## Benchmarks (A = WP-139c-before, B = WP-139c-after; speedup = A/B, > 1 is faster)
L1 micro (`OPENBLAS_NUM_THREADS=1`; new cases: DSG at d100 L0 / L1, `dsg_concurrent`, DSG generation and `prepare` at d2 L20):

| case | t | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| gen/sg/cc/b1/d100/L0 | 1 / 16 | 14.29 / 14.39 µs | 16.06 / 15.85 µs | 0.892 / 0.899 | [0.859, 0.927] / [0.873, 0.926] |
| gen/dsg/cc/b1/d100/L1 (final) | 1 | 55.83 µs | 58.26 µs | 0.958 | [0.954, 0.961] |
| gen/dsg/equi/b0/d2/L20 (final) | 1 | 1.36 ms | 1.80 ms | 0.756 | [0.745, 0.767] |
| gen/sg_concurrent/cc/b1/d100/L1 | 16 | 4.17 ms | 6.14 ms | 0.683 | [0.665, 0.702] |
| gen/dsg_concurrent/cc/b1/d100/L1 | 16 | 4.43 ms | 6.26 ms | 0.710 | [0.687, 0.733] |
| gen/mivec_dsg/cc/b1/d20/S10/n300 | 1 | 3.94 ms | 4.02 ms | 0.982 | [0.975, 0.988] |
| dsg/prepare/equi/b0/d2/L20 | 1 | 202.3 ms | 132.6 ms | 1.514 | [1.489, 1.539] |
| dsg/index_build/refined/cc/b1/d100 | 16 | 18.12 ms | 18.39 ms | 0.984 | [0.972, 0.997] |

"final" = with the check up front (B = WP-139c-after2, `micro-upfront-check.md`), the others from the first version (only the check differs). `gen/dsg/equi/b0/d3/L16` reads 872 → 178 µs in that report: allocator state of A; with fixed glibc thresholds 151 → 178 µs.

L2/L3 e2e, full suite (16 t, 5 rounds, first version, `e2e.md`):

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.35 ms | 73.18 ms | 1.142 | [1.134, 1.150] |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.197 s | 5.196 s | 1.002 | [0.997, 1.008] |
| interp/dsg/cc/b0/d10/L2/p8 | total | 395.2 ms | 395.1 ms | 0.998 | [0.992, 1.004] |
| refine/dsg/cc-gauss/b1/d100/…/cheap | total | 236.1 ms | 237.4 ms | 0.995 | [0.975, 1.017] |
| interp/sg/cc/b0/d7/L4/p16 | total | 971.6 ms | 989.4 ms | 0.982 | [0.970, 0.995] |

Sums: suite 35.305 → 35.253 s (1.001x) · `expensive/` 1.000x · cached 1.000x · `refine/` 0.999x · `refine/ expensive` 1.004x · process floor 10.6 / 10.8 MiB
- **Final version** (`e2e-upfront-check.md`, the 8 DSG cases with long node sets or many dimensions): sums 1.013x / `refine/` 0.998x; `quad/dsg/equi-exp/b0/d3/L16` 1.123x [1.094, 1.152]; no `total` or `generation` SLOWER. The full suite was not repeated (SG code unchanged).
- `interp/sg/cc/{d5,d7,d10}` 0.98–0.99x, also in the repeat (0.987–0.991x): code placement; kernels identical, executed instructions equal to 5 digits (`instruction-counts.txt`). `interp/sg/cheb1/b0/d3/L6` 0.984x (12.4 → 12.6 ms): not repeated, presumably the same.
- `quad/sg/cc-uq/b0/d2/L20` 0.955x in the suite, 1.007x repeated with 8 rounds: noise. `refine/sg/…/bnone/d100` 0.983x repeated, 1.023x with the fixed mmap threshold.

## Attempts not kept
- Check left to the generation of the delta nodes: no cost, but unsafe for custom generators (above). An O(1) virtual next to the positions would remove the cost safely, but adds public API.
- Delta orders per dimension without sharing: `index_build` d100 +2.5 % → shared by equal dimensions.

## Profile shift / follow-ups
- **Reference counts (139d)**: both handles per dimension cost ≈ half of the throughput of the shared d100 instruction. Idea, not tried: handles of built-in objects without a control block (a `shared_ptr` to a static object counts nothing); would remove the costs of WP-139b2 and this WP together.
- 139d: `tools/math/power.hpp` has no user left in the library (one include in a protected benchmark); the many `genNodes…` / `genDeltaNodes…WithBoundary` / `DataVector` convenience overloads of `NodeFamilyBase` are used by tests and Python only (library: the two `…WithBoundary` in-place ones).
- Refinement (WP-110): only new levels are checked; the delta orders are rebuilt after every `refine` with the other operator data.
- Documentation backlog: which growths are nested for which family (equi / cc: n+1 divides n'+1; cheb1: n'/n odd); standard CC growth = small custom class with offset 1 (example in `growth_function_base.hpp`); after a refinement stopped by `maxLevel` in every dimension, a call with a higher limit may add nothing (a full box has no admissible neighbour).
- Tooling: `results/WP-139c/ptest.sh` runs the suite in parallel processes with a passive wait policy: ≈ 20 s (normal) / 50 s (debug) instead of ≈ 6 min. A `SG_PYTHON=1` build replaces `lib/` by one without FFT: rebuild before running tests.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` would also wipe uncommitted `STATUS.md` / `PLAN.md` / `HISTORY.md` edits of the master session: commit or `--keep` them first. It restores the 2 protected files and `protected.sha256`; part A stays.
