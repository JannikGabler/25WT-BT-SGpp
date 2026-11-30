# WP-62 — Dimension-adaptive combination technique: plan

> **Superseded as the current plan (WP-102, 2026-11-30)**: the owner settled D1–D9 and the open sub-decisions in
> WP-102. The current implementation plan is [`results/WP-102/plan.md`](../WP-102/plan.md) (decision record:
> [`results/WP-102/decisions.md`](../WP-102/decisions.md)). This file stays the evidence base (measurements,
> prototypes, literature); its text and the WP-101 notes are unchanged.

Date: 2026-11-17 · Base commit 14c1e3d16 · Evidence: prototypes in `proto/`, traces in `raw/`,
sources in [literature.md](literature.md), log in [progress.md](progress.md).
Timings: judged build, 16 threads unless stated, laptop on AC, `calibrate` 1.004 / 1.000 / 0.999 /
1.001. Evaluation counts and errors do not depend on the machine.

> **Refresh notes (WP-101, 2026-11-30)**: this plan (2026-11-17, base 14c1e3d16) was checked
> against **HEAD 875f5cb81** (after WP-93) for the WPs accepted since then: WP-49, 76, 73, 82, 79,
> 83, 61, 48, 35, 77, 88, 89, 90, 91, 92, 99, 93. It was also checked for the planned WPs that touch
> it: WP-84, 85, 94, 95, 97, 100. Facts were checked in the current code, `CLAUDE.md`,
> `claude/module-reference.md` and the WP summaries. Nothing was re-measured, and tests and
> prototypes were not run (only a compile check of the prototypes, §2). **The original text is
> unchanged.** Every addition is a blockquote that starts with **Update (WP-101, 2026-11-30)**. It
> sits after the statement it refers to; for tables and code blocks it sits after the table or
> block and names the row. The original text keeps the old names (`NodeGenFunc`,
> `functions/node_generation_functions/`, `NodeTable`, `SGNodes`, `setStorage`); for the new names
> see `results/WP-88/rename-map.md` and the notes. Overview of the notes, decisions and proposals:
> `summaries/WP-101-wp62-plan-refresh.md`.

## 1. Recommendation in short

1. Implement the **Gerstner–Griebel scheme with a profit indicator and bulk marking** as a new
   driver class with **its own incremental structures** (sparse multi-index set, lazily extended
   1D rule table, value store). The existing grids and operators stay as they are; the driver
   hands its result over as a generation instruction that owns the index set and coefficients.

   > **Update (WP-101, 2026-11-30)**: the "lazily extended 1D rule table" now has a library
   > counterpart for its nodes. Since WP-90 / 91 the shared `NodeStorage` hands out lazily
   > generated 1D lines (`NodeLine`) keyed by counts (`NodeLineKey`: family, inner count, inner count
   > of the coarser set, interval). The keys know no levels, the lines never move, and the delta
   > lines are exactly the "nodes new at a level". Since WP-92 / 99 / 93 the grids take their nodes
   > from these lines too. → **Simpler**: the driver can hold storage lines for its nodes, which are
   > bitwise the nodes of the handed-over grids. It only has to keep weights, difference weights and
   > positions itself (§3.2). "Existing grids and operators stay as they are" **still holds**: grids
   > are still immutable and built in full per construction (WP-89 / 92). The recommendation holds.
2. Reuse function values **by index** (one value block per multi-index = the points that are
   new in every dimension) for nested nodes; keep per-tensor-grid results for non-nested nodes.
3. Offer the new **predicted-profit ("lazy") selection** as an option, not as the default: it
   needs 1.3–5x fewer evaluations on the test functions, but it cannot see interactions that
   the lower-order increments do not announce.
4. Offer SGMK-style dimension buffering only as an explicit option for d ≫ 100.
5. Close three library gaps first: nestedness test for custom growth functions, the standard
   Clenshaw–Curtis growth 1, 3, 5, 9, …, and parallel regions gated by work.

   > **Update (WP-101, 2026-11-30)**: status of the three gaps:
   > 1. **Nestedness: still open, but now simpler.** `NodeFamily::isNested(Lvl2GPCntFunc)` and
   >    `getNodeIdxMap*` are still level-based and doubling-only. For other growths they throw
   >    `not_implemented_exception`. Since WP-91, however, the count-based delta generators
   >    `genDeltaNodes*(n, m, …)` decide nestedness by counts: equi / CC iff (m + 1) | (n + 1), any
   >    ratio; cheb1 only (n, 0) and (n, n).
   > 2. **Standard CC growth: still missing.** Only `linear` / `doubling` exist.
   > 3. **Work gate: still needed by the driver itself.** WP-48's small-call gate was refuted and
   >    is not in the tree, so there is no operator gate to share.
   >
   > New gaps since the plan: user exceptions inside OpenMP regions call `std::terminate` (WP-85,
   > planned); `InterpolationMethod::basisValues` takes `std::vector` only, so nodes from storage
   > lines need a copy (WP-94, A5); equi / CC rules below a boundary offset ≥ 2 are wrong (WP-84,
   > only if the driver allows offsets ≥ 2).

Decisions for the owner: §5 (D1–D9). Work packages: §6.

## 2. Compared approaches and measured results

Prototype: `proto/adaptive_proto.hpp` (C++, against the library's node families, quadrature
rules and `SourceFunc`). Validation: on the final index set the adaptive estimate equals
`quadrature(f, SparseGrid)` and `quadrature(f, DeltasSparseGrid)` (relative difference ≤ 2e-14,
10 configurations), the incremental coefficients equal `computeCTCoeffs` (0 mismatches), and the
value store evaluates exactly the DSG's number of points.

> **Update (WP-101, 2026-11-30)**: **the prototypes no longer build against HEAD.** Checked with
> `g++ -fsyntax-only`; not linked or run:
> - `adaptive_proto.hpp` (so `run_quad.cpp`) includes the removed
>   `functions/node_generation_functions/node_generation_function.hpp` and uses `NodeGenFunc` /
>   `get*NodeGenFunc()` / `setNodeGenFunc` (WP-88). It also calls the one-argument
>   `getQuadRule(n)`, which is commented out since WP-88; the remaining overload is
>   `getQuadRule(n, includeBoundary)` (WP-83).
> - `bench_structures.cpp` uses the WP-88 names.
>
> In a scratch copy, the WP-88 renames plus `getQuadRule(n, boundary)` were enough: both files then
> compile (copy not kept). Repeating a timing therefore needs these edits. The timings would also
> run on changed library code (§2.3).
>
> Validation: since WP-61 / 48 every library operator combines its per-TG values in TG order with
> compensated summation, so the results are bitwise independent of the thread count. A repeated
> check would compare against an almost exactly rounded sum, not against the old reductions. Since
> WP-79 the `textbook*` operators are a second, serial oracle (equal up to round-off, the same
> evaluation points). The setup (CC, doubling, offsets 0 / 1) is not affected by WP-84 (which needs
> offsets ≥ 2). Equi / CC rules are bitwise unchanged since the plan (WP-83), so the evaluation
> counts and errors of §2.1 / §2.2 still describe the current library rules.

Test set: Genz families (oscillatory, product peak, Gaussian, corner peak with exponent 2,
continuous), the thesis UQ integrand, coefficients a_k = 4 k⁻² (`alg2`), 4·2^{−(k−1)} (`geo`),
5 strong + 100x weaker rest (`eff5`); closed-form integrals. Clenshaw–Curtis nodes, doubling
growth, boundary offset 0 for d ≤ 5 and 1 for d ≥ 10 (with offset 0 the coarsest tensor grid has
3^d points). **N(ε)** = evaluations after which the relative error stays ≤ ε.

Methods: `level` complete CT · `qo` a-priori sets from 1D probes (product of per-dimension
profits, Nobile–Tamellini–Tempone style) · `gg` Gerstner–Griebel with |Δ_ℓ| · `ggp` the same with
|Δ_ℓ| / new points · `ggp-buf3` + SGMK buffer of 3 · `lazy` new, see §3.2.

### 2.1 Evaluations for a given accuracy (ratio to `ggp`, geometric mean over 4 functions)

| d, decay | ε | level | qo | gg | ggp-buf3 | lazy | lazy + 10 % exploration |
|---|---|---|---|---|---|---|---|
| 10 alg2 | 1e-4 / 1e-6 | 9.6 / 8.5 | 0.48 / 0.56 | 1.02 / 0.75 | 1.00 / 1.00 | 0.54 / 0.55 | 0.54 / 0.57 |
| 10 geo | 1e-4 / 1e-6 | 42 / 10 (1e-6: 1 of 4 reached) | 0.81 / 0.72 | 1.08 / 0.79 | 1.00 / 1.00 | 0.71 / 0.76 | 0.81 / 0.82 |
| 20 alg2 | 1e-4 / 1e-6 | 21 / not reached | 0.26 / 0.65 | 0.40 / 1.03 | 1.00 / 1.00 | 0.21 / 0.53 | 0.25 / 0.59 |
| 50 alg2 | 1e-4 / 1e-6 | not reached | 0.33 / 0.43 | 0.41 / 1.20 | 1.16 / 1.00 | 0.20 / 0.38 | 0.21 / 0.45 |
| 100 alg2 | 1e-4 / 1e-6 | not reached | 0.41 / 0.14 | 0.42 / 0.61 | 1.16 / 1.03 | 0.24 / 0.19 | 0.27 / 0.22 |
| 100 geo | 1e-4 / 1e-6 | not reached | 0.88 / 0.68 | 1.09 / 0.83 | 0.85 / 0.98 | 0.75 / 0.77 | 0.80 / 0.83 |
| 2 (offset 0, 6 functions) | 1e-6 / 1e-8 | 0.94 / 1.54 | 2.4 / 1.9 | 1.12 / 1.00 | – | 0.65 / 0.79 | – |
| 5 (offset 0, 6 functions) | 1e-6 / 1e-8 | 2.5 / 3.8 | 2.1 / 1.4 | 1.05 / 1.05 | – | 0.63 / 0.72 | – |

Budget 3e5 evaluations ("not reached" = not within it). Example d = 100, Gaussian: the complete
CT of level 2 costs 80 001 points for an error of 4.0e-3; `ggp` reaches 7.5e-8 and `lazy` 1.6e-8
with 2e5 points. Full tables: `python3 proto/analyze.py highd ratio 1e-4,1e-6 ggp` (also `lowd`).

Further results (details and numbers in [progress.md](progress.md) §2):

| Question | Result |
|---|---|
| Isotropic function (UQ integrand, d = 5) | adaptivity does not lose: N(1e-6) `ggp` 4473, `lazy` 4401, `level` 12 033 |
| Profit (|Δ| / work) vs. plain |Δ| | 0.40–1.20, no clear winner; profit is the literature default (SGMK, NTT) |
| Reuse of values (new points only vs. whole tensor grids) | 2.0–2.8x fewer evaluations for the same accuracy |
| Non-nested nodes (equidistant, linear growth; work = whole tensor grid) | works: d = 10 error 1.3e-5 … 1.5e-4 at 3e5 evaluations (level sets 1.1e-2) |
| Standard CC growth 1, 3, 5, 9 vs. built-in 1, 5, 9, 17 (offset 1), d = 100 | error at 400 / 1e4 / 1e5 evaluations 1.0e-3 / 9.5e-6 / 1.8e-8 vs. 1.4 / 5.2e-5 / 8.7e-7 |
| Vector-valued (3 outputs, norm = max of the relative increments) | costs what the hardest output costs alone (29 025 vs. 31 289 at d = 10); 0.54–0.59x of three scalar runs |
| Bulk marking (accept everything ≥ θ·best, at most B) | θ = 0.5, B = 64: 16–31x fewer rounds at −1 … +12 % evaluations; θ = 0.1 up to +50 %; fixed batches (θ = 0) up to 7.6x at small budgets |
| Error estimate η = sum of the active indicators | stopping at η ≤ tol gives error ≤ tol in 71–100 % of the GG runs, worst 23·tol; lazy worst 30–110·tol |
| Interpolation indicators (NumPy model, d = 2, 4, 8) | surplus on the new points, indicator points and the quadrature indicator stay within ≈ 5x; surplus / work is best or near-best (d = 8: 3.8e-5 vs. 1.9e-4 for the quadrature indicator) |

> **Update (WP-101, 2026-11-30)**: these rows are results of the prototype or the NumPy model;
> later WPs do not change them.
> - Row "Non-nested nodes": since WP-83 cheb1 has a quadrature rule (Fejér 1 without boundary
>   nodes, the interpolatory rule with them). Adaptive cheb1 **quadrature** is therefore possible
>   on the non-nested path too. That was not measured (the prototype ran equidistant / linear).
> - Row "Standard CC growth": see the §3.4 note on what a growth function means in the library
>   (inner counts + boundary offset).

### 2.2 High dimension: buffering and robustness

Error at small budgets, Gaussian with `alg2` coefficients (`python3 proto/analyze.py perm budget …`):

| Case | Budget | ggp | ggp-buf3 | lazy | lazy-buf3 |
|---|---|---|---|---|---|
| d = 1000, important dimensions first | 300 / 3000 / 3e4 | 1.4 / 1.4 / 9.8e-6 | 1.9e-5 / 3.2e-4 / 1.4e-5 | 1.4 / 1.4 / 3.7e-8 | 5.5e-4 / 2.9e-5 / 2.1e-7 |
| d = 100, important dimensions first | 300 / 3000 / 3e4 | 1.4 / 2.6e-4 / 9.8e-6 | 2.0e-5 / 3.2e-4 / 1.4e-5 | 1.4 / 3.5e-5 / 2.4e-7 | 5.5e-4 / 2.8e-5 / 2.4e-7 |
| d = 100, important dimensions **last** | 300 / 3000 / 3e4 | 1.0 / 1.2e-4 / 6.2e-6 | **1.0 / 1.0 / 1.0** | 1.0 / 1.4e-5 / 1.7e-7 | 1.0 / 1.4e-5 / 1.7e-7 |
| d = 1000, important dimensions **last** | 300 / 3000 / 3e4 | 0.5 / 0.5 / 2.7e-7 | **0.5 / 0.5 / 0.5** | 0.5 / 0.5 / 6.0e-8 | 0.5 / 0.5 / 6.0e-8 |

- Buffering pays only while the budget is below a few evaluations per dimension (here 4·d).
- With a wrong order, buffered GG never reaches the important dimensions within the budget
  (every newly explored dimension is paired with all activated ones) and reports an error
  estimate of 8e-7 at a true error of 1.0. The lazy selection does not have this problem,
  because pairs that are only predicted cost nothing.

Hidden interaction (`inter`: Gaussian + k(x_p)·k(x_q), k vanishing at the level-0 node, p and q
the two least important dimensions; d = 50):

| Method | N(1e-4) | Remark |
|---|---|---|
| `ggp` / `gg` | 26 425 / 35 633 | finds it once both axes are accepted |
| `lazy` | never (error 0.22 at 3e5) | error estimate 2.2e-8 at the end: a silent failure |
| `lazy` + exploration share 0.25 / 0.10 | 75 153 / 155 321 | 1225 pairs × 16 points must be looked at |
| `qo` (a-priori) | never | no verification at all |

So the methods form a scale from "verify every admissible neighbour" (GG) to "verify nothing"
(a-priori); the lazy selection with an exploration share sits in between and makes the price of
robustness explicit.

### 2.3 Cost of the bookkeeping

| Variant | Measured |
|---|---|
| Incremental (prototype), GG, 1 thread, 1e6 evaluations | 10.5 / 28 / 47.5 ns per evaluation at d = 10 / 50 / 100 (≈ 3 µs per multi-index at d = 100) |
| Incremental, lazy | 21 / 115 / 192 ns per evaluation (unoptimized prediction) |
| Share of the wall time, GG: cheap integrand (34–156 ns) / 1 µs / 1 ms | 17–20 % / 1.5–3.6 % / < 0.02 % |
| Rebuild `SparseGrid(MIVecSGGenInstr)`, d = 10, 2109 indices | 1.5 ms (16 threads) / 2.5 ms (1) |
| Rebuild, d = 100, 15 950 indices | 73.7 / 513 ms, of which `computeCTCoeffs` 36.9 / 470 ms |
| One rebuild per accepted index over that d = 100 run (3084 steps) | ≈ 114 s / ≈ 790 s, against 0.0475 s incremental |
| The same with bulk marking (38 steps) | ≈ 1.4 s (16 threads) |
| Per-candidate loop with today's public API (single-index instruction + grid + `quadrature`) | 147–171 µs per index at d = 10; 303–369 µs at d = 100 (≈ 10 µs per point) |
| Values through `CachedSourceFunc` instead of the index store, 1 thread | + ≈ 170 ns (d = 10) / ≈ 480 ns (d = 100) per looked-up point; index store 9 / 73 ns per covered point |

> **Update (WP-101, 2026-11-30)**: which rows refer to code that has changed since (not
> re-measured):
> - **Incremental rows (1–3)**: prototype code. The CC weights it takes from the library are
>   bitwise unchanged, so the rows still hold (but the prototype needs the §2 edits to build).
> - **Rebuild rows (4–7)**: `SparseGrid(MIVecSGGenInstr)` construction has changed:
>   - WP-77 adds the largest-first TG order in `computeMetaValues`: O(nTG) counting sort,
>     +0.1–3.5 ms per construction on the judged grids, +8 B per TG.
>   - WP-89: grids copy only `SGCoreAttributes`.
>   - WP-90–92 / 99: the `NodeTable` is gone, and nodes come from `NodeStorage` lines. Repeated
>     rebuilds in one process find the lines that are still held or retained (by default unit lines
>     of ≤ K = 4096 stored nodes). Domain lines are never retained and are re-created on every
>     construction (≈ 0.4 µs per line, WP-92 / WP-97).
>
>   Unchanged: `downwardsClosure` and `tools::computeCTCoeffs` (last changed 2026-11-07).
>   `DeltasSparseGrid` construction also calls `computeCTCoeffs` (`genFullMIVecWithCoeffs`). So the
>   dominant part at d = 100 (36.9 / 470 ms of 73.7 / 513 ms) is still current code. The other
>   ≈ 37 ms (16 t) were measured on the old node path. The conclusion holds: rebuilding per
>   accepted index is unaffordable at high d, and incremental coefficients are needed.
> - **Per-candidate loop row**: measured with the old API. Today each candidate pays a grid
>   construction through the storage, plus domain lines on non-unit domains, plus the TG order, and
>   one SG quadrature. That quadrature does not use the cross-call cache by default
>   (`QuadratureOptions`, WP-73) and ends with a TG-indexed buffer and a compensated pass (WP-61). The
>   order of magnitude is presumably the same; not re-measured.
> - **`CachedSourceFunc` row**: the caching code has changed only in interfaces since
>   (WP-73 / 79 / 89), so the row still holds. WP-77 found that concurrent misses on the same key
>   evaluate it twice. That matters only if a driver evaluates duplicate points in parallel through
>   a cache; the index store has no duplicates.

Where the bookkeeping matters: with incremental structures never (≤ 20 % even for a 34 ns
integrand). A user loop on today's classes that rebuilds per accepted index is dominated by the
rebuild unless one evaluation costs ≳ 1 µs (d = 10) to ≳ 1 ms (d = 100).

Threads (1 µs integrand, 3e5 evaluations, d = 10 / 50): GG with one index per step 1.06x /
1.01x at 16 threads; with bulk marking θ = 0.5, B = 64: 6.8x / 7.7x (0.316 → 0.046 s, 0.341 →
0.044 s); lazy with bulk 5.0–6.5x / 3.2–4.7x. With the cheap integrand 16 threads are slower
than one (d = 10: 0.062 → 0.144 s): parallel regions must depend on the estimated work.

> **Update (WP-101, 2026-11-30)**: still needed. The operators did not get a general small-call
> gate: WP-48's gate was refuted (SG interplin: the static schedule's L2 locality, not region
> overhead). The existing gates are operator-specific constants
> (`DSG_PARALLEL_MIN_GRID_POINTS` = 128, `DSG_PARALLEL_MIN_CORNER_VISITS` = 640,
> `node_storage::MIN_NODES_FOR_CONCURRENCY`). → The driver defines its own threshold in
> `constants.hpp`, measured as those were. It must also avoid orphaned `omp for` on its serial
> path (WP-73 bug; CLAUDE.md §6).

## 3. Recommended design

### 3.1 Algorithm

State: old set O (accepted), active set A (evaluated, not accepted), optional predicted set P
(admissible, not evaluated). The result always contains O ∪ A.

```
evaluate the root index; A = {root}
loop until a stopping criterion holds:
  take the batch B = candidates with priority ≥ θ · best (at most maxBulk, one kind)
  if B is predicted: evaluate B in parallel → A                      (lazy selection only)
  else: move B to O; N = admissible forward neighbours of B (all backward neighbours in O)
        verified selection: evaluate N in parallel → A
        lazy selection: predict Δ for each n ∈ N → P (no prediction available → evaluate)
```

> **Update (WP-101, 2026-11-30)**: three library conventions now apply to "evaluate … in
> parallel" (**new requirements**; the algorithm itself is unchanged):
> 1. **Order (WP-77)**: the operators process tensor grids largest first, by size class, with
>    `schedule(dynamic)` (`tools::sparse_grid::sizeClassOf` / `largestFirstOrder`). A batch of
>    candidates with blocks of different sizes balances the same way; the helpers can be reused
>    on the blocks' point counts.
> 2. **Reproducibility (WP-61 / 48)**: since then, every operator is bitwise independent of the
>    thread count. They write per-TG values to TG-indexed slots, then make one serial compensated
>    pass (`tools/numerics/compensated_sum.hpp`, `compensated_sum_tools.hpp`). If the driver stores
>    per-index results by index and adds them up in this way, then the estimate, η, and with them
>    the selection and the stopping step are bitwise reproducible. The CLAUDE.md §5 guideline asks
>    for this where it is easy.
> 3. **Exceptions (WP-85, planned)**: a user `evaluate` that throws inside the batch region calls
>    `std::terminate`. The driver needs the capture-and-rethrow helper that WP-85 plans for all
>    operators.

- **Indicator** of an evaluated index: quadrature |Δ_ℓ Q|; interpolation max |Δ_ℓ f| over the new
  points (non-nested: over the points of the tensor grid ℓ); user-defined functional as a third
  kind. Vector-valued: norm over the outputs, default max_o |Δ_ℓ,o| / s_o with s_o = |first
  increment of output o| (alternatives: Euclidean, user weights).
- **Work** w_ℓ: new points Π (n(ℓ_k) − n(ℓ_k − 1)) when the values are reused, else the points of
  the tensor grid. Both come from the node table, not from a list of node families.

  > **Update (WP-101, 2026-11-30)**: the node table is gone (WP-92). The counts come from the
  > growth function and the boundary offset, i.e. from the counts of the `NodeLineKey`s. The new
  > points per dimension are the stored nodes of the delta line (family, n, m), with or without its
  > boundary nodes. That is still generic, with no list of families. **Simpler.**
- **Priority**: profit |Δ_ℓ| / w_ℓ (or |Δ_ℓ|), optionally the GG safeguard
  max{w·profit, (1 − w)·n_root / n_ℓ}.
- **Prediction** (lazy): for a candidate j with ≥ 2 non-zero dimensions the geometric mean over
  the pairs (p, q) of |Δ_{j−e_p}|·|Δ_{j−e_q}| / |Δ_{j−e_p−e_q}| (exact for products of 1D
  functions); along an axis min(a, a² / b) from the last two increments; first-level axis indices
  are always evaluated. An **exploration share** x evaluates the cheapest unevaluated
  candidates until they amount to x of all evaluations. Diagnostics: number and size of
  "surprises" (true / predicted > 10).
- **Stopping**: error estimate η ≤ tolerance (sum of the active indicators, plus the predicted
  ones), evaluation budget (never overshot: a batch is cut), time budget, index / level limits,
  user callback per round.
- **Dimension buffering** (option): only the first b + (number of activated) dimensions are
  explored. The function is always evaluated in all d dimensions (level-0 node elsewhere), so
  SGMK's restriction on the function does not apply; the ordering assumption does.

### 3.2 Data structures (all new, internal: `misc::` / `tools::`)

| Structure | Content | Measured / reason |
|---|---|---|
| Sparse multi-index set | per index the (dimension, level) pairs with level > 0, hash index (open addressing), state, increment, norm, work, coefficient | cost per index independent of d; forward neighbours O(#activated dimensions) |
| Incremental coefficients | adding ℓ changes c of ℓ − z, z ∈ {0, 1}^{nnz(ℓ)} | replaces `computeCTCoeffs` (92 % of the rebuild at d = 100, 1 thread) |
| Hierarchical 1D rule table | per (node family, growth, offset, interval) group and level: nodes, weights, the nodes new at the level, difference weights per origin level; extended lazily, rows never move | built by comparing node lists (works for any nested family and growth); non-nested → flagged |
| Value store (nested) | one block per index: values at its new points (× m outputs), chunked arena | Δ_ℓ = Σ_{m ≤ ℓ} ⟨⊗ difference weights, block m⟩; the blocks are exactly the DSG's delta tensor grids; 8·m bytes per point |
| Result store (non-nested) | per index the tensor-grid result(s) Q_ℓ | Δ_ℓ by inclusion–exclusion over 2^{nnz} stored results; no extra evaluations, since every index is evaluated once as a candidate |
| Candidate heap | (priority, index); a second heap by work for the exploration share | – |

> **Update (WP-101, 2026-11-30)**, by row:
> - **Sparse multi-index set**: unchanged. The library's tries (`misc::ClosureTrie`,
>   `misc::CTCoeffTrie`; `memoryBytes()` since WP-73) are still immutable and cannot be reused for
>   growth.
> - **Incremental coefficients**: `computeCTCoeffs` is unchanged since the plan, so the rationale
>   (92 % of the rebuild at d = 100, 1 t) and the test oracle still hold.
> - **Hierarchical 1D rule table** (**simpler**, part of it now in the library):
>   - *Nodes / nodes new at the level*: the `NodeStorage` (WP-90 / 91) provides them as regular and
>     delta lines per (family, inner count, coarser inner count, interval). They are generated
>     lazily, never move, are bitwise the generators' values, and are shared with every grid of
>     the same storage. The driver holds the `NodeLine` handles, so retention does not matter.
>     Domain lines are `tools::mapToDomain` copies in the storage, which gives the bitwise
>     user-domain keys that design W needs for free.
>   - *What stays in the driver*: weights (`getQuadRule(n, includeBoundary)`, per (n, boundary)
>     and stateless, WP-83), difference weights per origin level, and the positions of the new
>     nodes in the regular line. The library's index maps are still level-based and doubling-only.
>     So the positions come from comparing lines (as planned) or from count-based maps once A1
>     provides them.
>   - *"non-nested → flagged"*: the count rules are in the delta generators now (WP-91; they throw
>     `invalid_argument` for a non-nested pair). A count-based `isNested(n, m)` (A1) would give the
>     flag without comparing lists.
>   - *Weights*: sharing weight rows through the storage mechanism is a WP-90 follow-up ("later";
>     cf. WP-60), so the weights stay in the driver.
>   - *Cost*: the cheb1 rule (WP-83, Bluestein FFT) costs ≈ 4.8x CC at equal n, and rows of level
>     ≥ 15 are expensive. A table that computes each row once is worth more than a rebuild loop.
>   - *Below an offset ≥ 2*: equi / CC rules are inconsistent with the interpolant on inner-only
>     nodes until WP-84.
> - **Value store (nested)**: "the blocks are exactly the DSG's delta tensor grids" **still holds**.
>   Since WP-92 the DSG's delta nodes are the storage's delta lines too, so the layout test can
>   compare with `DeltasSparseGrid` views or with the lines directly.
> - **Result store (non-nested)**: since WP-93, `TensorGrid(lines, includeBoundary)` builds a
>   stand-alone tensor grid of index ℓ from storage lines without a `SparseGrid`. It holds its
>   lines, and copies outlive grids, which suits the non-nested path and the indicator points. There
>   is still no public operator on a single `TensorGrid`.
> - **Candidate heap**: unchanged.

`SparseGrid` / `NodeTable` (WP-18) are **not** made growable: the driver never needs a
`SparseGrid` while it runs. This avoids the stable-row / incremental `setStorage` work noted in
`results/WP-18/design-and-obsolete-code.md` and leaves the judged code untouched.

> **Update (WP-101, 2026-11-30)**: `NodeTable` and `setStorage` were removed (WP-92 / 99).
> - Grid nodes are now `misc::SGNodesHandler` slots per (dimension, level): spans into storage
>   lines that never move. For the nodes, growth is mostly solved: new levels add lines. The slot
>   array is re-laid out (views of the old layout dangle), so the handler is rebuilt from one
>   `getLines` batch per step, which is cheap.
> - What still makes an in-place growing grid invasive:
>   - the CT coefficients (`computeCTCoeffs`);
>   - the TG processing order (WP-77: an incremental merge into the counting-sort buckets);
>   - per-grid cross-call operator data (WP-73: invalidation by key or version);
>   - the immutable DSG indices (WP-49 lin-interp fibers, `DSGQuadIndex` / `CTCoeffTrie`).
>
> → "Not growable" **still holds**. The reason is no longer node storage but these structures.
> "Leaves the judged code untouched" still holds.

Zero-coefficient tensor grids: every index of O ∪ A has its increment (and block or result)
stored, so nothing has to be recomputed for the indicators; the hand-over drops zero
coefficients as today.

> **Update (WP-101, 2026-11-30)**: unchanged, but to make it precise: `SparseGrid` asks the
> instruction for `genReducedMIVecWithCoeffs()` (zeros dropped). `DeltasSparseGrid` asks for
> `genFullMIVecWithCoeffs()` (every MI of the closure, zeros included). The owning instruction
> serves both from O ∪ A without a closure or `computeCTCoeffs`.

### 3.3 API sketch

C++ (public, umbrella header; names are proposals):

```cpp
struct AdaptiveConfig {                       // plain data
  double tolerance = 0.0;                     // on the error estimate, relative to the first increment
  size_t maxEvaluations = SIZE_MAX;           // never overshot
  double maxSeconds = infinity;
  size_t maxIndices = SIZE_MAX;
  LvlType maxLevel = 30;                      // per dimension
  AdaptiveIndicator indicator = AdaptiveIndicator::Quadrature;       // | InterpolationSurplus | Custom
  bool profit = true;                         // indicator / work
  double workSafeguard = 1.0;                 // w of Gerstner-Griebel
  AdaptiveSelection selection = AdaptiveSelection::Verified;         // | Predicted
  double explorationShare = 0.1;              // Predicted only
  double bulkThreshold = 0.5;                 // theta
  size_t maxBulk = 64;
  size_t dimensionBuffer = 0;                 // 0 = explore all dimensions
  AdaptiveOutputNorm outputNorm = AdaptiveOutputNorm::MaxRelative;   // | Euclidean | Weighted
  bool reuseValues = true;                    // index store (nested nodes)
};

class AdaptiveCombination {
 public:
  // Domain, node families, growth and boundary offset come from the instruction; its index set
  // (if any) is the start set.
  AdaptiveCombination(const SGGenInstr& setup, const AdaptiveConfig& config);

  AdaptiveStatistics refine(const SourceFunc& f);        // until a stopping criterion holds
  AdaptiveStatistics refine(const VectorSourceFunc& f);
  bool step(const SourceFunc& f);                        // one round; false = finished
  bool step(const VectorSourceFunc& f);
  void setStepCallback(std::function<bool(const AdaptiveStatistics&)> callback);  // false = stop

  double quadrature() const;                             // current estimate (vector: span / DataVector)
  AdaptiveStatistics statistics() const;                 // evaluations, indices (old / active /
                                                         // predicted), error estimate, rounds,
                                                         // surprises, stop reason, times
  std::unique_ptr<SGGenInstr> genInstr() const;          // owns the set + coefficients
  // -> SparseGrid sg(*adaptive.genInstr()); DeltasSparseGrid dsg(*adaptive.genInstr());
  //    all operators as today
};
```

> **Update (WP-101, 2026-11-30)**, on the sketch (names are still proposals):
> - **Setup (WP-89)**: the grid-defining part of an instruction is now the base class
>   `SGCoreAttributes`: domain, families, growth, offset. It is bound in Python, and grids return
>   it through `getCoreAttributes()`. A constructor `AdaptiveCombination(const SGCoreAttributes&,
>   config[, start set])` separates the setup from the start set and also accepts
>   `grid.getCoreAttributes()`. The `SGGenInstr` overload can stay for "its index set is the start
>   set". **Open question for D4 / WP-65.** Related: hygiene O (`SGCoreAttributes::resize()` is
>   unused and can leave null families / growth functions) matters once a driver keeps a copy of
>   the attributes.
> - **Storage (WP-92)**: grids take `NodeStorage& = getGlobalNodeStorage()`. The driver should take
>   the same optional argument. Then handed-over grids from the same storage share the driver's
>   lines, and the "storage outlives the user" rule (CLAUDE.md §6) applies unchanged. **New
>   requirement.**
> - **`genInstr()` returning `std::unique_ptr<SGGenInstr>`**: SWIG has no typemap for it (CLAUDE.md
>   §7: `%extend` forwarders), so the Python line `pysgpp.SparseGrid(adaptive.genInstr())` needs a
>   forwarder. The alternative is to return the concrete owning class by value. **Open question
>   (WP-65 / 68).**
> - **Memory transparency (WP-73 / 82)**: the owner's rule for per-grid data is transparency and
>   one place to read the memory (`getCrossCallOperatorDataCacheBytes()`). By analogy,
>   `AdaptiveStatistics` should report the bytes of the value / result store, the rule table and
>   the set. **Proposal.**
> - **Options style (WP-73 / 82)**: every operator takes an options struct as its last, defaulted
>   argument, and the struct holds the defaults. `AdaptiveConfig` already follows that style.

- **No virtual call on a hot path**: the policies act once per multi-index (≈ 3 µs of
  bookkeeping), where an enum switch or one `std::function` call (custom indicator, callback) is
  free. The per-point loops are the two evaluation kernels (block evaluation, tensor-product
  weighted sum), templates over `ScalarValues` / `VectorValues` as in design T; plain
  `SourceFunc` stays branch-free (WP-25).
- **Generic instead of dispatch lists**: nested vs. non-nested, work, new nodes and difference
  weights are properties of the rule table, derived from the node lists.
- **Caching (design W)**: the driver takes `const SourceFunc&`, so a `CachedSourceFunc` works
  unchanged and shares its values with later operator calls (keys are the same domain points;
  the driver must map with `tools::mapToDomain`). The driver calls `finishOperatorCall()` once
  per round (persistent caches then lose at most one round).

  > **Update (WP-101, 2026-11-30)**: if the driver takes its domain nodes from the storage's domain
  > lines, they are the `tools::mapToDomain` images of the unit lines, bitwise the points of every
  > operator (WP-90 / 91 / 92). The mapping requirement is then met by construction. `finishOperatorCall()`
  > once per operator call is unchanged (CLAUDE.md §6). **Simpler.**
- **Hand-over**: an instruction class that owns the `LvlMIVec` and the coefficients
  (`genReducedMIVecWithCoeffs` returns them without closure / `computeCTCoeffs`; no reference to
  a caller-owned vector, unlike `MIVecSGGenInstr`).

  > **Update (WP-101, 2026-11-30)**: the reasons have shifted, but the class is **still needed**.
  > - **Lifetime (WP-89)**: grids no longer depend on the instruction or its `LvlMIVec` after
  >   construction. The reference gotcha now concerns only the instruction object.
  > - **Cost (still relevant)**: `MIVecSGGenInstr::gen*WithCoeffs` recomputes the closure and
  >   `computeCTCoeffs` (d = 100: 36.9 / 470 ms).
  > - **New requirement (WP-89)**: `SGGenInstr::operator==` is pure virtual, so the class must
  >   define equality (equal setup + equal index set; `MIVecSGGenInstr` compares closures). It must
  >   also implement all four `gen*MIVec*` methods (full for the DSG, reduced for the SG).

Python (pysgpp; same names):

```python
cfg = pysgpp.AdaptiveConfig(); cfg.tolerance = 1e-8; cfg.maxEvaluations = 100000
adaptive = pysgpp.AdaptiveCombination(genInstr, cfg)
while adaptive.step(f):                       # f: SourceFunc / VectorSourceFunc / cached
    print(adaptive.statistics().errorEstimate)
value = adaptive.quadrature()
sg = pysgpp.SparseGrid(adaptive.genInstr())   # then interpolate / quadrature as today
```

`step()` replaces a Python callback (no director, no GIL handling beyond the existing
`SourceFunc` one); `refine()` is bound too. Python callables stay serialized by the GIL, so the
gain there is the evaluation count.

### 3.4 Required changes to existing code

| Change | Where | Why |
|---|---|---|
| Nestedness and level-to-level index maps for any growth function | `NodeGenFunc::isNested`, `getNodeIdxMapBetweenLvls` (today: throw "Unknown level-to-grid-point-count function") | standard CC growth with `DeltasSparseGrid`; generic rule table |
| Standard CC growth `1, 3, 5, 9, …` as a library function | `level_to_grid_point_count_functions`, Python `%callback` | 5–48x lower error at d = 100; Python cannot define growth functions |
| Instruction that owns its index set and coefficients | `sparse_grid_generation_instructions/` | hand-over without recomputation and without the reference gotcha |
| Work-dependent parallel regions | new driver (and WP-48's small-call gate for the operators) | 16 threads slower than 1 for cheap integrands |
| Chebyshev 1st kind has no quadrature rule (`getQuadRule` throws) | unchanged; documented | cheb1 is interpolation-only: adaptive interpolation needs the non-nested path |
| Operators, `SparseGrid`, `DeltasSparseGrid`, `SourceFunc`, caches | **none** | the driver is separate |

> **Update (WP-101, 2026-11-30)**, by row:
> - **Nestedness / index maps**: the files moved. `NodeGenFunc::isNested` is now
>   `NodeFamily::isNested` in `node_families/` (WP-88). It is still level-based and doubling-only
>   and throws `not_implemented_exception` ("Unknown level-to-grid-point-count function"). Callers:
>   - `SGCoreAttributes::areNodesOfAllDimsNested()` (DSG);
>   - `getNodeIdxMapFromDeltaTGLvlToRegularLvl`, used by `tools/sparse_grid_generation/deltas_sparse_grid_generation.cpp`
>     and `DSGGlobalInterpIndex`.
>
>   New since WP-91: count-based delta generators with the nestedness rule built in (equi / CC:
>   (m + 1) | (n + 1); cheb1: (n, 0), (n, n)). → A1 becomes a count-based `isNested(n, m)` and
>   count-based index maps, applied to the counts of consecutive levels. That is generic for any
>   growth, without comparing node lists. **Still needed, simpler.**
> - **Standard CC growth**: still missing. The library has `linear` / `doubling` only; Python gets
>   them through `%callback` in `Functions.i`. **To clarify:**
>   - Library growth functions return the number of **inner** nodes; the two boundary nodes are
>     added at levels ≥ the boundary offset. The standard sequence 1, 3, 5, 9, … (total nodes) is
>     therefore inner 1, 1, 3, 7, 15, … **with offset 1**. Level 1 adds only the boundary nodes:
>     delta pair (n, n), supported since WP-91.
>   - With offset 0 the same function gives 3, 3, 5, 9, …, a duplicate level. The function is only
>     meaningful together with offset 1. Document that, or define the growth by total counts:
>     **open question for D7 / WP-63.**
>   - The header documents `doublingLvl2GPCntFunction` as 2^{ℓ−1} + 1 and `linearLvl2GPCntFunction`
>     as ℓ. The code returns 2^{ℓ+1} − 1 and ℓ + 1 inner nodes. A1 should fix these docs.
> - **Owning instruction**: still needed. New requirement: pure-virtual `operator==` (WP-89); see
>   §3.3.
> - **Work-dependent parallel regions**: "WP-48's small-call gate" was refuted and is not in the
>   tree (WP-48 accepted 2026-11-24 without it), so there is nothing to share. The driver brings its
>   own gate (§2.3 note). **Still needed.**
> - **cheb1 quadrature rule**: **obsolete.** WP-83 added the rules: Fejér 1 without boundary nodes,
>   the interpolatory rule with them (`getQuadRule(n, includeBoundary)`). cheb1 quadrature works in
>   `quadrature`, `textbookQuadrature` and Python. cheb1 stays non-nested, so adaptive cheb1
>   quadrature (now possible) and interpolation use the A4 result-store path; there is no DSG for
>   cheb1.
> - **"none" for operators / grids / caches**: still holds. WP-79 suggested a textbook variant that
>   returns per-TG values (indicators). It is not exposed and not needed with the driver's own
>   stores.
> - **Changes not in the table** (prerequisites, see §6 notes):
>   - WP-85: capture-and-rethrow for exceptions in OpenMP regions; the driver's batch region needs
>     the same helper.
>   - WP-94: `basisValues` on spans, for A5's surplus on nodes from storage lines.
>   - WP-84: equi / CC rules below an offset ≥ 2; only if the driver supports offsets ≥ 2.

## 4. Limits of this exploration

- The prototype covers quadrature with one shared 1D rule on [0, 1]^d; domains, per-dimension
  families and vector kernels were emulated or not exercised (vector: one scalar function per
  output). The interpolation indicators were measured in a NumPy model, not against the library.
- Test functions are smooth and (near-)product or ridge functions, where the product prediction
  is at its best; `inter` is the only adversarial case. Results for real models can differ.
- The lazy bookkeeping is unoptimized (allocations per prediction); its 3.2–4.7x thread scaling
  at d = 50 is limited by that serial part.
- Time-based stopping and work-gated parallelism are designed, not prototyped.

> **Update (WP-101, 2026-11-30)**:
> - The prototype takes every 1D rule from `getQuadRule(n)`, the rule with boundary nodes, also
>   for inner-only levels. At offsets 0 / 1 that only affects level 0 with offset 1 (a single
>   node, weight 1, exact), so the results stand. A driver must call `getQuadRule(n,
>   includeBoundary)` (WP-83); the one-argument overload no longer exists.
> - The library still has no work-gate prototype to reuse (WP-48's gate was refuted).
> - The interpolation indicators are still a NumPy model only. WP-79's `textbookInterpolate` is now
>   a readable library oracle for A5's surplus tests.
- `qo` probes each axis up to 12 levels, which is wasteful at offset 0 (its bad low-d rows).

## 5. Open decisions for the owner

| # | Decision | Options | Evidence | Recommendation |
|---|---|---|---|---|
| D1 | Default selection | (a) verified (GG) · (b) predicted (lazy) · (c) lazy with exploration share | lazy 0.19–0.84x of the evaluations; misses `inter` at d = 50 (error 0.22, estimate 2.2e-8); share 0.25 finds it at 2.8x GG's cost | (a) default, (c) as option with share 0.1; state the limitation in the docs |
| D2 | Default indicator weighting | (a) \|Δ\| / work · (b) \|Δ\| · (c) GG safeguard w < 1 | (a) vs. (b) 0.40–1.20; w = 0.999 on `inter`: 4–6x the evaluations of w = 1 at d = 10, 1e-4 not reached at d = 50 | (a); w as an option, default 1 |
| D3 | Value reuse | (a) index store · (b) only `CachedSourceFunc` · (c) none | (a) 9–73 ns per covered point, 8·m bytes per point; (b) + 170–480 ns per point, 8(d + m + 1) bytes; (c) 2.0–2.8x evaluations | (a) for nested nodes, switchable off (memory); caches keep working on top |
| D4 | Grid classes | (a) separate driver + hand-over · (b) growable `SparseGrid` / `NodeTable` · (c) user loop on today's classes | (c) 147–369 µs per index, rebuild 73.7 ms at d = 100; (b) touches judged code | (a) |
| D5 | Bulk marking default | θ and maxBulk | θ = 0.5, B = 64: 6.8–7.7x at 16 threads (1 µs), −1 … +12 % evaluations; θ = 0.1 up to +50 % | θ = 0.5, maxBulk = 4 × threads; θ = 1 gives the sequential algorithm |
| D6 | Dimension buffering | (a) not at all · (b) option, off by default · (c) on for large d | helps only below ≈ 4·d evaluations; wrong order → error 1.0 with estimate 8e-7 | (b), documented with the ordering caveat; recommend it together with the lazy selection |
| D7 | Standard CC growth + generic nestedness as a prerequisite WP | yes / later | 5–48x lower error at d = 100; today no DSG for custom growth | yes, first WP (small, useful without adaptivity) |
| D8 | Tolerance semantics | (a) raw estimate η ≤ tol · (b) safety factor (η ≤ tol / 10) · (c) no tolerance, budgets only | error ≤ tol in 71–100 % of the GG runs, worst 23·tol | (a) with the factor documented; η relative to the first increment per output |
| D9 | Interpolation indicator default | (a) surplus on new points / work · (b) quadrature indicator · (c) indicator points | within ≈ 5x; (a) best or near-best, no extra evaluations; (c) needed for non-nested nodes | (a) nested, (c) non-nested, (b) selectable |

> **Update (WP-101, 2026-11-30)**: the basis of each decision, checked against the WPs since
> 2026-11-17:
> - **D1 (selection)**: basis unchanged (algorithmic, prototype data). The recommendation holds.
> - **D2 (weighting)**: unchanged. The work is now counted from line sizes, not from the
>   `NodeTable`; that has no effect on the choice.
> - **D3 (value reuse)**: numbers unchanged (caching code unchanged, §2.3 note). Changed basis:
>   the blocks' nodes can be the storage's delta lines, bitwise the nodes of grids and operators.
>   So (a) with a `CachedSourceFunc` on top stays consistent (same keys). New: report the store's
>   bytes (§3.3 note). The recommendation holds.
> - **D4 (grid classes)**: **basis changed.**
>   - Option (b): its `NodeTable` part is gone (WP-92), and node growth is solved by the storage.
>     A growable `SparseGrid` would still touch the coefficients, the WP-77 order, the WP-73 cache,
>     the immutable DSG indices (WP-49) and the slot re-layout, all of it judged code.
>   - Option (c): its 73.7 ms rebuild was measured on old code, but its dominant part
>     (`computeCTCoeffs`) is unchanged. WP-89 makes (c) safer: grids are independent of the
>     caller's `LvlMIVec`. WP-93 lets tensor grids persist across steps.
>
>   (a) **still holds**; the rationale moved from node storage to coefficients, order and indices.
>   New sub-decision: the setup type (`SGCoreAttributes` vs. `SGGenInstr`) and the `NodeStorage`
>   parameter (§3.3).
> - **D5 (bulk)**: unchanged. The 6.8–7.7x were measured without a largest-first batch order
>   (WP-77 style), which can only help the load balance; not re-measured. The recommendation holds.
> - **D6 (buffering)**: unchanged.
> - **D7 (prerequisite WP)**: **basis changed.**
>   - A1 is simpler: WP-91's count-based generators already contain the nestedness rules; only the
>     level-based `isNested` / index maps remain.
>   - New open point: the growth function counts inner nodes, so standard CC growth works with
>     offset 1 only (§3.4 note).
>   - "Today no DSG for custom growth" still holds.
>
>   The recommendation holds (first WP, small).
> - **D8 (tolerance)**: semantics unchanged. If the driver adds up as WP-61 / 48 do (§3.1 note),
>   η and with it the stopping step are bitwise reproducible across thread counts. Decide with D8
>   whether that is a requirement.
> - **D9 (interpolation indicator)**: (a) still uses `InterpolationMethod::basisValues(pos, const
>   std::vector<double>&, …)`, so nodes from storage spans need a copy per call; WP-94 (spans) would
>   avoid it. Since WP-83, (b) is also available for cheb1 through the result store. The
>   recommendation holds; WP-94 is a performance prerequisite of A5, not a correctness one.

## 6. Implementation work packages

Feature WPs: each with tests first, an example, and feature benchmarks; the judged suite must
stay neutral (refcheck + `ab e2e` only where judged code is touched: A1). Order = dependency
order.

> **Update (WP-101, 2026-11-30)**: process changes since the plan:
> - **Tests (WP-35)**: tests pin golden values with a tolerance, not bit patterns. "Bitwise" is
>   shown by the `perf_reference` diff of snapshots.
> - **Benchmarks**:
>   - Judged refinement cases and a per-sample `NodeStorage` reset in the e2e harness are planned
>     as **WP-95**, owner-placed after the first usable release (63 → 64 → 65 → 68). Until then the
>     feature benchmarks live in the unprotected `perf_adaptive.cpp`.
>   - WP-76 asks for `expensive/adapt/...` cases (`perf::expensive<F, N, SHAPE>`, c1us / c100us,
>     `-ramp`) with evaluation counts per thread.
>   - Repeated constructions in one process find retained unit lines (WP-92 / 95), so 1-t
>     generation micro numbers are warm.
> - **Placement noise (WP-100)**: until WP-100 is decided, a ±3 % shift on `quad/dsg/` is
>   presumably LTO code placement. That matters for A1's neutrality check.

| WP | Scope | Files (new unless noted) | Tests | Benchmarks | Depends on | Risk |
|---|---|---|---|---|---|---|
| **A1** Generic nestedness + standard CC growth | `isNested` / index maps from node lists instead of a known-function list; `standardLvl2GPCntFunction` (name open) incl. Python constant | `functions/level_to_grid_point_count_functions/*`, `functions/node_generation_functions/**` (changed), `Functions.i` | DSG == SG results for the new growth; unchanged structure hashes for doubling / linear | `refcheck` + `ab e2e '^(quad\|interp\|interplin)/dsg/'` neutral; micro `gen` cases | – | low; touches DSG generation |
| **A2** Core structures | sparse index set + hash, incremental coefficients, hierarchical rule table, value / result store | `miscellaneous/adaptive/*`, `tools/adaptive/*` | coefficients == `computeCTCoeffs` on random admissible sequences (d = 1 … 50); new nodes == `genDeltaNodes`; store layout == DSG delta grids; offsets 0 / 1; non-unit domains (`mapToDomain` bitwise) | `micro/adaptive/{insert,neighbours,coeffs,delta}` vs. the rebuild numbers of §2.3 | A1 | medium: the kernel of everything |
| **A3** Quadrature driver, scalar | GG selection, profit, bulk marking, budgets / tolerance, statistics, `step` / `refine`, owning instruction, work-gated OpenMP | `operators/adaptive/*` (public), `sparse_grid_generation_instructions/*` (new class), umbrella header | estimate == `quadrature` on the handed-over SG / DSG; evaluation count == DSG points; budget never overshot; d = 1; isotropic == complete CT sets; thread-count independent set | feature e2e in a new unprotected `perf_adaptive.cpp`: Genz d = 10 / 50 / 100, N(ε) and wall time at 1 / 16 threads, cheap / 1 µs | A2 | medium |
| **A4** Non-nested nodes + vector values | result store path; kernels as templates over `ScalarValues` / `VectorValues`; output norms | A2 / A3 files (changed) | equidistant linear growth; vector output k == scalar run of k; norms | `perf_adaptive` vector and non-nested cases | A3 | low–medium |
| **A5** Interpolation target | surplus indicator on the new points (via `InterpolationMethod::basisValues`), indicator points for non-nested nodes (cheb1) | `tools/adaptive/*`, driver (changed) | surplus == difference of the library interpolants; validation-point errors against the NumPy model | error vs. points at fixed-seed validation points | A3 (A4 for cheb1) | medium: cost of the surplus evaluation |
| **A6** Python bindings + docs | `AdaptiveConfig`, `AdaptiveCombination` (`step`, `refine`, statistics, `genInstr`), example, `python-bindings.md`, `module-reference.md`, CLAUDE.md | `combigrid.i` (+ new `.i`), examples | Python checks as WP-50 (results == C++, exceptions, cached functions make 0 extra calls) | evaluation counts with Python callables | A3 (A4, A5 as available) | low |
| **B1** Predicted (lazy) selection (if D1 = option) | prediction, exploration share, surprise diagnostics, allocation-free bookkeeping | driver (changed) | product functions: prediction exact; `inter` found with the share; share = 1 ⇒ verified behaviour | N(ε) ratios of §2.1 as regression numbers | A3 | medium: robustness expectations |
| **B2** Dimension buffering (if D6 = option) | explored / activated dimensions | driver (changed) | equals SGMK's order on a reference case; d = 1000 smoke test | small-budget errors of §2.2 | A3 | low |
| **C1** Operators on stored values (optional) | `DeltasSparseGrid` operators reading the driver's value blocks instead of calling f (a surrogate that is never re-evaluated) | DSG operator overloads | results == operators with a cached function | interpolation at many points without function calls | A3, WP-49 state | medium: API |
| **C2** Resume / persistence (optional) | serialize the adaptive state; continue a run | `miscellaneous/adaptive/*` | round trip | – | A3 | low |

Suggested order: A1 → A2 → A3 → A6 (first usable release in C++ and Python) → A4 → A5 → B1 → B2
→ C1 / C2.

> **Update (WP-101, 2026-11-30)**, by row (A1–C2 = WP-63 … WP-72):
> - **A1 / WP-63**:
>   - *Files*: `functions/node_generation_functions/**` is now `node_families/**` (WP-88). Callers
>     of the level-based API: `grids/sparse_grid_core_attributes.cpp`
>     (`areNodesOfAllDimsNested`), `tools/sparse_grid_generation/deltas_sparse_grid_generation.cpp`,
>     `miscellaneous/data_contexts/deltas_sparse_grid_global_interpolation_index.cpp`. Python:
>     `Functions.i` (`%callback`). Tests: `tests/node_families/*`.
>   - *Scope*: count-based `isNested(n, m)` and index maps on WP-91's rules (simpler than "from node
>     lists"); the growth-function docs fix; the offset semantics of the standard growth (§3.4
>     note).
>   - *Tests*: also cover the boundary-only delta level (n, n) in the DSG.
>   - *"Unchanged structure hashes"*: = `grid_storage_pinning` (`pointHash`) + `perf_reference`
>     bitwise.
> - **A2 / WP-64**:
>   - *Rule table*: nodes and new nodes as `NodeStorage` lines (simpler). The test "new nodes ==
>     `genDeltaNodes`" becomes count-based (`genDeltaNodes*(n, m, …)` / delta lines, bitwise). "Non-unit
>     domains (`mapToDomain` bitwise)" comes with the storage's domain lines.
>   - *Dependency on A1*: weak now. With doubling growth, A2 works on today's API; A1 is needed for
>     other growths and for the non-nested flag.
>   - *Names*: `miscellaneous/adaptive/` and `tools/adaptive/` would sit next to the existing
>     adaptive *caching* (`miscellaneous/caching/adaptive/`, `misc::adaptive_caching`,
>     `CachePolicy::Adaptive`, `AdaptiveCacheMode`). A distinct word (e.g. `refinement`,
>     `dimension_adaptive`) avoids the ambiguity: **owner's naming decision.**
>   - *Stale artifacts*: the current tree has stale `.os` / `.lint` artifacts without sources in
>     `miscellaneous/refinement/` and `tools/refinement/`, and an empty `refinement/` directory.
>     They must not be resurrected (CLAUDE.md §6) and should be deleted before a session uses
>     these directory names.
> - **A3 / WP-65**: new requirements, listed in the §3.1 / §3.3 notes:
>   - the owning instruction with `operator==` and all four `gen*` methods;
>   - setup from `SGCoreAttributes` plus a `NodeStorage&` parameter;
>   - the driver's own work gate in `constants.hpp`;
>   - a largest-first batch order (WP-77 helpers);
>   - index-addressed slots + compensated combination: test the **estimate** bitwise at 1 / 2 / 3 /
>     16 t, not only the set;
>   - capture-and-rethrow (WP-85);
>   - `textbookQuadrature` as an extra oracle (WP-79);
>   - the `expensive/adapt/...` feature cases (WP-76).
>
>   Dependencies: 64 + WP-85 (or the helper is written here and WP-85 reuses it).
> - **A4 / WP-66**: cheb1 **quadrature** is now possible on the non-nested path (WP-83). Add it
>   to the tests (rule with / without boundary). `TensorGrid(lines, includeBoundary)` (WP-93) gives
>   per-index tensor grids without a `SparseGrid`.
> - **A5 / WP-67**: `basisValues` still takes `const std::vector<double>&`, so WP-94 (spans) should
>   come first (master's proposal: WP-94 / WP-09 before WP-67). WP-09 (multi-point API) is still a
>   proposal (rank 6) and stays optional for A5. Test oracle: `textbookInterpolate` (WP-79).
> - **A6 / WP-68**: SWIG forwarder for the `genInstr()` return type (no `unique_ptr` typemap);
>   optional `NodeStorage` (Python keeps it alive, as for grids). "Python checks as WP-50": the
>   WP-50 / 73 / 79 / 82 / 83 check scripts are stale (hygiene I / J / P), so write a fresh
>   script. Docs: besides CLAUDE.md §6 and "Known limitations", the refinement remarks in
>   `module-reference.md` (TG order "a refined grid is a new grid", DSG interpolations "per-MI
>   contributions are not formed", cross-call cache "nothing to invalidate").
> - **B1 / WP-69, B2 / WP-70**: no change in basis.
> - **C1 / WP-71**:
>   - WP-49 is accepted: lin-interp fibers exist for any closed set but are immutable. The
>     transposed transform would give I_ℓ f(x) per closure MI.
>   - The DSG interpolation indices live in the cross-call cache (WP-73, default on).
>   - WP-74 (rank 1, DSG lin-interp) changes the same code, so C1 should come after WP-74.
> - **C2 / WP-72**:
>   - Family identity is now the singleton pointer (ids removed, WP-88). Serializing a setup needs a
>     stable family name (`name()` / enum), decided with D4.
>   - New: `Lvl2GPCntFunc` is a plain function pointer, so growth functions need stable names too.
>
> Order: the master's pre-refinement proposal (PLAN.md, not yet decided) is WP-101 + WP-100 →
> D1–D9 → WP-85 (+ WP-84 if offsets ≥ 2, hygiene O) → 63 → 64 → 65 → 68, with WP-94 / WP-09
> before WP-67. It fits these notes. WP-84 is needed only if the driver accepts offsets ≥ 2: the
> plan's own setups use 0 / 1, and standard CC growth needs offset 1.

## 7. Impact on the judged suite and on PLAN.md

- Judged suite: unchanged by A2–C2 (new code paths only). A1 changes DSG generation helpers: a
  neutrality check is part of it. The suite has no adaptive case; feature benchmarks live in an
  unprotected file, as for caching and vector values.
- WP-49, WP-21, WP-51, WP-57, WP-60 (DSG internals): independent; C1 should follow WP-49 because
  it reads the same DSG operator data.
- WP-48 (small-call work gate) and the driver's work-gated regions solve the same problem: share
  the threshold logic.
- WP-09 (multi-point interpolation): A5's surplus evaluates one tensor grid at many points — the
  same kernel shape; if WP-09 is accepted first, A5 uses it.
- WP-31 (`isMIVecDownwardsClosed` in O(n·d)): not needed by the driver (admissible insertion
  keeps the set closed).
- WP-34 (Python GIL contention): bulk marking makes it more visible (many threads wait for the
  GIL); the adaptive driver should evaluate Python callables serially.
- WP-42 (non-myopic adaptive caching): an adaptive run is the "values are reused later" case;
  the index store makes the cache unnecessary inside the driver.
- WP-18 follow-up "growable `NodeTable`": not needed with design D4 (a).
- CLAUDE.md §6 "Not implemented: dimension-adaptive refinement" and module-reference "Known
  limitations": updated by A3 / A6.

> **Update (WP-101, 2026-11-30)**, by bullet:
> - **Judged suite**: still unchanged by A2–C2. Judged refinement cases + the per-sample
>   `NodeStorage` reset are planned as WP-95 (owner, after the first release).
> - **WP-49 / 21 / 51 / 57 / 60**: WP-49 is accepted (2026-11-17, §6 note C1). WP-21 / 51 / 57 /
>   60 are still independent. WP-60 (DSG weight rows by unit line) is related to the rule table's
>   weights, a later shared weight mechanism. New: WP-74 changes the code that C1 reads.
> - **WP-48**: accepted 2026-11-24 **without** the small-call gate (refuted). There is no threshold
>   logic to share (**obsolete**). The driver's gate is its own.
> - **WP-09**: still a proposal (rank 6). The more direct prerequisite of A5 is now WP-94.
> - **WP-31, WP-34, WP-42**: unchanged (ready rank 9, planned rank 15, planned rank 18).
> - **WP-18 "growable `NodeTable`"**: **obsolete**. The `NodeTable` was removed by WP-92; lines
>   never move.
> - **CLAUDE.md / module-reference**: still "not implemented". A6 also updates the refinement
>   remarks in `module-reference.md` (§6 note A6).
> - **New interactions since the plan**:
>   - WP-73 / 82: handed-over grids start with an empty cross-call cache (nothing to invalidate).
>     The DSG quadrature cache is on by default, so every live handed-over DSG keeps its index (cc
>     d2 L20: 64 MiB). A user loop over steps should drop old grids or pass
>     `{.useCrossCallOperatorDataCache = false}`.
>   - WP-77: every handed-over grid computes its TG order in O(nTG).
>   - WP-61 / 48: bitwise reproducibility as the library standard (§3.1 note).
>   - WP-79: textbook oracles.
>   - WP-83 / 84: cheb1 quadrature; offsets ≥ 2.
>   - WP-85: exceptions.
>   - WP-94: spans.
>   - WP-97: per-construction cost of small grids on shifted domains (relevant to user loops of
>     the (c) kind, not to the driver).
>   - WP-100: ±3 % placement noise on `quad/dsg/`.
