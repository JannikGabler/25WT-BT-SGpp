# WP-139d — Owner decisions (2026-12-24)

Item numbers: [simplifications.md](simplifications.md).

| Question | Decision |
|---|---|
| Items 1–13 | all agreed; the owner reviews the changes after they are applied, by group of related items, not item by item |
| Item 4 (public functions without a library caller) | principle: keep what could help in the future or helps users, delete what is obsolete. Selection: 4a–4d deleted, 4e kept and fixed (agreed) |
| Item 7 (coefficient strategy as a value) | the small insertion cost is accepted if it cannot be removed completely |
| F1 (DSG interpolations: size of the point), F2 (lists of the wrong length in the setters) | both throw `std::invalid_argument` |
| Item 15 (`FlatNestedVec`) | not done: stays a general container |
| Items 14, 16 and how to split the work | one work package, one session, three groups with a review stop after each (agreed); 14 = own small work package later, 16 = WP-135 |

## Item 4 (agreed)
- Delete: 4a `resize`, `getUniqueNodeFamilies`; 4b `getNeighborsForLinInterpolation`; 4c mutable grid-point iterator and range; 4d `evaluateNormalized…`.
- Keep and **fix**: 4e `MI::toLinearIndex`. It is the inverse of `TensorGrid::getGridPoint(idx)`, useful for values stored per grid point, but wrong: it multiplies by the extent of the
  next dimension instead of its own. 3 x 3: correct, 3 x 5: 12 of 15 wrong, 2 x 3 x 4: 22 of 24 wrong (`proto/linear_index.cpp`). Its documentation says "last-dim-fastest", the formula below it is
  first-dimension-fastest (as the grids).
- Keep `tools::denormalizeDataVector` (allocating version; internal): counterpart of `normalizeDataVector`, used by tests.

## Groups (agreed)
1. Clean-up and fixes: 1, 2, 3, 4, F1, F2.
2. Grid definition and generation: 5, 7, 9, 10, 11 (all public API and Python changes except those of group 1).
3. Operators: 6, 8, 12, 13 (all changes near hot kernels), then the final measurements and the summary.

Follow-ups: 14 as an own small work package; 16 = WP-135 (exists).

## State
- **Group 1**: accepted as checkpoint 0dfaa77f3 (incl. the `power.hpp` patch, rehashed). Debug and normal suite 3x green (786 cases), 195 reference records bitwise equal, Python check
  + 14 examples, micro neutral (`micro-group1-t1*.md`).
- **Group 2** (items 5, 7, 9, 10, 11): accepted as checkpoint e21a9896e. Normal suite 3x 155/155, debug suite 154/155, 155/155, 155/155 (the failure: a test that is too strict, see the notes on
  group 2), 195 reference records bitwise equal at 1 and 16 threads, refcheck OK, Python check + 14 examples, `micro-group2-*.md` (vs. `WP-139d-before`): generation 1.10-1.17x per grid (d = 100, 16 t),
  2.1x for concurrent d = 100 grids, `complete_closure` 0.96-1.40x, refinement 0.99-1.01x (`refine_steps10` d = 50: 1.15x / 0.985x depending on the allocator setting; instructions + 0.7 %).
- **Group 3** (6, 8, 12, 13 + the two decisions below): implemented, awaiting the owner's review; checks and measurements in the summary `summaries/WP-139d-simplification-review.md`.

All final checks are done (ASan, e2e A/B, operator pin, refcheck, `perf.py verify`): see the summary.
The owner wants slow commands kept short (parallel test processes: `JOBS=12 results/WP-139c/ptest.sh 3`; short micro filters), without skipping any check.

### Notes on group 1
Details decided while implementing (for the review):
- F1: the check is in `tools::normalizeDataVector`, which every interpolation operator calls first; the own checks of the two `SparseGrid` operators went away (same exception, new message with both sizes).
- F2: the `…ForDim` setters check the dimension, too (`std::out_of_range`, as `setGrowthFunctionForDim` did before).
- 4d: `denormalizeDataVector` and `normalizeDataVector` exist in one (returning) version each.
- 4e: extents of the wrong size throw `std::logic_error`, as the comparisons of `MI` do.
- Micro cases `tg/iterate_mutable` → `tg/iterate` (const range) and `sourcefunc/eval_normalized_in_place` → `sourcefunc/evaluate`: new names, as they measure something else.

### Notes on group 2
Details decided while implementing (for the review):
- 5: consequence of the one object per class: two objects of a custom class **without data members** are now always equal, also if its `operator==` compares addresses (`return this == &other`) or if the
  base class has no comparison (rules, methods). Before: unequal. Two tests pinned the old behavior (`a_family_has_to_define_its_comparison`, `A_Growth_Has_To_Define_Its_Comparison`) and were adapted; classes
  with data members behave as before. Safe: such objects cannot differ.
- 7: strategies need an `operator==` (before: compared by `typeid`); a null strategy is no longer possible (no `invalid_argument`, does not compile; Python: `TypeError`).
  Python: `getCTCoeffStrategy()` returns a `CTCoeffStrategy`, no longer a `RegularCTCoeffStrategy` proxy (`isinstance` → `==`).
- 9: the tests of the deleted internal functions (`getBarPosOfMIIdx` etc.) are replaced by handwritten orders, and 1 thread vs. 2 / 3 / 8 / 16 threads.
- 10: the test of the 62-component limit exists only with `NDEBUG` (the debug build asserts that the set is downwards closed, which such a set cannot be).
- 11: the tests of the removed `...WithBoundary` functions and boundary flags of `genDeltaNodes` went away; the framing is pinned through the node cache and the nodes of the grids (built by the tests themselves).
- New tests: `tests/miscellaneous/shared_object_test.cpp`, `tests/tools/multiindex/backward_box_test.cpp`.
- 7, insertion cost: removed completely. It came from one scratch allocation per insertion (+ 5-7 % cycles in `closure_insert`, + 3-4 % in the engine); `RegularCTCoeffStrategy::inserted` now reuses a
  `thread_local` vector (one entry per dimension per thread).
- Not caused by this package: `barycentric_formula/trivial_cases` fails for about 3 % of the clock seeds (relative tolerance 1e-14 on a random value that may be close to 0; absolute error 1e-16).
  Replayed with the time shim of WP-35: the same 44 of 1501 seeds fail with the committed state (group 1) and with group 2. Fix: compare relative to the size of the values. Owner decision: in group 3 or later.
- Owner after the review of group 2: `CTCoeffStrategy` moves into its own directory `ct_coeff_strategies/` (next to `node_families/`) with an own block in `sgpp_combigrid.hpp`; the too strict tolerance of
  `barycentric_formula/trivial_cases` is fixed. Both done at the start of group 3.

### Notes on group 3
Details decided while implementing (for the review):
- 8: `tools::parallel::forEachWithScratch(n, makeScratch, body[, beforeLoop])` replaces `forEachInBatch` (deleted; custom indicators in C++ call the new function) and the loops of the SG / DSG quadrature
  and both SG interpolations. Also the DSG global interpolation (not on the list): its fill of the basis values is the `beforeLoop`. Only the DSG linear interpolation keeps its own region (it has a serial path).
- 6: `processTensorGrid(f, tg, weightTable, scratch[, out])` for the operator and the gain indicator. Two of the owner's TODOs in the indicator ("simplify call code") and one in `quad_gain_tools.hpp` are resolved with it.
- 12: `GlobalInterpContext` = methods + weight table of a grid of either type (no grid reference); member of `DSGGlobalInterpIndex`.
- 13: `TensorGrid` stores one `std::vector<std::span<const double>>` (owner's TODO). `getGPCntPerDim` returns by value. Comparing tensor grids of different dimensionality gives `false`, as for the views
  (before: `std::logic_error` of the `MI` comparison).
- 13: the weights of arbitrary nodes are `BarycentricFormula::genWeights(nodes, out)` (static, public); its test moved next to the other test of the formula and is called `barycentric_weights_test.cpp`.
- 13: commented-out code in `source_function.cpp` (an earlier version of the end-of-operator hook) removed together with the second constructor.
