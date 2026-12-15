# RP-7 — Re-profiling after WP-77 / WP-127 (+ first cumulative view of the refinement groups)

Status: PROPOSED · Type: re-profiling · Date: 2026-12-15 · Base commit: 55b52accf
Recommendation: accept (measurement only). Results:
- the suite stands at 36.38 s (0.999x since RP-6): WP-77's −0.38 s is cancelled by a DSG row-loop **placement flip** (+0.42 s, same instructions; WP-100's mechanism, now at the slow offset in HEAD) → owner decision on WP-100's pin;
- largest new levers: the **refinement batch gate** (WP-128, ≈ −0.75 s = 45 % of `refine/ expensive`), the **low-d gain kernel** (WP-111, ≈ −0.28 s = 27 % of `refine/`), the serial engine under spinning threads (≈ −0.09 s);
- **WP-115** (DSG quadrature index ≈ 65 ms serial at d100) belongs before or into WP-109.

Machine: `perf.py calibrate` e2e 1.008 burst / 1.005 sustained, micro 1.001 / 1.000 (1.000 = as at baseline time)

## Change
- None in the source. Snapshot `rp-7` = HEAD 55b52accf (in-tree `perf.py build normal`, `perf.py test` passed; library identical to `WP-127-after-rename`). `baseline`, `rp-6`, `WP-95-after` existed (not rebuilt).
- Measurements: `ab e2e baseline rp-7` (full, 85 cases), `ab e2e rp-6 rp-7` (73 cases, no `refine/`), `ab e2e WP-95-after rp-7 --filter '^refine/'` (+ passive), `ab micro rp-6 rp-7` (123 classic cases), `ab micro WP-95-after rp-7` (refinement micro), refinement runs at 1 / 4 / 16 t (+ passive), cached runs at 1 / 16 t, 45 profiles at 16 t + 10 at 1 t, `perf stat` placement check, DSG-index probe.
- Files: `ANALYSIS.md` (section "Re-profiling RP-7" + contents line), `results/RP-7/` (reports, `groups.md`, `refine-shares*.md`, `profile-splits.md`, `profiles/`, `dsg-index.md`, `dsg-placement-check.txt`, `placement.txt`, scripts `groups.py`, `refine_shares.py`, `run_profiles*.sh`, `dsg_index_probe.cpp` + `build_probes.sh`).

## Gain vs. cost
- Cumulative baseline → rp-7 (38 common cases, 16 t): **69.76 → 34.79 s (2.005x)** [RP-6 2.014x]; d ≥ 7 1.97x. 36 faster, 1 noise, 1 SLOWER (`quad/dsg/cc-uq/b0/d10/L7` 0.987 = placement below + WP-95's uq-integrand placement).
- Suite (48): **36.33 → 36.38 s (0.999x)**. `expensive/` 17.75 → **15.69 s (1.131x)**, cached 1.04 → 1.01 s (1.031x), `refine/` 1.124 → **1.044 s** (1.077x, = WP-127), `refine/ expensive` 1.674 → 1.649 s (1.015x; passive 1.011x).

| group (rp-7) | baseline → rp-7 | rp-6 → rp-7 | share |
|---|---|---|---|
| quad/sg 8.04 s | 2.77x | 1.015x (equi d2 L20 1.31x) | 22.1 % |
| quad/dsg 18.13 s | 1.47x | **0.977x** (all 7 large cases 0.969–0.988: placement) | **49.8 %** |
| interp/sg 4.12 s | 1.60x | 1.024x (d2 / d3 1.12–1.59x, d10 L2 0.985 as modelled) | 11.3 % |
| interplin/sg 3.47 s | 1.44x | 1.017x | 9.5 % |
| mivec 1.01 s | 9.08x | 1.084x (d10 1.18x) | 2.8 % |
| interp/dsg 0.83 s · interplin/dsg 0.78 s | – | 0.998x · 1.011x | 2.3 · 2.2 % |

- **Memory**: baseline → rp-7 geomean **0.720** [0.716], 23 `MEM−`, 11 `MEM+` (+0.6–2.5 MiB, small cases). rp-6 → rp-7 1.021: 49 `MEM+` of +0.4–0.8 MiB (floor 10.5 → 10.7 MiB), `MEM−` sg equi d2 L20 127 → 91 MiB, sg cc d2 L20 190 → 170 MiB.
- API / functionality: none. Maintainability: n/a.

## Tests
- n/a (no code change). `perf.py test` (normal, HEAD) passed; `perf.py verify` OK at start and end.

## Reference check
- `perf.py refcheck --snapshot rp-7`: WARN at 1 and 16 t: the 3 pre-existing `interp/{sg,dsg}/equi/b0/…/cos-shifted` lines (since WP-120; identical in WP-95 / 127), 0 FAIL, 152 OK.

## Benchmarks (A = baseline / rp-6 / WP-95-after, B = rp-7; speedup = A/B)
L1 micro (1 t): classic 14.130 → 14.016 s (1.008x; kernels ±2 %). `gen/sg/equi/b0/d5/L10` 0.468x (+105 µs, WP-117's sort; e2e-invisible); `quad_dsg/build/…/b1/d15` 0.780x (+1.2 ms); refinement `refine_steps10` d50 / d100 1.233 / 1.304x; `engine` d100 1.21x = `perf_micro` binary (same library vs. `WP-127-before` 0.994x).

L3 e2e (16 t, `total`):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d10/L7 (A = rp-6) | 5.403 s | 5.533 s | 0.976 | [0.973, 0.980] |
| quad/dsg/cc-uq/b0/d10/L7 (A = rp-6) | 6.874 s | 7.051 s | 0.974 | [0.968, 0.980] |
| expensive/mivec/dsg/…/d15/S6/n300/c100us (A = rp-6) | 881.4 ms | 550.8 ms | 1.601 | [1.595, 1.607] |
| expensive/quad/sg/…/d10/L4/c100us-cached (A = rp-6) | 577.6 ms | 620.9 ms | 0.929 | [0.925, 0.934] |
| refine/…/b1/d100/…/s10/n2M/cheap (A = WP-95-after) | 200.6 ms | 175.5 ms | 1.149 | [1.099, 1.202] |
| refine/…/bnone/d100/…/s10/n1M/cheap (A = WP-95-after) | 311.8 ms | 267.8 ms | 1.158 | [1.112, 1.206] |

Sum of medians (38 common, A = baseline): A = 69.762 s, B = 34.789 s, saved = 34.973 s · Full reports: `combigrid/perf/results/RP-7/`

Peak memory (largest rp-7): `refine/…-m4…-cached` 204.5 MiB, `refine/…/d50/…c1us-cached` 194.2, sg cc d2 L20 824 → 178.5 (MEM−), sg equi d2 L20 364 → 91.7 (MEM−), dsg b1 d20 331 → 81.1 (MEM−), interplin d8 cached 60.1 MiB. Geomean B/A = 0.720 · process floor A = 10.3 MiB, B = 10.5 MiB

## Attempts not kept
- None (measurement only). The first refinement profiles at 16 t were 67–81 % libgomp (spinning pool threads hide the serial engine) → added 1-t profiles of the same cases.

## Answers to the RP-7 questions
1. **Groups**: above. No operator hot-spot ranking shift: quad/dsg b0 d7 / d10 row loop **6.06 s** [5.74; +0.32 = placement] (`updateCoeffSums` 2.18, `compRowWeights` 1.59, evaluate + addScaled 0.96, rest 1.33), integrand 8.52 s; b1 builder 0.24 s; quad/sg `sumOverRows` 0.55 s. WP-77 cut TG-tail libgomp (dsg d3 23 → 14 %, interp/sg d2 43 → 17 %).
2. **Refinement** (`refine-shares.md`, 16 t): cheap high-d cases are engine + update 58–79 % of `refine` (d100 s10: indicator 59 / engine 98 / update 29 ms); low d / c100us are indicator 93–100 %.
   - Spin-wait: the serial engine is slower at 16 t than at 1 / 4 t (d100 s10 79 / 76 → 98 ms, bnone 140 → 172 ms); passive: `refine/` −86 ms (8 %), d100 s10 1.17x.
   - Per-call preparation (s10 vs. s1, d100): engine +45 ms (+19 rounds), ≤ 4–5 ms per call → the "engine state kept" option ≤ 36–45 ms.
   - Incremental meta pass: `computeMetaValues` ≈ 16 ms (d100 s10), 23 ms (bnone), 12.1 % of micro `refine_steps10` d100 → ≈ −0.04 s on `refine/`.
   - Page faults: kernel 7–13 % of 1-t e2e refinement runs, 19–35 % of refinement micro cases.
   - Batch gate (WP-128): c100us cases 1 → 16 t only 1.87x / 1.71x (531 / 549 ms = 1.08 s of 1.65 s); with WP-106's gate-1 numbers ≈ −0.7…−0.8 s.
   - WP-115: index on refined sets 0.4 / 20 / **65 ms** at d10 / d50 / d100 (serial; `dsg-index.md`) = 3.5x a whole SG refine call at d100.
3. **Caching**: cached c1us interplin d8 efficiency **0.43** (was 0.20 in WP-76); `find` 18.2 % ≈ integrand 18.5 %; table work ≈ 0.12 s over the judged cached cases; teardown 29–31 ms per cached d50 run (16 %), 160 MiB cache; `XXH3_hashLong` 9.3 % at 1 t (400-B keys). Suggested order: WP-78 + WP-130 in one session (same insert path, ≈ −0.06 s each + memory), after WP-128.
4. **WP-123**: yes. `mivec` d15 generation per round 1.4 / 9.0 / 80 / 89 / 9.1 ms, d20 1.9–15 ms; OpenBLAS pool also 20–24 % of the samples in the c100us refinement processes, 19 / 40 % in mivec d15 / d20.
5. **On-hold small WPs**: none crossed the bar except WP-44 (unchanged 0.2–0.3 s; row loop 6.06 s). WP-51 shrank (dsg d3 libgomp 14 %, ≤ 0.02 s). New lever of that size: the DSG placement pin (revives WP-100, see follow-ups).
6. **Memory**: above; cached refinement d50 194 MiB vs. plain d100 31 MiB; d100 cached not in the suite (WP-95: 731 MiB at ≈ 1 M entries).

## Profile shift / follow-ups
Re-ranked expected savings (rp-7: suite 36.38 s, `expensive/` 15.69, cached 1.01, `refine/` 1.04, `refine/ expensive` 1.65 s):
1. **WP-128 — refinement batch gate**: ≈ **−0.7…−0.8 s** on `refine/ expensive` (45 %; c100us E4 / E5 scale 1.7–1.9x). Unranked "for later" (owner 12-13), but over the significance bar.
2. **DSG row-loop placement** (revives WP-100, rejected 12-02 "findings kept, code unchanged"): quad/dsg 0.969–0.988x vs. rp-6, **+0.42 s**, same instructions, op-cache misses ×1.24–1.46, loop at offset 14 since before WP-95. The reason still applies as a principle; the evidence changed: HEAD now sits at the slow offset. WP-100's `[[gnu::used]]` pin measured −0.447 s → owner decision.
3. **WP-111 — low-d gain kernel** (intra-TG parallelism of large TGs): cont d2 1.74x scaling → ≈ **−0.28 s** on `refine/` (27 %).
4. **WP-44**: 0.2–0.3 s (unchanged). **WP-21**: 0.1–0.15 s (unchanged).
5. **WP-111 — serial engine**: spin-wait −0.09 s (passive; options: less serial work after batches, docs note), per-call state ≤ 0.04 s, incremental meta pass ≈ 0.04 s, page faults (buffer reuse).
6. **WP-115**: precondition of WP-109 (65 ms per index rebuild at d100); parallel or incremental update of the index.
7. **WP-78 + WP-130**: ≈ −0.06 s each on cached cases + ≈ 160 MiB cache at d50 (compact keys also cut `XXH3_hashLong`); **WP-87** (concurrent misses): `expensive/quad/sg` cached 0.930x since WP-77 (+43 ms).
8. **WP-74**: 0.05–0.08 s suite / ≈ 0.15 s `expensive/` (unchanged). **WP-123**: still present (above).
- **Ranking inputs (rp-7, 16 t)** for PLAN.md: quad/sg 8.04 s · quad/dsg 18.13 · interp/sg 4.12 · interplin/sg 3.47 · mivec 1.01 · interp/dsg 0.83 · interplin/dsg 0.78 · `expensive/` 15.69 · cached 1.01 · `refine/` 1.04 · `refine/ expensive` 1.65 s.
- Hygiene: `tools/sparse_grid/tensor_grid_order.cpp:21` `// TODO:` without user name (cpplint warning in every build, from WP-127) → code-hygiene backlog.
- Measurement notes (LESSONS):
  - refinement profiles at 16 t are 67–81 % libgomp → profile the engine at 1 t;
  - `micro/dim_adapt_ref/engine/…/d100` differs 1.21x between `perf_micro` binaries with the same library → compare it only within one binary;
  - the DSG row loop flipped to offset 14 (check `results/WP-100/placement.py` before attributing a `quad/dsg/` shift).
- Documentation backlog:
  - `OMP_WAIT_POLICY=passive` speeds up refinement-heavy programs (cheap f, high d) by 1.1–1.17x (serial engine next to spinning threads);
  - a `CachedSourceFunc` at d50 holds ≈ 160 MiB after 1 M requested points and needs ≈ 30 ms to destroy;
  - the DSG quadrature of a refined d100 set pays ≈ 65 ms (serial) for its index on the first call.

## Revert
Nothing to revert in code. To discard: `git restore combigrid/perf/ANALYSIS.md`, delete `combigrid/perf/results/RP-7/` and this summary (`.work/snapshots/rp-7`, `.work/profiles/` are git-ignored).
