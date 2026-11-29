# WP-99 — plan per point (proposal, awaiting the owner's decisions)

Facts the opinions rest on (code as of 45640c71f):
- `misc::SGNodes` (= the owner's `GridNodes`) owns the grid's `NodeLine` handles, `maxLvlOfDim_`,
  `firstSlotOfDim_` and two slot arrays (`unitSlots_`, `domainSlots_`, `NodeSlot {nodes, nNodes
  (uint32), line (uint32)}` = 16 B). None of it is wrapped in Python (`SparseGridBase`,
  `TensorGridView`, `TensorGridCTDataIterator`, `SGNodes` are not wrapped; `combigrid.i` only names
  `getSGNodes` in a comment).
- Users of the raw-pointer accessors: `SparseGridBase::tensorGrids` (iterator construction),
  `SparseGridBase::computeMetaValues`, `QuadWeightTable` (stores `firstSlotOfDim_`). Users of
  `NodeSlot::line`: `QuadWeightTable::addRows` (row key = (line, nNodes)) and one test helper.
- `TensorGridView` = {lvls_, nDim_, firstSlotOfDim_, slots_} = 32 B, built per TG by
  `TensorGridCTDataIterator::operator[]` and passed by value / const& into the kernels.
  `nodesInDim` (pointer) is used by the hot kernels (SG weighted sum, DSG weighted sum, SG global
  interp `fillBasisValues`) and `tensor_grid_view.cpp`; `nodeSpanInDim` by SG interplin
  `prepareCorners`, both textbook operators, tests.
- No code copy-assigns a `TensorGridView` / `TensorGridCTDataView` (perf_micro builds
  `std::vector<TensorGridCTDataView>` from a range: copy construction only).
- `DSGLinInterpIndex::collectDeltaNodes` copies the DSG's unit nodes (= its delta nodes) per
  (dim, level) into one vector and sorts them if unsorted; its rows `rowOffset_[dim] + lvl` have
  exactly the layout of the handler's slots (`firstSlotOfDim[dim] + lvl`). `NodeFamily` documents
  ascending output, `NodeLine::nodes` promises ascending order, and SG interplin already relies on it.

## 1. Rename `SGNodes` → `SGNodesHandler`, member `nodes_` → `nodeHandler_` — agree
`SGNodes` reads like an array of nodes; the object owns lines plus slot tables. Plan: class
`misc::SGNodesHandler`, files `sparse_grid_nodes_handler.{hpp,cpp}` (directory unchanged), member
`nodeHandler_`, getter `getSGNodes()` → `getSGNodesHandler()`, generator `genSGNodes` →
`genSGNodesHandler`. (Alternative name if "handler" sounds like a callback: `SGNodeSlots`.)
No Python impact (comment in `combigrid.i` only). Docs: CLAUDE.md §2, module-reference.md.

## 2. + 6. Accessors return raw pointers — agree: return `std::span`
No deeper reason: WP-92 fed the view's / iterator's raw-pointer members directly. Plan:
`firstSlotOfDim()` → `std::span<const size_t>`, `unitSlots()` / `domainSlots()` →
`std::span<const std::span<const double>>` (after point 4). Callers take `.data()` once outside
their loops (zero cost; `computeMetaValues` hoists it already). `QuadWeightTable::firstSlotOfDim_`
becomes a `std::span<const size_t>` (not on a per-point path).

## 3. `TensorGridView::firstSlotOfDim_` / `slots_` as references — disagree; alternative
- A reference to the array's first element (`const size_t&`) is the same pointer with worse
  semantics; a reference to the `std::vector` / handler adds one dependent load per dimension on
  the kernels' paths (vector → data → element), which WP-92 avoided by design.
- Reference members delete copy assignment of the view and of `TensorGridCTDataView`; views are
  "cheap value types" like `std::span` / `string_view`, which stay assignable.
- `std::span` members make the view 48 B (WP-18: larger by-value lin-interp views +15 % at d2).
Alternative: the view and the iterator **take spans in their constructors** (debug asserts:
`firstSlotOfDim.size() == nDim`, every `firstSlotOfDim[dim] + lvls[dim] < slots.size()`) and keep
the two raw pointers as private members (32 B unchanged), with the member comment explaining why.
The iterator holds spans (48 → 64 B; not a hot object: inlined into the TG loops).

## 4. `misc::NodeSlot` → `std::span<const double>` — agree, with a parallel line-index array
`std::span<const double>` is also 16 B ({pointer, size_t}); `nGPInDim` returns
`static_cast<GPCntType>(slot.size())` (no extra instruction). `NodeSlot::line` moves to
`SGNodesHandler`: `std::vector<uint32_t> unitLineOfSlot_, domainLineOfSlot_` (indexed like the
slots, 4 B per slot) + `unitLine(dim, lvl)` / `domainLine(dim, lvl)` returning `const NodeLine&`.
`node_slot.hpp` is deleted. `QuadWeightTable` keys its rows by (line index, nNodes) via
`unitLineOfSlot` (same rows as today, so the same row order and bitwise results).
**WP-93 path**: the view gets one cold `const misc::SGNodesHandler*` instead of WP-93's planned
`const NodeLine*` (32 → 40 B either way). `toTensorGrid()` takes per dimension the handler's line
of slot `firstSlotOfDim[dim] + lvls[dim]` (unit or domain array: `slots_ == unit slots`) and the
boundary choice from the span (`size == line.nStoredNodes()`). The WP-93 fallback (view stays 32 B,
`toTensorGrid` through the grid / `TensorGridCTDataView`) works the same way.

## 5. One `nodesInDim` returning `std::span<const double>` — agree
Remove the pointer variant, rename `nodeSpanInDim` → `nodesInDim`. Hot kernels write
`tg.nodesInDim(dim).data()` (the size load is dead code when unused; codegen expected identical,
checked by micro). Consumers: 3 hot kernels, SG interplin, 2 textbook operators,
`tensor_grid_view.cpp`, 3 tests. Python: `TensorGridView` is not wrapped → no SWIG change; the
WP-93 PLAN entry (`nodesInDim`, `nodeSpanInDim` as `TensorGrid`'s node API) must say "one
`nodesInDim` (span)" (master's file; noted in the summary).

## 7. Simplify `DSGLinInterpIndex::collectDeltaNodes` — agree: drop it (no copy)
The index stores the grid's `firstSlotOfDim` / unit slots (spans; the grid outlives the index, as
already for `levels_` / `coeffs_`): `row(dim, lvl)` = handler slot index, `deltaNodes(row)` = the
unit slot, `maxLvl` / `nRows` from the handler. Removed: `collectDeltaNodes`, `appendSorted`,
`rowOffset_`, `nodeOffset`, `nodes` (≈ 70 lines incl. docs). Sortedness: rely on the documented
ascending contract (as SG interplin does) + a debug assert in `genSGNodesHandler` that every line
is sorted. Effect: `memoryBytes()` / `getCrossCallOperatorDataCacheBytes()` of a DSG after
interplin drop by the copied nodes (8 B per delta node; no test pins the value); corner search
reads the nodes from the lines instead of one contiguous copy (same load count; measured by the
e2e `interplin/dsg` cases + a new micro of the whole DSG interplin call).

## Further simplifications noticed (optional, owner decides)
- A. `DSGGlobalInterpIndex::rowOffset_` / `setRowOffsets` duplicate the handler's slot layout →
  use the handler's slot index (≈ 15 lines; its node copies stay: WP-94).
- B. Stale comment: `TensorGridCTDataView::tensorGrid` says "nodes in domain coordinates" (unit or
  domain since WP-88) → fix.
- C. `SGNodesHandler::nNodes(dim, lvl)` stays (reads the unit slot's size).

## Tests and measurements
Pin first (unchanged code): `grid_nodes_pinning`, `sparse_grid_storage_test`,
`grid_storage_pinning`, `interpolation_pinning`, `linear_interpolation_tools_test`,
`quadrature_weights_test`, `deltas_sparse_grid_test`, DSG linear interpolation tests,
`cross_call_operator_data_test`. New: view constructor asserts (debug), handler line accessors
(`unitLine` / `domainLine` hold the slot's nodes), DSG interplin index rows = grid slots.
Micro: `micro/interplin/sg/equi/b1/d2/*`, `micro/interp/global_tg/*`, `micro/dsg/row_loop/*`,
`micro/gen/*`, new `micro/dsg/interplin_operator/...`. E2E: the prompt's filter; refcheck +
`perf_reference` diff bitwise. Debug / normal `--repeat 3`, ASan (capped), `SG_PYTHON=1` + examples.

## Owner's decisions (2026-11-29)
- Points 1, 2, 4, 5, 6, 7 and the further simplifications A, B: **implement** (name `SGNodesHandler`).
- Point 3 (incl. the alternative "constructors take spans"): **deferred**; the owner reviews the
  implemented changes first. The view and the iterator keep their pointer constructors; callers pass
  `firstSlotOfDim().data()` / `unitSlots().data()`.
- New tests: later (after the owner's review); a quick debug build now.

## As implemented (differences to the proposal)
- Line access: `unitLineIdx(dim, lvl)` / `domainLineIdx(dim, lvl)` (indices into `lines()`, as the
  former `NodeSlot::line`) instead of `unitLine` / `domainLine`.
- The handler builds its slots itself from (lines, per-slot line indices, per-slot boundary choice);
  `genSGNodesHandler` only collects keys and boundary choices. Debug assert: every slot ascending.
- Unit / domain node getters of the handler: `unitNodes(dim, lvl)` / `domainNodes(dim, lvl)` (spans).
- `DSGLinInterpIndex` / `DSGGlobalInterpIndex` hold `const SGNodesHandler&` (grids are immovable:
  the cross-call cache holds a mutex; the indices already required the grid to outlive them).

## Follow-up decisions (owner, 2026-11-29)
- Local variables in the kernels' setup functions: `std::span` locals, `.data()` only where a pointer is
  stored into a scratch array (implemented, approved).
- Scratch node arrays as `std::vector<std::span<const double>>` (variant, measured in
  `scratch-spans/`: e2e sum 0.997x, high-d b0 quadratures 0.987–0.993): **rejected, reverted**; a
  one-line note at the scratch members and at the `TensorGridView` members explains the pointers.
- Point 3: **option 1, leave as is** (owner 2026-11-29): view and iterator keep their raw-pointer
  members and constructors; the member comment explains why (32 B by value, assignable).
