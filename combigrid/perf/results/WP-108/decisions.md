# WP-108 — owner decisions (in-session, 2026-12-13, planning session)

The first WP-108 session only planned the WP (owner: "plan the changes now in this session, write
them down in a file and then restart the session for this work package so that it can start by
implementing it"). Implementation plan: [plan.md](plan.md). No source was changed in this session.

Context found at the start: the engine (WP-105) already has everything per output — the
indicator reports `nErrorContributions()` values per MI, the tolerance is per output
(η_k ≤ max(relTol · e_root,k, absTol) for every k), `DimAdaptRefStatistics::errorEstimate` /
`rootErrorContributions` are vectors; the composite forwards its first indicator's count. Only
the gain indicator is scalar.

## D1 Class form of the vector gain indicator

Options: (a) overloads of the existing class (`DimAdaptRefQuadGainIndicator(const
VectorSourceFunc&)`, like the operators' `quadrature(const VectorSourceFunc&, …)`) · (b) a new
class `DimAdaptRefVectorQuadGainIndicator` · (c) a class template with aliases.
Recommendation: (a). **Owner: (a) overloads.**

## D2 Integral accessor

Options: (a) `getIntegral()` scalar (throws for m > 1) + `getIntegrals()` · (b) `getIntegral(output
= 0)` · (c) **always a vector**. Recommendation: (a). **Owner: (c) always a vector**, container
**`base::DataVector`** (like the vector quadrature operator's return value; recommendation was
`std::vector<double>`). This changes the scalar API of the first release (C++ and Python).

## D3 Output norm (ranking)

Asked: fixed default (max of the relative increments, plan WP-102 §3.3) vs. an enum of norms vs.
weights. **Owner: a custom norm**, `using … = std::function<…>`, with built-in ones, set by a
**setter** (not a constructor argument).

Signature options: (a) `double(std::span<const double> e, std::span<const double> eRoot)` (root
contributions allow a scale-free "relative max" built-in) · (b) `double(std::span<const double>)`
· (c) `double(base::DataVector)` (one allocation + copy per call). Recommendation was (a).
Owner's question: why would the norm need the root at all — the engine can compare
norm(estimate) with norm(root's contribution). Answer (session): correct for the tolerance; the
root was needed only for a built-in that scales every output by its own magnitude (outputs of
very different size are otherwise judged at the scale of the largest one: e.g. outputs ≈ 1e3
and ≈ 1e-3 with relTol 1e-6 → absolute accuracy 1e-3 for the small one; the ranking likewise
favours MIs relevant for the large output). Users can scale with `weightedMax(w)` when they know
the magnitudes. **Owner: (b) one argument, `std::span<const double>`.**

## D4 Where the tolerance norm lives

Options: (a) the indicator provides it to the engine (virtual hook, gain → its ranking norm,
composite → first's) · (b) **a field of the criteria** (`criteria.outputNorm`), independent of the
gain's ranking norm (two places to set a norm; ranking and stop may use different norms).
Recommendation: (a). **Owner: (b) norm in the criteria.**

Consequences agreed in the discussion: the indicator keeps reporting the m per-output error
contributions (no reduction inside the indicator); the engine sums them per output (η) and stops
when norm(η) ≤ max(relTol · norm(e_root), absTol) (norm of the summed vector, tighter than a sum
of norms). The statistics keep the per-output vectors (owner asked whether keeping them makes
sense: yes — they are needed for norm(η) anyway, cost m doubles per MI and show which output
limits the accuracy) and gain the two normed scalars that the tolerance compares.

## D5 Built-in norms

Offered: max (L∞), sum (L1), euclidean (L2), weightedMax(w), singleOutput(k), relativeMax (needs
signature (a)). **Owner: max (L∞, default), sum (L1), euclidean (L2), weightedMax(weights).**
singleOutput(k) is not a built-in (weightedMax with a unit vector selects one output).

## D6 Python

**Owner: the bindings must support setting the norm to one of the built-in ones; custom norms from
Python callables are a nice-to-have, implemented only if they do not affect the C++ code in a bad
way — C++ has priority.**

## D7 Pluggable termination (not in WP-108; follow-up)

Owner's idea: move the "termination determination" into a replaceable component that receives
the state and returns stop / reason; the current logic becomes its built-in default. Session's
view: sound; the hard budgets `maxTensorGrids` / `maxEvaluations` are admission control inside a
round (a refined MI's candidates are inserted only if they fit; that is what makes "never
exceeded" a guarantee), so a between-rounds hook alone cannot enforce them; with a second hook
(admit per bulk member) they could move too. **Owner: split the criteria into hard ones (checked
mid-round: stay in the engine) and soft ones (between rounds: tolerance, minTensorGrids,
maxSeconds → an external termination checker); requirement: the user API stays simple. Start
WP-108 with the norm design above and note the checker as a potential follow-up.** Session sketch
for the follow-up: an optional `criteria.stopWhen` (`std::function<bool(const
DimAdaptRefProgress&)>`, serially between rounds, OR-combined with the built-in soft criteria,
stop reason `Custom`; `DimAdaptRefProgress` = rounds, added TGs, requested points, elapsed
seconds, per-output estimate and root contributions, largest active ranking value, context).

# Implementation session (2026-12-13/14): choices left to the implementer by plan.md

- **I1 Kept values**: `MIRecordMap<T>` gets a record width (constructor argument, default 1;
  records contiguous, lookups return the first value; one range insert per record). Scalar layout
  unchanged (1 double per MI, same number of lookups); `mi_record_map_test` covers width 3.
- **I2 Increment kernel**: one generic Gray-code walk (template `walkBackwardBox`, a visitor per
  box member) and one strided `backwardBoxDifference` (m compensated sums in the scratch) for scalar
  and vector functions. For m = 1 the same additions in the same order: the scalar refinement digest
  (`result_check`, 260 lines) is bitwise identical. A separate scalar instantiation with the sum in
  a register (variant v2) was not faster in the `dar/` pipeline (0.975 vs. 0.980 sum of medians,
  same noise) and made LTO stop inlining `MIDownwardsClosure::find` into the engine's
  `isAdmissible` (+0.9 M instructions in `refineOne`, d100) → dropped.
- **I3 Ranking norm**: applied serially after the batch's parallel loop (user norms need not be
  thread-safe; O(batch · m), one `std::function` call per MI: 84 k instructions of 174 M at d100).
- **I4 Python callable norms (D6 nice-to-have)**: not done. The criteria norm is not reachable
  through the indicator registry; a raising callable would need its own pending-error path in
  `refine`'s handler → follow-up.
- **I5 Tests on the vector kernel vs. the scalar kernel**: equal within round-off (the row loops
  differ in the last bits under FMA contraction at -O3). Budget-only runs reach increments at the
  round-off level of Q (|Δ Q| ≈ 1e-16 |Q|) where the MI order becomes round-off; the m = 1 and
  unit-weight tests therefore stop by tolerance (1e-6 … 1e-8) and compare MI sequences there.

# Owner decisions after the first result (2026-12-14)

- **D8 Runtime**: the scalar refinement's 0.991× (16 threads, default wait policy; 0.998× passive)
  is acceptable.
- **D9 Norm type and location**: `DimAdaptRefOutputNorm` → **`VectorNorm`**, declared in
  `type_defs.hpp` (norms are a general concept, not limited to the refinement); the built-in norms
  move to `functions/norms/default_norms.{hpp,cpp}`. Session's consequential choice (owner may
  revert): the factories lose "Output" as well (`maxNorm`, `sumNorm`, `euclideanNorm`,
  `weightedMaxNorm`); the refinement-specific names stay (`DimAdaptRefCriteria::outputNorm`,
  `DimAdaptRefQuadGainIndicator::setOutputNorm`: they are norms *over the outputs*). Python: the
  norm part moves to its own `Norms.i`; the test to `tests/functions/norms/default_norms_test.cpp`.
- **D10 Absolute values** (owner, own edit of `default_norms.cpp`): the built-in norms follow the
  mathematical definitions (max / sum / weighted max of |e_k|, euclidean unchanged). For the
  refinement's non-negative inputs the results are bitwise the same. Owner: special overloads
  assuming non-negative values only if `abs` costs measurably (it does not: one instruction per
  value; the norm calls are ≈ 0.05 % of a d100 refine call's instructions). CLAUDE.md edits applied
  by the session on the owner's request.
  Session fix on the owner's approval: `maxNorm` / `weightedMaxNorm` compared with `>`, which drops
  NaN (`maxNorm({1, NaN, 2})` was 2, `euclideanNorm({NaN})` 0; 4 test failures) → `!(x <= result)`
  again, and the weight-0 skip restored (needed with the NaN-passing comparison: 0 · inf). New test
  `builtin_norms_use_absolute_values`. Debug / normal `--repeat 3` ✓, scalar digest identical.
