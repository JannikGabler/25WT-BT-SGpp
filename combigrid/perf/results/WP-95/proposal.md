# WP-95 proposal: refinement cases for the judged suite + per-run `NodeStorage` reset

Status: **proposal, awaiting the owner's decisions (D1–D7)**. Nothing protected has been changed. All numbers come
from a prototype (`proto/`: copies of the protected files with the proposed changes, built against the
`WP-95-before` libraries by `proto/build_proto.sh`): 16 threads, one process per case, 1 warm-up + 1 sample per
process, 6 processes per case (`retention.md`, `retention-raw.json`).

## 1. Retention (`NodeStorage`) — measured effect and the fix

Measurement: the same prototype binary with the reset before every pipeline run vs. without it, interleaved, 3 rounds, all 73
existing cases (+ 22 candidates):
- generation metric: median difference **10 µs per case**; the geomean keep/clear is 0.90, but those are
  sub-millisecond numbers;
- the largest shift is `quad/sg/cc-uq/b0/d2/L20`: generation 51–53 → 56–60 ms (+7 ms, +13 %) in this 3-round
  measurement; the later 5-round A/B (`e2e.md`) shows only +0.47 ms (51.2 → 51.7 ms), so the +7 ms was process
  noise;
- refinement candidates: ≈ 1.5 µs (in a sample, the lines are held by the grid itself);
- no total-metric change beyond noise.

So the retention problem is small today. It grows with expensive node families or larger keep thresholds.

Side finding: `mivec/sg/cc-exp/b1/d15/S10/n300` and `…/d20/S7` have a 60–80 ms generation spike in the first measured
sample of about 1 in 3 processes (1.4 ms otherwise). It occurs **with and without** the reset (8-sample check), so it is
a process artifact, not retention (follow-up).

**D1 (option for the retention):**
- **(a) recommended: per-run reset**, outside the timed region:
  - harness: `Suite::setBeforePipelineRun(std::function<void()>)`, called before every warm-up and sample;
  - `perf_e2e` sets it to `getGlobalNodeStorage().clear()`;
  - the harness stays dependency-free; cold storage in every run = what a user's first grid of a process pays;
  - history break: only the case above (+7 ms generation).
- (b) separate cold and warm metrics: needs two runs per sample (longer suite) and has no user meaning beyond (a).
- (c) a custom `NodeStorage` per case: every case function changes; the grids' default storage stays global, so
  it is easy to miss one.

## 2. Proposed refinement cases (group `refine/`)

Common to all cases:
- `SparseGrid::refine`, CC nodes, doubling growth, boundary offset 1, unit cube;
- **`maxBulk = 64` fixed** (= default at 16 t, thread-count independent);
- budget stops only (`maxEvaluations` = requested points, split equally over `s` calls; no `maxSeconds`).

Integrands: the Genz functions of the feature benchmark (decaying coefficients, i.e. anisotropic) move into
`perf_problems.hpp`:
- `genzGauss`, `genzOsc`, `genzGaussVector` (m ≤ 16 shifted outputs), with exact integrals in long double;
- coefficient tables depend on k only, d ≤ 256, the same coefficients as `perf_dimension_adaptive_refinement`;
- cost classes cheap / c1us / c100us via `perf::expensive` (as `expensive/`).

Indicator `product` = gain × 1/new points (cached) or gain × 1/TG points (plain), the recommended configuration.

Name: `refine/sg/cc-<genz>[-m<m>]/b1/d<d>/<root|L<l>>/<gain|product>/s<calls>/n<budget>/<cost>[-cached]`.

| # | case | purpose (guards) | total ms | CV / spread | refine split ind / engine / update ms | peak |
|---|---|---|---|---|---|---|
| R1 | `…cc-gauss/b1/d100/root/product/s10/n2M/cheap` | user loop of 10 calls at d100: grid update / canonical re-sort (**WP-127**), per-call preparation, engine bookkeeping | 194 | 2.9 % / 7.6 % | 46 / 93 / **52** | 35 MiB |
| R2 | `…cc-gauss/b1/d100/root/product/s1/n2M/cheap` | the same set grown in one call: engine rounds, indicator walk; R1 − R2 = per-call overhead | 99 | 0.5 % / 1.3 % | 39 / 51 / 6 | 35 MiB |
| R3 | `…cc-osc/b1/d50/root/gain/s10/n2M/cheap` | gain alone, other integrand (111 rounds), d50 | 96 | 0.9 % / 2.6 % | 29 / 39 / 26 | 21 MiB |
| E1 | `…cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached` | **recommended user pipeline** (cache interplay, new-points counts, cache teardown) | 188 | 1.0 % / 2.6 % | 108 / 29 / 20 | 193 MiB |
| E2 | `…cc-gauss/b1/d100/root/product/s1/n1M/c1us` | plain 1 µs at d100: evaluation loops, per-thread load of the batches (WP-111) | 132 | 1.0 % / 2.7 % | 92 / 34 / 4 | 31 MiB |
| E3 | `…cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached` | start from a complete grid: first call computes the whole closure (`beginRefinement`), concurrent cache misses | 60 | 1.9 % / 5.7 % | 51 / 3 / 0.3 | 41 MiB |
| E4 | `…cc-gauss/b1/d10/root/product/s1/n10k/c100us` | 100 µs, small batches: batch work gate (**WP-128**: 3.3x seen in WP-106), load balance | 531 | 0.0 % / 0.1 % | 530 / 0.4 / 0.1 | 13 MiB |
| E5 | `…cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached` | 100 µs cached, 5 calls (cache warm across calls) | 548 | 0.0 % / 0.1 % | 546 / 1 / 0.6 | 14 MiB |
| V1 | `…cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached` | vector outputs (m = 4, max norm), compare E1 | 199 | 1.0 % / 2.5 % | 118 / 31 / 18 | 204 MiB |

**Sum ≈ 2.05 s per pass** (cheap 0.39 s, expensive 1.66 s). Estimated A/B time: 5 rounds ≈ 1.5–2 min. Full e2e A/B
+≈ 7 %.

Candidates measured and not recommended (numbers in `retention.md` / below):
- d10 cheap s10 n1M: 12 ms, CV 13 %; n4M: 35 ms, indicator-bound, adds nothing over R1–R3;
- d100 cheap-cached n2M: 580 ms, **731 MiB**. With a cheap f, caching is not a recommended configuration. Teardown of
  the cache alone takes 109 ms (≈ 100 ns per entry) and keys take 8d bytes (follow-up);
- d100 s10 n1M cheap (≈ R1 at half size), d100 osc gain s10 (≈ R1 + R3), d50 gauss s10 cheap (CV 4.1 %);
- d100 c1us-cached s10 (353 ms, 387 MiB; ≈ E1 at d100);
- d50 c100us-cached s1 (329 ms; alternative to E5);
- m16 cheap-cached (233 ms, 245 MiB);
- m4 c100us-cached (≈ E5 with vector).

**D2 (case set)**:
- minimal = R1, R2, E1, E4, V1 (≈ 1.2 s);
- **recommended = the 9 above**;
- extended = + d100 c1us-cached s10 + d50 c100us-cached + m16 cheap-cached (≈ 2.95 s, peak ≤ 387 MiB).

## 3. Metrics (harness + `perf.py`)

Phases:
- `setup`: f, indicators, generation instruction;
- `generation`: the start grid (root: 0.03 ms, kept for uniformity);
- `refine`: all calls, wall time.

Derived metrics via a new `PipelineRun::record(name, seconds)` (the harness gets the per-run hook anyway). Sums over the calls, from
`DimAdaptRefStatistics`:
- `indicator` = Σ `indicatorSeconds` (evaluations + the indicator's own work);
- `engine` = Σ (`seconds` − `indicatorSeconds`);
- `update` = Σ (wall of the call − `seconds`): the grid's re-sort + meta, the WP-127 target.

CVs of `update`: 0.2–1.7 % on the cheap cases. `total` includes the teardown (cache destruction 30 ms in E1 in a
fresh process).

Counters: nMI, nTG, requested points, rounds. No evaluation counter in timed runs (WP-76: atomic +30 %). Counts are
in the reference suite.

**D3 (metrics)**:
- **recommended**: `record` + the three derived metrics, `perf.py ab` default metrics `total,operator,generation,refine,update`
  (`indicator` / `engine` via `--metrics`);
- alternative: phases only (`refine`), no harness API addition beyond the hook.

## 4. Grouping and ranking

**D4**: own group `refine/` in `perf.py` (`CASE_GROUPS`, `case_group`; otherwise the new cases would enter the
suite's sum line):
- **recommended: two sum lines**:
  - `refine/` (cheap: bookkeeping, ranks WP-127 / WP-109 / engine work);
  - `refine/ expensive` (c1us / c100us: evaluation-bound, ranks WP-128 / WP-111);
  - cached cases ranked (E1 is the recommended pipeline; unlike `expensive/ cached`);
- alternative: one `refine/` line;
- alternative: expensive refinement cases as `expensive/refine/...` in the WP-76 groups, but then the cached ones
  (E1, E5, V1) become unranked.

Not in the cheap suite's sum (no history break of the suite line).

## 5. Reference cases (`perf_reference`)

7 cases at budget 50k (0.2 s for all; **bitwise equal at 1 and 16 threads** in the prototype, cached and
complete-start cases included):
- the configurations of R1, R2, R3, E1 (cheap f), E3, V1 (m16), and d10 s10;
- `values` = the gain's integral(s), exact Genz integrals;
- `ints` = nTG, sumGP, tgHash, closureSize, closureCoeffHash, requestedPoints;
- `info` = nEvals (plain) / cacheInserts (cached).

A changed refined set fails the check (structure = functional change). A round-off change in the gain that flips a
ranking tie would also show up as FAIL; the owner decides. **D5**: accept this list (or the subset matching D2).

## 6. Noise, wait policy, A/A procedure

- Noise model: an 8-round A/A of the new cases → entries for `baseline/noise_e2e.json`, as WP-76 did (owner patch). **D6**: yes / no.
- Wait policy:
  - judged runs keep the default (what users get);
  - for refinement differences below ≈ 2 %: a cross-check with `OMP_WAIT_POLICY=passive python3 perf.py ab …
    --filter '^refine/'` (works today: `perf.py` passes the environment through);
  - proposed small `perf.py` addition: the report's environment line shows `OMP_WAIT_POLICY` if set. **D7**: yes / no.
- Old cases:
  - the owner applies the patch and rehashes;
  - `WP-95-after` = same libraries, new `perf_e2e` / `perf_reference`;
  - full `perf.py ab e2e WP-95-before WP-95-after` (A/A incl. the reset and code placement; generation shift reported);
  - `refcheck` (old cases unchanged + new reference lines).

## 7. Patch contents (after the decisions)

- `perf_harness.hpp`: `setBeforePipelineRun`, `PipelineRun::record` (+ docs).
- `perf_problems.hpp`: Genz functions + exact integrals.
- `perf_e2e.cpp`: reset hook, group `refine/`.
- `perf_reference.cpp` + `reference.jsonl`: new lines (old lines unchanged).
- `perf.py`: groups, default metrics, optional wait-policy line.
- Optional: `baseline/noise_e2e.json`.
- Unprotected (by me): `README.md` (group, metrics, reset, history break), `CLAUDE.md` / module docs where needed.
- No library change, no new micro case. `micro/dim_adapt_ref/*` checked to still run.

## 8. Findings for follow-ups / documentation

- `CachedSourceFunc` at high d:
  - keys of 8d bytes per point: d100 ≈ 1 M entries → 731 MiB;
  - destruction ≈ 100 ns per entry (109 ms at d100);
  - fresh-process first-touch cost: E1 188 ms per process vs. 129 ms in a long-lived process (indicator 108 vs. 83
    ms, teardown 31 vs. < 1 ms);
  - candidate WP: compact keys, arena storage.
- Step-wise refinement at d100: 10 calls cost 2x one call for the same set:
  - update 52 vs. 6 ms;
  - engine 93 vs. 51 ms (per-call preparation);
  - WP-127 targets only the first.
- `mivec` d15 / d20 first-sample generation spike (60–80 ms, 1 in 3 processes, independent of the reset).
- `perf_dimension_adaptive_refinement` could use the protected Genz functions (unprotected follow-up); `ab_dar.py`
  becomes unnecessary for judged refinement A/Bs.

## 9. Owner decisions (2026-12-14) and addendum: other nodes, offsets, integrand families

**Decisions**: D1–D7 approved as recommended (owner, in-session).

**Owner's question**: should refinement cases also use other node families, boundary offsets or integrand
families? Measured with the prototype (`variants-raw.jsonl`, `lowd-raw.jsonl`):
- 16 t, product indicator, 10 calls;
- one process per case, 1 warm-up + 1 sample; 2 rounds for the d ≥ 10 variants, 1 round for low d.

Findings at d ≥ 10 (gauss d10 / d100 cheap, d50 c1us-cached):
- **Node families** cc / equi / cheb1: sets, rounds and times within ±4 % (d100: 196 / 204 / 196 ms). The engine and the
  indicators contain no family-specific code beyond the per-level quadrature weights and the new-point counts. Families
  stay covered by the operator cases. → no extra case.
- **Offset b2** (d100): 2.9x the MIs for the same points (46.6k vs. 16.0k), 520 vs. 196 ms (engine 285, update 126):
  - same code paths as R1, only a heavier load;
  - **b0 at d ≥ 8 is degenerate**: the root alone has 3^d points (d10: 59 049; nothing added).
  - → no extra case (b2 d100 as a heavier R1 would be an option).
- **Integrand families** at d100:
  - ppeak 252 ms (indicator 111: dearer f);
  - cont (kink) 247 ms (19.3k MIs, levels up to 9);
  - isotropic exp 212 ms (rel. error 8e-2: unconverged, complete-like low levels);
  - same code paths, shapes moderately different. → no extra case beyond R1–R3.

**Low d, deep levels — a different regime** (cc, d2 / d3 / d5, budgets 4M / 16M, cheap):
- Few MIs (46–2 335), levels 13–19, indicator 85–98 % of the call, few huge tensor grids per batch.
- **1 → 16 threads: d2 1.8x** (cont b0 n16M: 591 → 335 ms), d3 6.0x, d5 10.1x.
  - The gain indicator parallelizes over the MIs of a batch, not within a tensor grid.
  - At d2 this is the largest parallel inefficiency of the refinement, and no high-d case can show it.
- **Gauss at low d converges to round-off** (rel. error 1e-14) and then refines noise into level-19 lines:
  - pathological for a benchmark (sets decided by round-off; fragile reference);
  - the kink function `cont` (exp(-Σ a_k |x_k − u_k|)) needs deep levels for real (rel. error 2e-10 at n16M).
- b0 vs. b1 at d2: same regime (cont d2 n16M 333 vs. 276 ms). b0 covers boundary nodes on every level, like the judged
  low-d operator cases.
- Deterministic: cont b0 d2 (n4M, n16M) and gauss b0 d3 give bitwise equal integrals, MI counts and requested points
  at 1 / 3 / 16 threads.

**Recommendation (D8)**:
- add **L1 `refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap`**: 335 ms, 38 MiB. It guards / ranks
  intra-tensor-grid parallelism of the gain's kernel (follow-up WP) and the large-line / weight paths of deep levels;
- optionally **L2 `…cc-cont/b1/d5/root/product/s10/n16M/cheap`**: 70 ms, scales 10x; middle ground;
- reference case at d2 b0 cont, budget 200k;
- the integrand `genzCont` (+ exact integral) joins `perf_problems.hpp`;
- group `refine/` (cheap). No further node families / offsets.
- Cost: +0.34 s (+0.07 s with L2) per pass.

**Owner 2026-12-14**: L1 and L2 added to the agreed set (D8).

### Addendum 2: no boundary nodes (offset = `std::numeric_limits<LvlType>::max()`)

Owner's question: is "no boundary nodes" a useful case? Measured (`noboundary-raw.jsonl`; 16 t, 2 processes per case;
b1 / b2 / none):

| configuration | b1 | b2 | none |
|---|---|---|---|
| cc gauss d100 n2M cheap: total ms (nMI) | 202 (16.0k) | 517 (46.6k) | 546 (48.9k) |
| equi gauss d100 n2M cheap | 197 (16.2k) | 476 (39.8k) | 459 (38.3k) |
| cc gauss d50 n1M c1us-cached | 190 (6.5k) | 216 (19.2k) | 215 (20.2k) |
| cc cont d2 n16M cheap (L1 at b1) | 276 (162) | 265 (162) | 273 (166) |
| cc cont d5 n16M cheap (L2) | 70 (2.3k) | 79 (2.8k) | 90 (3.0k) |

- At high d, "none" ≈ b2 (within 0–6 %). Both differ strongly from b1: 3x the MIs for the same points, because a
  level-1 tensor grid adds 3 instead of 5 points per dimension. The call becomes bookkeeping-bound: at d100 n2M,
  engine 298 + update 132 of 546 ms, indicator only 17 %.
- At low d, no new regime (L1 / L2 shapes and times within ±15 %).
- Code paths: quadrature rules without boundary nodes on every level (Fejér 2 for CC, extended end panels for equi) in
  the gain's weights, and node lines without boundary nodes. Otherwise the same engine.
- Realism: forward UQ with an unbounded input distribution (inverse-CDF transform) cannot evaluate boundary nodes.
  "None" is the natural setting there; b2 has no comparable use case.
- Accuracy note (documentation): gauss d100 at 2M requested points has rel. error 2.2e-7 without boundary nodes vs.
  8.9e-6 at b1. For functions that are not concentrated at the boundary, boundary nodes cost points without gain.
- Candidate **N1 `refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap`**:
  - 307–322 ms (3 processes), 27.7k MIs, 85 MiB at n2M (less at n1M);
  - indicator 50 / engine 168 / update 74 ms: the most bookkeeping-heavy case (≈ 84 % outside the indicator), the
    strongest WP-127 / engine case;
  - deterministic: integral, MI count and requested points bitwise equal at 1 / 3 / 16 t.
- Recommendation (D9):
  - add N1 to the cheap group `refine/` (+0.31 s per pass), plus a reference case at budget 50k;
  - name the offset `bnone`;
  - no b2 case and no low-d no-boundary case (no new information).
