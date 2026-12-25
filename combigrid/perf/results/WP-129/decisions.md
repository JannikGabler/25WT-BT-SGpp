# WP-129 — decision record

Stop 1 (2026-12-25), options and numbers in `options.md`. Owner's answers to the four questions there:

1. **Option A**: two helpers on top of the existing norms, opt-in; engine, indicators, criteria and default results unchanged. WP-108's D3 (norm with one
   argument) and D4 (criteria norm independent of the ranking norm) stay. The pilot call (option E) is documented next to it.
2. **Names** `relativeMaxNorm(magnitudes)` and `estimateOutputMagnitudes(f, domain[, nPoints])`; the number of points is an optional argument, default 64.
3. **Implementation in this session.**
4. **Gap "f = 0 at the root in all outputs"** (a tolerance stops the call after one evaluation, scalar functions too): its own small WP (follow-up; changes some
   scalar results), not part of WP-129.

# Choices left to the implementer (owner may revert)

- **I1** `relativeMaxNorm` ignores the signs of the magnitudes, so `relativeMaxNorm(gain.getIntegral())` works after a pilot call. Magnitude 0 (or a reciprocal
  that overflows) → scale of the largest magnitude; only zeros → `maxNorm`. It is `weightedMaxNorm` of the reciprocals (one implementation of the loop).
- **I2** `estimateOutputMagnitudes` lived in `functions/source_functions/` first (moved, see the end), returns `std::vector<double>` (input type of
  the norm; a tuple in Python), evaluates in parallel, calls `finishOperatorCall` once, uses the interpolation gain's point generator.
- **I3** Values that are not finite are passed on and rejected by `relativeMaxNorm`; the function itself does not throw for them.
- **I4** No automatic treatment of outputs that are pure round-off (found after stop 1, see the correction in `options.md`): a floor relative to the largest
  magnitude would also hit outputs in small units (moments u, u⁴ of u ≈ 1e-3 already span 9 decades). Documented as `@warning`.
- **I5** No common base of the two gain indicators: option A does not touch them.

# Owner decision after the review (2026-12-25)

- **`estimateOutputMagnitudes` stays a free function** (owner's question: a member of `VectorSourceFunc` for readability and consistency?). Reasons: everything that
  evaluates f at many points is a free function taking f (`quadrature`, `interpolate`); `VectorSourceFunc` stays a thin wrapper like `SourceFunc`, without domains
  and without a dependency on the refinement tools; the function needs only the public interface.
- **`estimateOutputMagnitudes` moves to `operators/output_magnitudes/`** (owner's proposal): it evaluates f at many points in parallel, passes on its exceptions and
  calls `finishOperatorCall` once, like every operator; it was the only file in `functions/` using computational code of `tools/`. Difference to the others: no grid,
  only the domain. Files `estimate_output_magnitudes.*` (owner). Name, signature and behavior unchanged; the test moved to `tests/operators/`, the binding to the operators in `combigrid.i`.
