# Status — combigrid development phase (formerly optimization phase; master file)

Last processed: WP-109 (2026-12-18; accepted, commit pending) · Next free WP number: 136 ·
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
  - **Suite groups** (WP-76 11-17, WP-95 12-14): `expensive/` (c1us / c100us integrands, `-ramp`; `-cached` unranked),
    `refine/` (cheap, 6 cases) and `refine/ expensive` (c1us / c100us, 6; cached ranked) have own sum lines, not in the
    suite's sum; their effects are reported separately; no baseline values (history `results/WP-76/history/`, `refine/`
    reference point `WP-95-after`). Refinement cases: SG only (DSG variants with WP-109), metrics `refine` + `indicator` /
    `engine` / `update`, passive wait-policy cross-check for differences < ≈ 2 %.
  - **Small optimizations (12-01)**: WP-74, 21, 51, 57, 60, 07, 32 (+ 33) only if they simplify code or achieve
    significant gains → on hold (WP-44 was revived and accepted; WP-86 / 97 closed by WP-128).
  - **Refinement design** (WP-102 … WP-128): engine + exchangeable `DimAdaptRefIndicator`, in-place `refine`; **simple
    code over exception guarantees** (after a failing call: destroy / reassign only); reproducibility nice-to-have
    only; reasonable generation time / memory increases accepted for centralized designs. Order: ~~R6 WP-109 (+ WP-115)~~ (accepted 12-18) →
    WP-94 → R7 WP-110 → WP-129 → R8 WP-111. Not planned: hard / soft criteria split + pluggable termination checker,
    Python-callable norms, public `grid.addTensorGrids(mis)`, adaptive merge / parallel radix of the TG sort.
  - **Documentation concept (12-05, during WP-104; PLAN.md header)**: wiki (overview + references) · external PDF
    manual (main, exhaustive source: levels new user → advanced → developer / AI) · header docs (compact intro →
    usage notes / restrictions (no fixed order) → details; `@brief` = first sentence; `@warning` / `@code` where
    useful) · `.cpp` comments (compact implementation notes for developers) · AI-agent docs (structure later).
    Header part goes into every prompt that writes / changes code docs.
  - Standard CT (11-17): operators on a plain `SparseGrid` implement the standard CT — optimizable,
    but their core stays; duplicate evaluations are intended (no more than the standard CT needs);
    the DSG variants are the performance alternative and may deviate.
  - **Archived** (implemented / done; HISTORY.md "Owner decisions (archive)", moved 12-17): vector-valued design T,
    caching design W, refinement design chain (WP-102 … WP-108, closure types, TG order / split), suite-group details,
    RP-7 placements; ranking + feedback rules (now in the skill `perf-master` and the prompt template).
- **Tests** (WP-35, owner 11-25): no known flaky test (any failure is real); tests pin golden values
  with tolerances, no bit patterns → "bitwise unchanged" is shown by a `perf_reference` snapshot diff.
- **Refcheck WARN case** (owner 10-25: tolerance stays): `interp/sg/equi/b0/d2/L5/cos-shifted`
  (Lebesgue ~1e16) WARNs on any FMA-placement change in `BarycentricFormula::evaluateFormula`.
- **Commits**: the owner commits after every session ("Accept/Reject WP-NN: …": code, summary,
  `results/WP-NN/`, STATUS/PLAN); the tree is clean before the next work session.

## Work packages (open, ranked; details in PLAN.md; finished ones in HISTORY.md)

| Rank | ID | Title | Status |
|---|---|---|---|
| – | WP-132 | Application example: practical feasibility test part 1 (S1 cookies / UM-Bridge, S4 Feynman–Kac, S2 KL diffusion; go / no-go with numbers) (owner 12-17; from WP-131) | planned · **unranked** (owner places it; loads the machine → never parallel to a measurement WP) |
| – | WP-133 | Application example: practical feasibility test part 2 (S3 ignition delay / Cantera, L2-Sea d 16, S5 preCICE elastic tube) (owner 12-17; from WP-131) | planned · **unranked** (owner places it; after WP-132 if still needed) |
| – | WP-123 | OpenBLAS pool vs. combigrid's OpenMP regions: exploration (mechanism, who needs Armadillo / OpenBLAS, realism, options a–e with numbers; revisits WP-10) (owner 12-10; from WP-120: mivec b1 d15 / d20 5–11x in affected processes) | ready · **unranked** (owner 12-11: leave unranked); WP-128: second mechanism (team shrink, fixed), tiny DSG `interpolate` now exposed |
| – | WP-129 | Vector refinement: outputs of very different magnitudes (max norm → small outputs only absolute accuracy): propose fixes (e.g. automatic per-output scaling), discuss with the owner, then implement (owner 12-14; from WP-108) | planned · **owner-placed** (12-14: after WP-110 (R7), before WP-111 (R8)) |
| next | WP-94, 110, 129, 111 | WP-94 (`basisValues` on spans; public interface) → R7 interpolation indicators (D9) → WP-129 (outputs of different magnitudes) → R8 tuning (256-core machine) | WP-94 **needs decision** (interface + type; see Open decisions); rest planned · **owner-placed** (WP-109 accepted 12-18) |
| – | WP-112 | FFT machinery: Bluestein for the closed CC rule (n − 1 with a large prime factor → O(p²) kissfft DFT; linear growth / custom counts) + review of all FFT / Chebyshev-weight code (`tools/fourier/`, CC / Fejér-1 / Fejér-2 weights) for simplifications (owner 12-04; from WP-84) | ready · **unranked** (owner places it) |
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
| 11 | WP-78 | Caching: `CachedSourceFunc` overhead at 1 µs × 16 t (RP-7: cached interplin/sg d8 efficiency 0.43 (WP-76: 0.20); table work ≈ 0.12 s → ≈ −0.06 s) | planned (owner places it; master / RP-7: one session with WP-130, WP-128 done → due) |
| – | WP-130 | Caching at high d: compact keys / arena (8d-byte keys: d100 ≈ 1 M entries 731 MiB; destruction ≈ 100 ns per entry; RP-7: d50 ≈ 160 MiB cache, teardown 29–31 ms, `XXH3_hashLong` 9.3 % at 1 t → ≈ −0.06 s) (from WP-95) | planned · **unranked** (owner places it; master / RP-7: with WP-78) |
| – | WP-135 | `misc::ClosureTrie` built like WP-109's `CTCoeffTrie` (lexicographic order + first differences; drops `groupByDepth` / `copyColumns` if last user; build cost unsized) (from WP-109) | planned · **unranked** (owner places it; small-optimization bar → simplification is the argument) |
| – | WP-134 | Complete-SG closure generation at high d: `CompleteSGGenInstr(4, 50)` / `(3, 100)` 76–86 ms, barely scaling (population ≈ 3 %) → where the time goes (from WP-128) | planned · **unranked** (owner places it) |
| – | WP-87 | Caching: wait on in-flight keys (concurrent misses evaluate a key twice; WP-77: cached SG quad c100us 0.927, ≈ 7 k duplicate evaluations per call) | planned · optional, later (owner 11-25); WP-106: refinement from a root start has **0** duplicates, first whole-closure call 0.3–0.8 % → low priority |
| – | WP-07 | Generic barycentric weights cache (≈ 0.003 s judged; may merge into WP-09) | **on hold** (owner 12-01: only if simpler code or significant gain; was: ready (low)) |
| last | WP-43 | Final clean-up: phase references out of code docs + phase leftovers | ready (always last) |

## Next action

**WP-109 accepted 12-18** (commit pending; feature + merged WP-115): DSG refine (C++ / Python), `SparseGridBase::refine`
pure virtual, DSG index build 3–5.6x (d100 96.8 → 18.8 ms), `quad/dsg` b1 d15 / d20 1.02–1.04x, rest neutral, bitwise,
memory 0.973 (6 MEM−, 0 MEM+). Next in the owner order: **WP-94** — **needs decision** (public interface of
`InterpolationMethod::basisValues` + WP type; Open decisions, first item). Rule 7: **RP-8 is due before the next
optimization WP** → if WP-94 runs as an optimization, RP-8 first. WPs 132 / 133 / 134 / 135 wait for the owner's placement.
**Owner 12-18: wait before issuing the next prompt.**
Owner order (WP-102, + 12-09): ~~WP-100~~ (rejected 12-02) → ~~WP-84~~ → ~~WP-85~~ → ~~WP-113~~ → ~~WP-103~~ → ~~WP-104~~ → ~~WP-116~~ → ~~WP-117~~ → ~~105 (R2)~~ → ~~WP-118~~ → ~~WP-119~~ → ~~WP-120~~ → ~~WP-124~~ → ~~WP-125~~ → ~~WP-121~~ → ~~WP-126~~ → ~~WP-122~~ (accepted 12-13) → ~~106 (R3)~~ (accepted 12-13) →
~~107 (R4)~~ (accepted 12-13) → ~~108 (R5)~~ (accepted 12-14) → ~~WP-95~~ (accepted 12-14) → ~~WP-127~~ (accepted 12-15) → ~~RP-7~~ (accepted 12-15) → ~~WP-44~~ (accepted 12-16) → ~~WP-128~~ (accepted 12-17) → ~~109~~ (R6 + WP-115, accepted 12-18) → **WP-94** → 110 (R7) → WP-129 (owner 12-14) → 111 (R8). Small optimization
WPs on hold (owner 12-01; WP-44 revived 12-15) → the refinement sequence runs without interleaving otherwise. WPs 80, 81, 63, 112, 132, 133, 134, 135 wait for the owner. Hygiene →
**Code-hygiene backlog** → WP-54 → WP-55; numerics → **Numerics backlog**; documentation findings → **Documentation
backlog** (owner 12-05; all at the end of PLAN.md).

## Open decisions for the owner

- **WP-94 (next in the owner order; before WP-110 / R7)**: `InterpolationMethod::basisValues(pos, const
  std::vector<double>& nodes, …)` (public virtual, WP-45) → `std::span<const double>`: removes the per-TG-per-dimension
  node copy of SG `interpolate`'s `fillBasisValues` and lets `DSGGlobalInterpIndex` hold `NodeLine`s instead of vector
  copies (hygiene D5, smaller `memoryBytes()`); breaks user subclasses (C++; SWIG check). Gain unsized (copy share of
  `interp/sg` unknown). Options: (a) span signature, type **refactoring / clean-up** (success = API cleaner, performance
  neutral or better; copy share measured in-session) → runs now, RP-8 later before the next optimization (master's
  recommendation); (b) same, type **optimization** (needs a gain) → RP-8 first (also sizes the copy share); (c) drop /
  defer WP-94 (WP-110 then starts on the vector signature).
- RP-7 follow-ups to place (owner): WP-78 + WP-130 as one caching session now that WP-128 is done (optimization → after RP-8) (RP-7: ≈ −0.06 s each + ≈ 160 MiB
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
- Placement: WP-135 (`ClosureTrie` build like the new `CTCoeffTrie`; from WP-109), WP-134 (complete-SG generation at d50 / d100, 76–86 ms; from WP-128), WP-132 / WP-133 (application
  examples), WP-123 (OpenBLAS exploration; unranked, owner 12-11), WP-80 (grid evaluation), WP-81 (visualization), WP-63 (optional count-based nestedness), WP-112 (FFT:
  CC Bluestein + simplification review; no judged case), WP-54 / WP-55 (hygiene; may move up).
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

Last: RP-7 (2026-12-15; rp-7 = 55b52accf; accepted, be42203ff). Accepted optimizations since: **2** (WP-44: `quad/dsg`
1.066x; WP-128 (exploration + implementation) counts: `refine/ expensive` 2.03x ≥ 1.3x; WP-109 = feature, its merged
index part changed no group ≥ 1.3x) → **RP-8 due before the next optimization WP** (also first profile of the 3
`refine/dsg` cases). RP-6 → RP-7:
WP-77 + WP-127 counted (refactoring / feature / test WPs WP-79 … WP-108, WP-95 ≈ 1.000x did not; their numbers in HISTORY.md).
Rule: such WPs count only if a group changes ≥ 1.3x or a hot-spot ranking shifts. `interp/dsg`, `interplin/dsg`,
`expensive/`, `refine/`, `refine/ expensive` have no baseline values (`expensive/` history: `results/WP-76/history/`,
RP-6 / RP-7 reports; `refine/` reference point `WP-95-after`).

## Log (newest first; older entries in HISTORY.md)
- 2026-12-18 WP-109 **accepted** (owner; commit pending; feature + merged WP-115): DSG refine, pure virtual
  `SparseGridBase::refine`, index build 3–5.6x, `quad/dsg` b1 1.02–1.04x, rest neutral, bitwise, memory 0.973 (6 MEM−).
  PLAN: WP-109 result, WP-115 done, "From WP-109" in WP-111 (allocation order, DSG tuning), new **WP-135** (`ClosureTrie`
  build; unranked), hygiene AB note, Docs Z; LESSONS: 4 dropped lines + allocation-order note; HISTORY: WP-109 / WP-115
  rows, 2 log lines moved. Next: WP-94 needs the owner's decision (interface + type → RP-8 order); owner: wait before the
  next prompt.
- 2026-12-17 Owner: go for **WP-109** (type feature + merged WP-115 index rebuild, bitwise; open API details decided
  in-session); prompt issued, status in progress.
- 2026-12-17 Owner: implemented / done dated decisions archived (STATUS "Owner's rules" 103 → 43 lines; verbatim in
  HISTORY.md "Owner decisions (archive)"); still-binding parts summarized (suite groups, small optimizations, refinement
  design); pointers in PLAN WP-103 … 111, 129 (refinement), WP-39 / 41 / 42 / 78 / 87 / 130 (caching), WP-30 (vector).
  WP-128 828bfe357 recorded.
- 2026-12-17 WP-128 **accepted** (owner; 828bfe357; exploration + implementation, D1–D7): `refine/ expensive` 1.635 →
  0.803 s (2.03x), `refine/` 1.026x, suite / `expensive/` 1.001x, bitwise, memory 0.989 (16 MEM−, 2 MEM+ ≤ +0.7 MiB),
  src −79 lines; passive wait policy −3 % on one `refine/` case. WP-86 / WP-97 dropped (D7), WP-114 done (D2). PLAN:
  WP-128 result, ranking row removed, "From WP-128" in WP-111 / WP-123, hygiene T part done, new **WP-134**
  (unranked), Docs Y; LESSONS: 2 dropped lines + team-size / wait-policy note; HISTORY: 3 rows, 3 log lines moved.
  Rule 7 counter 2 → RP-8 before the next optimization WP. Next: WP-109 (prompt waits for the owner).
