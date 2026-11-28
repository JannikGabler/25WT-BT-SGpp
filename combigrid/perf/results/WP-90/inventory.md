# WP-90 — Inventory: every node storage and node consumer in combigrid (base commit 624acb583)

Paths relative to `combigrid/src/sgpp/combigrid/` unless stated. "Row" = one `base::DataVector` of
a `NodeTable`. Verified facts are marked ✓ (code read or measured in this session).

## 1. Node producers

| Producer | Where | What it generates | Notes |
|---|---|---|---|
| `NodeFamily::genNodes(n, out, includeBoundary, startIdx)` / `genNodesWithBoundary` / `genNodesWithoutBoundary` (virtual) | `node_families/node_family.{hpp,cpp}` | regular nodes on [0,1], sorted ascending ✓ | `genNodesWithBoundary` is **non-virtual**: `[0, genNodesWithoutBoundary(n−2), 1]` (n = 1 → 0.5, n = 2 → [0, 1]) ✓ — so every family's boundary set is "inner set + {0, 1}" by construction. File has no copyright banner (hygiene). |
| `NodeFamily::genDeltaNodes*(lvl, lvl2GPCntFunc, …)` (virtual `…WithoutBoundary`) | same; implementations in `node_families/{equidistant,second_type_chebyshev}_nodes.cpp` | the nodes of level `lvl` that are not in level `lvl − 1` (doubling only; others throw) | only `nNodesOnLvl = lvl2GPCntFunc(lvl)` is used inside ✓; bitwise equal to the regular inner nodes at the even 0-based positions, level 0 delta == regular ✓ (`proto/node_layout_check.txt`, 12.6 M nodes, 3 families, levels 0–20, 0 mismatches). cheb1: throws (not nested). |
| Singletons `getEquidistantNodes()`, `getClenshawCurtisNodes()` = `getSecondTypeChebyshevNodes()`, `getFirstTypeChebyshevNodes()` | `node_families/getter/*` | function-local statics (Meyers) | identity = pointer (WP-88). |
| `tools::node_table_generation::genUnitNodeTable` | `tools/sparse_grid_generation/node_table_generation.cpp` | per (dim, level 0…maxLvl(dim)) one row; dims with equal family + count function share rows (`findDimsWithSameNodes(…, false)`); rows generated in parallel (`schedule(dynamic)`, gated by `MIN_NODES_FOR_CONCURRENCY`), each allocated by its thread | SG: regular nodes with boundary iff `lvl ≥ offset`; DSG: delta nodes with boundary iff `lvl == offset`. |
| `tools::node_table_generation::mapOntoDomain` | same | domain table: `tools::mapToDomain` copy of every unit row; rows shared only with equal domain interval too | on [0,1] the copy is bitwise the unit row (`fma(x, 1, 0) == x` for x ≠ −0; ✓ 0 mismatches) → WP-58. |
| `tools::node_table_generation::compNodeCnt`, `tools::getDeltaNodeCnt` | same / `tools/sparse_grid_generation/deltas_sparse_grid_generation.cpp` | counts | `getDeltaNodeCnt` is also used by the DSG index builders. |
| `DSGGlobalInterpIndex::addRowsOfDim` | `miscellaneous/data_contexts/deltas_sparse_grid_global_interpolation_index.cpp:89` | **regenerates** the regular unit nodes of every (dim, level) with `genNodes` (no sharing between dims or with any `SparseGrid`) | hygiene backlog D5. Kept in the grid's cross-call cache. |
| Benchmarks: `perf_micro.cpp:832, 935`, `perf_interp_explore.cpp:272` | `combigrid/benchmarks/perf/` | `genNodes` for micro set-ups | unprotected; unaffected by the design. |

## 2. Node storages

| Storage | Where | Layout | Lifetime / sharing |
|---|---|---|---|
| `NodeTable` (public) | `grids/node_table.{hpp,cpp}` | `firstRowOfDim_[dim] + lvl` → `rows_` (`std::vector<base::DataVector>`); `maxLvlOfDim_`; `nStoredNodes`, `sharesRowsWith`, `rowNodes` (setter), bitwise `operator==` | owned by the grid; `friend TensorGridView` (reads `rows_` raw). |
| `SparseGridBase::unitNodeTable_`, `domainNodeTable_` | `grids/sparse_grid_base.{hpp,cpp}` | two tables, both built eagerly at construction (WP-18) | getters `getUnitNodeTable()`, `getDomainNodeTable()`; `setStorage(levels, coeffs, domainTable, unitTable)`; `computeMetaValues` reads counts from the domain table. |
| `TensorGrid::nodesPerDim` | `grids/tensor_grid.{hpp,cpp}` | one concatenated `DataVector` (dim after dim) + `GPMI nGPPerDim` | stand-alone owner; constructors from `(GPMI)`, `(GPMI, const DataVector&)`, `(GPMI&&, DataVector&&)`; library builds it only in `TensorGridView::toTensorGrid()`; one test builds it from raw nodes (`tests/operators/quadrature/delta_quadrature_test.cpp:280`); Python binds the constructors. |
| `DSGLinInterpIndex::nodes` / `nodeOffset` | `miscellaneous/data_contexts/deltas_sparse_grid_linear_interpolation_index.cpp:107` (`collectDeltaNodes`) | flat sorted copy of the DSG unit rows, dimension after dimension | copy (no sharing between dims); kernels read the copy, not the table. |
| `DSGGlobalInterpIndex::rowNodes` | see §1 | `std::vector<std::vector<double>>` per (dim, level) | regenerated (D5). |
| `DeltaWeightedSumScratch::rowNodes` | `tools/operators/weighted_sum/deltas_sparse_grid_weighted_sum_tools.cpp:108` | per-thread copy of the row dimension's nodes of the current delta TG | deliberate (WP-18: reading the table directly was slower, `row_loop` b0 d7 0.75); unaffected. |
| `GlobalInterpScratch::nodes1D` | `tools/operators/global_interpolation/global_interpolation_tools.cpp:159` | per TG and dim a `std::vector` copy, because `InterpolationMethod::basisValues` takes `const std::vector<double>&` | follow-up: a span signature would remove the copy (public interface). |
| `misc::QuadWeightTable` | `miscellaneous/data_contexts/quadrature_weight_table.{hpp,cpp}` | weights per **unit-table row** (lazy, `call_once` + atomic publish) | needs row identity (`row(dim, lvl)`, `nRows`, `maxLvl`, `nNodes`); weights depend only on (rule, n, includeBoundary), not on node values. |
| `misc::DSGQuadIndex` / `comp1DWeights` | `tools/operators/quadrature/deltas_sparse_grid_quadrature_tools.cpp:95` | weights per (dim, level) in delta order | reads only `maxLvl(dim)` from the domain table. |

## 3. Node consumers (read paths)

| Consumer | Where | Reads | Hot? |
|---|---|---|---|
| `TensorGridView` | `grids/tensor_grid_view.{hpp,cpp}` | `lvls_`, `firstRowOfDim_`, `rows_` raw pointers (2 dependent loads to a row, WP-18); `nGPInDim`, `nodesInDim`, `nodeSpanInDim`, `nodeVectorInDim` (→ `const DataVector&`), `getNodesPerDim()` (copy), `getGPCntPerDim()`, `getGridPoint`, `toTensorGrid()`, `operator==` (nearlyEqual) | yes (all kernels) |
| `misc::TensorGridCTDataIterator` | `miscellaneous/iterators/tensor_grid_ct_data_iterator.hpp:55,137` | holds `const NodeTable*` | construction of views |
| `TensorGridCTDataView` / `TensorGridCTData` | `miscellaneous/tensor_grid/*` | view → `toTensorGridCTData()` copies via `toTensorGrid()` | no |
| `misc::TensorGrid{Const,Mutable}Iterator` + ranges | `miscellaneous/iterators/tensor_grid_iterator.hpp` | one base pointer into `TensorGrid::nodesPerDim`, stepping `nodes += nGPPerDim[dim]` | no (users, tests) |
| SG quadrature | `tools/operators/quadrature/quadrature_tools.cpp:51,76` + `weighted_sum/weighted_sum_tools.cpp:39` | domain view `nodesInDim` | yes |
| SG global interpolation | `tools/operators/global_interpolation/global_interpolation_tools.cpp:73–87,155` | domain + unit views | yes |
| SG linear interpolation | `tools/operators/linear_interpolation/linear_interpolation_tools.cpp:107,123,164` | unit view `nodeSpanInDim`; corners mapped with `mapToDomain` | yes |
| DSG quadrature / global interp weighted sum | `tools/operators/weighted_sum/deltas_sparse_grid_weighted_sum_tools.cpp:98` | domain delta view | yes |
| DSG global interpolation | `tools/operators/global_interpolation/deltas_sparse_grid_global_interpolation_tools.cpp:111` | `index.nodes(row)` (regenerated regular nodes) | per call |
| DSG linear interpolation | `tools/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation_tools.cpp:92` | index copy; `mapToDomain` per corner | yes |
| Textbook operators | `operators/textbook/textbook_{quadrature,global_interpolation,linear_interpolation}.cpp` | views; `nodeVectorInDim` | reference only |
| `SparseGridBase::operator==` | `grids/sparse_grid_base.cpp` | O(nTG²) over domain views | no |
| `SparseGridBase::computeMetaValues` | same | counts per (dim, level) from the domain table | construction |
| Source-function cache keys | `functions/source_functions/caching/*` | the evaluated domain points (= domain nodes bitwise) | keys must stay bitwise |
| SWIG | `combigrid/build/pysgpp/combigrid.i:177–260` | `%extend` forwarders `getDomainNodes(dim, lvl)` / `getUnitNodes` (copies), `nNodes`, `maxLvl`; `NodeTable` not wrapped; `TensorGrid` constructors bound, `getNodesPerDim` `%pythonappend` | – |
| Protected benchmarks | `benchmarks/perf/perf_e2e.cpp`, `perf_reference.cpp` | **only** `nTG()`, `domainTensorGrids()`, `unitTensorGrids()`, `.mi`, `.coefficient`, `.tensorGrid`, view `nGP()`, `getGPCntPerDim()`, `getNodesPerDim()` ✓ (grep) | must keep compiling unchanged |
| Unprotected benchmarks | `perf_micro.cpp:428–441, 488, 900, 970` (`toTensorGridCTData`, `TensorGrid::getNodesPerDim()[offset + i]`), `perf_interp_sol.hpp:63`, `perf_interp_explore.cpp:163` | owning copies | adapt with the TensorGrid change |
| Dead code | `grids/extensive_sparse_grid.*`, `tools/sparse_grid_generation/extensive_sparse_grid_generation.*`, `operators/quadrature/fast_quadrature.cpp` (all commented out) | – | delete in the implementation (they mention node tables). |

## 4. Tests touching node storage (to rewrite / extend)

`tests/grids/sparse_grid_storage_test.cpp` (40 hits: layout, sharing, bitwise unit/domain, views,
iterator, equality, DSG counts), `tests/grids/deltas_sparse_grid_test.cpp` (11),
`tests/grids/sparse_grid_construction_test.cpp` (9), `tests/node_families/delta_node_families_test.cpp`
(25: delta generation by level), `tests/node_families/node_families_test.cpp` (7),
`tests/grids/tensor_grid_iterator_test.cpp`, `tests/operators/quadrature/delta_quadrature_test.cpp`
(raw-node `TensorGrid`), `quadrature_test.cpp:950`, `vector_interpolation_test.cpp:155`,
`interpolation_kernel_pinning_test.cpp:181`, `linear_interpolation_tools_test.cpp:274`, the pinning
suites `grid_storage_pinning`, `sparse_grid_core_attributes_test`,
`grid_outlives_generation_instruction_test`, and the source-function / caching tests that compare
evaluated points.

## 5. Docs naming the node tables

`CLAUDE.md` §2 (`getUnitNodeTable()` / `getDomainNodeTable()`), `combigrid/claude/module-reference.md`,
`combigrid/claude/python-bindings.md`, Doxygen of every class above, `constants.hpp:134`
(`MIN_NODES_FOR_CONCURRENCY` doc).
