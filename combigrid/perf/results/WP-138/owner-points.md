# WP-138: the owner's points (2026-12-20) and how each was resolved

Guiding sentence (owner): the re-design should **lighten things up** (for the users, for the calling code, for the concepts' own code).

Background (owner): node families, interpolation methods and quadrature rules are global singletons used through pointers (raw ones
only until WP-07, also `std::shared_ptr` since). Reason: the concepts are polymorphic, so instances cannot be stored as plain
variables; singletons are small, fast, and a small number of instances was enough at that time. The code grew on top of it.

| # | point | kind | resolution |
|---|---|---|---|
| P1 | Inconsistent: pointer / singleton concept itself; mix of raw pointers and `std::shared_ptr` | concern | agreed: one handle template for all three concepts |
| P2 | Inconsistent: `NodeFamily::getQuadRule()` and `getInterpolationMethod()` have different signatures and behave differently | concern | agreed: both getters without arguments, valid for all node sets |
| P3 | The barycentric formula holds weights since WP-07; its caching was built on an architecture not designed for it | concern | agreed: weights are an argument, formula stateless, global cache removed; later caches = wrappers |
| P4 | `getQuadRule()` / `getInterpolationMethod()` take the number of nodes but could do without it | idea | agreed: no count |
| P5 | `misc::InterpMethodTable` (new in WP-07) is extra machinery | concern | agreed: one weight table for both operators |
| P6 | The case distinctions in `getQuadRule()` / `getInterpolationMethod()` could move into an own method / rule that makes the distinction | idea | agreed: distinction inside the rule / method class |
| P7 | Readability for users: pointers to singletons are not hard, but direct objects would be much better (problem: polymorphism) | concern / idea | agreed: plain objects |
| P8 | The module should be **extensible** for future and user-specific, custom additions (added after draft 1) | requirement | draft 2: rule and method stay own concepts, combinable with any family; nestedness by counts becomes a required part (agreed) |
| P9 | The module should be **modular** (added after draft 1) | requirement | draft 2: the family knows nodes and its default rule / method, no formulas; the table knows neither (agreed) |

Owner (during the analysis): past choices, explicit or implicit, may be questioned; ask how fixed a given one is.
