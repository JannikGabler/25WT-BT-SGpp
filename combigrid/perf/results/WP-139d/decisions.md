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
- **Group 1**: implemented, waiting for the owner's review. Debug and normal suite 3x green (786 cases; 792 before: 12 out: 10 of removed functions, 2 replaced by the size-check case; 6 new), 195 reference records bitwise equal, Python check + 14 examples, micro neutral (`micro-group1-t1*.md`); ASan and the full e2e suite follow at the end of group 3. Protected patch for item 2: `power/README.md`.
- Group 2, 3: not started.

Details decided while implementing (for the review):
- F1: the check is in `tools::normalizeDataVector`, which every interpolation operator calls first; the own checks of the two `SparseGrid` operators went away (same exception, new message with both sizes).
- F2: the `…ForDim` setters check the dimension, too (`std::out_of_range`, as `setGrowthFunctionForDim` did before).
- 4d: `denormalizeDataVector` and `normalizeDataVector` exist in one (returning) version each.
- 4e: extents of the wrong size throw `std::logic_error`, as the comparisons of `MI` do.
- Micro cases `tg/iterate_mutable` → `tg/iterate` (const range) and `sourcefunc/eval_normalized_in_place` → `sourcefunc/evaluate`: new names, as they measure something else.
