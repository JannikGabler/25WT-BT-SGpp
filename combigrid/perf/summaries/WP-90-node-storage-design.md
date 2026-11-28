# WP-90 — `NodeStorage`: analysis + architecture design (with the owner) + implementation plan

Status: PROPOSED · Date: 2026-11-28 · Base commit: 624acb583
Recommendation: accept the design and plan; three implementation WPs (WP-91 storage core → WP-92 grids + consumers, `NodeTable` removed → WP-93 `TensorGrid` on line handles), all before WP-74. No library source was changed.
Machine: `perf.py calibrate` / `envcheck` not run (no judged measurement; the prototype timings below are exploratory, in-tree library build, 16 threads)

## Change
- Analysis only: inventory of every node producer, storage and consumer ([inventory](../results/WP-90/inventory.md)); architecture approved by the owner in-session ([design](../results/WP-90/design.md), answers quoted in §9); implementation plan ([plan](../results/WP-90/plan.md)).
- Design in one paragraph: lines keyed by `(NodeFamily*, nInner, nInnerCoarser, interval)` (no levels / dimensions; `nInnerCoarser > 0` = delta line); one allocation per line, always incl. the boundary nodes, users take the full line or the inner sub-span; domain lines are `mapToDomain` copies, the [0, 1] key returns the unit line (subsumes WP-58); users (grids, `TensorGrid`s, operator data) hold `shared_ptr` handles, views raw pointers; storage keeps `{weak, retained}` per key; unit lines retained iff `nStored ≤ min{max{K, S_f}, R}` (K = 4096, R = 2^20, built-in S_f = 0), domain lines never retained; `clear()` drops only the storage's references; never-destroyed global instance + optional custom storage per grid (`NodeStorage&`, grid keeps a pointer).
- Prototypes in `results/WP-90/proto/`: `node_layout_check.cpp` (bitwise node facts), `node_storage_proto.hpp` + driver (storage core, stress, TSan, timings).
- Files: only new files under `combigrid/perf/results/WP-90/` and this summary. Tracked files changed: none (`PLAN.md` / `STATUS.md` / `HISTORY.md` carry the master's uncommitted WP-90 entries from before the session).

## Gain vs. cost
- Gain: architecture (one shared lazy node store, no per-grid tables, lines that never move — a base for the refinement). Estimated effects: memory −32 MiB on both `quad/sg/*/b0/d2/L20` (domain copy on [0, 1]; ≈ −9 % RSS equi, −4 % cc), −1 MiB `quad/dsg/equi-exp/b0/d3/L16`, −0.5 MiB sg cc d3 L14, < 0.1 MiB elsewhere, interp cases (shifted domains) unchanged; generation −4 … −7 ms on sg d2 L20, neutral elsewhere; operators neutral by construction.
- Memory: judged suite unchanged (no code change).
- API / functionality: none made. Agreed for the implementation: new public `NodeLineKey` / `NodeLine` / `NodeStorage` / `getGlobalNodeStorage()`; `NodeFamily` delta generators by counts + `getSuggestedKeepThreshold()`; grid accessors `getUnitNodes` / `getDomainNodes` / `nNodes` / `maxLvl` / `getNodeStorage` replace the node-table getters; `NodeTable` removed; `TensorGrid` on line handles without raw-node constructors, `getNodesPerDim()` by value; grid constructors take an optional storage.
- Maintainability / readability: removes `NodeTable`, its generation, `DSGGlobalInterpIndex`'s own node generation (D5) and dead code; adds a small concurrent storage (≈ 300 lines in the prototype) whose deadlock rule is documented.

## Tests
- Pinning tests: n.a. (no source change); the plan lists the pinning / new tests per WP.
- Prototype checks: bitwise node layout — boundary line inner part == `genNodesWithoutBoundary`, delta == regular at even positions (built-ins with doubling growth only; not relied on by the design), delta+boundary inner == delta, `mapToDomain(x, 0, 1) == x`: 12.6 M nodes, 3 families, levels 0–20, 0 mismatches (`proto/node_layout_check.txt`). Storage stress (16 threads, random overlapping batches, holds / releases, concurrent `clear()` and threshold changes, failure path): 50 / 50 optimized runs (207 k acquisitions each) and 3 / 3 TSan runs (104 k each) clean, 0 mismatches (`proto/stress.txt`).
- Results: debug / normal / ASan n.a. · `perf.py verify` ✓ (start of the measurements and end).

## Reference check
- `perf.py refcheck`: not run — no code of the judged suite changed.

## Benchmarks
- None judged. Prototype (exploratory, `proto/bench.txt`): batch of 14 existing lines 5.0 µs (≈ 0.36 µs per line, < 0.02 ms per high-d grid construction); cold cc d2 L20 unit lines 50.7–51.8 ms vs. a plain parallel loop over the same generators 47.9–50.4 ms (+1.3–3.7 ms, 3–7 %; whichever loop runs first in a process pays ≈ 15 ms allocator growth).

## Attempts not kept
- Prototype v1 deadlocked (stress test hung at 5 % CPU): the generation of a domain line looked its unit line up in the storage again; after a concurrent `clear()` had removed the entry, two threads waited inside their own generation for lines the other had created. Fixed by the rule "generation never queries the storage or waits; wait only after the own lines" (domain lines mapped from phase-1 handles) and by `clear()` keeping in-use entries findable → v2 clean (above). The rule is part of the design.
- Rejected design options (owner): delta lines keyed by level (not level-free); delta lines derived generically by set difference (2× generation for delta lines); `TensorGrid` unchanged or with custom nodes; `shared_ptr<NodeStorage>` per grid; domain lines under the retention formula (unbounded key space).

## Profile shift / follow-ups
- WP-58 → merged into WP-92 (close). Hygiene D5 → done by WP-92. WP-60 → key by (line, boundary choice). WP-74 → after WP-93 (may read storage lines instead of copying). WP-80 → after WP-92. WP-63 (A1) → builds on WP-91's count-based delta API.
- `InterpolationMethod::basisValues` takes `const std::vector<double>&`: SG global interpolation copies the nodes of every TG and dimension into a vector per call (`fillBasisValues`); a span signature removes it (public interface; possible perf WP).
- Weight storage on the same mechanism (with WP-60 / WP-62's rule table), later.
- Limit of the shared boundary / inner line: families whose endpoint set ≠ inner set ∪ {0, 1} (Leja from the endpoints, Gauss–Lobatto) need a per-family key flag when added.
- Hygiene: `node_families/node_family.{hpp,cpp}` lack the copyright banner; `extensive_sparse_grid*` and `fast_quadrature.cpp` are commented-out dead code (WP-92 deletes them).
- Feedback: the e2e harness re-creates the grid per sample in one process, so a retaining storage makes later samples' generation "warm" — negligible for the current cases (< 0.1 ms), but any future retained/expensive family would make the generation metric optimistic; a per-sample `clear()` would need a protected-file change (owner).

## Revert
Nothing to revert in the source tree (`results/WP-90/` and this summary only).
