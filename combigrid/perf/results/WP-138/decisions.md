# WP-138: the owner's decisions (2026-12-20)

| # | question | decision |
|---|---|---|
| 1 | Three separate concepts (node families, quadrature rules, interpolation methods)? | **yes**; a code overview of the internals was requested before agreeing on them (`code-overview.md`; agreed in the third round) |
| 2 | Drop the global barycentric weight cache (WP-07)? | **yes, if nothing speaks against it**; condition: the design must allow weight caches later (e.g. quadrature rules with very expensive weights). Result: nothing blocking found, see `code-overview.md` |
| 3 | Choose a rule / method per operator call, independent of the family (default: the family's)? | **yes** |
| 4 | Custom additions from Python? | **no**: Python is for new users and the built-in high-level concepts; everything advanced needs C++. Growth functions with parameters (C++): **desirable, depending on effort and complexity** -> proposal: value class, see `code-overview.md` |
| 5 | Fix the cc interpolation without boundary nodes first, as an own small WP? | **yes** |

Requirements added by the owner: the module is extensible (future and user-specific additions) and modular (P8, P9).

Owner's note on nestedness: node families and growth functions may be combined in unusual ways, and nested nodes grow in different ways.
-> the design must not assume particular growths (nestedness decided from the nodes by default, see `code-overview.md`).

Third round (2026-12-20): `NodeSet` and the wrapping idea for weight caches: **agreed**. Both nestedness limits: **accepted**. Split into 139a / b / c:
**agreed**, plus a final WP (139d) that reviews the complete module for simplifications. 
Growth functions: first functions without a hierarchy, then **revised by the owner: class hierarchy like the other concepts, renamed to
"growth function"** (consistency, comparison, documentation). Session agrees: the shared handle makes a special holder class unnecessary.

**Final: the owner agreed to `plan.md` as a whole, incl. this change (2026-12-20).**
