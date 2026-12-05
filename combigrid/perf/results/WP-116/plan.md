# WP-116 — Implementation plan (for the master)

Decisions: `decisions.md` (owner 2026-12-05). One new implementation WP (WP-117) before WP-105, plus changes to the
entries of WP-105, WP-109, WP-09, WP-111 and the documentation backlog.

## 1. Proposed new WP — WP-117: canonical largest-first storage order (+ cleanups)

- **Scope**:
  1. **Sort on every assignment**, in the common part `SparseGridBase::setTensorGrids` (applies to `SparseGrid`,
     `DeltasSparseGrid`, refine and future grid types). Order (`exfs`): the TGs with ≥ total/4096 grid points first,
     by decreasing grid-point count. All others follow in **sum-lex** order (|ℓ|₁ ascending, then lexicographic, dim 0
     most significant). Ties are in sum-lex order.
     - nGP and |ℓ|₁ per TG come from the existing parallel pass over the levels (node counts from the slots, as
       `computeMetaValues` does today).
     - Sortedness check: O(n·d), parallel; complete-grid inputs are already sum-lex.
     - Unsorted inputs: LSD radix sort (one counting pass per dimension, then by |ℓ|₁), parallel if needed.
     - Stable partition by the floor; exact stable sort of the ≤ 4096 head TGs.
     - Permutation of levels + coefficients in place (cycle walk), so there is no second copy of the levels.
     - The node handler does not depend on the order.
  2. **Drop the index machinery**: `getTGProcessingOrder`, `tgProcessingOrder_`, `tools::sparse_grid::sizeClassOf`
     / `orderBySizeClassDescending` / `largestFirstOrder`, their header / source / test
     (`tools/sparse_grid/tensor_grid_processing_order.*`, `tensor_grid_processing_order_test.cpp`).
     `constants::sparse_grid_storage::SMALL_TG_POINT_SHARE_DIVISOR` stays; its doc changes from "keep index order" to
     "sum-lex tail".
  3. **Operator loops in storage order**: SG quadrature (scalar + vector), DSG quadrature, SG interpolate:
     `schedule(dynamic)` over `0 … nTG−1` (no `order[]`). SG interplin is unchanged (already index order).
     DSG interpolate: drop `DSGGlobalInterpIndex::tgsBySize_` (−8 B/TG in the cross-call cache) and loop in storage
     order. Its `rowsBySize_` stays (rows, not TGs).
  4. **Drop `partitionForExtensiveSG` / `areTGsCorrectlyPartitionedForExtensiveSG`** and the dead
     `populateExtensiveSG` comment (`tools/sparse_grid_generation/extensive_sparse_grid_generation.*`). The output
     of `MIVecSGGenInstr::genFull/ReducedMIVecWithCoeffs` becomes the colex closure (c = 0 no longer first: visible
     in the generation-instruction API, owner-agreed cleanup). `SparseGrid` generation saves a full copy of the MIs.
  5. **Docs**: the order contract (below) in the `SparseGridBase` class docs (accessors "in their order" → the
     contract), `combigrid/claude/module-reference.md` (storage, schedules, WP-77 paragraph), CLAUDE.md §2 if it
     mentions an order, `combigrid.i` comment (getTGProcessingOrder), Python docstrings if any.
  6. Optional (cheap with a canonical order; owner may drop): `operator==` as a sequence comparison
     (O(nTG·d) instead of O(nTG²); equal sets with equal core attributes now give equal sequences). This also
     resolves the TODO there.
- **Order contract** (text for the docs): "The tensor grids are stored and processed largest first: first those
  with at least 1/4096 of all grid points, by decreasing number of grid points. Then the others in increasing
  order of |ℓ|₁ and, within a sum, lexicographically (dimension 0 most significant). Ties are in the same order. The
  order depends only on the multi-indices and the node counts, not on how the grid was built (complete, MIVec,
  refined) or on the order the multi-indices were passed in. Indices are not stable across assignments
  (refinement). Operator results do not depend on the order (compensated combinations; DSG `interpolate` from
  WP-09 on)."
- **Tests** (pin first on the unchanged code where the behavior stays):
  - New `tests/grids/sparse_grid_tensor_grid_order_test.cpp`: the contract on SG + DSG (complete, MIVec, assigned
    in shuffled / reversed order → same sequence; head sorted exactly, tail sum-lex; d = 1; all TGs equal size;
    one TG; b0 / b1 / b2; equi / cc / cheb1; non-unit domain). Assigned in any permutation == fresh grid (levels,
    coefficients, operators bitwise, DSG interpolate included).
  - Re-pinned (order no longer = generator output): `sparse_grid_storage_test` `Struct_Of_Arrays_And_Views`
    (set equality + contract), `complete_sparse_grid_generation_team_size_test` (grid vs. generator: same set),
    `multiindex_vector_sparse_grid_generation_instruction_test` (no partition), `complete_multiindex_vector_generation_test`
    (partition helper tests removed), `sparse_grid_assign_tensor_grids_test` (processing-order checks → storage
    order).
  - Unchanged and must pass: `thread_count_independent_*`, `grid_storage_pinning`, `repeated_operator_calls`,
    `textbook_operators`.
- **Benchmarks**:
  - L1: `micro/gen/dsg/equi/b1/d20/L6`, `micro/gen/sg/equi/b1/d10/L7`, `micro/mivec/...`; new micro cases for the
    sort on an unsorted input (MIVec DSG d10 S12, a shuffled assignment of DSG d15 L7).
  - L2/L3: full e2e suite incl. `expensive/` (every pipeline's generation changes; the operator loops change).
  - Reference: `perf.py refcheck` is expected to WARN on `interp/dsg/equi/b0/d1/L6` (×1.41) and
    `interp/dsg/equi/b0/d2/L5` (×1.27), which are round-off-dominated (WP-116 `refcheck-dsg-interp.txt`). The
    reference bits of every other case are expected unchanged (`bits.txt`), so diff `perf_reference` before / after.
  - Memory: MEM− expected on large DSGs (−8 B/TG, −1.8 MB at d20 L6, plus the cache index of DSG interpolate). No
    MEM+ from the permutation (in place).
- **Acceptance points for the owner**: generation cost at DSG b1 d20 L6 / d15 L7 / MIVec vs. today's index
  (≈ 2 ms at 1 t; owner: "go", judged in the WP); operators neutral (WP-116: `exfs` 0.993–1.003 on 22 cases).
- **Python**: `getTGProcessingOrder` is not bound, only a comment refers to it. `getLevels()` order changes.
  Rebuild with `SG_PYTHON=1` and run the examples.
- **Dependencies**: WP-104 (accepted). Before WP-105. **Risk**: low–medium (judged generation path, visible order).
  **Effort**: ≈ 1 session.
- **Prototype**: `results/WP-116/proto/order_proto.cpp` (`fastCanonicalOrder`: serial reference implementation of
  the order, validated against the comparator sort on 9 grids, `sort-cost.txt`).

## 2. Changes to existing PLAN.md entries

- **WP-105**: replace "new TG order: old grid's in order, then MIs turned c ≠ 0, then new MIs in insertion order"
  with "the engine passes (MIs, coefficients) in any order; `assignTensorGrids` sorts them (WP-117)". Drop
  processing-order maintenance. Tests: "TG order of the refined grid" → "refined grid == fresh grid of the same set
  (sequence and results bitwise)". Dependency: **WP-117**. The batch order inside the engine (largest first for the
  indicator's `computeBatch`) is the engine's own, unaffected.
- **WP-109**: same for `DeltasSparseGrid::refine` (the DSG sorts in `setTensorGrids` too; the whole closure is still
  required, unchanged).
- **WP-09** (multi-point interpolation API): add DSG `interpolate` with compensated combination of the per-TG sums
  (scalar + vector; `compensatedSum(s)`, ≈ 2 ns/TG). This makes every operator's result storage-order independent
  in practice. Its result bits change once. Expect refcheck WARN on the round-off-dominated `interp/dsg/equi/b0` d1 / d2
  cases (owner-accepted kind, like `interp/sg/equi/b0/d2/L5`).
- **WP-111** (tuning, chunking of large TGs): the storage order is the processing order since WP-117. A
  per-call cost model (e.g. expensive f, chunks of TGs) needs an operator-local work list and must not reorder the
  grid. Note it there.
- **WP-77** (accepted): its index and size classes are replaced by WP-117; the floor (total/4096) and
  `schedule(dynamic)` stay. History note only.
- **WP-87**, **WP-115**: unaffected (WP-87: processing sequence unchanged; WP-115: `DSGQuadIndex` is
  order-independent).
- **Documentation backlog**: the order contract (users: indices are positions in a canonical largest-first order,
  not the generator's order; not stable across refinement; results order-independent).

## 3. Proposed PLAN.md entry (WP-117)

| – | WP-117 | Canonical largest-first TG storage order: grids sort their TGs on every assignment (≥ total/4096 points first by count, the rest sum-lex); drop the processing index + size classes + DSG interp `tgsBySize_`; drop `partitionForExtensiveSG`; document the order contract (from WP-116) | planned · **owner-placed** (before WP-105) | operators neutral (WP-116 prototype: 0.993–1.003 on 22 cases); −8 B/TG; generation: check / radix O(n·d) vs. today's index (≈ 2 ms at DSG d20 L6) — judged in the WP |
