# WP-101 — Refresh of the WP-62 plan (dimension-adaptive refinement): notes only

Status: PROPOSED · Date: 2026-11-30 · Base commit: 875f5cb81 (+ the master's staged `PLAN.md` / `STATUS.md` WP-101 entries)
Recommendation: accept. The plan is current again as a decision basis. No recommendation of the plan has to flip. D4 and D7 keep their recommendations, but their rationale changed. D8 / D3 gain new sub-points, and the WP table needs several changes (see the proposals below).
Machine: n.a. (documentation only; no measurement)

## Change
- `combigrid/perf/results/WP-62/plan.md`: **+417 lines, 0 removed**. `git diff` has no `-` line, and every added line is a blockquote or blank. Added: one header block at the top (what was checked, against which commit, how the notes are marked) and 20 dated notes `> **Update (WP-101, 2026-11-30)**: …`. Each note sits after the statement, table or code block it refers to and names the row where needed.
- Checked against HEAD 875f5cb81:
  - accepted WPs since the plan: 49, 76, 73, 82, 79, 83, 61, 48, 35, 77, 88, 89, 90, 91, 92, 99, 93;
  - planned WPs that touch it: 84, 85, 94, 95, 97, 100;
  - code / `CLAUDE.md` / `module-reference.md` where a note needed a fact.
- Prototypes: a compile check only (`g++ -fsyntax-only`, see below). Not updated.
- Files: `results/WP-62/plan.md` (notes), this summary. Nothing else; no source change.

## Gain vs. cost
- Gain: decision basis for D1–D9 and the WP-63 … 72 prompts. Memory / API / functionality: none.

## Notes per plan section
- **Top**: refresh block.
- **§1**:
  - Item 1: the 1D rule table's nodes now come from `NodeStorage` (simpler).
  - Item 5, gaps: nestedness is still open but simpler (WP-91 count rules); standard CC growth is still missing; there is no operator work gate to share (WP-48's gate was refuted). New gaps: WP-85, WP-94, WP-84.
- **§2**:
  - The prototypes **no longer build**: `adaptive_proto.hpp` / `run_quad.cpp` use the WP-88 names and the removed `getQuadRule(n)`; `bench_structures.cpp` uses the WP-88 names. In a scratch copy, the renames + `getQuadRule(n, boundary)` were enough to compile; not linked or run.
  - Validation: the operators are now ordered, compensated and bitwise thread-count independent (WP-61 / 48). Textbook oracles exist (WP-79).
  - "Further results": cheb1 quadrature is now possible on the non-nested path (WP-83).
- **§2.3**:
  - The rebuild rows were measured on changed code: WP-77 TG order, WP-92 storage instead of `NodeTable`, domain lines re-created per construction.
  - `computeCTCoeffs` / closure are unchanged, so the dominant d = 100 share and the conclusion still hold.
  - The per-candidate API loop was measured on the old API. The `CachedSourceFunc` row still holds.
  - Threads: the driver's gate is still its own.
- **§3.1**:
  - New requirements for batch evaluation: largest-first order (WP-77), index-addressed slots + compensated sum (reproducible estimate / η / stopping), capture-and-rethrow (WP-85).
  - Work counts: from line keys, no node table.
- **§3.2**:
  - Per row: the rule table's nodes / new nodes are storage lines (bitwise grid nodes, `mapToDomain` domain lines). What stays in the driver: weights via `getQuadRule(n, includeBoundary)`, difference weights, positions.
  - The value store equals the DSG delta lines. The result store can use `TensorGrid(lines, …)` (WP-93).
  - The "not growable" paragraph: `NodeTable` / `setStorage` are gone. Non-growability now rests on the coefficients, the WP-77 order, the WP-73 cache and the immutable DSG indices.
  - Zero coefficients: SG reduced / DSG full instruction calls.
- **§3.3**: setup from `SGCoreAttributes` (WP-89); a `NodeStorage&` parameter; a SWIG forwarder for the `unique_ptr` `genInstr()`; store bytes in the statistics (WP-73 transparency); domain lines meet design W; the owning instruction is still needed (cost) and must define `operator==` + all four `gen*`.
- **§3.4**:
  - Rows: nestedness (files moved, callers listed, count-based A1); standard CC growth (meaning of the growth function: inner counts + offset 1; docs bug); owning instruction; work gate (nothing to share); **cheb1 quadrature row obsolete** (WP-83); "none" still holds.
  - New prerequisites: WP-85 / 94 / 84.
- **§4**: the prototype's 1D rules are unaffected at offsets 0 / 1; no gate prototype exists; `textbookInterpolate` can serve as the oracle for A5.
- **§5**: D1–D9, see below.
- **§6**:
  - Process notes: WP-35 tests, WP-95 / 76 benchmarks, WP-100 placement noise.
  - Per-row notes A1–C2 and the order: the master's proposed order fits; WP-84 only for offsets ≥ 2.
- **§7**: per bullet. WP-48 sharing and the WP-18 growable `NodeTable` are **obsolete**; WP-09 is less central (WP-94 is the more direct prerequisite). New interactions: WP-73 / 82 (every live DSG keeps its index), 77, 61 / 48, 79, 83 / 84, 85, 94, 97, 100.

## Decisions D1–D9: basis changed?
- **D1, D2, D6**: no.
- **D3**: numbers unchanged. The blocks can use storage delta lines (same keys as later cached operator calls). New: report the store's bytes.
- **D4**: **yes.**
  - (b) lost its `NodeTable` argument (nodes now grow without cost). It still touches the coefficients, the WP-77 order, the WP-73 cache and the WP-49 indices.
  - (c) is safer since WP-89 but still dominated by `computeCTCoeffs`.
  - (a) holds. New sub-decision: setup type (`SGCoreAttributes` vs. `SGGenInstr`) + `NodeStorage` parameter + Python return type of `genInstr()`.
- **D5**: unchanged; the largest-first batch order can only help (not re-measured).
- **D7**: **yes.** A1 is simpler (count rules exist, WP-91). Open: standard CC growth counts inner nodes, so it is only meaningful with offset 1 (offset 0 duplicates a level). Document it, or define growth by total counts.
- **D8**: semantics unchanged. New: decide whether a bitwise thread-count-independent η / stopping (WP-61 / 48 style) is required.
- **D9**: (a) needs vector copies of storage spans until WP-94. (b) is now also available for cheb1 (WP-83).

## Proposals for the master
WP-63 … 72 table:
- **WP-63 (A1)**:
  - *Files*: `node_families/**` (not `functions/node_generation_functions/**`), `grids/sparse_grid_core_attributes.cpp`, `tools/sparse_grid_generation/deltas_sparse_grid_generation.cpp`, `miscellaneous/data_contexts/deltas_sparse_grid_global_interpolation_index.cpp`, `Functions.i`, `tests/node_families/*`.
  - *Scope*: + count-based `isNested(n, m)` / index maps on WP-91's rules; + offset semantics of the new growth (D7); + the growth-function doc fix.
  - *Tests*: + the boundary-only delta level (n, n) in a DSG.
- **WP-64 (A2)**: nodes from `NodeStorage` lines; tests via `genDeltaNodes*(n, m, …)` / delta lines. Dependency on 63 is weak (doubling works today), so 64 could start in parallel. Directory / type names: avoid the "adaptive" clash with adaptive caching (owner).
- **WP-65 (A3)**:
  - *Scope*: + owning instruction with `operator==`, own gate constant, WP-77 batch order, compensated combination, capture-and-rethrow, `NodeStorage&` / `SGCoreAttributes` setup.
  - *Tests*: + bitwise estimate at 1 / 2 / 3 / 16 t; + `textbookQuadrature` oracle.
  - *Benchmarks*: + `expensive/adapt/...` (WP-76).
  - *Depends on*: + WP-85.
- **WP-66 (A4)**: + cheb1 quadrature cases.
- **WP-67 (A5)**: *Depends on*: + WP-94 (recommended); WP-09 optional.
- **WP-68 (A6)**: + SWIG forwarder for `genInstr()`, a fresh Python check script (the old ones are stale: hygiene I / J / P), and the refinement remarks in `module-reference.md`.
- **WP-71 (C1)**: *Depends on*: + WP-74.
- **WP-72 (C2)**: + stable names for node families **and** growth functions.

Prerequisite WPs:
- **WP-85** before WP-65: the driver's batch region evaluates user functions; share one helper.
- **WP-94** before WP-67: spans for `basisValues`.
- **WP-84**: only if the driver accepts offsets ≥ 2 (standard CC growth needs offset 1).
- **Hygiene O** before WP-65: `SGCoreAttributes::resize()` and null families, if the driver keeps a copy of the attributes.
- **WP-100**: before WP-63's DSG neutrality A/B, or read ±3 % on `quad/dsg/` as code placement.
- **WP-95**: stays after 65 / 68.

## Tests
- Pinning / new tests: n.a. (no source change). Results: debug / normal / ASan n.a.
- `perf.py verify` ✓ at start and end.

## Attempts not kept
- Proto compile check in a scratch copy (renames + `getQuadRule(n, boundary)`): compiles. Not kept (prototypes are not updated, per the prompt).

## Profile shift / follow-ups
- **Docs bug**: `level_to_grid_point_count_functions.hpp` documents doubling as 2^{ℓ−1} + 1 ("the standard nested Clenshaw–Curtis growth rule") and linear as ℓ. The code returns 2^{ℓ+1} − 1 and ℓ + 1 **inner** nodes. "Standard" also clashes with the plan's "standard CC growth" 1, 3, 5, 9. → WP-63 or hygiene.
- **Stale docs**: CLAUDE.md §6 says the default of `getQuadRule(n, includeBoundary)` "returns `getQuadRule(n)`". Since WP-88 the one-argument overload is commented out in `node_family.hpp` and the two-argument one is pure virtual. Equi / CC ignore `includeBoundary` (`// TODO`, = WP-84). → owner docs (hygiene E) and the commented-out code → hygiene.
- `NodeFamily::isNested` / `getNodeIdxMap*` still carry "TODO: Document" → WP-63.
- **Stale build artifacts**: `.os` / `.lint` files without sources in `src/…/miscellaneous/refinement/` and `src/…/tools/refinement/`, plus an empty `src/…/refinement/` directory, are in the working tree (untracked). They must not be resurrected (CLAUDE.md §6); delete them before an implementation session uses these names (owner).
- **Naming**: "adaptive" is taken by the adaptive cache (`CachePolicy::Adaptive`, `misc::adaptive_caching`, `miscellaneous/caching/adaptive/`). Proposal: name the refinement types / directories distinctly; owner decision before WP-64.
- Prototype rebuild for repeated timings: renames + `getQuadRule(n, boundary)` (see plan §2 note); timings would then include the later library changes.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`; note that `results/WP-62/plan.md` is tracked, so `git checkout -- combigrid/perf/results/WP-62/plan.md` removes the notes; add `--keep combigrid/perf/PLAN.md --keep combigrid/perf/STATUS.md` to keep the master's staged edits)
