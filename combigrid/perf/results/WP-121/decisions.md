# WP-121 owner decisions (in-session, 2026-12-11)

Quoted answers (AskUserQuestion):
1. CT-coefficient helpers: "If there is no reason to keep the protected use-cases, they could also be deleted."
   -> protected perf_reference.cpp + benchmarks/multiindex_vector use computeCTCoeffs (session may not edit them):
   computeCTCoeffs kept as a forward to CTCoeffMIClosure; computeCTCoeffsNaive / computeCTCoeffSingle (+ ct_coeff_calc) deleted.
   Full deletion = owner edits the protected files.
2. MIVecLookup: "Retire, use MIHashIndex (Recommended)".
3. Dead code: "Delete all (Recommended)" (node lookup files + test stub + SGGenNodeLookup alias, paretoMaxima.cpp, commented tail of paretoMaxima.hpp).
4. Small items: "Closure ctors from closure", + owner question "What is your oppinion on simply changing the MIVecSGGenInstr
   to take in a MIDownwardsClosure? This would simplify its code. It could then potentially be made explicit if beneficial.
   This should also be a use-case for point 2, isn't it?"
5. MIVecSGGenInstr: "Own closure, both ctors (Recommended)": explicit ctor from MIDownwardsClosure + explicit ctor from
   const LvlMIVec& (closes once), closure stored by value; set-equality operator==; Python keep-alive hack removed.
6. Owner message (mid-session): "Other potential spots for simplification / consistency that i have found:
   - Can the ClosureTrie & CTCoeffTrie be simplified / generalized?
   - Can tensor_grid_order{.cpp, .hpp} (tools::sparse_grid::canonicalOrder) be simplified?
   - Rename MIDownwardsClosure::mi() to getMI(), CTCoeffMIClosure::coefficients() to getCoefficients() and
     CTCoeffMIClosure::coefficient() to getCoefficient()
   - Change the parameters of permuteRows() from a (T* const data, const size_t width, ...) to (std::span<T> entries, ...)"
7. Tries: "Start with the other changes first, i approve them and we will have a look at option 1 (shared builder)."
8. Owner review (2026-12-11, after the first summary): "1. The deletion of multiindices/multiindex_vector.cpp seems
   to be right, yes. 2. Delete computeCTCoeffs(...). I can authorize the changes to the protected files afterwards.
   3. I think that the MIVecSGGenInstr::MIVecSGGenInstr(const LvlMIVec& miVec) constructor could be simplified /
   optimized. Instead of taking a reference one could take the value directly, then pass it directly to
   MIDownwardsClosure through a std::move without calling LvlMIVec::downwardsClosure ... 4. ... replace canonicalOrder
   with one simple largestFirstOrder ... that only gives the permutation for one part. CTCoeffMIClosure calls this on
   both parts (c != 0 and c = 0) ..." — point 4 option chosen: "Also reorder the generator" (complete grids emit the
   c != 0 sums first).
9. Protected files for point 2: the session wrote `protected-files.patch` (perf_reference.cpp: coefficients via
   `CTCoeffMIClosure(closure, true).getCoefficients()`; benchmarks/multiindex_vector: run renamed
   "CT coefficients of a closed set (simplex d=5)"); owner: "Applied and rehashed" (`perf.py verify` OK afterwards).
10. The owner moved `isMIVecDownwardsClosed` into `downwards_closedness.hpp` (and deleted the .cpp) during the
    session; that created an include cycle (type_defs -> multiindex_vector -> downwards_closedness -> type_defs).
    Asked keep-in-header vs. back to a .cpp: "Keep it in the header" -> `mi_hash` made type-generic (no type_defs
    include), `MIVecNeighbourIndex<T>` header-only template, `isMIVecDownwardsClosed<T>` header template.
