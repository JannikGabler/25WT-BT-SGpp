# WP-89 — Sparse grids store only the grid-defining attributes (`SGCoreAttributes`), not the generation instruction

Status: PROPOSED · Date: 2026-11-28 · Base commit: 4e1aecfcd
Recommendation: accept — agreed refactoring; results bitwise unchanged, runtime / memory neutral, grids no longer depend on the instruction or its `LvlMIVec`.
Machine: `perf.py calibrate` ratios e2e 1.008 (burst) / 1.001 (sustained), micro 1.000 / 0.999

## Change
- Owner decisions (in-session): class **`SGCoreAttributes`** (owner wanted "SGBaseAttributes" without the
  clash with `SparseGridBase`), file `grids/sparse_grid_core_attributes.{hpp,cpp}`, grid getter
  **`getCoreAttributes()`**; Python `getCoreAttributes()` returns an **owned copy**; the `SGGenInstr`
  hierarchy becomes **plain SWIG proxies** (its `%shared_ptr` existed only for `clone`).
- Inventory moved into `SGCoreAttributes` (all of `SGGenInstr` except the MI recipe): domain, node
  families, `Lvl2GPCntFunc`s, boundary level offset, all getters / setters, `resize`, `getVolumeOfDomain`,
  `getUniqueNodeFamilies`, `areNodesOfAllDimsNested`. Copyable, virtual destructor, `explicit` ctor.
  `SGGenInstr : public SGCoreAttributes` keeps only the four `gen*` virtuals. **`clone()` removed**
  (declaration, 2 overrides, SWIG `cloneShared` / `%rename`, docs, CLAUDE.md §6).
- Equality (owner's follow-up request in-session): `SGCoreAttributes::operator==` (offset, domain with `==`,
  node families by singleton identity, count functions by address). `SGGenInstr::operator==(const SGGenInstr&)`
  is **pure virtual** (owner chose this over a throwing default and over a protected `isRecipeEqual` hook,
  which was implemented first and replaced): an instruction class without it stays abstract. Overrides check
  `typeid` equality (symmetric also for further subclasses), call `SGCoreAttributes::operator==` and compare
  `maxLvl` (`CompleteSGGenInstr`) or the **downwards closure** of the referenced `LvlMIVec` (owner's
  choice over sequence or set equality: the generated MIs depend only on the closure, enumerated in canonical
  colex order, so equal ⇔ same grid; fast path O(n·d) for same object / same sequence, else both closures
  are generated, ≈ the MI part of building the grid; both comparisons use the new public
  `MIVec::operator==`, owner's request: sequence equality like `std::vector`, caches ignored, different `nDim` →
  unequal, Python `__eq__` / `__ne__`). Mixed `attributes == instr` compares the attributes.
- `SparseGridBase` stores `const SGCoreAttributes coreAttributes_` (ctor takes it; `nDim_` kept for the
  inline `nDim()`) and exposes `getCoreAttributes()`; `SparseGrid` / `DeltasSparseGrid` lose their
  `unique_ptr<SGGenInstr>` and `getGenInstr()`. Node-table generation, the global / linear interpolation
  kernels and all operator / data-context users take `const SGCoreAttributes&` (params renamed
  `genInstr` → `coreAttributes`); operator docs "with attached generation instruction" removed.
- Doc fixes on the way: `resize` was documented as "repeating the last entry" but value-initializes
  (now documented as it behaves); the old default-state doc ("no node families") was wrong.
- Settled: (1) `MIVecSGGenInstr`'s `LvlMIVec` is read only during the grid's construction → grids are
  independent of both (new test, ASan-clean; CLAUDE.md §6, module-reference, python-bindings, `combigrid.i`
  `_genInstr` keep-alive removed, `_miVec` on the instruction kept). (2) `operator==`, cross-call cache keys,
  `grid_storage_pinning`: none read the instruction → unchanged; grids stay non-copyable. (3) SWIG: new class
  wrapped (copy ctor; move ctor / `operator=` ignored), `getCoreAttributes` `%extend` forwarder in the
  grid macro. (4) Protected benchmarks use neither `clone()` nor `getGenInstr()` (`perf_problems.hpp`
  `configure(SGGenInstr&)` uses inherited setters) → **no `protected.patch` needed**.
- Files: new `grids/sparse_grid_core_attributes.{hpp,cpp}`; changed `sparse_grid_generation_instructions/*`
  (6), `grids/{sparse_grid,deltas_sparse_grid,sparse_grid_base}.{hpp,cpp}`,
  `tools/sparse_grid_generation/{node_table_generation.{hpp,cpp},deltas_sparse_grid_generation.{hpp,cpp}}`,
  `tools/operators/{global,linear}_interpolation/*_tools.{hpp,cpp}`, `deltas_sparse_grid_quadrature_tools.cpp`,
  operators (quadrature, interpolation, linear, textbook, DSG variants; `.cpp` + docs in `.hpp`),
  `miscellaneous/data_contexts/{quadrature_weight_table,deltas_sparse_grid_global_interpolation_index}.cpp`,
  `fast_quadrature.cpp` (commented-out code), `sgpp_combigrid.hpp`, `combigrid.i`, `perf_micro.cpp` (getter /
  type only, case names and meaning unchanged), 13 changed + 2 new tests, CLAUDE.md, module-reference.md, python-bindings.md.

## Gain vs. cost
- Gain: none expected, none measured (refactoring): reduced e2e sanity run all 24 metrics `~ (noise)`,
  suite sum 8.690 s → 8.669 s (1.002x, within noise).
- Memory: geomean B/A = 1.000, 0 `MEM+` / `MEM-` (largest 1.009x, inside the spread); per grid one heap
  allocation (the clone) less — not measurable.
- API / functionality (agreed): new public `SGCoreAttributes`; `getGenInstr()` → `getCoreAttributes()`
  (`const SGCoreAttributes&`; the concrete instruction type / `maxLvl` / MI recipe are no longer reachable
  from a grid); `clone()` gone; Python getter returns a copy (setters on it no longer mutate the grid — the
  old documented pitfall is gone), no `%shared_ptr` on instructions; new `==` / `!=` on `SGCoreAttributes`
  and (pure virtual) on every instruction, also in Python.
- Maintainability: `src/` + SWIG +257 / −542 lines in existing files plus 324 in the new class (net +39:
  code moved, not duplicated); one owner of the attributes; no dangling-reference rule for grids.

## Tests
- Pinning tests (passed on the unchanged code, debug `--repeat 3`): new `grid_outlives_generation_instruction_test`
  (written against `getGenInstr()`, then adapted), `Stores_Copy_Of_*` in `sparse_grid_construction_test` /
  `deltas_sparse_grid_test`, `grid_storage_pinning_test`, `sparse_grid_storage_test`, `cross_call_operator_data_test`,
  `repeated_operator_calls_test`, `sparse_grid_generation_instructions/*`.
- New / extended: `grids/sparse_grid_core_attributes_test.cpp` (defaults d=0/1/4, setters, partial vector
  setters, helpers incl. `resize`, instructions are core attributes + slicing copy / assignment, SG / DSG expose the
  instruction's attributes for d=1/3, offsets 0/1, non-unit domains); `grid_outlives_generation_instruction_test`
  (SG + DSG outlive a heap `MIVecSGGenInstr` and its `LvlMIVec`; attributes, grid equality, all 3 operators);
  `Stores_Copy_Of_*` → `Stores_Core_Attributes_Of_*` (dynamic_cast / rebuild-from-stored-instruction replaced by
  "stored attributes assigned to a new instruction reproduce the grid"); `SGCoreAttributes_tests/Equality`;
  new `sparse_grid_generation_instructions/sparse_grid_generation_instruction_equality_test.cpp` (instruction
  without `operator==` is abstract, Complete cases, MIVec same / other closure incl. order, duplicates, dominated
  MIs, empty, with grid equality, different classes, further-subclass symmetry); `MIVec_equality/sequence_equality`
  in `multiindex_vector_container_test.cpp`.
- Results (final state incl. `operator==`): debug `test --repeat 3` ✓ · normal `--repeat 3` ✓ · ASan ✓ (memory-capped;
  run before the `operator==` addition) · Python: `SG_PYTHON=1` build ✓ (no new SWIG warnings),
  `results/WP-89/python_checks.py` 36/36 ✓, all 12 `examples/python` ✓.
- Note: the before-snapshot was built from HEAD (`--commit HEAD`) since sources were already being edited; the
  normal-build tests of the unchanged code were therefore not re-run in-tree (debug ones were).

## Reference check
- `perf.py refcheck`: WARN (1 and 16 threads), **pre-existing and unchanged**: `interp/sg/equi/b0/d2/L5/cos-shifted`
  ×2.34 — identical in the WP-89-before snapshot (= HEAD) and in WP-88's refcheck; tracked in STATUS.md.
- `perf_reference` before / after: **bitwise identical** at 1 and 16 threads (146 cases; `results/WP-89/reference-diff.txt`).

## Benchmarks (A = WP-89-before, B = WP-89-after; speedup = A/B, > 1 is faster)
L1 micro: none (no hot path changed; kernels only take the base-class reference).

L2/L3 e2e sanity (16 threads, 5 rounds), filter
`'^(quad/sg/equi-exp/b1/d10/L7|quad/dsg/equi-exp/b0/d10/L7|interp/(sg|dsg)/cc/b0/d5/L6/p64|interplin/(sg|dsg)/equi/b1/d8/L5/p256|mivec/sg/cc-exp/b1/d10/S12/n1000|expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us)$'`
(one case per operator × SG / DSG; mivec/dsg exists only in `expensive/`):

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.392s | 5.375s | 1.003 | [0.999, 1.007] |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.198s | 1.193s | 0.998 | [0.975, 1.021] |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.124s | 1.124s | 1.002 | [0.996, 1.007] |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.08ms | 7.10ms | 0.999 | [0.987, 1.012] |
| expensive/mivec/dsg/…/d20/S10/n300/c1us | total | 314.90ms | 315.19ms | 0.999 | [0.995, 1.003] |

All 24 metrics `~ (noise)` (run before the `operator==` addition, which no pipeline calls; `WP-89-after` was re-snapshotted with the final state and the `perf_reference` diff re-run on it). Sum of medians: suite A = 8.690 s, B = 8.669 s (1.002x); expensive/ 0.999x · Reports: `combigrid/perf/results/WP-89/`

Peak memory: no flagged case; largest `quad/dsg/equi-exp/b0/d10/L7` 27.8 → 28.1 MiB (1.009, spread 3.6 / 3.7 %).
Geomean B/A = 1.000 · process floor A = 10.5 MiB, B = 10.6 MiB

## Attempts not kept
- none

## Profile shift / follow-ups
- Refinement (helpful, nothing blocking): a driver may grow / mutate its `LvlMIVec` between steps without
  invalidating earlier grids; it can rebuild an instruction from a grid via
  `static_cast<SGCoreAttributes&>(instr) = grid.getCoreAttributes()` (tested). `MIVecSGGenInstr` itself still
  references the vector (the driver owns it). Grids still regenerate everything per step (WP-63 … 72 scope).
- Equality caveats: a further subclass of a concrete instruction inherits its parent's `operator==` (not
  forced to compare its own members); `MIVecSGGenInstr::operator==` may generate two closures (not O(1)).
  Python: defining `__eq__` makes the proxies unhashable (as for other `==` classes), now also `LvlMIVec`.
- `resize()` is unused, leaves null node families / functions and can desynchronize `MIVecSGGenInstr::nDim()`
  from its `LvlMIVec` → candidate for removal (hygiene). `setLvl2GPCntFuncForDim` uses `.at`, the other per-dim
  setters don't (pre-existing inconsistency).
- `SparseGridBase::nDim_` now duplicates `coreAttributes_.nDim()`; kept for the inline `noexcept` getter.
- Hygiene backlog: the three instruction headers still lack the banner / use `#ifndef` guards, `TODO: Document`
  on the `gen*` methods; `fast_quadrature.cpp` (all commented out) has no trailing newline.
- Process: stale snapshots `WP-89-before/after` from 2026-11-26 (rev 765738082) existed and were replaced with
  `--force`; the owner staged a CLAUDE.md "Reproducibility" guideline during the session (my CLAUDE.md edits
  are unstaged on top).

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
