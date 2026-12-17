# Status — combigrid development phase (formerly optimization phase; master file)

Last processed: WP-131 (2026-12-17; accepted, commit pending) · Next free WP number: 134 ·
Last re-profiling: RP-7 (2026-12-15, be42203ff) · Finished WPs, results, archive: [HISTORY.md](HISTORY.md) ·
Dropped-earlier list, measurement notes: [LESSONS.md](LESSONS.md)

- **Judged**: `perf.py build normal` (= compileNormal.sh + `USE_EIGEN=1 USE_ARMADILLO=1`), GCC 15.2,
  16 threads (`OMP_PROC_BIND=close`, `OMP_PLACES=threads`), **CPU boost off** (2.0 GHz), profile
  `performance`, AC, idle; nosi (WP-13), strict aliasing on (WP-14; off only for the SWIG Java wrapper).
  Toolchain variants (Clang 21 + libomp + lld): `perf/scripts/toolchain.py`.
- **Baseline**: setup commit **fed2cdb4e**, snapshot `baseline` (if cleaned: `perf.py snapshot
  baseline --commit fed2cdb4e`), built with its own flags (flag changes count as progress); never
  re-recorded. Latest re-profiling snapshot **`rp-7` = 55b52accf** (**2.005x**, memory 0.720; suite of 48
  cases 36.38 s, `expensive/` 15.69 s, cached 1.01 s, `refine/` 1.04 s, `refine/ expensive` 1.65 s; others in HISTORY.md).
- **Memory** (WP-15): e2e reports give each process's peak RSS (floor ≈ 10.2–10.5 MiB); `MEM±` =
  |B/A − 1| > 3 % without overlap of the rounds.
- **Machine**: a reboot re-enables boost (`envcheck` fails → ask the owner). Full e2e A/B ≈ 20 min (WP-95: 19.5 min, `refine/` groups ≈ 1 min).
  More noise notes: LESSONS.md.
- **Owner's rules**: acceptance by the owner only; minimal gains may be proposed (labelled, weighed
  against API / maintainability / readability); functional / interface / flag changes only after
  consulting the owner; errors stay in the same order of magnitude (refcheck OK/WARN/FAIL); high
  dimensions first; STATUS.md may exceed ~120 lines slightly. Dated decisions:
  - **Phase scope + name (12-10)**: "development phase" (was "optimization phase"; tooling names `perf/`, `perf.py`, skills
    unchanged). WPs are optimizations, refactorings / clean-ups, features, explorations or re-profilings. Performance is
    measured on every code change and should not regress significantly without the owner's consent. Only optimization
    WPs need a gain. Every WP has a **type** (PLAN.md entry + prompt); success per type: skill `perf-work`; `NO-GAIN`
    for optimizations only. Rule 7 counts accepted optimizations (unchanged).
  - Memory (10-28): runtime ranks; peak memory reported with every change; reduction = secondary goal.
  - Prompt notes (PLAN.md header): strict aliasing (10-28, code-changing WPs), dimension-adaptive
    refinement (10-29, API WPs), Python `.venv/` (10-30, every prompt).
  - Vector-valued (10-30): design T; component k == scalar k within round-off. Doc updates by the sessions.
  - Dimension-adaptive refinement (11-17 → **11-30, WP-102**; architecture **12-05, WP-103**): plans `results/WP-102/plan.md`
    (decisions `results/WP-102/decisions.md`; WP-62's plan = evidence) + `results/WP-103/plan.md` (interface §4): engine +
    exchangeable `DimAdaptRefIndicator` (owns f + per-MI data), no value store (cached f only), start from any grid,
    in-place member `SparseGrid::refine` with per-call replacement (protected `assignTensorGrids`), `SparseGrid` first,
    state reconstructed per call, names `dimension_adaptive_refinement` / `DimAdaptRef` / `dim_adapt_ref`,
    reproducibility nice-to-have only; WP-104 … 111 (R1–R8) in the owner's order (Next action); R1 separate (12-05).
    **R2 (owner 12-08, WP-105)**: budgets win over `minTensorGrids`; `maxTensorGrids` per call; tolerance (i) only (error
    contributions; (ii) dropped, addable later). **WP-105 accepted 12-09 with polishing**: internals to be simplified →
    WP-118 (closure type + simplification review) → WP-119 (implementation), before R3.
    **WP-118 checkpoint (owner 12-09; `results/WP-118/plan.md` §7)**: coefficient-independent `MIDownwardsClosure` +
    coefficient subclass with exchangeable strategies (regular; Opticom later, lazy), **virtual** insertion primitive;
    grids store it (V1: canonical order, c ≠ 0 TGs as prefix, storage unified in `SparseGridBase`; refine stays on
    `SparseGrid` until WP-109); in-place refine may leave the grid destroy-only on exceptions (D4); active = maximal per
    call; split WP-119 (types + engine) → 120 (grid storage, judged) → 121 (code-base cleanup) → 122 (final refinement
    cleanup) → 106; reasonable generation time / memory increases accepted. **WP-119 accepted 12-09**: types in
    `multiindices/` (`sgpp::combigrid`, umbrella header, Python with R4), `levels()` → `operator[]`, deep copies, helpers
    `misc::MIHashIndex` / `tools::numerics::saturating*`; context `getCTCoeffMIClosure()` / `getMI(idx)`.
    **WP-120 accepted 12-10**: `getLevels()` → `getTensorGridMIs()` (`LvlMIVecView`, Python copy); `TGSelection
    {NonZeroCoeff, All}` on the accessors (defaults SG `NonZeroCoeff`, DSG `All`); layout A for both types (c ≠ 0 first,
    then c = 0); `operator==` = closure + coefficients + nodes; `SGGenInstr::genCTCoeffMIClosure()`; in-place refine (D4).
    **WP-125 accepted 12-11**: one protected virtual `updateClosureDependentData()` (replaces `assignTensorGrids` /
    `setTensorGrids`; every closure change via `getClosure()` + update), `SGNodeHandler::update`, coefficients owned by
    `CTCoeffMIClosure` (stateless strategies, lazy thread-safe), engine `DimAdaptRefEngine`; `addTensorGrids` per batch
    rejected (cost). **WP-126 accepted 12-12**: `MIVec` / `MIVecView` = lists (only read-only `isDownwardsClosed`),
    `MIDownwardsClosure` = *the* set type (`sameSet`, level sums, `getMIs()`, maxima / Pareto maxima); `sortLargestFirst`;
    Python option (i) (set methods removed from `LvlMIVec`; closure bindings with WP-107). **R1 interface (owner 12-05, WP-104; replaces WP-103 §4.1; protected update: WP-125)**: protected **virtual** `assignTensorGrids(mis)` per grid
    type, protected `(SGCoreAttributes, NodeStorage&)` constructors, base free of grid-type details; **simple code over
    exception guarantees** (unchanged if checks / node generation throw, otherwise destroy / reassign only).
    **WP-108 accepted 12-14** (R5): vector f through the gain indicator's `VectorSourceFunc` overload, `VectorNorm` as a
    general concept (`functions/norms/`, absolute values), ranking / tolerance on the norm of the m contributions,
    `getIntegral()` → `DataVector` also for scalar f; scalar refinement 0.991x at 16 t accepted (D8). Follow-ups **not
    planned** (owner 12-14): hard / soft criteria split + pluggable termination checker (D7), Python-callable norms.
  - **TG order (owner 12-05, WP-116 → WP-117, implemented, accepted 12-08)**: storage = processing order = canonical largest first, sorted by the grid on
    every assignment (≥ total/4096 points by count, rest + ties sum-lex); no processing index / size classes; refinement passes
    any order; visible order change of grids + `MIVecSGGenInstr` outputs agreed; DSG `interpolate` compensation → WP-09.
    Generation follow-ups (owner 12-08): adaptive "canonical + new" merge / parallel radix / small-grid head move =
    potential later optimizations, **not planned** (PLAN.md WP-117 entry); the merge revived as **WP-127** (owner 12-13). **WP-127 accepted 12-15**: incremental re-sort (the closure remembers
    its sum-lex ranges, `sortLargestFirst` merges new MIs instead of a full radix sort); WP-121 option (b) as one index
    order incl. the partition (one permute, no n·d gather), option (a) skipped (owner 12-15).
  - **Refinement groups (owner 12-14, WP-95; `results/WP-95/decisions.md` D1–D9)**: `refine/` (cheap, 6 cases) and
    `refine/ expensive` (c1us / c100us, 6; cached ranked) with own sum lines, not in the suite's sum; SG only (DSG
    variants with WP-109); metrics `refine` + recorded `indicator` / `engine` / `update` (`ab` defaults); per-run
    `NodeStorage` reset outside the timed region (generation +10 µs median, history break); 9 reference cases (155
    lines); no baseline values; `OMP_WAIT_POLICY` in the report, passive cross-check for refinement differences < ≈ 2 %.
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
  - **Small optimizations (12-01)**: WP-74 / WP-21, then all small ones (WP-51, 57, 60, 44, 07, 32, 86, 97) only if
    they simplify code or achieve significant gains; expected gains are too low to justify more complex code → on hold.
    **WP-44 revived 12-15** (below).
  - **After RP-7 (owner 12-15)**: RP-7 accepted; the WP-100 placement pin (`[[gnu::used]]`, −0.447 s; HEAD at the slow
    offset, quad/dsg +0.42 s) is **folded into WP-44**, which is revived (one DSG row-loop session: pin first, then the
    single-pass row weights); **WP-128 before WP-109** (was "for later"; takes the refinement batch gate, ≈ −0.75 s on
    `refine/ expensive`); **WP-115 merged into WP-109**. WP-44 first, before WP-128 (master recommendation, confirmed);
    **WP-44 accepted 12-16** (pin adopted; other flipping hot local functions: backlog note only, no WP).
    WP-31 qualified (simpler code); merged into WP-121 (12-09). WP-33 on hold too (depends on WP-32).
  - **Documentation concept (12-05, during WP-104; PLAN.md header)**: wiki (overview + references) · external PDF
    manual (main, exhaustive source: levels new user → advanced → developer / AI) · header docs (compact intro →
    usage notes / restrictions (no fixed order) → details; `@brief` = first sentence; `@warning` / `@code` where
    useful) · `.cpp` comments (compact implementation notes for developers) · AI-agent docs (structure later).
    Header part goes into every prompt that writes / changes code docs.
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
| next | WP-128 | Review of all parallelism thresholds of the module: (1) needed, or drop the parallel path to simplify code; (2) values well chosen (refinement batch gate: RP-7 ≈ −0.7…−0.8 s = 45 % of `refine/ expensive`; WP-106 gate 1: 1.1–1.33x cheap / 1 µs, 3.3–5.5x at 100 µs; absorbs WP-114) (owner 12-13; from WP-106) | **in progress** (prompt issued 12-16; owner 12-16: explore → interview the owner → agreed changes in-session) |
| – | WP-132 | Application example: practical feasibility test part 1 (S1 cookies / UM-Bridge, S4 Feynman–Kac, S2 KL diffusion; go / no-go with numbers) (owner 12-17; from WP-131) | planned · **unranked** (owner places it; loads the machine → never parallel to a measurement WP) |
| – | WP-133 | Application example: practical feasibility test part 2 (S3 ignition delay / Cantera, L2-Sea d 16, S5 preCICE elastic tube) (owner 12-17; from WP-131) | planned · **unranked** (owner places it; after WP-132 if still needed) |
| – | WP-123 | OpenBLAS pool vs. combigrid's OpenMP regions: exploration (mechanism, who needs Armadillo / OpenBLAS, realism, options a–e with numbers; revisits WP-10) (owner 12-10; from WP-120: mivec b1 d15 / d20 5–11x in affected processes) | ready · **unranked** (owner 12-11: leave unranked) |
| – | WP-129 | Vector refinement: outputs of very different magnitudes (max norm → small outputs only absolute accuracy): propose fixes (e.g. automatic per-output scaling), discuss with the owner, then implement (owner 12-14; from WP-108) | planned · **owner-placed** (12-14: after WP-110 (R7), before WP-111 (R8)) |
| then | WP-109, 94, 110, 129, 111 | R6 `DeltasSparseGrid::refine` (+ merged WP-115: DSG index rebuild 65 ms at d100) → WP-94 (`basisValues` on spans; needs decision) → R7 interpolation indicators (D9) → WP-129 (outputs of different magnitudes) → R8 tuning (256-core machine) | planned · **owner-placed** |
| – | WP-112 | FFT machinery: Bluestein for the closed CC rule (n − 1 with a large prime factor → O(p²) kissfft DFT; linear growth / custom counts) + review of all FFT / Chebyshev-weight code (`tools/fourier/`, CC / Fejér-1 / Fejér-2 weights) for simplifications (owner 12-04; from WP-84) | ready · **unranked** (owner places it) |
| – | WP-114 | Complete-SG generation: parallel MI population threshold too low (d6 L12 1.0 ms at 1 t vs. 2.5 ms at 16 t) → retune or drop the parallel population (from WP-113) | **merged into WP-128** (master 12-13; thresholds review covers it) |
| – | WP-115 | Parallel `misc::DSGQuadIndex` construction (RP-7: refined sets 0.4 / 20 / 65 ms at d10 / d50 / d100; rebuilt after every DSG refine call; from WP-103) | **merged into WP-109** (owner 12-15) |
| – | WP-98 | `NodeStorage`: one large line in parallel chunks (cold cc d2 L20 generation ≈ −35 … −40 ms; `NodeFamily` sub-range virtual vs. per-family OpenMP) | needs decision (interface) |
| – | WP-63 | Count-based `isNested(n, m)` + index maps (DSG / `NewPointCount` for custom C++ growth; no standard CC growth, D7) | ready · optional, independent · **unranked** |
| – | WP-80 | Grid-evaluation operator: `f` once per distinct grid point (cache warm-up, testing; name / result / dedup in-session; owner's request) | ready · **unranked** (owner places it) |
| – | WP-81 | Explanation / visualization foundations: exploration + requirements with the owner in-session (info helpers, strings, plots) → implementation WPs | ready · **unranked** (owner places it) |
| – | WP-74 | DSG lin. interp.: fused last transform + vectorized fiber transform + 1–4-leaf evaluation chunks (RP-6: 0.05–0.08 s = 6–10 % of interplin/dsg; `expensive/` d5 −45 %) | **on hold** (owner 12-01: only if simpler code or significant gain) |
| – | WP-21 | DSG b1: slack break in the projection DFS + sub-trie reuse (RP-6: 0.1–0.15 s, b1 d15 / d20 only) | **on hold** (owner 12-01: only if simpler code or significant gain) |
| – | WP-51 | DSG row loop at low d: split large delta TGs (≤ 0.04 s; order part done by WP-77 → re-measure first) | **on hold** (owner 12-01: only if simpler code or significant gain; was: ready (low; measure first)) |
| – | WP-57 | Per-thread scratch without zero-filled max-TG buffers (dsg b0 d3 L16 ≈ −19 % RSS) | **on hold** (owner 12-01: only if simpler code or significant gain; was: ready (low; memory; session with WP-60)) |
| – | WP-60 | DSG quadrature: share 1D weight rows, keyed by node line (≤ 0.02 s) | **on hold** (owner 12-01: only if simpler code or significant gain; was: ready (low)) |
| 1 | WP-09 | Multi-point interpolation API (proposal: gains vs. complexity) | ready |
| – | WP-32 | Cache-line-align per-thread scratch / shared query data | **on hold** (owner 12-01: only if simpler code or significant gain; was: ready (≈ 0 judged)) |
| – | WP-33 | Base's global `operator new` replacement | **on hold** (owner 12-01: depends on WP-32, which is on hold) |
| 3 | WP-54 | TODO inventory of combigrid (measurement) | ready (low) |
| 4 | WP-55 | Code-hygiene exploration: verify the backlog (PLAN.md end), propose clean-up WPs | ready (low; after WP-54) |
| 5 | WP-37 | pysgpp `DataVector` iteration / bounds check (base) | needs decision |
| 6 | WP-30 | Vector-valued: small-m optimizations | planned |
| 7 | WP-34 | Python source functions: GIL contention at 16 t (36x) | planned (owner places it) |
| 8 | WP-39 | Disk tier: append-only log write path + parallel load | planned (owner places it) |
| 9 | WP-41 | Adaptive caching: disk rule weighted by active threads | planned (late) |
| 10 | WP-42 | Adaptive caching: "keep" hint / non-myopic decisions | planned (late) |
| 11 | WP-78 | Caching: `CachedSourceFunc` overhead at 1 µs × 16 t (RP-7: cached interplin/sg d8 efficiency 0.43 (WP-76: 0.20); table work ≈ 0.12 s → ≈ −0.06 s) | planned (owner places it; master / RP-7: one session with WP-130, after WP-128) |
| – | WP-130 | Caching at high d: compact keys / arena (8d-byte keys: d100 ≈ 1 M entries 731 MiB; destruction ≈ 100 ns per entry; RP-7: d50 ≈ 160 MiB cache, teardown 29–31 ms, `XXH3_hashLong` 9.3 % at 1 t → ≈ −0.06 s) (from WP-95) | planned · **unranked** (owner places it; master / RP-7: with WP-78) |
| – | WP-87 | Caching: wait on in-flight keys (concurrent misses evaluate a key twice; WP-77: cached SG quad c100us 0.927, ≈ 7 k duplicate evaluations per call) | planned · optional, later (owner 11-25); WP-106: refinement from a root start has **0** duplicates, first whole-closure call 0.3–0.8 % → low priority |
| – | WP-07 | Generic barycentric weights cache (≈ 0.003 s judged; may merge into WP-09) | **on hold** (owner 12-01: only if simpler code or significant gain; was: ready (low)) |
| – | WP-86 | SG interpolations: per-call overhead of tiny grids (nTG = 1 on the calling thread, thread-local per-thread scratch; WP-48 / WP-77 follow-ups; tiny grids untracked) | **on hold** (owner 12-01: only if simpler code or significant gain; was: planned (low)) |
| – | WP-97 | Small-grid generation after WP-92: concurrency gate counts only own lines (cc d2 L12 serial), never-retained domain lines per construction (+10 … 95 µs) | **on hold** (owner 12-01: only if simpler code or significant gain; was: planned (low; judged ≈ 0; master: ≈ with WP-86)) |
| last | WP-43 | Final clean-up: phase references out of code docs + phase leftovers | ready (always last) |

## Next action

**WP-128** (review of all parallelism thresholds; owner 12-15: before WP-109) — **in progress** (prompt issued 12-16;
owner 12-16: exploration, interview of the owner, agreed changes implemented in-session). WP-131 (paper application example: candidate search) **accepted 12-17** (commit pending); its practical
follow-ups WP-132 / WP-133 wait for the owner's placement. Then **WP-109** (R6, + merged
WP-115). WP-44 accepted 12-16 (5159411b1): `quad/dsg` 1.066x
(−1.13 s), bitwise, memory 0.999. Rule 7: 1 accepted optimization since RP-7 (WP-44); WP-128 counts if it changes gates
→ then RP-8 before the next optimization WP (WP-109 is a feature).
Owner order (WP-102, + 12-09): ~~WP-100~~ (rejected 12-02) → ~~WP-84~~ → ~~WP-85~~ → ~~WP-113~~ → ~~WP-103~~ → ~~WP-104~~ → ~~WP-116~~ → ~~WP-117~~ → ~~105 (R2)~~ → ~~WP-118~~ → ~~WP-119~~ → ~~WP-120~~ → ~~WP-124~~ → ~~WP-125~~ → ~~WP-121~~ → ~~WP-126~~ → ~~WP-122~~ (accepted 12-13) → ~~106 (R3)~~ (accepted 12-13) →
~~107 (R4)~~ (accepted 12-13) → ~~108 (R5)~~ (accepted 12-14) → ~~WP-95~~ (accepted 12-14) → ~~WP-127~~ (accepted 12-15) → ~~RP-7~~ (accepted 12-15) → ~~WP-44~~ (accepted 12-16) → **WP-128** (owner 12-15; in progress) → 109 (R6, + WP-115) → WP-94 → 110 (R7) → WP-129 (owner 12-14) → 111 (R8). Small optimization
WPs on hold (owner 12-01; WP-44 revived 12-15) → the refinement sequence runs without interleaving otherwise. WPs 80, 81, 63, 112 wait for the owner; WP-114 merged into WP-128, WP-115 into WP-109. Hygiene →
**Code-hygiene backlog** → WP-54 → WP-55; numerics → **Numerics backlog**; documentation findings → **Documentation
backlog** (owner 12-05; all at the end of PLAN.md).

## Open decisions for the owner

- RP-7 follow-ups to place (owner): WP-78 + WP-130 as one caching session after WP-128 (RP-7: ≈ −0.06 s each + ≈ 160 MiB
  at d50)? WP-123 still present (OpenBLAS pool 19 / 40 % of mivec d15 / d20 samples, 20–24 % in c100us refinement
  processes) — stays unranked? WP-111's largest item is now the low-d gain kernel (≈ −0.28 s = 27 % of `refine/`).

- Refinement open points (decided in their WPs, plan §7; R0 settled in WP-103, R2 in WP-105): R7 / WP-110 D9; R8 / WP-111
  needs a 256-core machine (owner). WP-121's API items decided in-session (`results/WP-121/decisions.md`); MI-vector
  pipeline cost (+0.1–2.2 ms setup + generation): owner 12-12 **(c) accept for now**; owner 12-15 (WP-127): (b) taken in
  as one index order incl. the partition, (a) skipped (≤ 0.8 ms per grid at d10; pays only when one instruction builds
  several grids). **Opticom** (WP-118 §5): lazy strategy + `double`
  coefficients in grids (operators multiply by `int`; WP-124: `SGCoreAttributes::operator==` compares strategies by type
  → a parameterised strategy needs a virtual equality) → own design WP; placement?
- Refinement follow-ups (WP-103): public `grid.addTensorGrids(mis)` on the same primitive (owner's WP-102 idea; not
  planned) — want a WP? Related (WP-119): closure insert of several MIs at once (their closure by increasing |ℓ|₁
  through the primitive) — possible extension, not planned.
- Documentation concept (12-05): structure of the AI-agent docs (later); header-doc structure retroactively for existing
  code (hygiene A3 / WP-55 → clean-up WP, or new docs only)? Manual / wiki: no WP yet (owner places them).
- WP-107 follow-ups (owner): (1) map `std::invalid_argument` → `ValueError` module-wide in Python (today every
  `std::exception` → `RuntimeError`)? (2) a maintained Python test suite run by SCons (hygiene AB; 12 of 23 per-WP scripts
  stale)? (3) refresh the recurring refcheck WARN `interp/dsg/equi/b0/d2/L5/cos-shifted` (4.90e-06 → 7.17e-06 since
  WP-120; protected tolerance / reference)? (4) convenience `DimAdaptRefCriteria(**kwargs)` in Python? (5) docs hint
  `OMP_NUM_THREADS=1` for cheap Python callables (= WP-34 option c'; refine d8 16 t ≈ 10x slower).
- WP-09 (after its summary): adopt the proposed interface or not.
- Placement: WP-123 (OpenBLAS exploration; unranked, owner 12-11), WP-80 (grid evaluation), WP-81 (visualization), WP-63 (optional count-based nestedness), WP-112 (FFT:
  CC Bluestein + simplification review; no judged case), WP-54 / WP-55 (hygiene; may move up). WP-94 (`basisValues` on spans; public interface): decision before WP-110 (R7).
  Optional: protected reference cases `quad/sg/cheb1-*` and (WP-84) offset b2 / b3 (equi + CC, SG + DSG; no reference / e2e
  case has b ≥ 2, WP-84 was judged by micro cases only).
- CC weights with `-ffp-contract=off` (bitwise build-independent weights; ≤ 6.7e-16/m): **not now** (11-15). New evidence
  (WP-104, Numerics backlog B): unrelated code changes move the CC-FFT's LTO codegen → n ≥ 257 weights ≤ 1.9e-13 rel.,
  1 reference case 1 ulp; options `-ffp-contract=off` for `tools/fourier/` or FFT in its own TU. WP-125: again 9 CC
  reference values 1–4 ulp in an intermediate build (untouched code); new option: local `-ffp-contract=off` (attribute /
  pragma) on the weight generators only. Revisit? (owner)
- WP-33 (on hold with WP-32 since 12-01; when revived): drop / restrict / align large allocations only / keep base's `operator new`
  (WP-23: memory −5 %, generation 1.1–1.4x; datadriven relies on it).
- WP-04 `TrieNode` 24 → 16 B (optional; `results/WP-04/*.patch`): −3 MiB per b0 case for b0 0.982x.
- WP-37 (base's Python `DataVector` iteration, segfault today; base API change): placement. WP-34: placement + mechanism (Python callables 1 t 0.78 vs. 16 t 25.1 µs ≈ 32x; e.g. serial
  operator or `OMP_NUM_THREADS=1` hint). WP-39: placement. WP-78 (cache overhead 1 µs × 16 t): placement (master: size it soon).
- Adaptive as the default `CachePolicy` (not planned): cheap functions 0.57–0.91x of plain instead
  of 0.07–0.30x; expensive pay ≈ 3–7 ns per hit.
- WP-06 option (B) (only if asked): fix dimensions with unit-vector basis values (on-node queries).
- Owner files outdated (backlog E): CLAUDE.md fixed (§6 `getQuadRule` in WP-85; §6 `tools::cross_operator_call`, §6
  TG-order gotcha replacing the O(nTG²) `operator==` line, §2 order remark: owner request 12-08, edited by the master;
  §5 no longer has the banner-build claim). WP-105's CLAUDE.md §6 items
  ("not implemented: refinement", `refine` gotcha): done by WP-107 (owner D5). Still open: ANALYSIS.md WP-29c symbol names; SG++ install docs (optional
  Boost / xxHash, LMDB, CI `liblmdb-dev`).
- Case realism (WP-48): tiny SG interpolation grids (nTG = 1, e.g. d1; µs calls) are not in the suite;
  their overhead is WP-86 (on hold since 12-01). Owner: add a case, or leave it.
- WP-87 (cache: wait on in-flight keys): optional, owner decides later (11-25: not important); after WP-106's duplicate count.
- Tooling (WP-127): micro A/Bs with 1-s rounds trip the 2 % foreign-load WARN on single blips (one round at 2.5 %,
  midnight logrotate) → require two flagged rounds or a longer window for micro? (`perf.py` is protected: owner.)
- WP-98: one large node line in parallel chunks (cc d2 L20 generation ≈ −35 … −40 ms) — (A) `NodeFamily`
  sub-range virtual with serial default (master) or (B) OpenMP per family.

## Re-profiling

Last: RP-7 (2026-12-15; rp-7 = 55b52accf; accepted, be42203ff). Accepted optimizations since: **1** (WP-44: `quad/dsg`
1.066x, below 1.3x; no hot-spot shift). RP-6 → RP-7:
WP-77 + WP-127 counted (refactoring / feature / test WPs WP-79 … WP-108, WP-95 ≈ 1.000x did not; their numbers in HISTORY.md).
Rule: such WPs count only if a group changes ≥ 1.3x or a hot-spot ranking shifts. `interp/dsg`, `interplin/dsg`,
`expensive/`, `refine/`, `refine/ expensive` have no baseline values (`expensive/` history: `results/WP-76/history/`,
RP-6 / RP-7 reports; `refine/` reference point `WP-95-after`).

## Log (newest first; older entries in HISTORY.md)
- 2026-12-17 WP-131 **accepted** (owner; commit pending; exploration): 16 candidates (classes A / B / C; class B = classical
  CT of PDE solutions not expressible with the pointwise `SourceFunc`), shortlist S1 cookies (UM-Bridge, d 8, published CC
  table) + S4 Feynman–Kac (d 32) proposed, S2 / S3 / S5 + L2-Sea open; owner defers the choice until practical tests.
  Owner: follow-up split into **WP-132** (S1 + S4 + S2) and **WP-133** (S3 + L2-Sea + S5), both planned · unranked
  (placement later); densities / weighted quadrature = backlog note only (PLAN Docs X). PLAN: WP-131 accepted, WP-132 /
  133 entries, Docs X; HISTORY: WP-131 row. WP-128 summary present but unfinished (placeholders) → not processed.
- 2026-12-17 Owner: new **WP-131** (exploration, concurrent to WP-128): candidate application examples for a small paper
  on the module rework (more complex / expensive per evaluation than the thesis examples; ideas: PDE with quadrature,
  dimension-adaptive refinement, preCICE); no builds / measurements / installs, writes only `results/WP-131/` + summary;
  findings presented to the owner. Prompt issued, status in progress. Next free WP number 132.
- 2026-12-16 WP-44 committed 5159411b1 (hash recorded). Owner: WP-128 = exploration → owner interview → suggested
  changes → implementation of the agreed ones (in-session decisions, `results/WP-128/decisions.md`). **WP-128** prompt
  issued, status in progress.
- 2026-12-16 Restart after WP-44. RP-7 committed be42203ff (hash recorded). WP-44 **accepted** (owner; commit pending;
  optimization): `[[gnu::used]]` pin + single-pass header-inline `compRowWeights` → `quad/dsg` 18.136 → 17.008 s (1.066x,
  9 / 9 faster; pin −0.49 s, row weights −0.70 s; ≈ 2x the plan), suite −1.14 s attributable, `expensive/` / `refine/`
  neutral, bitwise, memory 0.999 (0 flags), +39 / −16 lines. Follow-up (other hot local functions flip `endbr64`): owner
  **backlog note only** → PLAN Docs W, LESSONS placement note. PLAN: WP-44 accepted + result, ranking-inputs row
  removed, "From WP-44" in WP-51; HISTORY: WP-44 row, RP-7 hash, 2 log lines. Rule 7 counter 1. Next: WP-128 (prompt
  waits for the owner).
- 2026-12-15 Owner confirmed WP-44 first (before WP-128); **WP-44** prompt issued (optimization: WP-100 pin, then
  single-pass row weights), status in progress.
