# Analysis — combigrid performance (initial profile = RP-0)

Setup session, 2026-10-22/24. Code: commit 84299eeca (unchanged). Judged configuration
(`perf.py build normal`), Ryzen 7 5825U, **CPU boost off** (all cores at 2.0 GHz; the owner
disabled boost and the baseline was re-recorded on 2026-10-24), platform profile `performance`,
AC, idle; e2e at 16 threads, micro at 1 thread. Raw data: `baseline/` (protected). Later re-profilings append sections at the end.

## Contents
1. [Measurement noise](#measurement-noise)
2. [Where the time goes (baseline e2e)](#where-the-time-goes)
3. [Hot spots per operator (profiles)](#hot-spots-per-operator)
4. [Micro-benchmarks and speed of light](#micro-benchmarks-and-speed-of-light)
5. [Thread scaling](#thread-scaling)
6. [Hardware counters](#hardware-counters)
7. [Further findings](#further-findings)
8. [From findings to work packages](#from-findings-to-work-packages)
9. [Re-profiling RP-1](#re-profiling-rp-1) (after WP-01, WP-13, WP-14; incl. peak memory)
10. [Re-profiling RP-2](#re-profiling-rp-2) (after WP-20, WP-02; WP-21/WP-22 sizing, code placement, peak memory)
11. [Re-profiling RP-3](#re-profiling-rp-3) (after WP-03; mivec split, WP-29 kernel shares, OpenBLAS cold first call, peak memory)
12. [Re-profiling RP-4](#re-profiling-rp-4) (after WP-08, WP-06, WP-52; DSG interpolation groups, benchmark-binary placement, `sumOverRows` alignment check, low-d thread scan)
13. [Re-profiling RP-5](#re-profiling-rp-5) (after WP-18, WP-05; SG d2 critical-path timeline, CC FFT variants, WP-05's DSG placement effect, heap composition)
14. [Re-profiling RP-6](#re-profiling-rp-6) (after WP-56, WP-49, WP-73 / WP-82; first profile of `expensive/`, TG-loop load-balance model, DSG interplin chunk balance, cross-call cache sizes)
15. [Re-profiling RP-7](#re-profiling-rp-7) (after WP-77, WP-127 and the storage / order / refinement WPs; first cumulative view and profiles of `refine/`, DSG row-loop placement flip, DSG quadrature index on refined sets, caching at 16 t)
16. [Re-profiling RP-8](#re-profiling-rp-8) (after WP-44, WP-128, WP-109, WP-94; first profile of `refine/dsg`, WP-07 sizing, allocator / page-fault effects, complete-SG generation at high d)

## Measurement noise

Self-comparisons of the `baseline` snapshot with itself (`perf.py ab ... baseline baseline`):

- With 3 rounds × 2 samples and a bootstrap over samples, 18 of 114 rows were flagged as
  significant although both sides were identical: the dominant noise is **between processes**
  (memory layout, thread placement; some cases are bimodal by up to 9 %), not between samples of
  one process. Hence the A/B design: many rounds (separate processes, A and B interleaved), one
  sample each, t-interval over the per-round log ratios, spread bounded below by a per-case noise
  model.
- The noise model (`baseline/noise_e2e.json`, `noise_micro.json`) is the robust per-round std
  (1.4826 · MAD, insensitive to a single outlier round) of the log speedup over 6 rounds of the
  self-comparison:

  - e2e: per-round log-speedup std of `total` over 38 cases: median 0.50%, 90th pct 2.00%, max 8.83% (quad/sg/equi-exp/b0/d2/L20); top 3: interplin/sg/equi/b1/d2/L16/p16384 3.0%, mivec/sg/cc-exp/b1/d5/S16/n1000 4.3%, quad/sg/equi-exp/b0/d2/L20 8.8%
    -> 95% CI half-width with 5 rounds at the median spread: ±0.62%, at the 90th pct: ±2.48%
  - micro: per-round log-speedup std of `call` over 29 cases: median 0.39%, 90th pct 0.91%, max 1.71% (micro/interp/global_tg/cheb1/b0/d5/L4); top 3: micro/quad/process_tg/equi/b0/d10/L4 1.0%, micro/interp/global_tg/cc/b0/d5/L6 1.1%, micro/interp/global_tg/cheb1/b0/d5/L4 1.7%
    -> 95% CI half-width with 5 rounds at the median spread: ±0.49%, at the 90th pct: ±1.13%

- **Throttling with boost on (why boost is off)**: with boost on, the 26-minute self-comparisons
  (2026-10-24, noon) ran 1.6x slower at 16 threads than the same binaries two days earlier (past
  midnight), while short and 1-thread runs were barely affected and foreign CPU load was < 0.5 %:
  the laptop throttled under sustained full load, depending on the conditions. The owner then
  disabled boost and improved the airflow; all numbers in this file are from the re-recording
  with boost off, where burst and sustained throughput are equal (calibration: 703 vs. 705 ms)
  and the six rounds of the e2e self-comparison took 288, 288, 288, 288, 288, 287 s. Boost off
  costs 1.62x at 16 threads (sum over the suite 43.2 s → 70.0 s) and ~2.1x at 1 thread, and makes
  the noise smaller (see above; with boost on: e2e median 0.67 %, micro 1.05 %). `perf.py`
  reports foreign CPU load and round durations in every A/B report, and `perf.py calibrate`
  compares burst and sustained throughput with `baseline/calibration.json`.
- Reference check noise: reassociation across 1–16 threads moves results by at most 1.54
  round-off units (README, "Reference check"); the tolerance allows 4 units plus 10 % error growth.

## Where the time goes

Baseline e2e (16 threads; medians of 5 samples; `ns/point` = operator time per evaluated grid
point, `thread·ns/point` = the same times 16; for `interp` the grid points are counted once per
query point):

| case | total | generation | operator | nTG | grid points | ns/point (16 thr) | thread·ns/point | rel. error |
|---|---|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 732.3 ms | 29.7 ms | 693.4 ms | 41 | 1.43e+08 | 4.86 | 78 | 3.0e-12 |
| quad/sg/equi-exp/b0/d5/L10 | 710.1 ms | 1.9 ms | 707.7 ms | 2751 | 1.4e+08 | 5.05 | 81 | 4.7e-13 |
| quad/sg/equi-exp/b0/d7/L7 | 1.61 s | 1.7 ms | 1.61 s | 3431 | 2.64e+08 | 6.09 | 97 | 5.9e-11 |
| quad/sg/equi-exp/b0/d10/L4 | 3.32 s | 2.4 ms | 3.31 s | 1001 | 4.26e+08 | 7.77 | 124 | 3.6e-09 |
| quad/sg/equi-exp/b1/d10/L7 | 1.12 s | 2.3 ms | 1.11 s | 19448 | 1.21e+08 | 9.22 | 147 | 2.9e-10 |
| quad/sg/equi-exp/b1/d15/L6 | 2.39 s | 7.3 ms | 2.38 s | 54264 | 2.13e+08 | 11.18 | 179 | 1.7e-09 |
| quad/sg/equi-exp/b1/d20/L5 | 1.12 s | 8.5 ms | 1.10 s | 53130 | 7.72e+07 | 14.31 | 229 | 3.8e-08 |
| quad/sg/equi-sin/b0/d7/L7 | 3.52 s | 1.8 ms | 3.52 s | 3431 | 2.64e+08 | 13.32 | 213 | 8.2e-12 |
| quad/sg/cc-uq/b0/d2/L20 | 1.36 s | 77.6 ms | 1.28 s | 41 | 1.43e+08 | 9.00 | 144 | 9.9e-12 |
| quad/sg/cc-uq/b0/d3/L14 | 179.5 ms | 2.1 ms | 177.3 ms | 316 | 3.55e+07 | 4.99 | 80 | 1.2e-12 |
| quad/sg/cc-uq/b0/d5/L10 | 780.3 ms | 2.4 ms | 777.4 ms | 2751 | 1.4e+08 | 5.54 | 89 | 8.1e-12 |
| quad/sg/cc-uq/b0/d7/L7 | 1.81 s | 1.9 ms | 1.81 s | 3431 | 2.64e+08 | 6.83 | 109 | 2.6e-12 |
| quad/sg/cc-uq/b0/d10/L4 | 3.62 s | 2.4 ms | 3.61 s | 1001 | 4.26e+08 | 8.48 | 136 | 1.2e-10 |
| quad/dsg/equi-exp/b0/d3/L16 | 93.7 ms | 748 µs | 92.5 ms | 969 | 3.21e+07 | 2.88 | 46 | 1.1e-12 |
| quad/dsg/equi-exp/b0/d5/L12 | 221.2 ms | 1.0 ms | 219.0 ms | 6188 | 7.7e+07 | 2.84 | 45 | 3.6e-12 |
| quad/dsg/equi-exp/b0/d7/L10 | 1.23 s | 2.3 ms | 1.22 s | 19448 | 4.19e+08 | 2.92 | 47 | 2.1e-11 |
| quad/dsg/equi-exp/b0/d10/L7 | 5.66 s | 2.6 ms | 5.66 s | 19448 | 1.83e+09 | 3.09 | 49 | 1.1e-10 |
| quad/dsg/equi-exp/b1/d15/L7 | 3.98 s | 52.0 ms | 3.89 s | 170544 | 3.54e+08 | 11.00 | 176 | 8.6e-10 |
| quad/dsg/equi-exp/b1/d20/L6 | 6.78 s | 78.3 ms | 6.66 s | 230230 | 2.81e+08 | 23.74 | 380 | 6.8e-09 |
| quad/dsg/cc-uq/b0/d5/L12 | 267.7 ms | 2.4 ms | 264.1 ms | 6188 | 7.7e+07 | 3.43 | 55 | 1.3e-13 |
| quad/dsg/cc-uq/b0/d7/L10 | 1.52 s | 3.3 ms | 1.52 s | 19448 | 4.19e+08 | 3.61 | 58 | 2.2e-12 |
| quad/dsg/cc-uq/b0/d10/L7 | 7.04 s | 3.0 ms | 7.04 s | 19448 | 1.83e+09 | 3.84 | 61 | 2.8e-11 |
| interp/sg/cc/b0/d2/L12/p64 | 235.1 ms | 225 µs | 234.8 ms | 25 | 3.6e+05 | 10.18 | 163 | 2.0e-15 |
| interp/sg/cc/b0/d3/L9/p64 | 309.5 ms | 78 µs | 309.3 ms | 136 | 5.57e+05 | 8.68 | 139 | 0.0e+00 |
| interp/sg/cc/b0/d5/L6/p64 | 1.74 s | 109 µs | 1.74 s | 456 | 2.2e+06 | 12.37 | 198 | 7.1e-08 |
| interp/sg/cc/b0/d7/L4/p16 | 1.48 s | 84 µs | 1.48 s | 330 | 5.06e+06 | 18.28 | 292 | 1.3e-04 |
| interp/sg/cc/b0/d10/L2/p8 | 2.23 s | 44 µs | 2.23 s | 66 | 1.02e+07 | 27.39 | 438 | 3.5e-02 |
| interp/sg/cheb1/b0/d3/L6/p64 | 188.2 ms | 29 µs | 188.2 ms | 64 | 3.89e+04 | 75.64 | 1210 | 1.9e-13 |
| interp/sg/cheb1/b0/d5/L4/p64 | 368.8 ms | 38 µs | 368.7 ms | 126 | 2.06e+05 | 27.92 | 447 | 2.3e-04 |
| interp/sg/equi/b0/d3/L5/p64 | 53.5 ms | 20 µs | 53.4 ms | 46 | 1.52e+04 | 54.96 | 879 | 3.5e-02 |
| interplin/sg/equi/b1/d2/L16/p16384 | 117.2 ms | 357 µs | 112.1 ms | 33 | 6.55e+06 | nan | nan | 1.9e-10 |
| interplin/sg/equi/b1/d5/L8/p1024 | 515.7 ms | 2.2 ms | 512.7 ms | 1231 | 3.72e+06 | nan | nan | 1.7e-04 |
| interplin/sg/equi/b1/d8/L5/p256 | 1.69 s | 2.3 ms | 1.69 s | 1287 | 7.47e+05 | nan | nan | 3.2e-02 |
| interplin/sg/equi/b1/d10/L5/p32 | 2.70 s | 1.7 ms | 2.69 s | 3003 | 2.3e+06 | nan | nan | 4.6e-02 |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 2.26 s | 4.6 ms | 2.25 s | 777 | 4.13e+08 | 5.45 | 87 | 9.1e-13 |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 3.26 s | 1.37 s | 1.88 s | 2724 | 1.68e+08 | 11.21 | 179 | 1.2e-08 |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 1.89 s | 1.79 s | 100.3 ms | 516 | 6.08e+06 | 16.52 | 264 | 1.9e-03 |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 1.91 s | 1.90 s | 9.8 ms | 353 | 4.51e+05 | 21.72 | 348 | 3.7e-02 |

| group | sum total | sum operator | sum total (d ≥ 7) |
|---|---|---|---|
| quad/sg | 22.28 s | 22.10 s | 18.51 s |
| quad/dsg | 26.80 s | 26.56 s | 26.22 s |
| interp/sg | 6.61 s | 6.61 s | 3.71 s |
| interplin/sg | 5.02 s | 5.01 s | 4.39 s |
| mivec/sg | 9.31 s | 4.24 s | 7.06 s |

Observations:
- **Grid generation is negligible** (≤ 1–2 % of `total`) for complete sparse grids, including
  d = 20 with 230 230 delta tensor grids. Exception: `MIVecSGGenInstr` at d ≥ 10, where the
  downwards closure dominates (1.4–1.9 s of 1.9–3.3 s).
- **The operators dominate.** With the cheap `exp` integrand, complete-SG quadrature costs
  78–124 thread·ns per grid point for b0 (d = 2…10) and 147–229 for the many small grids of b1
  (d = 10…20), versus 45–49 for large delta grids of the deltas quadrature (same integrand): the
  per-point and per-grid overhead of the complete-SG operator is the largest single potential.
- DSG quadrature evaluates every grid point once and costs ~45–60 thread·ns per point for large
  delta grids (the pre-existing benchmarks d5 L10 show an order of magnitude over SG quadrature),
  but its b1 cases at d = 15/20 cost 176–380 thread·ns per point: most time is spent outside the
  per-point loop (sub-tries, see profiles).
- Interpolation (global and multilinear) re-evaluates the integrand at every grid point of every
  tensor grid **for every query point**; the integrand (`cos`) is about half of the time.

## Hot spots per operator

`perf.py profile` (self time, 16 threads; full text in `.work/` of the setup session; numbers
rounded):

| case | top self-time symbols (share of all samples) |
|---|---|
| `quad/sg/equi-exp/b0/d10/L4` | `denormalizeDataVector` 37 % · `processTensorGrid` 23 % · `getWeightForGP` 13 % · integrand + `exp` 16 % · `evaluateNormalizedInPlace` 3 % |
| `quad/sg/equi-exp/b1/d20/L5` (53 130 small grids) | `denormalizeDataVector` 39 % · `processTensorGrid` 28 % · `getWeightForGP` 12 % · integrand + `exp` 10 % |
| `quad/sg/equi-sin/b0/d7/L7` | `sin` + integrand 62 % · `denormalizeDataVector` 15 % · `processTensorGrid` 11 % · `getWeightForGP` 6 % |
| `quad/sg/cc-uq/b0/d2/L20` | Eigen FFT (`kiss_cpx_fft`) 9 % + `genWeightsFFT` 2 % (with boost on: 14 % + 4 %) · `processTensorGrid` 13 % · `denormalizeDataVector` 11 % · integrand + `exp` 23 % · `getWeightForGP` 5 % |
| `quad/dsg/equi-exp/b0/d10/L7` | `processDeltaTensorGrid` (inlined row loop) 41 % · integrand + `exp` 47 % · `std::function`/`SourceFunc::evaluate` 4 % · `memset` 2 % |
| `quad/dsg/equi-exp/b1/d20/L6` (230 230 delta grids) | `appendSubTrieChildren` (sub-trie per delta grid) **63 %** · `processDeltaTensorGrid` 23 % · integrand 7 % |
| `interp/sg/cc/b0/d5/L6/p64` | `cos` + integrand 52 % · `denormalizeDataVector` 12 % · `TensorGrid::getGridPoint` 11 % · `hasTrivialResult` 3 % · `interpolateFirstDim` 2 % |
| `interp/sg/cheb1/b0/d5/L4/p64` | barycentric weights (`barycentricFormulaWeights` + `log`) 18 % · `cos` + integrand 21 % · libgomp spin ≥ 15 % · `denormalizeDataVector` 5 % · `getGridPoint` 4 % |
| `interplin/sg/equi/b1/d8/L5/p256` | `cos` + integrand 57 % · `computeNeighborGPWithWeight` 17 % · `denormalizeDataVector` 11 % · libgomp 4 % |
| `mivec/sg/cc-exp/b1/d10/S12/n1000` | `genMIVecDownwardsClosure` 49 % · `denormalizeDataVector` 19 % · `processTensorGrid` 10 % · `getWeightForGP` 7 % |
| `mivec/sg/cc-exp/b1/d20/S7/n300` | `genMIVecDownwardsClosure` **96 %** |

OpenBLAS (1–8 %) appears in these profiles because profiled processes are short (1 warm-up +
2 samples); see "Further findings".

## Micro-benchmarks and speed of light

Baseline micro suite (1 thread; `micro/sol/...` = hand-written lower bound for the same task with
the same integrand call):

| case | time/call | time/item | items |
|---|---|---|---|
| micro/quad/process_tg/equi/b0/d2/L16 | 13.2 ms | 33.57 ns | 3.932e+05 |
| micro/quad/process_tg/equi/b0/d5/L10 | 7.8 ms | 46.73 ns | 1.66e+05 |
| micro/quad/process_tg/equi/b0/d10/L4 | 47.1 ms | 72.47 ns | 6.495e+05 |
| micro/quad/process_tg/cc/b0/d2/L16 | 31.9 ms | 81.24 ns | 3.932e+05 |
| micro/quad/process_tg/cc/b0/d10/L4 | 47.8 ms | 73.51 ns | 6.495e+05 |
| micro/quad/process_all_tgs/equi/b1/d20/L4 | 538.5 ms | 134.26 ns | 4.011e+06 |
| micro/sol/quad_tg/equi/b0/d5/L10 | 3.5 ms | 21.12 ns | 1.66e+05 |
| micro/sol/quad_tg/equi/b0/d10/L4 | 16.3 ms | 25.05 ns | 6.495e+05 |
| micro/tg/iterate_mutable/equi/b0/d10/L4 | 8.0 ms | 12.25 ns | 6.495e+05 |
| micro/sourcefunc/eval_normalized_in_place/d10 | 57 µs | 55.80 ns | 1024 |
| micro/quadrule/cc_weights/n33 | 2 µs | 68.25 ns | 33 |
| micro/quadrule/cc_weights/n1025 | 53 µs | 51.44 ns | 1025 |
| micro/quadrule/cc_weights/n32769 | 2.3 ms | 69.21 ns | 3.277e+04 |
| micro/dsg/process_delta_tg/equi/b0/d5/L12 | 7.9 ms | 23.77 ns | 3.318e+05 |
| micro/dsg/process_delta_tg/equi/b0/d10/L7 | 69.9 ms | 27.74 ns | 2.519e+06 |
| micro/dsg/process_delta_tg/equi/b1/d20/L6 | 2.7 ms | 664.54 ns | 4096 |
| micro/dsg/prepare/equi/b1/d20/L6 | 287.7 ms | 1249.54 ns | 2.302e+05 |
| micro/interp/global_tg/cc/b0/d5/L6 | 1.3 ms | 127.39 ns | 1.045e+04 |
| micro/interp/global_tg/cheb1/b0/d5/L4 | 555 µs | 207.52 ns | 2673 |
| micro/interp/barycentric_1d/generic/n9 | 1 µs | 93.53 ns | 9 |
| micro/interp/barycentric_1d/generic/n65 | 38 µs | 577.23 ns | 65 |
| micro/interp/barycentric_1d/opt_cc/n9 | 0 µs | 6.52 ns | 9 |
| micro/interp/barycentric_1d/opt_cc/n65 | 0 µs | 5.79 ns | 65 |
| micro/interplin/tg/equi/b1/d8/L5 | 47 µs | 185.48 ns | 256 |
| micro/gen/complete_mis_with_coeffs/d20/L6 | 16.3 ms | 70.90 ns | 2.302e+05 |
| micro/gen/sparse_grid/cc/b1/d20/L5 | 83.0 ms | 1562.46 ns | 5.313e+04 |
| micro/mivec/downwards_closure/d10/S10/n300 | 592.9 ms | 168346.75 ns | 3522 |
| micro/mivec/downwards_closure/d20/S6/n100 | 19.4 ms | 66535.74 ns | 291 |
| micro/mivec/ct_coeffs/d10/S12/n1000 | 15.5 ms | 1077.10 ns | 1.438e+04 |

Key ratios:
- Complete-SG tensor-grid quadrature vs. speed of light: d = 10: 72.5 vs. 25.1 ns/point (2.9x),
  d = 5: 46.7 vs. 21.1 ns/point (2.2x).
- Many small tensor grids (b1, d = 20, 10 626 grids): 134 ns/point vs. 72.5 ns/point in a large
  grid — per-grid costs (weights, iterator allocations) matter in this regime.
- DSG: 27.7 ns/point for a large delta grid (d = 10) vs. 665 ns/point for a typical tiny delta
  grid at b1 d = 20 (sub-trie construction per delta grid); the serial preparation (1D weights +
  trie) takes 0.29 s at b1 d = 20 L6.
- Generic barycentric formula: 577 ns per node and call (O(n²) weights recomputed on every call)
  vs. 5.8 ns for the closed-form CC formula (~100x).
- Downwards closure: 593 ms single-threaded for a closure of 3 522 multi-indices (d = 10, 300
  input MIs), i.e. 168 µs per closure element; in the e2e suite 1.4–1.9 s of generation at
  16 threads for d = 10–20.

## Thread scaling

`operator` time, baseline snapshot, 1–16 threads:

| case | 1 thread | 4 | 8 | 16 | speedup 16 vs 1 | speedup 8 vs 1 |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 4.56 s | 1.26 s | 696.0 ms | 695.2 ms | 6.6x | 6.6x |
| quad/sg/equi-exp/b0/d5/L10 | 6.26 s | 1.57 s | 797.4 ms | 703.6 ms | 8.9x | 7.9x |
| quad/sg/equi-exp/b1/d15/L6 | 22.04 s | 5.64 s | 2.82 s | 2.34 s | 9.4x | 7.8x |
| quad/dsg/equi-exp/b0/d7/L10 | 11.26 s | 2.85 s | 1.42 s | 1.22 s | 9.2x | 7.9x |
| quad/dsg/equi-exp/b1/d15/L7 | 34.81 s | 8.82 s | 4.51 s | 3.88 s | 9.0x | 7.7x |
| interp/sg/cc/b0/d5/L6/p64 | 17.55 s | 4.44 s | 2.25 s | 1.74 s | 10.1x | 7.8x |
| interplin/sg/equi/b1/d5/L8/p1024 | 4.93 s | 1.26 s | 642.9 ms | 604.9 ms | 8.1x | 7.7x |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 11.82 s | 3.44 s | 1.74 s | 1.94 s | 6.1x | 6.8x |

- **8 cores scale almost linearly** (7.7–7.9x with 8 threads; all cores run at the same 2.0 GHz
  with boost off). **SMT** (16 vs. 8 threads) adds 0–30 %: most for the integrand-heavy
  interpolation (1.29x) and the many-small-grid cases (1.2x), nothing for `quad/sg/.../d2/L20`,
  and `mivec/.../d10` gets slower. (With boost on, 8 threads reached only 6–7x and SMT ≤ 10 %,
  because the all-core frequency drops below the single-core boost.)
- **Load imbalance at low d**: `quad/sg/equi-exp/b0/d2/L20` (41 tensor grids for 16 threads,
  sizes differ by orders of magnitude, no parallelism inside a tensor grid) scales 6.6x only.
- **Serial generation work**: `mivec/.../d10` scales 6.1x (closure generation).

## Hardware counters

`perf stat` (16 threads, whole process incl. warm-up):

| case | instructions | cycles | IPC (per hw thread) | instructions per grid point | cache misses |
|---|---|---|---|---|---|
| `quad/sg/equi-exp/b0/d10/L4` | 7.1e11 | 3.2e11 | 2.23 | ≈ 555 | 3.7e6 |
| `quad/dsg/equi-exp/b0/d10/L7` | 1.20e12 | 5.4e11 | 2.20 | ≈ 218 | 2.3e7 |
| `quad/dsg/equi-exp/b1/d20/L6` | 1.34e12 | 6.3e11 | 2.12 | ≈ 1590 | 1.25e9 |

(3 pipeline runs each: 1 warm-up + 2 samples; boost off, 2.0 GHz. Instruction and cycle counts
were the same with boost on.)
Complete-SG quadrature is **instruction-bound** (high IPC, almost no cache misses): ~555
instructions per grid point at d = 10 for a d-dimensional affine map, a d-fold weight product,
the iterator update and one `exp` — the speed-of-light loop needs a fraction of that. The deltas
operator needs 218 per point for large delta grids, but ~1600 per point plus 1.25e9 cache misses
in the b1 d = 20 case (sub-trie construction: memory-bound pointer work).

## Further findings

- **PLT calls of exported helpers**: SG++ builds with `-fPIC` without
  `-fno-semantic-interposition`, so exported functions (e.g. `denormalizeDataVector`,
  `getWeightForGP`, `TensorGrid::getGridPoint`) are never inlined, not even within their own
  translation unit; they show up as separate hot symbols. Structural fixes (WP-01/06/08) remove
  the hottest calls; the flag itself is decision D-2.
- **OpenBLAS thread pool**: `USE_ARMADILLO=1` links Armadillo (and OpenBLAS) into
  `libsgppbase.so`; OpenBLAS starts and spins its threads at process start (5–18 % of the samples
  of short cold runs). Warm runs: no measurable effect (four cases with and without
  `OPENBLAS_NUM_THREADS=1`, and per-sample timings of fresh processes: differences < 2 %).
  Decision D-3.
- **Global interpolation regenerates nodes**: `interpolateFirstDim` / `interpolateLaterDim` call
  `genNodes` (allocation, `cos` for Chebyshev nodes) per tensor grid, dimension and query point,
  although the tensor grid stores its nodes.
- **CC weights**: `ClenshawCurtisQuadRule::genWeightsInplace` allocates ~6 vectors and runs an FFT
  for every tensor grid and dimension in every `quadrature()` call; Eigen's FFT is 13 % of the
  d = 2 CC case.
- **Cold vs. warm**: the first pipeline in a process is ~2x slower (thread creation, page faults,
  OpenBLAS); all suite numbers are warm (one warm-up per process).

## From findings to work packages

| Finding | WP |
|---|---|
| per-point overhead of complete-SG quadrature (denormalize, weight product, iterator) | WP-01 |
| per-delta-grid sub-trie construction at high d, serial preparation | WP-02 |
| bounding-box downwards closure | WP-03 |
| DSG row loop | WP-04 |
| per-tensor-grid weight generation and allocations (CC FFT) | WP-05 |
| global interpolation overhead (nodes, `getGridPoint`, scheduling) | WP-06 |
| O(n²) barycentric weights per call | WP-07 |
| multilinear corner loop | WP-08 |
| re-evaluation of the integrand per query point | D-1 (interface) |
| PLT calls of exported helpers | D-2 (flag) |
| OpenBLAS thread pool | D-3 (build) |

## Re-profiling RP-1

Work session RP-1, 2026-10-28. Code: f48d2bbc1 (= `rp-1` snapshot: WP-01, WP-13, WP-14, WP-15/16
infrastructure). Judged configuration, boost off, `calibrate` OK (e2e 1.004 burst / 1.002
sustained, micro 1.005 / 1.003). Reports: `results/RP-1/` (`e2e.md` full suite baseline → rp-1,
`micro.md`, `groups.md`, `profile-splits.md`, `profiles/`, `heap/`, `perfstat-*.txt`,
`scaling-t*.json`, `mivec-master-vs-rp-1.md`). Since WP-13 exported helpers are inlined:
their shares below come from `perf report --sort sym,srcfile|srcline` splits of the caller
(method: `results/RP-1/profile-splits.md`).

### Cumulative progress baseline → rp-1

Full e2e A/B (`ab e2e baseline rp-1`, 38 cases, 5 rounds, foreign load ≤ 0.4 %):

| group | baseline | rp-1 | speedup | d ≥ 7: baseline → rp-1 | peak RSS geomean | verdicts (total) |
|---|---|---|---|---|---|---|
| quad/sg | 22.35 s | 9.19 s | 2.43x | 18.51 → 6.93 s (2.67x) | 1.080 (3 MEM+) | 13 faster |
| quad/dsg | 26.72 s | 27.10 s | 0.986x | 26.12 → 26.53 s (0.985x) | 0.999 | 3 faster, 3 ~, 3 SLOWER (b1 d15 0.968, b1 d20 0.962, cc d10 0.993) |
| interp | 6.61 s | 5.70 s | 1.16x | 3.72 → 3.25 s (1.14x) | 1.006 | 8 faster |
| interplin | 5.01 s | 4.52 s | 1.11x | 4.39 → 3.96 s (1.11x) | 0.993 | 3 faster, 1 ~ |
| mivec | 9.27 s | 6.91 s | 1.34x | 7.05 → 6.16 s (1.14x) | 1.011 | 2 faster, 2 SLOWER (d15 0.902, d20 0.924) |
| **all** | **69.95 s** | **53.41 s** | **1.31x** | 59.78 → 46.84 s (1.28x) | **1.028** | 29 faster, 4 ~, 5 SLOWER |

mivec phases: operator 4.19 → 1.25 s (3.34x), generation 5.07 → 5.65 s (0.897x). The three
`MEM+` cases are all complete-SG quadrature at low d: `quad/sg/equi-exp/b0/d2/L20` 363.7 →
619.9 MiB (1.70x), `quad/sg/cc-uq/b0/d2/L20` 786.2 → 1079.1 MiB (1.37x), `quad/sg/cc-uq/b0/d3/L14`
37.8 → 40.5 MiB (1.07x); all other cases within their spread. Micro (29 common cases): 1.905 →
1.405 s (1.36x), 19 faster, 6 ~, 4 SLOWER (`downwards_closure` d10/d20 0.955/0.948,
`ct_coeffs` 0.959, `dsg/process_delta_tg/b1/d20` 0.985).

### Where the time goes (rp-1)

quad/dsg is now **51 %** of the suite (27.1 of 53.4 s) and holds the four longest cases:
`quad/dsg/equi-exp/b1/d20/L6` 7.04 s, `quad/dsg/cc-uq/b0/d10/L7` 7.02 s,
`quad/dsg/equi-exp/b0/d10/L7` 5.66 s, `quad/dsg/equi-exp/b1/d15/L7` 4.09 s (together 23.8 s =
45 %). Next: `interplin/.../d10/L5/p32` 2.47 s, `quad/sg/equi-sin/b0/d7/L7` 2.41 s (integrand
92 %), mivec d15/d20 2.10/2.07 s (generation only), `interp/sg/cc/b0/d10/L2/p8` 1.99 s, mivec d10
1.99 s. Generation phases ≤ 2 % except MIVec (5.65 s = 11 % of the suite). Per-case table:
`results/RP-1/groups.md`.

### Hot spots per operator (profiles, 16 threads)

| case (rp-1 total) | top shares (setup values in brackets) |
|---|---|
| `quad/dsg/equi-exp/b1/d20/L6` (7.04 s) | `appendSubTrieChildren` **64.8 %** [63 %] + `compSubTrie` 0.9 % · row loop 23.3 % [23 %] of which `updateCoeffSums` 13.3 % · integrand 7 % · serial preparation 0.29 s (micro) |
| `quad/dsg/equi-exp/b1/d15/L7` (4.09 s) | `appendSubTrieChildren` **44.4 %** + `compSubTrie` 1.3 % · row loop 35.8 % of which `updateCoeffSums` 19.9 % · integrand 13.5 % |
| `quad/dsg/equi-exp/b0/d10/L7` (5.66 s) | row loop **44.8 %** [41 %] = `updateCoeffSums` 15.0 / `compRowWeights` 9.1 / row + advance 9.2 / `std::function` call 4.6 / other 6.9 · integrand **50.5 %** [47 %] · memset 2.4 % |
| `quad/dsg/cc-uq/b0/d10/L7` (7.02 s) | row loop **35.0 %** = 11.8 / 6.4 / 7.4 / 3.9 / 5.5 · integrand **61.1 %** |
| `quad/sg/equi-exp/b0/d10/L4` (0.94 s) | integrand 70.9 % · `processTensorGrid` 25.2 % (`sumOverRows` 16.1, `std::function` call 7.4) · [setup: `denormalizeDataVector` 37 %, `getWeightForGP` 13 % — gone] |
| `quad/sg/equi-sin/b0/d7/L7` (2.41 s) | `sin` + integrand **91.6 %** [62 %] · `processTensorGrid` 6.3 % |
| `quad/sg/equi-exp/b1/d20/L5` (0.24 s) | integrand 65.2 % · `processTensorGrid` 12.5 % · per-tensor-grid setup (weights, mapping) ≈ 0.6 % · libgomp + OpenBLAS 17.4 % (1 thread: integrand 80.6 %, operator 15.4 %) |
| `quad/sg/cc-uq/b0/d2/L20` (1.19 s) | **CC 1D weights 36 %** (1 thread 44 %; Eigen kissfft 14.5 %, twiddles 6.2 %) [9 % + 2 %] · `QuadratureScratch` zero-fill + page faults **10.7 %** · integrand ≈ 31 % · kernel 22.7 % |
| `quad/sg/equi-exp/b0/d2/L20` (0.40 s) | integrand ≈ 48 % · `QuadratureScratch` zero-fill + page faults **17.8 %** · `processTensorGrid` 12.2 % · libgomp + OpenBLAS 17.4 % (41 grids, load imbalance) |
| `interp/sg/cc/b0/d10/L2/p8` (1.99 s) | `cos` + integrand 70.9 % · `interpolateFirstDim` 19.1 % = `denormalizeDataVector` 8.4 / `getGridPoint` 5.0 / vector access 3.1 / `std::function` 1.6 · barycentric (CC) 3.5 % · libgomp 3.9 % |
| `interp/sg/cc/b0/d5/L6/p64` (1.45 s) | `cos` + integrand 66.6 % [52 %] · `denormalizeDataVector` 6.8 % [12 %] · `getGridPoint` 7.8 % (+ 2.8 % vector access) [11 %] · `hasTrivialResult` + `nearlyEqual` 2.4 % [3 %] · libgomp 4.8 % |
| `interp/sg/cheb1/b0/d5/L4/p64` (0.34 s) | generic barycentric weights (`barycentricFormulaWeights` 9.0 + `log` 13.9 + `exp` 2.9) 25.8 % [18 %] + their allocations 5.5 % · libgomp **21.3 %** [≥ 15 %] · `cos` + integrand ≈ 25 % · 1 thread: weights 34.3 % + allocations 8.2 % |
| `interplin/sg/equi/b1/d10/L5/p32` (2.47 s) | `cos` + integrand 67.7 % · `computeNeighborGPWithWeight` 19.8 % · `denormalizeDataVector` (inlined) 4.3 % |
| `interplin/sg/equi/b1/d8/L5/p256` (1.50 s) | `cos` + integrand 68.7 % [57 %] · `computeNeighborGPWithWeight` 16.6 % [17 %] · `denormalizeDataVector` 5.0 % [11 %] |
| `mivec/sg/cc-exp/b1/d10/S12/n1000` (1.99 s) | `genMIVecDownwardsClosure` **78.6 %** [49 %] · quadrature ≈ 17 % |
| `mivec/.../d15/S10/n300`, `.../d20/S7/n300` (2.10 / 2.07 s) | `genMIVecDownwardsClosure` **96.6 % / 97.6 %** [– / 96 %] |

Observations:
- **The complete-SG operator is integrand-bound now** at d ≥ 5: operator overhead 6–25 %, of
  which the `std::function` dispatch of `SourceFunc::evaluate` (inlined call lines + `_M_invoke`)
  is 4–9 % — the same holds for the DSG row loop (5–6 %).
- **Per-tensor-grid costs of quad/sg are negligible** for many small grids (b1 d15/d20 < 1 %);
  they matter only for CC at low d, where the FFT weights of the few huge 1D rules dominate.
- **DSG b1: the trie work per delta grid is 66–79 %** (`appendSubTrieChildren` + `compSubTrie` +
  `updateCoeffSums`), **DSG b0: the row loop is 35–45 %**, with `updateCoeffSums` and
  `compRowWeights` (per-row work over all trie nodes, rows are short) as the largest parts.
- **Interpolation**: the helpers named in WP-06/WP-08 now hide in the callers (inlined), at
  roughly half of their setup shares; the integrand is 67–71 %.
- **libgomp spinning**: 21 % in `interp/sg/cheb1/b0/d5/L4/p64`, 4–9 % elsewhere; OpenBLAS threads
  4–9 % of the samples of short processes (`quad/sg/.../b1/d20/L5`, `.../d2/L20`).

### Micro-benchmarks and speed of light (rp-1, 1 thread)

| case | setup | rp-1 |
|---|---|---|
| micro/quad/process_tg/equi/b0/d10/L4 vs. micro/sol/quad_tg/equi/b0/d10/L4 | 72.5 vs. 25.1 ns/point (2.9x) | **21.8 vs. 24.1 ns/point (0.90x)** |
| micro/quad/process_tg/equi/b0/d5/L10 vs. sol | 46.7 vs. 21.1 ns/point | 18.5 vs. 21.3 ns/point (0.87x) |
| micro/quad/process_all_tgs/equi/b1/d20/L4 | 134.3 ns/point | 27.4 ns/point (1.26x of a large grid) |
| micro/quad/process_tg/cc/b0/d2/L16 vs. equi | 81.2 vs. 33.6 ns/point | 64.9 vs. 16.1 ns/point: CC weights ≈ 75 % of the call |
| micro/dsg/process_delta_tg/equi/b0/d10/L7 | 27.7 ns/point | 27.8 ns/point = **1.28x the SG kernel** per point (152 vs. 215 instructions/point) |
| micro/dsg/process_delta_tg/equi/b1/d20/L6 · micro/dsg/prepare/equi/b1/d20/L6 | 665 ns/point · 288 ms | 693 ns/point · 292 ms (serial) |
| micro/interp/global_tg/cc/b0/d5/L6 · cheb1/b0/d5/L4 | 127.4 · 207.5 ns/point | 107.6 · 190.3 ns/point |
| micro/interp/barycentric_1d/generic/n65 vs. opt_cc/n65 | 577 vs. 5.8 ns/node | 576 vs. 3.0 ns/node (190x) |
| micro/interplin/tg/equi/b1/d8/L5 | 185.5 ns/corner | 166.0 ns/corner |
| micro/mivec/downwards_closure/d10/S10/n300 · d20/S6/n100 | 593 · 19.4 ms | 637 · 21.0 ms |
| micro/gen/complete_mis_with_coeffs/d20/L6 · gen/sparse_grid/cc/b1/d20/L5 | 16.3 · 83.0 ms | 9.4 · 65.7 ms |

Note: `ab micro` runs 0 warm-ups, so allocation-heavy cases show first-call times there
(`cc_weights/n32769` 4.4 vs. 2.3 ms, `gen/complete_mis_with_coeffs` 44.9 vs. 9.4 ms in `run
micro`); their A/B ratios are still valid (same conditions on both sides).

### Thread scaling (operator time, rp-1)

| case | 1 thread | 8 | 16 | 16 vs. 1 | peak RSS 1 / 8 / 16 threads |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d10/L4 | 8.85 s | 1.12 s | 0.93 s | 9.5x | 10.8 / 11.4 / 12.8 MiB |
| quad/sg/equi-exp/b1/d20/L5 | 2.05 s | 0.26 s | 0.21 s | 9.8x | 52.6 / 53.2 / 57.6 MiB |
| quad/sg/equi-exp/b0/d2/L20 | 2.03 s | 0.35 s | 0.33 s | 6.2x | 137 / 362 / 620 MiB |
| quad/sg/cc-uq/b0/d2/L20 | 4.66 s | 1.23 s | 1.10 s | **4.2x** | 298 / 800 / 1079 MiB |
| interp/sg/cheb1/b0/d5/L4/p64 | 2.64 s | 0.37 s | 0.34 s | 7.8x | 10.0 / 11.1 / 12.1 MiB |

(16 threads: medians of the A/B; 1 and 8 threads: one `run e2e`.) The d2/L20 cases scale poorly
(41 tensor grids whose sizes span three orders of magnitude, no parallelism inside a grid; for
CC the FFT weights of the level-20/19 rules sit on the critical path), and their peak memory
grows with the thread count (per-thread scratch, below).

### Hardware counters (`perf stat`, 16 threads, 1 warm-up + 2 samples)

| case | instructions | IPC | instructions per grid point | cache misses | page faults |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d10/L4 | 1.94e11 [7.1e11] | 2.10 [2.23] | ≈ 152 [555] | 1.6e6 | 1.6e3 |
| quad/dsg/equi-exp/b0/d10/L7 | 1.18e12 [1.20e12] | 2.19 [2.20] | ≈ 215 [218] | 2.3e7 | 1.0e4 |
| quad/dsg/equi-exp/b1/d20/L6 | 1.32e12 [1.34e12] | 2.05 [2.12] | ≈ 1570 [1590] | 1.26e9 [1.25e9] | 1.2e5 |
| quad/sg/equi-exp/b0/d2/L20 | 4.78e10 | 1.47 | ≈ 112 | 2.3e7 | **4.0e5** |
| quad/sg/cc-uq/b0/d2/L20 | 8.19e10 | 1.40 | ≈ 191 | 2.7e8 | **1.1e6** |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 3.53e11 | 1.76 | – | 3.4e6 | 1.2e3 |
| interp/sg/cc/b0/d5/L6/p64 | 2.79e11 | 1.98 | ≈ 660 per evaluation (5 `cos`) | 3.6e6 | 1.2e3 |

### MIVec generation: old master vs. rp-1

`ab e2e report-master rp-1` (mivec d10/d15/d20; master 3ffe4d382 built with its own flags, no
`-DNDEBUG`, naive CC weights, no Armadillo): generation master 1.03 / 1.55 / 1.52 s vs. rp-1
1.51 / 2.07 / 2.07 s (rp-1 0.688x / 0.748x / 0.733x; baseline 1.37 / 1.79 / 1.90 s). Both spend
91–98 % in `genMIVecDownwardsClosure` (same bounding-box algorithm). The difference is the inlined
dominance test: master compares `miVec(idx, dim)` element by element (`miDominatesMI`, scalar
early exit, unrolled ×8, IPC 2.11 at d20 / 2.48 at d15), while baseline and rp-1 go through
`miVecDominatesMI(miVec, paretoMaxima, MIView)` → `operator>=` →
`tools::mi_view::lessEqualInEveryDim`, which GCC 15 compiles to an AVX2 early-break loop with a
per-test prologue (index multiply, 32-byte alignment test of both operands, remainder dispatch)
and a scalar fallback for misaligned operands (rp-1: 24 % of the function's samples; baseline:
the alignment test `and $0x1f` alone is its hottest instruction, 10.4 %). The test usually exits
after few components, so the vector path does not pay off: rp-1 needs 15 % more instructions (d20;
−9 % at d15) at IPC 1.76 (+29–37 % cycles). The vectorization exists since the MIView refactor
(baseline); WP-14 (strict aliasing) made it 11–19 % slower. Master pays 4.5 % for malloc/free of
a `std::vector` copy per box element, which rp-1 avoids.

### Peak memory

Peak RSS = process floor (10.2–10.6 MiB: libraries incl. Armadillo/LAPACK/OpenBLAS; master
without them: 6.0 MiB; `OPENBLAS_NUM_THREADS=1` saves ≈ 1 MiB) + thread stacks/arenas (≈ 7–18
MiB at 16 threads: RSS − heap peak − floor) + case data. 22 of 38 cases stay below 20 MiB. heaptrack (16 threads, capped
at 8 GiB, `results/RP-1/heap/`) on the largest peaks:

| case (rp-1 peak RSS) | heap peak | owners at the peak |
|---|---|---|
| quad/sg/cc-uq/b0/d2/L20 (1079 MiB) | 998 MiB | **per-thread `QuadratureScratch`: `weights1D` 268 MiB + `nodesPerDim` 268 MiB** (16 × 16.8 MiB each, sized by the largest tensor grid, zero-filled in every `quadrature()` call) · CC FFT temporaries (`genWeightsFFT`: `A`, `b`, `B`, `s`, `wcc`, `w01`, Eigen plan) ≈ 360 MiB, depending on how many large rules are computed concurrently · tensor grid node lists 101 MiB |
| quad/sg/equi-exp/b0/d2/L20 (620 MiB) | 638 MiB | the same two scratch buffers 537 MiB (84 %) · node lists 101 MiB |
| quad/dsg/equi-exp/b1/d20/L6 (329 MiB) | 301 MiB | **per-thread sub-trie vectors** (`appendSubTrieChildren` push_back, cpp:109) 154 MiB (51 %) · 230 230 delta tensor grid node lists 64 MiB (21 %, one small allocation each) · tensor grid data 26 MiB · MIs/counts 18 MiB · coefficient trie 19 MiB |
| quad/dsg/equi-exp/b1/d15/L7 (233 MiB) | 196 MiB | sub-trie vectors 102 MiB (52 %) · node lists 43 MiB · tensor grid data 19 MiB · MIs/counts 10 MiB · coefficient trie 10 MiB |
| quad/dsg/equi-exp/b0/d3/L16 (63 MiB) | 38 MiB | node lists 12.6 MiB · `DeltaQuadratureScratch` 2 × 7.9 MiB (same zero-filled per-thread pattern) · 1D weights 8.4 MiB |
| quad/sg/equi-exp/b1/d20/L5, b1/d15/L6 (58, 55 MiB) | 36, 33 MiB | node lists 16.8 / 16.9 MiB (≈ 50 k small allocations) · tensor grid data and MIs ≈ 13–19 MiB |
| quad/sg/cc-uq/b0/d3/L14 (40.5 MiB) | 19 MiB | scratch 2 × 3.9 MiB (the WP-01 `MEM+`: `nodesPerDim` +3.9 MiB) · node lists 5.5 MiB · CC temporaries 3.4 MiB |

**Cause of the WP-01 step**: WP-01 added `QuadratureScratch::nodesPerDim` (quadrature_scratch.hpp:47;
the nodes mapped onto the domain once per tensor grid). Like the older `weights1D`, every thread
allocates it in each `quadrature()` call with `sparseGrid.getMaxTGSumOverGPCntsPerDim()` doubles
and zero-fills it (`DataVector(n)` = `assign(n, 0.0)`): 2^21 + 4 doubles = 16.8 MiB × 16 threads
= 268 MiB. heaptrack WP-01-before vs. WP-01-after (`quad/sg/cc-uq/b0/d2/L20`): the
DataVector-allocation group grows 377.5 → 637.5 MiB, exactly by the new 251.7 MiB (15 workers) +
16.8 MiB (master) buffer; peak heap 672 → 1050 MiB. `quad/sg/equi-exp/b0/d2/L20` follows the same
pattern (+256 MiB measured). Runtime side effect: the zero-fill faults ≈ 525 MiB of fresh pages
per call (4.0e5 page faults over 3 pipelines), 10.7 % / 17.8 % of the samples of the two cases.
Only the threads processing the largest tensor grids need the full size; at 1 thread the peak is
137 / 298 MiB.

Material reductions (MiB / share of the peak; cost):
- Per-thread quadrature scratch without zero-fill or grown on demand (only touched pages count):
  ≈ −350…−500 MiB on the d2/L20 cases (what remains is at most the buffers of the 16 largest grids,
  ≈ 190 MiB; equi 620 → ≈ 120–270 MiB, cc 1079 → ≈ 580–730 MiB), −4 MiB on cc d3; runtime up to
  −0.07 / −0.13 s; a few lines in `QuadratureScratch` /
  `getWeights` / `mapNodesOntoDomain` (and `DeltaQuadratureScratch`). No API change.
- CC weights computed once per (rule, #nodes) per `quadrature()` call (WP-05) and with fewer
  temporaries in `genWeightsFFT`: up to ≈ −300 MiB on `quad/sg/cc-uq/b0/d2/L20`, runtime −0.4 s.
- DSG sub-trie scratch (WP-02): 154 / 102 MiB = 51 % of the heap peaks of b1 d20/d15; a design
  that does not materialize one sub-trie per delta grid per thread saves most of it; a cache of
  sub-tries could increase it.
- Shared 1D node arrays instead of per-tensor-grid copies: −64 MiB (b1 d20 DSG, 19 %), −101 MiB
  (d2/L20, 16 %), −17 MiB (b1 d20 SG, 29 %); changes the public `TensorGrid` storage → interface.
- Not linking Armadillo (WP-10): −1…−4.5 MiB per process (floor 10.5 → ≥ 6 MiB).

### Findings → work packages (RP-1)

Re-ranking with expected savings: summary `summaries/RP-1-reprofiling.md` ("Profile shift /
follow-ups"). New in RP-1: quadrature scratch zero-fill (memory + page faults), the vectorized
MI dominance test (mivec generation 1.33–1.46x slower than master), `std::function` dispatch per
grid point (4–9 % of the quadrature kernels; interface), load imbalance of quad/sg at low d,
shared node arrays (memory; interface).

## Re-profiling RP-2

Work session RP-2, 2026-10-29. Code: 5215417ea (= `rp-2` snapshot; since RP-1 the accepted WP-20
and WP-02). Judged configuration, boost off, `calibrate` OK (e2e 1.003 burst / 0.999 sustained,
micro 0.994 / 0.998). Reports in `results/RP-2/`:
- A/Bs: `e2e.md/.json` (full suite baseline → rp-2), `e2e-rp-1-vs-rp-2-*.md` (direct checks of
  shifts in unchanged code); `micro-run.json`.
- derived data: `groups.md`, `profile-splits.md`, `wp21-sizing.md`, `wp22-sizing.md`,
  `frontend-per-symbol.md`, `perfstat-frontend-rp-2.txt`, `mivec-rp-1-vs-rp-2.md`,
  `generation-page-faults.md`;
- top lists and summaries: `profiles/`, `heap/`.

Method change: shares of inlined helpers come from the inline chain (`addr2line -i`) of every
sampled address instead of RP-1's `--sort srcline` (STL lines count for the helper that inlined
them; see `profile-splits.md`).

### Cumulative progress baseline → rp-2

Full e2e A/B (`ab e2e baseline rp-2`, 38 cases, 5 rounds, foreign load ≤ 1.5 %). rp-1 = the RP-1
report (other session); per-group rp-1 → rp-2 from those numbers:

| group | baseline | rp-1 | rp-2 | baseline → rp-2 | rp-1 → rp-2 | d ≥ 7: baseline → rp-2 | peak RSS geomean | verdicts (total) |
|---|---|---|---|---|---|---|---|---|
| quad/sg | 22.29 s | 9.19 s | 9.18 s | 2.43x | 1.001x | 18.53 → 6.93 s (2.67x) | 1.064 (2 MEM+) | 13 faster |
| quad/dsg | 26.73 s | 27.10 s | **17.74 s** | 1.51x | **1.528x** | 26.13 → 17.20 s (1.52x) | 0.979 (6 MEM+, 2 MEM−) | 9 faster |
| interp | 6.64 s | 5.70 s | 5.73 s | 1.16x | 0.993x | 3.72 → 3.27 s (1.14x) | 0.999 | 5 faster, 3 ~ |
| interplin | 5.09 s | 4.52 s | 4.65 s | 1.09x | 0.971x (drift; direct A/B: noise) | 4.41 → 4.10 s (1.08x) | 1.009 | 3 faster, 1 ~ |
| mivec | 9.28 s | 6.91 s | 6.35 s | 1.46x | 1.088x | 7.08 → 5.61 s (1.26x) | 1.004 | 3 faster, 1 ~ |
| **all** | **70.03 s** | **53.41 s** | **43.65 s** | **1.604x** | **1.224x** | 59.87 → 37.10 s (1.61x) | **1.017** | 33 faster, 5 ~, 0 SLOWER |

- mivec phases: generation 5.11 → 5.10 s (rp-1 5.65 s), operator 4.18 → 1.24 s.
- quad/dsg b0 15.30 s, b1 2.44 s (rp-1: 15.97 / 11.13 s).
- Direct rp-1 → rp-2 A/Bs of unchanged code:
  - mivec generation d10/d15/d20 1.063 / 1.131 / 1.130x faster (code generation, below);
  - interplin all noise;
  - quad/dsg b1 `generation` 0.843 / 0.851x (page faults, below).
- Peak memory: 8 `MEM+`.
  - WP-01 scratch: `quad/sg/equi-exp/b0/d2/L20` 363.7 → 619.7 MiB, `quad/sg/cc-uq/b0/d2/L20`
    833.3 → 1072.2 MiB.
  - WP-02 slot arrays: the six quad/dsg b0 cases +1.2…+5.8 MiB (1.05–1.16x).
- 2 `MEM−`: `quad/dsg/equi-exp/b1/d20/L6` 330.6 → 217.1 MiB, `.../b1/d15/L7` 230.7 → 150.9 MiB.
- Floors: 10.4 / 10.1 MiB. Per-case table: `results/RP-2/groups.md`.

### Where the time goes (rp-2)

| group | share of the suite | of which |
|---|---|---|
| quad/dsg | 40.6 % | b0 35.1 % · b1 5.6 % |
| quad/sg | 21.0 % | |
| mivec | 14.5 % | generation 11.7 % |
| interp | 13.1 % | |
| interplin | 10.7 % | |

Longest cases:

| case | total |
|---|---|
| `quad/dsg/cc-uq/b0/d10/L7` | 6.77 s |
| `quad/dsg/equi-exp/b0/d10/L7` | 5.41 s |
| `interplin/sg/equi/b1/d10/L5/p32` | 2.52 s |
| `quad/sg/equi-sin/b0/d7/L7` | 2.42 s |
| `interp/sg/cc/b0/d10/L2/p8` | 1.99 s |
| mivec d10 / d15 / d20 | 1.90 / 1.89 / 1.83 s |
| `interplin/sg/equi/b1/d8/L5/p256` | 1.58 s |
| `interp/sg/cc/b0/d5/L6/p64` | 1.48 s |
| `quad/dsg/cc-uq/b0/d7/L10` | 1.44 s |
| `quad/sg/cc-uq/b0/d10/L4` | 1.31 s |
| `quad/dsg/equi-exp/b1/d20/L6`, `.../b1/d15/L7` | 1.23, 1.22 s |

The two b0 d10 DSG cases alone are 28 % of the suite.

### Hot spots per operator (profiles, 16 threads; RP-1 values in brackets)

| case (rp-2 total) | top shares |
|---|---|
| `quad/dsg/equi-exp/b0/d10/L7` (5.41 s) | row loop **43.1 %** [44.8] = `updateCoeffSums` 14.4 · `compRowWeights` 11.6 · row + advance 9.4 · `std::function` call 5.3 · lambda 2.4 · integrand **52.5 %** [50.5] · memset 2.1 % |
| `quad/dsg/cc-uq/b0/d10/L7` (6.77 s) | row loop **32.8 %** [35.0] = 10.9 / 8.3 / 7.4 / 4.4 / 1.9 · integrand **63.6 %** [61.1] |
| `quad/dsg/equi-exp/b0/d7/L10`, `cc-uq/b0/d7/L10` (1.14, 1.44 s) | row loop 42.9 / 33.9 % (as d10; first measurement at d7) · integrand 48.5 / 58.5 % |
| `quad/dsg/equi-exp/b1/d20/L6` (1.23 s) | integrand **52.8 %** · row loop 21.3 % (4.8 / 5.9 / 5.4 / 3.5 / 1.7) · projection builder **13.6 %** (`addChildren` 12.0) + memset 1.0 · libgomp 2.0, OpenBLAS 1.7 · not in the samples: serial preparation 65.7 ms (5.4 % of the wall time) and generation 61 ms (5 %) |
| `quad/dsg/equi-exp/b1/d15/L7` (1.22 s) | integrand **55.6 %** · row loop 24.8 % (5.5 / 6.6 / 6.2 / 4.5 / 2.0) · projection builder **9.6 %** (`addChildren` 8.3) + memset 1.0 · generation 43 ms |
| `quad/sg/*` | unchanged within ≈ 1 point: equi-exp/b0/d10/L4 integrand 71.1 %, `processTensorGrid` 24.9 % [25.2]; equi-sin/b0/d7/L7 91.1 / 6.4 %; cc-uq/b0/d10/L4 77.9 / 18.7 %; b1/d20/L5 64.6 / 12.4 % + libgomp/OpenBLAS ≈ 15 %; cc-uq/b0/d2/L20 CC weights ≈ 24 % + kernel 21.9 % [22.7]; equi-exp/b0/d2/L20 kernel 17.9 % [18.1] |
| `interp/*`, `interplin/*` | unchanged: `interpolateFirstDim` 18.9 % (cc d10) / 19.9 % (cc d5) [19.1 / 20.2]; cheb1 d5 generic weights + `log`/`exp` 24.0 % [25.8], libgomp 18.9 % [21.3]; `computeNeighborGPWithWeight` 19.9 / 16.5 % [19.8 / 16.6] (d10 / d8) |
| `mivec/...` d10 / d15 / d20 | `genMIVecDownwardsClosure` **77.5 / 96.1 / 97.2 %** [78.6 / 96.6 / 97.6] |

Observations:
- **DSG b0 is unchanged in structure.** The row loop lost 1.7–2.2 points (WP-02/WP-20's
  1.4–4.6 %), and d7 matches d10.
  - The per-row trie work (`updateCoeffSums` + `compRowWeights`) is 26 % (equi) / 19 % (cc) of
    the b0 cases ≈ 3.3 s in absolute time (b0 d7/d10).
  - The row loop costs 5.53 s over b0 d7/d10.
- **DSG b1: the framework is no longer the main cost.** The integrand is 53–56 %, the row loop
  21–25 %, the projection builder 10–14 % (≈ 0.31 s over d15 + d20).
  - The single-threaded parts (serial preparation 66 ms, the parallel generation 61 ms) are each
    ≈ 5 % of the d20 wall time.
- quad/sg, interp, interplin and mivec: no change since RP-1 (no code of theirs changed).

### Micro-benchmarks (rp-2, `run micro`, 1 thread)

| case | rp-1 | rp-2 |
|---|---|---|
| micro/quad/process_tg/equi/b0/d10/L4 vs. micro/sol/quad_tg/equi/b0/d10/L4 | 21.8 vs. 24.1 ns/point | 21.84 vs. 24.10 ns/point (0.91x) |
| micro/dsg/process_delta_tg/equi/b0/d10/L7 | 27.8 ns/point (1.28x the SG kernel) | **26.12 ns/point (1.20x the SG kernel)** |
| micro/dsg/process_delta_tgs/equi/b0/d10/L6/s64 | – | 28.3 ns/point |
| micro/dsg/process_delta_tg/equi/b1/d20/L6 | 693 ns/point | **30.2 ns/point** |
| micro/dsg/process_delta_tgs/equi/b1/d20/L6/s256 · b1/d15/L7/s128 | – | 48.5 · 33.3 ns/point |
| micro/dsg/sub_tries/equi/b1/d20/L6/s256 · b0/d10/L7/s16 | – | 19.65 · 9.17 ms |
| micro/dsg/prepare/equi/b1/d20/L6 (serial) | 292 ms | **65.7 ms** (WP-02's 113 ms = 0-warm-up `ab micro`) |
| micro/mivec/downwards_closure/d10/S10/n300 · d20/S6/n100 | 637 · 21.0 ms | 621 · 21.1 ms |
| micro/mivec/ct_coeffs/d10/S12/n1000 | – | 15.6 ms |
| micro/interp/global_tg/cc/b0/d5/L6 · cheb1/b0/d5/L4 | 107.6 · 190.3 ns/point | 107.7 · 192.1 ns/point |
| micro/interp/barycentric_1d/generic/n65 vs. opt_cc/n65 | 576 vs. 3.0 ns/node | 577 vs. 3.0 ns/node |
| micro/interplin/tg/equi/b1/d8/L5 | 166.0 ns/corner | 169.3 ns/corner |
| micro/gen/complete_mis_with_coeffs/d20/L6 · gen/sparse_grid/cc/b1/d20/L5 | 9.4 · 65.7 ms | 9.4 · 68.4 ms |

Thread scaling was not re-measured: no code that RP-1 measured there changed.

### DSG b1: WP-21 sizing (`results/RP-2/wp21-sizing.md`)

Delta grids with the same single-node-dimension set P share the projected coefficient function.

| | d20 L6 | d15 L7 |
|---|---|---|
| distinct sets P vs. delta grids | 60 460 vs. 230 230 (3.8 per set) | 16 384 vs. 170 544 (10.4 per set) |
| DFS node visits (exact count for complete grids, reproduces WP-02's 6.2e7) | 6.20e7 | 4.84e7 |
| per-set cache | −34.5 % | −49.8 % |

The cache saves this little because each set's smallest member (m = 1_P), which has the
largest sub-trie, must still be built.

The DFS also rejects 4.8e7 / 3.6e7 children with `continue` (44 % / 42 % of its child
iterations). A slack bound `lvl ≤ deltaLvl + remaining slack` (children are sorted, so it can
`break`) is valid for every set and removes them.

Builder time ≈ 0.31 s (d15 + d20) → expected **0.1–0.2 s** for both levers.

The serial preparation (65.7 ms at d20) can be added to the same WP:
- radix pass 64 % of the trie constructor;
- the two tensor-grid scans ≈ 18 ms;
- `FlatNestedVec` doubling +8.4 MB at the d20 heap peak.

### Tensor grids as struct of arrays: WP-22 sizing (`results/RP-2/wp22-sizing.md`)

Each `TensorGridCTData` entry is 112 B inline plus three heap allocations (level MI 4d B, counts
4d B, node list). At d20, 690 690 of the process's 692 268 allocations belong to the 230 230
tensor grids.

**Memory**: the b1 d20 DSG holds 126.4 MB (requested; ≈ 137 MB with glibc chunk overhead):

| part | size |
|---|---|
| struct array | 25.8 MB |
| level MIs | 18.4 MB |
| counts | 18.4 MB |
| node lists | 63.8 MB |

The heap peak (178.4 MB) occurs in the operator's `CTCoeffTrie` construction, which adds
51.7 MB of transients: the column-major level copy 18.4 MB, the node `FlatNestedVec` doubling
16.8 + 8.4 MB, the order arrays 6.3 MB.

Savings:
- SoA (levels in one `LvlMIVec` taken over from the generation, coefficients in one array,
  counts derived, nodes flat): −50 MB at d20, −36 MB at d15, −12 MB at sg b1 d20 L5.
- Together with WP-18 (shared node arrays): −96…−114 / −68…−78 / −25…−29 MB, and −101 MB at
  sg d2 L20.
- mivec cases: nil (heap 0.4 MB).

**Runtime**: walking the tensor-grid list shows up in three places:
- the serial preparation: level copy 8.6 % of its samples / 22.4 % of its cache misses,
  `comp1DWeights`' max-level scan 7.9 / 18.0 %; ≈ 18 ms per call at d20;
- generation: 3 allocations per tensor grid; malloc/free ≈ 18 % of the SG generation micro;
- the per-tensor-grid operator setup: ≤ 0.4 %.

Expected **≈ 0.03–0.07 s** on the suite (minimal), mostly in the generation of the b1 cases.

**Interface**: `TensorGridCTData` and its members are exposed by reference in many places:
- `SparseGridBase::getTensorGrid(idx)`, `getTensorGrid(mi)` (iterator), `getTensorGrids()`
  (`std::span`), the iterators incl. a mutable one;
- `TensorGrid::getGPCntPerDim()` / `getNodesPerDim()`;
- internal operator helpers in public headers;
- Python: read-only `mi` / `tensorGrid` properties with `_owner`, `getTensorGrids()` as
  `TensorGridCTDataVector`;
- the protected `perf_e2e.cpp:81` and `perf_reference.cpp:136-144`. They need a proxy with the
  same member names (`.mi`, `.coefficient`, `.tensorGrid.nGP()/getGPCntPerDim()/getNodesPerDim()`),
  or the owner adapts them.

**Merge with WP-18**: yes, it is the same storage and accessors; doing them separately would
change the public access twice.

### Code placement (`results/RP-2/frontend-per-symbol.md`)

Process-wide op-cache misses are 2.5–4.3 per 1000 accesses in the b0 / interp / interplin /
mivec cases, and 10–15 at b1 high d. Front-end stall cycles:

| loop / case | front-end stalls | assessment |
|---|---|---|
| quad/sg `processTensorGrid` | 0.5 % | not front-end-bound |
| DSG b0 row loop (aligned since WP-02) | 0.7 % | not front-end-bound |
| interp cc d5 | 0.9 % | not front-end-bound |
| interp cc d10 | 2.8 % | candidate |
| interplin d8 / d10 | 2.9 / 5.7 % | candidate (`computeNeighborGPWithWeight` 4.6–6.3 % of its own cycles) |
| mivec closure | 4.1 % | candidate |

The per-symbol split comes from non-precise samples (skid toward the callees), so it is only
indicative.

Alignment candidates (propose only):
- `linear_interpolation::computeNeighborGPWithWeight` / the corner loop (WP-08);
- the closure's dominance loop (WP-03 rewrites it);
- `interpolateFirstDim` at d10 (WP-06).

Their upper bound is the stall share (≤ 3–6 % of those cases).

### Unchanged code, changed timings

- **mivec generation 1.06–1.13x faster since rp-1** (direct A/B), with the closure's source
  unchanged.
  - LTO compiled the OpenMP function differently: 8.3 → 11.0 KB, −2.1 % instructions, −11.5 %
    cycles, IPC 1.76 → 1.94. Op-cache miss rates are equal, so it is not placement.
  - The hot loop still has RP-1's structure (alignment test `test $0x1f` 7.3 %, `vptest`
    early-break loop, per-test `imul`).
  - The vectorized dominance test is fragile. WP-03's scalar early-exit first step now saves ≈ 1.0 s
    (to master speed 1.03 / 1.55 / 1.52 s) instead of 1.55 s.
- **quad/dsg b1 `generation` 0.84–0.85x since rp-1** (WP-02's 50.97 → 59.54 ms persists:
  50.9 → 60.9 ms).
  - Cause: page faults. With glibc trimming and the mmap threshold disabled (diagnostic
    `GLIBC_TUNABLES`), warm generation is 30.5–31 ms in both builds.
  - The warm-up's freed operator memory was larger in rp-1 (154 MB of sub-trie vectors), so the
    next generation reused more mapped pages.
  - Not a regression; about half of the warm b1 d20 generation is faulting in the grid's 126 MB,
    which WP-22/WP-18 reduce.

### Peak memory (rp-2)

Largest peaks above the floor (10.1 MiB):

| case | peak RSS |
|---|---|
| `quad/sg/cc-uq/b0/d2/L20` | 1072 MiB |
| `quad/sg/equi-exp/b0/d2/L20` | 620 MiB |
| `quad/dsg/equi-exp/b1/d20/L6` | 217 MiB |
| `.../b1/d15/L7` | 151 MiB |
| `quad/dsg/equi-exp/b0/d3/L16` | 62.6 MiB |
| `quad/sg/equi-exp/b1/d20/L5` | 56.9 MiB |
| `.../b1/d15/L6` | 52.8 MiB |

All other cases are ≤ 43 MiB. heaptrack (16 threads, capped at 8 GiB, `results/RP-2/heap/`):

| case (peak RSS) | heap peak | owners at the peak |
|---|---|---|
| quad/sg/cc-uq/b0/d2/L20 (1072 MiB) | 998 MB | as in RP-1: per-thread `QuadratureScratch` 503 + 34 MB · CC FFT temporaries 361 MB · node lists 101 MB (→ WP-05, WP-18) |
| quad/sg/equi-exp/b0/d2/L20 (620 MiB) | 638 MB | scratch 537 MB · node lists 101 MB (→ WP-05, WP-18) |
| quad/dsg/equi-exp/b1/d20/L6 (217 MiB) | 178 MB | DSG 126 MB (node lists 64, struct array 26, level MIs 18, counts 18) + `CTCoeffTrie` construction 52 MB (→ WP-22 + WP-18; trie reservation → WP-21) |
| quad/dsg/equi-exp/b1/d15/L7 (151 MiB) | 111 MB | DSG 83 MB (nodes 43, struct 19, MIs 10, counts 10) + trie construction 28 MB |
| quad/dsg/equi-exp/b0/d10/L7 (42 MiB) | 24 MB | per-thread projected trie nodes 8.9 MB + slot blocks 4.6 MB (the WP-02 `MEM+`; `TrieNode` 24 → 16 B in WP-04: ≈ −3 MB) · node lists 4.8 MB |
| quad/dsg/equi-exp/b0/d3/L16 (63 MiB) | 39 MB | `DeltaQuadratureScratch` 15.7 MB (zero-filled per thread, → WP-05's on-demand pattern) · node lists 12.6 MB · 1D weights 8.4 MB |
| quad/sg/equi-exp/b1/d20/L5 (57 MiB) | 36 MB | node lists 16.8 MB · struct array 6.0 · MIs 4.3 · counts 4.3 · generated `LvlMIVec` 4.3 MB |

Material reductions (unchanged from RP-1 unless stated):
- WP-05: −350…−500 MiB on the d2 cases.
- WP-22 + WP-18: b1 d20 −96…−114 MB, d15 −68…−78 MB, sg d2 −101 MB, sg b1 d20 −25 MB (new
  sizing above).
- Trie node reservation: −8 MB at the b1 d20 peak.
- WP-04 `TrieNode`: −3 MB per b0 case.

### Findings → work packages (RP-2)

Re-ranking with expected savings: summary `summaries/RP-2-reprofiling.md` ("Profile shift /
follow-ups"). In short:
- WP-03 (≈ 4.5 s, first step ≈ 1.0 s) now clearly ranks first, before WP-04 (1.5–2.5 s).
- WP-21 is sized at 0.1–0.2 s.
- WP-22 is minimal in runtime and material in memory; it should be merged with WP-18.
- No new hot spots. New small findings: the slack break in the sub-trie DFS, trie node
  reservation, generation page faults, and the fragile closure code generation.

## Re-profiling RP-3

Work session RP-3, 2026-10-30. Code: 0c6ecfc4b (= `rp-3` snapshot; since RP-2 the accepted WP-03,
the `SourceFunc` cleanup 0273aa1d7 (unused cache member removed) and the WP-24/WP-25 benchmarks;
no other production code). Judged configuration, boost off, `calibrate` OK (e2e 1.002 burst /
1.001 sustained, micro 1.032 / 1.034). Reports in `results/RP-3/`:
- A/Bs: `e2e.md/.json` (full suite baseline → rp-3), `e2e-rp-2-vs-rp-3-interp.md/.json` (direct
  check of interp/interplin); `micro-run.json`;
- derived data: `groups.md`, `profile-splits.md`, `mivec-generation-split.md`,
  `openblas-cold-start.md` (+ `openblas-diag-raw.json`);
- top lists and inline-chain splits: `profiles/` (21 cases);
- scripts: `profile_split.py` (RP-2 method), `groups.py`, `openblas_diag.py`,
  `mivec_gen_split.cpp` (scratch diagnostic, not built by SCons).

### Cumulative progress baseline → rp-3

Full e2e A/B (`ab e2e baseline rp-3`, 38 cases, 5 rounds, foreign load ≤ 0.3 %). rp-2 = the RP-2
report (other session):

| group | baseline | rp-2 | rp-3 | baseline → rp-3 | rp-2 → rp-3 | d ≥ 7: baseline → rp-3 | peak RSS geomean | verdicts (total) |
|---|---|---|---|---|---|---|---|---|
| quad/sg | 22.28 s | 9.18 s | 9.20 s | 2.42x | 0.997x | 18.50 → 6.93 s (2.67x) | 1.064 (2 MEM+) | 13 faster |
| quad/dsg | 26.70 s | 17.74 s | 17.75 s | 1.50x | 1.000x | 26.10 → 17.20 s (1.52x) | 0.973 (6 MEM+, 2 MEM−) | 9 faster |
| interp | 6.60 s | 5.73 s | 5.70 s | 1.16x | 1.006x | 3.70 → 3.25 s (1.14x) | 1.003 | 7 faster, 1 ~ |
| interplin | 5.02 s | 4.65 s | 4.55 s | 1.10x | 1.023x (drift; direct A/B: noise) | 4.40 → 4.00 s (1.10x) | 0.995 | 4 faster |
| mivec | 9.32 s | 6.35 s | **1.26 s** | **7.42x** | **5.05x** | 7.05 → 0.51 s (13.7x) | 0.995 (1 MEM−) | 4 faster |
| **all** | **69.92 s** | **43.65 s** | **38.45 s** | **1.818x** | **1.135x** | 59.76 → 31.90 s (1.87x) | **1.014** | 37 faster, 1 ~, 0 SLOWER |

- mivec: generation 13.8 ms (rp-2 5.10 s), operator 1.241 s; d10 / d15 / d20 3.92 / 68.5 / 593x
  since rp-2, d5 unchanged.
- quad/dsg b0 15.30 s, b1 2.45 s (rp-2 15.30 / 2.44 s).
- Direct rp-2 → rp-3 A/B of interp + interplin (12 cases): all noise except
  `interp/sg/cheb1/b0/d5/L4/p64` 0.980 [0.962, 0.998] (337 → 342 ms, unchanged source:
  placement / LTO); RP-2's interplin numbers were session drift.
- Peak memory: 8 `MEM+` (as RP-2: sg d2 WP-01 scratch 364 → 620 / 805 → 1064 MiB; 6 dsg b0 WP-02
  slot arrays +1.1…+5.1 MiB), 3 `MEM−` (dsg b1 d20 331 → 218 MiB, d15 234 → 150 MiB, mivec d10
  17.7 → 17.1 MiB). rp-2 → rp-3 per case geomean 0.995 (cross-session). Floors 10.3 / 10.3 MiB.

### Where the time goes (rp-3)

| group | share of the suite | of which |
|---|---|---|
| quad/dsg | **46.2 %** | b0 39.8 % · b1 6.4 % |
| quad/sg | 23.9 % | |
| interp | 14.8 % | |
| interplin | 11.8 % | |
| mivec | 3.3 % | operator 3.2 % · generation 0.04 % |

Longest cases: `quad/dsg/cc-uq/b0/d10/L7` 6.79 s, `quad/dsg/equi-exp/b0/d10/L7` 5.40 s (together
31.7 % of the suite), `interplin/.../d10/L5/p32` 2.47 s, `quad/sg/equi-sin/b0/d7/L7` 2.42 s,
`interp/sg/cc/b0/d10/L2/p8` 1.99 s, `interplin/.../d8/L5/p256` 1.53 s, `interp/sg/cc/b0/d5/L6/p64`
1.45 s, `quad/dsg/cc-uq/b0/d7/L10` 1.44 s, `quad/sg/cc-uq/b0/d10/L4` 1.31 s, `interp/sg/cc/b0/d7/L4/p16`
1.26 s, dsg b1 d20 / d15 1.23 / 1.22 s, sg cc d2 L20 1.20 s. mivec: d5 0.74 s, d10 0.48 s.

### Hot spots per operator (profiles, 16 threads; RP-2 values in brackets)

Details and the inline-chain method: `results/RP-3/profile-splits.md`.

| case (rp-3 total) | top shares |
|---|---|
| `quad/dsg/equi-exp/b0/d10/L7` (5.40 s) | row loop **43.2 %** [43.1] = `updateCoeffSums` 14.5 · `compRowWeights` 11.6 · row + advance + lambda 11.6 · call 5.4 + `_M_invoke` 1.4 · integrand 52.4 % [52.5] · memset 2.6 % |
| `quad/dsg/cc-uq/b0/d10/L7` (6.79 s) | row loop 33.1 % [32.8] = 10.8 / 8.5 / 9.4 / 4.4 + 1.2 · integrand 63.3 % [63.6] |
| dsg b0 d7 equi / cc (1.14 / 1.44 s) | row loop 43.3 / 33.8 % [42.9 / 33.9] · integrand 48.2 / 58.7 % |
| `quad/dsg/equi-exp/b1/d20/L6` (1.23 s) | integrand 51.9 % [52.8] · row loop 21.1 % [21.3] · projection builder 13.1 % [13.6] · libgomp 2.8, OpenBLAS 2.7 |
| `quad/dsg/equi-exp/b1/d15/L7` (1.22 s) | integrand 55.2 % [55.6] · row loop 24.9 % [24.8] · builder 9.0 % [9.6] |
| `quad/sg/*` | equi-exp/b0/d10/L4 `processTensorGrid` 25.2 % [24.9] (rows 16.1, call 7.1, weight products 1.7); equi-sin/b0/d7/L7 integrand 91.4 / kernel 6.3 %; cc-uq/b0/d10/L4 77.7 / 18.6 %; b1/d20/L5 66.8 / 12.7 % + OpenBLAS 7.5 + libgomp 6.6 %; cc-uq/b0/d2/L20 CC weights ≈ 24.8 % [≈ 24] + kernel 23.1 % [21.9] |
| `interp/*` | cc d10 / d7 / d5: `interpolateFirstDim` 19.1 / 17.8 / 20.0 % [18.9 / – / 19.9] (incl. `getGridPoint` 5.6 / 7.4 / 8.5) + barycentric 3.5 / 4.8 / 6.0 %; cheb1 d5: generic weights + `log`/`exp` 24.8 % [24.0], allocations 7.2 %, libgomp 21.3 % [18.9] |
| `interplin/*` | `computeNeighborGPWithWeight` 20.5 / 17.6 % [19.9 / 16.5], `interpolate` 7.6 / 8.2 % (d10 / d8); integrand 66.7 / 66.6 % |
| `mivec/...` d5 / d10 | integrand 76.9 / 70.2 % · `processTensorGrid` 15.2 / 11.8 % · libgomp 3.6 / 8.9 · OpenBLAS 3.0 / 6.4 % · generation symbols ≤ 0.2 % [closure 77.5 % at d10] |
| `mivec/...` d15 / d20 | spinning threads: libgomp 47.0 / 50.6 %, OpenBLAS 29.0 / 39.7 % (cold first call, below) [closure 96.1 / 97.2 %] |

Observations:
- **Unchanged code, unchanged shares**: quad/dsg, quad/sg, interp and interplin are within ≈ 1
  point of RP-2 (no LTO shift of unchanged code this time, unlike the closure in RP-2).
- Absolute (shares × rp-3 medians): DSG b0 d7/d10 row loop **5.55 s** [5.53], per-row trie work
  **3.30 s** [3.3], dispatch 0.92 s [0.9]; b1 row loop 0.56 s, builder 0.27 s [≈ 0.31], dispatch
  0.13 s; quad/sg dispatch ≈ 0.45–0.55 s (0.29 s in the profiled cases) + mivec 0.11 s;
  `interpolateFirstDim` + barycentric 0.73 s at d ≥ 7; corner loop 1.09 s (d8 + d10).
- `libsgppbase.so` ≤ 0.06 % at d ≥ 7 (WP-23: ≤ 0.09 %).

### WP-29 kernels: the "before" picture

| kernel (WP-29 step) | case | kernel share | dispatch inside | integrand |
|---|---|---|---|---|
| SG row loop `processTensorGrid` / `sumOverRows` (a) | quad/sg equi-exp b0 d10 / cc-uq b0 d10 / equi-sin b0 d7 / equi-exp b1 d20 | 25.2 / 18.6 / 6.3 / 12.7 % | 9.0 / 6.7 / 2.7 / 5.1 % | 70.3 / 77.7 / 91.4 / 66.8 % |
| SG row loop in mivec (a) | mivec d5 / d10 | 15.2 / 11.8 % | 10.2 / 6.9 % | 76.9 / 70.2 % |
| DSG row loop `forEachGPWithGlobalWeight` (b) | dsg equi / cc b0 d10, equi / cc b0 d7 | 43.2 / 33.1 / 43.3 / 33.8 % | 6.8 / 5.6 / 7.3 / 6.0 % | 52.4 / 63.3 / 48.2 / 58.7 % |
| DSG row loop (b) | dsg b1 d20 / d15 | 21.1 / 24.9 % (+ builder 13.1 / 9.0 %) | 4.6 / 5.7 % | 51.9 / 55.2 % |
| `interpolateFirstDim` + barycentric (c) | interp cc d10 / d7 / d5 | 22.6 / 22.6 / 26.0 % | 2.5 / 1.1 / 1.8 % | 70.7 / 70.7 / 67.2 % |
| generic barycentric formula (c) | interp cheb1 d5 | weights 24.8 + allocations 7.2 + `interpolateFirstDim` 7.3 % | 0.6 % | ≈ 24 % |
| corner loop `computeNeighborGPWithWeight` + `interpolate` (c) | interplin d10 / d8 | 28.1 / 25.8 % | 0.7 / 0.8 % | 66.7 / 66.6 % |

A vector run with m outputs multiplies the integrand part by m and keeps the per-point framework
work (trie weights, row odometer, `getGridPoint`, corner weights) once per point; the larger the
kernel share, the larger the vector gain (WP-24: DSG 1.89–2.77x, SG 1.33–2.56x at m = 32).

### mivec after WP-03 (`results/RP-3/mivec-generation-split.md`)

- The group is **operator-bound**: operator 1.241 s, generation 13.8 ms (1.1 %).
- Generation split (scratch program, same MI sets, 16 threads, warm), d10: closure 0.74 ms (10 %),
  **CT coefficients 4.82 ms (64 %)**, filter + partition 1.38 ms (18 %), tensor-grid
  materialization 0.61 ms (8 %); d15 / d20: CT coefficients 70 / 71 %. The CT coefficients scale
  only 1.7–3.8x from 1 to 16 threads (d10 14.8 → 4.8 ms).
- 13.8 ms = 0.036 % of the suite: no WP. For dimension-adaptive refinement the incremental update
  of the CT coefficients would be the relevant part.

### OpenBLAS pool: cold first call (`results/RP-3/openblas-cold-start.md`)

Diagnostic with `OPENBLAS_NUM_THREADS=1` (no code change), 16 threads:
- The judged `total` (after a warm-up) is unchanged (0.97–1.02).
- The **first operator call of a process** is **+63…+130 ms** slower with the pool:
  - mivec d20 135.7 vs. 6.2 ms (22x);
  - interp equi d3 169 vs. 54 ms;
  - dsg b0 d10 5476 vs. 5408 ms.
- Process wall time +56…+135 ms; `--list` (libraries only) only +2–3 ms.
- Mechanism (`strace`): the 15 OpenBLAS threads busy-wait after their start; OpenMP barrier
  wake-ups then complete only every scheduler tick (4 ms) until the pool sleeps.
- The "OpenBLAS x %" samples in short-case profiles are this warm-up spinning.
- Relevant for every one-shot process: C++ programs, Boost tests, presumably Python scripts.

### Micro-benchmarks (rp-3, `run micro` filtered, 1 thread; RP-2 in brackets)

Calibration micro 1.032 (RP-2 0.994), so +1–3 % across the board is machine state.

| case | rp-3 [rp-2] |
|---|---|
| micro/quad/process_tg/equi/b0/d10/L4 vs. micro/sol/quad_tg/equi/b0/d10/L4 | 21.98 vs. 24.82 ns/point [21.84 vs. 24.10] |
| micro/dsg/process_delta_tg/equi/b0/d10/L7 | 26.50 ns/point [26.12] = 1.21x the SG kernel [1.20] |
| micro/dsg/process_delta_tgs/equi/b0/d10/L6/s64 · b1/d20/L6/s256 · b1/d15/L7/s128 | 28.62 · 48.77 · 33.40 ns/point [28.3 · 48.5 · 33.3] |
| micro/dsg/sub_tries/equi/b1/d20/L6/s256 · prepare/equi/b1/d20/L6 | 20.03 ms [19.65] · 63.9 ms [65.7] |
| micro/quad/process_tg/cc/b0/d2/L16 vs. equi/b0/d2/L16 | 64.3 vs. 15.6 ns/point (CC weights per grid → WP-05) |
| micro/interp/global_tg/cc/b0/d5/L6 · cheb1/b0/d5/L4 | 108.7 · 194.4 ns/point [107.7 · 192.1] |
| micro/interp/barycentric_1d/generic/n65 vs. opt_cc/n65 | 580 vs. 3.1 ns/node [577 vs. 3.0] |
| micro/interplin/tg/equi/b1/d8/L5 | 167.8 ns/corner [169.3] |
| micro/mivec/downwards_closure/d10/S12/n1000 · d15/S10/n300 · d20/S7/n300 | 573 · 92 · 41 µs (WP-03-before: 12.7 · 15.0 · 15.8 s, `ab micro`) |
| micro/mivec/ct_coeffs/d10/S12/n1000 | 15.8 ms [15.6] |
| micro/gen/sparse_grid/cc/b1/d20/L5 · complete_mis_with_coeffs/d20/L6 | 69.7 · 10.1 ms [68.4 · 9.4] |

### Findings → work packages (RP-3)

Re-ranking with expected savings: summary `summaries/RP-3-reprofiling.md` ("Profile shift /
follow-ups"). In short:
- The estimates of WP-04 (1.5–2.5 s), WP-17 (≈ 1–1.5 s), WP-06 (0.6–0.7 s), WP-08 (≈ 0.5 s),
  WP-21 (0.1–0.2 s) and WP-05 (0.5–0.8 s) stand.
- MI-set generation is finished as a runtime topic (0.04 % of the suite).
- WP-10 gets new decision data: the cold first call (+63…+130 ms per process).
- WP-32 / WP-33 keep their ranks.
- No new runtime hot spot.

## Exploration WP-36: interpolation operators

Work session WP-36, 2026-11-11 (measurement only). Code: HEAD 82e48913a (= snapshot `WP-36`,
after WP-29c/d and the owner's refactor into `tools/operators/{global,linear}_interpolation/`).
Judged configuration, boost off, `calibrate` OK (e2e 1.008 / 1.001, micro 1.001 / 1.001),
refcheck OK. Reports in `results/WP-36/` (`exploration.md` = full derived report; raw runs,
17 profiles + splits, driver output, micro runs, front-end counters, allocation counts, scripts).
New unprotected benchmarks (kept): `perf_interp_explore.cpp` (driver: counts, speed-of-light
floors and prototypes on the 12 e2e problems), `perf_interp_sol.hpp` (shared speed-of-light
loops), micro cases `micro/sol/{interp_tg,interp_tg_integrand,interplin_tg,
interplin_tg_integrand}/...` and `micro/sol/barycentric_1d/generic_cached_weights/n{9,65}`
(A/A on the 15 existing interp/interplin/sourcefunc/sol cases: all noise, sum 1.001x).

### Where the time goes (16 threads)

interp 5.70 s (d ≥ 7 3.25 s; cc 5.10 s), interplin 4.51 s (d ≥ 7 3.96 s) — unchanged since
rp-3. Large cases scale 9.7–10.9x from 1 to 16 threads (near the 8-core + SMT bound); the short
ones are region-bound (1 → 16 t: interplin d2 1.95x at 6.8 µs per call with 71 % libgomp, equi d3
3.4x, cheb1 d3 3.8x, cc d2 6.1x; capping threads would save ≈ 0.05 s in total).

| case (16 t) | integrand | operator kernel | barycentric / generic weights | libgomp |
|---|---|---|---|---|
| interp cc d10 / d7 / d5 | 73.5 / 71.6 / 67.8 % | 16.6 / 17.1 / 19.8 % (`getGridPoint` 5.7 / 7.8 / 8.5) | 3.4 / 4.5 / 5.7 % | 3.9 / 3.8 / 4.2 % |
| interp cheb1 d5 / d3, equi d3 | 23.9 / 4.9 / 4.0 % | 6.6 / 1.7 / 1.3 % | weights + `log`/`exp` 28.1 / 24.5 / 14.6 %, allocations 6.8 / 1.3 / 1.2 % | 27.1 / 55.8 / 54.8 % |
| interplin d10 / d8 / d5 | 66.3 / 66.4 / 57.9 % | 27.3 / 24.5 / 25.8 % (`computeNeighborGPWithWeight` 20.6 / 16.8 / 15.1) | – | 3.9 / 6.5 / 9.9 % |
| interplin d2 | 3.4 % | 9.9 % | – | 71.0 % |

Node regeneration ≤ 1.4 % (cc d2 only), `hasTrivialResult` 0.6–1.3 %, per-point call ≤ 1.7 %
(4.0 % cc d2). Allocations per call: 2d + 3 per TG (cc 203–6387), generic formula + 3 per 1D call
(cheb1 d5 205,833); interplin 35. Front-end: interplin d10 op-cache misses 15.4 per 1000 accesses
(RP-2: 3.1; placement), 6.6 % stall cycles; others 0.9–2.8 %.

### Speed of light and prototypes (`perf_interp_explore`, 16 t, results = api within round-off)

| lever (no API change unless noted) | measured | saving (12 cases) | d ≥ 7 |
|---|---|---|---|
| global kernel: premapped nodes, odometer, scratch reused (WP-06) | cc 1.12–1.24x; within 1.07–1.14x of the integrand-only floor | 0.64 s | 0.42 s |
| generic weights cached per TG (WP-07) | cheb1 d3 10.3x, cheb1 d5 2.62x, equi d3 6.73x | 0.42 s | – |
| corner loop: Gray code, doubling weight table, premapped neighbors (WP-08) | interplin d5–d10 1.26–1.32x; = integrand-only floor | 1.01 s | 0.91 s |
| global: every distinct point once per call (DSG-indexed values, gather per TG; nested families) | cc 1.69–3.90x (d10 1.97 → 0.73 s, d7 1.26 → 0.32 s, d5 1.44 → 0.39 s) | 3.45 s | 2.19 s |
| interplin: every distinct corner once per call | estimate only: evaluations ÷ 8.30 / 6.97 / 6.73 (d10 / d8 / d5) | ≈ 2.3–3.0 s | ≈ 2.1–2.8 s |
| multi-point API (TG once, then p collapses; new API) | cc 6.3–10.6x, + dedup 7.6–12.9x; generic 1.4–1.9x (19.5–58.8x with cached weights) | 0 on the judged suite (single-point API) | – |
| WP-26 hashed cache (`CachedSourceFunc`) | 0.41–0.94x despite hit rates 0.59–0.998 (lookup > `cosProd`) | – | – |

- Interplin reuse is across tensor grids within one call (÷ 1.94–8.30), not across query points:
  distinct corners per TG over all p points ÷ 1.07 (d10) … 2.97 (d5). Distinct corners per call =
  Σ_{|λ|≤L} 2^{#zeros(λ)} (370,688 at d10 L5): a deltas structure per query point.
- Vector m = 1 (0.82–0.98x / 0.89–1.01x) comes from vector-only code (multi-output formula +
  out-of-line `hasTrivialResult`, span handler, m-loops); all levers above apply to both
  value-type instantiations.

### Findings → work packages (WP-36)

Details and ranking: `summaries/WP-36-interpolation-exploration.md`. WP-06 / WP-07 / WP-08 are
confirmed (WP-07 and WP-08 at twice their estimates); the largest lever without an API change is
evaluating each distinct point once per call (proposed new WPs "WP-45" global, "WP-46" linear;
both need owner decisions on memory and structure); WP-09's multi-point API gains only for new-API callers and
should build on WP-45's value store; WP-17 has no interpolation part.

## Re-profiling RP-4

Work session RP-4, 2026-11-13. Code: 6ac45a05d (= `rp-4` snapshot; since RP-3 the accepted
WP-29a–d, WP-26/27/28/40 (caching, judged suite unaffected), WP-08, WP-47, WP-45 (+ judged cases
`interplin/dsg`, `interp/dsg`), WP-50, WP-06, WP-52). Judged configuration, boost off,
`calibrate` OK (e2e 1.001 burst / 1.000 sustained, micro 1.003 / 0.999). Reports in `results/RP-4/`:
- A/Bs: `e2e.md/.json` (full suite baseline → rp-4), `e2e-rp-3-vs-rp-4-quad-mivec.md/.json`
  (unchanged groups, direct), `e2e-binary-placement.md/.json` (hybrid snapshot, below),
  `placement-{micro,e2e,opcache}.md` (+ `.json`; `sumOverRows` alignment check, patch
  `sumoverrows-aligned64.patch`, reverted);
- `micro-run.md/.json` (93 classic cases), `thread-scan/` (low-d cases at 1 / 4 / 16 t);
- derived: `groups.md`, `profile-splits.md`; `profiles/` (31 top lists + splits);
- scripts: `groups.py`, `run_profiles.sh`, `summarize_profiles.py`, `opcache_stat.py`,
  `thread-scan/table.py` (the split itself: `../RP-3/profile_split.py`).

### Cumulative progress baseline → rp-4

Full e2e A/B (`ab e2e baseline rp-4`, 48 cases, 38 in both, 5 rounds, foreign load ≤ 0.3 %, rounds
226 s each). rp-3 = the RP-3 report (other session):

| group | baseline | rp-3 | rp-4 | baseline → rp-4 | rp-3 → rp-4 | d ≥ 7: baseline → rp-4 | peak RSS geomean | share of rp-4 |
|---|---|---|---|---|---|---|---|---|
| quad/sg (13) | 22.28 s | 9.20 s | 9.24 s | 2.41x | 0.996x | 18.50 → 6.89 s (2.68x) | 1.083 | 24.2 % |
| quad/dsg (9) | 26.72 s | 17.75 s | 17.83 s | 1.50x | 0.995x | 26.12 → 17.27 s (1.51x) | 0.984 | 46.7 % (b0 40.3, b1 6.4) |
| interp/sg (8) | 6.60 s | 5.70 s | **4.24 s** | 1.56x | **1.345x** | 3.70 → 2.63 s (1.41x) | 0.935 | 11.1 % |
| interplin/sg (4) | 4.97 s | 4.55 s | **3.52 s** | 1.41x | **1.293x** | 4.36 → 3.05 s (1.43x) | 1.016 | 9.2 % |
| mivec (4) | 9.33 s | 1.26 s | 1.34 s | 6.97x | 0.940x | 7.12 → 0.51 s (13.9x) | 1.024 | 3.5 % |
| **common (38)** | **69.89 s** | **38.45 s** | **36.16 s** | **1.933x** | **1.063x** | 59.80 → 30.36 s (1.97x) | **1.014** | 94.7 % |
| interp/dsg (6, new) | – | – | 0.82 s | – | – | – | – | 2.1 % |
| interplin/dsg (4, new) | – | – | 1.20 s | – | – | – | – | 3.1 % |
| **suite (48)** | | | **38.17 s** | | | | | 100 % |

- Verdicts (`total`, common cases): 37 faster, 1 within noise (`interplin/sg/equi/b1/d2/L16`,
  0.986x; WP-08 left d2 unchanged), **0 SLOWER**. Longest: dsg b0 d10 cc / equi 6.85 / 5.37 s (31.9 % of the suite),
  `quad/sg/equi-sin/b0/d7/L7` 2.40 s, interplin/sg d10 1.85 s, interp/sg cc d10 1.63 s.
- New cases (absolute, 16 t): interp/dsg cc d10 / d7 / d5 / d3 / d2 0.393 / 0.149 / 0.171 /
  0.043 / 0.052 s, equi d3 6.5 ms; interplin/dsg d10 / d8 / d5 / d2 0.435 / 0.392 / 0.186 /
  **0.184 s** (SG d2: 0.111 s).
- Peak memory: 12 `MEM+`, 4 `MEM−`. As at RP-3: sg d2 (WP-01 scratch) equi 364 → 620 MiB, cc
  799 → 1079 MiB; 6 dsg b0 (WP-02 slots) +1.8…+6.1 MiB; dsg b1 d20 331 → 218 MiB, d15 231 →
  151 MiB (`MEM−`). New: interp/sg cc d10 23.7 → 12.2 MiB, d7 13.0 → 12.2 MiB (`MEM−`, WP-06),
  cc d2 14.9 → 16.1 MiB (WP-06); small `MEM+` of +0.6…+2.7 MiB (quad/sg equi d5, cc d3, mivec
  d5; process floor 10.2 → 10.4 MiB). Direct rp-3 → rp-4 on quad + mivec: geomean 1.012, 3 small
  `MEM+` (≤ +0.5 MiB).

### Unchanged code, changed timings: the benchmark binary

Direct A/B `rp-3` vs. `rp-4` on the groups without operator changes (`^(quad|mivec)/`, 26 cases):
sum 0.994x (−0.17 s); SLOWER: dsg b0 equi d3 / d5 / d7 0.962 / 0.961 / 0.966, dsg cc d10 0.990,
sg cc d2 0.954, mivec d5 0.931; the rest noise. The earlier WP reports locate the step between
`WP-45-after` (equi d7 1.146 s) and `WP-50-before` (1.172 s), i.e. at the commit that added the
judged `interp/dsg` cases to `perf_e2e.cpp` (protected). Hybrid snapshot `rp-4-binWP45` (rp-4
libraries + the `WP-45-after` `perf_e2e`, same public API): vs. rp-4 dsg equi d5 **1.036**
[1.029, 1.044], d7 **1.022** [1.016, 1.027], mivec d5 **1.063** [1.008, 1.121]; d3, cc d10, sg cc
d2 noise (`e2e-binary-placement.md`). Integrand placement in the benchmark binary:
`perf::expSum` starts at 64-byte-line offset 16 (rp-3, WP-45-after) vs. 48 (WP-50-before, rp-4).
Consequence: cross-snapshot comparisons that also change `perf_e2e` carry ±2–6 % on cheap
integrands (`exp`); baseline → rp-4 understates the DSG equi gains by ≈ 2–4 %. Not a combigrid
lever (protected file).

### Where the time goes (rp-4)

Profiles of 31 cases (16 t; ≥ 1 per group, high d first; `profile-splits.md`). Absolute times =
share × rp-4 median `total`. [RP-3 shares in brackets.]

| case (rp-4 total) | integrand | operator (inline split) | libgomp / OpenBLAS / other |
|---|---|---|---|
| quad/dsg/equi-exp/b0/d10/L7 (5.37 s) | 52.5 % [52.4] | row loop **43.0 %** [43.2] = `updateCoeffSums` 14.1 · `compRowWeights` 11.1 · row + advance 10.4 · dispatch 7.4 | 0.5 / 0.4, libc 2.2 |
| quad/dsg/cc-uq/b0/d10/L7 (6.85 s) | 63.9 % [63.3] | row loop 32.4 % [33.1] = 10.6 / 8.3 / 7.7 / 5.8 | libc 1.6 |
| quad/dsg equi / cc b0 d7 (1.17 / 1.44 s) | 49.8 / 59.0 % | row loop 41.5 / 33.6 % [43.3 / 33.8] | 1.8 / 1.8 |
| quad/dsg/equi-exp/b1/d20/L6 (1.21 s) | 52.1 % [51.9] | row loop 20.9 % [21.1] · builder 13.6 % [13.1] (`addChildren` 12.4) | 2.9 / 2.1 |
| quad/dsg/equi-exp/b1/d15/L7 (1.23 s) | 54.8 % [55.2] | row loop 25.0 % [24.9] · builder 9.4 % [9.0] | 2.7 / 2.2 |
| quad/dsg/equi-exp/b0/d3/L16 (0.096 s) | 39.1 % | row loop 25.2 % | **23.0** / 5.9 (6.4x on 16 t) |
| quad/sg equi-exp d10 / cc-uq d10 / equi-sin d7 / b1 d20 | 72.7 / 79.8 / 92.2 / 70.2 % | `sumOverRows` (now out of line) 22.7 / 16.3 / 5.6 / 14.0 % [`processTensorGrid` 25.2 / 18.6 / 6.3 / 12.7] | b1 d20 6.2 / 4.0 |
| quad/sg/cc-uq/b0/d2/L20 (1.24 s) | 32.8 % | CC weights (kissfft 14.5, `genWeightsFFT` 3.3, sincos/cos 5.1, `cexp` 1.1, resize/memmove 1.2) ≈ **25.2 %** [≈ 24.8] · kernel (page faults, zero fill) 23.3 % + `DataVector` 2.2 · `sumOverRows` 5.1 | 4.7 / 4.9 |
| quad/sg/equi-exp/b0/d2/L20 (0.44 s) | 53.6 % | `sumOverRows` 10.7 · kernel 16.0 + `DataVector` 4.2 | 8.0 / 5.9 |
| interp/sg cc d10 / d7 / d5 | **88.9 / 88.2 / 86.9 %** [70.7 / 70.7 / 67.2] | `sumOverRows` 3.6 / 4.8 / 5.7 % [`interpolateFirstDim` + barycentric 22.6 / 22.6 / 26.0] | 4.5 / 3.7 / 4.6 |
| interp/sg cheb1 d5 / cc d2 | 73.9 / 45.2 % | `sumOverRows` 5.3 / 4.8; generic weights + `log` ≈ 1.1 % [24.8] | **13.5 / 43.2** |
| interp/dsg cc d10 / d7 / d5 | 81.4 / 79.0 / 72.8 % | row loop 6.7 / 10.2 / 13.5 % | 6.2 / 3.1 / 4.0 |
| interp/dsg cc d2 / equi d3 | 40.2 / 22.7 % (equi: of which the weights' `log` ≈ 10) | row loop 9.7 / 3.8; equi: `barycentricFormulaWeights` 2.9 + builder 2.6 | **39.2 / 56.6** |
| interplin/sg d10 / d8 / d5 | **86.8 / 84.0 / 72.7 %** [66.7 / 66.6 / –] | `sumOverCorners` 6.0 / 6.5 / 8.2 (+ d5 neighbors 3.9) [corner loop 28.1 / 25.8] | 4.5 / 5.9 / 10.1 |
| interplin/dsg d10 / d8 / d5 | 44.6 / 39.2 / 21.0 % | `gatherCorners` 20.4 / 20.0 / 20.4 · `markCorners` 17.2 / 17.5 / 22.5 · `evaluateMarked` 3.8 / 4.0 / 3.3 | 8.9 / 12.4 / 20.3 |
| interplin/dsg d2 (0.184 s) | 7.3 % | 21.3 % (evaluate / gather / mark / prepare) | 30.6 / **32.2** (1 t: 0.180 s) |
| mivec d5 / d10 | 78.1 / 73.5 % | `sumOverRows` 14.6 / 11.6 % [15.2 / 11.8] | 3.1 / 8.2 |

Absolute:
- **quad/dsg b0 d7/d10**: row loop **5.50 s** [5.55], per-row trie work 3.21 s [3.30], dispatch
  0.98 s [0.92]; b1 d15 + d20: row loop 0.56 s, builder **0.28 s** [0.27], dispatch 0.13 s.
  Shares unchanged within ≈ 1 point (LTO recompiles left the row loop alone).
- **quad/sg**: shares unchanged (WP-06 moved `sumOverRows` out of line; it now appears as its own
  symbol instead of `processTensorGrid`). sg d2: CC weights 0.31 s, page faults / zero fill
  0.33 s (cc) + 0.09 s (equi), libgomp + OpenBLAS 0.18 s.
- **interp/sg is at the integrand floor**: operator kernel 0.19 s over all 8 cases, libgomp
  0.23 s (mostly the short cases); micro `interp/global_tg` vs. `sol/interp_tg_integrand`
  (integrand only): cc d10 1.041x, d5 1.025x, d2 1.082x, cheb1 d5 1.076x.
- **interplin/sg is at the floor**: kernel 0.24 s, libgomp 0.19 s; micro `interplin/tg` vs.
  `sol/interplin_tg_integrand`: d8 1.003x, d5 1.019x, d10 0.894x (faster than the reference loop).
- **interplin/dsg**: gather + mark **0.40 s** (d10 0.16, d8 0.15, d5 0.08 s), libgomp 0.13 s;
  **d2 is serial**: 0.180 s at 1 t, 0.183 s at 16 t (SG d2 0.215 s at 1 t, 0.110 s at 16 t).
- interp/dsg: row loop 0.07 s over all cases.
- WP-07's remaining target is ≈ 2–3 ms per suite pass (cheb1 d5 weights + `log` 1.1 % of 117 ms;
  dsg equi d3 log + weights ≈ 14 % of 6.5 ms).

### Low-d thread scan (`thread-scan/table.md`, 1 / 4 / 16 t, 1 sample)

1 → 16 t: sg cc d2 3.95x, sg equi d2 5.26x, dsg equi d3 6.39x, interp sg / dsg cc d2 6.48 /
6.53x, interp/dsg equi d3 4.11x, interplin/sg d2 1.96x (4 t as fast as 16 t), **interplin/dsg
d2 0.99x** (serial: per-call fixed cost ≈ 11 µs for 16384 calls). Every other case is fastest at
16 t: capping threads gains nothing.

### Placement check: `[[gnu::aligned(64)]]` on `weighted_sum::sumOverRows` (owner, from WP-52)

Experimental snapshot `rp-4-sor-a64` (patch `results/RP-4/sumoverrows-aligned64.patch`, both
instantiations; scalar 0x832f0 (offset 48) → 0x83380 (0), vector 0x83b10 (16) → 0x83bc0 (0);
`.text` +176 B; `perf_e2e` / `perf_micro` byte-identical; reverted, rebuilt lib byte-identical
to rp-4):
- micro (26 cases, 5 rounds): sum 1.000x; `interp/sg/cc/b0/d8/L2` 0.995 [0.985, 1.005] (not
  recovered); SLOWER `quad/process_tg/equi/b0/d10/L4` 0.987, `cc/b0/d10/L4` 0.993; rest noise.
- e2e `^(interp|quad)/sg/` (21 cases, 8 rounds): sum **0.994x** (−79 ms); interp/sg all noise
  (`cc/b0/d10/L2/p8` 0.997 [0.978, 1.016]); **5 quad/sg SLOWER** (equi-exp b0 d5 / d7 / d10 0.989
  / 0.991 / 0.992, b1 d10 0.983, cc d7 0.995); memory 1.002.
- Counters (3 alternating processes): identical instructions; op-cache misses e2e interp cc
  d10 −11 % (cycles +0.1 %), quad equi d10 +2.4 % (cycles +0.5 %), b1 d10 −1.9 % (cycles
  +1.0 %); micro interp d8 +15 %, quad d10 +21 %.
- Verdict: no gain on interp/sg, a small loss on quad/sg → **no WP**. The WP-52 shift
  (0.990x on one case) is the ±1–4 % placement band, and line alignment does not control it.

### Findings → work packages (RP-4)

Re-ranking with expected savings: `summaries/RP-4-reprofiling.md` ("Profile shift / follow-ups").
In short: interp/sg and interplin/sg are at the integrand floor (no operator lever ≥ 0.2 s left);
quad/dsg b0's row loop (5.5 s, 14 % of the suite) stays the largest operator pool; WP-07 has no
judged target left (≈ 0.003 s); WP-49 is confirmed (gather + mark 0.40 s) and should include the
serial interplin/dsg d2 (0.07 s vs. SG); WP-05 (0.5–0.7 s at d ≤ 3) and WP-21 / WP-44 /
WP-19 / WP-51 estimates stand or narrow; no alignment WP.

## Re-profiling RP-5

Work session RP-5, 2026-11-15. Code: 3261399ec (= `rp-5` snapshot; since RP-4 the accepted WP-18
(tensor-grid storage: node tables + SoA) and WP-05 (shared lazily filled 1D weight table
`misc::QuadWeightTable`, in-place CC rule)). Judged configuration, boost off, `calibrate` OK (e2e
1.019 burst / 0.999 sustained, micro 0.998 / 1.002). Reports in `results/RP-5/`:
- A/Bs: `e2e.md/.json` (full suite baseline → rp-5), `e2e-rp-4-vs-rp-5.md/.json` (full suite,
  direct, same session), `e2e-wp05before-vs-rp-5-dsg-d10.md/.json` (8 rounds, WP-05's DSG
  effect), `micro-rp-4-vs-rp-5.md/.json` (49 hot-spot cases);
- `opcache.md` (+ `opcache-wp05after-symbols.txt`), `timeline/` (per-thread timelines),
  `cc-fft-variants.txt` (+ `cc_fft_variants.cpp`), `heap/heap-summary.txt`;
- derived: `groups.md`, `profile-splits.md`, `profiles/` (33 top lists + splits);
- scripts: `groups.py`, `run_profiles.sh`, `summarize_profiles.py`, `opcache_stat.py`,
  `timeline.py`, `heap/heap_summary.py` (the split itself: `../RP-3/profile_split.py`). Raw perf /
  heaptrack data: `.work/profiles/RP-5/` (git-ignored).

### Cumulative progress baseline → rp-5

Full e2e A/B (`ab e2e baseline rp-5`, 48 cases, 38 in both, 5 rounds, foreign load ≤ 0.9 %, rounds
224–226 s) and direct `ab e2e rp-4 rp-5` (48 cases, 5 rounds, ≤ 0.7 %). [RP-4 report values in
brackets.]

| group | baseline | rp-4 (direct A) | rp-5 | baseline → rp-5 | rp-4 → rp-5 | d ≥ 7: baseline → rp-5 | peak RSS geomean baseline → rp-5 (rp-4 → rp-5) | share of rp-5 |
|---|---|---|---|---|---|---|---|---|
| quad/sg (13) | 22.29 s | 9.21 s [9.24] | **8.62 s** | **2.59x** | **1.069x** | 18.50 → 6.85 s (2.70x) | **0.608** (0.552) | 23.0 % |
| quad/dsg (9) | 26.74 s | 17.82 s [17.83] | 17.83 s | 1.50x | 0.999x | 26.14 → 17.28 s (1.51x) | **0.588** (0.595) | 47.6 % (b0 41.5, b1 6.2) |
| interp/sg (8) | 6.59 s | 4.24 s [4.24] | 4.22 s | 1.56x | 1.005x | 3.70 → 2.62 s (1.41x) | 0.919 (0.996) | 11.3 % |
| interplin/sg (4) | 5.01 s | 3.52 s [3.52] | 3.51 s | 1.43x | 0.998x | 4.38 → 3.03 s (1.44x) | 0.982 (0.985) | 9.4 % |
| mivec (4) | 9.30 s | 1.34 s [1.34] | 1.27 s | 7.33x | 1.017x | 7.05 → 0.51 s (13.8x) | 0.933 (0.925) | 3.4 % |
| **common (38)** | **69.93 s** | **36.13 s** [36.16] | **35.45 s** | **1.973x** | **1.017x** | 59.76 → 30.29 s (1.97x) | **0.724** (0.714) | 94.7 % |
| interp/dsg (6) | – | 0.81 s [0.82] | 0.83 s | – | 0.986x | – | – (0.989) | 2.2 % |
| interplin/dsg (4) | – | 1.18 s [1.20] | 1.17 s | – | 1.014x | – | – (0.979) | 3.1 % |
| **suite (48)** | | **38.12 s** [38.17] | **37.44 s** | | **1.017x** (−0.62 s) | | (0.764) | 100 % |

- baseline → rp-5 verdicts (`total`): 37 faster, 1 within noise (`interplin/sg/.../d2`), 0 SLOWER.
  rp-4 → rp-5: 12 faster, 32 noise, **4 SLOWER**: `quad/dsg/equi-exp/b0/d7` 0.986, `b0/d10` 0.989
  (+77 ms), `interp/dsg/cc/b0/d5` 0.982, `d7` 0.987 (all the DSG row loop; WP-18 measured the same
  0.985–0.986 on dsg b0 and called it placement), `quad/dsg/cc-uq/b0/d10/L7` 0.979 [0.953, 1.005]
  is noise. Faster: sg cc d2 L20 1.560 (1.206 s → 782 ms), sg equi d2 L20 1.310, cc d3 1.133, dsg
  b1 d20 / d15 1.067 / 1.049, sg b1 d20 / d15 1.099 / 1.037 (WP-18 generation), interplin/dsg d5
  1.033.
- Longest cases: dsg b0 d10 cc / equi 6.89 / 5.44 s (32.9 % of the suite), sg equi-sin d7 2.40 s,
  interplin/sg d10 1.85 s, interp/sg cc d10 1.61 s, dsg b0 d7 cc / equi 1.45 / 1.19 s, sg cc d10
  1.31 s; sg cc d2 L20 now 0.78 s (gen 70 ms + operator 707 ms).
- New cases (absolute, 16 t): interp/dsg cc d10 / d7 / d5 / d3 / d2 0.399 / 0.151 / 0.175 /
  0.043 / 0.052 s, equi d3 6.5 ms; interplin/dsg d10 / d8 / d5 / d2 0.434 / 0.375 / 0.180 /
  0.178 s (SG d2: 0.110 s).
- **Peak memory**: baseline → rp-5 geomean **0.724** (RP-4: 1.014), 26 `MEM−`, 4 `MEM+` (+0.4–0.5
  MiB on 12-MiB cases: process floor 10.0 → 10.2 MiB). sg cc d2 L20 806 → **309 MiB**, sg equi
  d2 L20 364 → **124 MiB** (110–124: spread 21 %), dsg b1 d20 332 → 83 MiB, d15 231 → 52 MiB, sg
  b1 d20 / d15 60 / 55 → 20 / 18 MiB, dsg b0 d3–d10 −18…−30 % (cc d10 37.4 → 29.8 MiB), interp/sg
  cc d10 24.8 → 12.3 MiB. rp-4 → rp-5: 27 `MEM−`, 1 `MEM+` (`interplin/dsg/.../d2` 20.6 → 21.5
  MiB: WP-18's eager DSG unit table).
- Benchmark binary: hybrid snapshots (RP-4 method) are not possible across WP-18 (the rp-4
  `perf_e2e` uses the removed `SparseGrid` iteration). The integrands keep their 64-byte-line
  offsets (`expSum` 48, `uqIntegrand` 32, `sinProd` 16 in rp-4 and rp-5; only their 4-KiB offsets
  differ), so RP-4's line-offset effect does not apply between rp-4 and rp-5.

### Where the time goes (rp-5)

Profiles of 33 cases (16 t, `profile-splits.md`); absolute = share × rp-5 median `total`. [RP-4
shares in brackets.]

| case (rp-5 total) | integrand | operator (inline split) | libgomp / OpenBLAS / other |
|---|---|---|---|
| quad/dsg/equi-exp/b0/d10/L7 (5.44 s) | 51.8 % [52.5] | row loop **44.0 %** [43.0] = `updateCoeffSums` 14.4 · `compRowWeights` 12.2 · evaluate + addScaled 7.3 · row + advance + dispatch 10.1 | libc 2.0 |
| quad/dsg/cc-uq/b0/d10/L7 (6.89 s) | 63.2 % [63.9] | row loop 33.5 % [32.4] = 11.0 / 9.1 / 5.7 / 7.7 | libc 1.5 |
| quad/dsg equi / cc b0 d7 (1.19 / 1.45 s) | 49.2 / 58.9 % | row loop 43.1 / 34.6 % [41.5 / 33.6] | 1.6 / 1.4 |
| quad/dsg/equi-exp/b1/d20/L6 (1.14 s) | 54.7 % [52.1] | row loop 22.5 % [20.9] · `addChildren` 12.8 % [12.4] | 2.1 / 3.0 |
| quad/dsg/equi-exp/b1/d15/L7 (1.17 s) | 56.4 % [54.8] | row loop 26.3 % · `addChildren` 8.5 % | 2.0 / 2.8 |
| quad/dsg/equi-exp/b0/d3/L16 (0.095 s) | 39.4 % | row loop 26.6 % | **22.9** / 6.0 |
| quad/sg equi-exp d10 / cc-uq d10 / equi-sin d7 / b1 d20 | 71.8 / 79.6 / 92.0 / 73.5 % | `sumOverRows` 23.6 / 16.7 / 5.8 / 15.1 % [22.7 / 16.3 / 5.6 / 14.0] | b1 d20 5.3 / 4.0 |
| quad/sg/cc-uq/b0/d2/L20 (0.78 s) | 56.4 % [32.8] | `sumOverRows` 8.9 · CC weights ≈ 10.1 (kissfft 5.5, sincos / cos 3.0, `cexp` 0.4, rest 1.2) [25.2] · kernel (page faults) 7.2 [23.3] | **11.0 / 9.0** |
| quad/sg/equi-exp/b0/d2/L20 (0.33 s) | 65.9 % [53.6] | `sumOverRows` 12.3 · kernel 3.2 [16.0] | 11.6 / 6.5 |
| interp/sg cc d10 / d7 / d5 | 88.8 / 87.7 / 87.3 % | `sumOverRows` 3.8 / 5.0 / 5.7 % | 4.7 / 3.8 / 4.1 |
| interp/dsg cc d10 / d7 / d5 | 81.5 / 78.9 / 71.7 % | row loop 7.2 / 10.7 / 14.1 % | 5.7 / 2.6 / 5.0 |
| interp/dsg cc d2 / equi d3 | 39.7 / 23.5 % | row loop 10.5 / 4.4 % | **39.6 / 55.8** |
| interplin/sg d10 / d8 / d5 | 88.1 / 84.3 / 73.0 % | `sumOverCorners` 6.0 / 6.6 / 8.5 | 3.2 / 5.4 / 8.9 |
| interplin/dsg d10 / d8 / d5 | 45.2 / 37.4 / 22.3 % | `gatherCorners` 20.7 / 19.3 / 20.0 · `markCorners` 17.3 / 17.0 / 22.6 · `evaluateMarked` 4.1 / 4.0 / 3.0 | 7.5 / 15.8 / 19.8 |
| interplin/dsg d2 (0.178 s) | 7.4 % | ≈ 21 % | 32.3 / **32.0** |
| mivec d5 / d10 | 78.7 / 73.8 % | `sumOverRows` 13.8 / 12.1 % | 3.4 / 7.9 |

Absolute:
- **quad/dsg b0 d7/d10** (15.0 s, 40 % of the suite): integrand 8.6 s; row loop **5.72 s** [5.50]
  = `updateCoeffSums` 1.88 · `compRowWeights` 1.57 · evaluate + addScaled 0.97 · row + advance +
  dispatch 1.30 s. b1 d15 + d20: row loop 0.56 s, builder (`addChildren`) **0.245 s** [0.28].
- **quad/sg**: integrand-bound above d2 (72–92 %); `sumOverRows` 0.22 (equi d10) + 0.22 (cc d10) +
  0.14 (sin d7) s. sg d2: the CC weights and the page faults left the CPU profile (WP-05); what
  remains is the critical path (below). `micro/quad/process_tg/equi/b0/d10/L4` 14.1 ms vs.
  `micro/sol/quad_tg` 15.9 ms (calibration run): at the floor.
- **interp/sg, interplin/sg**: at the integrand floor as at RP-4 (kernels 3.8–8.5 %).
- **interplin/dsg**: gather + mark **0.39 s** [0.40] (d10 0.165, d8 0.136, d5 0.077, d2 0.014 s);
  d2 still serial (libgomp + OpenBLAS 64 %, 0.178 vs. SG 0.110 s).
- interp/dsg: row loop 0.075 s over all cases; low d region-bound.

### `quad/sg/cc-uq/b0/d2/L20`: critical path (`timeline/`, `cc-fft-variants.txt`)

Per-thread timeline from `perf record -F 4000` samples (no instrumentation; `timeline.py`, 5 ms
bins, the measured call after one warm-up): 41 TGs for 16 threads, `schedule(guided)` in TG order.
- Operator window 725 ms. Useful thread time (integrand + combigrid + FFT + page faults) 4.75 s
  → **balanced ≈ 0.30 s**; the threads idle (asleep) or spin 59 % of the capacity.
- 13 threads finish their TGs after ≈ 250 ms and idle ≈ 450 ms. The thread that meets the
  largest row (n = 2^21+1) first processes a TG (≈ 185 ms), then computes that row (≈ 375 ms:
  FFT + ≈ 25 % page faults of its buffers), then its own TG (≈ 130 ms) = the critical path. A
  second thread computes the 2^20+1 row (≈ 235 ms) and later **waits ≈ 260 ms** in
  `std::call_once` for the largest row (the other TG that shares it). Two threads wait ≈ 240 ms at
  the start for rows computed by others.
- libgomp 11.0 % / OpenBLAS 9.0 % of the profile: OpenBLAS = its 16 pool threads spinning
  ≈ 110 ms in the warm-up call only (outside `total`); libgomp = the barrier spin of the idle
  threads.
- equi d2 L20 (no FFT): operator 310 ms, balanced ≈ 0.24 s, tail ≈ 60–70 ms (TG granularity).

CC weights of the largest rows, 1 thread (`cc_fft_variants.cpp`, `-O3 -march=native`, Eigen
kissfft, median of 5):

| n | today (real FFT of length 2m, HalfSpectrum) | real FFT of length m (b has non-zeros at even indices only: c[j] = b[2j]) | same, plan reused |
|---|---|---|---|
| 2^21+1 | 339 ms | 120 ms (2.82x) | 89 ms (3.82x) |
| 2^20+1 | 151 ms | 54 ms (2.80x) | 38 ms (4.01x) |
| 2^19+1 | 71 ms | 22 ms (3.16x) | 14 ms (4.97x) |
| 2^15+1 | 2.28 ms | 1.04 ms (2.19x) | 0.60 ms (3.80x) |

Weights differ at round-off only (max |Δ| 4.2e-22 at w ≈ 1/m = 4.8e-7). A DCT-I of length m/2+1
(evenness) would halve it again (not measured). Sizing:
- (a) cheaper transform alone: critical path ≈ 185 + 150 + 130 ms → **−0.2…−0.25 s**;
- (c) TGs with the largest rows first (largest-first / LPT order, dynamic schedule) alone:
  ≈ 375 + 130 ms → −0.15…−0.2 s;
- (a) + (c): critical path ≈ 0.28 s < balanced 0.27–0.30 s → operator ≈ 0.33–0.40 s, **−0.3…−0.35 s**;
- (b) parallel FFT: not needed after (a) + (c).
- WP-19 (split TGs into row ranges) then removes the remaining TG-granularity tail: ≈ 0.05 s per
  d2 case (equi d2 ≈ 0.06 s, cc d2 ≈ 0.05 s after WP-56) → ≈ 0.1 s. Same loop and file: **merge
  WP-19 into WP-56** (order first, split only if a tail ≥ 50 ms remains).

### WP-05's `quad/dsg/cc-uq/b0/d10/L7` 0.978 (`opcache.md`)

- **Gone at HEAD**: 8-round A/B `WP-05-before` vs. `rp-5`: cc d10 **1.001** [0.997, 1.005], equi
  d10 1.001 [0.998, 1.003]. Counters (16 t, 1 warm-up + 1 sample, median of 3): op-cache misses
  WP-05-before 3.17e8, **WP-05-after 3.78e9**, rp-5 3.12e8, rp-4 2.99e8; cycles 4.386 / 4.504 /
  4.385 / 4.361e11 at equal instructions (9.85e11). equi d10: misses 2.5e8 in all four snapshots.
- What moved: the hot functions keep their 64-byte alignment and size
  (`forEachGPWithGlobalWeight` scalar instantiation `[[gnu::aligned(64)]]`, 3927 B); only their
  4-KiB offsets change: 0x85700 (WP-05-before) → 0x85ec0 (WP-05-after) → 0x85f00 (rp-5);
  `comp1DWeights` 0x8bbc0 → 0x8c390 → 0x8c3d0, `compRowWeights` 0x852b0 → 0x85a70 → 0x85ab0.
  In WP-05-after, the misses sat in the hot trio `forEachGPWithGlobalWeight` 31 %,
  `uqIntegrand` (perf_e2e) 29 %, libm `exp` 28 % (`opcache-wp05after-symbols.txt`): op-cache set
  conflicts between library, benchmark binary and libm code, which the 64-byte shift since then
  removed. The equi case (`expSum`, other addresses) did not hit it (2.5e8 in all four).
- Not fixable in combigrid without costs elsewhere (depends on absolute addresses of three
  objects, one of them the user's binary) → **no WP**.
- The remaining rp-4 → rp-5 loss on dsg b0 equi d7/d10 (0.986 / 0.989) is not op-cache (misses
  2.44e8 → 2.52e8): cycles +1.25 % at instructions +0.13 % (equi d10). It equals WP-18's measured
  cost on these cases (DSG kernel reads the domain node table + `rowNodes` copy; WP-18 tried
  direct table reads: 20 % slower). Micro `row_loop` cases are bimodal (CIs ±10–20 %);
  `process_delta_tgs/equi/b0/d10/L7` 0.974 (~), `process_tg/*/d10` 0.981 / 0.985 (SLOWER).

### Micro (`micro-rp-4-vs-rp-5.md`, 1 t, 49 hot-spot cases)

Sum 1.025x. Faster: `quad/process_tg/cc/b0/d2/L16` 4.20x, `process_all_tgs/cc/b1/d10/L5` 1.189,
`quadrule/cc_weights` n33 / n1025 / n32769 1.104 / 1.039 / 1.375, `dsg/prepare/equi/b1/d20` 1.151,
`dsg/sub_tries/equi/b1/d20` 1.148, `interp/global_tg/cc/b0/d2/L12` 1.100, `interplin/dsg/d2` 1.037.
SLOWER: `quad/process_tg` equi / cc d10 0.981 / 0.985, `dsg/process_delta_tgs/equi/b0/d10/L6`
0.995, `dsg/row_loop/cc/b0/d7/L10/s64` 0.813 [0.725, 0.912] (bimodal case, equi d7 0.992 ~),
`interplin/dsg/equi/b1/d10/L5` 0.985. New (rp-5 only): `quad/operator/cc/b0/d2/L16` 122.2 ms,
`equi` 101.7 ms, `cc/b1/d10/L5` 44.4 ms, `equi/b1/d20/L4` 106.8 ms.

### Heap composition of the largest peaks (`heap/heap-summary.txt`, heaptrack, 1 call, capped)

- sg cc d2 L20 (RSS 309 MiB, heap peak 222 MB): node tables unit + domain 2 × 33.5 MB (on the
  unit domain both hold the same values), weight-table rows 33.5 MB, FFT temporaries of the
  largest row ≈ 63 MB (input 2m doubles, half spectrum, kissfft twiddles 16.8 MB + real
  twiddles 8.4 MB) plus the concurrent FFTs of the 2^20+1 / 2^19+1 rows.
- sg equi d2 L20 (RSS 110–124 MiB, heap 101 MB): **all of it** node tables (unit + domain 67 MB)
  + weight rows (33.5 MB).
- dsg b1 d20 (83 MiB, heap 71 MB): full MI set 18.4 MB, operator-internal (trie, closure, sub-tries)
  the rest. dsg b0 d10 cc (30 MiB, heap 16 MB): one 9.3 MB site of 1613 small vectors
  (heaptrack names `computeComponentWiseMaxParallel`; LTO folds vector constructors, so the
  attribution is uncertain), sub-trie builder ≤ 3.4 MB. dsg b0 d3 L16 (44 MiB, heap 22 MB): **`DeltaWeightedSumScratch`
  8.4 MB** (16 threads × 512 KiB: WP-57's zero-filled max-TG-size `rowWeights`), operator vectors
  (sub-tries, coefficient lists) 10.7 MB, node tables 2 × 1 MB.
- WP-57 has a judged memory target: ≈ −8 MB on dsg b0 d3 L16 (≈ −19 % RSS; less at d ≥ 5, where
  the per-thread buffers are smaller). New lever:
  share the domain table's rows with the unit table where the mapping is the identity
  ([0, 1] intervals; `mapToDomain` = `fma(x, 1, 0)` = x bitwise) → −33.5 MB on both sg d2 L20
  cases (equi ≈ −30 %, cc ≈ −11 % RSS), generation −(a few) ms.

### Findings → work packages (RP-5)

Re-ranking with expected savings: `summaries/RP-5-reprofiling.md` ("Profile shift / follow-ups").
In short: suite 37.44 s (1.017x since RP-4, 1.973x / memory 0.724 since baseline); quad/dsg b0
(15.0 s, row loop 5.7 s) stays the largest pool; **WP-56 + WP-19 merged** is now the largest
single lever (0.3–0.4 s on sg cc d2 L20); WP-49 (0.15–0.25 s + d2 0.07 s) and WP-21 (0.1–0.15
s) confirmed; WP-05's DSG regression is gone at HEAD (no WP); WP-57: −8 MB on dsg b0 d3
(memory only); new small memory WP: the identity domain table shares the unit rows (−33.5 MB on
sg d2 L20).

## Re-profiling RP-6

Work session RP-6, 2026-11-18. Code: 37a84e1af (= `rp-6` snapshot, in-tree `perf.py build normal`,
`perf.py test --repeat 3` passed). Since RP-5: WP-56 (CC weights: real FFT of length m, eager
largest-first weight table, SG TG loop `guided` → `dynamic`), WP-49 (DSG multilinear interpolation
by sum factorization), WP-76 (judged group `expensive/`, protected `perf_e2e.cpp` edited), WP-73
(cross-call operator data cache control), WP-82 (DSG quadrature cache on by default). Judged
configuration, boost off, `calibrate` OK (e2e 1.004 burst / 0.999 sustained, micro 1.004 / 1.002).
Reports in `results/RP-6/`:
- A/Bs: `e2e.md/.json` (full suite baseline → rp-6), `e2e-rp-5-vs-rp-6.md/.json` (full suite,
  direct), `e2e-expensive-rp-5-vs-rp-6.md/.json` (`expensive/` with `hist-rp-5` = rp-5 libraries +
  WP-76's history driver), `micro-rp-5-vs-rp-6.md/.json` (classic hot-spot filter), `e2e-t1-ramp.json`
  (1-thread runs of 4 `expensive/` cases);
- derived: `groups.md`, `profile-splits.md`, `profiles/` (42 top lists + splits), `schedule-sim.md`
  (TG-loop makespan model from `tg-sizes.jsonl`), `chunk-balance.md`, `cache-bytes.md`,
  `timeline-*.txt`;
- scripts / probes: `groups.py`, `run_profiles.sh`, `summarize_profiles.py`, `timeline.py`,
  `schedule_sim.py`, `tg_sizes.cpp` + `cache_bytes.cpp` (public API, `build_tg_sizes.sh`),
  `chunk_balance.cpp` (internal headers, analysis only). Raw perf data: `.work/profiles/RP-6/`
  and `.work/profiles/*-t16.data` (git-ignored).

### Cumulative progress baseline → rp-6

Full e2e A/B `ab e2e baseline rp-6` (73 cases, 38 in both, 5 rounds, foreign load ≤ 0.4 %, rounds
262–263 s), direct `ab e2e rp-5 rp-6` (48 cases, ≤ 0.2 %) and `ab e2e hist-rp-5 rp-6 --filter
'^expensive/'` (25 cases, ≤ 0.3 %). [RP-5 report values in brackets.]

| group | baseline | rp-5 (direct A) | rp-6 | baseline → rp-6 | rp-5 → rp-6 | d ≥ 7: baseline → rp-6 | peak RSS geomean baseline → rp-6 (rp-5 → rp-6) | share of rp-6 |
|---|---|---|---|---|---|---|---|---|
| quad/sg (13) | 22.30 s | 8.62 s [8.62] | **8.13 s** | **2.74x** | **1.059x** | 18.49 → 6.74 s (2.74x) | **0.577** (0.971) | 22.4 % |
| quad/dsg (9) | 26.74 s | 17.82 s [17.83] | 17.70 s | 1.51x | 1.006x | 26.14 → 17.16 s (1.52x) | 0.594 (1.001) | **48.7 %** (b0 42.4, b1 6.3) |
| interp/sg (8) | 6.60 s | 4.22 s [4.22] | 4.23 s | 1.56x | 0.996x | 3.71 → 2.62 s (1.41x) | 0.927 (1.011) | 11.7 % |
| interplin/sg (4) | 4.97 s | 3.51 s [3.51] | 3.54 s | 1.41x | 0.990x | 4.36 → 3.06 s (1.42x) | 0.999 (1.006) | 9.7 % |
| mivec (4) | 9.28 s | 1.30 s [1.27] | 1.09 s | 8.49x | **1.190x** | 7.01 → 0.40 s (17.4x) | 0.945 (1.007) | 3.0 % |
| **common (38)** | **69.89 s** | **35.46 s** [35.45] | **34.70 s** | **2.014x** | **1.021x** | 59.71 → 29.98 s (1.99x) | **0.716** (0.994) | 95.6 % |
| interp/dsg (6) | – | 0.83 s [0.83] | 0.83 s | – | 0.998x | – | – (1.019) | 2.3 % |
| interplin/dsg (4) | – | 1.16 s [1.17] | **0.79 s** | – | **1.479x** | – | – (1.011) | 2.2 % |
| **suite (48)** | | **37.44 s** [37.44] | **36.33 s** | | **1.031x** (−1.11 s) | | (0.999) | 100 % |
| `expensive/` (21) | | 17.75 s | 17.77 s | | 0.999x | | (1.015) | own line |
| `expensive/ cached` (4) | | 1.07 s | 1.04 s | | 1.020x | | (1.009) | own line |

- baseline → rp-6 verdicts: 37 faster, 1 within noise (`interplin/sg/.../d2`), 0 SLOWER. rp-5 →
  rp-6: 18 faster, 29 noise, 1 SLOWER (`interp/dsg/cc/b0/d2` 0.992, 0.4 ms). Faster: sg cc d2 L20
  **1.783** (792 → 441 ms), interplin/dsg d10 / d8 / d5 / d2 1.588 / 1.578 / 1.513 / 1.143, mivec
  d10 / d5 1.330 / 1.132, sg equi b1 d10 L7 1.210 (WP-56).
- **Benchmark-binary placement** (WP-76 edited `perf_e2e.cpp`): the remaining rp-5 → rp-6 shifts
  on cases WP-56 / WP-49 do not touch — dsg equi b0 d3 / d5 / d7 1.016 / 1.044 / 1.038, sg equi b0
  d5 / d7 1.053 / 1.035, mivec d5 part — match WP-76's same-library A/A of the old vs. new binary
  (`results/WP-76/e2e-aa-old.md`: 1.038 / 1.056 / 1.039, 1.065 / 1.030, mivec d5 1.080; sum 36.758 →
  36.454 s, −0.30 s). No hybrid snapshot needed: ≈ 0.30 s of the −1.11 s is the binary, ≈ 0.81 s
  the libraries (WP-56 −0.55 s + WP-49 −0.36 s measured in their sessions). The cc-uq DSG cases
  (other integrand) are neutral (1.003 / 0.998 / 1.002).
- **WP-73 / WP-82 neutrality**: visible as neutral — quad/dsg cc b0 d5 / d7 / d10 1.002 / 0.998 /
  1.003, b1 d15 / d20 1.008 / 1.002, interp/dsg 0.979–1.000 (all within noise except the d2 0.992
  above). The e2e pipelines build a new grid per run, so the default-on cache never hits there.
- Longest cases (rp-6): dsg b0 cc / equi d10 6.86 / 5.41 s (33.8 % of the suite), sg equi-sin d7
  2.40 s, interplin/sg d10 1.86 s, interp/sg cc d10 1.61 s, dsg b0 cc / equi d7 1.45 / 1.15 s,
  sg cc d10 1.31 s; sg cc d2 L20 now 0.43 s (gen 70 ms + operator 358 ms).
- **Peak memory**: baseline → rp-6 geomean **0.716** [RP-5: 0.724], 25 `MEM−`, 6 `MEM+` (+0.4–1.2
  MiB on 12–20 MiB cases; process floor 10.2 → 10.5 MiB). sg cc d2 L20 839 → **191 MiB** (rp-5
  284), sg equi d2 L20 364 → 114 MiB, dsg b1 d20 332 → 83 MiB, d15 233 → 52 MiB, sg b1 d20 / d15
  60 / 53 → 20 / 18.5 MiB. rp-5 → rp-6: 0.999, `MEM−` sg cc d2 L20 (0.667) and cc d3 L14 (0.868),
  `MEM+` interplin/dsg d10 15.3 → 15.9 MiB (WP-49's fibers) and sg equi d10 12.7 → 13.1 MiB (floor).
  Largest remaining peaks: sg cc d2 L20 191 MiB, sg equi d2 L20 114 MiB, dsg b1 d20 83 MiB,
  `expensive/.../d8/...-cached` 59.5 MiB, dsg b1 d15 52 MiB, dsg b0 d3 L16 44 MiB.
- Cross-call cache after one default call (`cache-bytes.md`): quad/dsg b0 d3 L16 8.0 MiB, d5 / d7 /
  d10 1.2 / 0.9 / 1.2 MiB (equi = cc), b1 d15 9.4 MiB, d20 **17.8 MiB**; interp/dsg 0.01–0.75 MiB;
  interplin/dsg 0.18–2.0 MiB (WP-82: 0.9–17.8 MiB).

### Where the time goes (rp-6)

Profiles of 42 cases (16 t, `profile-splits.md`); absolute = share × rp-6 median `total`. [RP-5
shares in brackets.]

| case (rp-6 total) | integrand | operator (inline split) | libgomp / OpenBLAS / other |
|---|---|---|---|
| quad/dsg/equi-exp/b0/d10/L7 (5.41 s) | 51.5 % [51.8] | row loop **44.4 %** [44.0] = `updateCoeffSums` 14.6 · `compRowWeights` 12.3 · evaluate + addScaled 7.2 · rest 10.3 | libc 2.0 |
| quad/dsg/cc-uq/b0/d10/L7 (6.86 s) | 62.8 % [63.2] | row loop 33.8 % [33.5] = 10.8 / 9.1 / 5.8 / 8.1 | libc 1.5 |
| quad/dsg equi / cc b0 d7 (1.15 / 1.45 s) | 47.7 / 58.1 % | row loop 44.0 / 35.4 % [43.1 / 34.6] | 1.6 / 1.4 |
| quad/dsg/equi-exp/b1/d20/L6 (1.14 s) | 54.6 % [54.7] | row loop 22.6 % · `addChildren` 12.6 % [12.8] | 2.1 / 3.1 |
| quad/dsg/equi-exp/b1/d15/L7 (1.16 s) | 56.5 % [56.4] | row loop 26.2 % · `addChildren` 8.4 % | 2.0 / 2.7 |
| quad/dsg/equi-exp/b0/d3/L16 (0.094 s) | 37.7 % | row loop 27.4 % | **23.4** / 6.2 |
| quad/sg equi-exp d10 / cc-uq d10 / equi-sin d7 / b1 d20 | 72.7 / 80.0 / 92.0 / 72.8 % | `sumOverRows` 22.6 / 16.5 / 5.9 / 15.3 % | b1 d20 5.4 / 4.2 |
| quad/sg/cc-uq/b0/d2/L20 (0.43 s) | 60.6 % [56.4] | `sumOverRows` 10.4 · kissfft 2.7 [CC weights ≈ 10.1] | 10.9 / 9.1 |
| quad/sg/equi-exp/b0/d2/L20 (0.32 s) | 62.7 % | `sumOverRows` 14.3 | 11.3 / 7.6 |
| interp/sg cc d10 / d7 / d5 / d2 | 89.0 / 87.9 / 86.8 / 45.9 % | `sumOverRows` 3.7 / 4.7 / 5.8 / 5.0 %; basis values ≤ 0.07 % (d2 0.4 %) | d2 42.9 / 4.2 |
| interp/dsg cc d10 / d7 / d5 | 82.2 / 78.8 / 73.0 % | row loop 6.9 / 10.5 / 13.7 % | 5.5 / 2.8 / 3.8 |
| interp/dsg cc d2 / equi d3 | 39.6 / 23.5 % | row loop 10.8 / 4.1 % | **39.2 / 55.7** |
| interplin/sg d10 / d8 / d5 | 87.3 / 84.8 / 70.6 % | `sumOverCorners` 6.7 / 7.1 / 8.3 (+ `prepareCorners` 4.0 at d5) | 3.1 / 4.8 / 11.7 |
| interplin/dsg d10 / d8 / d5 | 68.7 / 57.6 / 32.3 % [45.2 / 37.4 / 22.3] | `transformFiber` 5.8 / 9.3 / **20.1** · `evaluateChunks` 5.9 / 5.9 / 5.4 | **12.1 / 18.3 / 28.9** · OpenBLAS 4.3 / 4.8 / 5.2 |
| interplin/dsg d2 (0.155 s) | 7.1 % | `transformFiber` 7.2 · `evaluateChunks` 5.6 · rest ≈ 6 | 33.7 / **32.9** (serial call: pool threads spin) |
| mivec d5 / d10 | 76.5 / 72.6 % | `sumOverRows` 16.3 / 13.1 % | 3.1 / 8.1 |
| mivec d15 / d20 (26 / 3 ms) | 29.5 / 6.8 % | `sumOverRows` 4.3 / 1.1 % | **46.2 / 51.0** · OpenBLAS 15.4 / 34.9 (region-bound) |

Absolute:
- **quad/dsg b0 d7/d10** (14.86 s, 40.9 % of the suite): integrand 8.48 s; row loop **5.74 s**
  [5.72] = `updateCoeffSums` 1.87 · `compRowWeights` 1.56 · evaluate + addScaled 0.97 · rest 1.34.
  b1 d15 + d20: row loop 0.56 s, builder (`addChildren`) **0.241 s** [0.245]. Unchanged since RP-5
  (no DSG quadrature kernel WP since).
- **quad/sg**: integrand-bound above d2 (73–92 %); `sumOverRows` 0.20 (equi d10) + 0.22 (cc d10)
  + 0.14 (sin d7) s. sg d2: CC weights 2.7 % kissfft (was ≈ 10 %), the rest is the TG tail (below).
- **interp/sg, interplin/sg**: at the integrand floor (kernels 3.7–8.3 %); unchanged.
- **interplin/dsg** after WP-49: transform 24 / 22 / 16 ms (d5 / d8 / d10), libgomp 35 / 43 / 33
  ms, evaluation pass 7 / 14 / 16 ms; d2 serial (libgomp + OpenBLAS 67 % = pool spin, integrand
  11 ms).
- **WP-75 candidates** (char / `uint8_t` stores in hot loops): **none left**. The only byte arrays
  in operator code are `DSGLinInterpIndex::maxNewCoords_` / `fiberShift_` (`uint8_t`, written once
  at index build, read-only in the loops); WP-49's reach flags are `bool`; the cache's record copies
  use `memcpy`; `LvlType` / `GPCntType` are `unsigned int`.

### `interp/sg`: 1D basis values (owner's question 2026-11-17)

`fillBasisValues` + `basisValues` + `barycentricFormulaWeights`: ≤ 0.07 % of the profile at d ≥ 5
(cc d10 L2 p8: 0.00 %), 0.4 % at cc d2 L12 (≈ 0.5 ms of 128 ms), 0.5 % at cheb1 d5 (generic
weights, WP-07). A per-call basis-value table shared across TGs would save ≤ 0.001 s judged (and
nothing on `expensive/`: 100 µs evaluations vs. O(Σ n_j) basis values per TG). The per-TG cost is
the f evaluations (Π n_j) and the row sums (`sumOverRows` 3.7–5.8 %). **No WP**; WP-07 stays ≈ 0
judged, WP-73's cache does not apply (SG interpolation keeps nothing by design).

### TG-loop load balance (`schedule-sim.md`, `timeline-*.txt`, `e2e-t1-ramp.json`)

Model: cost of a TG = its grid points (= evaluations; exact for the c100us cases), 16 threads,
chunk 1, greedy hand-out in loop order. TG sizes from the e2e grids (`tg_sizes.cpp`). The model
reproduces the measurements:
- `expensive/mivec/sg/.../d15/S6/c100us`: largest TG 15,625 points = **1.72x the balanced share**;
  model `dynamic` (TG order) 21,570 evaluation slots = **2.157 s** at 99.84 µs (measured rp-6
  **2.156 s**), model `guided` 2.060 s (measured rp-5 **2.060 s**): WP-56's guided → dynamic is the
  +4.6 % shift. Timeline (`timeline-expensive_mivec_sg_*.txt`): 15 threads finish after ≈ 0.75 s,
  one thread runs the largest TG to the end of the call.
- `mivec/dsg c100us`: model 0.879 s vs. measured 0.881 s. `mivec/sg c1us d20 S10`: model guided /
  dynamic ratio 1.139 vs. measured rp-5 → rp-6 1.128.

| grid (loop today) | eff. today (model) | largest-first (LPT) | bound (largest TG / balanced) |
|---|---|---|---|
| `expensive/mivec/sg` d15 S6 (dynamic) | 0.724 | 1.000 = largest TG (2.16 → **1.56 s**) | largest TG 1.72x balanced → 0.91 s only with TG splitting |
| `expensive/mivec/dsg` d15 S6 (dynamic) | 0.624 | 1.000 (0.88 → **0.55 s**) | balanced |
| `expensive/mivec/sg` d20 S10 c1us (dynamic) | 0.718 | 1.000 (0.66 → ≈ 0.48 s) | balanced |
| mivec/sg d10 S12 / d5 S16 / d15 S10 / d20 S7 (dynamic) | 0.778 / 0.946 / 0.682 / 0.536 | 1.000 | d15: largest 1.36x balanced |
| quad/sg b0 d10 L4 / d7 L7 / d5 L10 (dynamic) | 0.990 / 0.994 / 0.990 | 0.998 / 1.000 / 1.000 | balanced |
| quad/sg b1 d10–d20, `expensive/quad` (dynamic) | 0.997–1.000 | 1.000 | balanced |
| quad/sg b0 d2 L20 (dynamic) | 0.699 | 0.931 | largest TG 0.71x balanced |
| quad/dsg b0 d10 L7 / d7 L10 / d5 L12 / d3 L16 (dynamic) | 0.984 / 0.978 / 0.949 / 0.811 | 1.000 | balanced |
| quad/dsg b1 d15 / d20 (dynamic) | 1.000 | 1.000 | balanced |
| interp/sg cc b0 d10 L2 / d7 L4 / d5 L6 / d3 L9 / d2 L12 (**guided** per point) | 0.934 / 0.963 / 0.956 / 0.865 / 0.595 | 0.908 / 0.994 / 0.998 / 0.982 / 0.952 | d2: largest 1.09x balanced |
| same grids with plain `dynamic` (WP-59 as planned) | 0.830 / 0.957 / 0.961 / 0.859 / 0.706 | | |

- Cheap-suite check of the model on DSG b0 d10 (`timeline-dsg-d10-thread-ends.txt`, 1 kHz samples):
  the threads finish call 1 between 5.452 and 5.510 s, **mean idle 41.5 ms = 0.75 %** of the call
  (model 1.6 %: the model is an upper bound where TG costs are not proportional to points).
- **Evaluation-cost-dependent shapes**: SG multilinear interpolation evaluates 2^d corners per TG
  and point (uniform cost; `schedule(static)` is balanced at uniform cost: c100us efficiency 0.97).
  The `-ramp` cases are imbalanced by position: 1-thread vs. 16-thread operator time
  (`e2e-t1-ramp.json`) → efficiency interplin/sg ramp **0.82** (16.94 s / 16 = 1.06 s vs. 1.29 s;
  the ramp also makes the work 1.32x larger than uniform), interp/sg ramp 0.81, mivec/sg ramp 0.42.

### DSG multilinear interpolation: evaluation-pass balance (`chunk-balance.md`)

WP-49's evaluation pass hands out chunks of `DSG_SUM_CHUNK_LEAVES` = 16 leaves (`dynamic, 1`; the
chunk sums are added in order: thread-count independent). Reached slots (= evaluations) per chunk,
operator passes replayed serially for the e2e points:

| grid | leaves / chunks | evaluations / point | balanced / thread | largest chunk | eff. 16-leaf chunks | eff. 1-leaf chunks |
|---|---|---|---|---|---|---|
| `expensive/interplin/dsg` d5 L5 | 252 / 16 | 1,682 | 105 | **215** | **0.489** | 0.906 |
| `expensive/interplin/dsg` d10 L4 c1us | 1,001 / 63 | 165,504 | 10,344 | 7,168 | 0.860 | 0.968 |
| interplin/dsg d5 L8 / d8 L5 / d10 L5 | 1,287 / 81 · 1,287 / 81 · 3,003 / 188 | 5,852 / 47,264 / 370,688 | | | 0.865 / 0.901 / 0.913 | 0.973 / 0.972 / 0.986 |

The expensive d5 case has as many chunks as threads; its measured efficiency 0.49 (1 t 2.69 s /
16 vs. 0.345 s) is exactly the chunk model. Chunks sized by reached slots (or 1–4 leaves) keep the
fixed summation order and remove it.

### Micro (`micro-rp-5-vs-rp-6.md`, 1 t, classic hot-spot filter)

Sum of the common cases 1.028x (3.379 → 3.288 s). Faster: `quadrule/cc_weights` n33 / n1025 /
n32769 2.00 / 1.76 / 2.26 (WP-56), `quad/operator/cc/b0/d2/L16` 1.091, `interplin/dsg` d10 / d8 /
d5 / d2 1.612 / 1.629 / 1.936 / 1.086 (WP-49), `dsg/process_delta_tgs/equi/b0/d10/L7/s256` 1.024.
SLOWER (≤ 2 %, untouched code → placement band): `tg/iterate_mutable/equi/b0/d10/L4` 0.980,
`mivec/downwards_closure` d5 / d10 0.987 / 0.992 / 0.996 (d20 1.036 faster), `mivec/ct_coeffs` 0.993.
New since rp-5: `micro/crosscall/...` (WP-73 / WP-82), `quadrule/cc_weights/n131073` 6.26 ms,
`n1048577` 68.3 ms.

### Findings → work packages (RP-6)

Re-ranking with expected savings: `summaries/RP-6-reprofiling.md` ("Profile shift / follow-ups").
In short: suite 36.33 s (1.031x since RP-5, of which ≈ 0.30 s benchmark binary; 2.014x / memory
0.716 since baseline on the 38 common cases); quad/dsg b0 (14.9 s, row loop 5.74 s) stays the
largest pool; the largest single lever is now a **largest-first TG order** for the TG loops (SG
quadrature / mivec, DSG quadrature, SG global interpolation): ≈ 0.3–0.4 s on the suite (model,
DSG d10 tail measured) and ≈ 1.1 s on `expensive/` (WP-77 extended, absorbs WP-51's order part
and replaces WP-59's guided → dynamic, which the model predicts to lose on interp/sg d10 L2);
WP-74 grows by the chunk granularity of the evaluation pass (≈ 0.05–0.08 s suite, −0.15 s
`expensive/`); WP-75 has no candidates (close); basis-value table: no WP.

## Re-profiling RP-7

Work session RP-7, 2026-12-15. Code: 55b52accf (= `rp-7` snapshot, in-tree `perf.py build normal`, `perf.py test`
passed). Since RP-6: WP-77 (largest-first TG order), WP-127 (incremental re-sort after a refinement step), the storage /
order refactorings (WP-92 node storage, WP-117 canonical order, WP-120 closure storage, WP-121 … 126 clean-ups), the
refinement (WP-104 … 108) and its judged groups `refine/` and `refine/ expensive` (WP-95, protected `perf_e2e.cpp`
edited). Judged configuration, boost off, `calibrate` OK (e2e 1.008 burst / 1.005 sustained, micro 1.001 / 1.000).
Reports in `results/RP-7/`:
- A/Bs: `e2e-baseline-vs-rp-7` (full suite, 85 cases, 38 with baseline values), `e2e-rp-6-vs-rp-7` (73 cases without
  `refine/`), `e2e-refine-WP-95-after-vs-rp-7` (+ `-passive`), `micro-rp-6-vs-rp-7` (123 classic cases common to both,
  TG-index-based `dsg/sub_tries|process_delta_tgs|row_loop` excluded), `micro-refine-WP-95-after-vs-rp-7`,
  `micro-refine-engine-d100-alone`;
- runs: `refine-run-t{1,4,16}.json`, `refine-run-t16-passive.json` → `refine-shares*.md`; `cached-run-t{1,16}.json`;
- derived: `groups.md`, `profile-splits.md` (45 cases at 16 t, 7 refinement cases + 3 refinement micro cases at 1 t),
  `profiles/`, `dsg-index.md` (probe), `dsg-placement-check.txt` + `placement.txt`;
- scripts / probes: `groups.py`, `refine_shares.py`, `run_profiles.sh`, `run_profiles_t1.sh`, `dsg_index_probe.cpp` +
  `build_probes.sh` (public API). Raw perf data: `.work/profiles/` (git-ignored).

### Cumulative progress baseline → rp-7

Full e2e A/B `ab e2e baseline rp-7` (5 rounds, foreign load ≤ 0.1 %, rounds 264–266 s), direct `ab e2e rp-6 rp-7`
(73 cases, ≤ 0.4 %), `ab e2e WP-95-after rp-7 --filter '^refine/'` (≤ 0.5 %; passive ≤ 0.5 %). [RP-6 values in brackets.]

| group | baseline | rp-6 (direct A) | rp-7 | baseline → rp-7 | rp-6 → rp-7 | peak RSS geomean baseline → rp-7 (rp-6 → rp-7) | share of rp-7 |
|---|---|---|---|---|---|---|---|
| quad/sg (13) | 22.27 s | 8.16 s | 8.04 s | 2.77x [2.74] | 1.015x | 0.563 (0.969) | 22.1 % |
| quad/dsg (9) | 26.68 s | 17.72 s | **18.13 s** | 1.47x [1.51] | **0.977x** (placement, below) | 0.593 (1.004) | **49.8 %** (b0 43.4, b1 6.4) |
| interp/sg (8) | 6.59 s | 4.22 s | 4.12 s | 1.60x [1.56] | 1.024x | 0.964 (1.049) | 11.3 % |
| interplin/sg (4) | 4.98 s | 3.53 s | 3.47 s | 1.44x [1.41] | 1.017x | 1.045 (1.060) | 9.5 % |
| mivec (4) | 9.24 s | 1.10 s | 1.01 s | 9.08x [8.49] | 1.084x | 0.955 (1.023) | 2.8 % |
| **common (38)** | **69.76 s** | 34.72 s | **34.79 s** | **2.005x** [2.014] | 0.998x | **0.720** [0.716] (1.009) | 95.6 % |
| interp/dsg (6) | – | 0.83 s | 0.83 s | – | 0.998x | – (1.037) | 2.3 % |
| interplin/dsg (4) | – | 0.79 s | 0.78 s | – | 1.011x | – (1.001) | 2.2 % |
| **suite (48)** | | **36.33 s** | **36.38 s** | | **0.999x** (+0.05 s) | (1.012) | 100 % |
| `expensive/` (21) | | 17.75 s | **15.69 s** | | **1.131x** (−2.06 s) | (1.039) | own line |
| `expensive/ cached` (4) | | 1.04 s | 1.01 s | | 1.031x | (1.039) | own line |
| `refine/` (6; A = WP-95-after) | | 1.124 s | **1.044 s** | | **1.077x** (passive 1.072x) | (0.972) | own line |
| `refine/ expensive` (6; A = WP-95-after) | | 1.674 s | 1.649 s | | 1.015x (passive 1.011x) | (1.004) | own line |

- **WP-77 realized** on the suite: quad/sg −0.12 s (equi b0 d2 L20 1.31x), interp/sg −0.10 s (d2 / d3 1.12–1.59x;
  d10 L2 **0.985**, as the RP-6 model predicted: 0.934 → 0.908), interplin/sg −0.06 s, mivec −0.09 s (d10 1.18x),
  quad/dsg b0 d3 1.098x; `expensive/` −2.06 s (mivec sg c100us 1.34–1.38x, dsg c100us 1.60x, ramp 1.17–1.34x). Only
  `expensive/quad/sg/…/d10/L4/c100us-cached` 0.930x (+43 ms; concurrent misses of overlapping largest TGs, known since
  WP-77 → WP-87).
- **quad/dsg −0.42 s = code placement** of the unchanged row loop. All 7 large DSG quadrature cases are 0.969–0.988x
  vs. rp-6 (b0 d10 equi / cc-uq 0.976 / 0.975, d7 0.969 / 0.972, b1 d15 / d20 0.978 / 0.987). `perf stat` (16 t, 5
  samples, 2 processes each, `dsg-placement-check.txt`): b0 d7 L10 / b1 d15 L7 instructions −0.02 %, cycles +3.2 % /
  +2.5 %, op-cache misses ×1.46 / ×1.24. WP-100's `placement.py`: rp-6's `forEachGPWithGlobalWeight` is `.lto_priv`
  with `endbr64`, hot loop at offset 30 mod 64 (the fast one); `WP-95-after` and rp-7 have it at offset 14, byte-identical
  code (same hash). This is WP-99 / WP-100's flip, now in HEAD (somewhere between RP-6 and WP-95; WP-95's A/A already
  showed cc-uq 0.988–0.991 and attributed it to the binary). WP-100's `[[gnu::used]]` pin measured 1.012–1.037x
  (−447 ms) on `quad/dsg/`; owner rejected it on 12-02 (findings kept, code unchanged).
- Cumulative 2.005x [2.014x]: the gains since RP-6 (+0.38 s) are cancelled by the placement (−0.42 s); verdicts
  baseline → rp-7: 36 faster, 1 noise (interplin/sg d2), 1 SLOWER (`quad/dsg/cc-uq/b0/d10/L7` 0.987: placement + WP-95's
  uq-integrand placement ≈ 1 %).
- **Peak memory**: baseline → rp-7 geomean **0.720**, 23 `MEM−`, 11 `MEM+` (+0.6–2.5 MiB on 12–22 MiB cases; floor
  10.3 → 10.5 MiB). rp-6 → rp-7 1.021: 49 `MEM+` of +0.4–0.8 MiB on small cases (floor 10.5 → 10.7 MiB + ≈ 0.4 MiB per
  process), 6 `MEM−`: sg equi d2 L20 127 → **91.3 MiB**, sg cc d2 L20 190 → 170 MiB, sg b1 d15 / d20 18.4 / 20.2 →
  16.1 / 17.2 MiB, dsg b0 d10 30.2 → 28.1, interplin/dsg d2 21.3 → 18.8 MiB. Largest peaks now: `refine/…-m4…-cached`
  204.5 MiB, `refine/…/d50/…/c1us-cached` 194.2, sg cc d2 L20 178.5, sg equi d2 L20 91.7, dsg b1 d20 81.1,
  `expensive/interplin/sg/…/d8/…-cached` 60.1, dsg b1 d15 50.7, `refine/…/bnone/d100` 46.5, dsg b0 d3 45.8 MiB.
- **mivec spikes** (WP-123): `mivec/sg/cc-exp/b1/d15/S10` generation per round 1.4 / 9.0 / 80.4 / 89.0 / 9.1 ms, d20
  1.9–15.4 ms (rp-6 → rp-7 d20 "0.141x" is this artefact); the `expensive/mivec` cases (f-dominated) are stable.

### Where the time goes (rp-7)

Profiles (16 t unless noted, `profile-splits.md`); absolute = share × rp-7 median `total`. [RP-6 shares in brackets.]

| case (rp-7 total) | integrand | operator (inline split) | libgomp / OpenBLAS / other |
|---|---|---|---|
| quad/dsg/equi-exp/b0/d10/L7 (5.54 s) | 50.3 % [51.5] | row loop **45.5 %** [44.4] = `updateCoeffSums` 16.4 · `compRowWeights` 12.2 · evaluate + addScaled 7.1 · rest 9.8 | libc 2.1 |
| quad/dsg/cc-uq/b0/d10/L7 (7.05 s) | 61.6 % [62.8] | row loop 34.8 % [33.8] = 12.4 / 8.9 / 5.6 / 7.9 | libc 1.6 |
| quad/dsg equi / cc b0 d7 (1.18 / 1.49 s) | 46.7 / 56.9 % | row loop 45.8 / 36.9 % [44.0 / 35.4] | |
| quad/dsg b1 d20 / d15 (1.15 / 1.19 s) | 54.4 / 56.2 % | row loop 23.0 / 26.6 % · `addChildren` 12.4 / 8.2 % [12.6 / 8.4] | |
| quad/dsg/equi-exp/b0/d3/L16 (0.085 s) | 42.0 % | row loop 31.8 % | **14.3** [23.4] / 6.4 |
| quad/sg equi d10 / cc-uq d10 / sin d7 / b1 d20 | 73.8 / 81.3 / 92.3 / 75.5 % | `sumOverRows` 22.5 / 15.8 / 5.9 / 15.9 % [22.6 / 16.5 / 5.9 / 15.3] | b1 d20 2.7 / 4.0 |
| quad/sg cc-uq / equi d2 L20 (0.45 / 0.26 s) | 64.4 / 66.7 % | `sumOverRows` 10.0 / 14.6 · kissfft 2.9 | 6.9 / 10.2 · 8.5 / 7.1 |
| interp/sg cc d10 / d7 / d5 / d2 | 88.7 / 90.8 / 90.5 / 66.4 % | `sumOverRows` 3.6 / 5.0 / 6.1 / 7.8 % | d2 16.8 [42.9] / 6.1 |
| interp/dsg cc d10 / d7 / d5 / d2 / equi d3 | 82.7 / 78.5 / 69.9 / 39.7 / 22.3 % | row loop 6.9 / 10.8 / 14.8 / 10.5 / 4.0 % | d2 39.0, d3 56.8 |
| interplin/sg d10 / d8 / d5 | 90.6 / 87.4 / 73.8 % | `sumOverCorners` 6.2 / 7.0 / 8.2 (+ `prepareCorners` 4.8 at d5) | d5 7.4 / 3.3 |
| interplin/dsg d10 / d8 / d5 / d2 | 69.0 / 57.0 / 32.9 / 6.9 % | `transformFiber` 5.6 / 9.5 / 20.4 / 7.9 · eval pass 6.1 / 6.0 / 5.7 / 5.0 | 11.4 / 18.4 / 27.8 / 33.6 · OpenBLAS d2 32.9 |
| mivec d5 / d10 / d15 / d20 | 78.0 / 75.6 / 37.0 / 6.8 % | `sumOverRows` 16.3 / 12.6 / 4.8 / 1.3 % | d15 35.0 / 19.2 · d20 45.1 / 40.0 |

- **No hot-spot ranking shift in any operator group** since RP-6 (storage / order refactorings left the kernels as
  they were). quad/dsg b0 d7 / d10 (15.26 s, 41.9 % of the suite): integrand 8.52 s, row loop **6.06 s** [5.74] =
  `updateCoeffSums` 2.18 · `compRowWeights` 1.59 · evaluate + addScaled 0.96 · rest 1.33 (the +0.32 s is the
  placement). b1 d15 + d20 builder (`addChildren`) 0.24 s [0.24]. quad/sg `sumOverRows` 0.20 + 0.21 + 0.14 s
  (unchanged). WP-77 cut the TG-tail libgomp shares (dsg d3 23.4 → 14.3 %, interp/sg d2 42.9 → 16.8 %).
- Micro (`micro-rp-6-vs-rp-7.md`, 1 t, 123 cases): sum 14.130 → 14.016 s (1.008x), 24 faster, 20 SLOWER, 80 noise.
  Kernels unchanged (`quad/process_tg`, `dsg/process_delta_tg`, `interp*`: ≤ ±2 %). Generation: `gen/sg/cc/b1/d20/L5`
  3.2x, `gen/sg/cc/b0/d2/L20` 2.0x, `gen/dsg/equi/b0/d3/L16` 11.8x (node storage: repeated constructions in one process
  find retained lines, WP-92); `gen/sg/equi/b0/d5/L10` **0.468x** (92 → 197 µs = WP-117's canonical sort; ≤ 0.1 % of
  any e2e case). Cross-call index builds: `quad_dsg/build/equi/b1/d15/L5` 0.780x (4.0 → 5.2 ms), interp / interplin DSG
  builds 1.09–2.07x faster. `tg/iterate_mutable` 1.084x.

### Refinement (`refine-shares.md`, `refine-shares-passive.md`, `profiles/*-t1*`)

Recorded shares of `refine` (medians of 3 samples; ms) at 1 / 4 / 16 threads, + 16 t with `OMP_WAIT_POLICY=passive`:

| case | refine 1 / 4 / 16 t (passive) | indicator 1 / 16 t | engine 1 / 4 / 16 t (passive) | update 1 / 16 t (passive) | teardown 16 t |
|---|---|---|---|---|---|
| gauss d100 s10 n2M cheap | 532 / 221 / 185 (157) | 421 / 59 | 79 / 76 / **98** (77) | 33 / 29 (26) | 4 |
| gauss d100 s1 n2M cheap | 445 / 156 / 102 (89) | 394 / 45 | 43 / 42 / 53 (42) | 8 / 5 (5) | 4 |
| osc d50 s10 n2M cheap | 315 / 123 / 97 (82) | 269 / 41 | 34 / 35 / 41 (35) | 12 / 15 (13) | 2 |
| gauss bnone d100 s10 n1M cheap | 469 / 270 / 273 (245) | 278 / 58 | 140 / 140 / **172** (144) | 53 / 43 (39) | 5 |
| cont b0 d2 n16M cheap | 589 / 337 / **339** (334) | 570 / **316** | 18 / 18 / 22 | 0.4 / 0.5 | 2 |
| cont b1 d5 n16M cheap | 703 / 189 / 69 (74) | 694 / 59 | 7 / 6 / 7 | 3 / 3 | 0 |
| gauss d50 c1us-cached | 839 / 283 / 154 (148) | 805 / 112 | 24 / 25 / 29 (25) | 10 / 12 | **31** |
| gauss d100 c1us | 1163 / 326 / 134 (135) | 1128 / 95 | 30 / 29 / 36 (30) | 6 / 3 | 3 |
| gauss d10 L3 c1us-cached | 435 / 128 / 56 (57) | 421 / 53 | 13 / 5 / 3 | 0.2 / 0.3 | 5 |
| gauss d10 c100us n10k | 995 / 616 / **531** (531) | 995 / 530 | 0.4 | 0.1 | 0 |
| gauss d20 c100us-cached s5 | 942 / 612 / **549** (549) | 941 / 547 | 1 | 0.5 | 0 |
| gauss-m4 d50 c1us-cached | 926 / 303 / 166 (157) | 892 / 124 | 25 / 24 / 31 (24) | 9 / 12 | 29 |

- **Engine + update dominate the cheap high-d cases at 16 t**: d100 s10 68 %, bnone 79 %, osc d50 58 % of `refine`.
  The engine is serial and runs **slower at 16 t than at 1 or 4 t** (d100 s10 79 → 98 ms, bnone 140 → 172 ms):
  libgomp's pool threads spin on the SMT siblings. Passive waiting restores the 1-t engine time; `refine/` sum
  1.083 → 0.997 s (−86 ms, 8 %), d100 s10 189 → 161 ms (1.17x); the c100us / low-d cases are unaffected.
- **Batch gate** (WP-128): the c100us cases scale only 1.87x (d10 n10k) and 1.71x (d20 cached) from 1 to 16 t;
  ≈ 1.08 s of the 1.65 s `refine/ expensive` group. WP-106's gate study (gate 1 vs. 2048): 529 → 162 ms and 339 → 62
  ms → ≈ **−0.7…−0.8 s** on `refine/ expensive`. The c1us cases scale 5.4–8.7x (cached d50 / m4 5.4 / 5.6x).
- **Low-d gain kernel** (WP-111, WP-95 L1): cont b0 d2 scales 1.74x (589 → 339 ms; 4 t = 16 t), the indicator
  (316 ms at 16 t) parallelizes over the MIs of a batch only; 1-t profile: integrand 71.6 %, `sumOverRows` 17.1 %,
  kissfft 3.1 %. Intra-TG parallelism of large TGs at ≈ 10x → ≈ **−0.28 s** (27 % of `refine/`). cont d5 scales 10x.
- Step-wise vs. one call (d100, 16 t): engine 98 vs. 53 ms (+45 ms; 75 vs. 56 rounds), update 29 vs. 5 ms (after
  WP-127). Per-call engine preparation ≤ 4–5 ms per call; the "engine state kept across calls" option of WP-111 saves
  ≤ 36–45 ms on this case.
- Grid-side after WP-127 (1-t profiles): `computeMetaValues` 2.9 % of d100 s10 (≈ 16 ms), 4.9 % of bnone (≈ 23 ms),
  12.1 % of micro `refine_steps10` d100 (8.8 % at d50); sort (`largestFirstOrder`, radix, merge, permutes) ≈ 11 % of
  micro d100. Engine items: `backwardBoxDifference` (indicator-side) 3.7 / 6.9 %, `pointCount`, `storeBatchValues`,
  `isAdmissible`, candidate `memcmp` 1.2–2.6 % each. Kernel time ([unknown] dso: page faults) 7–13 % of the 1-t e2e
  refinement runs, 18.7–35 % of the refinement micro cases (fresh buffers per call / per step).
- Micro (`micro-refine-WP-95-after-vs-rp-7.md`, 1 t): `refine_steps10` d10 / d50 / d100 1.064 / 1.233 / 1.304x,
  `assign_unsorted` 1.06–1.32x, `assign_grown` (new) 0.46 / 5.85 / 8.26 ms; `engine` d100 1.21x is the `perf_micro`
  binary, not the library (same library vs. `WP-127-before`: 0.994x, `micro-refine-engine-d100-alone.md`).

### DSG quadrature index on refined sets (`dsg-index.md`, WP-115 for WP-109)

Probe (public API): SG refined like `refine/` (gauss, gain × 1/TG points, maxBulk 64, one call), DSG / SG built from
its closure, near-free integrand; medians of 5. Index ≈ quadrature with the cross-call cache off − second call with it
on:

| refined set | MIs | DSG / SG generation 16 t | quad cache off / reuse 16 t | index 1 t / 16 t |
|---|---|---|---|---|
| d10 n1M | 1,110 | 0.34 / 0.16 ms | 1.05 / 0.64 ms | 0.4 / 0.4 ms |
| d50 n2M | 11,405 | 4.8 / 4.4 ms | 33.0 / 12.7 ms | 19 / 20 ms |
| d100 n2M | 15,975 | 10.7 / 12.8 ms | 104.2 / 39.5 ms | 61 / **65 ms** |

The index build is serial (1 t = 16 t) and costs ≈ 65 ms at d100 / 16k MIs (WP-103's 105 ms at 22k MIs scales
alike), i.e. 3.5x a whole SG refine call of `refine/…/d100/…/s10` (≈ 18 ms per call). A DSG refinement that rebuilds
it per call (WP-109) would add ≈ 0.65 s to a 10-call d100 run → WP-115 (parallel or incremental index) belongs before
or into WP-109.

### Caching (`cached-run-t*.json`, profiles)

- `expensive/interplin/sg/…/d8/L4/p32/c1us-cached`: 1 t 1.006 s, 16 t 0.145 s → efficiency **0.43** (WP-76: 0.20; plain
  `…/d10/L4/p16/c1us` 0.87). 16-t profile: `BoostPointValueTable::find` **18.2 %** ≈ the integrand (`burnChain` 18.5 %),
  + `insert` 4.3, hash 1.9, rehash 1.0, `std::function` 3.7 → table work ≈ 29 % (≈ 42 ms); OpenBLAS 17 %
  (cold pool of a 150-ms process).
- Cached refinement d50 c1us: table work 19 % at 16 t (`find` 10.5, `insert` 4.1, `XXH3_hashLong` 2.7, allocator 1.4;
  ≈ 35 ms), at 1 t `XXH3_hashLong` alone 9.3 % (400-B keys at d50 take xxh3's long path); teardown (cache destruction)
  29–31 ms at 16 t (21 ms at 1 t) = 16 % of the case; peak 194 MiB vs. 31 MiB for the plain d100 c1us case
  (≈ 160 MiB cache); m4 alike (205 MiB, 29 ms).
- Judged cached time in table operations + teardown: ≈ 0.12 s (table) + 0.065 s (teardown) of `expensive/ cached` +
  the cached `refine/ expensive` cases.

### Findings → work packages (RP-7)

Re-ranking with expected savings: `summaries/RP-7-reprofiling.md` ("Profile shift / follow-ups"). In short: suite
36.38 s (0.999x since RP-6: WP-77's −0.38 s cancelled by the DSG row-loop placement flip +0.42 s); `expensive/` 15.69 s
(1.131x); `refine/` 1.044 s, `refine/ expensive` 1.649 s; cumulative 2.005x / memory 0.720. Largest levers now: the
refinement batch gate (WP-128, ≈ −0.75 s on `refine/ expensive`), the DSG placement pin (WP-100 findings, ≈ −0.42 s
on the suite; owner decision), the low-d gain kernel (WP-111, ≈ −0.28 s on `refine/`), the serial refinement engine
under spinning threads (WP-111, ≈ −0.09 s); WP-115 is a precondition of a usable step-wise WP-109.

## Re-profiling RP-8

Work session RP-8, 2026-12-18. Code: 14519d76d (= `rp-8` snapshot, in-tree `perf.py build normal`, `perf.py test`
passed). Since RP-7 (55b52accf): WP-44 (DSG row-loop placement pin + single-pass `compRowWeights`), WP-128 (parallelism
thresholds: no refinement batch gate, no DSG `interpolate` gate, no team shrinking), WP-109 (DSG `refine` on call-local
regular nodes, `CTCoeffTrie` built from the lexicographic order, 3 protected `refine/dsg` e2e + reference cases),
WP-94 (`InterpolationMethod` on spans), WP-131 (no code). Judged configuration, boost off, `calibrate` OK (e2e 1.004
burst / 1.001 sustained, micro 0.996 / 0.998). `baseline` and `rp-7` snapshots existed (not rebuilt). Reports in
`results/RP-8/`:
- A/Bs: `e2e-baseline-vs-rp-8` (full, 88 cases, 38 with baseline values), `e2e-rp-7-vs-rp-8` (full, 85 common + 3 new
  `refine/dsg`), `e2e-refine-rp-7-vs-rp-8-passive`, `micro-rp-7-vs-rp-8` (classic cases without the `batch_loop`
  sweep), `micro-gen-dsg-WP-109`;
- runs: `refine-run-t{1,4,16}.json`, `refine-run-t16-passive.json` → `refine-shares*.md`; `mivec-run-*.json` (OpenBLAS
  check); `malloc-*.json` → `malloc-tunables.md` (allocator experiment);
- derived: `groups.md`, `profile-splits.md` (digest of `profiles/`: 50 cases at 16 t, 11 refinement cases at 1 t, 11
  micro cases at 1 t), `placement.txt`, `wp07-sizing.md`, `barycentric-scan.md`, `gen-probe.md` (+ profiles);
- scripts / probes: `groups.py`, `refine_shares.py`, `malloc_compare.py`, `profile_digest.py`, `run_profiles*.sh`,
  `barycentric_scan.cpp`, `gen_probe.cpp`, `build_probes.sh`. Raw perf data: `.work/profiles/` (git-ignored).

### Cumulative progress baseline → rp-8

Full A/Bs `ab e2e baseline rp-8` (5 rounds, foreign load ≤ 0.4 %, rounds 263–264 s) and `ab e2e rp-7 rp-8` (≤ 0.3 %,
239–242 s); passive cross-check `--filter '^refine/'` (0.0 %). [RP-7 values in brackets.]

| group | baseline | rp-7 (direct A) | rp-8 | baseline → rp-8 | rp-7 → rp-8 | peak RSS geomean baseline → rp-8 (rp-7 → rp-8) | share of rp-8 |
|---|---|---|---|---|---|---|---|
| quad/sg (13) | 22.29 s | 8.03 s | 8.07 s | 2.77x [2.77] | 0.995x | 0.558 (0.975) | 22.8 % |
| quad/dsg (9) | 26.72 s | 18.14 s | **17.05 s** | 1.57x [1.47] | **1.064x** (WP-44) | 0.535 (0.900) | **48.2 %** (b0 42.0, b1 6.3) |
| interp/sg (8) | 6.60 s | 4.12 s | 4.07 s | 1.62x [1.60] | 1.012x | 0.963 (1.001) | 11.5 % |
| interplin/sg (4) | 4.96 s | 3.48 s | 3.47 s | 1.43x [1.44] | 1.002x | 1.031 (0.985) | 9.8 % |
| mivec (4) | 9.27 s | 1.01 s | 1.09 s | 8.48x [9.08] | 0.925x (OpenBLAS spike, below) | 0.951 (0.988) | 3.1 % |
| **common (38)** | **69.84 s** | 34.78 s | **33.75 s** | **2.069x** [2.005] | 1.030x | **0.699** [0.720] (0.964) | 95.5 % |
| interp/dsg (6) | – | 0.83 s | 0.81 s | – | 1.017x | – (0.999) | 2.3 % |
| interplin/dsg (4) | – | 0.78 s | 0.78 s | – | 1.001x | – (0.983) | 2.2 % |
| **suite (48)** | | **36.39 s** | **35.35 s** | | **1.029x** (−1.04 s) | (0.970) | 100 % |
| `expensive/` (21) | | 15.69 s | 15.68 s | | 1.001x | (0.984) | own line |
| `expensive/ cached` (4) | | 1.011 s | 1.009 s | | 1.002x | (0.998) | own line |
| `refine/` (6 SG; + dsg = 7) | | 1.017 s | 0.987 s (1.228 s) | | **1.031x** (passive 1.018x) | (0.987) | own line |
| `refine/ expensive` (6 SG; + dsg = 8) | | 1.640 s | **0.806 s** (1.207 s) | | **2.035x** (passive 2.030x) | (1.000) | own line |

- **WP-44 holds**: every `quad/dsg` case 1.054–1.104x vs. rp-7 (b0 d10 equi / cc-uq 1.065 / 1.057, d7 1.092 / 1.076,
  b1 d15 / d20 1.054 / 1.064). `placement.txt` (WP-100's `placement.py`): rp-8's row loop is byte-identical to
  `WP-44-after` (hash 78c0fb3a34, loop at offset 39 mod 64; rp-7: 336ec53162 at 14); SG `sumOverRows` unchanged (same
  hash, offset 8). Row loop of the b0 d7 / d10 cases **5.43 s** [6.06] = `updateCoeffSums` 1.99 · `compRowWeights`
  1.34 · loop rest 1.15 · evaluate 0.75 · addScaled 0.20.
- **WP-128 realized** on `refine/ expensive`: c100us d10 3.28x (531 → 162 ms), d20 cached 5.09x (548 → 107 ms); the
  c1us cases 1.03–1.06x. `refine/` cheap 1.031x (update 1.20–1.45x on the s10 cases).
- Small SLOWER: `quad/sg/equi-exp/b0/d10/L4` 0.982, `mivec/sg/…/d10/S12` 0.976 (operator +6.6 ms); `sumOverRows` is
  byte-identical at the same offset → presumably the new `perf_e2e` binary (WP-109's protected patch moved the
  integrands; WP-95 saw the same ≈ 1 %); not verified.
- **mivec spike (WP-123)**: `mivec/sg/…/d15/S10` generation 70–80 ms in all 10 rp-8 rounds of both A/Bs (rp-7:
  1.3 ms), d20 the reverse (rp-7 5–104 ms, rp-8 0.4 ms in 3 of 5 rounds). Separate runs (`mivec-run-*.json`, 3 per
  variant): rp-8 default 1 spike in 3 (d15 82.5 ms), `OPENBLAS_NUM_THREADS=1` none, rp-7 d20 15–105 ms. The OpenBLAS
  pool window is still there after WP-128's team-size fix; which case it hits varies with the binary → the mivec
  "0.925x" is this artefact (d15 +77 ms, d20 −9 ms; operators 0.99x).
- **Peak memory**: baseline → rp-8 geomean **0.699**, 23 `MEM−`, 8 `MEM+` (interp/sg small cases +0.8–1.0 MiB,
  interplin/sg d2 19.5 → 21.5 MiB, mivec d15 / d20 +0.6 / +1.3 MiB). rp-7 → rp-8 0.978, 15 `MEM−` (dsg b1 d15
  50.6 → **34.3 MiB**, d20 81.1 → **52.5 MiB**: WP-109's trie; refine d100 −1.4…−1.8 MiB), 1 `MEM+`
  (`refine/…/d20/…/c100us-cached` 14.4 → 15.1 MiB, known from WP-128). Floor 10.4 → 10.5 MiB. Largest: `refine/…-m4…
  -cached` 204.3, `refine/dsg/…/d50/…-cached` 196.7, `refine/sg/…/d50/…-cached` 194.0, sg cc-uq d2 L20 173.5, sg equi
  d2 L20 91.9, `expensive/interplin/…-cached` 60.2, dsg b1 d20 52.5, `refine/dsg/…/d100` 46.9 MiB.

### Where the time goes (rp-8)

Profiles at 16 t (`profile-splits.md`); no hot-spot ranking shift in any operator group since RP-7 (kernels
unchanged; shares within ±1 point): quad/sg equi d10 / cc-uq d10 / sin d7 / b1 d20 `sumOverRows` 21.9 / 15.8 / 5.8 /
15.5 % [22.5 / 15.8 / 5.9 / 15.9]; interp/sg cc d10 / d7 / d5 / d2 3.6 / 4.9 / 6.0 / 7.2 %; interp/dsg row loop 6.6 /
9.9 / 13.0 / 10.3 % (d2 libgomp 38 %, equi d3 56 %); interplin/sg `sumOverCorners` 6.2 / 7.0 / 8.5 %; interplin/dsg
`transformFiber` + `pushToIds` 5.8 / 9.6 / 21.1 / 7.5 % (d10 / d8 / d5 / d2; d2 OpenBLAS 33 %); mivec d5 / d10
`sumOverRows` 15.7 / 12.8 %, d15 / d20 libgomp + OpenBLAS 54 / 84 % (spike). b1 d15 / d20 `ProjectedSubTrieBuilder::
addChildren` 7.3 / 11.4 % [8.2 / 12.4] (≈ 0.2 s). `expensive/`: integrand 83–92 %, OpenBLAS 2.6–6.3 % (cold pool),
`expensive/interplin/dsg/…/c100us` libgomp 44 % (few points per chunk; known since WP-73).

Micro (`micro-rp-7-vs-rp-8.md`, 1 t): sum 18.005 → 17.731 s (1.015x). DSG row loop d7 / d10 1.355 / 1.216x,
`process_delta_tg(s)` 1.02–1.05x, `crosscall/quad_dsg/call` 1.02–1.07x (WP-44); `dim_adapt_ref/refine` d50 / d100 1.07 /
1.17x (WP-128); index builds `quad_dsg/build/…/b1/d15` 2.27x, `interp_dsg/build` 1.12–1.63x (WP-109 / WP-128). Artefacts:
`engine/…/d100` 0.856 (binary-dependent, as at RP-7), `gen/dsg/equi/b0/d3/L16` 0.172 (149 → 871 µs) and
`gen/dsg_assign_generated/…/d20` 0.827: alone in a process both snapshots take 853–863 µs / 12.3–15.5 ms — in the full
run rp-7 found a delta line retained from an earlier case (WP-92 retention), rp-8 does not.

### Refinement (`refine-shares.md`, `refine-shares-passive.md`, `profiles/*-t1*`)

Recorded shares of `refine` (medians of 3 samples; ms) at 1 / 4 / 16 t and 16 t passive; DSG cases with their
`operator` phase (quadrature of Genz osc on the refined DSG). [RP-7 16-t values in brackets.]

| case | refine 1 / 4 / 16 t (passive) | indicator 1 / 16 t | engine 1 / 4 / 16 t (passive) | update 1 / 16 t | teardown / operator 16 t |
|---|---|---|---|---|---|
| gauss d100 s10 n2M cheap | 525 / 211 / 159 (143) [185] | 418 / 44 | 74 / 73 / **93** (76) | 33 / 21 [29] | 3 |
| dsg gauss d100 s10 n2M cheap | 527 / 216 / 159 (149) | 418 / 44 | 76 / 76 / 93 (79) | 33 / 22 | op **72** (1 t 532) |
| gauss d100 s1 n2M cheap | 440 / 149 / 94 (86) [102] | 391 / 38 | 40 / 40 / 51 (42) | 8 / 5 | 3 |
| osc d50 s10 n2M cheap | 314 / 118 / 80 (78) [97] | 268 / 29 | 34 / 34 / 41 (36) | 12 / 11 [15] | 1 |
| gauss bnone d100 s10 n1M cheap | 466 / 259 / 250 (223) [273] | 275 / 43 | 137 / 137 / **171** (140) | 53 / 36 [43] | 6 |
| cont b0 d2 n16M cheap | 589 / 334 / **333** (335) [339] | 570 / **310** | 18 / 18 / 23 | 0.4 / 0.5 | 2 |
| cont b1 d5 n16M cheap | 703 / 189 / 69 (73) | 694 / 59 | 7 / 7 / 8 | 3 / 3 | 0 |
| gauss d50 c1us-cached | 845 / 272 / 140 (143) [154] | 811 / 104 | 24 / 24 / 27 (27) | 10 / 8 | **29** |
| dsg gauss d50 c1us-cached | 834 / 272 / 141 (141) | 799 / 102 | 24 / 26 / 30 (27) | 11 / 9 | 28 / op 42 (1 t 520) |
| gauss d100 c1us | 1157 / 319 / 123 (119) [134] | 1124 / 86 | 28 / 28 / 34 (29) | 6 / 3 | 3 |
| gauss d10 L3 c1us-cached | 419 / 124 / 53 (53) | 406 / 50 | 13 / 5 / 3 | 0.2 / 0.2 | 6 |
| gauss d10 c100us n10k | 994 / 281 / **162** (166) [531] | 993 / 161 | 0.4 | 0.1 | 0 |
| dsg gauss d10 c100us n10k | 994 / 282 / 162 (166) | 993 / 161 | 0.4 | 0.1 | op 33 (1 t 468) |
| gauss d20 c100us-cached s5 | 941 / 250 / **108** (110) [549] | 939 / 106 | 1 | 0.5 | 0 |
| gauss-m4 d50 c1us-cached | 925 / 308 / 150 (149) [166] | 890 / 110 | 25 / 27 / 32 (26) | 10 / 8 | 31 |

- **DSG `refine` = SG `refine`** within 1 ms on all three pairs (call-local regular nodes; the grid update builds the
  delta nodes once at the end: update 22 vs. 21 ms at d100). The cost of a refined DSG is in the **next operator
  call**: d100 quadrature 72 ms at 16 t / 532 ms at 1 t. 1-t profile: `ProjectedSubTrieBuilder::addChildren` **27.5 %
  of the case ≈ 292 ms** (55 % of the operator), integrand (`genzOsc`) ≈ 133 ms, `build` 1.3 %, `CTCoeffTrie` 1.1 %
  (≈ 11 ms; micro `dsg/index_build/refined/…/d100` 18.3 ms serial), row loop 1.7 %. The index rebuild (the RP-7 / WP-115
  concern, 65 → 18 ms since WP-109) is now minor; the projected sub-tries of a refined b1 set (many single-node
  dimensions at level 0) dominate → **WP-21** applies to refined DSGs.
- **Batch gate gone (WP-128)**: c100us 1 → 16 t now 6.1x (d10) / 8.7x (d20) [1.87 / 1.71x]. d10's 16-t profile is
  still 50.6 % libgomp (146 MIs in 14 rounds; few large TGs per batch) → load balance of small batches is the next
  item (≈ −0.05 s if d10 reached d20's 8.7x).
- **Spin-wait** (engine at 16 t vs. 1 t): d100 s10 74 → 93 ms (passive 76), bnone 137 → 171 (140), s1 40 → 51 (42),
  osc 34 → 41 (36): ≈ −0.06 s engine; `refine/` passive vs. default −45 ms (6 SG cases; RP-7 −86 ms; dsg cheap −16 ms).
- **Low-d gain kernel**: cont b0 d2 unchanged (589 → 333 ms, 1.77x, 4 t = 16 t; indicator 310 ms) → ≈ −0.27 s at ≈ 10x.
- Per-call engine preparation (s10 vs. s1, d100): engine 93 vs. 51 ms (75 vs. 56 rounds) → ≤ 41 ms [≤ 45].
- Grid-side (1-t profiles): `computeMetaValues` 2.9 % of d100 s10 (≈ 15 ms), 5.2 % of bnone (≈ 24 ms), 14.3 % of micro
  `refine_steps10` d100; engine items `backwardBoxDifference` 3.9 / 5.2 %, `pointCount`, `storeBatchValues`,
  `isAdmissible`, `memcmp` 1–5 % each; kernel ([unknown]: page faults) 8.4 % (d100 s10), 13.4 % (bnone), 20.7 %
  (cached d50), 11–23 % of the refinement micro cases.
- Micro: `dsg_refine` d10 / d50 / d100 8.1 / 38.1 / 56.9 ms vs. SG `refine` 7.9 / 33.9 / 67.2 ms; `dsg_refine_steps10`
  d100 131.8 vs. 119.3 ms (DSG update per step: delta nodes + sort).

### Allocator and page faults (`malloc-tunables.md`)

Experiment (exploratory, not a proposal for the judged configuration): rp-8 with
`GLIBC_TUNABLES=glibc.malloc.mmap_threshold=4294967296:glibc.malloc.trim_threshold=4294967296` (freed memory stays in the
heap instead of going back to the kernel) vs. default, `run e2e` on quad/dsg, two quad/sg d2, interplin/dsg and all
`refine/` cases.
- **Warm** (perf.py defaults, 1 warm-up + 3 samples): `refine/` cheap 1.232 → 1.138 s (−93 ms, 7.6 %), `refine/
  expensive` 1.211 → 1.016 s (−195 ms, 16 %): cached d50 / m4 / dsg d50 1.49 / 1.44 / 1.36x, d100 s1 1.32x, d10 L3
  cached 1.21x, d100 c1us 1.17x, d100 s10 1.15x; c100us and cont d5 unchanged. quad/dsg b1 d15 / d20 1.016 / 1.037x,
  `quad/dsg/equi-exp/b0/d3/L16` 1.20x; other quad/dsg and interplin/dsg ±0.5 %.
- **Cold** (0 warm-ups, 1 sample, 3 processes): `refine` phase only 1.017–1.050x on the cheap cases, unchanged on the
  cached ones; cached totals −29 / −31 ms = the cache teardown (munmap of the table).
- Reading: most of the warm gain is the **second sample reusing the first one's pages** (benchmark structure: a fresh
  grid / cache per sample in a warm process); the in-run part is 2–5 % of `refine` (buffers freed and re-allocated per
  round / call) plus ≈ 30 ms teardown per cached d50-class case. Real programs that refine or build many grids in one
  process see the warm numbers; one-shot programs the cold ones.
- The same mechanism explains `quad/dsg/equi-exp/b1/d15` / `d20` **generation +9 / +15 ms since WP-109** (2.3 → 11.3,
  5.1 → 20.4 ms at 16 t; 11.6 → 20.1 ms at 1 t; micro `gen/dsg/equi/b1/*` unchanged, `micro-gen-dsg-WP-109.md`): with
  the tunables both snapshots take 2.1 / 3.9–4.9 ms. WP-109's smaller trie lets glibc return the operator's memory, so
  the next sample's generation faults its pages in again; the operator phase is faster by more (−23 / −26 ms).

### Complete-SG generation at high d (`gen-probe.md`, WP-134)

`CompleteSGGenInstr(4, 50)` (316k MIs) / `(3, 100)` (177k MIs), CC b1, cold node storage, medians of 7: closure 78 / 83 ms
at 1 t, **74 / 80 ms at 16 t**; `SparseGrid` / `DeltasSparseGrid` construction 114 / 120 ms (1 t), 81 / 87 ms (16 t).
1-t profile (`gen-probe-profile-t1.txt`): **kernel 60 %** (page faults on fresh MI / closure buffers), `memset` 4.7 %,
`computeMetaValues` 14.9 %, `populateMIVecSerial` 10.8 %, `isSumLex` (sort) 5.6 %, `computeMaxLvlsAndLvlSums` 4.1 %. The
lever is first touch / zero-fill / copies of the MI buffers (≈ 63 MB MI data at d50), not the population loop.

### WP-07 sizing (`wp07-sizing.md`, `barycentric-scan.md`)

Generic weights cost **8.6 ns · n²** per call (n = 65: 37 µs, 129: 144 µs, 1025: 9.0 ms); with cached weights a
`basisValues` call costs **2.45 ns · n** (18x at n = 5 … 3600x at n = 1025). Judged share: interp/sg cheb1 d3 25 %,
equi d3 19 %, cheb1 d5 1.4 %, interp/dsg equi d3 13 % of the samples → **≈ 9 ms ≈ 0.01 s** on the suite. Micro:
`basis_values_sg/equi/b0/d3/L5` 87 % weights (≈ 7x with a cache), `…/cheb1/b0/d5/L4` 78 % (≈ 4.5x), generic 1D n65
37.6 µs vs. 84.5 ns cached. WP-110 model: P · k · 2^k basis-value calls per candidate MI (k active dimensions, P test
points); generic weights dominate the tensor sum for k ≤ 2 (≥ 17x) and for k = 3 below n ≈ 26; example k = 3, n = 65,
P = 100: 89 ms per MI generic vs. 0.4 ms cached.

### Findings → work packages (RP-8)

Re-ranking with expected savings: `summaries/RP-8-reprofiling.md` ("Profile shift / follow-ups"). In short: suite
35.35 s (1.029x since RP-7: WP-44 −1.09 s on quad/dsg, OpenBLAS spike +0.08 s on mivec); cumulative 2.069x / memory
0.699; `refine/ expensive` 2.035x (WP-128). Largest levers now: the low-d gain kernel (≈ −0.27 s on `refine/`), page
faults / buffer reuse in refinement and caching (in-run ≈ −0.05…−0.1 s, warm up to −0.3 s), WP-21 (≈ 0.2 s suite +
refined-DSG quadrature), the serial engine under spinning threads (≈ −0.06 s), batch load balance of c100us refinement
(≈ −0.05 s); WP-07 ≈ 0.01 s judged (value: WP-110).
