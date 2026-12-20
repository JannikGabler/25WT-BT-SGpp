# WP-07: owner decisions

Agreed before the session (2026-12-18 / 19): see the WP prompt and `summaries/WP-07-generic-weights-cache.md`.

## Interface checkpoint (2026-12-20)

Options and numbers: `interface-options.md`.

| # | question | recommendation | decision |
|---|---|---|---|
| 1 | interface | round 1: `prepareFor` on `InterpolationMethod` | no: caching inside `BarycentricFormula`, no general concept of interpolation methods, invisible whether weights are computed or cached; an API change is acceptable |
| 1b | how the formula learns its node set (round 2) | from the node family: `getInterpolationMethod(nNodes, includeBoundary)` returns `std::shared_ptr<const InterpolationMethod>`; `InterpolationMethod` unchanged | as recommended |
| 1c | today's `getInterpolationMethod(nNodes)` | replace it (as `getQuadRule`) | as recommended: breaking for custom node families |
| 2 | visibility | internal | **public C++ getter** (umbrella header; clear, counts, memory), not bound in Python |
| 3 | retention | keep all, no setting | **adjustable threshold** as `NodeCache`, default keep all until `clear()` |
| 4 | key | embed `NodeLineKey` | **three own fields**: family, inner count, boundary choice |

Consequences: the weights are generated from the family's own nodes (`NodeFamily::genNodes`, bitwise the nodes of the line),
not from nodes passed by the caller; WP-138's fix has to change two keys. Entries: every n >= 3 (a hit is cheaper than
computing 3 weights).
