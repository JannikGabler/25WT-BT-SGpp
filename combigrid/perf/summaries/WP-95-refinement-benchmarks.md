# WP-95 — Refinement benchmarks in the judged suite + per-run `NodeStorage` reset in the e2e harness

Status: PROPOSED · Type: exploration + implementation of the agreed cases (benchmark / measurement) ·
Date: 2026-12-14 · Base commit: 0b21dfceb
Recommendation: accept.
- 12 judged refinement cases + 9 reference cases, agreed in-session (D1–D9, `results/WP-95/decisions.md`): stable
  (8-round A/A all within noise), deterministic (1 / 16 t bitwise), ≈ 2.75 s per pass.
- The retention problem is solved by a per-run reset that has no effect on `total` / `operator`.
- Old cases stay comparable: libraries byte-identical; A/A 0.998x / 0.999x, explained.

Machine: `perf.py calibrate` e2e 1.002 / 1.000, micro 1.000 / 1.000 (start); e2e 1.003 / 1.000, micro 0.995 / 1.002
(before the measurements).

## Change
- Procedure (owner 2026-12-14): proposal first (`results/WP-95/proposal.md`), agreed in-session, then patches.
  - Decisions: D1 per-run reset; D2 9 cases; D3 recorded metrics; D4 two sum lines; D5 reference cases; D6 noise
    entries; D7 wait-policy line.
  - Owner follow-up questions added L1 / L2 (low d, deep levels, kink integrand; D8) and N1 (no boundary nodes; D9).
  - Measured and rejected (no new information): other node families (cc / equi / cheb1 within ±4 %), b2 (≈ no
    boundary), ppeak / isotropic exp, b0 at d ≥ 8 (degenerate: 3^d root).
- Protected files: patch `results/WP-95/refinement-cases.patch`, applied by the owner and rehashed:
  - `perf_harness.hpp`: `Suite::setBeforePipelineRun` (before every warm-up / sample, outside the timed region) and
    `PipelineRun::record` (durations measured by the case);
  - `perf_problems.hpp`: Genz `gauss` / `osc` / `cont` + `genzGaussVector` (m ≤ 16), exact long-double integrals,
    d ≤ 256;
  - `perf_e2e.cpp`: `getGlobalNodeStorage().clear()` per run; group `refine/` (12 cases, `maxBulk` 64 fixed, budget
    stops); metrics `refine` + recorded `indicator` / `engine` / `update`;
  - `perf_reference.cpp` + `reference.jsonl`: 9 `refine/` cases (146 → 155); `ints` include the refined closure +
    coefficients;
  - `perf.py`: groups `refine/` and `refine/ expensive`; `ab` default metrics + `refine,update`; `OMP_WAIT_POLICY` in
    the environment.
- `results/WP-95/noise-refine.patch` (applied by the owner and rehashed): `baseline/noise_e2e.json` +12 entries
  (63 → 75) from the 8-round A/A.
- Unprotected: `combigrid/perf/README.md` (group `refine/`, metrics, reset, wait policy, reference count).
- Files in `results/WP-95/`: `proposal.md`, `decisions.md`, patches, `staged/` (final files), `proto/` (prototype +
  `build_proto.sh`), `hybrid/` (reset vs. placement), reports.

## Gain vs. cost
- Gain: coverage. The refinement has judged cases for WP-127 (update), WP-128 (gate: E4 / E5), WP-111 (load: E2,
  L1) and WP-109 (later DSG variants).
  - Per pass: `refine/` 1.09 s, `refine/ expensive` 1.65 s (8-round medians).
  - Full e2e A/B: 19.5 min, of which the new group ≈ 1 min.
- Memory: new cases 13–205 MiB; cached c1us d50 ≈ 195 MiB, m4 205 MiB. Old cases: geomean 1.006, 0 MEM flags.
- API / functionality: none; library byte-identical (`lib*.so` before = after). Maintainability: +582 lines of
  protected benchmark code.

## Tests
- No library change. Debug `test --repeat 3` ✓ (before and after) · normal `--repeat 3` ✓ · ASan n.a.
- Debug `perf_reference --filter ^refine/`: no assertion; refined sets identical to the optimized build, integrals
  within 1.8e-13 rel. (O0 vs. O3 + FMA: the structure check is not fragile against round-off).

## Reference check
- `perf.py refcheck --snapshot WP-95-after`: 152 OK + 3 WARN at 1 and 16 t. The WARNs are the 3 pre-existing
  `interp/{sg,dsg}/equi/b0/…/cos-shifted` cases, identical to `WP-95-before`.
- The 146 old lines are bitwise unchanged at 1 / 16 t. New lines are bitwise equal at 1 / 16 t; rel. errors
  1e-3 (gauss d50 / d100 at 50k) … 5e-7.

## Benchmarks (A = WP-95-before, B = WP-95-after; same libraries, new `perf_e2e`)
L1 micro (1 t, `^micro/dim_adapt_ref/`, 60 cases, `micro.md`): all run; sum 1.000x.
- One case flagged: `engine/d50` 0.990 [0.981, 0.999] (only the harness header changed: noise / placement).

L2/L3 e2e (16 t, full suite, 5 rounds, `e2e.md`): A/A of the 73 old cases: 69 within noise, 3 SLOWER, 1 faster.

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.975 s | 7.060 s | 0.988 | [0.982, 0.994] |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.477 s | 1.489 s | 0.991 | [0.987, 0.995] |
| quad/sg/cc-uq/b0/d7/L7 | total | 687.4 ms | 693.6 ms | 0.990 | [0.981, 1.000] |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 19.6 ms | 10.9 ms | 3.6 | first-sample spike in A (100–111 ms in 2 of 5) |

- Sums: suite 36.303 → 36.366 s (0.998x) · `expensive/` 0.999x · cached 0.999x.
- Attribution of the 3 SLOWER, all in the operator phase (`hybrid/`: the same flags, a hybrid binary without / with the
  reset):
  - the reset alone gives 1.000 / 1.003 / 1.002;
  - the binary placement alone gives 0.996 / 0.992 / 0.987;
  - so the cause is the uq integrand's placement in the new binary (as WP-76 for `exp`), not the reset.
- Generation shift (reset, intended): median +10 µs per case; max +0.47 ms (`quad/sg/cc-uq/b0/d2/L20`, 51.2 → 51.7
  ms); ≤ 0.19 % of any total. Small history break; a 3-round pre-measurement had suggested +7 ms (noise).
- New group, 8-round A/A of `WP-95-after` (`e2e-refine-aa-r8.md`): all 12 cases within noise in every metric.
  - Sums 1.002x / 0.999x; `total` CIs ±0.2–2 %; `update` CIs ±0.2–4 % (cheap cases ≤ ±1 %).
  - `refine/`: d100 s10 195 ms, d100 s1 99 ms, osc d50 95 ms, d100 none 299 ms, cont d2 336 ms, cont d5 70 ms.
  - `refine/ expensive`: E1 186 ms, E2 133 ms, E3 59 ms, E4 530 ms, E5 547 ms, V1 197 ms.

## Attempts not kept
- Prototype candidates not chosen (`proposal.md` §2, §9):
  - d10 cheap (12 ms, CV 13 %);
  - d100 cheap-cached (580 ms, 731 MiB; caching a cheap f is not a recommended use);
  - m16 cheap-cached, d100 c1us-cached, d50 c100us-cached;
  - other node families / b2 / ppeak / exp / gauss at low d (converges to round-off, then refines noise into level-19
    lines; fragile reference).
- clang-format of the protected files reflowed existing lines (formatter version); those hunks were restored, so the
  patch touches old code only in two doc comments.

## Profile shift / follow-ups
- **Gain-indicator parallelism at low d** (L1): the indicator parallelizes over the MIs of a batch only, so d2 scales
  1.8x from 1 to 16 t (d3 6x, d5 10x). Candidate WP: intra-TG parallelism of the gain kernel for large TGs.
- **Step-wise refinement**: 10 calls cost 2x one call for the same set (R1 vs. R2):
  - update 52 vs. 6 ms (WP-127);
  - engine 93 vs. 51 ms (per-call preparation, not in WP-127 → candidate);
  - no boundary nodes (N1): engine 170 + update 74 of 299 ms.
- **`CachedSourceFunc` at high d**:
  - keys of 8d bytes per point (d100, ≈ 1 M entries: 731 MiB);
  - destruction ≈ 100 ns per entry (109 ms);
  - fresh-process first-touch: E1 188 ms per process vs. 129 ms in a long-lived one.
  - Candidate WP: compact keys / arena; docs: memory note.
- `mivec` d15 / d20: 60–110 ms generation spikes in the first sample of ≈ 1 in 3 processes, with and without the reset
  (bimodality of these cases; noise model).
- `verify` reports `reference/reference.jsonl` and `baseline/noise_e2e.json` as git-modified until the owner commits
  (hashes match; as in WP-76).
- Documentation:
  - without boundary nodes, gauss d100 at 2M points has rel. error 2.2e-7 vs. 8.9e-6 at b1 (boundary nodes cost
    points without gain for functions not concentrated at the boundary);
  - the refined sets are stable across builds (O0 vs. O3);
  - `perf_dimension_adaptive_refinement` could reuse the protected Genz functions; `results/WP-108/tools/ab_dar.py` is
    obsolete for judged A/Bs.
- Wait policy: judged runs use the default; for refinement differences below ≈ 2 % run
  `OMP_WAIT_POLICY=passive … ab e2e … --filter '^refine/'` (the report's environment line shows the policy).

## Revert
- `python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`; reverts the README).
- The applied protected patch: `git apply -R combigrid/perf/results/WP-95/refinement-cases.patch` + rehash (owner).
