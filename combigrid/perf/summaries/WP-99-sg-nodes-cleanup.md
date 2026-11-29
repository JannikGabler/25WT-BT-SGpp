# WP-99 — Clean-up / simplification after WP-92 (`SGNodesHandler`, spans, one `nodesInDim`)

Status: PROPOSED · Date: 2026-11-29 · Base commit: 45640c71f
Recommendation: accept — the owner's agreed clean-up is implemented. Results are bitwise unchanged and the retired instruction counts on the hot paths are identical. The −2.3 … −3.6 % on DSG quadrature (e2e) is a build artifact: LTO partitioning drops a 4-byte `endbr64` and shifts the row loop by 16 bytes. The code change itself does not cause it.
Machine: `perf.py calibrate` ratios e2e 1.003 / 0.999, micro 0.997 / 0.996 (burst / sustained; before the final measurements 1.005 / 0.999, 0.995 / 0.999)

## Change
- Plan with the owner first (`results/WP-99/plan.md`: opinions, decisions, as implemented). Decisions: points 1, 2, 4, 5, 6, 7 plus the further simplifications A and B implemented. Point 3 (references in `TensorGridView`): option 1, left as is. Scratch node arrays as spans: measured and rejected (see below).
- 1: `misc::SGNodes` → `misc::SGNodesHandler`. Files `sparse_grid_nodes_handler.{hpp,cpp}`, member `nodeHandler_`, `getSGNodesHandler()`, `genSGNodesHandler`.
- 2/6: `firstSlotOfDim()`, `unitSlots()` and `domainSlots()` return `std::span`s. `QuadWeightTable::firstSlotOfDim_` is a span.
- 4: `misc::NodeSlot` removed. A slot is a `std::span<const double>` (also 16 B). The line indices moved to parallel arrays in the handler (`unitLineIdx` / `domainLineIdx`). The handler builds its slots from (lines, per-slot line indices, per-slot boundary choice) and asserts ascending nodes in debug builds. `genSGNodesHandler` only collects keys and boundary choices. `unitNodes` / `domainNodes` replace `unitSlot().span()`.
- 5: `TensorGridView::nodesInDim` returns a span; the pointer variant and `nodeSpanInDim` are removed. The kernels' setup functions use span locals and call `.data()` only where a pointer goes into a scratch array (owner's request).
- 7 + A: `DSGLinInterpIndex` reads the grid's unit slots and no longer copies or sorts them (`collectDeltaNodes`, `appendSorted`, `rowOffset_`, `nodeOffset`, `nodes` removed). `DSGGlobalInterpIndex` drops `rowOffset_` / `setRowOffsets`. Both hold a `const SGNodesHandler&`: grids are immovable, since the cross-call cache holds a mutex. Index rows = the handler's slot indices.
- B + comments: `TensorGridCTDataView::tensorGrid` reads "domain or unit nodes"; the `nodesOfProjDepth` doc says "node lines" instead of "node table". One-line notes explain the raw pointers at the scratch members and at the `TensorGridView` members.
- Docs: CLAUDE.md §2, module-reference.md, python-bindings.md, a comment in `combigrid.i` (not wrapped; no SWIG change).
- Files (36, +520 / −434; src 27 files, +348 / −399): handler (new, replaces `sparse_grid_nodes.*`, `node_slot.hpp` deleted), node generation, `sparse_grid_base.*`, `tensor_grid_view.*`, CT-data iterator / view, DSG lin / global interp indices, `quadrature_weight_table.*`, both weighted-sum tools + scratches (comments only), SG global / lin interp tools, textbook ops, 5 test files, docs.

## Gain vs. cost
- Gain: none intended (readability / API hygiene). E2E (`e2e.md`, 16 t, 44 cases `^(quad|interp|interplin)/(sg|dsg)/`): SG quadrature, all interpolations and interplin within noise except `quad/sg/equi-exp/b0/d10/L4` 1.012 and `interplin/dsg/equi/b1/d2/L16` 1.031 (faster).
- Cost (judged): all 8 `quad/dsg/` cases have operator 0.964–0.977 (e.g. `equi-exp/b0/d10/L7` 5.371 → 5.534 s, `cc-uq/b0/d10/L7` 6.823 → 6.976 s); `interp/dsg` d5 / d7 0.993–0.995. Sum of medians 34.813 → 35.223 s (0.988x).
  - Cause (perf stat, `quad/dsg/equi-exp/b0/d7/L10`, 16 t): instructions identical (3.414e11 in both), cycles +4 %, op-cache misses 99.6 M → 167 M.
  - The scalar `forEachGPWithGlobalWeight` (aligned to 64 B against op-cache misses) is instruction-identical apart from its first 4 bytes. Before, it was `….lto_priv.0`: placed in another LTO partition than its caller, made visible across partitions, so it got an `endbr64`. After, it lands in its caller's partition, has no `endbr64`, and the loop padding differs. Every hot loop therefore sits 16 bytes away from where it was.
  - Partition assignment follows the code size of the whole library, so the effect flips with unrelated changes. Not fixable inside this WP's scope (see follow-ups).
- Memory: geomean B/A 0.998. `MEM−` `interplin/dsg/equi/b1/d2/L16/p16384` 22.9 → 18.5 MiB, consistent with point 7 (the index no longer copies 2 × 2^17 delta nodes ≈ 2 MiB; the rest is arena spread). Floor 10.6 / 10.4 MiB.
- API / functionality: internal only, as agreed (`misc` types, `getSGNodesHandler`, `TensorGridView::nodesInDim` returns a span). Python unaffected (types not wrapped). `DSGLinInterpIndex::memoryBytes()` (cross-call cache bytes) shrinks by the dropped node copy. The index no longer sorts nodes of a family that violates the ascending contract; a debug assert now checks it at grid generation.
- Maintainability: −51 lines in src; one node representation (spans); index rows = grid slots (no duplicated offsets).

## Tests
- Pinning (existing, adapted to renames only): `grid_nodes_pinning`, `grid_storage_pinning`, `sparse_grid_storage_test`, `quadrature_weights_test`, `interpolation_pinning`, `linear_interpolation_tools_test`, `deltas_sparse_grid_test`, DSG lin / global interp tests, `cross_call_operator_data_test`, `quadrature_test` / `vector_quadrature_test` (slot fixtures as spans). They passed on HEAD at WP-92 acceptance; equality before / after shown by the bitwise `perf_reference` diff.
- New: `sparse_grid_storage/Handler_Slots_And_Line_Indices` (dimension-major layout, each slot views the line its index names with the boundary choice of its level, unit vs. domain line on [0, 1] / shifted, SG + DSG, b0/1/2, d = 1, empty MI set); `dsg_linear_interpolation/Index_Rows_Are_The_Grid_Slots` (rows = slot indices, delta nodes = the grid's unit nodes, same memory); `dsg_global_interpolation/Index_Rows_Are_The_Grid_Slots`. These use the new API, so they cannot run on the old code.
- Results: debug `test --repeat 3` ✓ · normal `--repeat 3` ✓ · ASan ✓ (memory-capped) · Python ✓ (`SG_PYTHON=1` build: only the known SWIG warnings 389 / 509; 12 / 12 examples, `results/WP-92/python_checks.py` 0 failures at 1 / 16 t: `python-examples.txt`, `python-checks-t{1,16}.txt`).

## Reference check
- `perf.py refcheck`: WARN, only the known owner-accepted `interp/sg/equi/b0/d2/L5/cos-shifted` (same in WP-99-before). `perf_reference` WP-99-before vs. WP-99-after bitwise identical at 1 and 16 threads (`reference-diff.txt`).

## Benchmarks (A = WP-99-before, B = WP-99-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread, 8 rounds; `micro.md`; sum 2.250 → 2.233 s, 1.007x):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| quad/process_tg/equi/b0/d10/L4 | 14.14 ms | 13.91 ms | 1.014 | [1.006, 1.022] |
| dsg/operator/equi/b0/d5/L8 | 49.66 ms | 50.45 ms | 0.987 | [0.975, 0.998] |
| dsg/process_delta_tgs/equi/b0/d10/L7/s256 | 223.68 ms | 225.78 ms | 0.989 | [0.984, 0.994] |
| dsg/row_loop/equi/b0/d10/L7/s256 (bimodal) | 199.53 ms | 145.32 ms | 1.176 | [1.001, 1.381] |
| dsg/row_loop/cc/b0/d7/L10/s64 | 90.22 ms | 109.43 ms | 0.882 | [0.787, 0.988] |
| interp/global_tg/cc/b0/d10/L2 | 39.25 ms | 39.20 ms | 0.999 | [0.993, 1.004] |
| interplin/sg/equi/b1/d2/L16 | 8.83 µs | 8.88 µs | 0.999 | [0.981, 1.018] |
| gen/sg/cc/b0/d2/L20 | 98.64 ms | 98.51 ms | 1.001 | [0.997, 1.005] |
| gen/complete_mis_with_coeffs/d20/L6 (untouched code: placement control) | 45.11 ms | 45.40 ms | 0.995 | [0.990, 0.999] |

L2/L3 e2e (16 threads, 5 rounds; `e2e.md`):

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.371 s | 5.534 s | 0.970 | [0.966, 0.974] |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.823 s | 6.978 s | 0.977 | [0.971, 0.983] |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.165 s | 1.197 s | 0.973 | [0.968, 0.978] |
| quad/sg/equi-exp/b0/d10/L4 | total | 901.4 ms | 892.2 ms | 1.012 | [1.003, 1.020] |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.305 s | 1.301 s | 0.990 | [0.957, 1.025] |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.598 s | 1.603 s | 1.000 | [0.985, 1.015] |
| interp/dsg/cc/b0/d7/L4/p16 | total | 151.8 ms | 152.9 ms | 0.993 | [0.987, 0.998] |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.823 s | 1.801 s | 1.012 | [0.992, 1.033] |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 157.2 ms | 152.0 ms | 1.031 | [1.024, 1.038] |

Sum of medians (44 cases): A = 34.813 s, B = 35.223 s, saved = −0.410 s (0.988x; ≈ 0.39 s of it from the 8 `quad/dsg/` cases) · Full reports: `combigrid/perf/results/WP-99/`

Peak memory: `interplin/dsg/equi/b1/d2/L16/p16384` 22.9 → 18.5 MiB (0.811, `MEM−`); largest B/A `quad/dsg/cc-uq/b0/d7/L10` 29.0 → 29.5 MiB (1.016) · Geomean B/A = 0.998 · process floor A = 10.6 MiB, B = 10.4 MiB

## Attempts not kept
- Scratch node arrays as `std::vector<std::span<const double>>` (owner's request; `results/WP-99/scratch-spans/`). Bitwise identical. E2E 0.997x (high-d b0 quadratures 0.987–0.993, DSG b1 1.011–1.015); micro DSG `row_loop` b1 d20 0.867 (placement-dominated, constant integrand), the row-loop function retired +12 % instructions (16-byte stride and 64-bit count in the per-row odometer). Reverted at the owner's decision; one-line notes at the members.

## Profile shift / follow-ups
- **LTO partitioning moves the DSG row loop** (`endbr64` on / off via `.lto_priv` promotion → ±16 B → ±3 % on all `quad/dsg/`). Candidates for a WP (flags = owner decision): `-flto-partition=one` / `-flto-partition=balanced` with a fixed count, explicit alignment of the row loop (e.g. `-falign-loops=32`, or an `asm(".p2align 5")` before the loop), or moving `forEachGPWithGlobalWeight` into the same TU as its only callers. A stable placement would also make `micro/dsg/row_loop` less bimodal.
- WP-96 (cc-uq d2 L20 operator +3–4 % since WP-92): check the same mechanism (`.lto_priv` / `endbr64` on the SG weighted-sum loop in WP-92-before vs. after) before deeper analysis.
- PLAN WP-93 entry: node API now `nGPInDim`, `nodesInDim` (span; `nodeSpanInDim` is gone). Line access for `toTensorGrid()`: `SGNodesHandler::unitLineIdx` / `domainLineIdx` (+ `lines()`), via a cold handler pointer in the view (32 → 40 B), as in WP-93's plan.
- Stale `.os` / `.lint` artifacts of `sparse_grid_nodes.*` / `node_slot.hpp` remain in the tree (build artifacts; delete with the next clean).

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
