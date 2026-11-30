# Optimization status — combigrid (master file)

Last processed: WP-102 (2026-12-01; accepted, commit pending) · Next free WP number: 112 ·
Last re-profiling: RP-6 (2026-11-18) · Finished WPs, results, archive: [HISTORY.md](HISTORY.md) ·
Dropped-earlier list, measurement notes: [LESSONS.md](LESSONS.md)

- **Judged**: `perf.py build normal` (= compileNormal.sh + `USE_EIGEN=1 USE_ARMADILLO=1`), GCC 15.2,
  16 threads (`OMP_PROC_BIND=close`, `OMP_PLACES=threads`), **CPU boost off** (2.0 GHz), profile
  `performance`, AC, idle; nosi (WP-13), strict aliasing on (WP-14; off only for the SWIG Java wrapper).
  Toolchain variants (Clang 21 + libomp + lld): `perf/scripts/toolchain.py`.
- **Baseline**: setup commit **fed2cdb4e**, snapshot `baseline` (if cleaned: `perf.py snapshot
  baseline --commit fed2cdb4e`), built with its own flags (flag changes count as progress); never
  re-recorded. Latest re-profiling snapshot **`rp-6` = 37a84e1af** (**2.014x**, memory 0.716; suite of 48
  cases 36.33 s, `expensive/` 17.77 s; others in HISTORY.md).
- **Memory** (WP-15): e2e reports give each process's peak RSS (floor ≈ 10.2–10.5 MiB); `MEM±` =
  |B/A − 1| > 3 % without overlap of the rounds.
- **Machine**: a reboot re-enables boost (`envcheck` fails → ask the owner). Full e2e A/B ≈ 25–30 min.
  More noise notes: LESSONS.md.
- **Owner's rules**: acceptance by the owner only; minimal gains may be proposed (labelled, weighed
  against API / maintainability / readability); functional / interface / flag changes only after
  consulting the owner; errors stay in the same order of magnitude (refcheck OK/WARN/FAIL); high
  dimensions first; STATUS.md may exceed ~120 lines slightly. Dated decisions:
  - Memory (10-28): runtime ranks; peak memory reported with every change; reduction = secondary goal.
  - Prompt notes (PLAN.md header): strict aliasing (10-28, code-changing WPs), dimension-adaptive
    refinement (10-29, API WPs), Python `.venv/` (10-30, every prompt).
  - Vector-valued (10-30): design T; component k == scalar k within round-off. Doc updates by the sessions.
  - Dimension-adaptive refinement (11-17 → **11-30, WP-102**): current plan `results/WP-102/plan.md` (decisions
    `results/WP-102/decisions.md`; WP-62's plan = evidence): engine + exchangeable indicator (owns f + per-MI data),
    no value store (cached f only), start from any grid, names `dimension_adaptive_refinement` / `DimAdaptRef`,
    reproducibility nice-to-have only; WP-103 … 111 (R0–R8) in the owner's order (Next action).
  - Expensive group (WP-76, 11-17): `expensive/` (c1us / c100us FMA-chain integrands, `-ramp`,
    `-cached` unranked) has its own sum line; **ranking unchanged** (cheap-suite savings), its effects
    are reported separately; no baseline values (history in `results/WP-76/history/`).
  - TG split (11-18 → 11-25): WP-77 implemented the largest-first order (accepted); the split
    variant was dropped (owner 11-25); SG interplin `dynamic` (owner in-session 11-25: `-ramp` 1.18x
    is worth d2 L16 −4 %).
  - **Ranking (11-18)**: judgement-based, no weighting formula (skill `perf-master` step 4; inputs
    table + principles in PLAN.md): gains on every case type (cheap, `expensive/`, cached) count, no
    type is prioritized in general; confidence, effort, lasting complexity, dependencies /
    interactions, memory, sessions' recommendations; high d = mild preference; owner overrides.
    Ranks change only with new evidence (logged reason). Replaces "cheap-suite seconds, d ≥ 7 first,
    operator weights" and the ranking part of the expensive-group decision (11-17).
  - **Feedback (11-18, generalized 11-24)**: sessions are encouraged to report anything that looks
    wrong, unrealistic or obsolete (unrealistic gains, untracked realistic cases, plan entries, rules,
    decisions, code, docs, tooling) in the summary or directly (note in every prompt).
  - Standard CT (11-17): operators on a plain `SparseGrid` implement the standard CT — optimizable,
    but their core stays; duplicate evaluations are intended (no more than the standard CT needs);
    the DSG variants are the performance alternative and may deviate.
  - Caching (10-30 … 11-02): design W, bitwise user-domain keys, sharded table, stop inserting at
    the limit; API / disk / adaptive details decided in-session; default `storageSpaceLimit` 32 GiB;
    public headers free of Boost / xxHash / LMDB; `USE_LMDB` as `USE_GSL` / `USE_ZLIB`.
- **Tests** (WP-35, owner 11-25): no known flaky test (any failure is real); tests pin golden values
  with tolerances, no bit patterns → "bitwise unchanged" is shown by a `perf_reference` snapshot diff.
- **Refcheck WARN case** (owner 10-25: tolerance stays): `interp/sg/equi/b0/d2/L5/cos-shifted`
  (Lebesgue ~1e16) WARNs on any FMA-placement change in `BarycentricFormula::evaluateFormula`.
- **Commits**: the owner commits after every session ("Accept/Reject WP-NN: …": code, summary,
  `results/WP-NN/`, STATUS/PLAN); the tree is clean before the next work session.

## Work packages (open, ranked; details in PLAN.md; finished ones in HISTORY.md)

| Rank | ID | Title | Status |
|---|---|---|---|
| next | WP-100 | Stable code placement under LTO: DSG row loop `endbr64` / 16 B → ±3 % on all `quad/dsg/` + **merged WP-96** (cc-uq d2 L20 operator +3–4 %, interplin/dsg b1 d2 +0.9 MiB; owner 12-01); measure flag (`-flto-partition`, `-falign-loops`) + source options, owner chooses (from WP-99; WP-93 = second data point) | ready (prompt written 11-30, on hold — owner 12-01: wait; adoption = owner decision) · reason: stabilizes judging of every later DSG WP; needed before WP-104's A/B |
| next+1 | WP-84 | Quadrature rules for inner-only nodes: equi / CC below an offset ≥ 2 override `getQuadRule(n, includeBoundary)` (CC → Fejér-2; equi: session proposes; results at b ≥ 2 change, agreed 11-22) | ready · **owner-placed** (WP-102: refinement prerequisite) |
| next+2 | WP-85 | Operators' OpenMP regions: generic capture-and-rethrow (user `evaluate` throws, `bad_alloc`, user node families → catchable instead of `std::terminate`; agreed 11-22) | ready · **owner-placed** (WP-102: refinement prerequisite) |
| next+3 | WP-103 | Refinement R0: architecture study — in-place growth vs. new grid per call (SG / DSG), first grid type, API form, engine-state placement, engine / indicator interface (autonomous; may ask the owner) | ready · **owner-placed** |
| then | WP-104 … 107 | Refinement R1 preparatory grid changes (judged code; after WP-100) → R2 engine core → R3 quadrature indicators + feature benchmarks → R4 Python + docs = **first usable release** | planned · **owner-placed** |
| then | WP-108, 95, 109, 94, 110, 111 | R5 vector values → WP-95 (judged refinement cases) → R6 second grid type → WP-94 (`basisValues` on spans; needs decision) → R7 interpolation indicators (D9) → R8 tuning (256-core machine) | planned · **owner-placed** |
| – | WP-98 | `NodeStorage`: one large line in parallel chunks (cold cc d2 L20 generation ≈ −35 … −40 ms; `NodeFamily` sub-range virtual vs. per-family OpenMP) | needs decision (interface) |
| – | WP-63 | Count-based `isNested(n, m)` + index maps (DSG / `NewPointCount` for custom C++ growth; no standard CC growth, D7) | ready · optional, independent · **unranked** |
| – | WP-80 | Grid-evaluation operator: `f` once per distinct grid point (cache warm-up, testing; name / result / dedup in-session; owner's request) | ready · **unranked** (owner places it) |
| – | WP-81 | Explanation / visualization foundations: exploration + requirements with the owner in-session (info helpers, strings, plots) → implementation WPs | ready · **unranked** (owner places it) |
| 1 | WP-74 | DSG lin. interp.: fused last transform + vectorized fiber transform + 1–4-leaf evaluation chunks (RP-6: 0.05–0.08 s = 6–10 % of interplin/dsg; `expensive/` d5 −45 %) | ready (low; after WP-100 / WP-96) |
| 2 | WP-21 | DSG b1: slack break in the projection DFS + sub-trie reuse (RP-6: 0.1–0.15 s, b1 d15 / d20 only) | ready |
| 3 | WP-51 | DSG row loop at low d: split large delta TGs (≤ 0.04 s; order part done by WP-77 → re-measure first) | ready (low; measure first) |
| 4 | WP-57 | Per-thread scratch without zero-filled max-TG buffers (dsg b0 d3 L16 ≈ −19 % RSS) | ready (low; memory; session with WP-60) |
| 5 | WP-60 | DSG quadrature: share 1D weight rows, keyed by node line (≤ 0.02 s) | ready (low) |
| 6 | WP-09 | Multi-point interpolation API (proposal: gains vs. complexity) | ready |
| 7 | WP-32 | Cache-line-align per-thread scratch / shared query data | ready (≈ 0 judged) |
| 8 | WP-33 | Base's global `operator new` replacement | needs decision (after WP-32) |
| 9 | WP-31 | MI-set: O(n·d) `isMIVecDownwardsClosed` | ready (low) |
| 10 | WP-54 | TODO inventory of combigrid (measurement) | ready (low) |
| 11 | WP-55 | Code-hygiene exploration: verify the backlog (PLAN.md end), propose clean-up WPs | ready (low; after WP-54) |
| 12 | WP-37 | pysgpp `DataVector` iteration / bounds check (base) | needs decision |
| 13 | WP-30 | Vector-valued: small-m optimizations | planned |
| 14 | WP-34 | Python source functions: GIL contention at 16 t (36x) | planned (owner places it) |
| 15 | WP-39 | Disk tier: append-only log write path + parallel load | planned (owner places it) |
| 16 | WP-41 | Adaptive caching: disk rule weighted by active threads | planned (late) |
| 17 | WP-42 | Adaptive caching: "keep" hint / non-myopic decisions | planned (late) |
| 18 | WP-78 | Caching: `CachedSourceFunc` overhead at 1 µs × 16 t (WP-76: cached interplin/sg d8 efficiency 0.20) | planned (owner places it; master: size it soon, cached cases now count) |
| – | WP-87 | Caching: wait on in-flight keys (concurrent misses evaluate a key twice; WP-77: cached SG quad c100us 0.927, ≈ 7 k duplicate evaluations per call) | planned · optional, later (owner 11-25; WP-102: after WP-106's duplicate count) |
| 19 | WP-44 | DSG row loop light: single-pass row weights + inline `compRowWeights` (RP-6: 0.2–0.3 s at b0 d7/d10 ≈ 1.5–2 % of quad/dsg; S) | planned (owner places it; master: ≈ rank 4) |
| 20 | WP-07 | Generic barycentric weights cache (≈ 0.003 s judged; may merge into WP-09) | ready (low) |
| 21 | WP-86 | SG interpolations: per-call overhead of tiny grids (nTG = 1 on the calling thread, thread-local per-thread scratch; WP-48 / WP-77 follow-ups; tiny grids untracked) | planned (low) |
| – | WP-97 | Small-grid generation after WP-92: concurrency gate counts only own lines (cc d2 L12 serial), never-retained domain lines per construction (+10 … 95 µs) | planned (low; judged ≈ 0; master: ≈ with WP-86) |
| last | WP-43 | Final clean-up: phase references out of code docs + phase leftovers | ready (always last) |

## Next action

**Wait** (owner 12-01: no prompt until the owner says so). Next: **WP-100** (prompt written 11-30; re-check it against
WP-102 before issuing). Owner order (WP-102): WP-100 → WP-84 → WP-85 → WP-103 (R0) → 104 (R1) → 105 (R2) → 106 (R3) →
107 (R4, first usable release) → 108 (R5) → WP-95 → 109 (R6) → WP-94 → 110 (R7) → 111 (R8). Optimization WPs (WP-74,
WP-21 / WP-51 re-measure, …): interleaving open (owner). WPs 80, 81, 63 wait for the owner. Hygiene →
**Code-hygiene backlog** → WP-54 → WP-55; numerics → **Numerics backlog** (both at the end of PLAN.md).

## Open decisions for the owner

- **Interleaving** (new, WP-102): optimization WPs (WP-74, WP-21, …) after R4 / WP-107 (first usable release;
  master's proposal: R1 has re-pinned the grids by then and the DSG WPs profit from WP-100) or only after the whole
  refinement sequence (R8)?
- Refinement open points (decided in their WPs, plan §7): R0 / WP-103 in-place vs. new grid, first grid type, API form
  (owner at checkpoints); R2 / WP-105 tolerance (i) / (ii), `minTensorGrids` vs. hard budgets, `maxTensorGrids` per
  call or total, indicator vs. "Target" naming; R7 / WP-110 D9; R8 / WP-111 needs a 256-core machine (owner).
  Owner housekeeping before WP-105: delete untracked `src/sgpp/combigrid/{,tools/,miscellaneous/}refinement/` + stale
  `tests/refinement/*.os|.lint`.
- WP-09 (after its summary): adopt the proposed interface or not.
- Placement: WP-80 (grid evaluation), WP-81 (visualization), WP-63 (optional count-based nestedness), WP-54 / WP-55
  (hygiene; may move up). WP-94 (`basisValues` on spans; public interface): decision before WP-110 (R7).
  Optional: protected `quad/sg/cheb1-*` reference case (none yet).
- CC weights with `-ffp-contract=off` (bitwise build-independent weights; ≤ 6.7e-16/m): **not now** (11-15).
- WP-33 (after WP-32): drop / restrict / align large allocations only / keep base's `operator new`
  (WP-23: memory −5 %, generation 1.1–1.4x; datadriven relies on it).
- WP-04 `TrieNode` 24 → 16 B (optional; `results/WP-04/*.patch`): −3 MiB per b0 case for b0 0.982x.
- WP-37 (base's Python `DataVector` iteration, segfault today; base API change): placement. WP-34: placement + mechanism (Python callables 1 t 0.78 vs. 16 t 25.1 µs ≈ 32x; e.g. serial
  operator or `OMP_NUM_THREADS=1` hint). WP-39: placement. WP-44: placement (largest remaining DSG lever;
  RP-6: 0.2–0.3 s, S; master: ≈ rank 4). WP-78 (cache overhead 1 µs × 16 t): placement (master: size it soon).
- Adaptive as the default `CachePolicy` (not planned): cheap functions 0.57–0.91x of plain instead
  of 0.07–0.30x; expensive pay ≈ 3–7 ns per hit.
- WP-06 option (B) (only if asked): fix dimensions with unit-vector basis values (on-node queries).
- Owner files outdated (backlog E): CLAUDE.md §6 `getQuadRule(n, includeBoundary)` default claim (stale since WP-88; WP-101); CLAUDE.md §5 banner claim; ANALYSIS.md WP-29c symbol names;
  SG++ install docs (optional Boost / xxHash, LMDB, CI `liblmdb-dev`).
- Case realism (WP-48): tiny SG interpolation grids (nTG = 1, e.g. d1; µs calls) are not in the suite;
  their overhead is WP-86 (low). Owner: add a case / move WP-86 up, or leave it.
- WP-87 (cache: wait on in-flight keys): optional, owner decides later (11-25: not important); after WP-106's duplicate count.
- WP-98: one large node line in parallel chunks (cc d2 L20 generation ≈ −35 … −40 ms) — (A) `NodeFamily`
  sub-range virtual with serial default (master) or (B) OpenMP per family.
- WP-100 (after its summary): adopt a placement fix (LTO partition / loop-alignment flags or a source-level fix) or not.

## Re-profiling

Last: RP-6 (2026-11-18; rp-6 = 37a84e1af; accepted). Accepted optimizations since: **1** (WP-77: suite
1.011x, `expensive/` 1.117x, no group ≥ 1.3x, no hot-spot shift). WP-79 / 83 / 61 / 48 / 35 / 88 / 89 / 90 / 91 / 92
/ 99 / 93 / 101 / 102 (features / functional / tests / refactoring / design, ≈ 1.000x; WP-92 1.002x, one case 1.125x; WP-99 0.988x =
LTO placement; WP-93 1.001x) do not count.
Rule: such WPs count only if a group changes ≥ 1.3x or a hot-spot ranking shifts. `interp/dsg`, `interplin/dsg`, `expensive/` have no baseline
values (`expensive/` history: `results/WP-76/history/`, `results/RP-6/e2e-expensive-rp-5-vs-rp-6.md`).

## Log (newest first; older entries in HISTORY.md)
- 2026-12-01 WP-102 **accepted** (owner; commit pending; design: D1–D9 + sub-decisions decided, plan
  `results/WP-102/plan.md`). R0–R8 → new WP-103 … 111 (PLAN.md); WP-64 … 68 superseded, WP-71 dropped, WP-69 / 70 / 72
  future, WP-63 optional; WP-84 / 85 owner-placed before WP-103 (WP-85 leaves rank 10 → ranks 11–22 −1); WP-87 after
  WP-106; WP-94 before WP-110; WP-95 after WP-108. No attempts dropped. RP counter stays 1. WP-101 committed (0470d14ce).
  Owner: wait; next WP-100.
- 2026-12-01 Owner: **WP-96 merged into WP-100** (WP-96 dropped; WP-100 entry + prompt to be rewritten). Interleaving open.
