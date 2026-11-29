# WP-99 variant: scratch node arrays as spans (owner's request 2026-11-29)

Change (B vs. A = WP-99 tree before the variant): `WeightedSumScratch::{nGPOfIterDim, nodesOfIterDim}`
and `DeltaWeightedSumScratch::{gpCntOfProjDepth, nodesOfProjDepth}` (count array + pointer array)
→ one `std::vector<std::span<const double>>` each; kernels read the counts from the spans
(`weightsOfDim` / `weightsOfIterDim` unchanged: they would only repeat the node count).

- Results: `perf_reference` bitwise identical (1 and 16 threads); normal test suite passes.
- Micro (`micro.md`, 1 thread, 8 rounds): SG quadrature / global interpolation within ±1 %;
  DSG `row_loop` b1 d20 0.867, b0 d10 L7 0.778 (bimodal), `process_delta_tg` 0.979–0.987,
  `dsg/operator` 0.986–0.992. Row loop instruction-identical (×4 unrolled, indirect call); only the
  odometer reads the count as a 64-bit `size()` from the 16-byte span array. B's rounds scatter
  30.9–38.8 ms vs. A 30.6–31.8 ms; the benchmark's constant integrand (unchanged code in perf_micro)
  2.5 % → 7.8 % of the profile: mostly code placement of the constant-integrand micro.
- E2E (`e2e.md`, 16 threads, 5 rounds, `^(quad|interp|mivec)/(sg|dsg)/`, 40 cases): sum 32.005 →
  32.103 s (0.997x, −98 ms); SLOWER: quad/sg equi b0 d10 L4 0.987, quad/sg equi b1 d10 L7 0.992,
  quad/sg cc-uq b0 d7 0.991, quad/dsg equi b0 d10 L7 0.993 (+36 ms), interp/dsg cc d7 0.990;
  faster: quad/dsg equi b1 d15 1.015, b1 d20 1.011 (the micro's 0.867 case does not reproduce);
  memory geomean 0.999, 0 flags.
