# Status — combigrid development phase (formerly optimization phase; master file)

Last processed: WP-144 (2026-12-26; accepted, commit pending) · Next free WP number: 146 ·
Last re-profiling: RP-8 (2026-12-18, 8a08a72da) · Finished WPs, results, archive: [HISTORY.md](HISTORY.md) ·
Dropped-earlier list, measurement notes: [LESSONS.md](LESSONS.md)

- **Judged**: `perf.py build normal` (= compileNormal.sh + `USE_EIGEN=1 USE_ARMADILLO=1`), GCC 15.2,
  16 threads (`OMP_PROC_BIND=close`, `OMP_PLACES=threads`), **CPU boost off** (2.0 GHz), profile
  `performance`, AC, idle; nosi (WP-13), strict aliasing on (WP-14; off only for the SWIG Java wrapper).
  Toolchain variants (Clang 21 + libomp + lld): `perf/scripts/toolchain.py`.
- **Baseline**: setup commit **fed2cdb4e**, snapshot `baseline` (if cleaned: `perf.py snapshot
  baseline --commit fed2cdb4e`), built with its own flags (flag changes count as progress); never
  re-recorded. Latest re-profiling snapshot **`rp-8` = 14519d76d** (**2.069x**, memory 0.699; suite of 48
  cases 35.35 s, `expensive/` 15.68 s, cached 1.01 s, `refine/` 0.99 s (1.23 s with the 3 `refine/dsg` cases), `refine/
  expensive` 0.81 s (1.21 s with `refine/dsg`); others in HISTORY.md).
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
    reference point `WP-95-after`). Since WP-110 each of the two groups has one interpolation-gain case more (`…/interp/…`, ≈ +0.17 / +0.18 s;
    first values `results/WP-110/patched-cases.md`; no snapshot up to `WP-110-after` contains them → compare older sums without them). Metrics `refine` + `indicator` /
    `engine` / `update`, passive wait-policy cross-check for differences < ≈ 2 %.
  - **Small optimizations (12-01)**: WP-74, 21, 51, 57, 60, 32 (+ 33) only if they simplify code or achieve
    significant gains → on hold (WP-44 was revived and accepted; WP-07 revived 12-18 for WP-110; WP-86 / 97 closed by WP-128; WP-60 dropped 12-21, absorbed by WP-139b1).
  - **Refinement design** (WP-102 … WP-128): engine + exchangeable `DimAdaptRefIndicator`, in-place `refine`; **simple
    code over exception guarantees** (after a failing call: destroy / reassign only); reproducibility nice-to-have
    only; reasonable generation time / memory increases accepted for centralized designs. Order: "Next action"
    (accepted chain: HISTORY.md). Not planned: hard / soft criteria split + pluggable termination checker,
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
- **Refcheck** (since WP-110): 197 cases, expected **197 OK / 0 WARN / 0 FAIL** — any WARN is new (the amplified equi L5 / L6 cases were replaced
  by L3 versions; tolerances unchanged, owner 10-25 / 12-22).
- **Optional dependencies** (owner 12-23): Boost stays optional → no `boost::container::small_vector` in code that must work without it.
- **Commits**: the owner commits after every session ("Accept/Reject WP-NN: …": code, summary,
  `results/WP-NN/`, STATUS/PLAN); the tree is clean before the next work session.

## Work packages (open, ranked; details in PLAN.md; finished ones in HISTORY.md)

Rows give title, status and one reason; numbers and evidence are in the PLAN.md entries.

| Rank | ID | Title | Status |
|---|---|---|---|
| next | WP-145 | Refinement: multi-indices with contribution 0 are never refined → a tolerance is reported with a large error (+ `LinearGrowth` × interpolation gain, round-off contributions) | ready (exploration, then the owner decides) · owner-placed (12-26: before RP-9) |
| then | RP-9 | Re-profiling (rule 7: due before the next optimization WP) | planned · placed by the master |
| then | WP-111 | R8: refinement tuning (compute server available, fewer cores than the planned 256; largest item: low-d gain kernel ≈ −0.27 s = 22 % of `refine/`) | planned · owner-placed |
| 1 | WP-09 | Multi-point interpolation API (proposal: gains vs. complexity; then the owner decides) | ready |
| 3 | WP-54 | TODO inventory of combigrid (measurement) | ready (low) |
| 4 | WP-55 | Code-hygiene exploration: verify the backlog, propose clean-up WPs | ready (low; after WP-54) |
| 5 | WP-37 | pysgpp `DataVector` iteration / bounds check (segfault today; base API change) | needs decision |
| 6 | WP-30 | Vector-valued: small-m optimizations | planned |
| 7 | WP-34 | Python source functions: GIL contention at 16 t (≈ 32–36x) | planned · owner places it |
| 8 | WP-39 | Disk tier: append-only log write path + parallel load | planned · owner places it |
| 9 | WP-41 | Adaptive caching: disk rule weighted by active threads | planned (late) |
| 10 | WP-42 | Adaptive caching: "keep" hint / non-myopic decisions | planned (late) |
| 11 | WP-78 | Caching: `CachedSourceFunc` overhead at 1 µs × 16 t (≈ −0.06 s) | planned · owner places it (master / RP-7: one session with WP-130, due) |
| – | WP-130 | Caching at high d: compact keys / arena, bulk free (≈ −0.06 s and ≈ −0.09 s `refine/ expensive`; ≈ 160 MiB at d50) | planned · owner places it (with WP-78) |
| – | WP-123 | OpenBLAS pool vs. combigrid's OpenMP regions: exploration (mivec d15 +70–80 ms in every RP-8 round; RP-8 recommends it) | ready · unranked (owner 12-11) |
| – | WP-134 | Complete-SG closure generation at d50 / d100: page faults / copies (≈ −40…−50 ms per generation, not judged) | planned · owner places it |
| – | WP-135 | `misc::ClosureTrie` built like `CTCoeffTrie`, or one radix sort for all three users (WP-139d item 16; clean-up value only) | planned · owner places it |
| – | WP-143 | `MI` / `MIView` / `MIRef`: one set of comparisons (≈ −200 lines; WP-139d item 14) | planned · owner places it |
| – | WP-112 | FFT machinery: Bluestein for the closed CC rule + simplification review (no judged case) | ready · owner places it |
| – | WP-98 | One large node line in parallel chunks (cc d2 L20 generation ≈ −35…−40 ms) | needs decision (interface) |
| – | WP-80 | Grid-evaluation operator: `f` once per distinct grid point | ready · owner places it |
| – | WP-81 | Explanation / visualization foundations: exploration + requirements with the owner | ready · owner places it |
| – | WP-132 | Application example: feasibility test part 1 (S1, S4, S2; go / no-go) | planned · owner places it (loads the machine → never parallel to a measurement WP) |
| – | WP-133 | Application example: feasibility test part 2 (S3, L2-Sea, S5) | planned · owner places it (after WP-132 if still needed) |
| – | WP-137 | `SharedCache`: lookup / concurrency (hit 74–77 ns, one user left) | planned · low priority, only if measurements justify it |
| – | WP-142 | `NodeWeightTable`: row-mutex sleeps on tiny grids (SG `quadrature` at ≥ 2 t; judged 0) | planned · low priority |
| – | WP-87 | Caching: wait on in-flight keys (refinement from a root start has 0 duplicates) | planned · optional, later (owner 11-25) |
| – | WP-74, 21, 51, 57, 32, 33 | DSG lin. interp. transforms · DSG b1 projection DFS (≈ 0.2 s) · split large delta TGs · scratch without zero-fill (memory) · cache-line-aligned scratch · base's `operator new` (after 32) | **on hold** (owner 12-01; WP-21 re-confirmed 12-18: only if simpler code or significant gain) |
| last | WP-43 | Final clean-up: phase references out of code docs + phase leftovers | ready (always last) |

## Next action

**WP-145** (ready; the prompt waits for the owner's go) → RP-9 → WP-111. Everything else waits for the owner's placement or its rank.
Backlogs at the end of PLAN.md: code hygiene (→ WP-54 → WP-55), numerics, documentation (owner 12-05).

## Open decisions for the owner

**Needs an answer** (nothing below blocks WP-145)
- **Placement**: WP-78 + WP-130 as one caching session (master: size it soon); WP-123 (RP-8 recommends it); WP-34 (+ mechanism, e.g. serial operator or
  `OMP_NUM_THREADS=1` hint); WPs 37, 39, 80, 81, 112, 132, 133, 134, 135, 143; WP-54 / 55 may move up.
- **WP-98**: (A) `NodeFamily` sub-range virtual with serial default (master) or (B) OpenMP per family.
- **WP-107 follow-ups**: (1) map `std::invalid_argument` → `ValueError` module-wide in Python (today every `std::exception` →
  `RuntimeError`)? (2) a maintained Python test suite run by SCons (hygiene AB; 12 of 23 per-WP scripts stale)? (4) convenience
  `DimAdaptRefCriteria(**kwargs)`? (5) docs hint `OMP_NUM_THREADS=1` for cheap Python callables (refine d8 16 t ≈ 10x slower)?
- **Documentation concept** (12-05): structure of the AI-agent docs (later); header-doc structure retroactively for existing code (hygiene A3 /
  WP-55 → clean-up WP) or new docs only? Manual / wiki: no WP yet.
- **Opticom** (WP-118 §5): own design WP? Lazy strategy + `double` coefficients in grids (operators multiply by `int`). Strategies with parameters are possible
  since WP-139d (values with their own `operator==`).
- **Tooling** (WP-127): micro A/Bs with 1-s rounds trip the 2 % foreign-load WARN on single blips (one round at 2.5 %, midnight logrotate) →
  require two flagged rounds or a longer window for micro? (`perf.py` is protected.) WP-129: run the test suites of
  `perf.py test` in a process pool (debug ≈ 200 → 56 s)?
- **Case realism** (WP-48): tiny SG interpolation grids (nTG = 1; µs calls) are not in the suite (WP-86 closed): add a case, or leave it?
- **Outdated files**: ANALYSIS.md WP-29c symbol names; SG++ install docs (optional Boost / xxHash, LMDB, CI `liblmdb-dev`).

**Decided in their WP**: WP-145 (ranking / stopping rule for contributions of 0; default or opt-in) · WP-111 (server with fewer than 256 cores; the owner gives its details when the prompt is due) · WP-09 (adopt the proposed interface or not).

**Only if the owner wants it** (not planned)
- CC weights with `-ffp-contract=off` (build-independent bits, ≤ 6.7e-16/m): **not now** (11-15); new evidence and options: Numerics backlog B. Revisit?
- Refinement indicator for `interpolateLinear` (WP-110: same scheme with hat-function weights; not measured; owner 12-25: not now).
- Per-output scaling built into the refinement engine (WP-129 option B, one switch instead of the norm in two places; ≈ 200–300 lines), if setting two norms
  proves error-prone.
- Public `grid.addTensorGrids(mis)` (owner's WP-102 idea); closure insert of several MIs at once (WP-119).
- WP-33 when revived: drop / restrict / align large allocations only / keep base's `operator new` (memory −5 %, generation 1.1–1.4x; datadriven
  relies on it).
- WP-04 `TrieNode` 24 → 16 B (`results/WP-04/*.patch`): −3 MiB per b0 case for b0 0.982x.
- Adaptive as the default `CachePolicy`: cheap functions 0.57–0.91x of plain instead of 0.07–0.30x; expensive pay ≈ 3–7 ns per hit.
- WP-06 option (B): fix dimensions with unit-vector basis values (on-node queries).

## Re-profiling

Last: RP-8 (2026-12-18; rp-8 = 14519d76d; accepted, 8a08a72da). Accepted optimizations since: **2** (WP-07 0.998x, WP-141 1.002x). Not counted: WP-139a (bug fix),
WP-139b1 / b2 / d (refactorings, 0.997x / 1.000x / 0.998x), WP-139c (feature, 1.001x), WP-110 (feature, `refine/` 1.006x), WP-129 (feature, `refine/` 1.001x), WP-144 (feature, `refine/` 1.002x), WP-140 (tests).
→ **RP-9 is due before the next optimization WP** (planned after WP-145, an exploration / feature, and before WP-111).
Rule: non-optimization WPs count only if a group changes ≥ 1.3x or a hot-spot ranking shifts. `interp/dsg`, `interplin/dsg`,
`expensive/`, `refine/`, `refine/ expensive` have no baseline values (`expensive/` history: `results/WP-76/history/`,
RP-6 / RP-7 / RP-8 reports; `refine/` reference point `WP-95-after`; `refine/dsg` first measured at rp-8).

## Log (newest first; older entries in HISTORY.md)
- 2026-12-26 WP-144 **accepted** (owner; commit pending; feature, owner's own rule): `relTolerance` counts once the root is refined; reference = the root's contribution or, if that is ≤ 1e-14
  of it, the sum over the root's neighbours (new statistics field `relToleranceReference`); `absTolerance` as before. f = 0 at the root, quadrature d6: 1 evaluation / 100 % → 4,009 / 2e-8;
  0 changes with a usable root or without a relative tolerance; `refine/` 1.002x, `refine/ expensive` 1.000x, 197 cases byte-identical, no `MEM±`. Accepted side effects: integral 0 by symmetry
  uses up the budget (endless without one); 147 of 29,085 calls now miss a part they found before; robust settings 235 → 296 silent failures of 1,602. PLAN: new **WP-145** (owner: before
  RP-9), "From WP-144" in RP-9, 111; hygiene AI, Docs AP, AN corrected; LESSONS: 5 dropped lines + 1 note. Rule-7 counter stays 2. Next: WP-145, prompt waits for the owner's go.
