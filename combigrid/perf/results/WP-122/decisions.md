# WP-122 — owner decisions (in-session, 2026-12-12)

Public-API items of the refinement, asked in the session (AskUserQuestion), answers verbatim in substance:

| # | Item | Options presented | Owner's answer |
|---|---|---|---|
| 1 | `DimAdaptRefContext` form | trimmed class (forwarders removed) · plain struct (public fields, tensor-grid getters as members) · keep | Owner asked first: "Should the context be exposed to Python?" Session: no — owner decision 2026-11-30 (WP-102 D2 answer 5): user-defined indicators are C++ only, Python gets the built-in indicators; the context stays opaque in `combigrid.i`. Then: **plain struct** |
| 2 | `DimAdaptRefStatistics::reconstructionSeconds` (now: state preparation) | rename `preparationSeconds` · drop · keep | **rename** (`preparationSeconds`) |
| 3 | `DimAdaptRefStatistics::initialBatchSize` | keep · drop | **keep** |
| 4 | `MIView` → `std::span` in the refinement API | no change now (module-wide decision with WP-107) · spans in the refinement-facing accessors only | **no change now** |

## Owner question during the session (open)

Owner: "What is the reason that the constructor of DimAdaptRefEngine now takes the attributes of a
SparseGridBase individually rather than taking the full SparseGridBase directly?"

Session's answer: (1) the engine now writes the grid's node handler and point counts (the
hand-over that removes the duplicated node / point-count work); a `const SparseGridBase&` cannot
give that, a mutable one would need public mutable accessors or friendship — the protected
`getNodeHandler()` / `getTGGPCnts()` keep it to `SparseGrid::refine`; (2) grid-type independence:
a `DeltasSparseGrid` (WP-109) has delta nodes / delta point counts and must pass a fresh regular
handler and no counts — the same engine without a grid-type branch; (3) tests / micro cases run the
engine on a copied closure: a grid parameter would mix the grid's attributes with a foreign
closure; (4) the prompt's item ("the engine needs `const SparseGridBase&` only for core attributes
+ node storage → pass those"). Cost: 6 instead of 4 parameters; inconsistent arguments are caught
by debug asserts (dimensionality, regular handler, counts prefix). Alternatives offered: a small
internal state struct (closure, nodes, point counts), or the grid for the read-only parts. Kept as
is unless the owner prefers an alternative (no answer during the session).

## Point counts and overflow (owner, 2026-12-13)

Owner questioned the saturating overflow handling of the grid's kept point counts ("overkill? the
program would break anyway"). Session: right for the grid's existing tensor grids (≥ 2^64 points:
unusable anyway); the engine's saturating candidate counts protect the `maxEvaluations` budget and
stay. Owner asked for the cost of plain saturation and for broader benchmarks; the study
(`sat-study-*`, `e2e-sat.md`, `e2e-gen-v6.md`, `e2e-gen-v8.md`, `variants/`) showed that keeping the
counts in the grid at all costs DSG generation at 16 threads 1.2–1.3x (+2–3 ms, first touch of the
following allocations) and +8 B per tensor grid (4 MEM+), for +7–10 % on `refine_steps10`.
Options: v6 (grid keeps counts, bound or saturation) · v8 (no counts in the grid; engine computes
them in O(nnz) as before WP-122; node hand-over kept). **Owner: finish the WP with v8.**
