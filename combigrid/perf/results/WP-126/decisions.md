# WP-126 — owner points and decisions (2026-12-12, in-session)

## Owner's points (quoted)
- "The goal of this cleanup should be the smoothen then landscape around the storage of multi-index lists (in
  particular regarding MIVec and MIDownwardsClosure)."
- "Move external tools (e.g. pareto maxima, downwardsclosure) into member functions of the data structure itself
  (smaller internal functionality can be placed into anonymous namespaces in the .cpp files) or, for more extensive /
  templated code, keep internal code in separate tool files and call it through member functions."
- "Remove obselete or unused functionality."
- "Consider adapting older code that relies on concepts surrounding MIVec to the new concepts surrounding
  MIDownwardsClosure."
- Inheritance thought: "having MIDownwardsClosure as a subclass of MIVec [...] regarding the rest, it is probably better
  to use composition (current state) than inheritance." → session opinion: composition (MIVec's write interface would
  break the closure's invariants; template vs. LvlType; virtual insert / permute). Owner agreed ("sounds good").
- "Rename CTCoeffMIClosure::sortTensorGrids() to sortLargestFirst()"
- "Move the meta value lvlSum from SparseGridBase into MIDownwardsClosure (-> CTCoeffMIClosure::sortTensorGrids() could
  directly use it)"
- Owner: "I can also change protected files for you if necessary."

## Agreed scope (session proposal A–D; owner: "Okay, sounds good" + answers below)
- A1 `MIVec` = container only (kept, stripped down; not replaced by / derived from `std::vector`): remove
  `isDownwardsClosed`, `downwardsClosure`, `componentWiseMax`, `paretoMaxima` and the cache machinery.
- B1 `static MIDownwardsClosure::isDownwardsClosed(LvlMIVecView)`; one neighbour-lookup implementation.
- B2 Pareto maxima: closed sets = `isMaximal`; the non-closed pairwise algorithm and `tools/paretoMaxima.hpp` deleted.
- B3 component-wise maximum helpers into the closure's `.cpp`; `tools/multiindex_vector/` + unused constants deleted.
- B4 set equality as a closure member (used by `MIVecSGGenInstr::operator==`).
- B5 level sums in the closure; B6 `sortTensorGrids` → `sortLargestFirst`.
- C dead files (bounding-box generation, domination, `multiindex_hash.hpp`, `downwards_closedness.hpp`).
- D tests / micro cases / protected-file patch (owner applies + rehashes) / docs.

## Owner answers to the open decisions
1. Python: "Option (i)" — the four `LvlMIVec` set methods are removed from Python; closure bindings → WP-107 (R4).
2. B5: "Store levels sums as LvlType".
3. B7 colex generator `genMIVecDownwardsClosure`: "Delete".
4. "A2: I would keep it [moveMI], as i think that it could be beneficial for some cases" → session note: for
   integral T it equals `vec[dest] = vec[src]`; owner then: "Okay, then drop moveMI() if it can be achieved the way you
   have described." → `moveMI` removed. "B8: rename levels() to get*() (consistency) and change its return
   type" → `getMIs()` returning `LvlMIVecView` (session naming, pairs with `getMI(idx)`; level sums
   `getLvlSum(idx)` / `getLvlSums()`). "B9: I would keep them for now" → `CTCoeffMIClosure`'s `LvlMIVec` ctors kept.

## Session notes (implementation, not owner decisions)
- Level sums in the closure cost an extra per-MI array that follows every permutation. Variant v1 (separate
  `permuteRows` walk for the sums, maxima/sums pass with an OpenMP array-section reduction also on the serial path):
  `gen/dsg_assign_shuffled` d15 / d20 tuned 0.861 / 0.875x, small-grid generation 0.95–0.97x (`micro-summary-v1.txt`).
- v2: `tools::permuteRows(order, visited, arrays...)` moves several arrays in one cycle walk (levels, level sums,
  maximal flags together); maxima/sums pass serial below the threshold, per-partition maxima above it: shuffled
  assignment 0.96x tuned, small grids 1.00x; but 16-thread generation of complete b1 d15 / d20 grids 0.79–0.97x
  (per-partition maxima of 15 entries side by side in one array: false sharing; `*-v2` reports).
- v3 (final): serial loop below the threshold, array-section reduction (private per-thread copies) above it.
- CLAUDE.md (owner 2026-12-12: "Yes"): §6 `sortTensorGrids` → `sortLargestFirst`; partition example `paretoMaxima.hpp` →
  `populateMIVec` in `complete_sparse_grid_generation.cpp`.
- `isDownwardsClosed` placement (owner, after the review: "i think that the placement in MIDownwardsClosure is not the
  best since it's technically more related to MIVec / MIVecView. What is your oppinion on moving it to MIVec and
  MIVecView as member functions?" → session proposal → owner: "Yes."): `MIVecView::isDownwardsClosed()` (implementation
  `tools/multiindex_vector/downwards_closedness.{hpp,cpp}`, explicit instantiation for `unsigned int`, list headers stay
  free of hashing / OpenMP), `MIVec::isDownwardsClosed()` forwards; the shared neighbour lookup moved to
  `miscellaneous/hashing/mi_neighbour_lookup.hpp` (`misc::findNeighbourRow`); `MIDownwardsClosure::isDownwardsClosed`
  removed; Python `LvlMIVec.isDownwardsClosed()` exposed again. The owner applied `protected-files-2.patch`
  (`benchmarks/multiindex_vector`) and rehashed.
