# WP-116 — Tensor-grid ordering: decision record

Session: 2026-12-05 · Base: commit f71df85b4 + WP-104 (staged; committed during the session as f4f749d20, same tree) · Evidence: `inventory.md`,
`options.md`, `bits.txt`, `order-ab.md` / `order-ab2.md` / `order-ab3.md`, `refcheck-dsg-interp.txt`, `sort-cost.txt`,
prototype `proto/` (`order_proto.cpp`, `order_ab.py`). Implementation plan: `plan.md`.

Each entry: question · options · evidence · recommendation · **owner's answer** · consequences.

---

## O1 — Default storage order

- **Question**: keep the provided order + a separate largest-first processing index (WP-77), or change the storage
  order?
- **Options presented (checkpoint 1)**: (a) provided + index (session's recommendation: no measurable gain from a
  change); (c) canonical sum-lex everywhere + index; (b) largest first, no index.
- **Evidence**: storing largest first (`lf`) is runtime-neutral (22 e2e-like cases, ≤ 0.3 %; SG interplin d2 L16
  +2.6 % in one run, 1.003 in the canonical variant); −8 B/TG; a colex tail costs DSG b1 d20 L6 +3.5 %; sum-lex is
  neutral everywhere.
- **Owner (2026-12-05)**: "Is there currently anyone that really depends / benefits from any other order than
  largest-first? If yes, intervene. If no, use the largest-first order as the default order and drop the additional
  vector index machinery … If an exact (parallel?) sort is only a little bit slower, then it might be worth
  considering dropping this classification machinery as well."
- **Session's answer (checkpoint 2)**: no hard dependency. Soft ones: (1) the order of the small-TG tail matters for
  locality (colex +3.5 %, unfloored exact sort +1.8 % on DSG b1 d20 L6) → keep the WP-77 floor and a sum-lex tail;
  (2) the visible order changes (5 test files re-pinned, no known external users); (3) refcheck WARN on
  `interp/dsg/equi/b0` d1 L6 / d2 L5 (round-off-dominated, error ≈ 0.6; any order or summation change triggers it).
  Exact sort + floor (`exfs`) = size classes + floor (`lfs`) = neutral on all 22 cases → the size classes can go;
  only ≤ 4096 TGs (those above total/4096) need the exact sort.
- **Owner (2026-12-05, checkpoint 2)**: **go** — storage = largest first, sorted by the grid on every assignment;
  drop the processing index and the size-class machinery; generation cost and peak memory judged in the
  implementation WP.

## O1b — Tail / tie order

- **Options**: A canonical sum-lex (|ℓ|₁ ascending, then lexicographic, dimension 0 most significant) · B stable in
  input order. Pros / cons as presented: A = same set → same grid whatever the source (order, all result bits,
  refined == fresh), locality guaranteed, O(n·d) check (complete inputs are already sorted) or radix sort (serial
  prototype: MIVec 0.2–1.4 ms, DSG d20 L6 shuffled 90 ms worst case); B = cheapest (≈ today), order and DSG
  `interpolate` bits depend on source / history, colex / insertion-order tails may lose locality on large DSGs.
- **Owner (2026-12-05)**: **A, canonical sum-lex**.
- **Follow-up questions (owner, 2026-12-05)**:
  - Complete sort by size (no floor)? Measured (`options.md` §3, `sort-full.txt`): saves ≤ 8 ms per build
    (complete sort with sum-lex ties: +0.1 … +8 ms vs. the head sort; plain `stable_sort` cheaper), but costs
    +1–2 % per operator call on large DSGs (`exs`: DSG b1 d20 L6 +1.8 % ≈ +20 ms per call). The floor stays.
  - Pure lex instead of sum-lex? Measured (`options.md` §4, `order-ab4.md`, `sort-lex.txt`): lex is 0.2–0.4 %
    faster on DSG b1 d15 / d20 (≈ −4.5 ms per call at d20 L6), neutral elsewhere, but complete grids (generated in
    sum-lex) would need a full radix sort (+83 ms serial at d20 L6, break-even ≈ 20 calls) unless both generators
    emit lex. **Owner: keep sum-lex.** (Optional idea, not planned: generators emit lex, then lex as tail order.)

**Resulting order contract** (to be documented): the tensor grids of every grid are stored as follows. First come
those with at least total/4096 of all grid points, by decreasing number of grid points. The rest follow in sum-lex
order. Ties (equal point counts) are in sum-lex order. The order depends only on the multi-index set and the core
attributes (node counts), not on the source or the input order. Operators process the tensor grids in this order.
Results do not depend on the order, except DSG `interpolate` until WP-09.

## O2 — DSG `interpolate` combination

- **Question**: compensated summation of the per-TG sums (like every other operator) → every operator's result
  storage-order independent (in practice: 0 of 1700+ compensated results × 5 permutations differ, `bits.txt`)?
- **Owner (2026-12-05)**: fold it into **WP-09** (multi-point interpolation API).

## O3 — Order of a refined grid (WP-105 / WP-109)

- **Options presented**: as WP-103 planned (old TGs in order, then c ≠ 0, then new; recommended at checkpoint 1) ·
  the order of a fresh grid.
- **Owner (2026-12-05)**: "add a largest-first sorting before insertion so that this applies to all use cases. The
  refinement could then simply pass the tensor grids in any order and the sparse grids sort them suitably." → covered
  by O1 / O1b: `assignTensorGrids` sorts; the engine's output order is irrelevant; a refined grid equals a fresh grid
  of the same set (order and results).

## O4 — Cleanups

- **Owner (2026-12-05)**: all three:
  - DSG `interpolate` uses the grid's order (drop `DSGGlobalInterpIndex::tgsBySize_`; with O1 the storage order);
  - drop `partitionForExtensiveSG` / `areTGsCorrectlyPartitionedForExtensiveSG` (MIVec DSG output = colex closure;
    `SparseGrid` generation saves a full copy of the MIs);
  - document the order contract.

## O5 — Packaging

- **Owner (2026-12-05)**: **one WP incl. the cleanups** (proposed WP-117, before WP-105); WP-09 keeps the DSG
  `interpolate` compensation.
