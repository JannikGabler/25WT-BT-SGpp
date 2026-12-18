# RP-8 — Re-profiling after WP-44 / WP-128 (+ first profile of `refine/dsg`, WP-07 sizing)

Status: PROPOSED · Type: re-profiling · Date: 2026-12-18 · Base commit: 14519d76d
Recommendation: accept (measurement only). Results:
- suite **35.35 s** (1.029x since RP-7); WP-44's pin holds (`quad/dsg` 1.064x, row loop byte-identical to WP-44-after);
- `refine/ expensive` **2.035x** (WP-128); DSG `refine` costs the same as SG `refine`, and the next DSG operator call is dominated by projected sub-tries (→ WP-21);
- WP-07 is worth ≈ 0.01 s on the judged suite; its value is WP-110 (generic weights 17x+ the tensor sum for k ≤ 2);
- new: page faults (glibc returning memory) cost 8–16 % of the warm refinement numbers (in-run 2–5 % + cache teardown); 60 % of WP-134's generation is kernel time.

Machine: `perf.py calibrate` e2e 1.004 burst / 1.001 sustained, micro 0.996 / 0.998 (1.000 = as at baseline time)

## Change
- None in the source. Snapshot `rp-8` = HEAD 14519d76d (in-tree `perf.py build normal`, `perf.py test` passed); `baseline` and `rp-7` existed (not rebuilt).
- Measurements: `ab e2e baseline rp-8` (88 cases), `ab e2e rp-7 rp-8` (88), passive `ab e2e rp-7 rp-8 --filter '^refine/'`, `ab micro rp-7 rp-8` (classic cases), refinement runs at 1 / 4 / 16 t (+ passive), 50 profiles at 16 t + 11 refinement at 1 t + 11 micro at 1 t, placement check, OpenBLAS / allocator / WP-109 generation checks, probes `barycentric_scan` (WP-07) and `gen_probe` (WP-134).
- Files: `ANALYSIS.md` (section "Re-profiling RP-8" + contents line); `results/RP-8/` (reports, `groups.md`, `refine-shares*.md`, `profile-splits.md`, `profiles/`, `placement.txt`, `malloc-tunables.md`, `wp07-sizing.md`, `barycentric-scan.md`, `gen-probe*.{md,txt}`, scripts `groups.py`, `refine_shares.py`, `malloc_compare.py`, `profile_digest.py`, `run_profiles{,_t1,_micro}.sh`, probes `barycentric_scan.cpp`, `gen_probe.cpp` + `build_probes.sh`).

## Gain vs. cost
- Cumulative baseline → rp-8 (38 common cases, 16 t): **69.84 → 33.75 s (2.069x)** [RP-7 2.005x]; d ≥ 7 2.04x. 37 faster, 1 noise (interplin/sg d2).
- Suite (48): **36.39 → 35.35 s (1.029x, −1.04 s)**. `expensive/` 15.69 → 15.68 s (1.001x), cached 1.011 → 1.009 s, `refine/` 1.017 → 0.987 s (1.031x; passive 1.018x), `refine/ expensive` 1.640 → **0.806 s (2.035x**; passive 2.030x). With the 3 `refine/dsg` cases: `refine/` 1.228 s, `refine/ expensive` 1.207 s.

| group (rp-8) | baseline → rp-8 | rp-7 → rp-8 | share |
|---|---|---|---|
| quad/sg 8.07 s | 2.77x | 0.995x (equi d10 0.982: `perf_e2e` binary, below) | 22.8 % |
| quad/dsg 17.05 s | 1.57x | **1.064x** (all 9 cases 1.03–1.10x: WP-44) | **48.2 %** |
| interp/sg 4.07 s · interplin/sg 3.47 s | 1.62x · 1.43x | 1.012x · 1.002x | 11.5 · 9.8 % |
| mivec 1.09 s | 8.48x | 0.925x (OpenBLAS spike d15 +77 ms; operators 0.99x) | 3.1 % |
| interp/dsg 0.81 s · interplin/dsg 0.78 s | – | 1.017x · 1.001x | 2.3 · 2.2 % |

- **Memory**: baseline → rp-8 geomean **0.699** [0.720], 23 `MEM−`, 8 `MEM+` (+0.6–2 MiB small cases). rp-7 → rp-8 0.978: dsg b1 d15 / d20 50.6 → 34.3 / 81.1 → 52.5 MiB (WP-109), 1 `MEM+` (refine d20 c100us-cached +0.7 MiB, WP-128). Largest: refine m4 cached 204.3, dsg d50 cached 196.7, sg d50 cached 194.0, sg cc-uq d2 L20 173.5 MiB.
- API / functionality: none. Maintainability: n/a.

## Tests
- n/a (no code change). `perf.py test` (normal, HEAD) passed; `perf.py verify` OK at start and end.

## Reference check
- `perf.py refcheck --snapshot rp-8`: WARN at 1 and 16 t: only the 3 known `interp/{sg,dsg}/equi/b0/…/cos-shifted` lines (since WP-120); 155 OK, 0 FAIL.

## Benchmarks (A = baseline / rp-7, B = rp-8; speedup = A/B)
L1 micro (1 t, `micro-rp-7-vs-rp-8.md`): sum 18.005 → 17.731 s (1.015x). `dsg/row_loop` d7 / d10 1.355 / 1.216x, `crosscall/quad_dsg/call` 1.02–1.07x, `dim_adapt_ref/refine` d50 / d100 1.07 / 1.17x, `quad_dsg/build/…/b1/d15` 2.27x. Artefacts: `gen/dsg/equi/b0/d3/L16` 0.172x (rp-7 found a retained line from an earlier case; alone both 853–863 µs), `engine/…/d100` 0.856 (binary, as at RP-7).

| case (16 t, `total`) | A | B | speedup | 95% CI |
|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d10/L7 (A = rp-7) | 5.535 s | 5.200 s | 1.065 | [1.061, 1.069] |
| quad/dsg/cc-uq/b0/d10/L7 (A = rp-7) | 7.059 s | 6.679 s | 1.057 | [1.051, 1.063] |
| refine/sg/…/d10/root/…/n10k/c100us (A = rp-7) | 530.6 ms | 161.8 ms | 3.281 | [3.269, 3.294] |
| refine/sg/…/d20/…/n20k/c100us-cached (A = rp-7) | 547.7 ms | 107.5 ms | 5.090 | [5.070, 5.111] |
| refine/sg/…/b1/d100/…/s10/n2M/cheap (A = rp-7) | 170.6 ms | 159.1 ms | 1.075 | [1.064, 1.086] |
| mivec/sg/cc-exp/b1/d15/S10/n300 (A = rp-7) | 20.2 ms | 97.8 ms | 0.209 | [0.191, 0.228] |

Sum of medians (38 common, A = baseline): A = 69.842 s, B = 33.752 s, saved = 36.090 s · Full reports: `combigrid/perf/results/RP-8/`
Peak memory: see Gain. Geomean B/A = 0.699 (vs. baseline) / 0.978 (vs. rp-7) · process floor 10.4 → 10.5 MiB

## Attempts not kept
- None (measurement only). Allocator settings (`GLIBC_TUNABLES` trim / mmap threshold) and `OPENBLAS_NUM_THREADS=1` were diagnostics only.

## Answers to the RP-8 questions
1. **Groups**: above. **WP-44 holds**: rp-8's row loop = WP-44-after byte for byte (hash 78c0fb3a34, offset 39 mod 64); b0 d7 / d10 row loop **5.43 s** [6.06] (`updateCoeffSums` 1.99, `compRowWeights` 1.34, rest 1.15, evaluate 0.75, addScaled 0.20). No hot-spot ranking shift in any operator group (shares within ±1 point of RP-7). quad/sg d10 0.982 / mivec d10 0.976: `sumOverRows` byte-identical at the same offset → presumably the new `perf_e2e` binary (unverified, ≈ 0.02 s).
2. **Refinement** (`refine-shares.md`, 16 t): cheap high-d cases engine + update 64–83 % of `refine` (d100 s10 indicator 44 / engine 93 / update 21 ms; bnone 43 / 171 / 36); low d / c100us indicator 93–100 %.
   - **DSG `refine` = SG `refine`** within 1 ms (159.0 / 158.5, 140.8 / 140.0, 161.8 / 161.7 ms). The next DSG operator call pays: d100 quadrature 72 ms at 16 t (532 ms at 1 t), of it `ProjectedSubTrieBuilder::addChildren` ≈ 292 ms at 1 t (55 %); the `CTCoeffTrie` index only ≈ 11–18 ms (WP-109 fixed the RP-7 concern).
   - WP-111 items re-sized: low-d gain kernel unchanged **≈ −0.27 s** (cont d2 1.77x, 333 ms); spin-wait **≈ −0.06 s** engine (passive −45 ms on `refine/`, RP-7 −86 ms); per-call preparation ≤ 41 ms; incremental meta pass ≈ −0.04 s (`computeMetaValues` 15 / 24 ms on d100 s10 / bnone); page faults: kernel 8–21 % of 1-t runs, allocator experiment below. New: c100us batch load balance (d10 6.1x, libgomp 51 %) ≈ −0.05 s per c100us d10 case (SG + DSG).
3. **WP-07** (`wp07-sizing.md`): generic weights **8.6 ns · n²** per call (n = 65: 37 µs, 1025: 9 ms) vs. **2.45 ns · n** cached (18–3600x). Judged share ≈ **9 ms ≈ 0.01 s** (cheb1 d3 25 %, equi d3 19 %, dsg equi d3 13 %, cheb1 d5 1.4 % of the samples). Micro: `basis_values_sg/equi` 87 % weights (≈ 7x), `…/cheb1` 78 % (≈ 4.5x), generic n65 37.6 µs vs. 84.5 ns. WP-110 model: P · k · 2^k basis-value calls per candidate MI; generic weights dominate the tensor sum for k ≤ 2 (≥ 17x) and k = 3 below n ≈ 26; k = 3, n = 65, P = 100: 89 ms (generic) vs. 0.4 ms (cached) per MI. Beyond WP-07: (dimension, level, point) basis-value tables shared across MIs (WP-110 design input).
4. **Re-checks**: WP-78 + WP-130 unchanged (cached interplin d8 `find` 18.5 % ≈ integrand 18.0 %, table ≈ 30 % ≈ 43 ms; cached refine d50 table ≈ 21 % + kernel 16 % + teardown 29 ms; ≈ −0.06 s each + the teardown / page-fault part below). **WP-123 still visible** after WP-128 (mivec d15 70–80 ms in all 10 rp-8 rounds, d20 in rp-7; `OPENBLAS_NUM_THREADS=1` removes it; ±0.08 s on suite sums). **WP-134**: 74 / 80 ms at 16 t (d50 / d100 closure), **kernel 60 %** of the 1-t profile (page faults) + `memset` 4.7 % → buffer first touch / zero-fill / copies, ≈ −40…−50 ms per generation (not judged). **WP-135**: `interplin_dsg/build` 5.2 / 1.7 / 0.2 ms (d2 / d10 / d5, 1 t) → ≤ 0.005 s; clean-up value only. On-hold: **WP-21 grows** (below); WP-74 ≈ 0.05–0.06 s (`transformFiber` + `pushToIds` 5.8–21 %), WP-51 ≤ 0.02 s (dsg d3 libgomp 15 %), WP-57 / WP-60 no new evidence → stay on hold.

## Profile shift / follow-ups
Re-ranked expected savings (rp-8: suite 35.35 s, `expensive/` 15.68, cached 1.01, `refine/` 1.23, `refine/ expensive` 1.21 s):
1. **WP-111 — low-d gain kernel** (intra-TG parallelism of large TGs): ≈ **−0.27 s** on `refine/` (22 %).
2. **WP-21 — projected sub-trie reuse** (on hold, small → revive): b1 d15 / d20 `addChildren` 7.3 / 11.4 % (≤ 0.2 s suite, realistic 0.1–0.15) **+ refined DSGs**: ≈ 55 % of the first quadrature on a refined d100 DSG (≈ −0.03…−0.04 s on `refine/`; more for users integrating several quantities on refined sets).
3. **Page faults / buffer reuse** (new, could join WP-130 + WP-111's page-fault item): in-run 2–5 % of `refine` + ≈ 30 ms cache teardown per cached d50-class case (3 judged → ≈ −0.09 s `refine/ expensive`); warm processes up to −0.09 / −0.2 s (`malloc-tunables.md`). Owner info: warm e2e refinement numbers contain 8–16 % page-fault cost from glibc returning memory between samples (benchmark structure, not a regression).
4. **WP-111 — c100us batch load balance** ≈ −0.05 s per c100us d10 case (−0.1 s `refine/ expensive`); **spin-wait** ≈ −0.06 s; incremental meta pass ≈ −0.04 s; per-call state ≤ 0.04 s.
5. **WP-78 + WP-130**: ≈ −0.06 s each + item 3's teardown, ≈ 160 MiB cache at d50.
6. **WP-74** 0.05–0.06 s. **WP-123**: still present → worth the exploration (suite-sum noise ±0.08 s; users with Armadillo). **WP-134**: re-scope to buffer first touch / zero-fill (60 % kernel). **WP-07** ≈ 0.01 s judged (stays next by owner decision: WP-110 value). **WP-135** ≈ 0.005 s (clean-up). **WP-51** ≤ 0.02 s.
- **Ranking inputs (rp-8, 16 t)** for PLAN.md: quad/sg 8.07 s · quad/dsg 17.05 · interp/sg 4.07 · interplin/sg 3.47 · mivec 1.09 (≈ 1.01 without the OpenBLAS spike) · interp/dsg 0.81 · interplin/dsg 0.78 · `expensive/` 15.68 · cached 1.01 · `refine/` 1.23 (SG 0.99) · `refine/ expensive` 1.21 (SG 0.81) s.
- WP-109 side effect (not in its summary): `quad/dsg/equi-exp/b1/d15` / `d20` generation +9 / +15 ms (2.3 → 11.3, 5.1 → 20.4 ms) = allocator (both 2.1 / ≈ 4.5 ms with trimming off); the operator gained more.
- Hygiene: cpplint "Missing username in TODO" in `quadrature_weight_table.hpp:63`, `generic_dsg_operator_context.hpp:22`, `sparse_grid_core_attributes.hpp:184` (every build) → code-hygiene backlog (with RP-7's `tensor_grid_order.cpp:21`).
- Measurement notes (LESSONS):
  - micro `gen/dsg/*` values depend on node lines retained from earlier cases in the process → compare them alone;
  - DSG b1 `generation` metric reacts ±10 ms to the allocator state (trim) since WP-109;
  - the OpenBLAS spike moves between mivec d15 / d20 with the binary (all rounds of one snapshot) → mivec ratios unreliable;
  - warm refinement e2e numbers include 8–16 % page-fault cost; cold (0 warm-up) runs isolate the in-run part.
- Documentation backlog:
  - DSG `refine` costs the same as SG `refine`; the first operator call on the refined DSG builds the operator data (d100 quadrature 72 ms at 16 t, mostly projected sub-tries);
  - programs that build or refine many grids in one process: glibc's trim / mmap thresholds (`mallopt`, `GLIBC_TUNABLES`) speed refinement up 1.1–1.5x;
  - OpenBLAS (via Armadillo) can add 70–100 ms to a short program region; `OPENBLAS_NUM_THREADS=1` avoids it;
  - generic-family (equi / cheb1) global interpolation costs ≈ 8.6 ns · n² per 1D call until WP-07.

## Revert
Nothing to revert in code. To discard: `git restore combigrid/perf/ANALYSIS.md`, delete `combigrid/perf/results/RP-8/` and this summary (`.work/snapshots/rp-8`, `.work/profiles/`, `.work/rp8-*` are git-ignored).
