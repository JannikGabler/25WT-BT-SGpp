# WP-93 — `TensorGrid` on line handles

Status: PROPOSED · Date: 2026-11-29 · Base commit: 45d6bd91b
Recommendation: accept — the agreed architecture change: one node representation, `TensorGrid` copies without node copies; bitwise-identical results, no runtime change that can be attributed to it.
Machine: `perf.py calibrate` ratios e2e 1.005 / 1.001, micro 0.999 / 1.002 (burst / sustained; start of session 1.005 / 0.999, 0.997 / 0.998)

## Change
- `TensorGrid` holds per dimension a `NodeLine` handle and the boundary choice (whole line or inner part), with cached node pointer / count (`lines_`, `nodesOfDim_`, `nGPPerDim_`, `nGP_`). Constructors: `TensorGrid()` and `TensorGrid(std::vector<NodeLine>, const std::vector<bool>& includeBoundary)` (`std::invalid_argument` on a size mismatch or an empty handle); the raw-node constructors are gone. Node API as the view's: `nGPInDim`, `nodesInDim` (span), `getGPCntPerDim` (`const&`), `getNodesPerDim()` **by value**, `getGridPoint*`; new `getLines()`, `includesBoundaryInDim(dim)`. `getNeighborsForLinInterpolation(point)` (out-of-place) is now `const`. Copies share the lines.
- `TensorGridView` gets one cold `const misc::SGNodesHandler*` (32 → 40 B; `TensorGridCTDataView` 64 → 72 B). `toTensorGrid()` takes the line of each slot from the handler (`unitLineIdx` / `domainLineIdx` + `lines()`; unit vs. domain slots by comparing `slots_` with `unitSlots().data()`; boundary choice = slot size == stored nodes) → same node addresses, no copy, valid after the grid and its storage are gone. A view built without a handler (synthetic test views) throws `std::logic_error` there. `TensorGridCTDataIterator` passes the handler (`SparseGridBase::tensorGrids`).
- Grid-point iterators (`misc::TensorGrid{Const,Mutable}Iterator` + ranges) step through a per-dimension pointer array (`const double* const*`) instead of one concatenated buffer; the const iterator caches dimension 0's pointer for its hot path. Same values, same order.
- SWIG: constructors follow (`TensorGrid(lines, includeBoundary)` from `NodeLineVector` / sequence + `BoolVector` / sequence); `getNodesPerDim` (same name) returns an owned copy (no `_owner`); `nodesInDim(dim)` → `DataVector` copy, `getLines()` → tuple of handles (`%extend` + `%rename`). Rebuilt with `SG_PYTHON=1`.
- Files: `grids/tensor_grid.{hpp,cpp}`, `grids/tensor_grid_view.{hpp,cpp}`, `grids/sparse_grid_base.hpp`, `miscellaneous/iterators/{tensor_grid_iterator,tensor_grid_ct_data_iterator}.hpp`, `miscellaneous/tensor_grid/*.hpp` (docs), `build/pysgpp/combigrid.i`; benchmarks `perf_micro.cpp` (`micro/sol/quad_tg` setup reads `nodesInDim`), `perf_interp_sol.hpp` (`tgNodes`); tests (below); docs CLAUDE.md §2 / §6, `claude/module-reference.md`, `claude/python-bindings.md`.

## Gain vs. cost
- Gain: none intended (architecture). Measured: no e2e change attributable (see table); L1 `micro/tg/iterate_mutable` 1.042x (iterators on the pointer array), `micro/sol/interplin_tg/.../d2` 1.018x; everything else within noise except the DSG row loop (code placement, below).
- Memory: e2e peak RSS unchanged (geomean B/A 1.005, 0 flags; the largest B/A 1.066 is inside its round spread). `toTensorGrid()` / `toTensorGridCTData()` copies no longer copy nodes: a copy costs d × 28 B + 3 vector headers instead of 4 d + 8 Σ nᵢ B (largest TG of sg d2 L20: ≈ 16 MiB → 56 B; all TGs of that grid copied, e.g. Python `getDomainTensorGrids()`: tens of MiB → < 2 KiB). No operator copies tensor grids, so the e2e suite does not see it.
- API / functionality: the agreed change (owner 2026-11-28, WP-90 design Q3). Python `TensorGrid` constructors follow; `getDomainTensorGrid(i).tensorGrid.getNodesPerDim()` gives the same values (checked bitwise against `getDomainNodes`).
- Maintainability / readability: one node representation (`TensorGrid` and views both on the storage lines); test oracles that built `TensorGrid`s from raw nodes now compare against hand-built per-dimension node lists (still independent of `NodeStorage`).

## Tests
- Pinning tests (passed on the unchanged code, debug ×3): `tensor_grid_iterator_test` (all suites), `sparse_grid_storage_test/Struct_Of_Arrays_And_Views` (`toTensorGridCTData`), `delta_quadrature_test`, `sparse_grid_construction_test`, `deltas_sparse_grid_test`, and the new suite `TensorGrid_copied_from_a_view` (`tests/grids/tensor_grid_test.cpp`: golden point lists d = 1 shifted, d = 2 boundary + inner-only dims on [-1, 3] × [0, 1] (domain and unit), offset 2 inner-only; `Copies_Match_Views` for SG / DSG × equi / cc / cheb1 × unit / shifted × offsets 0 / 1, d = 1).
- New / extended: `TensorGrid_on_node_lines` (copies share the lines: same node pointers, `getLines()` / `includesBoundaryInDim` match the slots, offsets 0 / 1 / 2, SG / DSG, d = 1 / 3; a copy outlives grid and custom storage (`NodeStorage(0, 0)`, ASan-checked); construction from lines (counts, nodes, keys, copies share, `==`); empty grids; invalid arguments / handler-less view throw). Adapted: `tensor_grid_iterator_test` random grids from storage lines (random family, count, boundary choice, interval; 0-count dims); `delta_quadrature_test`, `sparse_grid_construction_test`, `deltas_sparse_grid_test` oracles on per-dimension node lists; synthetic views in `quadrature_test` / `vector_quadrature_test` pass `nullptr`.
- Results: debug `test --repeat 3` ✓ · normal `--repeat 3` ✓ · ASan ✓ (memory-capped) · Python (`results/WP-93/python_checks.py`, WP-92 checks, all 12 examples; 1 / 16 threads) ✓

## Reference check
- `perf.py refcheck`: WARN (1 and 16 threads), **pre-existing**: `interp/sg/equi/b0/d2/L5/cos-shifted` ×2.34 — the identical WARN appears for `WP-93-before` (unchanged HEAD). `perf_reference` outputs of before / after are bitwise identical at 1 and 16 threads (`reference-diff.txt`).

## Benchmarks (A = WP-93-before, B = WP-93-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread; 46 cases, `micro.md`; row loop 10 rounds: `micro-rowloop-r10.md`):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| micro/tg/iterate_mutable/equi/b0/d10/L4 | 7.56 ms | 7.23 ms | 1.042 | [1.031, 1.052] faster |
| micro/sol/interplin_tg/equi/b1/d2/L16 | 209.4 ns | 205.5 ns | 1.018 | [1.007, 1.029] faster |
| micro/interplin/sg/equi/b1/d2/L16 | 8.90 µs | 8.86 µs | 1.006 | [0.987, 1.025] |
| micro/interp/global_tg/cc/b0/d10/L2 | 39.21 ms | 39.24 ms | 0.999 | [0.996, 1.003] |
| micro/interp/global_tg/cc/b0/d2/L12 | 923.5 µs | 922.2 µs | 1.001 | [0.995, 1.007] |
| micro/quad/operator/equi/b1/d20/L4 | 106.94 ms | 106.56 ms | 1.005 | [0.996, 1.014] |
| micro/gen/sg/cc/b0/d2/L20 | 98.65 ms | 98.53 ms | 1.001 | [0.997, 1.005] |
| micro/gen/dsg/equi/b1/d15/L7 | 9.19 ms | 9.29 ms | 0.991 | [0.986, 0.997] SLOWER (placement: instructions 9.9596e9 both, cycles +0.5 %) |
| micro/dsg/row_loop/equi/b0/d10/L7/s256 (r10) | 128.51 ms | 128.78 ms | 0.846 | [0.736, 0.972] SLOWER (placement, see follow-ups) |
| micro/dsg/row_loop/cc/b0/d7/L10/s64 (r10) | 89.67 ms | 108.10 ms | 0.913 | [0.823, 1.012] |
| micro/dsg/row_loop/equi/b0/d7/L10/s64 (r10) | 89.30 ms | 102.61 ms | 0.956 | [0.847, 1.079] |
| micro/dsg/row_loop/equi/b1/d20/L6/s256 (r10) | 30.96 ms | 30.88 ms | 1.006 | [0.995, 1.017] |

All other 34 cases (quad process_tg / process_all_tgs / operator / compensated, global_tg, sol/interplin_tg, gen) within noise. Sum of medians 1.533 s → 1.564 s (0.980x), all of it the row-loop cases (row loop alone, 10 rounds: 338 → 370 ms). A first micro run had a foreign-load WARN (a stray analysis script of this session) and was discarded.

L2/L3 e2e (16 threads; `total` and `operator`; 30 cases: all `interp` / `interplin` + 8 `quad` sg / dsg):

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.543 s | 5.545 s | 1.000 | [0.996, 1.004] |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.485 s | 1.482 s | 1.001 | [0.997, 1.005] |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.159 s | 1.157 s | 1.002 | [0.999, 1.006] |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.801 s | 1.799 s | 1.002 | [0.982, 1.023] |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.601 s | 1.599 s | 1.001 | [0.996, 1.006] |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.206 s | 1.186 s | 1.011 | [0.988, 1.035] |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.111 s | 1.110 s | 1.016 | [0.975, 1.058] |
| interp/sg/cc/b0/d7/L4/p16 | total | 972.9 ms | 971.1 ms | 1.002 | [0.989, 1.015] |
| quad/sg/equi-exp/b0/d10/L4 | total | 896.4 ms | 895.1 ms | 0.998 | [0.989, 1.007] |
| interp/dsg/cc/b0/d10/L2/p8 | total | 400.8 ms | 401.1 ms | 0.985 | [0.945, 1.027] |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 103.5 ms | 104.2 ms | 1.015 | [0.926, 1.112] |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 152.6 ms | 152.6 ms | 0.996 | [0.983, 1.009] |
| quad/sg/equi-exp/b0/d2/L20 | total | 257.2 ms | 259.1 ms | 0.998 | [0.895, 1.114] |

All 30 cases × {total, operator}: `~ (noise)`, no `faster` / `SLOWER`. Foreign load ≤ 0.3 %.

Sum of medians (30 cases, total): A = 18.888 s, B = 18.867 s, saved = 20.9 ms (1.001x, within noise) · Full reports: `combigrid/perf/results/WP-93/` (`micro.md`, `micro-rowloop-r10.md`, `e2e.md`, `refcheck.txt`, `reference-diff.txt`, `python-checks.txt`, `python-examples.txt`)

Peak memory:

| case | A | B | B/A | flag |
|---|---|---|---|---|
| interplin/sg/equi/b1/d2/L16/p16384 | 21.0 MiB | 22.4 MiB | 1.066 | ~ (spread 3.0 % / 6.9 %) |
| quad/sg/equi-exp/b0/d2/L20 | 100.3 MiB | 104.0 MiB | 1.038 | ~ (spread 16.9 % / 17.1 %) |
| quad/dsg/equi-exp/b1/d20/L6 | 86.4 MiB | 86.4 MiB | 1.001 | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 28.0 MiB | 27.4 MiB | 0.978 | ~ |

Geomean B/A = 1.005, 0 MEM+ / 0 MEM- · process floor A = 10.2 MiB, B = 10.3 MiB

## Attempts not kept
- none (the fallback — 32 B view with `toTensorGrid()` through the grid — was not needed: no kernel loses with the 40 B view).

## Profile shift / follow-ups
- DSG row loop `forEachGPWithGlobalWeight` (scalar): body byte-identical (840 instructions, size 0xf47), moved by +0x3c0 (0x975c0 → 0x97980, both 64 B aligned); instructions per 4 samples 3.5987e9 vs 3.5988e9, op-cache misses +10–30 %. B shows the known slow mode (WP-99: 124 vs. 200 ms per sample) more often → code placement; for WP-100.
- Dimension-adaptive refinement: helpful — a `TensorGrid` of a step can be kept across steps (it holds its lines; no grid needed), and refinement drivers can build tensor grids directly from `NodeStorage` lines (`TensorGrid(lines, includeBoundary)`). Nothing blocks it.
- `tensor_grid_iterator.hpp`'s file comment still names a `TensorGridPoint` type (the element is `TensorGridIteratorElement`); `gridPointsImmutable`'s Doxygen was a TODO (written now).
- Python `TensorGrid.getGridPoint(idx)` stays unchecked (as before).
- Deviation from the plan: `delta_quadrature_test` builds its expected points from the independently generated delta nodes (local odometer), not from storage lines as PLAN.md suggested — keeps the oracle independent of `NodeStorage`.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep combigrid/tests/grids/tensor_grid_test.cpp` to keep the pinning suite — its second suite needs the new API)
