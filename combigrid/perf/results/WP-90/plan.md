# WP-90 — `NodeStorage`: implementation plan

Date: 2026-11-28 · Base commit 624acb583 · Design (approved by the owner in-session):
[design.md](design.md) · Inventory: [inventory.md](inventory.md) · Prototype + measurements:
`proto/` (`node_layout_check`, `node_storage_proto*`, `stress.txt`, `bench.txt`),
[memory_estimate.txt](memory_estimate.txt). Prototype timings: in-tree library build, 16 threads,
exploratory (no `perf.py` envcheck/calibrate; not used as evidence of a gain).

## 1. Recommendation in short

1. Implement the design in **three WPs**: the storage on its own (WP-91), the grids and all
   consumers on it with `NodeTable` removed (WP-92), the owning `TensorGrid` on line handles
   (WP-93). Each leaves the library, the tests and the Python bindings working.
2. Run them **before WP-74**; close **WP-58** as merged into WP-92; WP-92 also does hygiene item
   **D5**.
3. Expected effects (estimates): memory −32 MiB on each sg d2 L20 [0, 1] case, −1 MiB dsg d3 L16,
   ≈ 0 elsewhere; generation −4 … −7 ms on sg d2 L20, neutral elsewhere; operators neutral. The
   value is architectural (shared lazy lines, no per-grid tables, a base for the refinement).

## 2. Work packages

Feature / architecture WPs (decisions made in WP-90): tests first, the judged suite must stay
bitwise and neutral where judged code is touched (refcheck incl. `nodeChecksum` + `ab e2e`).
Order = dependency order.

| WP | Scope | Files (new unless noted) | Tests | Benchmarks | Depends on | Risk |
|---|---|---|---|---|---|---|
| **WP-91** `NodeStorage` core | `NodeLineKey` (+ hash), `misc::NodeLineData`, `NodeLine`, `NodeStorage` (lazy batch queries, parallel own generation with per-line `exception_ptr`, wait-after-own, retention `min{max{K, S_f}, R}` for unit lines, domain lines never retained, `clear()` keeping in-use lines findable, threshold setters re-classifying, `nLines` / `nRetainedLines` / `memoryBytes`), `getGlobalNodeStorage()` (never destroyed); `NodeFamily`: delta generators by counts `genDeltaNodes*(nInner, nInnerCoarser, …)` + `getSuggestedKeepThreshold()` (default 0); the one library caller of the delta API (`node_table_generation.cpp: genRow`) adapted; umbrella header; SWIG (`NodeLineKey`, `NodeLine`, `NodeStorage`, getter; the changed `NodeFamily` methods) | `node_storage/{node_line_key,node_line_key_hash,node_line,node_storage,node_storage_getter}.{hpp,cpp}`, `miscellaneous/node_storage/node_line_data.hpp`; changed: `node_families/*` (incl. the missing banner of `node_family.{hpp,cpp}`), `tools/sparse_grid_generation/node_table_generation.cpp`, `sgpp_combigrid.hpp`, `combigrid.i` (+ node-family `.i` if separate), `constants.hpp` (defaults K, R) | new `node_storage_test`: lazy generation; bitwise == family generators (regular, delta, boundary / inner views, 3 families, levels 0–20); level-0 delta == regular (same object); [0, 1] domain key → the unit line object; shifted interval == `mapToDomain` bitwise; retention boundaries (n = T retained, T + 1 released; K vs. S_f vs. R cases via a test family with S_f > 0; domain lines never retained); `clear()` keeps in-use lines valid and findable; setters re-classify; handles outlive a destroyed custom storage; non-nested delta key throws and leaves the storage usable (also from the parallel path); concurrency stress (16 `std::thread`s, the prototype's driver as a Boost test, small sizes; portable: thread count from the machine). Adapted: `delta_node_families_test` (count API). TSan: the stress test built without OpenMP under `results/WP-28/tsan.sh`-style script; ASan run | micro (new, `perf_micro.cpp`): `micro/node_storage/lookup_hit/{d20L6,d2L20}` (batch of existing lines), `micro/node_storage/cold/{cc,equi}/d2L20` (16 t) vs. `micro/gen/sg/*` today; refcheck (`nodeChecksum` bitwise: delta API change) + `ab e2e '^quad/dsg/'` neutrality (DSG generation calls the renamed API) | WP-90 | low–medium: concurrency (mitigated by the prototype's deadlock rule and TSan), the public `NodeFamily` change |
| **WP-92** Grids + consumers on `NodeStorage` | `SparseGridBase` holds `misc::GridNodes` (lines, unit / domain slots `{ptr, n, line}`, `firstSlotOfDim`, `maxLvl`, `NodeStorage*`); grid generation = de-duplicated key batch → slots (inner / boundary views; [0, 1] domain slots = unit lines); constructors `SparseGrid` / `DeltasSparseGrid(genInstr, NodeStorage& = getGlobalNodeStorage())`; accessors `getUnitNodes` / `getDomainNodes` / `nNodes` / `maxLvl` / `getNodeStorage` (remove `getUnitNodeTable` / `getDomainNodeTable`); `TensorGridView` + `TensorGridCTDataIterator` read the slots (`nodeVectorInDim` removed; textbook helpers on spans); `computeMetaValues` from the slots; `QuadWeightTable` keyed by (line, boundary choice); `DSGQuadIndex` `maxLvl`; `DSGGlobalInterpIndex` regular lines from the storage (**D5**); `DSGLinInterpIndex::collectDeltaNodes` from `getUnitNodes`; remove `NodeTable`, `node_table_generation.*`, dead `extensive_sparse_grid*` / `fast_quadrature.cpp`; SWIG (constructor overloads + keep-alive, plain wraps of the accessors, `getNodeStorage`); docs (CLAUDE.md §2 / §6, module-reference, python-bindings, Doxygen) | `miscellaneous/grid_nodes/{grid_nodes,node_slot}.{hpp,cpp}`, `tools/sparse_grid_generation/grid_node_generation.{hpp,cpp}`; changed: `grids/*` (minus `node_table.*`), `miscellaneous/iterators/tensor_grid_ct_data_iterator.hpp`, `miscellaneous/data_contexts/{quadrature_weight_table,deltas_sparse_grid_global_interpolation_index,deltas_sparse_grid_linear_interpolation_index}.*`, `tools/operators/quadrature/deltas_sparse_grid_quadrature_tools.cpp`, `operators/textbook/*`, `constants.hpp`, `combigrid.i`, tests, `perf_micro.cpp` (unprotected; `getUnitNodeTable` users if any), docs | pin first (pass on unchanged code): `grid_storage_pinning`, `sparse_grid_core_attributes_test`, `grid_outlives_generation_instruction_test`, operator / kernel pinning suites, caching tests (evaluated points). Rewrite `sparse_grid_storage_test` on the new accessors: bitwise unit nodes == family, domain == `mapToDomain`(unit), [0, 1] domain nodes **are** the unit lines (same pointer), shifted not; slots per dim incl. mixed families / unequal intervals / boundary offsets 0 / 1 / 2 / d = 1 / empty MI set; SG and DSG of one family share lines (same pointers), two SGs with different offsets share; grid nodes stay valid after `clear()`; a grid on a custom storage uses only that storage (global storage untouched); views == copies; `QuadWeightTable` rows == today's weights bitwise; `DSGGlobalInterpIndex` nodes == old regenerated nodes bitwise; concurrent construction of grids from several threads (std::thread, overlapping families) → identical results; Python checks (WP-50 style: accessors, custom storage keep-alive, `getNodeStorage().nLines()`) | refcheck (1 / 16 t, bitwise; `nodeChecksum`); **full** `ab e2e` (≈ 20 min; memory: expect `MEM−` on both `quad/sg/*/b0/d2/L20` ≈ −32 MiB, `quad/dsg/equi-exp/b0/d3/L16` −1 MiB; generation −4 … −7 ms there) + `expensive/`; micro `gen/*`, `micro/dsg/row_loop/*`, `micro/interplin/sg/*` d2 (view access), `micro/interp/global_tg/*` | WP-91 | medium–high: lifetime (dangling slots), hot-path access, bitwise nodes, Python, size of the change (≈ 70 files like WP-18) |
| **WP-93** `TensorGrid` on line handles | `TensorGrid` = per dimension `NodeLine` + boundary choice + cached pointer / count; constructors: `TensorGrid()`, from `(std::vector<NodeLine>, boundary choice per dim)`; `TensorGridView::toTensorGrid()` shares the grid's lines (view gets a cold `const NodeLine*`, 32 → 40 B); raw-node constructors removed; node API = the view's (`nGPInDim`, `nodesInDim`, `nodeSpanInDim`, `getNodesPerDim()` by value, `getGPCntPerDim`, `getGridPoint`); grid-point iterators on a per-dimension pointer array; SWIG (constructors, `getNodesPerDim` unchanged name) | changed: `grids/tensor_grid.*`, `grids/tensor_grid_view.*`, `miscellaneous/iterators/tensor_grid_iterator.hpp`, `miscellaneous/tensor_grid/*`, `combigrid.i`, `tests/operators/quadrature/delta_quadrature_test.cpp` (expected TGs from storage lines), `tests/grids/tensor_grid_iterator_test.cpp`, `perf_micro.cpp` / `perf_interp_sol.hpp` / `perf_interp_explore.cpp` (unprotected: `getNodesPerDim()` by value), docs | pin first: `tensor_grid_iterator_test`, `toTensorGrid` / `toTensorGridCTData` tests in `sparse_grid_storage_test`, `delta_quadrature_test`; new: a `TensorGrid` from a view shares the lines (same pointers, outlives the grid), iterators yield the same points in the same order as today (golden list incl. d = 1, inner-only dims, boundary dims), `getNodesPerDim()` == the view's; Python: `getDomainTensorGrid(i).tensorGrid.getNodesPerDim()` unchanged values | micro `micro/interplin/sg/equi/b1/d2/*`, `micro/interp/global_tg/*`, `micro/dsg/row_loop/*` (view size 40 B; WP-18: by-value views +15 % at d2) + `ab e2e '^(interp\|interplin)/'`; drop the cold pointer (→ `toTensorGrid` via the grid) if a kernel loses | WP-92 | low–medium: view size on the hot path, Python API of `TensorGrid` |

Suggested order: **WP-91 → WP-92 → WP-93 → WP-74** (then WP-21 / WP-51 as planned). WP-91 is
useful on its own (count-based delta API = first step of WP-63 / A1).

## 3. Details per WP

### WP-91
- Start from `proto/node_storage_proto.hpp`, not from scratch, but: generate directly into the
  line buffer (a `std::span<double>` overload of the family generators or a `DataVector` line
  buffer) instead of copying; process own lines largest first; one lock pass per batch (the
  prototype's `unordered_set` per batch goes: mark created lines in the batch vector).
- Batch semantics to document: duplicate keys in one batch share one line; a batch from inside an
  OpenMP region generates serially (nested parallelism off, as today).
- The defaults K = 4096, R = 2^20 live in `constants.hpp` (`constants::node_storage`).
- Python: `NodeStorage()` with keyword thresholds, `getGlobalNodeStorage()`,
  `NodeLine.nodes(includeBoundary)` returning a `DataVector` copy, `clear`, `nLines`,
  `nRetainedLines`, `memoryBytes`, threshold getters / setters.

### WP-92
- Grid generation: build the keys per (dim, level) — regular: `(f, func(l), 0, I_dim)`, view with
  boundary iff `l ≥ offset`; delta: `(f, func(l), l > 0 ? func(l − 1) : 0, I_dim)`, view with
  boundary iff `l == offset` — de-duplicate, one `getLines` for unit keys and one for domain keys
  (the storage does the phase split), fill the slots. `computeMetaValues` unchanged in shape.
- Keep `MIN_NODES_FOR_CONCURRENCY` gating inside the storage's batch.
- Hold every grid line by its `NodeLine` in `lines_`; slots must never outlive `lines_` (both
  members of the grid; slots point into lines held by the same object).
- `operator==`: unchanged semantics.
- Remove the WP-58 entry (merged) and hygiene D5 in PLAN.md (master).
- Check `CLAUDE.md §6` gotchas to update: "Zero-coefficient tensor grids …" (unchanged), add:
  "a custom `NodeStorage` must outlive its grids", "views of a grid point into its lines; a
  `TensorGrid` copy holds its own references".

### WP-93
- If the 40-byte view costs on a kernel: keep the view at 32 B and offer `toTensorGrid()` through
  `TensorGridCTDataView` / the grid (which has the handles) instead.

## 4. Impact on the judged suite and on PLAN.md

- WP-91: judged code touched only by the delta API rename in DSG generation → refcheck +
  `^quad/dsg/` A/B neutral. WP-92: all operators read nodes through the new slots → full refcheck
  (bitwise, `nodeChecksum`) and full `ab e2e` incl. `expensive/`; expected `MEM−` on the d2 L20
  quadrature cases. WP-93: the view size → interp / interplin A/B.
- Protected files: none changes. `perf_e2e.cpp` / `perf_reference.cpp` use only `nTG()`,
  `domainTensorGrids()`, `unitTensorGrids()`, `.mi`, `.coefficient`, `.tensorGrid`, view `nGP()`,
  `getGPCntPerDim()`, `getNodesPerDim()` (grep) — all kept.
- Retention and the e2e harness: samples after the first find the small lines retained (≤ 4096
  nodes); their generation is µs-level → the generation metric moves < 0.1 ms; the large lines of
  d2 L20 are released with each grid and regenerated per sample as today.
- PLAN.md: WP-58 → merged into WP-92; D5 → done by WP-92; WP-60's location note → key by (line,
  boundary choice); WP-74 → after WP-93 (may read the storage lines instead of copying, optional);
  WP-80 → after WP-92 (reads `getDomainNodes`); WP-63 (A1) → builds on WP-91's count-based delta
  API.

## 5. Risks and mitigations

| Risk | Mitigation |
|---|---|
| Dangling spans (slots / views after a line dies) | slots and handles are members of the same grid; views documented as today; ASan run with the rewritten storage tests; a `TensorGrid` copy holds its own handles (WP-93) |
| Static init / destruction order | never-destroyed global instance; lines do not reference the storage; test: handles outliving a destroyed custom storage |
| Deadlock / races in lazy generation | the deadlock rule (generation never queries or waits; wait only after the own lines), prototype stress 50 × 16 t + TSan clean; TSan on the real implementation (WP-91) |
| Exceptions in the parallel generation | per-line `exception_ptr`, rethrown after the region; test from the parallel path |
| Hot-path regressions | same load depth by design; micro + e2e A/B in WP-92 / WP-93; fallback for the view size (WP-93) |
| Bitwise node changes | same generators; `nodeChecksum` refcheck; bitwise tests against the generators |
| Python bindings | `SG_PYTHON=1` build + WP-50-style checks in every WP; keep-alive for custom storages; `global` avoided as a name |
| Scope creep | weight storage, `InterpolationMethod::basisValues` on spans, DSG lin-interp index on lines, per-family boundary-set flag: follow-ups only |

## 6. Follow-ups (not planned here)

- `InterpolationMethod::basisValues(pos, const std::vector<double>&, …)` → span: removes the
  per-TG-per-dimension node copy in `fillBasisValues` (public interface; hot path of SG global
  interpolation).
- A weight storage on the same mechanism (quadrature weights keyed by (family, n, boundary)), with
  WP-60 and WP-62's hierarchical rule table.
- Per-family flag "boundary set ≠ inner set ∪ {0, 1}" when such a family (Leja from the endpoints,
  Gauss–Lobatto) is added.
