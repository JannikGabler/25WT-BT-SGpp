# WP-92 — Grids + consumers on `NodeStorage`, `NodeTable` removed

Status: PROPOSED · Date: 2026-11-29 · Base commit: c311814d5
Recommendation: owner decision needed — design implemented as agreed, nodes bitwise unchanged, memory −20…−29 MiB on both sg d2 L20 cases and generation 1.2–2.4× faster there; but `quad/sg/cc-uq/b0/d2/L20` shows a real +3–4 % operator shift (cause not found; total within noise), and generation is 10–95 µs slower on small shifted-domain grids.
Machine: `perf.py calibrate` ratios e2e 1.005 / 0.998, micro 1.001 / 1.000 (burst / sustained; session start 1.006 / 0.999, 1.021 / 0.998)

## Change
- `SparseGridBase` holds `misc::SGNodes` (new, `miscellaneous/sparse_grid_nodes/`): the grid's `NodeLine`s, per (dim, level) a unit and a domain `misc::NodeSlot {nodes, nNodes, line}` (16 B), `firstSlotOfDim`, `maxLvl`, `NodeStorage*`. Generation (`tools::sparse_grid_node_generation::genSGNodes`): keys per (dim, level) exactly as in the prompt (regular `(f, func(l), 0)`, boundary view iff `l ≥ offset`; delta `(f, func(l), l > 0 ? func(l−1) : 0)`, view iff `l == offset`), plus the same key on the domain interval; de-duplicated (hash map), **one** `getLines` batch (the storage does the unit-first phase split itself, so two calls were unnecessary). On [0, 1] the domain key equals the unit key → domain slots point into the unit lines (no copy).
- Public API (agreed): `SparseGrid` / `DeltasSparseGrid(genInstr, NodeStorage& = getGlobalNodeStorage())`; `getUnitNodes` / `getDomainNodes` (spans) / `nNodes` / `maxLvl` / `getNodeStorage` replace `getUnitNodeTable` / `getDomainNodeTable`; internal `getSGNodes()`. `TensorGridView` (still 32 B) and `TensorGridCTDataIterator` read the slots; `nodeVectorInDim` removed (textbook helpers on spans); `computeMetaValues` from the slots; `operator==` unchanged.
- Consumers: `QuadWeightTable` rows = distinct (unit line, node count) of the slots (= (line, boundary choice); dims with equal lines share rows, also with different count functions); `comp1DWeights` / `DSGLinInterpIndex` use `maxLvl` / `getUnitNodes`; `DSGGlobalInterpIndex` (D5) takes its regular unit lines from the grid's storage in one batch — it still **copies** them into `std::vector`s because `InterpolationMethod::basisValues` takes a `std::vector` (WP-94), so its `memoryBytes()` is unchanged. Removed: `NodeTable`, `node_table_generation.*`, dead `grids/extensive_sparse_grid.*`, `operators/quadrature/fast_quadrature.*` (D2; the live `tools/.../extensive_sparse_grid_generation` stays, MIVec uses `partitionForExtensiveSG`). `NodeFamily`: the three in-place `DataVector&` overloads removed, `using` lines kept.
- Owner requests in the session (after the first measurements; snapshot `WP-92-final`): `SparseGridBase::setStorage()` removed — the protected base constructor `SparseGridBase(coreAttributes, mis, deltaNodes, nodeStorage)` takes over the MI set and generates the nodes (no half-built state; `SGNodes` has no default constructor, so a grid always has a storage; DSG nestedness check in a helper of the member-initializer); `GridNodes` → `misc::SGNodes` (sparse-grid specific: nodes per (dim, level)), files `miscellaneous/sparse_grid_nodes/`, `tools::sparse_grid_node_generation::genSGNodes`, `getSGNodes()`. Stale `.os` / `.lint` artifacts of the removed / renamed sources deleted.
- SWIG: forwarders on the new accessors, `getNodeStorage` (`_owner` = grid), constructors keep a custom storage alive (`_nodeStorage = args[1]`). Docs: CLAUDE.md §2 / §6 (custom storage must outlive its grids; views point into the lines, `toTensorGrid()` copies hold their own nodes), module-reference, python-bindings (removed in-place `DataVector` overloads), Doxygen, comments mentioning node tables.
- Files (67, +1366 / −1579 incl. new files): new `miscellaneous/sparse_grid_nodes/{sparse_grid_nodes.hpp,sparse_grid_nodes.cpp,node_slot.hpp}` (no `node_slot.cpp`: aggregate), `tools/sparse_grid_generation/sparse_grid_node_generation.{hpp,cpp}`, `tests/grids/grid_nodes_pinning_test.cpp`; changed `grids/*`, iterator, data contexts, DSG quadrature tools, textbook ops, `node_families/node_family.*`, `constants.hpp`, `sgpp_combigrid.hpp`, `combigrid.i`, `Functions.i`, 10 test files, `perf_micro.cpp` (+2 cases), docs; deleted 8 files.

## Gain vs. cost
- Gain (16 t, `e2e.md`): `quad/sg/equi-exp/b0/d2/L20` total 283.2 → 258.3 ms (1.125, faster; recheck 8 rounds 1.074, noise), generation 37.4 → 15.7 ms; `quad/sg/cc-uq/b0/d2/L20` generation 68.9 → 53.2 ms; `quad/dsg/equi-exp/b0/d3/L16` total 1.009 (faster), generation 0.92 → 0.57 ms. Sums: suite 35.983 → 35.897 s (1.002×, noise), `expensive/` 15.716 → 15.680 s (noise). High-d cases neutral.
- Costs: `quad/sg/cc-uq/b0/d2/L20` operator 361 → 378 ms (0.933 [0.895, 0.973] at 8 rounds; total 0.978, noise). Reproduced outside `perf_e2e` (standalone loop, same grid, the uq formula: median 353.7 → 365.0 ms, n = 20) but **not** with an `exp` integrand; same evaluated points, same weight rows / TG order, same integrand code (64-byte shift, same cache-line offset), no THP, fixed `MALLOC_MMAP_THRESHOLD_` does not remove it, whole-process IPC 1.94 vs 1.88 → cause not identified (node/weight buffer placement now that the domain copy is gone is the remaining candidate). `quad/dsg/equi-exp/b1/d15/L7` operator 0.997 SLOWER at 8 rounds (−5 ms of 1.15 s; DSG row loop, see micro). Small shifted-domain grids: generation +10…+95 µs (e.g. `interp/sg/cc/b0/d2/L12` 215 → 310 µs, `interp/sg/cc/b0/d10/L2` 51 → 79 µs; ≤ 0.12 % of their totals, all totals within noise): domain lines are never retained, so every construction re-creates them through the storage (allocation of handle + buffer, lock pass, hashing ≈ 0.4 µs per line; key collection ≈ 3 µs at d5 L6), and on d2 L12 the two non-retained unit lines (12 290 nodes) fall below `MIN_NODES_FOR_CONCURRENCY` (2^14) and are generated serially (the old table counted all rows and went parallel).
- Memory (`e2e.md`, recheck): `MEM−` `quad/sg/equi-exp/b0/d2/L20` 131.3 → 102.2 MiB (r8 116.1 → 103.9), `quad/sg/cc-uq/b0/d2/L20` 199.2 → 178.7 MiB (r8 193.1 → 169.6) — the expected −32 MiB domain copy within the spreads; `quad/dsg/equi-exp/b0/d3/L16` 45.4 → 44.8 MiB (expected −1 MiB, unflagged); `MEM+` `interplin/dsg/equi/b1/d2/L16/p16384` 21.4 → 22.3 MiB (r8 21.3 → 22.2, +0.9 MiB; not explained — candidate: lines allocated by two parallel phases touch more malloc arenas). Geomean B/A 1.000; floor 10.3 → 10.5 MiB.
- API / functionality: as agreed (accessors, constructors, `NodeTable` and `DataVector&` overloads removed; Python loses the in-place variants). Cache-entry description text of the SG quadrature weight table changed ("… per distinct unit node list of the grid").
- Maintainability: −213 lines net (incl. tests and docs); one node representation (storage lines) for grids, operator data and later refinement; no per-grid tables, no `findDimsWithSameNodes`.

## Tests
- Pinning (passed on the unchanged code, debug ×3): new `grid_nodes_pinning` (views bitwise == families / `mapToDomain` for e/c/h/mixed, b0/1/2, unit/shifted, d = 1–3; `QuadWeightTable` rows bitwise == rule weights; `DSGGlobalInterpIndex` nodes bitwise == `genNodes`, same methods; concurrent construction from up to 16 `std::thread`s == serial), `grid_storage_pinning`, `sparse_grid_core_attributes_test`, `grid_outlives_generation_instruction_test`, operator / kernel pinning, caching tests, `node_storage_test`, `delta_node_families_test`, whole suite.
- Rewritten `sparse_grid_storage_test` (10 cases): nodes per (dim, level) bitwise, [0, 1] domain nodes are the unit memory (shifted not), d = 1, empty MI set (`maxLvl` 0), lines shared across dims / intervals, own maximum levels per dim, SG + DSG share level 0, offsets 0 vs 2 share lines with shifted views, custom storage used exclusively (global untouched), nodes valid after `clear()` with `nLines` = distinct lines in use, default = global; views == copies, ranges, equality, delta counts. Adapted: `quadrature_weights_test`, `quadrature_test` / `vector_quadrature_test` (empty-list fixtures on slots), `deltas_sparse_grid_test`.
- Results: debug `test --repeat 3` ✓ · normal `--repeat 3` ✓ · ASan ✓ (memory-capped) · Python ✓ (`SG_PYTHON=1` build: only the known SWIG warnings 389 / 509; `results/WP-92/python_checks.py` at 1 / 16 t; 12 / 12 examples). All repeated on the final sources (after the `setStorage` removal and the rename).

## Reference check
- `perf.py refcheck`: WARN, only the known owner-accepted `interp/sg/equi/b0/d2/L5/cos-shifted` (same in WP-92-before). `perf_reference` output before vs. after bitwise identical at 1 and 16 threads, also for `WP-92-final` (`reference-diff.txt`, `refcheck-final.txt`).

## Benchmarks (A = WP-92-before, B = WP-92-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread; `micro.md`, `micro-kernels-r10.md`; repeated constructions in one process find the small unit lines retained):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| micro/gen/sg/cc/b0/d2/L20 | 138.0 ms | 98.6 ms | 1.393 | [1.374, 1.412] |
| micro/gen/sg/equi/b0/d2/L20 (new) | 70.6 ms | 31.3 ms | 2.260 | [2.239, 2.281] |
| micro/gen/sg/cc/b0/d2/L20/shifted (new) | 175.0 ms | 167.9 ms | 1.042 | [1.036, 1.049] |
| micro/gen/dsg/equi/b0/d3/L16 | 1.85 ms | 0.83 ms | 2.208 | [2.169, 2.247] |
| micro/gen/dsg/equi/b1/d20/L6 | 18.73 ms | 15.92 ms | 1.177 | [1.166, 1.188] |
| micro/gen/sg/cc/b1/d20/L5 | 11.86 ms | 11.20 ms | 1.062 | [1.051, 1.074] |
| micro/interplin/sg/equi/b1/d2/L8 | 4.99 µs | 4.88 µs | 1.026 | [1.014, 1.038] |
| micro/dsg/row_loop/equi/b0/d10/L7/s256 (10 rounds) | 125.1 ms | 154.0 ms | 0.906 | [0.767, 1.071] ~ |
| micro/interp/global_tg/* (5), node_storage/* (4), other row_loop (3) | | | 0.990–1.009 | all ~ |

The row-loop d10 case is bimodal in both builds (124 vs 200 ms per sample, switching within a process); `perf stat -I`: slow intervals IPC 1.8 with ≈ 5 op-cache misses / kI, fast ones IPC 3.3 with 1–2 (the known op-cache placement of this loop); B lands in the slow mode more often (15 / 48 vs 2 / 48 samples > 150 ms on core 4, 12 processes each).

L2/L3 e2e (16 threads; full suite + `expensive/`, `e2e.md`; recheck 8 rounds `e2e-recheck-r8.md`):

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 283.16 ms | 258.27 ms | 1.125 | [1.008, 1.255] |
| quad/sg/equi-exp/b0/d2/L20 | generation | 37.35 ms | 15.71 ms | 2.427 | [2.090, 2.819] |
| quad/sg/cc-uq/b0/d2/L20 (r8) | total | 433.41 ms | 438.93 ms | 0.978 | [0.948, 1.008] |
| quad/sg/cc-uq/b0/d2/L20 (r8) | operator | 361.33 ms | 378.48 ms | 0.933 | [0.895, 0.973] SLOWER |
| quad/sg/cc-uq/b0/d2/L20 (r8) | generation | 68.38 ms | 58.54 ms | 1.211 | [1.099, 1.335] |
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.95 ms | 83.44 ms | 1.009 | [1.003, 1.015] |
| quad/dsg/equi-exp/b1/d15/L7 (r8) | total | 1.166 s | 1.169 s | 0.997 | [0.994, 1.001] |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.831 s | 6.829 s | 1.006 | [0.989, 1.024] |
| interp/sg/cc/b0/d2/L12/p64 | generation | 215.1 µs | 309.7 µs | 0.698 | [0.639, 0.762] |

Sum of medians (total): suite A = 35.983 s, B = 35.897 s, saved 85.7 ms (1.002×, noise) · `expensive/` 15.716 → 15.680 s · cached 1.018 → 1.002 s. 71 of 73 `total` rows within noise, 2 faster, 0 slower.

Peak memory: `MEM−` quad/sg/equi-exp/b0/d2/L20 131.3 → 102.2 MiB (0.778), quad/sg/cc-uq/b0/d2/L20 199.2 → 178.7 MiB (0.897); `MEM+` interplin/dsg/equi/b1/d2/L16/p16384 21.4 → 22.3 MiB (1.043) · geomean 1.000 · floor 10.3 / 10.5 MiB.

Final sources (`setStorage` removal + rename; A = WP-92-after, B = WP-92-final): micro `gen/*` + `node_storage/lookup_hit/*` sum 395.00 → 393.84 ms (1.003×; `micro-final.md`; one case −0.7 % in the unchanged MI-set generation, two DSG cases +1.3 / +1.4 %); e2e cross-section of 8 cases (`e2e-final.md`): all `total` within noise, sum 17.660 → 17.679 s (0.999×), memory geomean 0.996, no flags.

## Attempts not kept
- none (no variant implemented). Parallel chunks for one large line (candidate from WP-91): not done — a generic version needs a sub-range generator (`NodeFamily` virtual, interface change); the alternative (OpenMP inside each family's generator) is per-family. Expected: cold cc d2 L20 generation ≈ −35…−40 ms (43 ms single-line critical path). → follow-up / owner decision.

## Profile shift / follow-ups
- Investigate the uq-only operator shift on `quad/sg/cc-uq/b0/d2/L20` (+3–4 %, reproducible with `results/WP-92`-style standalone loop) before / with WP-93; first check per-thread timelines of the TG loop and buffer placement of the 16 MiB line vs. weight row.
- `MIN_NODES_FOR_CONCURRENCY` now counts only the lines a batch must generate (retained ones are skipped): 2^14 is too high for expensive families (cc: 12 k nodes ≈ 240 µs serial on d2 L12); options: lower to 2^12–2^13, or gate by the largest own line; measure equi first.
- Per-construction cost of domain lines (never retained): ≈ 0.4 µs / line + key collection; options: per-dimension de-duplication instead of hashing every key (≈ −3 µs at d5 L6), a cheaper storage path for domain lines.
- WP-94 (`basisValues` on spans) would let `DSGGlobalInterpIndex` hold `NodeLine`s instead of copies (D5 completed).
- Refinement: helpful — slots are per (dim, level) with `firstSlotOfDim`; growing a dimension's levels appends slots and lines (lines never move), keys are count-based; `SGNodes` is rebuilt cheaply from one batch. Blocking: none; the slot array of a growing grid must be re-laid out (views of the old layout dangle), so refinement should rebuild `SGNodes` per step rather than patch it in place.
- e2e harness: retained small lines make samples after the first slightly optimistic (visible here as the faster `gen/*` micro numbers; e2e generation of large cases unaffected) → WP-95 as planned.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep combigrid/tests/grids/grid_nodes_pinning_test.cpp` to keep the pinning test)
