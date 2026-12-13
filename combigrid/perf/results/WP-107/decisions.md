# WP-107 — owner decisions (in-session, 2026-12-13)

## D1 Umbrella header: context and batch

Question (owner TODO `sgpp_combigrid.hpp:81`): may `dim_adapt_ref_context.hpp` and
`dim_adapt_ref_batch.hpp` leave the umbrella header? C++ users still get both through
`dim_adapt_ref_indicator.hpp`; Python keeps the context opaque (D2 11-30).

Options: remove both (recommended) · keep them, drop the TODO only.

**Owner: remove both.**

## D2 Coefficient strategies in Python

Question: bind `CTCoeffStrategy` / `RegularCTCoeffStrategy` and `SGCoreAttributes::get/setCTCoeffStrategy`
with the closure types, or keep them C++ only?

Options: keep C++ only (recommended: one built-in strategy = the default, no Python subclassing) ·
bind the built-in one (`RegularCTCoeffStrategy`, set/get, closure constructors with a strategy argument,
copies via `clone`).

**Owner: bind the built-in one.**

## D3 `MIView` vs `std::span` (module-wide)

Question (owner 12-12: decide here): MI parameters of the closure / engine take
`std::span<const LvlType>`, returned views are `LvlMIView`. Python is unaffected either way.

Options: no change now (recommended; rule recorded in the module reference) · `std::span` everywhere
(own WP) · `MIView` parameters too (own WP).

**Owner: no change now.**

## D4 Python callables that raise

Question: the binding recorded the Python exception and returned NaN for this and every later
evaluation (re-raised after the call). During `refine`, `DimAdaptRefQuadGainIndicator` would keep those
NaN quadratures (indicator unusable afterwards). Proposal: after recording, the binding throws a C++
exception (the operators and `refine` handle throwing source functions since WP-85 / WP-106) and the
handlers re-raise the original Python exception.

Options: throw after recording (recommended) · keep NaN, `refine` handler clears the indicator.

**Owner: throw after recording.**

## D5 CLAUDE.md

Question: apply the completed R4 text (`claude-md-draft.md`: §2 multi-index sets + refinement, §6
refinement gotchas + "Not implemented" + "New grid types" sentence, §7 two Python essentials) now, or
leave it as a draft?

Options: leave as draft (recommended) · apply now.

**Owner: apply now** (done in-session).
