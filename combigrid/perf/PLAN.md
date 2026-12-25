# Development plan — combigrid (formerly optimization plan)

**Phase scope** (owner 2026-12-10; phase renamed from "optimization phase" to "development phase"): WPs are
optimizations, refactorings / clean-ups, features, explorations or re-profilings. Performance is measured on every
code change and should not regress significantly without the owner's consent. Only optimization WPs need a gain.
**WP type**: every WP entry has a **Type** field (optimization | refactoring / clean-up | feature | exploration |
re-profiling; set at the latest when its prompt is written; older entries: implied by their title / status).
Success criteria per type: skill `perf-work`.

Ranked work packages (WPs). The master keeps this file current (status, ranks, new WPs from
summaries); evidence and profiles: [ANALYSIS.md](ANALYSIS.md). Numbers: baseline (boost off,
re-recorded 2026-10-24), judged configuration, 16 threads unless stated; e2e medians from
`baseline/e2e_t16.jsonl`, micro from `baseline/micro_t1.jsonl`. WP-13 adds
`-fno-semantic-interposition` to GCC `OPT=1` builds via site_scons; the baseline (built from
fed2cdb4e with its own site_scons) stays without it, so the flag counts as an optimization.
WP-14 turns strict aliasing on (GCC default; `-fno-strict-aliasing` only for the SWIG Java
wrapper); the baseline keeps `-fno-strict-aliasing`. Entry bodies keep their setup numbers;
the "From RP-k" lines carry the re-profiling numbers; the table's expected savings are RP-3's
(snapshot `rp-3` = 0c6ecfc4b, ANALYSIS.md "Re-profiling RP-3", `results/RP-3/`; shares unchanged
since RP-2).

**Ranking rule** (owner 2026-11-18; replaces "absolute saving on the cheap suite, d ≥ 7 first,
operator weights"): the master ranks by judgement over all available information, **without a
weighting formula** (procedure: skill `perf-master`, step 4). Inputs per WP, kept in the table
"Ranking inputs" below: gain per case group (cheap suite, `expensive/`, cached; absolute and
relative), confidence (measured / modelled / guessed), effort (sessions), lasting complexity
(S/M/L), dependencies / interactions (better order), memory, owner priority, and the sessions'
recommendations (re-profilings, explorations). Principles: no case type is prioritized in general;
lasting complexity weighs more than effort; interacting WPs are sequenced for the best total;
uncertain large gains are measured first; high dimensions are a mild preference when gains are
similar; the owner's priority overrides. Ranks change only with new evidence, with a logged
reason. WPs that need a functional/interface/flag change are marked **needs decision** and are not
scheduled before the owner decided. Re-rank after every re-profiling (rule 7).
**Case realism** (owner 2026-11-18): "If sessions notice that certain gains only pay for rather
unlikely or unrealistic cases (e.g. very high levels) or the opposite that sessions notice that
there are realistic cases that are not tracked by cases in the suite, then should feel free to
report that to me or the master session at any time." Generalized (owner 2026-11-24): sessions are
encouraged to report anything that looks wrong, unrealistic, obsolete or questionable (cases, plan
entries, rules, earlier decisions, code, docs, tooling). The master copies this note into every
prompt (prompt template), weighs case-realism reports in the ranking and records the rest (PLAN.md /
backlog / open decisions); suite, rule and procedure changes need the owner.
**Memory** (owner 2026-10-28): runtime stays the ranking metric; peak memory (max RSS per e2e
process, from WP-15 on) is monitored, reported with every runtime change and weighed in
decisions. Memory reduction is a valid secondary goal where profiles show potential.
**Strict aliasing** (owner 2026-10-28): code written before WP-14 (3dc286c3d) was designed for
`-fno-strict-aliasing` (e.g. manual load hoisting, copies into locals, cached raw pointers, data
layouts or access patterns chosen to avoid reloads, comments that cite the flag). Every
code-changing WP (all except WP-10, WP-12, WP-23–WP-25 and RP-k) keeps this in mind: where it touches such
code, check whether it can be simplified now and simplify it if the benchmarks show no
regression. Hoisting across opaque calls (`SourceFunc::evaluate`, recursion) and across stores of
pointer-to-`T` still pays (WP-01, WP-20). Candidates outside the WP's scope go into the
summary's follow-ups. The master copies this note into every such prompt.
**Documentation concept** (owner 2026-12-05, noted during WP-104). The combigrid documentation consists of:
(1) **GitHub wiki**: general information only (capabilities, …) and references; entry point and quick overview.
(2) **External manual (PDF)**: the most extensive part and the main source of detailed information for human readers
(and AI agents), in levels: first for new users (intro + overview like the wiki, quick start, examples, the important
gotchas like those in CLAUDE.md), then very extensive parts for advanced users and developers (every class and
operation, gotchas per class, optimization notes, numerics, how to extend them — basically everything).
(3) **Code docs in headers**: the quick way to get the most important information while working with specific code.
Each block starts with a **compact introduction** (short, rough overview of the class / operation / …), then
**important usage notes** (e.g. restrictions), and only after that more extensive descriptions. Details (owner
2026-12-05, answers to the master's suggestions): the intro's first sentence is the `@brief`, the intro ≈ ≤ 3 lines; no
fixed order of the usage notes (what matters most depends on the case); `@warning` where it fits (no general rule
mapping CLAUDE.md gotchas to headers); `@see` / references to the manual only where useful (every user knows the
manual from the wiki; the manual itself is self-contained with few references); Python remarks only when C++
developers must know something Python-related (C++ readers code in C++; Python differences belong in the manual);
small `@code` examples are welcome. The manual is written once the code is finished, so keeping it current after code
changes concerns only development after that, not this phase. Option for when the manual is created (owner 2026-12-05:
worth considering, likely hard to include the generated LaTeX directly): use Doxygen's LaTeX / XML output of the header
docs for the manual's API-reference part (signatures, parameters, returns, throws, intro + notes) so it stays in sync
with the code; the extensive chapters stay hand-written.
(4) **Code comments in `.cpp` files**: explain specific implementation details / logic; compact, mainly for developers.
(5) **AI-agent docs** (readme-like files): structure decided later (today: CLAUDE.md + `combigrid/claude/*.md`).
Findings that may matter for the documentation go into the **Documentation backlog** (end of this file); the master
asks every session to report them in its summary (section "Profile shift / follow-ups"; prompt template of the skill
`perf-master`). The master copies (3) + (4) into every prompt of a WP that writes or changes code documentation (feature WPs, WP-107,
clean-up WPs, WP-43); manual and wiki have no WP yet (owner places them).
**Code placement** (from WP-02): a hot loop can shift by ±3–4 % when unrelated code changes,
with identical instructions (op-cache misses depend on where the loop starts in its 64-byte
line). The DSG row loop `forEachGPWithGlobalWeight` is `[[gnu::aligned(64)]]` since WP-02. If
unchanged code shifts in an A/B, check op-cache misses before attributing the shift.
WP-99: one mechanism is LTO partitioning — a function promoted to `….lto_priv` (caller in another
partition) gets an `endbr64`, shifting its loops by 16 B (all `quad/dsg/` ±3 %). WP-100 (rejected 12-02: findings
kept, no pin / flag adopted): the code is byte-identical apart from the `endbr64`; inner loop at offset 30 mod 64
(with) is 1.01–1.04x faster on e2e `quad/dsg/` than offset 14 (without), but the 1-t row-loop micro is bimodal at
offset 30. Check a `quad/dsg/` shift with `results/WP-100/placement.py` (`.lto_priv`, `endbr64`, loop offset);
options measured (incl. `[[gnu::used]]`, `nocf_check`, LTO / align flags): WP-100 summary.
**Benchmark-binary placement** (RP-4, owner 2026-11-13): edits of the protected `perf_e2e.cpp`
(judged-suite changes) — or of header-inline combigrid code instantiated in it — move the
integrands in the benchmark binary (`perf::expSum` offset 16 ↔ 48: dsg equi b0 d5 1.036x, mivec d5
1.063x with identical libraries). Cross-snapshot ratios spanning such an edit carry ±2–6 % on cheap
`exp` cases. Not pinned (WP-53 dropped); when such a ratio matters, check it with a hybrid
snapshot (same libraries, the other benchmark binary; RP-4 `rp-4-binWP45`).
**Future feature: dimension-adaptive refinement** (owner 2026-10-29; exploration WP-62 since 2026-11-17):
the owner intends to add a dimension-adaptive CT later (CLAUDE.md §6: today the caller builds the
adaptive loop on `MIVecSGGenInstr`). Every WP that designs or changes an API (`SourceFunc` and
caching, batched / vector-valued evaluation, sparse-grid storage, generation instructions,
operators) keeps it in mind and must not block it: refinement grows the MI set step by step
(new tensor grids, changed CT coefficients, incremental closure), reuses function values of
earlier steps (operator- and step-independent cache keys), and needs per-tensor-grid or
per-MI contributions for error indicators. Note helpful or blocking design choices in the
summary; no extra implementation for it. Storage since WP-18: `NodeTable` rows are independent
`DataVector`s (adding levels appends rows), but views hold raw row pointers → growth needs stable
/ reserved row storage and an incremental storage update; DSG operator data needs invalidation
(`results/WP-18/design-and-obsolete-code.md`). **After WP-92** (WP-90 design): nodes live in
`NodeStorage` lines that never move; growth adds lines (level-free keys), no table growth. The master copies this note into the prompts of such
WPs. **Since WP-102** (accepted 2026-12-01): the current plan is `results/WP-102/plan.md` (decisions:
`results/WP-102/decisions.md`; WP-62's plan = evidence only): generic engine + exchangeable indicator (indicator owns
f and its per-MI data), **no value store** (values only in a cached source function), refinement starts from any grid,
names `dimension_adaptive_refinement` / `DimAdaptRef`; implementation WPs WP-103 … 111 (R0–R8).
**Renames (WP-88, accepted 2026-11-28)**: entries written before WP-88 use the old names. `NodeGenFunc` →
`NodeFamily`; `node_gen_funcs::{Equidistant,FirstTypeChebyshev,SecondTypeChebyshev}NodeGenFunc` →
`node_families::{Equidistant,FirstTypeChebyshev,SecondTypeChebyshev}Nodes`; `get*NodeGenFunc()` →
`get*Nodes()`; `setNodeGenFunc*` / `getNodeGenFunc*` / `getUniqueNodeGenFuncs` → `…NodeFamily…` /
`getUniqueNodeFamilies`; Python `NodeGenFuncVector` → `NodeFamilyVector`. Files:
`functions/node_generation_functions/**` → `node_families/**` (+ `getter/`),
`tools/functions/node_generation_functions/` → `tools/node_families/`, `tests/node_generation_functions/`
→ `tests/node_families/`, `sparse_grid_generation_instructions/*sg_gen_instruction.*` →
`*sparse_grid_generation_instruction.*` (class names `SGGenInstr`, `CompleteSGGenInstr`, `MIVecSGGenInstr`
and `constants::sg_gen_instr` unchanged). Removed: the ids of node families / interpolation methods /
quadrature rules and `tools/hashing/fnv_1a_hash.hpp`; `getBarycentricFormula()` takes no parameter (one
static instance, no map / mutex). Full map: `results/WP-88/rename-map.md`.
**Python venv** (owner 2026-10-30): every work session (all WPs and RP-k) runs all Python through
the repo's virtual environment `.venv/` (Python 3.14 with NumPy, SciPy, SymPy, mpmath): activate it
with `source .venv/bin/activate` before running `perf.py`, helper scripts, `SG_PYTHON=1` builds and
the Python examples / bindings, or call `.venv/bin/python` directly. It has all required libraries;
do not install packages into the system Python. The master copies this note into every prompt.
**Code comments** (owner 2026-11-03): rule "Comments stay general" in CLAUDE.md §5 (no phase
references in code; self-contained optimization reasoning allowed). Existing violations → WP-43.
Prompts carry only the pointer "code comments follow CLAUDE.md §5 'Comments stay general'".
**File layout** (owner's restructuring, part of WP-29a, 2026-10-30): the DSG operator internals
moved from `operators/quadrature/deltas_sparse_grid_quadrature.{hpp,cpp}` (−≈ 400 lines) to
`tools/operators/quadrature/deltas_sparse_grid_quadrature_tools.{hpp,cpp}`;
`tools/operators/quadrature/quadrature_utilities.{hpp,cpp}` → `quadrature_tools.{hpp,cpp}` (same
directory); value types `tools/operators/value_types/` → `miscellaneous/operators/value_types/`.
WP-29c (owner, 2026-10-31): per-TG interpolation kernels moved from `operators/{global,linear}_
interpolation/*.cpp` to `tools/operators/global_interpolation/global_interpolation_tools.{hpp,cpp}`
(`tools::global_interpolation::processTensorGrid` → template `processTensorGridInternal`, which
LTO-inlines `interpolateFirstDim` / `interpolateLaterDim`; also `getInterpolationCntPerDim`) and
`tools/operators/linear_interpolation/linear_interpolation_tools.{hpp,cpp}`
(`tools::lin_interpolation::processTensorGrid`, `sumOverCorners`, `computeNeighborGPWithWeight`).
Entries written before keep the old paths: functions are located by name.
WP-06 (2026-11-13): the SG global-interpolation kernel `tools::global_interpolation::processTensorGrid`
now runs the quadrature row loop (`tools::quadrature::sumOverRows` / `mapNodesOntoDomain` /
`setUpIterDims`) on 1D basis values; `processTensorGridInternal`, `interpolateFirstDim`,
`interpolateLaterDim`, `getInterpolationCntPerDim` are gone; scratch `misc::GlobalInterpScratch`.
WP-52 (2026-11-13): the shared weighted-sum kernels (SG and DSG, used by quadrature and global
interpolation) live in `tools/operators/weighted_sum/`: `tools::weighted_sum::{sumOverRows,
mapNodesOntoDomain, setUpIterDims, findRowDim, updateWeightProducts}` + `misc::WeightedSumScratch`
(was `tools::quadrature::…` / `QuadratureScratch` row part); `tools::dsg_weighted_sum::{processDeltaTensorGrid,
forEachGPWithGlobalWeight, compSubTrie, prepareDeltaTensorGrid, updateCoeffSums, compRowWeights}` +
`misc::DeltaWeightedSumScratch` (was `tools::dsg_quadrature::…` / `DeltaQuadratureScratch`);
`ProjectedSubTrieBuilder` moved there; `TrieNode` → `misc::ProjectedTrieNode`; `ProjLeafSlot` +
builder `DoubleDouble` → `misc::DoubleDouble` (`miscellaneous/numerics/`); `dsg_quadrature::mapNodeIdx`
/ `compNodeIdxLvlMapFuncs` → `tools::deltas_sparse_grid_generation::{mapDeltaNodeIdxToRegular,
compNodeIdxLvlMapFuncs}`. Full map: WP-52 summary "Renames".

Baseline e2e time per operator group (sum of `total` medians, `baseline/e2e_t16.jsonl`;
generation ≤ 1–2 % except MIVec; boost off, total 70.0 s): quad/sg 22.3 s (18.5 s at d ≥ 7) ·
quad/dsg 26.8 s (26.2 s at d ≥ 7) · interp 6.6 s · interplin 5.0 s · mivec 9.3 s (of which
generation 5.1 s).
At RP-1 (rp-1, total 53.4 s): quad/sg 9.2 s (6.9 s at d ≥ 7) · quad/dsg **27.1 s (51 %;
26.5 s at d ≥ 7)** · interp 5.7 s · interplin 4.5 s · mivec 6.9 s (of which generation 5.65 s).
At RP-2 (rp-2 = 5215417ea, total 43.65 s; baseline → rp-2 1.604x, 0 SLOWER): quad/sg 9.18 s ·
quad/dsg **17.74 s (41 %**; b1 d15/d20 2.44 s) · interp 5.73 s · interplin 4.65 s · mivec 6.35 s
(of which generation **5.10 s**, closure 77–97 %). Peak memory geomean baseline → rp-2 1.017.
After WP-03 (accepted 2026-10-29; not re-profiled): mivec 6.32 → 1.24 s (generation ≤ 7.5 ms per
case, operator-bound) → suite ≈ 38.6 s, quad/dsg ≈ 46 %. WP-23-before (0273aa1d7): suite sum
38.42 s (38 cases, one process per case).
At RP-3 (rp-3 = 0c6ecfc4b, total 38.45 s; baseline → rp-3 1.818x, d ≥ 7 1.87x, 0 SLOWER): quad/sg
9.20 s · quad/dsg **17.75 s (46 %)** · interp 5.70 s · interplin 4.55 s · mivec 1.26 s (generation
13.8 ms). Peak memory geomean baseline → rp-3 1.014.
At RP-5 (rp-5 = 3261399ec; 38 common cases 69.93 → 35.45 s, 1.973x, d ≥ 7 1.97x, 0 SLOWER; suite
of 48 cases 37.44 s): quad/sg 8.62 s (23 %) · quad/dsg **17.83 s (47.6 %**; b0 d7/d10 15.0 s:
integrand 8.6, row loop 5.72 s) · interp/sg 4.22 s · interplin/sg 3.51 s · mivec 1.27 s ·
interp/dsg 0.83 s · interplin/dsg 1.17 s. Peak memory geomean baseline → rp-5 **0.724**
(ANALYSIS.md "Re-profiling RP-5", `results/RP-5/`).
At RP-6 (rp-6 = 37a84e1af; 38 common cases 69.89 → 34.70 s, **2.014x**, d ≥ 7 1.99x, 0 SLOWER;
suite of 48 cases 36.33 s): quad/sg 8.13 s (22.4 %) · quad/dsg **17.70 s (48.7 %**; b0 d7/d10
14.86 s: integrand 8.48, row loop 5.74 s) · interp/sg 4.23 s · interplin/sg 3.54 s · mivec 1.09 s ·
interp/dsg 0.83 s · interplin/dsg 0.79 s; `expensive/` 17.77 s (cached 1.04 s). Peak memory geomean
baseline → rp-6 **0.716** (ANALYSIS.md "Re-profiling RP-6", `results/RP-6/`). Since RP-6 the
`expensive/` effects stay outside the ranking (owner D3, 2026-11-17) but are listed with every WP.

### Ranking inputs (owner 2026-11-18; judgement-based ranking, no formula)

Group totals at rp-8 (16 t; RP-8, 2026-12-18): quad/sg 8.07 s · quad/dsg 17.05 · interp/sg 4.07 · interplin/sg 3.47 ·
mivec 1.09 (≈ 1.01 without the OpenBLAS spike) · interp/dsg 0.81 · interplin/dsg 0.78 (suite 35.35) · `expensive/` 15.68 ·
cached 1.01 · `refine/` 1.23 (SG part 0.99) · `refine/ expensive` 1.21 s (SG part 0.81) (rp-7: suite 36.38, `expensive/`
15.69, `refine/` 1.04, `refine/ expensive` 1.65 s). Confidence:
**meas.** = measured, **model** = modelled, **guess** = estimated. Complexity = lasting (S/M/L).
Rows: the ranked optimization WPs up to rank 7 and owner-placed WPs with a master recommendation;
lower ranks are low / unsized (see their entries).

| Rank | WP | Cheap suite | `expensive/` / cached | Conf. | Effort | Complexity | Dependencies / interactions | Memory | Owner priority | Reason for the rank |
|---|---|---|---|---|---|---|---|---|---|---|
| – | WP-74 | 0.05–0.08 s (interplin/dsg 6–10 %; RP-8: 0.05–0.06 s) | ≈ 0.15 s (interplin/dsg d5 −45 %) | meas. + model (chunk model 0.489 = 0.49) | 1 | M | none | ≈ 0 | – | **on hold** (owner 12-01: only if it simplifies code or gains significantly; expected gains too low for more complex code) |
| – | WP-21 | 0.1–0.15 s (b1 d15 / d20 ≈ 5–10 %; < 1 % of quad/dsg; RP-8: `addChildren` 7.3 / 11.4 % ≈ 0.2 s) | RP-8: 55 % of the first quadrature on a refined d100 DSG (≈ −0.03…−0.04 s on `refine/`) | meas. (DFS share, 42–44 % rejected iterations) | 1 | S (slack `break`) · M (per-set cache) | same files as WP-44 / WP-51 | per-set cache may raise the b1 peak | – | **on hold** (owner 12-01; re-confirmed 12-18 after RP-8: revive when it reduces code complexity, enables other simplifications or gains significantly) |
| – | WP-51 | ≤ 0.04 s (dsg d3, interp/dsg cc d2; RP-8: ≤ 0.02 s) | not sized | guess | 1 | M | WP-77 accepted (order part done) → re-measure first | – | – | **on hold** (owner 12-01: small optimizations only if they simplify code or gain significantly) |
| – | WP-57 | ≈ 0 | – | meas. | < 1 | S | same session as WP-60 possible | dsg b0 d3 −19 % RSS | – | **on hold** (owner 12-01: small optimizations only if they simplify code or gain significantly) |
| 11 | WP-78 | – | RP-7: cached c1us interplin d8 efficiency 0.43 (was 0.20); `find` 18.2 % ≈ integrand 18.5 %; table work ≈ 0.12 s over the judged cached cases → ≈ −0.06 s; RP-8 unchanged (+ WP-130's teardown ≈ 30 ms per cached d50-class case) | meas. (RP-7 / RP-8 profiles) | 1 | M | RP-7: one session with WP-130 (same insert path), after WP-128 | ↓ with WP-130 | **owner places it** | master's view: WP-78 + WP-130 as one caching session after WP-128 |
| 1 | WP-09 | judged 0; new-API callers 6–10x | – | meas. | 1–2 | L (API) | – | – | proposal; owner decides | realistic many-point use is not tracked by the suite (case realism) |
| – | WP-142 | judged 0 (tiny SG `quadrature` / option-off calls are not in the suite) | – | meas. (futex sleeps, WP-141) | < 1 | S or less required (owner's bar of 12-01) | same table as WP-139c / 139d touch → after 139d | ≈ 0 | – | low: µs per call on tiny grids only |

| Rank | ID | Title | Status | Expected saving (e2e) |
|---|---|---|---|---|
| – | WP-01 | SG quadrature: per-grid-point work | accepted (2026-10-25) | measured: 15.8 s saved; quad/sg 22.3 → 9.4 s (2.4x), mivec 9.3 → 6.4 s; memory (WP-15): `quad/sg/cc-uq/b0/d2/L20` 806 → 1076 MiB (1.335x) |
| – | WP-11 | Toolchain measurement: GCC flags, Clang ThinLTO, Clang full LTO (measurement only) | accepted (2026-10-25): gcc-nosi → WP-13 | measured: gcc-nosi e2e 54.20 → 52.91 s (1.024x); Clang not adopted |
| – | WP-13 | `-fno-semantic-interposition` in site_scons (GCC, `OPT=1`, all modules) | accepted (2026-10-26) | measured: e2e 54.03 → 52.79 s (1.023x, 1.24 s) |
| – | WP-14 | `-fno-strict-aliasing` only for the SWIG Java wrapper; datadriven punning → `std::bit_cast` | accepted (2026-10-28) | measured: e2e 52.77 → 53.42 s (0.988x, −0.65 s); interp/interplin 1.10x, quad/dsg 0.970x, mivec 0.886x |
| – | WP-15 | Peak-memory measurement in the benchmark harness (owner's request; protected `perf.py`) | accepted (2026-10-28) | measured: runtime impact nil (full suite 1.0002x, 0 SLOWER); floor 10.2 MiB |
| – | WP-16 | Adapt `perf.py` and the protection to the benchmark move (`combigrid/benchmarks/`) | accepted (2026-10-28) | measured: A/A old vs. new layout 1.001x, memory 0.994, 0 flags |
| – | RP-1 | Re-profiling after WP-01/WP-13/WP-14 (+ cumulative memory) | accepted (2026-10-28) | measured: baseline → rp-1 e2e 69.95 → 53.41 s (1.31x; d ≥ 7 1.28x); memory geomean 1.028, 3 `MEM+` (quad/sg d2/d3, WP-01 scratch) |
| – | WP-20 | `FlatNestedVector` under strict aliasing: UB check, obsolete workarounds, code generation (owner's request) | accepted (2026-10-28) | measured: no UB; quad/dsg 27.08 → 26.10 s (1.037x, −0.98 s; b1 d20 1.076x, b1 d15 1.068x, b0 1.01–1.02x); `^quad/` 1.027x; bitwise identical; memory geomean 1.001, 0 flags |
| – | WP-02 | DSG quadrature: per-delta-tensor-grid trie work at high d | accepted (2026-10-29) | measured: quad/dsg 26.14 → 17.91 s (1.46x, −8.23 s); b1 d20 5.34x, b1 d15 3.14x, b0 1.01–1.05x; memory b1 d20 328 → 217 MiB, d15 233 → 152 MiB, 6 b0 `MEM+` (+1.9…+6.4 MiB), geomean 0.981 |
| – | RP-2 | Re-profiling after WP-20/WP-02 (+ cumulative memory, WP-21/WP-22 sizing) | accepted (2026-10-29) | measured: baseline → rp-2 e2e 70.03 → 43.65 s (1.604x; d ≥ 7 1.61x), 0 SLOWER; memory geomean 1.017, 8 `MEM+` (sg d2 WP-01 scratch, 6 dsg b0 WP-02 slots), 2 `MEM−` (dsg b1 d15/d20) |
| – | WP-22 | Tensor grids of a sparse grid as struct of arrays (owner's idea) | dropped (2026-10-29): merged into WP-18 (RP-2) | – |
| – | WP-03 | Downwards closure of MI sets (MIVecSGGenInstr) | accepted (2026-10-29) | measured: mivec 6.32 → 1.24 s (5.08x, −5.08 s); d10 3.87x, d15 71x, d20 531x; generation d10/d15/d20 ≤ 7.5 ms; same closure and order; memory geomean 0.992, 0 flags |
| – | WP-12 | Toolchain re-measurement after WP-02/WP-03 (optional, from WP-11) | dropped (owner 2026-10-29): Clang's lead (closure) is gone with WP-03 | – |
| – | WP-23 | Cross-library calls into `libsgppbase` (`base::DataVector`): inventory, share, upper bound (owner's question; measurement) | rejected (owner 2026-10-29): NO-GAIN | measured: base share ≤ 0.09 % at d ≥ 7, no base call per point; inline-ctor upper bound of (b)/(c) e2e 38.42 → 38.46 s (0.999x), memory 0.998; variant without base's `operator new` replacement 0.982x (false sharing), memory 0.952 / 16 `MEM−` → WP-32 / WP-33 |
| – | WP-24 | Vector-valued source functions: exploration (owner's request) | accepted (owner 2026-10-30): design T, round-off tolerance, WP-29 after RP-3 / before WP-04; comparison benchmark `perf_vector_proto.hpp` kept | measured: design T scalar cost ≈ 0 (production prototype e2e 1.009x, 0 SLOWER, memory 1.002); one path +28…48 % SG; vector gain at m = 32: SG 1.33–2.56x, DSG 1.89–2.77x, interp 1.27–2.08x |
| – | WP-25 | `SourceFunc` caching: design exploration (policies, memory limit, disk tier, libraries, base module) (owner's request) | accepted (owner 2026-10-30): design W, benchmarks `perf_cache_proto.hpp` / `perf_cache_counts.cpp` + pinning test kept; order WP-26 → WP-28 → WP-27 after WP-29 | measured: W costs 0 (plain `SourceFunc` unchanged); run-time branch 0.987x (15/38 SLOWER); break-even SG 120–310 ns (1 t) / 270–630 ns (16 t); Python warm 1925–2502x at 16 t; DSG gain bound 1.00 |
| – | RP-3 | Re-profiling after WP-03 (+ cumulative memory; re-rank with the WP-23–WP-25 results, rank WP-32 / WP-33) | accepted (2026-10-30) | measured: baseline → rp-3 e2e 69.92 → 38.45 s (1.818x; d ≥ 7 1.87x), 0 SLOWER; since RP-2 1.135x (all mivec 5.05x); memory geomean 1.014, 8 `MEM+` / 3 `MEM−`; shares unchanged, estimates confirmed |
| – | WP-10 | Do not link Armadillo when Eigen provides the FFT (from D-3) | dropped (owner 2026-10-30, on RP-3's data) | measured (RP-3): judged warm suite nil; cold first operator call +63…+130 ms per process, floor +1…4.5 MiB → not worth the build change |
| – | WP-29a | Vector-valued, design T (a): `VectorSourceFunc`, value types, SG quadrature + mivec | accepted (owner 2026-10-30; incl. the owner's file restructuring) | measured: scalar `^quad/sg/\|^mivec/` 10.482 → 10.457 s (1.002x, 0 SLOWER), memory geomean 1.002, refcheck OK; vector vs. m scalar runs at m = 32: d10 2.68x, b1 d20 2.48x, d2 L16 1.29x; m = 1 0.66–0.93x |
| – | WP-29b | Vector-valued, design T (b): DSG quadrature | accepted (owner 2026-10-31) | measured: scalar `^quad/dsg/` 17.748 → 17.738 s (1.001x), memory 0.999, refcheck OK; vector at m = 32: b0 d10 2.96x, b1 d20 1.96x (incl. sub-tries 3.18x), bitwise; m = 1 0.93–0.96x |
| – | WP-29c | Vector-valued, design T (c): global + linear interpolation (+ owner's refactor into `tools::`) | accepted (owner 2026-10-31) | measured: scalar `^interp/\|^interplin/` 10.258 → 10.263 s (0.999x, 0 SLOWER), memory 1.004, refcheck OK; vector at m = 32: interp 1.25–2.12x, interplin 1.21–1.59x; m = 1 0.82–1.01x |
| – | WP-29d | Vector-valued, design T (d): Python bindings (+ WP-29c refactor leftovers) | accepted (owner 2026-10-31) | measured: C++ `.text` byte-identical (e2e `^interp/\|^interplin/` 0.995x = A/A), memory 1.001, refcheck OK; Python vector vs. m scalar runs at m = 32: 2.0–2.5x (1 t) / 24–31x (16 t); m = 1 0.68–0.76x (1 t) |
| – | WP-26 | Caching: wrapper W, in-memory table, none / always, soft limit, end-of-operator hook, unified domain mapping, `pysgpp.CachedSourceFunc` | accepted (owner 2026-11-01; incl. the owner's refactoring: virtual `finishOperatorCall()`, `dependencies_defines.hpp`) | measured: judged e2e 38.379 → 38.348 s (1.001x), memory 1.002, 0 MEM±, refcheck OK; virtual hook: `micro/quad/process_all_tgs/equi/b1/d20/L4` 0.981 (→ WP-17); 1 µs function SG quad always 1.50–3.81x (1 t), warm 6.6–14.8x; Python warm 1309–2505x (16 t) |
| – | WP-28 | Caching: disk tier (LMDB; `CachePolicy` MemoryOnly / TemporaryStorage / PersistentStorage) | accepted (owner 2026-11-02, ef1e4aaf4; incl. the owner's refactoring 1e279c1d0 + the re-check's 4 fixes) | measured: judged e2e 1.000x (re-check 1.002x, refactoring alone 0.999x), memory 1.004, refcheck OK; persistent warm (1 µs fn) cc d5 9.0x / 1.6x (1 / 16 t), d20 16 t 0.44x (serial load) |
| – | WP-40 | Caching: library-free public headers (forward declarations) + caching leftovers + micro-suite compaction (cache / vec prototypes) (from the WP-28 re-check) | accepted (owner 2026-11-02) | measured: judged e2e 38.382 → 38.466 s (0.998x, 114 noise), memory 1.005, 0 MEM±, refcheck OK; umbrella closure 685 → 385 headers, header check 3 / 3 in 4 configurations; micro 827 → 305 cases, `perf_micro` build 27.0 → 17.7 s |
| – | WP-27 | Caching: adaptive policy (`CachePolicy::Adaptive`: None / MemoryOnly / TemporaryStorage; in-call windows, probes) | accepted (owner 2026-11-03, 5a1229aab; all decisions in-session) | measured: judged e2e 38.316 → 38.335 s (0.999x), memory 1.003, 0 MEM±, refcheck OK; cost-0 fn 0.57–0.86x of plain vs. "always" 0.07–0.30x; 1 µs fn 0.91–1.03x of "always" |
| – | WP-04 | DSG quadrature: row loop (b0) (+ TrieNode 24 → 16 B, from WP-02) | rejected (owner 2026-11-03: complexity vs. gain; checkpoint b15c3fccd, patches in `results/WP-04/`) | measured: quad/dsg 17.758 → 16.969 s (1.047x), memory 1.004, 0 MEM±, refcheck OK (bitwise); TrieNode 16 B b0 0.982x, −3 MiB |
| – | WP-17 | Batched source-function evaluation (from D-4; proposal for the owner) | rejected (owner 2026-11-04: NO-GAIN, option a) | measured: judged e2e 38.316 → 39.931 s (0.960x, 29/38 SLOWER, 0 FASTER), memory 1.003 (1 MEM−), refcheck OK (60/72 quadrature outputs non-bitwise); Python per-point 16 t 25.1 → 0.88 µs (28x), NumPy batch 0.18 µs/point, warm cache 1.12–1.29x |
| – | WP-36 | Interpolation operators: exploration after WP-29c (owner's request) | accepted (2026-11-11; benchmarks kept) | measured levers (16 t): interp dedup per call 3.45 s, corner loop 1.01 s, global kernel 0.64 s, generic weights 0.42 s, interplin dedup ≈ 2.3–3.0 s (est.); multi-point 0 judged |
| – | WP-08 | Linear interpolation: corner loop (+ WP-46 cross-TG corner dedup prototyped and measured) | accepted (2026-11-11; dedup → WP-47, owner option (c)) | measured: interplin 4.525 → 3.506 s (−1.02 s; d10 1.334x, d8 1.267x, d5 1.251x, d2 noise), memory geomean 1.009, 0 MEM±, refcheck OK, per-TG bitwise |
| – | WP-47 | `DeltasSparseGrid` linear interpolation operator: each distinct corner once per call (from WP-08 / WP-46; owner option (c)) + judged-suite cases `interplin/dsg/...` | accepted (2026-11-12; owner applies the judged-case patch + rehash) | measured: judged 1.005x (`^interplin/`, 8 rounds), memory 1.001, refcheck OK (104/104; drafted 120/120); DSG vs. `SparseGrid` operator (16 t): d10 4.56x, d8 3.28x, d5 1.98x, d2 0.60x; evaluations ÷ 8.30 / 6.97 / 6.73 / 1.94; new cases +1.2 s per suite pass |
| – | WP-45 | `DeltasSparseGrid` global interpolation operator (global weights through the DSG quadrature's row loop; new public virtual `InterpolationMethod::basisValues`) + judged-suite cases `interp/dsg/...` | accepted (2026-11-12; owner applies the judged-case patch + rehash) | measured: judged e2e 1.001x (`^(interp\|interplin\|quad/dsg)/`), memory 0.999, 0 MEM±, refcheck OK (120/120; drafted 132/132, bitwise 1 t = 16 t); DSG vs. `SparseGrid` operator (16 t): cc d10 5.05x, d7 8.48x, d5 8.38x, d3 5.71x, d2 3.40x, equi d3 7.77x; placement `interp/sg/cheb1/b0/d5` 0.980x (→ WP-07); new cases +0.82 s per suite pass |
| – | WP-50 | Python bindings for `DeltasSparseGrid` + its operators (quadrature, `interpolateLinear`, WP-45 `interpolate`; scalar + vector) (owner 2026-11-12) | accepted (2026-11-12, 266193bc6) | measured: Python DSG vs. SG 1 t 4.2–7.0x, 16 t 2.2–5.8x; C++ `.text` byte-identical, e2e A/A 1.002x / 0.998x, memory 1.001, refcheck OK |
| – | WP-06 | Global interpolation: per-TG kernel of the `SparseGrid` operator (1D basis values + quadrature row loop) | accepted (2026-11-13) | measured: `^interp/sg/` 5.671 → 4.205 s (1.35x, −1.47 s; d ≥ 7 −0.63 s); cc d10 1.230x, d7 1.241x, d5 1.280x; cheb1 d5 2.96x, cheb1 d3 5.33x, equi d3 4.30x; memory geomean 0.975 (cc d10 24.3 → 12.1 MiB; cc d2 +0.9 MiB); refcheck WARN (known equi d2 case) |
| – | WP-52 | Shared weighted-sum kernels: operator-neutral names / place for the SG + DSG kernels used by quadrature and global interpolation (owner 2026-11-13; refactoring) | accepted (2026-11-13) | measured: e2e `^(quad/\|interp/)` 0.999x (`interp/sg/cc/b0/d10/L2/p8` 0.990x, placement: `sumOverRows` at line offset 48, op-cache misses +20 %), memory 0.998, refcheck identical (known WARN), 1 t output byte-identical |
| – | RP-4 | Re-profiling after WP-08 / WP-06 (+ cumulative memory; size the new `interp/dsg`, `interplin/dsg` groups; re-rank; `sumOverRows` alignment check) | accepted (2026-11-13) | measured: baseline → rp-4 e2e 69.89 → 36.16 s (1.933x; d ≥ 7 1.97x; since rp-3 1.063x), 0 SLOWER; full suite incl. DSG interpolation 38.17 s; memory geomean 1.014; interp/sg + interplin/sg at the integrand floor; `sumOverRows` alignment 0.994x → no WP; benchmark-binary placement ±2–6 % on `exp` → WP-53 |
| – | WP-53 | Benchmark integrands: pin their code placement (`perf_problems.hpp`, protected → patch) + baseline re-measurement (from RP-4; owner 2026-11-13) | dropped (owner 2026-11-13, option A: partial fix — start offset only, library-side placement ±3–4 % stays — at the cost of a long session, protected-file churn and a re-anchored baseline) | – (caveat + hybrid-snapshot check instead: PLAN header "Code placement") |
| – | WP-18 | Tensor-grid storage: `NodeTable`s (unit + domain, one row per (dim, level)) + struct of arrays + views / explicit domain / unit accessors (from D-5 and WP-22; memory; proposal) | accepted (2026-11-15, 14cf31e23) | measured: e2e 38.519 → 38.338 s (1.005x); memory geomean **0.810** (27 MEM−: sg equi d2 L20 620 → 346 MiB, sg cc d2 1066 → 873, dsg b1 d20 218 → 83, d15 153 → 52); generation d20 dsg 61.0 → 11.5 ms, sg b1 d20 19.5 → 8.6 ms (sg equi d2 L20 30.5 → 36.5 ms); refcheck = before; protected `perf_e2e.cpp` / `perf_reference.cpp` patched by the owner |
| – | WP-05 | SG quadrature at low d: shared, lazily filled 1D weight table (`misc::QuadWeightTable`, one row per unit-table row, `std::call_once`), CC rule writes in place with fewer FFT temporaries, no per-thread `weights1D` | accepted (2026-11-15, 3261399ec) | measured: `quad/sg/cc-uq/b0/d2/L20` 1.237 s → 777 ms (1.555x, −460 ms), cc d3 L14 1.113x; e2e 38.028 → 37.660 s (1.010x); memory geomean 0.938 (5 MEM−: sg cc d2 L20 862 → 310 MiB, equi d2 342 → 110, cc d3 34 → 17); refcheck = before; `quad/dsg/cc-uq/b0/d10/L7` 0.978 (placement: same instructions, op-cache misses 11x → RP-5) |
| – | RP-5 | Re-profiling after WP-18 / WP-05 (+ cumulative memory; critical path of sg cc d2; DSG cc d10 placement check; re-rank) | accepted (2026-11-15) | measured: baseline → rp-5 e2e 69.93 → 35.45 s (**1.973x**; d ≥ 7 1.97x; since rp-4 1.017x), 0 SLOWER; suite 48 cases 37.44 s; quad/sg 2.59x, quad/dsg 1.50x (47.6 % of the suite; b0 d7/d10 15.0 s, row loop 5.72 s), interp/sg 1.56x, interplin/sg 1.43x, mivec 7.33x; memory geomean **0.724** (26 MEM−); WP-05 dsg cc d10 placement loss gone (1.001x); WP-19 merged into WP-56; new WP-58 |
| – | WP-19 | SG quadrature: load balancing at low d (RP-1 NEW-C) | dropped (2026-11-15): merged into WP-56 (RP-5) | – |
| – | WP-56 | SG quadrature: CC weights off the critical path — real FFT of length m (owner: option (a)), eager weight table (`computeAllRows`, dynamic, largest row first), TG loop guided → dynamic; slabs (WP-19) measured, dropped by the owner (from WP-05; + WP-19) | accepted (2026-11-15; 14c1e3d16) | measured: `quad/sg/cc-uq/b0/d2/L20` 792 → 438 ms (1.84x), equi b1 d10 L7 1.22x, mivec cc d10 1.32x; `^(quad\|mivec)/` 27.79 → 27.24 s (−551 ms); equi d5 L10 0.981 (+3 ms, unexplained); memory geomean 0.981 (cc d2 L20 323 → 195 MiB); refcheck WARN (known); CC weights |Δ| ≤ 4.2e-22 (re-pinned hashes) |
| – | WP-62 | Dimension-adaptive refinement: exploration + implementation plan (owner's request 2026-11-17; few restrictions; Fable 5.2, autonomous) | accepted (2026-11-17, 0c5071770) | decision data: approaches incl. dimension buffering, measured prototypes, plan + WP split |
| – | WP-49 | DSG linear interpolation: global slot weights by sum factorization over the closure fibers (marking derived from the weight pass, thread-count-independent chunked sum) + small-call gate 256 → 640 visits (from WP-47) | accepted (2026-11-17, 59f2899e4; DSG `grid_storage_pinning` hashes re-pinned, owner) | measured: `interplin/dsg` d10 430 → 272 ms (1.58x), d8 1.54x, d5 1.50x, d2 1.13x; `^interplin/` 4.670 → 4.307 s (−0.363 s); memory geomean 0.995 (d10 MEM+ 15.3 → 15.9 MiB, d8 MEM− 12.8 → 12.3); refcheck WARN (known); evaluation set unchanged |
| – | WP-76 | Judged suite: cases with expensive source functions — plan with open decisions → owner decides in-session → implementation (protected files: patch, owner applies + rehashes) (owner 2026-11-17; benchmark / measurement) | accepted (2026-11-17; commit pending; owner applied the patch + `noise-expensive.json` into `baseline/noise_e2e.json`) | measured: new group `expensive/` (D3: own sum line, ranking unchanged): 21 judged cases 17.77 s + 4 cached (not ranked) 1.05 s per pass (suite 36.65 → ≈ 55.5 s); 8-round A/A within noise; refcheck 145 OK + known WARN (reference 132 → 146); old cases A/A 1.008x (binary placement), memory 1.011; no baseline values (D4: history baseline / RP-1…5 / HEAD: 17 common cases 73.97 → 16.60 s, all from WP-03 generation; evaluation-bound operators ±1 %) |
| – | WP-73 | Cross-call operator data cache: clear / read-only view on `SparseGridBase`, per-operator flags (`useCrossCallOperatorDataCache` + operator-specific options, defaults per operator) (owner 2026-11-17; feature / API) | accepted (2026-11-18; concurrency variant (a); owner: DSG quadrature default on → WP-82) | judged 0.999x, `expensive/` 1.001x, memory 1.005; repeated calls (flag on, 16 t): SG quad cc d2 L20 1.19x, DSG quad 1.03–1.15x; DSG `interplin` parallel-region bug fixed |
| – | WP-82 | DSG quadrature: cross-call cache on by default via the new `DeltasSparseGridQuadratureOptions` (`QuadratureOptions` = `SparseGrid` only) (owner 2026-11-18; behavior / API change agreed) | accepted (2026-11-18; large-index retention: owner option (a), keep as documented) | measured: judged 1.000x, `expensive/` 0.999x, memory 1.004 (0 flags); repeated DSG quad calls 16 t 1.04–1.31x (equi d3 L14 1.311x, b1 d15 L5 1.308x, cc d5 L10 1.043x); retained index 0.9–17.8 MiB on e2e grids, cc d2 L20 64 MiB |
| – | RP-6 | Re-profiling after WP-56 / WP-49 (+ WP-73 / WP-82 state; cumulative memory; SG interp basis-value share; first profile of the `expensive/` group; re-rank) | accepted (2026-11-18) | measured: baseline → rp-6 (38 cases) 69.89 → 34.70 s (**2.014x**; d ≥ 7 1.99x), 0 SLOWER; suite (48) 36.33 s, rp-5 → rp-6 1.031x (≈ 0.30 s benchmark binary, 0.81 s WP-56 + WP-49); `expensive/` 17.77 s (0.999x); memory geomean **0.716**; new lever: largest-first TG order (→ WP-77) |
| – | WP-79 | Textbook operator variants: naive per-TG CT for `quadrature`, `interpolate`, `interpolateLinear` on `SparseGrid` (standard 1D / tensor-product solvers, no optimizations; no DSG variants; scalar / vector decided in-session, one core per operator; helpers in the operator's `.cpp`; naming decided in-session; C++ + Python) (owner 2026-11-17; feature / API) | accepted (2026-11-21; commit pending) | measured: judged 1.002x, `expensive/` 0.999x, memory 1.008 (0 flags); textbook / optimized 1 t 1.13–1.47x |
| – | WP-83 | SG quadrature with cheb1 nodes: `std::terminate` fix (1D rules validated / created before the OpenMP region) + new quadrature rule for cheb1 nodes (owner 2026-11-21; bug fix + feature) | accepted (2026-11-22; commit pending; incl. the owner's rework) | measured: judged 0.996x (noise), `expensive/` 0.999x, memory 1.003 (0 flags); existing results bitwise; cheb1 rule ≈ 4.8x CC at equal n |
| – | WP-80 | Grid-evaluation operator: `f` once per distinct grid point of a `SparseGrid` / `DeltasSparseGrid` (cache warm-up, testing; any source function; name, result form, dedup mechanism decided in-session; C++ + Python) (owner 2026-11-17; feature / API) | ready · unranked (owner places it) | none judged; warm-up avoids the SG operators' duplicate first-call evaluations |
| – | WP-81 | Explanation / visualization foundations: exploration — information helpers, string representations (console / Jupyter), plots (TGs, SGs, TG tableaus with CT coefficients, source functions and operator results on TGs / SGs); requirements worked out with the owner in-session → plan + implementation WPs (owner 2026-11-17) | ready · unranked (owner places it) | none (exploration; no library change) |
| – | WP-84 | Quadrature rules for grids without boundary nodes (levels below an offset ≥ 2): equi / CC override `getQuadRule(n, includeBoundary)` with rules consistent with ∫ of the interpolant on inner-only nodes (from WP-83; owner 2026-11-22; functional change agreed) | accepted (2026-12-04; fda7bfde9; functional) | measured: judged 1.000x, `expensive/` 1.000x, memory 1.000 (0 flags); b0 / b1 bitwise; cold CC inner rows 7–14x (O(p²) FFT lengths avoided); closed `cc_weights/n33` 0.978 (+20 ns, placement) |
| – | WP-112 | FFT machinery: Bluestein for the closed CC rule at FFT lengths with a large prime factor + review of all FFT / Chebyshev-weight code for simplifications (from WP-84; owner 2026-12-04) | ready · unranked (owner places it) | none judged (doubling: n − 1 = 2^{ℓ+1}); linear growth / custom counts: O(p²) → O(m log m) (WP-84: inner CC n = 262143 150 s before Fejér-2) |
| – | WP-113 | Complete-SG generation (`populateMIVec`) inside a caller's OpenMP parallel region: partitions mapped to thread IDs → silently wrong MI set; worksharing fix + audit of thread-ID partitioning (from WP-85; bug) | accepted (2026-12-04; 6390d5ca9; bug fix) | measured: grid inside a caller's region now correct (d6 L12 was wrong); elsewhere bitwise (1 / 16 t); judged 1.002x, memory 1.004 (0 flags) |
| – | WP-114 | Complete-SG generation: parallel MI population threshold too low (`CSG_MIN_MI_FOR_CONCURRENCY = 1000`; d6 L12 1.0 ms at 1 t vs. 2.5 ms at 16 t; d20 L6 45 → 42 ms) → retune or drop the parallel population (from WP-113) | dropped (master 2026-12-13: merged into WP-128, thresholds review; was on hold, owner 12-01) | ms per generation; dropping it also removes the unwrapped region (hygiene T) |
| – | WP-115 | Parallel construction of `misc::DSGQuadIndex` (serial 105 ms at d = 100 / 22k MIs; rebuilt after every DSG refine call) (from WP-103) | **merged into WP-109** (owner 2026-12-15, after RP-7: refined sets 0.4 / 20 / 65 ms at d10 / d50 / d100) | ≤ ≈ 65–100 ms per DSG refine call / first DSG quadrature at d = 100; judged suite: measure first |
| – | WP-116 | Tensor-grid ordering: exploration + planning with the owner — storage order vs. the separate largest-first processing order (WP-77); all uses of the order (owner 2026-12-05) | accepted (2026-12-05; commit pending; design) · owner-placed | design: canonical largest-first storage order sorted on every assignment (≥ total/4096 points by count, sum-lex tail) → WP-117; prototype `exfs` 0.993–1.003 on 22 cases; −8 B/TG |
| – | WP-117 | Canonical largest-first TG storage order: grids sort their TGs on every assignment (≥ total/4096 points first by count, the rest sum-lex); drop the processing index + size classes + DSG interp `tgsBySize_`; drop `partitionForExtensiveSG`; `operator==` as a sequence comparison; document the order contract (from WP-116) | accepted (2026-12-08; a1b4b3138) · owner-placed | measured: suite 0.999x, `expensive/` 0.999x, −8 B/TG (1 MEM−); generation micro DSG d20 L6 0.80x (1 t) / 0.91x (16 t), small grids +10…120 µs, shuffled assignment 5.6 → 38.4 ms; follow-ups not planned (owner 12-08) |
| – | WP-105 | Refinement R2: engine core + `SparseGrid::refine` (state per call, GG + bulk marking, sparse keys + Zobrist hash, `MISet` incremental coefficients, `MIRecordMap`; tolerance (i) only) | accepted (2026-12-09; 381e0c597) · owner-placed; owner: internals need simplification → WP-118 / 119 | feature: judged code bitwise, e2e 1.001x, memory 0.993 (0 flags); bookkeeping 1.6–2.1 µs per MI (d = 10 … 100) |
| – | WP-118 | Downwards-closure type (`MIDownwardsClosure`) + simplification review of the refinement internals: exploration + design with the owner (from WP-105; owner 2026-12-09) | accepted (2026-12-09; 38f4bbb0d; design) · owner-placed | design (`results/WP-118/plan.md`): `MIDownwardsClosure` + coefficient subclass with strategies (virtual insert), grids store it (V1) → WP-119 … 122; prototype engine 1.02–1.26x (d = 2 … 100), refine adding nothing d100 32 → 10 ms (default allocator), batch CT coefficients 1.7–4.7x vs. `computeCTCoeffs` (1 t) |
| – | WP-119 | Closure types (`MIDownwardsClosure` + coefficient subclass + regular strategy) + refinement engine on them, S1–S9 (no judged code) (from WP-118) | accepted (2026-12-09; ac20f488b; refactoring) · owner-placed | engine 1.08–1.11x tuned (1.17–1.63x default allocator), refine bitwise; refine adding nothing 0.70–0.91x (→ WP-120); insert 1.5–3x slower (→ WP-122); code lines 1 423 → 1 449 (−600 missed); e2e 0.999x |
| – | WP-120 | Grids store the closure (V1: non-zero TGs as prefix, c = 0 MIs after it; unified storage in `SparseGridBase`); generation through the strategy; in-place `SparseGrid::refine` (from WP-118) | accepted (2026-12-10; b460559e9; refactoring / API) · owner-placed | measured: realistic refine calls 1.30 / 1.45 / 1.57x default (1.30 / 1.32 / 1.38x tuned, d10 / 50 / 100); MIVec generation 1.42–2.50x; suite 1.011x (−387 ms), `expensive/` 1.000x, memory 1.002; complete-grid generation 0.92–0.95x (→ WP-121); mivec/sg b1 d15 / d20 0.19 / 0.09x = OpenBLAS window (→ WP-123) |
| – | WP-121 | Code-base cleanup around `MIDownwardsClosure` (grids, generation, MI utilities, operators' TG access, bindings) (from WP-118; owner 2026-12-09) | accepted (2026-12-12; 94aae41d2; refactoring; MI-vector cost: owner option (c)) · owner-placed | measured: src −1 719 lines; results bitwise; suite 0.989x (DSG quad operator placement, equal instructions), `expensive/` 1.000x, memory 0.997 (7 MEM−); complete-grid generation 1.04–1.66x; MI-vector setup + generation +0.1–2.2 ms; `refine_steps10` 0.94–0.99x (→ WP-122); tests debug 265 → 177 s, normal 83 → 48 s |
| – | WP-122 | Final cleanup review of the complete refinement code on the final state (before R3 / R4 freeze) (from WP-118; owner 2026-12-09) | accepted (2026-12-13; 5ed9fbc80; refactoring; owner in-session: context = plain struct, `preparationSeconds`, v8 = no point counts in the grid) · owner-placed | measured: src −78 lines net; results bitwise; e2e `^(quad/sg\|mivec)/` 1.008x (noise), memory 1.006 (0 flags); refinement micro 0.98–1.04x; nodes once per refine call; dropped v6 (grid keeps point counts): refine 1.07–1.10x, but DSG generation 16 t 0.76–0.81x, 4 MEM+ |
| – | WP-123 | OpenBLAS thread pool vs. combigrid's OpenMP regions: exploration (why some regions fall into its busy-wait window, who needs Armadillo / OpenBLAS, options with numbers; revisits WP-10 / D-3 on new evidence) (from WP-120; owner 2026-12-10) | ready · **unranked** (owner 2026-12-11: leave unranked) | judged mivec/sg b1 d15 / d20 5–11x in affected processes (intermittent); first-call latency +63…+130 ms per process (RP-3); user-facing short programs / Python scripts |
| – | WP-124 | Pre-cleanup: the owner's biggest clean-up points (stated in-session), before WP-121 / 122 (owner 2026-12-10) | accepted (2026-12-11; 7b8be9c95; refactoring; owner point 1: generation builds the closure) · owner-placed | measured: results bitwise; suite 1.000x, `expensive/` 1.000x, memory 1.002 (0 flags); src +291 −398; `ct_coeffs_batch` d50 / d100 0.98x (lvalue closing ctor, no judged user) |
| – | WP-125 | Pre-cleanup 2: the owner's further clean-up points (stated in-session, as WP-124), before WP-121 / 122 (owner 2026-12-11) | accepted (2026-12-11; 6ad876c88; refactoring; owner point 2: one closure-update path, `SGNodeHandler::update`, coefficients in the closure, `DimAdaptRefEngine` finished) · owner-placed | measured: results bitwise; suite 1.000x, `expensive/` 1.000x, memory 1.003 (0 flags); `refine_steps10` tuned 0.998 / 1.009 / 1.016x; single `refine` / `engine` calls tuned 0.97–0.98x (+≈ 100 instructions per insert → WP-122) |
| – | WP-127 | Refinement steps: merge the new MIs into the canonical order instead of a full re-sort after every step (+ WP-121 options (a) / (b) as owner decisions) (owner 2026-12-13; from WP-122 / WP-117) | accepted (2026-12-15; commit pending; optimization; owner: option (b) kept as the index order, (a) skipped) · owner-placed | measured: `refine/` 1.094 → 1.020 s (1.072x; 8 rounds 1.088x), grid `update` 1.58–1.83x, micro `refine_steps10` d50 / d100 1.30x; MI-vector generation 1.06–1.18x; suite 1.001x; memory 0.999 (1 MEM−); generation micro 0.96–0.98x, shuffled DSG assignment 0.91–0.96x; bitwise |
| – | RP-7 | Re-profiling after WP-77 / WP-127 (rule 7; + cumulative memory; first cumulative view and profiles of the `refine/` groups; re-size the refinement and caching WPs; re-rank) | accepted (2026-12-15; commit pending; re-profiling) | measured: baseline → rp-7 69.76 → 34.79 s (2.005x), memory 0.720; suite 36.38 s (0.999x vs. rp-6: WP-77 −0.38 s cancelled by a DSG row-loop placement flip +0.42 s); `expensive/` 1.131x; `refine/` 1.077x |
| – | WP-128 | Review of all parallelism thresholds of the module: per threshold (1) needed, or drop the parallel path to simplify code; (2) value well chosen (owner 2026-12-13; from WP-106; absorbs WP-114) | **accepted** (owner 2026-12-17; exploration + implementation, in-session decisions D1–D7) | **result: `refine/ expensive` 1.635 → 0.803 s (2.03x; c100us 3.28x / 5.10x), `refine/` 1.026x, suite / `expensive/` 1.001x, bitwise, memory 0.989 (16 MEM−, 2 MEM+ ≤ +0.7 MiB), src −79 lines; small-grid generation 1.3–1.85x at 4 / 16 t**; planned: refinement batches 1.1–1.33x (cheap / 1 µs) and 3.3–5.5x (100 µs); complete-SG population 1–2 ms (WP-114) |
| – | WP-126 | Pre-cleanup 3: the owner's further clean-up points (stated in-session, as WP-124 / 125), before WP-122 (owner 2026-12-12) | accepted (2026-12-12; d5c75b9a5; refactoring; owner point 3: `MIVec` = list, `MIDownwardsClosure` = set) · owner-placed | measured: src −991 lines; results bitwise; suite 1.000x, `expensive/` 1.000x, memory 1.007 (2 MEM+ ≈ +0.6 MiB, level sums); complete-grid generation micro 1.15–1.22x (d15 / d20); `dsg_assign_shuffled` 0.96x tuned; refinement 0.975–1.015x tuned |
| – | WP-59 | Global interpolation: TG loop `schedule(guided)` → `schedule(dynamic)` (from WP-56) | dropped (2026-11-18): merged into WP-77 (RP-6) | RP-6 model: plain guided → dynamic loses on interp/sg (d10 L2 0.934 → 0.830, d2 0.595 → 0.706); interp order + SG interplin schedule → WP-77 |
| – | WP-75 | Strict aliasing: `char` / `uint8_t` stores in hot loops → `bool` (from WP-49) | dropped (2026-11-18): RP-6 found no candidates (`DSGLinInterpIndex` byte arrays are written only at index build) | – |
| – | WP-61 | SG quadrature: bitwise thread-count-independent results (per-TG results in a TG-indexed buffer, compensated combination in TG order: `tools::numerics::CompensatedSum` / `compensatedDotProduct(s)`) (from WP-56; owner 2026-11-15: low; compensated sum owner 11-23; incl. the owner's rework 11-24) | accepted (2026-11-24; 1b8e1495f) | measured: judged 0.998x (rework 1.000x), `expensive/` 0.998x, memory 0.999 (0 flags); SG quad / mivec bitwise 1 = 2 = 3 = 16 t; combination round-off ≈ 1 ulp (b1 d15 L6 16 t error 3.5–5.0e-9 → 2.0e-10); 116 / 432 pinned 1 t values changed ≤ 15 ulp |
| – | WP-48 | Operator drivers: ordered compensated CT combination (TG-indexed per-TG values + `tools::numerics` compensated sums, as WP-61) in DSG quadrature, SG `interpolate`, SG `interpolateLinear` (scalar + vector) + small-call gate (from WP-08 / WP-61; extension agreed by the owner 2026-11-24) | accepted (2026-11-24; functional; 4523e028b) | measured: all operators bitwise 1 = 2 = 3 = 16 t (0 of 146 reference cases vary, before 53); judged 36.347 → 36.343 s (1.000x; interplin/sg d2 L16 1.117x), `expensive/` 1.000x, memory 1.003 (0 flags); gate refuted (static schedule L2 locality), thread-local TG buffer dropped |
| – | WP-77 | TG-loop load balance: largest-first TG order (cost ∝ TG points) in SG quadrature / mivec, DSG quadrature (delta TGs), SG global interpolation + SG `interplin` TG loop static → chunked dynamic; optional second variant: split TGs above the balanced share (owner 2026-11-18) (from WP-76 / RP-6; absorbs WP-59 and WP-51's order part) | accepted (2026-11-25; c997a57e1; split variant dropped by the owner; SG interplin dynamic: owner in-session) | measured: suite 36.326 → 35.935 s (1.011x), `expensive/` 17.751 → 15.894 s (1.117x; mivec/sg d15 c100us 1.38x, mivec/dsg 1.60x), interp/sg cc d2 L12 1.49x; bitwise unchanged 1/2/3/16 t; memory geomean 1.005 (3 MEM+ / 2 MEM−); cached SG quad c100us 0.927 (→ WP-87); generation DSG d20 L6 +2.9 ms |
| – | WP-74 | DSG linear interpolation: fused last transform (−1 of d + 1 barriers) + vectorized fiber transform (d ≥ 8) + evaluation chunks by reached slots / 1–4 leaves (from WP-49 / RP-6) | on hold (owner 12-01: only if it simplifies code or gains significantly; expected gains too low for more complex code) | RP-6: ≈ 0.05–0.08 s on the suite (barrier ≈ 14 ms, transform ≈ 30 ms, chunks ≈ 0.03 s); `expensive/interplin/dsg` d5 0.345 → ≈ 0.19 s |
| – | WP-21 | DSG b1: slack break in the projection DFS + sub-trie reuse per single-node-dimension set (from WP-02) | on hold (owner 12-01; re-confirmed 12-18 after RP-8: revive when it reduces code complexity, enables other simplifications or gains significantly) | RP-6: 0.1–0.15 s (builder 0.241 s: d20 0.143, d15 0.098 s); optional serial preparation ≤ 0.03–0.05 s, −8 MB at b1 d20; RP-8: ≈ 0.2 s suite + 55 % of the first quadrature on refined d100 DSGs |
| – | WP-51 | DSG row loop at low d: split the rows of large delta TGs across threads (order part → WP-77) (from WP-45) | **on hold** (owner 12-01: small optimizations only if they simplify code or gain significantly; was: ready (low; measure first)) | RP-6: ≤ 0.04 s (dsg d3 libgomp 23 %, interp/dsg cc d2 39 %); WP-77 accepted → re-measure first |
| – | WP-57 | Per-thread scratch without zero fill of the max TG size: `DeltaWeightedSumScratch::rowWeights` (one row length used), `GlobalInterpScratch::basisValues` (from WP-05) | **on hold** (owner 12-01: small optimizations only if they simplify code or gain significantly; was: ready (low; memory)) | judged ≈ 0 (suite DSG d ≥ 3: ≤ 1–2 MiB/thread); 16 MiB/thread at DSG d2 L20; SG interp d2 page faults; RP-5: dsg b0 d3 L16 `DeltaWeightedSumScratch` 8.4 of 22 MB heap → ≈ −19 % RSS (judged memory target) |
| – | WP-60 | DSG quadrature: share 1D weight rows via the unit node table (parallel shared weight table as WP-56) (from WP-56) | **dropped** (2026-12-21: absorbed by WP-139b1, each distinct row computed once; the rest (gather per (dim, level) into delta order) < 0.02 s, below the on-hold bar) | ≤ 0.02 s judged (a few ms at dsg cc d5 L12) |
| – | WP-58 | Domain node table shares the unit table's rows on [0, 1] (from RP-5; memory) | dropped (2026-11-28): merged into WP-92 (WP-90 plan) | WP-92 expects −32 MiB on both sg d2 L20 cases |
| 1 | WP-09 | Multi-point interpolation API (proposal; owner 2026-11-11: acceptance depends on gains and complexity) | ready (proposal) | judged 0; new-API callers cc 6.3–10.6x (+ dedup 7.6–12.9x), generic 19.5–58.8x with WP-07 |
| – | WP-31 | MI-set: `isMIVecDownwardsClosed` in O(n·d) (from WP-03; dead helpers → code-hygiene backlog) | dropped (2026-12-09): merged into **WP-121** (its MI-utility scope covers `isMIVecDownwardsClosed` 2^d → d lookups or the closure; WP-118 plan §6) | e2e nil (not on pipeline paths); `isDownwardsClosed()` at d20 ≈ 2^d/d fewer lookups |
| – | WP-32 | Cache-line-align combigrid's per-thread scratch and shared query data (from WP-23) | **on hold** (owner 12-01: small optimizations only if they simplify code or gain significantly; was: ready (rank confirmed by RP-3)) | judged build ≈ 0 (base's 64-byte `operator new` protects today); removes the false-sharing risk without it (WP-23 variant: interplin d8 +20–45 % in 3/5 rounds; MinGW builds); prerequisite of WP-33 |
| – | WP-33 | Base's global `operator new` replacement: drop / restrict / keep (from WP-23; base module) | **on hold** (owner 12-01: depends on WP-32, which is on hold; was: needs decision (after WP-32's summary)) | WP-23 variant: memory geomean 0.952 (16 `MEM−`, dsg b1 d15/d20 −24 / −23 MiB), generation 1.1–1.4x (ms); runtime after WP-32 to be measured |
| – | WP-85 | Exceptions inside the operators' OpenMP regions: generic capture-and-rethrow around the TG / point loops of all operators (user `evaluate` throws, `bad_alloc`, user node families) (from WP-83; owner 2026-11-22: plan it) | accepted (2026-12-04; 862b364e9; robustness) | measured: `std::terminate` → first exception rethrown; bitwise unchanged; judged 1.010x (placement), `interp/sg/cc` 0.980–0.987 (placement), memory 1.005 (1 `MEM+` / 1 `MEM−`, noise); tiny SG calls +30–40 ns |
| – | WP-35 | Fragile tests: time-seeded `equidistant_nodes/sin_func_random_cube_3D` / `linear_func_unit_cube_1D`, timing-dependent `source_function_cache_adaptive/concurrent_operator_calls_on_one_function`, FMA-dependent `shared_cache_and_concurrent_operator_calls`, Eigen / Armadillo-dependent `grid_storage_pinning` + audit (test-only; from WP-29a, owner's PGO build, WP-61 rework; owner 2026-11-24: moved up) | accepted (2026-11-26; commit pending; incl. the owner's follow-up rounds: no-FFT CC fallback, pinning without stored bit patterns) | measured: 0 of 10 000 seeds fail (before 1.0 %), 50/50 normal suites; no-FFT CC weights 1.4e4 → ≤ 2.61 eps / m; `grid_storage_pinning` golden values with tolerance 1e-12 (1 + |g|) in every build (Eigen / Armadillo / no FFT / portable); e2e 1.000x (LTO placement only), memory 1.005 (0 flags); refcheck = known WARN |
| 3 | WP-54 | TODO inventory of combigrid (all `TODO` / `FIXME` comments, categorized; measurement, no code change) (owner 2026-11-15) | ready (low; before WP-55) | e2e nil; input for WP-55 and the clean-up plan |
| 4 | WP-55 | Code-hygiene exploration: verify the code-hygiene backlog, find unrecorded problems, propose clean-up WPs (owner 2026-11-15; measurement, no code change) | ready (low; after WP-54) | e2e nil; the master then plans the clean-up WPs |
| – | WP-38 | Code hygiene: copyright-banner check + combigrid leftovers (from WP-29d) | dropped (owner 2026-11-15): merged into the code-hygiene backlog (→ WP-55 + clean-up WPs) | – |
| 5 | WP-37 | pysgpp `DataVector`: `__iter__` / bounds-checked `__getitem__` (base bindings; from WP-29d) | needs decision (functional change in base's Python API; owner places it) | e2e nil; `list(dv)` / `sum(dv)` / `for x in dv` segfault today |
| 6 | WP-30 | Vector-valued source functions: specific optimizations (later) | planned (after WP-29) | – |
| 7 | WP-34 | Python source functions: GIL contention under the operators' OpenMP loops (from WP-25) | planned (owner places it; mechanism needs decision; batch option (b) gone with WP-17) | Python callers only: 16-thread evaluation 24–30 µs vs. 0.66–5.3 µs at 1 thread (36x; WP-17: 25.1 vs. 0.78 µs ≈ 32x); not in the judged suite |
| 8 | WP-39 | Caching disk tier: append-only log for the persistent hook + parallel load (from WP-28) | planned (owner places it; after WP-27) | storage-policy callers only: LMDB writes 0.7–4.8 µs/point serialized vs. log 25–67 ns/record; load 0.15–0.27 µs/record serial vs. 26–70 ns at 16 t |
| 9 | WP-41 | Adaptive caching: disk rule weighted by active threads (from WP-27) | planned (late; owner 2026-11-03) | Adaptive callers only: limit-0 exploration at 16 t 244 → ≈ 80 ns per evaluation |
| 10 | WP-42 | Adaptive caching: "keep" hint / non-myopic decisions (from WP-27) | planned (late; owner 2026-11-03; a hint is API → decision in-session) | Adaptive callers only: h = 0 call then reuse (DSG → SG at 1 µs) 182 vs. 92 ns warm |
| – | WP-130 | Caching at high d: compact keys / arena for `SourceFuncCache` (8d-byte keys; d100 ≈ 1 M entries 731 MiB, destruction ≈ 100 ns per entry) (from WP-95) | planned · **unranked** (owner places it; master / RP-7: one session with WP-78, after WP-128) | memory of cached high-d refinement (`refine/ expensive` cached cases 195–205 MiB at d50); destruction ≈ 0.1 s per 1 M entries; RP-8: teardown ≈ 30 ms per cached d50-class case (3 judged → ≈ −0.09 s `refine/ expensive`; bulk free, owner 12-18: page-fault items folded in, weigh code complexity) |
| – | WP-134 | Complete-SG closure generation at high d: `CompleteSGGenInstr(4, 50)` / `(3, 100)` take 74–80 ms at 16 t and barely scale with threads; RP-8: **kernel 60 %** (page faults of fresh MI / closure buffers) + `memset` 4.7 % → re-scoped (owner 12-18) to first touch / zero-fill / copies of the MI buffers, weighing code complexity (from WP-128) | planned · **unranked** (owner places it) | RP-8: ≈ −40…−50 ms per complete-SG generation at d50 / d100 (start grids of high-d refinement); not a judged item |
| 11 | WP-78 | Caching: overhead of `CachedSourceFunc` at ≈ 1 µs functions × 16 t (shard contention / insert path) (from WP-76) | planned (owner places it; caching callers only) | WP-76: `expensive/...-cached` interplin/sg d8 c1us efficiency 0.20; quad/sg d10 L4 c100us cached 0.576 s ≈ DSG 0.571 s (cache works at 100 µs) |
| – | WP-44 | DSG row loop: placement pin (WP-100's `[[gnu::used]]`, folded in 2026-12-15) + single-pass row weights + header-inline `compRowWeights`, no blocks / pragmas (from WP-04 / WP-100 / RP-7) | **accepted** (owner 2026-12-16; optimization) | **result: `quad/dsg` 18.14 → 17.01 s (1.066x, 9 / 9 faster), bitwise, memory 0.999**; planned: pin ≈ 0.42–0.45 s (RP-7 placement loss; WP-100 pin −0.447 s) + row weights ≈ 1/3 of WP-04's instruction gain (≈ −5 of 227 instr/point, ≈ 0.2–0.3 s; not measured e2e); RP-4: 0.2–0.3 s at b0 d7/d10 (trie work 3.21 s), ≈ 1.5–2 % of quad/dsg b0 |
| – | WP-136 | `SharedCache`: general once-per-key cache template extracted from `NodeStorage` + `clearGlobalCaches()` + rename `NodeStorage` → `NodeCache` (from WP-07) | **accepted** (owner 2026-12-19; refactoring) | result: bitwise, suite 35.320 → 35.318 s, memory 1.006, `lookup_hit` 3.1–3.7x |
| – | WP-138 | Node families, interpolation methods, quadrature rules + related caches: re-design exploration | **accepted** (owner 2026-12-20; exploration) | result: agreed plan `results/WP-138/plan.md` → WP-139a–d; cc interpolation bug found |
| next | WP-139a | Bug fix: cc `interpolate` without boundary nodes (from WP-138) | **accepted** (owner 2026-12-20; bug fix) | result: correct (d1 L4 2.2e-6 → 3e-15), judged cases neutral; interim O(n²) first call + accuracy loss at high levels until 139b1 |
| – | WP-139b1 | Re-design part 1: handle, `NodeSet`, stateless rules / methods, one kernel, `NodeWeightTable`, weight cache removed | **accepted** (owner 2026-12-21; f5bde0f8b; refactoring; incl. the tiny-grid and option-off costs) | result: src −856 / tests −417 lines, suite 0.997x, cc bnone L14 1.35 s / 2.0e-8 → 1.0 ms / 1.6e-14, quadrature bitwise |
| – | WP-140 | Protected reference case(s): cc `interpolate` without boundary nodes + cheb1 quadrature + offsets b2 / b3 (from WP-139a) | **accepted** (owner 2026-12-22; test coverage) | result: 158 → 178 cases, 4 FAIL before the WP-139a fix, refcheck 175 OK / 3 known WARN; no library change |
| – | WP-139b2 | Re-design part 2: reference-case patch, families as values, per-call rule / method, indicator on the weight table, Python, docs | **accepted** (owner 2026-12-23; refactoring; incl. the micro costs) | result: custom-family cache bugs gone, suite 1.000x, 188 reference cases bitwise, 0 WARN |
| – | WP-141 | SG global interpolation: fewer allocations per call (tiny-grid slow mode at ≥ 2 t) (from WP-139b1) | **accepted** (owner 2026-12-23; optimization; incl. `misc::IteratedDim` and slower tiny `quadrature` calls at 2–4 t) | result: 4 allocations fewer per thread and call, tiny default calls 1.05–1.22x at 2 / 16 t (−0.2…−1.1 µs), suite 1.002x, bitwise, existing files −23 lines |
| – | WP-142 | `NodeWeightTable`: row-mutex sleeps on tiny grids (from WP-141) | planned · low priority | unsized; µs per tiny SG `quadrature` call at ≥ 2 t; judged 0 |
| – | WP-139c | Re-design part 3: nestedness by node positions + `GrowthFunction` (absorbs WP-63) | **accepted** (owner 2026-12-24; feature + clean-up; incl. the micro costs) | result: DSG for every nested family × growth, suite 1.001x, 195 reference cases bitwise |
| – | WP-139d | Simplification review of the complete module | **accepted** (owner 2026-12-24; refactoring / clean-up; three groups) | result: `src` −2,982 lines (8 %), suite 0.998x, all other groups 1.000–1.004x, 195 reference cases bitwise, memory 0.989; d100 generation 1.1–1.2x, shared instruction at 16 t 2.0–2.2x |
| – | WP-143 | `MI` / `MIView` / `MIRef`: one set of comparisons (from WP-139d, item 14) | planned · **unranked** (owner places it) | ≈ −200 lines; neutral |
| – | WP-07 | Generic barycentric formula: global weight cache as a `SharedCache` instance (before WP-110) | **accepted** (owner 2026-12-20; optimization; polishing → WP-138) | result: basis values 15–48x, generic calls up to 12.5x (1 t) / 30x (16 t), 4 judged cases −17.6 ms, suite 0.998x, bitwise |
| – | WP-137 | `SharedCache`: optimization of lookup / concurrency (only if the measurements of WP-136 / WP-07 justify it) (from WP-07) | planned · low priority | unsized; hit 74–77 ns since WP-136, no contention in a library path |
| – | WP-86 | SG interpolations: per-call overhead of tiny grids — run nTG = 1 calls on the calling thread (interplin), thread-local per-thread scratch (`GlobalInterpScratch` / `LinInterpScratch`) (from WP-48) | **dropped** (owner 2026-12-16 in WP-128 D7: closed; on hold since 12-01) | judged 0; interplin/sg d1 L10 4.7 → ≈ 0.4 µs per call (WP-48 gate measurement); scratch reuse unsized (WP-48: a few-KiB malloc is negligible) |
| – | WP-87 | Caching: wait on in-flight keys in `SourceFuncCache` (a second thread missing a key that is being evaluated waits instead of evaluating it again) (from WP-77) | planned (optional, later; owner 2026-11-25: not important; WP-106: refinement from a root start 0 duplicates, whole-closure first call 0.3–0.8 % → low priority) | WP-77: cached SG quad d10 L4 c100us 0.927 / interp cached 0.976 after the largest-first order (97.1–98.0 k instead of 90.56 k evaluations, ≈ 7 k duplicate 100 µs evaluations per call); waiting would turn the +7 % into a gain; caching callers only |
| – | WP-91 | `NodeStorage` core: lazy shared node lines (`NodeLineKey` / `NodeLine` / `NodeStorage`, global instance, retention `min{max{K, S_f}, R}`), count-based `NodeFamily` delta API (from WP-90) | accepted (11-29) | architecture: nodes bitwise, `^quad/dsg/` 0.999x, memory 1.009 (0 flags) |
| – | WP-92 | Grids + consumers on `NodeStorage`, `NodeTable` removed; merges WP-58, hygiene D2 / D5 (from WP-90) | accepted (11-29, 45640c71f) | architecture: nodes bitwise; suite 1.002x, `expensive/` 1.002x; `MEM−` sg equi d2 L20 131 → 102 MiB, cc-uq 199 → 179 MiB; generation sg d2 L20 1.2–2.4x; costs: `quad/sg/cc-uq/b0/d2/L20` operator 0.933 (→ WP-96), small shifted grids generation +10 … 95 µs (→ WP-97) |
| – | WP-93 | `TensorGrid` on line handles (view 32 → 40 B; fallback in the entry) (from WP-90) | accepted (11-30) | architecture: bitwise unchanged (1 / 16 t); e2e (30 cases) 1.001x, memory 1.005 (0 flags); `TensorGrid` copies without node copies (sg d2 L20 largest TG ≈ 16 MiB → 56 B); micro `tg/iterate_mutable` 1.042x; row-loop micro 0.85–0.96 = placement (body byte-identical; → WP-100) |
| – | WP-94 | `InterpolationMethod` on spans (all parameters; no per-TG node copy in SG `fillBasisValues`) (from WP-90) | accepted (2026-12-18; 14519d76d; refactoring / clean-up) | suite 1.010x, bitwise, memory 1.000 (1 MEM−), kept DSG index −3.5 … −19 %; copy share of `interp/sg` ≤ 0.1 % (d2 L4 0.9 %); hygiene D5 done |
| – | WP-95 | Benchmarks after the refinement: proposal of a suite extension for the refinement (cheap + expensive f), agreed with the owner in-session, then added (protected files by patch) + per-sample `NodeStorage` reset in the e2e harness (owner 2026-11-28 / 12-14) | accepted (2026-12-14; 7277f0da4; exploration + implementation) · owner-placed | coverage: 12 judged refinement cases (`refine/`, `refine/ expensive`), 9 reference cases, per-run reset; library byte-identical, old cases A/A 0.998x (placement) |
| – | WP-99 | Clean-up / simplification after WP-92 (owner's 7 points: `SGNodesHandler` rename, spans / references instead of raw pointers, `NodeSlot` → `std::span`?, one `nodesInDim`, `collectDeltaNodes`) (owner 2026-11-29; refactoring / API) | accepted (11-29, commit pending) | refactoring: bitwise unchanged (1 / 16 t), instructions identical; e2e 0.988x = LTO placement of the DSG row loop (all `quad/dsg/` 0.964–0.977, `endbr64` / 16 B shift; → WP-100); `MEM−` interplin/dsg b1 d2 L16 22.9 → 18.5 MiB |
| – | WP-96 | Investigation: `quad/sg/cc-uq/b0/d2/L20` operator +3–4 % since WP-92 (uq integrand only) + `MEM+` interplin/dsg b1 d2 L16 +0.9 MiB (from WP-92; measurement) | dropped (12-01): merged into WP-100 (owner) | recover ≈ 17 ms (operator 361 → 378 ms) if the cause is fixable; else documented as placement |
| – | WP-97 | Grid generation of small grids: `MIN_NODES_FOR_CONCURRENCY` counts only own lines (cc d2 L12 serial) + per-construction cost of never-retained domain lines (from WP-92) | **dropped** (owner 2026-12-16 in WP-128 D7: closed; gate part done by WP-128 D4b: `MIN_NODES_FOR_CONCURRENCY` 4096, d2 L12 364 → 207 µs) | small shifted grids generation +10 … 95 µs back (≤ 0.12 % of their totals); e.g. `interp/sg/cc/b0/d2/L12` 310 → ≈ 215 µs |
| – | WP-98 | `NodeStorage`: generate one large line in parallel chunks (sub-range generator; `NodeFamily` virtual = interface change) (from WP-91 / WP-92) | needs decision (interface: new `NodeFamily` virtual vs. per-family OpenMP) | cold sg cc d2 L20 generation ≈ −35 … −40 ms per construction (43 ms single-line critical path; lines > R = 2^20 never retained → every e2e sample) |
| – | WP-100 | Stable code placement of hot loops under LTO (DSG row loop `forEachGPWithGlobalWeight`: `.lto_priv` promotion → `endbr64` on / off → ±16 B → ±3 % on all `quad/dsg/`) + merged WP-96 (from WP-99) | rejected (owner 12-02: findings kept, code unchanged; no pin / flag adopted) | measured: pin `[[gnu::used]]` `quad/dsg/` 1.012–1.037x (−447 ms), robust vs. the WP-99 flip; `nocf_check` freezes today's code; flags worse / costly; WP-96 part = 16-t idle time (cc-uq) + malloc arenas (memory), nothing to fix; **pin revived 2026-12-15 inside WP-44** (RP-7: HEAD at the slow offset, quad/dsg +0.42 s) |
| – | WP-101 | Refresh of the WP-62 plan: dated notes where WP-73 … 93 changed its basis (NodeStorage, renames, `SGCoreAttributes`, `TensorGrid` lines, …); add only, no deletions (owner 2026-11-30) | accepted (11-30) | documentation: 20 dated notes in `results/WP-62/plan.md` (+417 / −0); no recommendation flips; D4 / D7 rationale changed, D3 / D8 sub-points; WP-63 … 72 table updated |
| – | WP-102 | Dimension-adaptive refinement: present the current plan + decisions made, answer the owner's questions, settle D1–D9 (+ WP-101 sub-decisions, naming, scope, prerequisites, order) with the owner, update the implementation plan (owner 2026-11-30) | accepted (12-01) | design: D1–D9 + sub-decisions decided (`results/WP-102/decisions.md`), consolidated plan `results/WP-102/plan.md`; R0–R8 → WP-103 … 111; WP-64 … 68 superseded, WP-71 dropped, WP-69 / 70 / 72 future (unplanned), WP-63 optional |
| – | WP-103 | Refinement R0: architecture study — in-place growth vs. new grid per call (SG / DSG), first grid type, API form, engine-state placement, engine / indicator interface (autonomous; may ask the owner) (from WP-102) | accepted (2026-12-05; f71df85b4; design) | design: 1b in-place `SparseGrid::refine` with per-call replacement (protected `SparseGridBase::assignTensorGrids`), `SparseGrid` first, state reconstructed per call, `DimAdaptRefIndicator`; grid from (MIs, incremental coefficients) 0.18 / 1.7 / 4.4 ms vs. rebuild 6.2 / 195 / 727 ms at d = 10 / 50 / 100 (1 t) |
| – | WP-104 | Refinement R1: protected `SparseGridBase::assignTensorGrids` (replace levels / coefficients / slots / meta values, clear cross-call cache; strong guarantee), shared with the constructor (judged code; scope `results/WP-103/plan.md` §6) (from WP-102 / WP-103); owner re-scoped in-session: protected **virtual** `assignTensorGrids(mis)` per grid type, protected `(SGCoreAttributes, NodeStorage&)` constructors, simple code over exception guarantees | accepted (2026-12-05; f4f749d20; preparatory structure) | measured: judged 1.001x (26 cases), micro `gen/` 1.003x, memory geomean 1.001 (0 flags; +8 B vptr per grid); 145 / 146 reference cases bitwise, `quad/dsg/cc/b0/d2/L10/uq-unit` 1 ulp (LTO codegen in the untouched CC-weight FFT) |
| – | WP-106 | Refinement R3: built-in quadrature indicators (old WP-65) + example + feature benchmarks (from WP-102) | accepted (2026-12-13; 2e09b7c97; feature) · owner-placed | feature: gauss d100 ε 1e-3 2 865 evaluations vs. 20.8 M (complete CT); cached 33–57 % of plain evaluations; judged 1.000x, bitwise |
| – | WP-107 | Refinement R4: Python + docs (old WP-68) → **first usable release** (from WP-102) | accepted (2026-12-13; da2a4a678; feature) · owner-placed | feature: Python == C++ bitwise (9 refinement records, 1 / 16 t); judged C++ bitwise, e2e 0.999x, memory 1.010 (library floor) |
| – | WP-108 | Refinement R5: vector values (old WP-66 vector part) (from WP-102) | accepted (2026-12-14; 0b21dfceb; feature) · owner-placed | feature: vector run vs. m scalar runs 2.3–11x; scalar bitwise, scalar refinement 16 t 0.991x (owner D8: acceptable); e2e 1.002x, memory 0.999 |
| – | WP-129 | Vector refinement: outputs of very different magnitudes (owner 2026-12-14; from WP-108) | accepted (2026-12-25; 9ed6a19fa; exploration + feature) · owner-placed | result: opt-in `relativeMaxNorm` + `estimateOutputMagnitudes`; example's worst relative error 3.4e-6 → 2.5e-7; defaults unchanged, neutral |
| – | WP-144 | Refinement: f = 0 at the root in all outputs → a tolerance stops the call after one evaluation with 100 % error (scalar too) (owner 2026-12-25; from WP-129) | accepted (2026-12-26; commit pending; feature) · owner-placed | result: `relTolerance` works for functions that are 0 or round-off at the center (d6: 1 evaluation / 100 % → 4,009 / 2e-8); other calls unchanged, neutral |
| next | WP-145 | Refinement: multi-indices with contribution 0 are never refined → a tolerance is reported with a large error; + `LinearGrowth` × interpolation gain, round-off contributions (from WP-144) | ready · **owner-placed** (2026-12-26: before RP-9) | functional: fewer silent failures; costs evaluations (to be measured) |
| – | WP-109 | Refinement R6: `DeltasSparseGrid::refine` (same engine) + merged WP-115 (DSG quadrature index rebuild) (from WP-102 / WP-103) | accepted (2026-12-18; 7f51fd3eb; feature) · owner-placed | result: HISTORY.md |
| – | WP-110 | Refinement R7: interpolation indicators (old WP-67; D9 in-session) (from WP-102) | accepted (2026-12-25; 33b250c00; feature) · owner-placed | result: interpolation error 1.6x smaller than with the quadrature gain (Genz), 27 → 1.3e-3 (borehole); existing cases neutral |
| – | WP-111 | Refinement R8: tuning θ / maxBulk / chunking / work gate at 16 and 256 threads (end) (from WP-102) | planned · **owner-placed** (last of the refinement) | unsized (256-core machine) |
| last | WP-43 | Final clean-up: phase references out of code documentation + phase leftovers | ready (always the last WP of the phase; owner 2026-11-03) | e2e nil (comments / dead code only); code docs readable without the phase's files |
| – | D-1 | Multi-point interpolation API (evaluate once, interpolate many) | decided 2026-10-24 → WP-09 | – |
| – | D-2 | Compiler flag `-fno-semantic-interposition` (or hidden visibility) | done: WP-13 accepted 2026-10-26 | measured: e2e 1.023x |
| – | D-3 | Armadillo/OpenBLAS thread pool in every process | decided 2026-10-24 → WP-10; WP-10 dropped 2026-10-30 | – |
| – | D-4 | Batched `SourceFunc` evaluation (interface) | decided 2026-10-28 → WP-17 | – |
| – | D-5 | Shared 1D node arrays in `TensorGrid` (interface, memory) | decided 2026-10-28 → WP-18 | – |

Ranking notes (RP-1, WP-20): WP-20 ran before WP-02 (owner 2026-10-28: same hot path). After
WP-20 (quad/dsg 26.1 s) WP-02's estimate drops to ≈ 3.8–5.0 s vs. WP-03 ≈ 5.1 s: still a tie
within the estimates' precision → DSG (quadrature) first by the tie-break; WP-02 also has the
larger memory potential. WP-09 precedes WP-06/WP-08 because its decision sets their value. WP-05 saves only
at d ≤ 3, so it ranks behind WP-06/WP-08 (0.4–0.45 s at d ≥ 7) despite the largest memory
potential of the plan (owner 2026-10-28: NEW-A merged into WP-05, runtime rank kept).
After WP-02 (2026-10-29): RP-2 is due (rule 7: two accepted optimizations since RP-1, b1 groups
changed ≥ 1.3x, b1 hot-spot ranking shifted); pre-RP-2 order WP-03 (≈ 5.1 s) > WP-04 (1.5–3 s).
WP-21 ranks before WP-05 because its saving is at d ≥ 7. WP-22 (owner 2026-10-29) is ranked
provisionally next to WP-18 (same storage, interface): RP-2 sizes its runtime part.
After RP-2 (accepted 2026-10-29): WP-03 (≈ 4.5 s) clearly first; WP-04 re-estimated at 1.5–2.5 s.
WP-21 sized (0.1–0.2 s) → ready, after WP-04 (same files). WP-22 merged into WP-18 (same storage
and accessors; RP-2's proposal, accepted with RP-2). By the d ≥ 7 rule WP-18 (runtime ≈ 0.05 s,
memory −96…−114 MB at b1 d20) ranks before WP-05 (0.5–0.8 s at d ≤ 3, the largest memory lever);
the owner may move WP-05 up for its memory weight (2026-10-28: runtime rank kept). Code-placement
candidates (front-end stall cycles: closure loop 4.1 %, `computeNeighborGPWithWeight` up to
5.7 %, `interpolateFirstDim` 2.8 %) are checked inside WP-03 / WP-08 / WP-06.
WP-23 (owner 2026-10-29) runs directly after WP-03: a measurement whose result feeds the WP-04 /
WP-05 / WP-17 estimates (all pass a `DataVector` per point or allocate `DataVector` scratch).
**SourceFunc track** (owner 2026-10-29): vector-valued source functions and `SourceFunc` caching
are functional extensions requested by the owner, not ranked by e2e saving. The explorations
WP-24 (vector-valued) and WP-25 (caching) run after WP-23 and before WP-04, so the kernel WPs on
the per-point evaluation path (WP-04, WP-17, WP-09, WP-06, WP-08) are designed for the final
`SourceFunc` interface. The owner places the implementations (WP-26–WP-29) after deciding on the
explorations' results (provisional ranks 17–20); WP-30 comes later. The judged suite must not
regress (policy "none" / scalar path).
After WP-03 (accepted 2026-10-29): mivec is operator-bound (d10: `expSum` + `exp` ≈ 68 %,
`processTensorGrid` 12 %, OpenBLAS 5.5 %); generation ≤ 7.5 ms per case → MI-set generation is
low priority from now on (largest remaining part: CT coefficients, 15.8 ms at 1 thread for 14 384
MIs). RP-3 is due (rule 7: mivec 5.08x, changed hot-spot ranking) before the next code-changing
WP; the WP-23–WP-25 measurements and explorations do not depend on the stale mivec shares, so RP-3
follows WP-25 and also re-ranks with their results. WP-12 dropped (owner). WP-03's follow-ups
(O(n·d) `isMIVecDownwardsClosed`, dead helpers) → WP-31, low rank (no e2e effect).
After WP-23 (rejected 2026-10-29, NO-GAIN): `libsgppbase` costs ≤ 0.09 % at d ≥ 7, no base call
per point; options (b) header-inline members and (c) static / cross-module LTO dropped (upper
bound 0.999x). The WP-04 / WP-05 / WP-17 estimates stand (no cross-library share on their paths;
WP-05's sg d2 `DataVector(n, 0.0)` share is zero-fill + page faults). New (owner 2026-10-29):
WP-32 aligns combigrid's per-thread data itself (≈ 0 in the judged build, robustness for
allocators without 64-byte alignment), then the owner decides WP-33 (base's allocator: memory
−5 % geomean). Both rank below the runtime WPs (memory / robustness; RP-3 confirms); WP-32 ranks
before WP-31 because it unlocks WP-33's memory gain.
After WP-24 (accepted 2026-10-30; owner): design **T** (separate `VectorSourceFunc`, kernels
written once as templates over the value type, overloaded operators; no runtime dispatch),
component k of a vector run == scalar run k within round-off (no bitwise pinning), comparison
benchmark `perf_vector_proto.hpp` (`micro/vec/...`) kept for WP-29/WP-30. Order (owner): WP-25 →
(caching decisions) → RP-3 → WP-29a–d → caching implementation (WP-26–WP-28, provisional; the owner
places them with the WP-25 decision) → WP-04 → WP-17 → … The kernel WPs on the per-point path
(WP-04, WP-17, WP-09, WP-06, WP-08) are then written once, against the final interface, over the
value type. WP-04 follows WP-29b (same DSG row loop); WP-17's chunks span several rows or a whole
tensor grid (per-row batching at b0 costs 1.15–1.41x at m = 1).
After WP-25 (accepted 2026-10-30; owner): design **W** (caching lives in the stored callable of a
plain `SourceFunc`; no per-evaluation check, so the judged suite is unaffected by construction),
comparison benchmarks (`micro/cache/...`, `perf_cache_counts.cpp`) and the `SourceFunc` pinning test
kept. Order (owner): RP-3 → WP-29a–d → WP-26 → WP-28 → WP-27 → WP-04 → WP-17 → … (disk before
adaptive: adaptive only matters for functions near break-even). WP-26's API details (decisions
1–6 in its entry) are presented to the owner before its prompt; the disk / adaptive fields of
`CacheConfig` before WP-28 / WP-27. Follow-ups: WP-34 (Python GIL contention, planned, the owner
places it), the prototype's dead leftovers → WP-26, WP-17 gets `findBatch` / `insertBatch`.
After RP-3 (accepted 2026-10-30): all shares unchanged since RP-2 (≈ 1 point; no LTO shift), so every
estimate stands: WP-04 1.5–2.5 s (b0 d7/d10 row loop 5.55 s, trie work 3.30 s; micro 26.50 vs. 21.98
ns/point = 1.21x of the SG kernel), WP-17 ≈ 1–1.5 s (dispatch DSG b0 0.92 s, b1 0.13 s, quad/sg
≈ 0.45–0.55 s, mivec 0.11 s), WP-06 0.6–0.7 s (`interpolateFirstDim` 18–20 %), WP-08 ≈ 0.5 s (corner
loop 26–28 %), WP-05 0.5–0.8 s (CC d2 weights 24.8 % + kernel 23.1 %). Ranks unchanged; WP-32 ≈ 0 in
the judged build (`libsgppbase` ≤ 0.06 % at d ≥ 7), WP-33's memory lever unchanged. WP-10 dropped
(owner): the OpenBLAS pool does not touch `total` but costs the first operator call of every
process +63…+130 ms (15 pool threads spin; OpenMP barrier wake-ups then wait for 4-ms ticks). mivec
is operator-bound (operator 98.9 %, generation 13.8 ms; CT coefficients 64–71 % of the generation,
scaling 1.7–3.8x from 1 to 16 threads) → no WP; relevant later for dimension-adaptive refinement
(incremental CT-coefficient update). WP-29's "before" picture: entry WP-29 "From RP-3".
After WP-29a (accepted 2026-10-30, incl. the owner's file restructuring): a feature (scalar 1.002x,
memory 1.002) → no re-profiling trigger, ranks unchanged; WP-29b next. Follow-ups: WP-35 (flaky
time-seeded test, test-only, new, low rank), WP-30 (small-m costs), WP-05 (CC weights not bitwise
reproducible under LTO), WP-29b–d details in entry WP-29 "From WP-29a".
After WP-06 (accepted 2026-11-13): interp/sg 1.35x (≥ 1.3x) and the second accepted optimization
since RP-3 (WP-08, WP-06) → RP-4 is due before the next optimization WP. The owner's refactoring
WP-52 (no runtime change) runs first, so RP-4 profiles the final kernel names / layout and doubles
as its cumulative neutrality check. interp/sg cc is now at the integrand floor (L1 1.01–1.03x at
d ≥ 5): only fewer evaluations help there (WP-45 DSG overload, WP-09). WP-07 shrinks: WP-06 took
the per-1D-call O(n²) weights (cheb1 / equi 0.41 s); left: weights per TG and dimension +
allocation + `getBarycentricFormula` mutex (cheb1 d5 117 ms, d3 34 ms, equi d3 12 ms) and the DSG
equi rows → RP-4 re-sizes it.
After WP-52 (accepted 2026-11-13; refactoring, not counted): RP-4 next. Owner: the `sumOverRows`
placement follow-up (interp/sg cc L2 −1 %) is checked inside RP-4 (measurement only); a small
low-rank WP follows only if RP-4 shows a real, recoverable effect.
After RP-4 (accepted 2026-11-13; rp-4 = 6ac45a05d, suite 36.16 s on the 38 common cases, 38.17 s
with the DSG interpolation cases; quad/dsg 46.7 %, quad/sg 24.2 %): interp/sg and interplin/sg are
at the integrand floor (operator-side levers < 0.2 s each). The `sumOverRows` alignment costs quad/sg
(0.994x) → no WP. Re-ranked savings: WP-05 0.5–0.7 s (d ≤ 3; largest memory lever), WP-44 0.2–0.3
s (owner places it), WP-49 0.15–0.25 s + serial d2 ≈ 0.07 s (folded into WP-49), WP-21 0.1–0.2 s,
WP-19 0.1–0.2 s, WP-51 ≤ 0.04 s, WP-07 ≈ 0.003 s (demoted before WP-43). Owner 2026-11-13: (1) WP-05
before WP-49 (absolute + memory gain, although d ≤ 3); (2) RP-4 found that edits of the protected
`perf_e2e.cpp` move the integrands in the benchmark binary (`perf::expSum` line offset 16 ↔ 48:
dsg equi d5 1.036x, mivec d5 1.063x with identical libraries) → WP-53 pins the integrand placement
and re-measures the baseline, first. Then dropped (owner 2026-11-13, option A, before its session):
partial fix at a high cost → caveat + hybrid-snapshot check (header "Benchmark-binary placement").
WP-05 is rank 1.
Owner 2026-11-13 (after WP-05's first prompt, before its session ran): grid-side mapped 1D node
buffer (WP-18) would make WP-05's node part redundant → **WP-18 first** (mapped nodes only, nodes +
SoA together, protected benchmarks: session proposes); WP-05 narrowed to the weights, rank 2.
After WP-18 (accepted 2026-11-15; memory: geomean 0.810, e2e 1.005x, no group ≥ 1.3x, generation
only ms): counts as the 1st accepted optimization since RP-4 → no re-profiling yet. WP-05 rank 1
(weights only; re-sized in its entry). Owner 2026-11-15: code-hygiene / clean-up findings are no
longer fixed piecemeal; they are collected in the section **Code-hygiene backlog** (end of this
file). WP-54 (TODO inventory) → WP-55 (exploration: verify the backlog, find unrecorded problems)
→ the master plans the clean-up WPs from WP-55's summary. WP-38 dropped (merged into the backlog);
WP-31 keeps only the O(n·d) test. WP-54 / WP-55 placed after the runtime WPs at the former WP-38
rank (low; the owner may move them up); WP-43 stays last.
After WP-49 (accepted 2026-11-17; `interplin/dsg` d ≥ 5 1.50–1.58x, −0.363 s): 2nd accepted optimization
since RP-5 (+ a group ≥ 1.3x) → **RP-6** before the next optimization WP; WP-73 (owner's feature
request, does not count) runs first (owner 2026-11-17), RP-6 then profiles that state. Ranks shift by
one (WP-49 done); new WP-74 / WP-75 (low, sized by RP-6).
After WP-76 (accepted 2026-11-17; judged-suite extension, no library change): new group `expensive/`
(owner D1–D6: FMA-chain integrands c1us / c100us, uniform + 3 `-ramp`, 4 `-cached` unranked; own
sum line; **ranking unchanged** = cheap-suite savings, expensive-group effects reported
separately; no baseline values, history in `results/WP-76/history/`). Owner 2026-11-17 on SG
duplicate evaluations: operators on a plain `SparseGrid` implement the **standard CT** — optimize,
but keep its core; duplicate evaluations are intended as long as they do not exceed what the
standard CT needs; the DSG variants are the performance alternative (may deviate). → no SG dedup /
cache-default WP. New WP-77 (SG / mivec TG-loop load balance, rank 3, RP-6 sizes it), WP-78
(cache overhead at 1 µs × 16 t, owner places it); WP-59 also covers the SG `interplin` schedule;
WP-74 gets the `interplin/dsg` d5 efficiency (0.48). WP-73 next, then RP-6. A 5-round A/B of the
group ≈ 7 min (full e2e A/B now ≈ 25–30 min).
After WP-73 / WP-82 (accepted 2026-11-18; features / defaults, judged 0.999x / 1.000x, do not count
for rule 7): cross-call cache defaults SG quad off, DSG quad + DSG interpolations on (DSG quad via
`DeltasSparseGridQuadratureOptions`); large DSG quad indices stay retained (owner (a)). WP-60 also
covers the serial index build (≈ 20 % of a 16 t call on small grids). Next: RP-6, then WP-79.
After WP-79 (accepted 2026-11-21; feature, judged 1.002x, does not count for rule 7): new WP-83 (cheb1
SG quadrature `std::terminate` + cheb1 rule; owner: before WP-61, same driver); ranks unchanged.
After WP-83 (accepted 2026-11-22; bug fix + feature, judged 0.996x = noise, does not count for rule 7):
new WP-84 (equi / CC rules below an offset ≥ 2; functional, agreed; owner places it) and WP-85
(generic capture-and-rethrow in the operators' OpenMP regions; rank 14, after WP-77: same TG loops,
no gain); ranks ≥ 14 shift by one. Next: WP-61, then WP-77.
After WP-61 (accepted 2026-11-24 incl. the owner's rework; functional, judged 0.998x / rework 1.000x, does
not count for rule 7): owner 11-24 — **WP-48 extended** to the ordered compensated CT combination in DSG
quadrature, SG `interpolate` and SG `interpolateLinear` (WP-61's tools; bitwise thread-count independent;
supersedes the `std::fma` pinning) and moved **13 → 1, before WP-77** (WP-77's reordering then bitwise
neutral in every operator, one re-pinning); **WP-35 15 → 3** (owner: move up; new flaky test from the WP-61
rework + Eigen / Armadillo-dependent `grid_storage_pinning`); ranks 3–12 +1, WP-48's old slot freed
(13–14 unchanged, 16–26 −1). Next: WP-48, WP-77, WP-35.
After WP-48 (accepted 2026-11-24; functional, judged 1.000x, does not count for rule 7): every operator is
bitwise thread-count independent → WP-77 must be bitwise neutral (verify at 1 and 16 t). WP-48 found that
SG interplin's `schedule(static)` keeps each thread's TG rows in its L2 across calls (≈ 2x on interplin/sg
d2 L16) → WP-77's "static → chunked dynamic" for interplin is now risky (A/B carefully or keep static).
Small-call gate refuted. New WP-86 (tiny-grid overhead of the SG interpolations; rank 25, low; untracked
cases → owner's realism note). All ranks −1 (WP-48 done): WP-77 1, WP-35 2. Next: WP-77 (prompt on hold,
owner), WP-35.
After WP-77 (accepted 2026-11-25; suite 1.011x, `expensive/` 1.117x, no group ≥ 1.3x, no hot-spot shift →
1st accepted optimization since RP-6, no RP yet): split variant dropped (owner); new WP-87 (wait on
in-flight cache keys; optional, later, owner decides); uint32 order → WP-58 note, interplin static for
cheap calls + SG interp 1-t hand-out → WP-86 notes, per-grid order under refinement → WP-63…72 note.
All ranks −1 (WP-77 done): WP-35 1, WP-74 2, WP-21 3, WP-51 4 (re-measure first). Next: WP-35 (prompt
issued 2026-11-25 after the owner's commit c997a57e1).
After WP-35 (accepted 2026-11-26; test-only + the owner's follow-up rounds; e2e 1.000x, does not count for
rule 7): no known flaky test; tests pin golden values with tolerances, no stored bit patterns any more
(owner) → "bitwise unchanged" claims are shown by a `perf_reference` diff of the snapshots (README
Pitfalls); the no-FFT CC fallback is accurate (≤ 2.61 eps / m). Hygiene leftovers → backlog M. All
ranks −1 (WP-35 done): WP-74 1, WP-21 2, WP-51 3 (re-measure first), WP-57 4. Next: WP-74 (prompt on hold,
owner 2026-11-26: wait).
After WP-92 (accepted 2026-11-29; architecture, suite 1.002x, memory `MEM−` on both sg d2 L20 cases; does not
count for rule 7): new WP-96 (investigation of the cc-uq operator shift + interplin/dsg memory; master: after
WP-93, before WP-74), WP-97 (small-grid generation overhead; low), WP-98 (parallel chunks for one large line;
needs decision: `NodeFamily` interface). WP-60 / WP-80 / WP-94 unblocked (WP-94 also completes D5). Numbered
ranks unchanged. Next: WP-93 (owner-placed).
After WP-93 (accepted 2026-11-30; architecture, e2e 1.001x, memory 1.005; does not count for rule 7): the DSG
row-loop micro lost 0.85–0.96 with a byte-identical body (+0x3c0 move, both 64 B aligned) → second WP-100 data
point ("From WP-93" in WP-100). Hygiene → backlog Q. Numbered ranks unchanged. Next: WP-100 (prompt on hold, owner 11-30).
Owner 2026-11-30: new **WP-101** (refresh of the WP-62 plan by added notes only; owner-placed next). Master's
proposed pre-refinement order (not yet decided by the owner): WP-101 + WP-100 → D1–D9 → WP-85 (+ WP-84 if offsets
≥ 2, hygiene O) → WP-63 → 64 → 65 → 68; WP-94 / WP-09 before WP-67.
After WP-101 (accepted 2026-11-30; documentation, no rule-7 count): WP-63 … 72 notes / dependency cells updated
("From WP-101"), hygiene R, owner docs E (CLAUDE.md §6 `getQuadRule`); new owner sub-decisions D4 / D7 / D8 + naming.
Numbered ranks unchanged. Next: WP-100 (prompt on hold; owner: wait).
Owner 2026-11-30: new **WP-102** (interactive refinement decision session: plan, D1–D9, updated implementation plan),
owner-placed next; WP-100 delayed until after D1–D9 (= after WP-102). Prompt issued.
After WP-102 (accepted 2026-12-01; design, no rule-7 count): owner order WP-100 → WP-84 → WP-85 → WP-103 (R0) → 104 (R1)
→ 105 (R2) → 106 (R3) → 107 (R4, first usable release) → 108 (R5) → WP-95 → WP-127 (owner 12-13) → 109 (R6) → WP-94 → 110 (R7) → 111 (R8).
WP-84 / WP-85 owner-placed (WP-85 leaves rank 10 → ranks 11–22 −1). WP-64 … 68 superseded by WP-105 … 110, WP-71
dropped, WP-69 / 70 / 72 future (unplanned), WP-63 optional / independent (unranked). WP-87 after WP-106's duplicate
count. Optimization WPs (WP-74, …): interleaving with the refinement sequence asked of the owner.
Owner 2026-12-01: **WP-96 merged into WP-100** (same placement mechanism likely). Numbered ranks unchanged.
Owner 2026-12-01: **WP-74 / WP-21 on hold** — only if they simplify code or achieve significant gains (expected
0.05–0.15 s too low for more complex code). Then (same day) **all small optimization WPs on hold** under the same bar:
WP-51, 57, 60, 44, 07, 31, 32, 86, 97 → no interleaving with the refinement sequence. Remaining ranks renumbered: WP-09 1,
WP-33 2 (its prerequisite WP-32 is on hold), WP-54 3, WP-55 4, WP-37 5, WP-30 6, WP-34 7, WP-39 8, WP-41 9, WP-42 10,
WP-78 11. Owner 2026-12-01: **WP-31 off hold** (simpler code) → rank 2 behind WP-09; WP-33 … WP-78 → 3 … 12. Then **WP-33 on
hold** (depends on WP-32, on hold) → WP-54 3, WP-55 4, WP-37 5, WP-30 6, WP-34 7, WP-39 8, WP-41 9, WP-42 10, WP-78 11.
WP-100 prompt issued 2026-12-01.
After WP-100 (rejected 2026-12-02 by the owner: findings kept, code unchanged; no rule-7 count): no pin / flag → `quad/dsg/`
±3 % shifts stay possible (check with `results/WP-100/placement.py`); WP-104 no longer depends on it. Next: WP-84.
WP-100 committed a5c84aeb4 (2026-12-02); WP-84 prompt issued 2026-12-02.
After WP-84 (accepted 2026-12-04; functional, judged 1.000x, no rule-7 count): owner → new **WP-112** (CC Bluestein + FFT
simplification review; unranked, owner places it); WP-106 note (equi quadrature ≠ ∫ `interpolate`); hygiene P / E.
Numbered ranks unchanged. Next: WP-85 (prompt on hold; owner 12-04: wait).
WP-84 committed fda7bfde9 (2026-12-04); WP-85 prompt issued 2026-12-04.
After WP-85 (accepted 2026-12-04; robustness, judged 1.010x = placement, no rule-7 count): every operator rethrows
exceptions of its parallel regions (`tools::parallel::ParallelExceptionCapture`; CLAUDE.md §6). Owner: failed calls keep
skipping `finishOperatorCall`. Notes → WP-86 (+30–40 ns per tiny SG call), WP-105 (helper for the indicator batches);
hygiene S (audit: nothing to wrap), E (CLAUDE.md §6 `getQuadRule` fixed). New **WP-113** (bug: complete-SG
generation inside a caller's parallel region gives a wrong grid; owner 12-04: next, before WP-103). Numbered ranks
unchanged. WP-85 committed 862b364e9 (2026-12-04); WP-113 prompt issued 2026-12-04. Next: WP-103 (R0; prompt on hold, owner 12-04: wait).
After WP-113 (accepted 2026-12-04; bug fix, judged 1.002x, memory 1.004, no rule-7 count): complete-SG generation is
correct for any team size (also inside callers' regions; the `MIVecSGGenInstr` path already was) → nothing blocks
refinement. New **WP-114** (population threshold; on hold, small); hygiene T. Numbered ranks unchanged.
WP-113 committed 6390d5ca9 (2026-12-04); WP-103 (R0) prompt issued 2026-12-04.
After WP-103 (accepted 2026-12-05; design, no rule-7 count): owner's checkpoint decisions 1b (in-place `SparseGrid::refine`,
per-call replacement), `SparseGrid` first, state reconstructed per call, `DimAdaptRefIndicator`; R1 stays a separate WP
(owner 12-05). WP-104 … 111 entries updated from `results/WP-103/plan.md` §7 ("From WP-103"); WP-104 → ready. New **WP-115**
(parallel `DSGQuadIndex` construction; unranked, master: before / with WP-109); owner idea "public `addTensorGrids`" →
open decision; hygiene E (CLAUDE.md §6 namespace). Numbered ranks unchanged. Next: WP-104 (R1; prompt on hold, owner: wait).
After WP-104 (accepted 2026-12-05; preparatory structure, judged 1.001x, memory 1.001, no rule-7 count): owner's re-scoped
interface (virtual protected `assignTensorGrids` per grid type, protected empty constructors, simple code over exception
guarantees) → "From WP-104" notes in WP-105 (exception tests), WP-109 (whole closure), WP-116; Documentation backlog K,
Numerics backlog B (CC-FFT LTO sensitivity), hygiene V (cpplint). Owner housekeeping before WP-105 done (stale
`tests/refinement/` artifacts gone). Numbered ranks unchanged. WP-116 prompt issued 2026-12-05.
WP-104 committed f4f749d20 (2026-12-05).
After WP-116 (accepted 2026-12-05; design, no library change, no rule-7 count): owner decisions O1–O5 → new **WP-117**
(canonical largest-first storage order + cleanups + `operator==` sequence comparison (owner: included); owner-placed
before WP-105); "From WP-116" notes in WP-09 (DSG `interpolate` compensation, O2), WP-77, WP-105 (any order, refined ==
fresh), WP-109, WP-111; Documentation backlog L / M; 4 LESSONS lines. Numbered ranks unchanged. WP-117 prompt issued 2026-12-05.
WP-116 committed cba829ef4. After WP-117 (accepted 2026-12-08; suite 0.999x, −8 B/TG, generation micro 0.80–0.95x; no
rule-7 count): generation follow-ups recorded in the WP-117 entry as **not planned** (owner 12-08); "From WP-117" note in
WP-105 (report the sort share only); hygiene E / V updated, W / X new; Documentation backlog L extended; LESSONS: 1
dropped line + TG-index micro note. Numbered ranks unchanged. Next: WP-105 (R2); prompt issued 2026-12-08 (owner's go).
After WP-105 (accepted 2026-12-09, 381e0c597; feature, no rule-7 count): owner's polishing request → WP-118 / 119.
After WP-118 (accepted 2026-12-09; design, no library change, no rule-7 count): owner's checkpoint D1–D8 → WP-119 rewritten
(types + engine, S1–S9; ready), new **WP-120** (grids store the closure; judged), **WP-121** (code-base cleanup around the
closure type), **WP-122** (final refinement cleanup); owner order 119 → 120 → 121 → 122 → 106 → 107. **WP-31 dropped**
(merged into WP-121, whose MI-utility scope covers `isMIVecDownwardsClosed`; rank 2 vacated, other numbered ranks
unchanged). "From WP-118" notes in WP-106 / 107 / 109; Documentation backlog O. Next: WP-119 (prompt on hold; owner: wait).
WP-118 committed 38f4bbb0d (2026-12-09); WP-119 prompt issued 2026-12-09.
After WP-119 (accepted 2026-12-09; refactoring, e2e 0.999x, no rule-7 count): "From WP-119" notes in WP-120 (realistic
refine calls matter, empty calls only nice to have (owner 12-09); `getLevels()` rename), WP-121 (**test-suite runtime 346 s**, owner 12-09; `DimAdaptRefContext` →
struct stays in WP-122), WP-122 (insert cost options, line trim), WP-106 / 107 (names, bindings); Documentation backlog O
extended. Numbered ranks unchanged. Next: WP-120 (ready; prompt on hold, owner: wait). WP-120 prompt issued 2026-12-09.
After WP-120 (accepted 2026-12-10; refactoring / API, suite 1.011x, no group ≥ 1.3x → no rule-7 count): "From WP-120"
notes in WP-121 (public-API options, complete-grid generation +7–9 %, closure levels without `MIVec` caches, DSG +1–4 %
layout check) and WP-122 (nodes / point counts twice per refine, engine inputs, TODOs, micro cases); new **WP-123**
(OpenBLAS pool vs. OpenMP regions, exploration; owner 12-10; placement open, master: before WP-121); WP-10 note;
Documentation backlog O extended, P new. Numbered ranks unchanged.
Owner 2026-12-10: new **WP-124** (small pre-cleanup of the owner's biggest points, stated in-session) before WP-121 /
122; prompt issued 2026-12-10. WP-123 ranking open for the owner's decision (owner 12-10).
Owner 2026-12-10: phase renamed **development phase**, WP **Type** field + success criteria per type (header); types
set for WP-121 … 124; WP-124 had already started → type given to the running session as an addendum. WP-120
committed b460559e9.
After WP-124 (accepted 2026-12-11; refactoring, suite 1.000x, no rule-7 count): "From WP-124" notes in WP-121 (done /
changed / still open items), WP-122 (obsolete TODO, retired micro case, `cloneWithoutState`), WP-107 (Python
`getCoefficients` forwarder kept by the owner, GIL note); hygiene O partly done; Documentation backlog O extended, Q new.
Owner 2026-12-11: further pre-cleanup points → new **WP-125** before WP-121 (prompt on hold: owner wait); WP-123
**unranked** (owner). Numbered ranks unchanged. WP-124 committed 7b8be9c95; WP-125 prompt issued 2026-12-11.
After WP-125 (accepted 2026-12-11; refactoring, suite 1.000x, no rule-7 count): "From WP-125" notes in WP-121 (done:
assign / set signature, base TODOs; `CTCoeffTrie` re-check) and WP-122 (done: wrapper, strategy TODOs, `cloneWithoutState`;
still open incl. insert cost +≈ 100 instructions); hygiene U done; Numerics backlog B extended (local `-ffp-contract=off`
option); Documentation backlog K / O updated. LESSONS: 3 dropped lines + measurement note. Numbered ranks unchanged.
Next: WP-121 (prompt on hold; owner: wait). WP-125 committed 6ad876c88; WP-121 prompt issued 2026-12-11.
After WP-121 (accepted 2026-12-12; refactoring, suite 0.989x = placement, no rule-7 count): MI-vector pipeline cost
(+0.1–2.2 ms) accepted for now (owner option (c)); options (a) / (b), the per-step sort cost and the test-suite
follow-ups → "From WP-121" in WP-122; hygiene Y (consistency leftovers) new; Documentation backlog O extended.
LESSONS: 4 dropped lines + measurement note (placement shift). Owner 2026-12-12: new **WP-126** (pre-cleanup 3, owner's
points in-session) before WP-122. Numbered ranks unchanged. WP-121 committed 94aae41d2; WP-126 prompt issued 2026-12-12.
After WP-126 (accepted 2026-12-12; refactoring, suite 1.000x, no rule-7 count): "From WP-126" in WP-122 (done items,
level sums in the sort walk, `permuteRows` width-1 opportunity, lookup placement) → WP-122 **ready**; hygiene C / T
partly and Y fully done, Z new; Documentation backlog O extended. LESSONS: 2 dropped lines + false-sharing note.
Numbered ranks unchanged. WP-126 committed d5c75b9a5; WP-122 prompt issued 2026-12-12.
After WP-122 (accepted 2026-12-13; refactoring, e2e 1.008x = noise, no rule-7 count): "From WP-122" in WP-106 (final
context / engine names, hot spots), WP-107 (CLAUDE.md draft, umbrella-header TODO, `MIView`), WP-95 (refinement hot
spots, v6 option), WP-109 (fresh regular handler); hygiene Z extended; Documentation backlog N extended. Merge-based
re-sort (≈ 24 % of `refine_steps10` d100) re-raised → owner 2026-12-13: new **WP-127** (optimization; owner placed it
after WP-95, before WP-109). LESSONS: 4 dropped
lines + first-touch note. Numbered ranks unchanged. WP-122 committed 5ed9fbc80; WP-106 prompt issued 2026-12-13.
After WP-106 (accepted 2026-12-13; feature, judged 1.000x bitwise, no rule-7 count): "From WP-106" in WP-107 (bindings of
the built-ins, by-reference f, budget docs), WP-111 (per-thread load, wait policy, indicator memory), WP-127 (grid-update
share 4–17 % at d100), WP-87 (0 duplicates from a root start → low priority); hygiene AA (provisional names + owner review
TODOs); Documentation backlog N extended. Owner 2026-12-13: new **WP-128** (review of all parallelism thresholds; for
later, unranked); WP-114 merged into it (master). LESSONS: 2 dropped lines. Numbered ranks unchanged. Owner: names /
`nodes` rename stay in hygiene AA. WP-106 committed 2e09b7c97; WP-107 prompt issued 2026-12-13.
After WP-107 (accepted 2026-12-13; feature, first usable release; judged C++ bitwise, e2e 0.999x, no rule-7 count):
"From WP-107" in WP-108 (vector registry / bindings, GIL), WP-109 (Python refine on `SparseGridBase`), WP-34 (refine
GIL numbers); hygiene AA (`nodeHandler` done, owner approved in-session), AB new (maintained Python test suite), E
(CLAUDE.md R4 text applied); Documentation backlog R new. LESSONS: 1 dropped line. Numbered ranks unchanged. WP-107
committed da2a4a678; WP-108 prompt issued 2026-12-13.
After WP-108 (accepted 2026-12-14; feature, R5; scalar bitwise, refinement 16 t 0.991x accepted (owner D8), e2e 1.002x,
no rule-7 count): "From WP-108" in WP-95 (refinement benchmark as source of judged cases, `ab_dar.py`, wait policy) and
WP-111 (vector indicator memory, spin-wait); Documentation backlog S new. Owner 2026-12-14: hard / soft criteria split
(D7) and Python-callable norms not planned; asked whether refinement cases belong in the judged suite (master: yes, small
set in WP-95) and about per-output scaling (master: convenience, backlog). LESSONS: 2 dropped lines + wait-policy note.
Numbered ranks unchanged. WP-95 next (prompt waits for the owner).
Owner 2026-12-14: WP-95 procedure = propose a refinement suite extension (cheap + expensive f), decide together, then
implement (entry updated); new **WP-129** (outputs of very different magnitudes: propose fixes, discuss, implement;
owner-placed 2026-12-14 after WP-110 (R7), before WP-111 (R8)). WP-95 prompt issued 2026-12-14.
After WP-95 (accepted 2026-12-14; exploration + implementation, benchmark; library byte-identical, no rule-7 count):
judged groups `refine/` + `refine/ expensive` (12 cases, own sum lines) and 9 reference cases. "From WP-95" in WP-127
(judged `update` metric; ranking-inputs row now with judged seconds), WP-128 (gate cases E4 / E5), WP-111 (low-d
indicator scaling, per-call engine preparation), WP-109 (DSG cases by patch), WP-123 (mivec first-sample spikes); new
**WP-130** (caching at high d: compact keys; unranked, owner places it); hygiene AC; Documentation backlog T. LESSONS:
1 dropped line, 2 measurement notes. Numbered ranks unchanged. WP-127 prompt issued 2026-12-14 (owner's go);
rule 7: RP-7 after an accepted WP-127, before WP-109.
After WP-127 (accepted 2026-12-15; optimization, `refine/` 1.07–1.09x, `update` 1.6–1.8x, suite 1.001x, bitwise; owner:
WP-121 option (b) kept as the index order, (a) skipped): "From WP-127" in WP-111 (meta pass now the largest grid-side
item → incremental meta pass candidate) and WP-109 (DSG benefits, test exists); ranking-inputs row removed; new **RP-7**
entry (rule 7: 2nd accepted optimization since RP-6) → next, before WP-109; Documentation backlog U. LESSONS: 4 dropped
lines + micro foreign-load note; tooling question (micro WARN on single blips) → STATUS open decisions. Numbered ranks
unchanged. WP-95 committed 7277f0da4, WP-108 0b21dfceb (hashes filled in).
After WP-44 (accepted 2026-12-16; optimization, `quad/dsg` 1.066x = −1.13 s, ≈ 2x the plan; bitwise, memory 0.999; RP-7
committed be42203ff): ranking-inputs row removed; "From WP-44" in WP-51 (re-measure on the pinned loop); Documentation
backlog W (placement pin mechanism + check tools; owner: backlog note only, no WP for pinning other hot local functions).
LESSONS: placement note updated (pin adopted, second flipping local functions). Rule 7: 1 accepted optimization since
RP-7. Next: WP-128 (owner 12-15: before WP-109). WP-44 committed 5159411b1. Owner 2026-12-16: WP-128 = exploration,
owner interview, suggested changes, then implementation of the agreed ones (in-session decisions); prompt issued 2026-12-16.
After WP-128 (accepted 2026-12-17; exploration + implementation: `refine/ expensive` 2.03x, `refine/` 1.026x, suite
1.001x, bitwise, memory 0.989, src −79 lines): ranking-inputs row removed; WP-86 / WP-97 dropped (owner D7); hygiene T
`populateMIVec` part done; "From WP-128" in WP-111 (gates now, 256-core re-check, wait policy) and WP-123 (team-shrink
mechanism, tiny DSG `interpolate` exposed); new **WP-134** (complete-SG generation at d50 / d100, unranked);
Documentation backlog Y. LESSONS: 2 dropped lines (gate-0 node storage), measurement notes (wait policy, team shrink).
Rule 7: WP-128 counts (`refine/ expensive` ≥ 1.3x) → 2 since RP-7 → **RP-8 before the next optimization WP**. Next:
WP-109 (feature; owner order). Numbered ranks unchanged.
After RP-8 (accepted 2026-12-18; re-profiling, rp-8 = 14519d76d, 2.069x, memory 0.699; suite 35.35 s, `refine/ expensive`
2.035x): ranking-input totals → rp-8; "From RP-8" in WP-07 (sizing: 0.01 s judged, value = WP-110), WP-110 (model,
shared basis-value tables), WP-111 (re-sized items + new c100us load balance), WP-21, WP-74, WP-51, WP-78, WP-123,
WP-130, WP-134, WP-135; hygiene AD extended (3 more cpplint TODOs); Documentation backlog AB. Owner 2026-12-18: WP-21
stays on hold (revive when it simplifies code, enables simplifications or gains significantly); page-fault findings
fold into WP-130 (teardown / bulk free), WP-134 (re-scoped to first touch / zero-fill) and WP-111 (buffer reuse) —
weigh code complexity when implementing. LESSONS: 4 measurement notes. Rule-7 counter 0. Numbered ranks unchanged.
Next: WP-07 (owner 12-18; prompt waits for the owner's go).
After WP-07 (session 2026-12-19: **BLOCKED**, no code change; owner decided in-session): new **WP-136** (`SharedCache`
extraction + `NodeCache` rename, refactoring) before WP-07, new **WP-137** (its optimization, only if justified) after it;
WP-07 re-scoped to a small WP on the template; notes in WP-60, WP-98, WP-110; Documentation backlog AC; LESSONS: 5
dropped lines + 1 measurement note. Rule-7 counter stays 0. Numbered ranks unchanged.
After WP-136 (accepted 2026-12-19; refactoring): WP-07 → ready, next; new **WP-138** (custom node families, existing
bug; owner: unranked, fix decided in its session); "From WP-136" in WP-07, WP-98, WP-110, WP-137 (stays low priority: no library path contends today);
Documentation backlog AD; LESSONS: 2 dropped lines + 1 measurement note. Rule-7 counter stays 0. Ranks unchanged.
After WP-07 (accepted 2026-12-20; optimization, suite 0.998x): the owner wants it polished and finds the representation of node
families / interpolation methods / quadrature rules inconsistent → **WP-138 re-scoped** from the bug fix to a re-design exploration
and placed next; new **WP-139** (implementation; master's proposal: before WP-110). "From WP-07" in WP-60, WP-110, WP-137;
Documentation backlog AE; LESSONS: 4 dropped lines + 3 measurement notes. Rule-7 counter 1. Numbered ranks unchanged.
After WP-138 (accepted 2026-12-20; exploration): plan agreed; WP-139 split into **139a → 139b1 → 139b2 → 139c → 139d**, then WP-110
(owner; 139b split so that each part is reviewed, measured and committed on its own). WP-63 dropped (absorbed by 139c), WP-60 to be closed after
139b1; "From WP-138" in WP-09, 60, 98, 110, 112, 137; hygiene N, R, AE; Documentation backlog AF. Rule-7 counter stays 1. Numbered ranks unchanged.
After WP-139a (accepted 2026-12-20; bug fix, neutral): WP-139b1 → ready, next, with an accuracy criterion; new **WP-140** (protected reference
case) after 139b1 (owner); Numerics backlog C, Documentation backlog AG. Rule-7 counter stays 1. Numbered ranks unchanged.
After WP-139b1 (accepted 2026-12-21; refactoring, suite 0.997x; owner accepted the tiny-grid and option-off costs): WP-140 → ready, next; new
**WP-141** (allocation-free SG interpolation scratch, regression fix; owner: after 139b2, before 139c); WP-60 dropped (absorbed); "From WP-139b1"
in WP-140, 139b2, 33, 137; Numerics A / C, Documentation backlog AH; LESSONS: 2 dropped lines + measurement notes. Rule-7 counter stays 1. Numbered
ranks unchanged.
After WP-140 (accepted 2026-12-22; test coverage, no library change): WP-139b2 → ready, next, with a reference-case patch as its first step (owner);
"From WP-140" in 139b2 / 139c; Numerics D, Documentation backlog AI. Rule-7 counter stays 1. Numbered ranks unchanged.
After WP-139b2 (accepted 2026-12-23; refactoring, suite 1.000x): WP-141 → ready, next, bounded by the owner (no added complexity, no Boost; else
accept the cost); the optional `hash()` of families → analysis item of 139d; "From WP-139b2" in WP-98, 110, 137, 139c, 139d, 141; Documentation
backlog AJ; LESSONS: 3 dropped lines + 3 measurement notes. Rule-7 counter stays 1. Numbered ranks unchanged.
After WP-141 (accepted 2026-12-23; optimization, suite 1.002x, tiny calls 1.05–1.22x): rule-7 counter → 2 → **RP-9** before the next optimization WP
(master: after WP-129, before WP-111; the WPs before it are features / clean-ups). WP-139c → ready, next. New **WP-142** (row-mutex sleeps of
`NodeWeightTable` on tiny grids, low). "From WP-141" in WP-33 (stays on hold) and WP-139d; Documentation backlog AK, AH corrected; LESSONS: 2 dropped
lines, tcache note corrected. Numbered ranks unchanged.
After WP-139c (accepted 2026-12-24; feature + clean-up, suite 1.001x): WP-139d → ready, next, with the reference-count idea as a candidate; "From WP-139c" in
WP-139d, 110; hygiene O updated; Documentation backlog AL; LESSONS: 2 dropped lines + 3 measurement notes. Rule-7 counter stays 2. Numbered ranks unchanged.
After WP-139d (accepted 2026-12-24; refactoring / clean-up, suite 0.998x): WP-110 → ready, next. New **WP-143** (comparisons of `MI` and its views, unranked).
"From WP-139d" in WP-55, 98, 110, 123, 135 (scope widened: one radix sort for three users), 137, 142; hygiene B4, B5, D4, G, I, O, Z, AA, AD updated;
Documentation backlog AM, AJ corrected; LESSONS: 3 dropped lines + 4 notes. Rule-7 counter stays 2. Numbered ranks unchanged.
After WP-110 (accepted 2026-12-25; feature, `refine/` 1.006x): WP-129 → ready, next (one fix for both gain indicators). "From WP-110" in WP-111, 129, 137, RP-9;
hygiene AG (test-only `MIRecordMap` functions), Documentation backlog AN; LESSONS: 5 dropped lines + 1 note. Rule-7 counter stays 2. Numbered ranks unchanged.
After WP-129 (accepted 2026-12-25; exploration + feature, `refine/` 1.001x, defaults unchanged): new **WP-144** (f = 0 at the root; owner: before RP-9) → ready, next.
"From WP-129" in RP-9, WP-111; hygiene AH, Documentation backlog AO; LESSONS: 5 dropped lines + 2 notes. Rule-7 counter stays 2. Numbered ranks unchanged.
After WP-144 (accepted 2026-12-26; feature, `refine/` 1.002x, 197 cases byte-identical): new **WP-145** (contributions of 0 are never refined; owner: before RP-9, because a new ranking changes the
refined grids that RP-9 profiles and WP-111 tunes) → ready, next. "From WP-144" in RP-9, WP-111; hygiene AI, Documentation backlog AP (AN corrected); LESSONS: 5 dropped lines + 1 note.
Rule-7 counter stays 2. Numbered ranks unchanged.

---

## WP-01 — SG quadrature: per-grid-point work
- **Location**: `combigrid/src/sgpp/combigrid/operators/quadrature/quadrature.cpp`
  (`quadrature_operator::processTensorGrid`, `getWeightForGP`, `getWeights`),
  `miscellaneous/data_scratches/quadrature_scratch.hpp`; uses
  `miscellaneous/iterators/tensor_grid_iterator.hpp`, `SourceFunc::evaluateNormalizedInPlace`.
- **Hypothesis**: for every grid point the operator rewrites all d coordinates (mutable iterator),
  maps them onto the domain (`tools::denormalizeDataVector`, exported, called through the PLT),
  recomputes the d-fold weight product (`getWeightForGP`, PLT call) and goes through
  `evaluateNormalizedInPlace`. The deltas operator already avoids this: map the 1D nodes of the
  tensor grid onto the domain once per tensor grid (scratch), iterate rows with dimension 0
  innermost and update only changed coordinates, keep the weight product of dimensions ≥ 1 per
  row (multiply the row sum once), call `SourceFunc::evaluate` directly.
- **Evidence**: profile `quad/sg/equi-exp/b0/d10/L4`: `denormalizeDataVector` 37 %,
  `processTensorGrid` 23 %, `getWeightForGP` 13 %, `evaluateNormalizedInPlace` 3 %, integrand
  16 %; ~555 instructions per grid point at IPC 2.2, almost no cache misses (instruction-bound).
  Micro: `micro/quad/process_tg/equi/b0/d10/L4` 72.5 ns/point vs. speed of light
  `micro/sol/quad_tg/equi/b0/d10/L4` 25.1 ns/point (2.9x); d5: 46.7 vs. 21.1 ns (2.2x).
- **Expected gain**: operator 1.8–2.5x for `quad/sg/*-exp|*-uq` at d ≥ 5, ~1.3x for the
  integrand-heavy `equi-sin`; also the quadrature phase of `mivec/*`.
- **Risk**: low. Summation order inside a tensor grid changes (row sums) → round-off level
  changes only (refcheck noise allowance). Keep zero-point tensor grids and d = 1 working.
- **Tests**: `tests/operators/quadrature/quadrature_test.cpp`; add pinning tests comparing
  `processTensorGrid` with a naive sum over `getGridPoint(idx)` for anisotropic grids, boundary
  offsets 0/1, shifted domains, every node family with a quadrature rule.
- **Micro**: `micro/quad/process_tg/*`, `micro/quad/process_all_tgs/*`, `micro/sol/quad_tg/*`.
- **E2E filter**: `^quad/sg/|^mivec/`
- **Functional change**: none. **Dependencies**: none.
- **Result (accepted 2026-10-25)**: rows along the first multi-node dimension, nodes premapped
  per tensor grid, 1-node dimensions folded into constant factors. quad/sg 22.30 → 9.41 s,
  mivec 9.27 → 6.39 s (15.8 s saved, 2.0x over 17 cases); d10 b0 3.5x, b1 d15/d20 4.4/4.7x,
  equi-sin d7 1.45x; micro now 0.86–0.88x of the old speed-of-light loop; refcheck 104/104 OK.

## WP-02 — DSG quadrature: per-delta-tensor-grid overhead at high d
- **Location**: `operators/quadrature/deltas_sparse_grid_quadrature.{hpp,cpp}`
  (`compSubTrie`/`appendSubTrieChildren`, `prepareDeltaTensorGrid`), `comp1DWeights` and the
  `CTCoeffTrie` construction (serial, before the parallel region),
  `miscellaneous/data_scratches/delta_quadrature_scratch.hpp`.
- **Hypothesis**: with boundary offset 1 at high d most delta tensor grids have very few points
  (level 0 has one node), but each one builds its own sub-trie of all tensor grids ℓ ≥ m
  (recursive, `push_back` into per-depth vectors) and maps its nodes; the per-tensor-grid work
  dominates. Reuse sub-tries between consecutive delta grids (sort/visit order), precompute what
  depends on m only partially, avoid reallocation; parallelize or speed up the serial
  preparation (0.29 s single-threaded at d20 L6).
- **Evidence**: profile `quad/dsg/equi-exp/b1/d20/L6`: `appendSubTrieChildren` **63 %**,
  `processDeltaTensorGrid` 23 %, integrand 7 %; ~1600 instructions and ~1.5 cache misses per grid
  point. Micro `micro/dsg/process_delta_tg/equi/b1/d20/L6` 665 ns/point vs. 28 ns/point for a
  large delta grid at d10; `micro/dsg/prepare/equi/b1/d20/L6` 0.29 s (serial); e2e
  `quad/dsg/equi-exp/b1/d20/L6` 6.8 s, `.../b1/d15/L7` 4.0 s.
- **Expected gain**: 1.5–3x on `quad/dsg/*/b1/d15|d20`.
- **Risk**: medium (trie logic; existing tests in `tests/operators/quadrature/delta_quadrature_test.cpp`
  cover sub-tries and global weights).
- **Tests**: existing delta quadrature tests (Sub_Trie_Of_Delta_Tensor_Grids,
  Global_Weights_Of_Delta_Grid_Points, Matches_Quadrature_*); extend for b1 at d ≥ 8.
- **Micro**: `micro/dsg/process_delta_tg/equi/b1/d20/L6`, `micro/dsg/prepare/equi/b1/d20/L6`.
- **E2E filter**: `^quad/dsg/`
- **Functional change**: none. **Dependencies**: none.
- **From WP-11**: with gcc-nosi `appendSubTrieChildren` is still 64 % of `quad/dsg/equi-exp/b1/d20/L6`
  (16 threads; Clang ThinLTO 66 %, 11 % more cycles there); quad/dsg is the largest group
  (26.3 s with gcc-nosi), so WP-02 stays the top optimization candidate.
- **From WP-14** (strict aliasing on): the dsg trie functions are uniformly ~5 % slower
  (quad/dsg 0.970x; `quad/dsg/equi-exp/b1/d20/L6` 6.67 → 7.03 s). Measure the rewrite under the
  final flags; fix code generation at the source level (re-adding `-fno-strict-aliasing` per file
  would be a flag change → owner).
- **From RP-1**: `appendSubTrieChildren` **64.8 %** (b1 d20 L6) / **44.4 %** (b1 d15 L7) +
  `compSubTrie` 0.9 / 1.3 % + `updateCoeffSums` 13.3 / 19.9 % (per-trie work too) → per-delta-grid
  trie work **79 / 66 %**; serial preparation 0.29 s. Scope therefore includes `updateCoeffSums`
  and the serial preparation. e2e rp-1: b1 d20 L6 7.04 s, b1 d15 L7 4.09 s (0.962x / 0.968x of
  baseline, WP-14). Expected **4.1–5.5 s** (trie work ≈ 5.6 s at d20, 2.7 s at d15; 2–3x on it).
  Memory: per-thread sub-trie vectors (`appendSubTrieChildren` push_back, cpp:109) 154 MiB (d20,
  51 % of the heap peak, RSS 329 MiB) / 102 MiB (d15, RSS 233 MiB): not materializing one
  sub-trie per delta grid per thread saves most of it; a sub-trie cache could raise the peak
  (report it).
- **From WP-20** (accepted): `appendSubTrieChildren` now reads the grandchild range and leaf
  coefficient from local spans (b1 d20 1.076x, d15 1.068x; e2e b1/d20/L6 6.52 s, b1/d15/L7
  3.83 s) → the WP-14 note above is resolved, no `FlatNestedVec` UB. The trie work is bound by
  the mispredicted `lower_bound` branch on `child->lvl` (29 % of the function's cycles) and
  `push_back`/recursion overhead, not by container access. Keep views/spans local wherever a loop
  `push_back`s `TrieNode`s (their `const double*` field aliases the container's `T*`) or recurses;
  hot code takes `nodesOfDepth()` once (`CTCoeffTrie::childBegin/childEnd` only outside hot
  loops); chained element writes need no workaround. The per-call `context.weights1D[dim]` view
  (≈ 6 loads) could become per-delta-grid precomputed data. New micro cases
  `micro/dsg/sub_tries/equi/b1/d20/L6/s256`, `.../b0/d10/L7/s16` (`compSubTrie` for every s-th
  delta grid). Expected now **≈ 3.8–5.0 s** (trie work ≈ 5.1 s at d20, 2.4 s at d15; 2–3x on it).
- **Result** (accepted 2026-10-29, summary `summaries/WP-02-dsg-trie-work.md`): pruning by
  `CTCoeffTrie::Node::maxSuffixLvlSum`, radix (MSD) trie construction, projected sub-trie over the
  multi-node dimensions (`tools::ProjectedSubTrieBuilder`, double-double coefficient sums).
  quad/dsg 26.14 → 17.91 s (1.46x, −8.23 s): b1 d20 5.34x, b1 d15 3.14x, b0 1.01–1.05x (b0
  results bitwise unchanged); memory b1 −110 / −81 MiB, b0 +1.9…+6.4 MiB; refcheck OK.
  Follow-ups → WP-04 (TrieNode size, row-loop placement), WP-17, WP-18, new WP-21.

## WP-03 — Downwards closure of multi-index sets
- **Location**: `tools/downwards_closedness.hpp` (`genMIVecDownwardsClosure`), helpers in
  `tools/paretoMaxima.*`, `tools/multiindex_bounding_box_generation.*`,
  `tools/multiindex_domination.*`; called by `MIVecSGGenInstr` and `LvlMIVec::downwardsClosure`.
- **Hypothesis**: the closure scans the whole bounding box ∏(max_k + 1) and tests every box point
  against all Pareto maxima, O(|box| · |P| · d), which explodes with d although the closure is
  small. Generate the closure directly from the Pareto maxima (e.g. predecessor enumeration with
  a hash set / per-maximum box enumeration with deduplication), O(|closure| · d) up to hashing.
  **Keep the output order** of the current implementation (sort if necessary): the order of the
  multi-indices (and thus of the tensor grids) is observable; changing it needs the owner.
- **Evidence**: profile `mivec/sg/cc-exp/b1/d20/S7/n300`: `genMIVecDownwardsClosure` 96 %
  (d10: 50 %); e2e generation 1.37 s (d10), 1.79 s (d15), 1.90 s (d20) at 16 threads (scales
  only 6.1x from 1 thread); micro `micro/mivec/downwards_closure/d10/S10/n300` 593 ms single
  threaded for 3 522 closure elements (168 µs each).
- **Expected gain**: generation ≥ 10x at d ≥ 10 (≈ 4.8 s of the e2e suite).
- **Risk**: low–medium (correctness of the closure; tests exist in
  `tests/multiindex_vector/multiindex_vector_downwards_closure_test.cpp`).
- **Tests**: closure tests (incl. order), refcheck `closureSize`/`closureCoeffHash`.
- **Micro**: `micro/mivec/downwards_closure/*`, `micro/mivec/ct_coeffs/*`.
- **E2E filter**: `^mivec/`
- **Functional change**: none if the order is preserved. **Dependencies**: none.
- **From WP-11**: Clang ThinLTO generates MI sets 1.4–1.9x faster than GCC (e2e mivec d20/d15/d10
  1.60x/1.47x/1.29x; micro `downwards_closure` 1.23–1.42x, `complete_mis_with_coeffs` 1.57x).
  Compare the generated code of the dominance/closure loops: a source-level change may give GCC
  the same (in addition to the algorithmic change).
- **From the progress report (2026-10-26)**: mivec `generation` at d15/d20 was faster on the old
  master 3ffe4d382 (1.56/1.66 s) than at baseline (1.79/1.90 s); RP-1 locates the cause.
- **From WP-14** (strict aliasing on): `genMIVecDownwardsClosure` 11–19 % slower (instructions
  +3.9 %, cycles +23 %, IPC 2.07 → 1.75; micro `downwards_closure` 0.94–0.96x; e2e generation
  d15 1.68 → 2.07 s, d20 1.88 → 2.07 s; mivec 0.886x). The rewrite replaces this loop anyway;
  measure under the final flags (flag changes → owner).
- **From RP-1**: `genMIVecDownwardsClosure` **78.6 / 96.6 / 97.6 %** at d10/d15/d20; generation
  5.65 s (11 % of the suite). Cause of the old master's advantage (rp-1 generation 1.33–1.46x
  slower): `tools::mi_view::lessEqualInEveryDim` (via `miVecDominatesMI` → `operator>=`), which
  GCC 15 compiles to an AVX2 early-break loop with an alignment-dispatch prologue (IPC 1.76 vs.
  2.11–2.48); present since the MIView refactor (baseline), amplified by WP-14
  (`results/RP-1/mivec-master-vs-rp-1.md`). First step / fallback: a scalar early-exit dominance
  test (or `#pragma GCC novector`) restores master speed, **−1.55 s** (d10 0.48, d15 0.52, d20
  0.55 s), a few lines. Expected total **≈ 5.1 s**. Memory nil.
- **From RP-2** (accepted): `genMIVecDownwardsClosure` **77.5 / 96.1 / 97.2 %** at d10/d15/d20;
  mivec 6.35 s, generation 5.10 s, closure ≈ 5.06 s; e2e totals d10/d15/d20 1.90 / 1.89 / 1.83 s.
  Generation is 1.06–1.13x faster than at rp-1 with unchanged source: LTO compiled the OpenMP
  closure function differently (8.3 → 11.0 KB, −2 % instructions, IPC 1.76 → 1.94; same AVX2
  alignment-dispatch loop), i.e. the vectorized dominance test is fragile (13 % swing from
  unrelated changes). Expected **≈ 4.5 s**; the scalar early-exit first step ≈ −1.0 s and makes
  the speed independent of LTO decisions elsewhere. Front-end stall cycles 4.1 % of the closure
  loop (alignment candidate; upper bound = stall share). Micro (1 thread):
  `micro/mivec/downwards_closure/d10/S10/n300` 621 ms, `.../d20/S6/n100` 21.1 ms,
  `micro/mivec/ct_coeffs/d10/S12/n1000` 15.6 ms. Memory nil.
- **Result** (accepted 2026-10-29, summary `summaries/WP-03-downwards-closure.md`): recursive
  enumeration over the dimensions (last dimension outermost; generators = all input MIs) yields
  the closure directly in colexicographic order (= old order, pinned by new tests), serial, no
  dominance tests / hashing / sorting; plus `#pragma GCC novector` in
  `tools::mi_view::lessEqualInEveryDim` (GCC ≥ 14; now only affects `paretoMaxima()` and view
  `<=`/`>=`, micro `pareto_maxima/d20` 1.36x; kept by the owner). mivec 6.32 → 1.24 s (5.08x,
  −5.08 s): d10 3.87x, d15 71x, d20 531x, d5 noise; generation d10/d15/d20 7.5 / 2.4 / 1.3 ms;
  memory geomean 0.992, 0 flags; refcheck OK. Not kept: Pareto maxima as generators, exact
  sizing (STATUS "Do not retry"). Follow-ups → WP-31; OpenBLAS share → WP-10.

## WP-04 — DSG quadrature: row loop
- **Location**: `deltas_sparse_grid_quadrature.hpp` (`forEachGPWithGlobalWeight`,
  `compRowWeights`, `updateCoeffSums`), `processDeltaTensorGrid`.
- **Hypothesis**: the row loop calls the source function through `std::function` per point with a
  `DataVector`; row weights are recomputed per row over all leaf trie nodes. Check vectorization
  of `compRowWeights`, hoisting, and the cost split between weights and calls.
- **Evidence**: profile `quad/dsg/equi-exp/b0/d10/L7`: `processDeltaTensorGrid` (inlined loops)
  41 %, integrand + `exp` 47 %; ~218 instructions per point; micro
  `micro/dsg/process_delta_tg/equi/b0/d10/L7` 27.7 ns/point.
  Upper bound ≈ 1.9x (integrand share); realistic 1.2–1.4x.
- **Expected gain**: 1.5–3 s on `quad/dsg/*` at d ≥ 7.
- **Risk**: low–medium. **Tests**: delta quadrature tests. **Micro**: `micro/dsg/process_delta_tg/*`
  (add a speed-of-light case). **E2E filter**: `^quad/dsg/` · **Functional change**: none.
- **Dependencies**: after WP-02 (same files; re-profile in between). From WP-01: delta grids at
  b1 have the same 1-node dimensions; iterating only the multi-node dimensions should carry over.
- **From RP-1**: b0 d10 L7 row loop vs. integrand: equi-exp **44.8 % vs. 50.5 %**, cc-uq
  **35.0 % vs. 61.1 %**; inside the loop `updateCoeffSums` 15.0 / 11.8, `compRowWeights` 9.1 / 6.4,
  row + advance 9.2 / 7.4, `std::function` call 4.6 / 3.9 % (rows are short; per-row work over all
  trie nodes). The loop is ≈ 6.1 s of the four b0 d7/d10 cases (d7 shares assumed as at d10).
  Target: SG-kernel parity (215 → ≈ 152 instructions/point, 27.8 vs. 21.8 ns/point). Expected
  1.5–3 s. Memory nil. The `std::function` part belongs to WP-17.
- **From WP-20**: strict aliasing still costs ~1 % on `quad/dsg/equi-exp/b0/d10/L7` (row loop:
  `updateCoeffSums`/`compRowWeights`, no `FlatNestedVec`; 0.990 [0.985, 0.994] vs. the same
  source with `-fno-strict-aliasing`). Attribute with `toolchain.py build gcc-nsa` (judged flags
  + `-fno-strict-aliasing`) and fix at the source level (flag changes → owner).
- **From WP-02** (accepted): rows now run along the first projected (multi-node) dimension, and
  the row odometer and `updateCoeffSums` touch only those dimensions. At b0 every dimension is
  projected, so the b0 row loop computes bitwise what it did before. `forEachGPWithGlobalWeight`
  is `[[gnu::aligned(64)]]`: unaligned, the b0 loop varied by ±3–4 % with unrelated changes, so
  part of WP-02's b0 gain (1.4–4.6 %) may be placement. b0 cases are now ≈ 15.5 of quad/dsg's
  17.9 s (RP-2 updates the shares). Memory (secondary goal, same data the loop reads): WP-02
  added 6 b0 `MEM+` (+1.9…+6.4 MiB, slot arrays on top of `trieNodes` plus the transient level
  copy of the trie construction). Shrinking `TrieNode` 24 → 16 B (32-bit weight offset and
  `childEnd`) should offset most of it and may help the row loop's cache use. A 32-bit `order`
  array in the serial `CTCoeffTrie` construction would also help. Include both and report
  memory per case.
- **From RP-2** (accepted): shares unchanged. b0/d10/L7 row loop vs. integrand: equi-exp
  **43.1 / 52.5 %**, cc-uq **32.8 / 63.6 %** (d7 row loop 42.9 / 33.9 %). Inside the loop (equi /
  cc): `updateCoeffSums` 14.4 / 10.9, `compRowWeights` 11.6 / 8.3, row + advance 9.4 / 7.4,
  `std::function` call 5.3 / 4.4 (+ `_M_invoke` 1.4 / 1.2), lambda 2.4 / 1.9 %. The row loop
  costs 5.53 s over the b0 d7/d10 cases, of which per-row trie work ≈ 3.3 s. Micro
  `micro/dsg/process_delta_tg/equi/b0/d10/L7` 26.12 vs. SG kernel `process_tg/equi/b0/d10/L4`
  21.84 ns/point → parity ≈ 2.1 s. **Expected 1.5–2.5 s.** Not front-end-bound (0.7 % stall
  cycles). Memory: per-thread builder arrays 13.5 MB of the 24 MB heap at b0 d10 → `TrieNode`
  24 → 16 B ≈ −3 MB per b0 case (vs. baseline 6 b0 `MEM+`, +1.2…+5.8 MiB).
- **From WP-23**: no cross-library (`libsgppbase`) cost on the DSG row path; estimate unchanged.
- **From WP-29b**: the row loop is now `forEachGPWithGlobalWeight` inside the template
  `sumWithGlobalWeights<ValueType>` (`tools/operators/quadrature/deltas_sparse_grid_quadrature_tools.cpp`);
  changes must keep both instantiations (scalar / vector) correct and 64-byte aligned. Candidates:
  the loop takes its functor by reference, so after every opaque `evaluate` it reloads the closure
  fields and the scalar accumulator lives in the caller's frame → pass the functor by value / keep
  the accumulator in a register. `updateCoeffSums` must stay LTO-inlinable into the scalar
  instantiation (header-inline; V1 in the .cpp: e2e 0.992x). Placement: LTO inlining in the DSG
  unit shifts with unrelated code size; if b0 shifts, check op-cache misses and whether
  `ProjectedSubTrieBuilder::childBlock` is still inlined into `addChildren` (`[[gnu::always_inline]]`
  candidate).
- **Result** (summary WP-04, 2026-11-03): **rejected** by the owner (gain does not justify the
  block loop + `unroll 1` pragmas; the `SourceFunc` calls (WP-17) come first). Measured: blocks
  of rows (all nodes of projected depth 1) with single-pass block weights + `unroll 1`: quad/dsg
  1.023–1.060x, sum 17.758 → 16.969 s (1.047x), memory 1.004, bitwise results; exp case IPC 3.8
  (throughput-bound), 227 → 209 instr/point; row loop with constant integrand 118 → 98. Parts:
  a) single-pass row weights needs b) header-inline `compRowWeights` (−7 instr/point together,
  ≈ 1/3 of the gain, no pragmas → WP-44); blocks / `unroll 1` only pay together. `TrieNode`
  16 B: −3 MiB at b0, b0 0.982x (`trienode16.patch`). `-fno-strict-aliasing` now 0.955–0.965x
  (WP-20 remainder closed). Kept: tests `Global_Weights_Of_Delta_Grid_Points_Boundary_Offset_0`,
  `vector_delta_quadrature/Outputs_Equal_Scalar_Quadrature_Boundary_Offset_0`, micro
  `micro/dsg/row_loop/equi/b0/{d7/L10/s64,d10/L7/s256}` (constant integrand: loop + dispatch) and
  `micro/dsg/process_delta_tgs/equi/b0/d10/L7/s256`. Re-apply: `results/WP-04/block-loop.patch`.

## WP-05 — SG quadrature at low d: CC 1D weights and per-thread scratch (incl. RP-1 NEW-A)
- **Scope after RP-1** (owner 2026-10-28: NEW-A merged into WP-05, runtime rank kept): (a) CC 1D
  weights once per (rule, #nodes) per `quadrature()` call and fewer `genWeightsFFT` temporaries;
  (b) per-thread scratch grown on demand / without zero-fill. The many-small-grid part is
  obsolete (per-tensor-grid costs < 1 % at b1 d15/d20).
- **Location**: `quadrature.cpp` (`getWeights`, `mapNodesOntoDomain`), `quadrature_rules/default_rules/clenshaw_curtis_quadrature_rule.cpp`
  (`genWeightsInplace` allocates and runs an FFT per call), `tools/operators/quadrature/quadrature_utilities.cpp`,
  `QuadratureScratch` (ctor; `nodesPerDim` quadrature_scratch.hpp:47, `weights1D`),
  `miscellaneous/data_scratches/delta_quadrature_scratch.hpp` (same pattern).
- **Hypothesis**: 1D weights depend only on (quadrature rule, number of nodes) but are recomputed
  for every tensor grid and dimension (CC: FFT + ~6 allocations per call). Precompute per
  dimension and level once per `quadrature()` call (as `comp1DWeights` does for the deltas
  operator) and look them up.
- **Evidence**: `micro/quad/process_tg/cc/b0/d2/L16` 81.2 ns/point vs. equi 33.6 ns/point (CC weights
  of a 131073-node dimension); profile `quad/sg/cc-uq/b0/d2/L20`: Eigen FFT 9 % + `genWeightsFFT`
  2 %; `micro/quad/process_all_tgs/equi/b1/d20/L4` 134 ns/point vs. 72.5 ns/point in a large grid.
  Also: `quad/sg/equi-exp/b0/d2/L20` scales only 6.6x (41 grids for 16 threads; no parallelism
  inside a grid) — load balancing at low d belongs here or into a follow-up WP.
- **Expected gain**: 1.1–1.4x on `quad/sg/cc-*` at d ≤ 3 and on many-small-grid cases (b1 d15/d20).
- **Risk**: low. **Tests**: quadrature tests + CC rule tests. **Micro**: `micro/quad/process_tg/cc/*`,
  `micro/quad/process_all_tgs/*`, `micro/quadrule/cc_weights/*`. **E2E filter**: `^quad/sg/|^mivec/`
- **Functional change**: none. **Dependencies**: WP-01 accepted (same function).
- **From WP-01 (after its change)**: `micro/quad/process_tg/cc/b0/d2/L16` 66 ns/point vs. equi
  ~34 ns/point (per-grid CC weight computation) → cache 1D weights per (rule, #nodes);
  `process_all_tgs/equi/b1/d20/L4` 27.9 ns/point vs. 21.6 at b0/d10 (many small grids).
- **From RP-1 (weights)**: `quad/sg/cc-uq/b0/d2/L20` (1.19 s): CC 1D weights **36 %** (1 thread
  44 %; Eigen kissfft 14.5 %, twiddles 6.2 %), scratch zero-fill + page faults 10.7 %, integrand
  ≈ 31 %; scales only 4.2x. Expected 0.4–0.6 s (cc d2/L20 only); memory up to −300 MiB (CC FFT
  temporaries ≈ 360 MiB at the peak).
- **From RP-1 (scratch, NEW-A)**: every thread allocates `weights1D` and `nodesPerDim` in each
  `quadrature()` call with `sparseGrid.getMaxTGSumOverGPCntsPerDim()` doubles and zero-fills
  them (`DataVector(n)`): 2 × 16 × 16.8 MiB = 537 MiB at d2/L20 (heaptrack; the WP-01 `MEM+`:
  `nodesPerDim` +268 MiB); ≈ 525 MiB of fresh pages per call (4.0e5 page faults over 3
  pipelines), 10.7 % (cc) / 17.8 % (equi) of the samples. Only the threads processing the
  largest grids need the full size; 1-thread peaks 137 / 298 MiB. `DeltaQuadratureScratch` has
  the same pattern (2 × 7.9 MiB at `quad/dsg/equi-exp/b0/d3/L16`). Expected: runtime −0.07 / −0.13 s,
  memory equi d2 620 → ≈ 120–270 MiB, cc d2 1079 → ≈ 580–730 MiB (before the weights part),
  cc d3 −4 MiB; a few lines, no API change.
- **E2E filter (RP-1)**: `^quad/|^mivec/`; report the `MEM-` cases.
- **From RP-2** (accepted): shares unchanged (CC d2 weights ≈ 24 % + kernel 21.9 %). Peaks: sg cc
  d2 1072, sg equi d2 620 MiB (scratch 537 + CC FFT 361 + nodes 101 MB; nodes → WP-18). The same
  on-demand pattern applies to `DeltaQuadratureScratch` (15.7 MB zero-filled per thread; dsg b0 d3
  peak 63 MiB): include it. Expected 0.5–0.8 s (d ≤ 3) unchanged; the largest memory lever.
- **From WP-23**: the sg d2 `DataVector(n, 0.0)` samples (2.2 / 3.0 %, cc-uq / equi-exp L20) are
  zero-fill + page faults of the per-thread scratch, not call overhead (part (b)). Allocate the
  scratch per thread on its own cache lines (WP-32's rule) so it stays safe if WP-33 changes
  base's allocator.
- **From WP-29a**: `quadrature_utilities.cpp` is now `tools/operators/quadrature/quadrature_tools.cpp`.
  The CC FFT weights (n ≥ 65) change bitwise (up to 16 ulp in some weights) whenever LTO recompiles
  them after an unrelated library change (WP-24/25/29a); identical sources give identical weights.
  If (a) rewrites the weight computation, note whether explicit FMA / unfused code there would make
  them reproducible (optional; no requirement). `micro/quadrule/cc_weights/n1025` is the stick.
- **From WP-52**: the row part of `QuadratureScratch` is now `misc::WeightedSumScratch`
  (`tools/operators/weighted_sum/`), `DeltaQuadratureScratch` → `misc::DeltaWeightedSumScratch`.
- **From RP-4** (accepted 2026-11-13): `quad/sg/cc-uq/b0/d2/L20` (1.24 s): CC weights ≈ 25.2 %
  (kissfft 14.5, `genWeightsFFT` 3.3, sincos/cos 5.1, `cexp` 1.1, resize/memmove 1.2) = 0.31 s;
  kernel page faults / zero fill 23.3 % + `DataVector` 2.2 % = 0.33 s (cc) + 0.09 s (equi d2);
  libgomp + OpenBLAS 0.18 s (→ WP-19). Micro `quad/process_tg/cc/b0/d2/L16` 63.4 vs. equi 15.2
  ns/point. Expected **0.5–0.7 s** (d ≤ 3). Peaks unchanged: equi d2 620 MiB, cc d2 1079 MiB.
  Owner 2026-11-13: runs before WP-49.
- **Relation to WP-18 / scope** (owner 2026-11-13): at sg cc d2 the peak 1079 MiB = per-thread
  scratch ≈ 537 MiB (`nodesPerDim` ≈ 268 + `weights1D` ≈ 268) + CC FFT temporaries ≈ 361 MB + per-TG
  node lists ≈ 101 MB. WP-18 now stores each distinct 1D node list once per sparse grid, **already
  mapped to the domain**, so the operators read nodes from the grid and the per-thread `nodesPerDim`
  copies go away there. Owner: **WP-18 first**; WP-05 then covers only the weights: (a) CC weights
  once per (rule, #nodes) per `quadrature()` call in a table shared by all threads (`weights1D` →
  pointer; domain-width scaling per call), fewer `genWeightsFFT` temporaries; DSG `comp1DWeights`
  as the model. Expected ≈ 0.31 s + the `weights1D` zero fill (d ≤ 3); memory ≈ 361 MB + ≈ 268 MiB at
  sg d2. Re-size from the WP-18 summary.
- **From WP-18** (accepted 2026-11-15): nodes are read from the grid's `NodeTable` (domain) — no
  `mapNodesOntoDomain`, no `nodesPerDim` scratch any more; weights are computed on the unit table
  (`getUnitNodeTable()`, rows shared by dimensions with equal `NodeGenFunc*` + `Lvl2GPCntFunc`;
  row = `firstRowOfDim[dim] + lvl`, `maxLvl` from the table). Peaks now: sg equi d2 L20 346 MiB
  (mostly 16 × 16.8 MiB per-thread `weights1D`), sg cc d2 L20 873 MiB (+ CC FFT temporaries ≈
  361 MB); WP-18 took ≈ 0.09–0.1 s of the d2 zero fill (nodes half). Key the shared weight table by
  (quadrature rule, unit-table row) or (rule, #nodes); scale by the domain width per dimension.
  Generate rows in parallel, each by the thread that fills it (WP-18: a flat buffer zero-filled
  serially cost 27 → 81 ms at d2 L20). Re-sized expectation: ≈ 0.31 s CC weights + ≈ 0.1–0.2 s
  `weights1D` zero fill / page faults (d ≤ 3); memory up to −268 MiB (equi d2) / −(268 + 361)
  (cc d2). Check `DeltaWeightedSumScratch` for remaining zero-filled per-thread buffers.
- **Result** (summary `WP-05-cc-weight-table.md`): **accepted** by the owner 2026-11-15 (commit
  pending). `misc::QuadWeightTable` (one weight list per unit-table row, filled lazily by the first
  thread that needs it: acquire load + `std::call_once`; lives for one `quadrature()` call;
  `QuadratureContext` = `{sparseGrid, weightTable}`); `WeightedSumScratch::weights1D` → `weightsOfDim`
  (nDim pointers); SG interpolation keeps its buffer as `GlobalInterpScratch::basisValues`; CC rule
  writes in place (Eigen `HalfSpectrum`, temporaries b + B(m+1)); `getQuadRulesForTensorGrid` /
  `getQuadRulesForAllDims` removed. cc d2 L20 1.555x (−460 ms), e2e 1.010x, memory 0.938 (sg cc d2
  862 → 310 MiB, equi d2 342 → 110 MiB); `quad/dsg/cc-uq/b0/d10/L7` 0.978 = placement (→ RP-5).
  Optimized CC weights differ at round-off (FMA contraction; `-ffp-contract=off` would make them
  build-independent: owner 2026-11-15 "not now"). Follow-ups → WP-56 (largest-row FFT on the
  critical path), WP-57 (remaining zero-filled per-thread buffers), hygiene backlog G.
- **Status**: accepted (2026-11-15; commit pending).

## WP-06 — Global interpolation: operator overhead
- **Location**: `operators/global_interpolation/global_interpolation.cpp`.
- **Hypothesis**: per tensor grid and query point the operator regenerates the 1D nodes
  (`genNodes`, allocation + `cos` for CC although the tensor grid stores them), assembles every
  grid point with `getGridPoint(idx)` (div/mod per dimension), maps it onto the domain per point,
  copies slices into fresh vectors, and `hasTrivialResult` scans all nodes per 1D call; one
  parallel region per query point over few tensor grids (`guided`) leaves threads spinning.
- **Evidence**: profile `interp/sg/cc/b0/d5/L6/p64`: `denormalizeDataVector` 12 %,
  `getGridPoint` 11 %, `hasTrivialResult` 3 %, integrand (`cos`) ~52 %; `interp/sg/cheb1/b0/d5`:
  libgomp spinning ≥ 15 %. Micro `micro/interp/global_tg/cc/b0/d5/L6` 127 ns/point.
- **Expected gain**: 1.2–1.5x on `interp/*` (integrand-dominated).
- **Risk**: low. **Tests**: `tests/operators/global_interpolation/interpolation_test.cpp` (errors
  are checked relative to max |f|, see `maxAbsOfLinearFunc`). **Micro**: `micro/interp/global_tg/*`.
- **E2E filter**: `^interp/` · **Functional change**: none. **Dependencies**: none; re-assess the
  expected gain after the owner's decision on WP-09 (a batched API removes per-query-point work).
  From WP-01: the operator still calls `evaluateNormalizedInPlace` → `denormalizeDataVector` per
  point; WP-01's node premapping per tensor grid applies here.
- **From WP-11**: `-fno-semantic-interposition` (WP-13) removes the PLT calls of exported
  helpers (interp 1.065x); RP-1 re-measures the shares of `denormalizeDataVector`/`getGridPoint`.
  On `interp/sg/cc/b0/d10/L2/p8` Clang needs 32 % fewer cycles in `interpolateFirstDim` (34 vs.
  50 G): compare the generated code. Refcheck: `interp/sg/equi/b0/d2/L5/cos-shifted` WARNs on any
  FMA-placement change in the barycentric formula (owner 2026-10-25: tolerance stays; explain it).
- **From RP-1**: helpers now inlined into the callers. `interp/sg/cc/b0/d5/L6/p64`:
  `denormalizeDataVector` 6.8 %, `getGridPoint` 7.8 % (+ 2.8 % vector access), `hasTrivialResult`
  + `nearlyEqual` 2.4 %, libgomp 4.8 %; `.../d10/L2/p8` (1.99 s): 8.4 / 5.0 / 1.3 / 3.9 %;
  integrand 67–71 %. Expected 0.6–0.7 s (d ≥ 7 ≈ 0.4 s).
- **From RP-2**: unchanged (`interpolateFirstDim` 18.9 / 19.9 %). Alignment candidate:
  `interpolateFirstDim` at d10 has 2.8 % front-end stall cycles (upper bound of an alignment gain).
- **From WP-29c**: per-TG allocations in the global kernel (nodes, results, inputValues,
  `getInterpolationCntPerDim`) remain; kernel now `tools::global_interpolation::processTensorGridInternal`
  (LTO-inlined collapse steps; `interpolateFirstDim` no longer a profile symbol). interp cc d10 is
  op-cache-placement sensitive (±1–4 %; `aligned(64)` on the collapse templates made it worse:
  op-cache misses 2.6–3.0 M → 17–18 M). Scalar formulas unchanged; vector path shares the kernel.

- **From WP-36 planning** (owner 2026-10-31): runs only after WP-36 (exploration of both
  interpolation operators after WP-29c's changes); WP-36 re-scopes this entry.
- **From WP-36** (2026-11-11): still true, smaller: `getGridPoint` 5.7–8.5 %, mapping 0.6–0.9 %,
  regeneration ≤ 1.4 % (d2), `hasTrivialResult` 0.6–1.2 %, 2d + 3 allocations per TG. Sol kernel
  (premapped nodes, odometer, scratch reused) cc 1.12–1.24x = **0.64 s (d ≥ 7 0.42 s)**, within
  1.07–1.14x of the integrand floor. Owner 2026-11-11: the `SparseGrid` operator stays a
  per-TG CT (dedup only in the new DSG variant WP-45) → WP-06 stays as its own WP (kernel only),
  ready after WP-45.
- **From WP-45** (accepted 2026-11-12): new public virtual `InterpolationMethod::basisValues(pos,
  nodes, span out)` (weights of the values in the 1D interpolant; one pass in both barycentric
  formulas, vectorized in the optimized one). The session may check whether the per-TG kernel
  gains from it (basis values per dimension once per TG, then contraction) vs. the nested
  collapse; results change within round-off only (refcheck; the equi d2 WARN case).
- **Result** (accepted 2026-11-13, [summary](summaries/WP-06-global-interp-kernel.md)): kernel =
  1D basis values once per TG and dimension (`InterpolationMethod::basisValues`, from the stored
  nodes) + the quadrature row loop (`quadrature::sumOverRows`); one per-thread
  `misc::GlobalInterpScratch`; no per-TG allocations. `^interp/sg/` 5.671 → 4.205 s (1.35x); cc
  1.23–1.32x (above the 1.12–1.24x estimate: basis values also replace the per-slice formula),
  cheb1 / equi 2.96–5.33x; memory 0.975; refcheck WARN on the known equi d2 case only. Behavior
  change (owner 2026-11-13, option A: keep and document): inf / NaN at a grid point with an on-node
  query now gives NaN (0·inf), as the DSG operator; documented `@note`s. Not taken: option (B) fix
  unit-vector dimensions (old behavior independent of dimension order, n_k fewer evaluations at
  on-node queries; changes evaluation counts, DSG would differ) — only if the owner asks.
  Vector quadrature micro `process_tg_vec equi d10 L4 m1` 0.991x (out-of-line
  `sumOverRows<VectorValues>`; feature path) → WP-30.
- **Status**: accepted (2026-11-13).

## WP-07 — Generic barycentric formula: cache the weights
- **Location**: `operators/global_interpolation/methods/default_methods/barycentric_formula.cpp`,
  `tools/operators/global_interpolation/interpolation_methods/default_methods/barycentric_formula.cpp`.
- **Hypothesis**: `BarycentricFormula::interpolate` recomputes the O(n²) log-space weights on every
  1D call (equidistant and Chebyshev-1 nodes). Weights depend only on the node distribution:
  compute them once (per tensor grid and dimension in the operator, or cached per (node family,
  n)) and evaluate in O(n).
- **Evidence**: `micro/interp/barycentric_1d/generic/n65` 38 µs per call (577 ns/node) vs.
  optimized CC formula 0.38 µs (5.8 ns/node); profile `interp/sg/cheb1/b0/d5/L4/p64`:
  `barycentricFormulaWeights` + `log` 18 %. Grows quadratically with the level.
- **Expected gain**: small in the e2e suite (~0.2 s, sizes are small), large for higher levels
  with equidistant/Chebyshev-1 nodes. Cheap to do.
- **Risk**: low (thread safety of a cache; prefer computing per tensor grid in the operator, which
  may require an internal signature change of `InterpolationMethod` — internal, not public API).
- **Tests**: barycentric formula tests (`tests/operators/global_interpolation/interpolation_methods/...`).
- **Micro**: `micro/interp/barycentric_1d/generic/*`, `micro/interp/global_tg/cheb1/*`.
- **E2E filter**: `^interp/sg/(cheb1|equi)/` · **Functional change**: none.
- **Dependencies**: after or together with WP-06 (same call path) — master decides.
- **From WP-11**: `interp/sg/equi/b0/d2/L5/cos-shifted` WARNs whenever FMA placement in
  `BarycentricFormula::evaluateFormula` changes (Clang: error 1.6e-6 → 4.2e-6; pathological case,
  Lebesgue constant ~1e16). Owner 2026-10-25: tolerance stays; the summary explains a WARN.
- **From RP-1**: `interp/sg/cheb1/b0/d5/L4/p64`: `barycentricFormulaWeights` 9.0 + `log` 13.9 +
  `exp` 2.9 % + their allocations 5.5 %; libgomp 21.3 %; 1 thread: weights 34.3 % + allocations
  8.2 %. Expected ≈ 0.2 s (d < 7).
- **From RP-2**: unchanged (cheb1 weights 24.0 % [RP-1 25.8 %]).
- **From WP-36 planning** (owner 2026-10-31): runs only after WP-36 (exploration of both
  interpolation operators after WP-29c's changes); WP-36 re-scopes this entry.
- **From WP-29c**: the generic formula still computes its weights per 1D call; in the vector
  override (innerk) `BarycentricFormula` reuses the weights vector for the factors.
- **From WP-36** (2026-11-11): true and 2x the estimate: weights once per TG and dimension (or per
  node family and n) = **0.42 s** (cheb1 d3 10.3x, cheb1 d5 2.62x, equi d3 6.73x; all d < 7);
  removes 205k allocations per call (cheb1 d5) and most of these cases' libgomp share. Micro
  generic n9 / n65 90.1 / 572.5 → 1.24 / 1.29 ns per node with cached weights. Ready, cheap.
- **From WP-45** (accepted 2026-11-12): (1) the DSG `interpolate` calls the new
  `BarycentricFormula::basisValues` override per row; on equi its critical path is the largest
  row's O(n²) log weights (≈ 85 of 108 µs per call, `interp/dsg/equi/...`) → cache them for that
  path too (per-grid index `misc::DSGGlobalInterpIndex` holds the nodes per (dim, level)). (2) WP-45
  shifted the generic formula's code placement: `interp/sg/cheb1/b0/d5/L4/p64` 0.980x (8 rounds;
  identical function sizes, op-cache misses 38M → 101M) — this WP replaces that path; report it.
  E2E filter now `^interp/(sg|dsg)/(cheb1|equi)/`.
- **From WP-06** (accepted 2026-11-13): the SG operator now computes the generic weights once per
  TG and dimension (via `basisValues`): cheb1 d5 344 → 117 ms, cheb1 d3 183 → 34 ms, equi d3 51 →
  12 ms (most of this WP's 0.42 s is taken). Left: O(n²) log weights + allocation + the mutex in
  `getBarycentricFormula` per TG and dimension (cache per node family and n), and the DSG equi
  rows (point 1 above). The cheb1 d5 placement issue of WP-45 is gone with the replaced path.
  Expected gain: RP-4 re-sizes (≤ ≈ 0.1 s judged, est.).
- **From RP-4** (accepted 2026-11-13): ≈ 0.003 s judged (cheb1 d5: generic weights + `log` 1.1 %
  of 117 ms; dsg equi d3: weights' `log` ≈ 10 % of 6.5 ms). Demoted to just before WP-43; its value
  is for generic-family users at higher levels; may merge into WP-09.
- **From WP-73** (accepted 2026-11-18): SG `interpolate` keeps no cross-call data today; if WP-07 is
  done, its per-(dim, level) weights become a `GlobalInterpolationOptions`-controlled entry
  (`tools::cross_call::getOperatorData`, `memoryBytes()`, key per reuse condition).
- **From WP-88** (accepted 2026-11-28): the mutex-guarded per-family map in `getBarycentricFormula` is gone
  (one static, stateless `BarycentricFormula`; ≈ 2 ms of the "mutex per TG and dimension" part above is
  taken: interp/sg equi d3 1.116x, cheb1 d3 1.030x). The generic formula no longer knows its family → key
  a weights cache by the shared `NodeTable` row (rows are shared per family and n) or pass the family in.
- **From WP-94** (accepted 2026-12-18): the methods now take spans of `NodeStorage` lines (SG: `unitTG.nodesInDim`, DSG
  index: kept `NodeLine` handles) → a weights cache can be keyed by the line (lines are shared per family and count).
  Generic formula: `barycentricFormulaWeights` ≈ **85 % of the cycles** of `micro/interp/basis_values_sg/equi/b0/d3/L5`
  (libm `log` ≈ 62 %, the function 23 %; ≈ 295 µs per fill). New argument: WP-110 (R7, interpolation indicators) evaluates
  per-MI basis values / interpolants many times → the O(n²) weights would be paid per MI and dimension for equi / cheb1
  (removes the existing `TODO` in the code).
- **Decision** (owner 2026-12-18, option (a)): revived from on hold; a small WP-07 **before WP-110** (R7). **Type**:
  optimization — success = generic weights computed once per (node line) and reused across calls / TGs / rows (SG
  `fillBasisValues`, DSG index rows, scalar / multi-output `interpolate`, default `basisValues`), results bitwise or
  within refcheck OK (WARN case `interp/sg/equi/b0/d2/L5/cos-shifted` reacts to FMA placement in `evaluateFormula`),
  significant gain on the generic micro cases, no judged regression, thread-safe without a hot-path lock; design to
  serve WP-110's per-MI basis values. Cache place (node line / `NodeStorage` side data vs. method-side map keyed by the
  line vs. per-grid cross-call entry, WP-73 note) decided in-session (generic over per-family special cases). Rule 7:
  runs after **RP-8**, which re-sizes it. **Status**: **ready** (next after RP-8).
  Also: SG `interpolate` (`fillBasisValues`) calls the virtual `getInterpolationMethod` per point × TG ×
  dim; hoisting it per TG is now cheap (low priority, same path).
- **From RP-8** (accepted 2026-12-18; `results/RP-8/wp07-sizing.md`, `barycentric-scan.md`): generic weights cost
  **8.6 ns · n²** per 1D call (n = 65: 37 µs, 129: 144 µs, 1025: 9.0 ms) vs. **2.45 ns · n** with cached weights
  (18–3600x). Judged share ≈ **9 ms ≈ 0.01 s** (samples: cheb1 d3 25 %, equi d3 19 %, dsg equi d3 13 %, cheb1 d5 1.4 %).
  Micro: `basis_values_sg/equi` 87 % weights (≈ 7x possible), `…/cheb1` 78 % (≈ 4.5x), generic n65 37.6 µs vs.
  84.5 ns. WP-110 model: P · k · 2^k basis-value calls per candidate MI; generic weights dominate the tensor sum for
  k ≤ 2 (≥ 17x) and for k = 3 below n ≈ 26; k = 3, n = 65, P = 100: 89 ms (generic) vs. 0.4 ms (cached) per MI → the
  value of WP-07 is WP-110 and generic-family users at higher levels, not the judged suite. Beyond WP-07 (WP-110
  design input): (dimension, level, point) basis-value tables shared across MIs.
- **Session 2026-12-19: BLOCKED, no code change** (`summaries/WP-07-generic-weights-cache.md`, `results/WP-07/lookup-cost.md`).
  Reason: an `InterpolationMethod` gets only a span and cannot identify its node line; every design without a lookup by
  address needs a public interface change, and the cache place the owner chose needs infrastructure first (→ WP-136).
  **Owner decisions (in-session 12-18 / 19)**: caches stay separate, `NodeLine` gets no operator data; an internal class
  template for shared, immutable, lazily generated objects, every cache its own instance; not for the source-function
  cache; a **global cache for the barycentric weights** analogous to the global node storage; a function clearing all
  global caches, called by the protected `perf_e2e.cpp` too (approved).
- **Scope now (small WP on top of WP-136)**: global instance, e.g. `getGlobalBarycentricWeightCache()`; key (node family,
  inner node count, boundary choice), not an address; value = the n weights of `tools::barycentricFormulaWeights`
  (bitwise), generated from the nodes the caller holds (no query of the node cache); n ≤ 2 no entry; own retention
  threshold (weights cost O(n²), nodes O(n)). **Interface (owner approval in-session)**: one virtual with which a method
  fetches its prepared data for a node set + evaluation overloads taking it (`basisValues`, both `interpolate`);
  defaults = no data, so custom methods and the CC formula do no lookup; bare-span calls keep computing the weights.
  Handles outside the hot loops: SG `interpolate` one batch per call over the distinct (line, boundary choice) pairs;
  `misc::DSGGlobalInterpIndex` keeps them per row; WP-110 fetches per (dimension, level). Extra test: concurrent
  `interpolate` calls from user threads.
- **Measured (one run, no A/B)**: no locked lookup inside the TG loop (n = 63, 16 t: 223 ns with weights at hand vs.
  2.5–6.0 µs with a locked map); a `NodeStorage` hit costs 98 (unit) – 252 ns (unit / shifted) per key. **Master, to check
  in the session**: 8.6 ns · n² ≈ 77 ns at n = 3 and ≈ 420 ns at n = 7 → for the smallest lines a lookup costs as much as
  the weights; it pays there only through reuse across TGs / rows → measure tiny grids (few TGs, low levels, one point
  per call) as well as `basis_values_sg/*`, and choose the no-entry bound (n ≤ 2 or higher) from that.
- **From WP-136** (accepted 2026-12-19): recipe, compiled and bitwise in `results/WP-136/proto/use_cases.cpp`: instance of
  `misc::SharedCache`, key {family, inner count, boundary}, value `std::vector<double>`, cost n², policy like
  `misc::NodeLineCachePolicy` (static `cost`, `valueBytes`, `MIN_COST_FOR_CONCURRENCY`; `isRetained`). Pass the nodes the
  caller holds through the generator's key index; never query the same cache in a generator. Add the cache to
  `clearGlobalCaches()` + its test (`perf_e2e` needs no change). A hit costs ≈ 0.25 µs for 1 key → fetch per call, not
  per TG. A key with the family's address has WP-138's weakness (existing bug, custom families only; owner 12-19: unranked,
  not part of WP-07) → build the key so that WP-138's fix covers both caches, and document the restriction.
- **Status**: **accepted** (owner 2026-12-20; 43671da60). Result: HISTORY.md, `summaries/WP-07-barycentric-weight-cache.md`,
  owner decisions `results/WP-07/decisions.md` (caching hidden in `BarycentricFormula`; `getInterpolationMethod(n,
  includeBoundary)` returns a `shared_ptr`; cache public in C++ only; own threshold; key of three fields). Owner: needs
  polishing → WP-138 / WP-139. Open: slow mode of tiny grids at 16 t (LESSONS.md, no WP); SG `interpolate` builds the method table for all levels
  0 … L, also those without a TG with c ≠ 0 (d = 1: cold weights 4/3 of the needed work).

## WP-08 — Linear interpolation: corner loop
- **Location**: `operators/linear_interpolation/linear_interpolation.cpp`, `TensorGrid::getNeighborsForLinInterpolation`.
- **Hypothesis**: for each of the 2^d corners the weight and coordinates are recomputed in O(d)
  (`computeNeighborGPWithWeight`, not inlined), then mapped onto the domain per corner. Map the
  neighbor coordinates once per tensor grid, update weights/coordinates incrementally (Gray code
  or per-dimension factors), skip corners with weight 0.
- **Evidence**: profile `interplin/sg/equi/b1/d8/L5/p256`: `computeNeighborGPWithWeight` 17 %,
  `denormalizeDataVector` 11 %, integrand (`cos`) ~58 %; micro `micro/interplin/tg/equi/b1/d8/L5`
  185 ns per corner.
- **Expected gain**: 1.2–1.4x on `interplin/*`.
- **Risk**: low (skipping zero-weight corners changes the evaluation count → refcheck INFO;
  results unchanged). **Tests**: linear interpolation tests. **E2E filter**: `^interplin/`
- **Functional change**: none. **Dependencies**: none; re-assess after the owner's decision on
  WP-09. From WP-01: same per-point `evaluateNormalizedInPlace` path; premap the nodes.
- **From RP-1**: `interplin/sg/equi/b1/d8/L5/p256`: `computeNeighborGPWithWeight` 16.6 %,
  `denormalizeDataVector` 5.0 %; `.../d10/L5/p32` (2.47 s): 19.8 / 4.3 %; integrand 68–69 %.
  Expected ≈ 0.5 s (d ≥ 7 ≈ 0.45 s).
- **From RP-2**: unchanged (`computeNeighborGPWithWeight` d10 19.9 %, d8 16.5 %). Alignment
  candidate: front-end stall cycles 2.9 / 5.7 % of the interplin cases (4.6–6.3 % of the
  function's own cycles) → try `[[gnu::aligned(64)]]` on the corner loop (as WP-02's row loop).
- **From WP-29c**: corner loop is now the template `tools::lin_interpolation::sumOverCorners<ValueType>`
  (corner weight once for all m); `computeNeighborGPWithWeight` moved to the same tools file.

- **From WP-36 planning** (owner 2026-10-31): runs only after WP-36 (exploration of both
  interpolation operators after WP-29c's changes); WP-36 re-scopes this entry.
- **From WP-36** (2026-11-11): `computeNeighborGPWithWeight` 20.6 / 16.8 % (d10 / d8; out of line,
  d divisions per corner) + region 6.7 / 7.6 %. Re-scoped: map the 2d neighbor coordinates per TG;
  enumerate corners in Gray order or in index order with incremental updates (index order keeps
  the summation order bitwise); weight table by doubling (same factors, same order → bitwise
  weights). Measured interplin d5–d10 1.26–1.32x = **1.01 s (d ≥ 7 0.91 s)**, at the integrand
  floor. Replaces the alignment candidate (d10 op-cache misses 15.4 / 1000, 6.6 % front-end
  stalls). Base for WP-46. Location `tools/operators/linear_interpolation/linear_interpolation_tools.cpp`.
- **Owner 2026-11-11**: design choices are made in the WP; WP-46 (cross-TG corner dedup) is
  merged in as a prototyped and measured option — the owner decides on it with this WP's results
  (for global interpolation the owner kept the `SparseGrid` operator per-TG and put the dedup
  into a DSG variant, WP-45). Prompt 2026-11-11.
- **Result** (accepted 2026-11-11): `prepareCorners` / `weights1D` / `moveToCorner`, weight table
  by doubling over the first min(d, `WEIGHT_TABLE_MAX_DIM` = 10) dimensions, index order; per-TG
  sums / weights / points bitwise. interplin 4.525 → 3.506 s (d10 1.334x, d8 1.267x, d5 1.251x),
  memory 1.009, refcheck OK; kernel at the integrand floor (sol d10 191.9 vs. 178.1 µs). Dedup
  prototype (`perf_interp_explore.cpp`: `LinDedupIndex`, `runLinearDedup`) → **WP-47** (owner:
  option (c), DSG variant; the `SparseGrid` operator stays per-TG). Follow-ups → WP-47, WP-48,
  WP-38 (public `linear_interpolation.hpp` includes the internal scratch header + `constants.hpp`
  unused; `grids/tensor_grid.cpp:34` unused `sum` under NDEBUG), WP-30 (tg_vec d2 m4 / m8
  0.987–0.994x; vector d10 m1 1.04x of scalar), WP-32 (interplin d8 bimodal at 16 t in an
  identical binary: rounds 1.19–1.23 vs. 1.30–1.37 s, `results/WP-08/e2e-aa-d8.md`).

## WP-09 — Multi-point interpolation API (from D-1; proposal, owner decides after the results)
- **Source**: D-1. Owner, 2026-10-24: "Approve it as a work package. A new API can be considered
  if the performance gain is worth it. I will decide on this after having the results."
- **Location**: `operators/global_interpolation/global_interpolation.{hpp,cpp}`,
  `operators/linear_interpolation/linear_interpolation.{hpp,cpp}`, umbrella
  `combigrid/src/sgpp_combigrid.hpp`, bindings `combigrid/build/pysgpp/` (new declarations in
  bound headers are wrapped by SWIG automatically).
- **Hypothesis**: `interpolate` evaluates the source function at every grid point of every tensor
  grid for every query point (`interp/sg/cc/b0/d5/L6/p64`: 2.2e6 evaluations = 64 × ~34k SG
  points). A multi-point variant evaluates each tensor grid once and interpolates all query
  points from its value tensor; per query point only the d nested 1D interpolations remain.
  Design options (session compares, picks one, justifies): (a) batched free functions
  (points → values) processing tensor grid by tensor grid, stateless, memory = largest tensor
  grid + #points; (b) a surrogate object storing the values per tensor grid, memory = all SG
  points, reusable for later queries. Existing functions keep signatures and results.
  `interpolateLinear` probably evaluates only the 2^d corner neighbors per point and tensor grid
  (verify): batching then helps only through shared corners or whole-grid evaluation —
  quantify from the evaluation counts before implementing it there.
- **Evidence**: baseline single-point API: interp 6.6 s, interplin 5.0 s (d ≥ 7: 3.7 s / 4.4 s);
  integrand (`cos`) 52–57 % plus per-point assembly/mapping (`getGridPoint` +
  `denormalizeDataVector`) 23 % (`interp/sg/cc/b0/d5/L6/p64`) / 28 %
  (`interplin/sg/equi/b1/d8/L5/p256`, incl. `computeNeighborGPWithWeight`). Evaluation counts:
  ANALYSIS.md e2e table.
- **Expected gain**: only for callers of the new API: interp ≥ 2x on e2e-like cases, up to
  ~#points-fold for expensive source functions; interplin unknown until corner reuse is
  quantified. The existing e2e suite measures the old API and must not regress.
- **Measurement (deviates from the standard)**: the new API does not exist in the before
  snapshot. (1) Standard A/B `^interp/|^interplin/` on the existing cases: no regression.
  (2) Gain: an unprotected comparison benchmark (new micro cases or a separate driver, never
  `perf_e2e.cpp`) running the same problems/points as the `interp/*` and `interplin/*` e2e cases
  (from `perf_problems.hpp`), once as a loop over the single-point API and once with the new API,
  interleaved, ≥ 5 rounds, 16 threads; report speedup, evaluation counts and peak memory per case.
  (3) New-API results equal the single-point results within round-off on all interp/interplin
  reference cases.
- **Risk**: medium — public API surface (C++ and Python), parallelization changes (over points
  vs. tensor grids), memory of option (b).
- **Tests**: new: batched == single-point for several node families, boundary offsets 0/1,
  non-unit domains, anisotropic MI sets, d = 1, zero and one query points; existing interpolation
  tests unchanged.
- **E2E filter**: `^interp/|^interplin/` (no-regression check).
- **Functional change**: new public API, agreed as a proposal for this WP (owner decides after
  the results); existing API and results unchanged. Python bindings: expose if straightforward;
  the `SG_PYTHON=1` build must succeed in any case.
- **Dependencies**: none. Decides the value of WP-06/WP-08; WP-07 stays relevant either way.
- **From RP-1**: value unchanged — the integrand is 67–71 % per query point in interp/interplin
  (rp-1: interp 5.7 s, interplin 4.5 s). Coordinate with WP-17 (batched source-function
  evaluation) if both are adopted.
- **From WP-24** (accepted 2026-10-30): after WP-29 the multi-point API also takes a
  `VectorSourceFunc`: results points × m, per-TG value tensors node-major (m innermost), the
  `InterpolationMethod` m-overload (factors once per node, then output by output).
- **From WP-25** (accepted 2026-10-30): over p single-point calls interpolation evaluates each
  distinct point 34–499 times (2.2–7.8 within one call); the multi-point API removes this
  repetition structurally (values per TG once for all points), without a cache.

- **From WP-36 planning** (owner 2026-10-31): runs only after WP-36 (exploration of both
  interpolation operators after WP-29c's changes); WP-36 re-scopes this entry.
- **From WP-36** (2026-11-11): judged-suite gain 0 (single-point API). New-API callers: prototype
  (a) cc 6.3–10.6x, + dedup 7.6–12.9x; generic families 1.4–1.9x (19.5–58.8x with WP-07).
  Recommended design: surrogate on WP-45's value store (distinct × m × 8 B; cc d10 19.4 MB) instead
  of per-TG tensors (Σ nGP × 8 B = 81.6 MB). Interplin: corners per TG shared by query points only
  ÷ 1.07–2.97 → value mainly parallelism over points for tiny calls (d2 0.105 → ≈ 0.02 s, est.).
  Order: after WP-45. Owner 2026-11-11: "worth considering but whether this gets accepted
  depends on the achieved gains and how much complexity it adds" → ready (proposal), placed
  after WP-45 / WP-06 / WP-05 / WP-07; a design on the DSG (WP-45) is an option.
- **From WP-45** (accepted 2026-11-12): the DSG `interpolate` computes global weights W_p(x) per
  query point through the quadrature row loop; a multi-point DSG variant needs one evaluation pass
  for all points and W_p(x_q) per point (no value store needed if the points are processed in
  blocks against one value pass; memory: distinct × m × 8 B otherwise).
- **From WP-06** (accepted 2026-11-13): `interp/sg` cc runs at the integrand floor (L1 1.01–1.03x
  at d ≥ 5); the per-TG basis values could be computed per query point block against one value
  pass (same kernel). Judged gain still 0.
- **From WP-116** (owner O2, 2026-12-05): add to the scope: DSG `interpolate` with a **compensated combination** of the
  per-TG sums (scalar + vector; `compensatedSum(s)`, ≈ 2 ns/TG) → every operator's result storage-order independent in
  practice. Its result bits change once; expect refcheck WARN on the round-off-dominated `interp/dsg/equi/b0` d1 L6 /
  d2 L5 cases (owner-accepted kind, like `interp/sg/equi/b0/d2/L5`). Dependency: WP-117 (loops in storage order).
- **From WP-138** (accepted 2026-12-20): enabled by WP-139b: weights once per (dimension, level) in a per-grid table, many points on it; write the prompt against that state.

## WP-10 — Do not link Armadillo when Eigen provides the FFT (from D-3)
- **Source**: D-3. Owner, 2026-10-24: keep the WP; if it only reduces start-up times it is
  probably not worth implementing — decided after the results are measured. So: **measure
  first** (cold-start cost with and without the OpenBLAS pool, e.g. `OPENBLAS_NUM_THREADS=1`
  as a no-code proxy), implement only if the numbers are clearly above noise, and report the
  cost/benefit either way.
- **Location**: `base/SConscript` (`USE_EIGEN` / `USE_ARMADILLO` handling), FFT backend selection
  in `operators/quadrature/quadrature_rules/default_rules/clenshaw_curtis_quadrature_rule.cpp`
  (Eigen wins when both are set).
- **Hypothesis**: with `USE_EIGEN=1 USE_ARMADILLO=1`, `libsgppbase.so` links Armadillo → OpenBLAS
  although the FFT uses Eigen; OpenBLAS starts its thread pool in every process.
- **Evidence**: 5–18 % of the samples of cold single-pipeline runs (ANALYSIS.md); no effect on
  warm runs. After WP-01: OpenBLAS 6.9 % of the samples in the profile of
  `quad/sg/equi-exp/b1/d20/L5` (a 240 ms process): the share grows as the operators get faster.
- **Expected gain**: cold process start (short programs, Python scripts, tests); the warm e2e
  suite is expected unchanged (within noise).
- **Measurement**: linked libraries (`ldd`) before/after, wall time of repeated fresh processes
  of short e2e cases (and a Python import), A/B on a few short cases.
- **Risk**: other modules or the Python build may use Armadillo (check first); all four
  `USE_EIGEN`/`USE_ARMADILLO` combinations must still build and pass the tests.
- **Functional change**: build configuration (linking only), agreed in principle by the owner.
  No new flags. If other users of Armadillo make a clean change impossible: BLOCKED with options.
- **Dependencies**: none; lowest priority.
- **From RP-1**: warm e2e nil; process floor 10.2–10.6 MiB, of which ≤ 4.5 MiB from the
  Armadillo/LAPACK/OpenBLAS stack (old master without it: 6.0 MiB); OpenBLAS threads 4–9 % of the
  samples of short processes (`quad/sg/.../b1/d20/L5`, `.../d2/L20`).
- **From WP-03**: OpenBLAS (thread pool) 5.5 % of the samples of `mivec/sg/cc-exp/b1/d10/S12/n1000`
  (484 ms process) after the closure rewrite; the mivec d15/d20 processes now take 26 / 3.6 ms,
  so start-up costs dominate them.
- **From RP-3** (`results/RP-3/openblas-cold-start.md`): with `OPENBLAS_NUM_THREADS=1` the judged
  `total` is unchanged (0.97–1.02); the pool adds +63…+130 ms to the first operator call of every
  process (mivec d20 135.7 vs. 6.2 ms, interp d3 169 vs. 54 ms, dsg b0 d10 +67 ms; loading alone
  +2–3 ms): its 15 threads busy-wait after start, OpenMP barrier wake-ups then complete only every
  4-ms scheduler tick.
- **Status**: dropped (owner 2026-10-30): the cold-call latency is not worth the build change.
- **From WP-120** (2026-12-10): the pool now distorts judged numbers (mivec b1 d15 / d20 5–11x in affected processes)
  → revisited as exploration **WP-123** (owner).

## WP-11 — Toolchain measurement: GCC flags vs. Clang ThinLTO vs. Clang full LTO
- **Source**: D-2 and the owner's question on Clang vs. GCC. Owner, 2026-10-25: "create a
  toolchain measurement WP but please add a third configuration that measures Clang with full
  LTO (not ThinLTO). Please schedule this work package as the next work package."
- **Goal**: data for the owner's decision whether to change the judged toolchain/flags.
  Measurement only: SConstruct, `site_scons/`, `compileNormal.sh` and `perf.py` stay unchanged.
- **Configurations** (otherwise the judged configuration: `OPT=1 ARCH=avx2 USE_EIGEN=1
  USE_ARMADILLO=1`, `-march=native`; source = HEAD with WP-01):
  1. `gcc` — reference, = `perf.py build normal` (GCC 15.2, `-flto=auto`).
  2. `gcc-nosi` — + `-fno-semantic-interposition`.
  3. `gcc-nosi-bsym` — 2 + `-fno-plt` + `-Wl,-Bsymbolic-functions`.
  4. `clang-thin` — `COMPILER=clang` (Clang 21.1.8), `-flto=thin`, `-fuse-ld=lld`.
  5. `clang-full` — `COMPILER=clang`, full LTO (`-flto`), `-fuse-ld=lld`.
  Optional: the better Clang variant + `-fno-semantic-interposition` (Clang inlines exported
  functions by default; the flag adds direct calls).
- **Per configuration**: Boost tests (`--repeat 3`); refcheck at 16 threads (OK/WARN/FAIL counts;
  FP contraction defaults differ: GCC `fast`, Clang `on`); full e2e A/B vs. `gcc` (all 38 cases,
  flags affect every operator; ≈ 18–23 min each) and micro A/B vs. `gcc`; for the best variant per
  compiler a profile of 2 high-d cases incl. the OpenMP runtime share (libgomp vs. libomp).
- **Build times** (wall, `-j16`, idle): clean build, rebuild after touching one `.cpp`
  (`quadrature.cpp`) and after touching a widely included header, for `gcc`, `clang-thin` (with
  and without a ThinLTO cache), `clang-full`, and the debug builds (`OPT=0`) of both compilers.
  Count compiler warnings per compiler.
- **Tooling constraint**: `perf.py build normal` hard-codes the judged scons arguments, benchmarks
  only accept builds with a valid build stamp, and `perf.py` is protected. Do not edit protected
  files or bypass the hook. Preferred: a new unprotected wrapper (e.g.
  `combigrid/perf/scripts/toolchain.py`) that reuses perf.py's build/snapshot/ab/refcheck by
  import with the variant's scons arguments and records the real compiler and flags in each
  snapshot's metadata. If that is impossible without changing perf.py: BLOCKED, describing the
  minimal perf.py extension the owner would apply.
- **Pitfalls**: SCons persists variables in `buildVars.out`, so `COMPILER=clang` or extra flags can
  leak into later builds: restore it / pass `COMPILER=gnu` and the original flags explicitly, and
  verify each snapshot's compiler (`readelf -p .comment`). Configurations share `lib/` and the
  object files (full rebuild per switch). Clang binaries load `/usr/lib/x86_64-linux-gnu/libomp.so.5`
  (package `libomp5` 22.1.2), not Clang 21's own 21.1.8: record the runtime used (`ldd`). `perf.py`
  sets the standard OMP variables (both runtimes honour them); do not tune runtime-specific ones.
  End state: judged `gcc` build in the tree, tests and refcheck OK, `buildVars.out` as before.
- **Python**: for the best non-reference variant, check that `SG_PYTHON=1` builds and the
  combigrid Python examples run (no measurement).
- **Expected**: `gcc-nosi` ≲ 4 % on the SG quadrature path, more on interpolation/DSG paths that
  still call exported helpers; Clang vs. GCC typically within ±10 % per group, either direction;
  the OpenMP runtime may matter for small parallel regions (interpolation).
- **Functional change**: none in the tree. Adopting a configuration changes the judged
  configuration: owner decides after the results (baseline re-recording is owner-only).
- **Dependencies**: WP-01 committed. RP-1 follows directly, so it profiles the then-judged
  configuration.
- **Result (2026-10-25, accepted)**: gcc-nosi e2e 1.024x (quad/sg 1.017x, quad/dsg 1.018x, interp
  1.065x, interplin 1.000x, mivec 1.043x; 25 faster / 1 SLOWER at 0.990x), refcheck OK, 100/104
  bitwise identical. Clang ThinLTO 1.034x but quadrature 0.96–0.98x, refcheck WARN, 612 warnings;
  full LTO 1.018x. Owner: adopt `-fno-semantic-interposition` via site_scons for GCC `OPT=1`
  builds of all modules (WP-13); baseline unchanged; `toolchain.py` kept.

## WP-13 — `-fno-semantic-interposition` in site_scons (GCC, `OPT=1`)
- **Source**: WP-11 summary + owner's decision 2026-10-25 (switched from "judged configuration
  only" to SCons after the master's answer: safe in the GNU path, baseline stays valid).
- **Location**: `site_scons/SGppConfigure.py`, `configureGNUCompiler` (covers `gnu`, `openmpi`,
  `mpich`); the generic `OPT` branch at line ~43 applies to every compiler, so not there. Not on
  `win32`/`cygwin` (as `-fPIC` at line ~106). Compile and link flags (WP-11 passed it in
  CPPFLAGS and LINKFLAGS; the LTO link step optimizes). CLAUDE.md §3: what `OPT=1` adds.
- **Expected**: as gcc-nosi in WP-11: e2e 54.20 → 52.91 s (1.024x; quad/sg 1.017x, quad/dsg
  1.018x, interp 1.065x, interplin 1.000x, mivec 1.043x), micro geomean 1.062x, refcheck OK
  (100/104 bitwise, 4 uq ≤ 1.1e-15 relative); PLT calls 2090 → 1709, local aliases 7 → 85.
- **Other modules**: all GCC `OPT=1` builds get the flag. Behavior changes only for interposed
  or duplicate exported symbols: check strong exported symbols defined in more than one
  `lib/libsgpp*.so`; build and test the other modules with and without the flag if the
  dependencies allow (pre-existing failures must be identical).
- **Risk**: low (no source change; Windows CI untested locally → excluded). `OPT=0` builds unchanged.
- **E2E filter**: all (`.`), micro: all.
- **Functional change**: build configuration, approved by the owner 2026-10-25.
- **Result (2026-10-26, accepted)**: GCC ≥ 5, `OPT=1`, not cygwin/win32, `AppendUnique` to
  CPPFLAGS/LINKFLAGS, placed after `-fno-strict-aliasing -funroll-loops`. e2e 1.023x (quad/sg
  1.015x, quad/dsg 1.016x, interp 1.062x, interplin 1.007x, mivec 1.041x), micro 1.059x, 0 SLOWER
  e2e; code bitwise = WP-11 gcc-nosi; refcheck OK; 816/816 Boost cases in all 8 modules
  (SG_ALL=1 SG_PYTHON=0; GSL, MPI, OpenCL, CGAL, UMFPACK, Gmm++ not found/used); Python examples
  OK. No duplicate exported functions across SG++ libraries (94 duplicates are RTTI data).

## WP-14 — `-fno-strict-aliasing`: measure its cost and restrict its scope
- **Source**: owner 2026-10-25, after the master's research on whether SWIG still needs the flag.
- **Background**: `configureGNUCompiler` adds `-fno-strict-aliasing` to every object of every
  module (`site_scons/SGppConfigure.py` ~502–508, together with `-funroll-loops`; Intel path ~665
  too; the Clang path never adds it). Justification in the comment: SWIG Java docs / CHANGES 2006.
  Research (2026-10-25): SWIG 4.x **Java** wrappers still type-pun jlong ↔ pointer (`java.swg`:
  `$1 = *($&1_ltype)&$input;`), and the SWIG 4.3 Java manual (§27.2.4, §27.8.5) still requires the
  flag with GCC optimization. **Python**: not needed as far as known: PEP 3123 fixed
  `PyObject_HEAD` in Python 3.0, this machine's Python passes no such flag to extensions
  (`sysconfig` CFLAGS), SWIG 4's Python typemaps convert via a `void*` temporary +
  `reinterpret_cast`. WP-11's Clang build (no flag) passed combigrid tests, refcheck and all
  combigrid Python examples. The wrappers inherit the flag via `env.Clone()`
  (`pysgpp/SConscript:29`, `jsgpp/SConscript:24`) and are compiled with `-w` (warnings hidden).
- **Part A, measure** (judged build incl. WP-13 vs. the same + `-fstrict-aliasing` appended to
  CPPFLAGS/LINKFLAGS, last flag wins; `toolchain.py` variant): Boost tests `--repeat 3`, refcheck
  1/16 threads (strict aliasing does not change FP semantics: a result change hints at code that
  relies on type punning), full e2e + micro A/B. Strict-aliasing scan: build all modules with
  strict aliasing on (`-Wall` then enables `-Wstrict-aliasing=3`; optionally `=2` for more,
  with false positives) and list the warnings per module and file.
- **Part B, restrict** (all builds of the complete project: `SG_ALL=1`, `SG_PYTHON=1`, `SG_JAVA=1`
  if a JDK is available; all Boost tests, C++ examples, Python examples and Python tests;
  outcomes compared with the unchanged build, pre-existing failures must be identical):
  1. Preferred: drop the flag from the global GNU flags and add it only to the SWIG wrapper
     environments that need it: `javaEnv` (required per SWIG docs); `pyEnv` only if evidence says
     so. Adding it in the wrapper SConscript applies to every compiler (also fixes the Clang
     path for jsgpp); report it.
  2. Fallback (owner's): if library code itself needs the flag (scan warnings, failing tests,
     result changes), add it globally only when bindings are compiled (`SG_PYTHON`/`SG_JAVA`,
     narrowed to the bindings that need it). Per-module restriction may be described as an
     additional option with evidence, not implemented.
  No new warnings allowed (CI builds with `-Werror`); `-funroll-loops` and the Intel path stay
  unchanged.
- **Interaction with WP-13** (owner's question 2026-10-26): TBAA only helps where GCC sees the
  accesses in one body; WP-13's inlining of exported helpers creates such bodies, and IPA modref
  summaries (used only for non-interposable functions) carry type information only with strict
  aliasing, so the gains compound (WP-14 measures strict aliasing *given* WP-13). Risk side:
  punning across former call boundaries was hidden by opaque PLT calls; inlining + strict
  aliasing can now miscompile it, and `-Wstrict-aliasing` does not see it. WP-13's all-module
  tests still had `-fno-strict-aliasing`. Clang (inlines exported functions, never adds the flag)
  was already in the combined state (WP-11: combigrid tests + Python examples OK).
  Runtime check (optional, available): Clang 21 TypeSanitizer `-fsanitize=type` (experimental;
  runtime `libclang_rt.tysan-x86_64.a` installed): Boost tests of all modules, reports of real
  violations in library code → fallback.
- **Machine**: JDK installed by the owner 2026-10-25 (openjdk-21-jdk-headless 21.0.12; `javac`,
  `java` in /usr/bin), so `SG_JAVA=1` is built and tested like the other bindings.
- **Expected gain**: unknown (TBAA lets GCC keep int bounds/sizes in registers across `double`
  stores and vectorize more); measurement first.
- **E2E filter**: all (`.`), micro: all. **Risk**: medium for other modules (hidden type punning);
  low for combigrid (Clang evidence).
- **Functional change**: build configuration, approved by the owner 2026-10-25 (restrict the
  flag's scope; fallback: only when bindings are compiled). **Dependencies**: WP-13 accepted
  (same function in site_scons; complete-project test runs of WP-13 serve as the reference).
- **Result (2026-10-28, accepted)**: preferred restriction holds: flag dropped globally, added to
  `javaEnv` only (every compiler); pysgpp needs none. Owner also chose to fix datadriven's 8
  pointer-cast punning sites with `std::bit_cast` (results bitwise identical). e2e 0.988x
  (−0.65 s; interp 1.097x, interplin 1.101x, quad/sg 0.995x, quad/dsg 0.970x, mivec 0.886x),
  micro geomean 1.033x, refcheck OK (6 CC values ±1–9 ulp via FMA in Eigen's kissfft), complete
  project pass/fail identical. Follow-ups → WP-02, WP-03.

## RP-1 — Re-profiling after WP-01/WP-13/WP-14
- **Source**: rule 7 (WP-01 changed quad/sg by 2.4x; three accepted changes since the setup
  profile; WP-14 shifted mivec generation and the dsg trie).
- **Content** (no source changes): `calibrate`; snapshot `rp-1` of HEAD (`baseline` exists);
  `ab e2e baseline rp-1` (cumulative progress, all cases); `profile` of the top cases by absolute
  time (high d first, ≥ 1 per operator group); micro runs of the hot spots; mivec generation
  d15/d20 `report-master` vs. `rp-1` (cause of the old master's advantage, input to WP-03);
  section "Re-profiling RP-1" in ANALYSIS.md; re-ranked expected savings in the summary.
- **Questions**: is `appendSubTrieChildren` still ~63 % at `quad/dsg/*/b1/d20`; what dominates
  the largest b0 dsg cases (`cc-uq`/`equi-exp` d10 L7, WP-04); quad/sg split integrand vs.
  per-tensor-grid costs (WP-05); closure share at d10/d15/d20 (WP-03); `denormalizeDataVector`,
  `getGridPoint`, libgomp spinning in interp (WP-06, WP-07) and interplin (WP-08).
- **Memory (after WP-15)**: cumulative peak memory baseline → rp-1 per case; cases with the
  largest peak above the process floor and what dominates them (diagnostic heap profile in
  separate runs, never during timing); memory-reduction WP proposals only where the potential
  is material. From WP-15: `quad/sg/cc-uq/b0/d2/L20` 806 → 1076 MiB since WP-01 (snapshots
  `WP-01-before`/`WP-01-after` exist): find the cause; does `quad/sg/equi-exp/b0/d2/L20`
  (620 MiB) follow the same pattern.
- **Result** (accepted 2026-10-28, summary `summaries/RP-1-reprofiling.md`): baseline → rp-1
  e2e 69.95 → 53.41 s (1.31x), quad/dsg now 51 % of the suite; WP-01 memory step = per-thread
  zero-filled `nodesPerDim` scratch (→ WP-05). Re-ranking, new WP-17/WP-18/WP-19; answers
  merged into the "From RP-1" lines above. `ab micro` runs 0 warm-ups: allocation-heavy micro
  cases show first-call times (ratios valid; absolute numbers from `run micro`).

## WP-15 — Peak-memory measurement in the benchmark harness
- **Source**: owner 2026-10-28: "The benchmarks are currently only tracking runtime and not
  memory usage. [...] The most relevant value is the maximum memory usage. The memory
  measurements should ideally have no or only a very tiny impact on the performance
  measurements." Runtime stays the plan's metric; memory is monitored, reported with runtime
  changes and weighed in decisions; memory reduction is a valid secondary goal.
- **Location**: `combigrid/perf/scripts/perf.py` (**protected**; process launch of `run`/`ab`
  e2e, report tables, saved JSON, footer); docs: `combigrid/perf/README.md`,
  `summaries/TEMPLATE.md`, `.claude/skills/perf-work/SKILL.md`, `.claude/skills/perf-master/SKILL.md`.
- **Approach**: peak RSS of each e2e benchmark process measured by the kernel outside the
  process: no code in the measured binary, timings (taken inside the binary) unaffected, works
  for every existing snapshot incl. `baseline` (cumulative memory in RP-1). Per case: median per
  snapshot, ratio B/A, flag beyond a threshold from an A/A check; footer: geomean ratio, largest
  increase. Document the process floor (libraries, OpenMP, OpenBLAS) so values read as
  floor + case memory. e2e only (micro processes are dominated by the harness).
- **Pitfall (verified by the master 2026-10-28)**: `ru_maxrss` of a child includes the hiwater
  of its pre-exec image; a child spawned from Python reports **the driver's own peak**
  (`/bin/true` from a 300 MiB Python process: 319432 KiB via `os.wait4`). GNU time
  (`/usr/bin/time -f %M`, installed) forks from a small process and reports 1536 KiB. So:
  launch through such a small launcher (GNU time with `-o FILE`, or equivalent) or another
  method that measures only the benchmark's own image; never `RUSAGE_CHILDREN` (running
  maximum over all children).
- **Not now (proposal only)**: per-phase peaks inside `perf_e2e.cpp` (`VmHWM`, reset via
  `/proc/self/clear_refs` "5" between phases): changes protected C++ files, and the `baseline`
  snapshot binary lacks it.
- **Validation**: values vs. a manual `/usr/bin/time -v` run of one case; A/A
  `ab e2e WP-14-after WP-14-after` over a selection (≥ 1 case per group, high d): runtime ≈ 1.000
  within noise (no impact), memory spread → threshold.
- **Protected files**: only `perf.py` may change (owner's authorization 2026-10-28). The owner
  disables the hook for this session; afterwards reviews the diff, re-enables the hook, runs
  `perf.py protect --authorized-by-owner`. No change to `baseline/`, `reference/`, the C++
  benchmark files, timing, case order, rounds, noise model or verdict logic.
- **Expected gain**: none (infrastructure). **Risk**: low. **Dependencies**: WP-14 committed.
- **Result (2026-10-28, accepted)**: GNU time launcher (`-f %M -o .work/peak_rss.txt`) for the
  e2e processes of `run`/`ab`; `peak_rss_kib` per JSON record, `process_floor_kib` (`perf_e2e
  --list`, 10.1–10.3 MiB). Runtime impact nil (full suite on/off 1.0002x, 0 SLOWER; ≈ 1.2 ms per
  process outside the timed region). Flag `MEM±` = |B/A − 1| > 3 % and no overlap of rounds (A/A:
  ≤ 0.8 % false flags per case). Owner: `run e2e` stays at one process per case (per-case times
  differ from the one-process `baseline/e2e_t16.jsonl` for a few small cases; compare within one
  mode). 22/38 cases < 20 MiB (floor-dominated); largest `quad/sg/cc-uq/b0/d2/L20` 1.07 GiB.
  Per-phase peaks: option for a later memory WP.

## WP-16 — Adapt `perf.py` and the protection to the benchmark move
- **Source**: owner's refactor 2026-10-28: `combigrid/examples/c++/benchmarks/*` →
  `combigrid/benchmarks/*` (incl. `perf/`), `examples/c++/thesis/comparison` →
  `benchmarks/bachelor_thesis/comparison`, `examples/c++/thesis/applications` →
  `examples/c++/bachelor_thesis/applications`; `combigrid/SConscript`:
  `module.buildExamples("/benchmarks/*")` (built, not run by `RUN_CPP_EXAMPLES`). Pure renames.
- **Breakage found by the master**: `perf.py verify` fails (34 protected paths missing);
  `perf.py` `BENCH_SRC` (l. 46), `PROTECTED_GLOBS` (l. 74–82) and the worktree path of
  `snapshot --commit` (l. 413) name the old layout, so build/snapshot/run/refcheck miss the perf
  binaries and the hook (reads the manifest) no longer guards the moved files; 19 built
  benchmark binaries under `combigrid/benchmarks/` are not git-ignored (examples are, via
  `*/examples/**`); README layout/protection paths (l. 27, 188–189) are stale.
- **Change**: new paths in `perf.py`; `snapshot --commit` of commits before the move (baseline
  fed2cdb4e, WP commits) must keep working → resolve the layout per tree (new path if present,
  else old). README, `.gitignore` (binaries only; sources stay trackable), other stale paths.
  Existing `.work/snapshots/` stay valid (copies). The owner regenerates the manifest
  (`perf.py protect --authorized-by-owner`): same hashes at the new paths.
- **Validation**: `build normal`, `snapshot`, short filtered `run e2e`/`run micro`, `refcheck`
  (OK) with the new layout; `snapshot --commit a485cec02` (old layout) works; A/A `ab e2e`
  old-layout vs. new-layout snapshot on a few cases: runtime and memory equal.
- **Note for complete-project checks**: the C++ example count changes (benchmarks and the thesis
  comparison templates, which failed without arguments, are no longer run) → compare against
  references with the same layout.
- **Expected gain**: none. **Risk**: low. **Dependencies**: refactor committed by the owner.
- **Result (2026-10-28, accepted)**: `perf.py` resolves the layout per tree (`BENCH_DIRS` =
  new, old; first with `perf_e2e.cpp`), so `snapshot --commit` of pre-move commits (fed2cdb4e)
  works; `PROTECTED_GLOBS` → new paths (same 34 files, same hashes except `perf.py`/
  `perf_problems.hpp`); owner's `.gitignore` covers the binaries. A/A 1.001x, memory 0.994,
  refcheck OK. Historical records (summaries, results, ANALYSIS, `baseline/environment.json`)
  keep the old paths.

## WP-17 — Batched source-function evaluation (from D-4; proposal, owner decides after the results)
- **Source**: RP-1 summary (D-4). Owner, 2026-10-28: include in the plan as a candidate WP; the
  interface change is a proposal, adoption is decided after the results (as WP-09).
- **Location**: `functions/source_functions/source_function.{hpp,cpp}` (`SourceFunc::evaluate`,
  `evaluateNormalizedInPlace`), the row kernels in `operators/quadrature/quadrature.cpp`
  (`processTensorGrid` / `sumOverRows`) and `deltas_sparse_grid_quadrature.hpp`
  (`forEachGPWithGlobalWeight`), umbrella `combigrid/src/sgpp_combigrid.hpp`, bindings
  `combigrid/build/pysgpp/`.
- **Hypothesis**: the kernels call the user function through `std::function<double(const
  DataVector&)>` once per grid point: an opaque call that blocks inlining and vectorization across
  points and forces reloads of scratch data (WP-01). Evaluating a row / block of points per call
  removes the per-point dispatch and lets batch-aware integrands vectorize. Generic design (owner
  preference: no fast-path + fallback split), e.g. per-point callables wrapped once into the
  batched form at construction (inlinable inner call), so all operators use one path. The
  session compares designs and justifies its choice; existing constructors and Python callables
  keep working with unchanged results.
- **Evidence** (RP-1): the complete-SG operator is integrand-bound at d ≥ 5 (integrand 65–92 %);
  `std::function` dispatch (inlined call lines + `_M_invoke`) is 4–9 % of the quad/sg kernels
  (`quad/sg/equi-exp/b0/d10/L4` 7.4 %) and 3.9–4.6 % of the DSG row loop (b0 d10 L7).
- **Expected gain**: ≈ 1–1.5 s e2e (quad/sg + quad/dsg) with the existing per-point integrands;
  more for integrands that vectorize over a batch (new-API callers only).
- **Measurement**: standard A/B `^quad/|^mivec/` (existing per-point integrands: dispatch gain,
  no regression; interp/interplin too if they switch); the batch-integrand gain in an
  unprotected comparison benchmark (as WP-09), same problems as the e2e cases.
- **Risk**: medium–high — public API (C++ and Python, GIL path), every operator, numerics of
  vectorized integrands (refcheck).
- **Tests**: batched == per-point for every operator, node family, boundary offsets 0/1,
  non-unit domains; existing tests unchanged.
- **Functional change**: new/changed public `SourceFunc` interface, agreed as a proposal for this
  WP; existing results unchanged within round-off; the `SG_PYTHON=1` build must succeed.
- **Dependencies**: after WP-02 and WP-04 (same DSG row loop). Coordinate with WP-09.
- **From WP-02**: at `quad/dsg/equi-exp/b1/d20/L6` the integrand (`expSum` + libm `exp` +
  `std::function`) is now ≈ 55–60 % of the time (16 threads), and the row loop is 21 %.
- **From RP-2**: dispatch ≈ 0.9 s at DSG b0, 0.13 s at b1, ≈ 0.4 s in quad/sg (DSG b0 d10 L7
  `std::function` call 5.3 / 4.4 % + `_M_invoke` 1.4 / 1.2 %, equi / cc). Expected unchanged.
- **SourceFunc track** (owner 2026-10-29): the batch interface is the natural place for cache
  lookups (WP-25: look up a batch, evaluate the misses as a batch) and for vector-valued outputs
  (WP-24: batch × m). Design WP-17 after the owner's decisions on WP-24 / WP-25 so the
  `SourceFunc` interface changes once.
- **From WP-23**: per point only the `std::function` indirect call (`SourceFunc::evaluate` is
  LTO-inlined; no base call per point) → the dispatch estimate stands.
- **From WP-24** (accepted 2026-10-30): batching per row does not pay at b0 (rows of 3 points;
  per-row batch at m = 1: SG 1.15–1.41x, DSG 1.14–1.16x **slower**) → chunks must span several rows
  or a whole tensor grid; layout batch × m point-major; accumulate output by output over a chunk.
  Runs after WP-29 (kernels are templates over the value type; the batch form must cover
  `VectorSourceFunc` too) and after the caching implementation (provisional).
- **From WP-25** (accepted 2026-10-30; design W): the cache needs `findBatch` / `insertBatch` so a
  batch looks up all points, evaluates the misses as one batch (Python: one GIL acquisition) and
  inserts them; order (owner): after WP-26 → WP-28 → WP-27 and WP-04. May solve WP-34 (GIL).
- **From WP-26** (accepted 2026-11-01; owner: track the cost here): the owner's refactoring made
  `SourceFunc` / `VectorSourceFunc` polymorphic (virtual `finishOperatorCall()`, virtual
  destructor; `CachedSourceFunc` overrides it). The vtable pointer moves the stored
  `std::function` by 8 B, so every `SourceFunc::evaluate` is load + `add $8` + jump instead of one
  jump, and the kernels re-allocate registers. Measured: e2e 38.379 → 38.348 s (1.001x, noise),
  micro sum 1.000x, but `micro/quad/process_all_tgs/equi/b1/d20/L4` **0.981 [0.978, 0.984]** (8
  rounds), `quad/dsg/equi-exp/b0/d3/L16` 0.982 / 0.991 (8 rounds). The first version (non-virtual
  hook member, null for plain functions) had no such cost. WP-17 recovers it: per-point evaluate
  without the extra instructions (e.g. callable at offset 0 / hook not in the evaluate path / the
  per-point call amortized by batches), keeping the slicing protection (`tools::StrictSubclassOf`)
  and the hook semantics (once per operator call; WP-28 flushes there). Report the instruction
  sequence of `evaluate` in the kernels before / after. Cache path: a batch should look up a whole
  chunk (`BoostPointValueTable` shards by hash bits 24..29; `find/insert(point, hash)` →
  `findBatch` / `insertBatch` grouped by shard).
- **Interpolation scope** (owner's question 2026-10-31): the design is meant for all operators
  ("one path"); location and expected gain name only the quadrature kernels because the evidence
  did: dispatch 4–9 % (SG) / 4–7 % (DSG) vs. ≤ 2.5 % in interp / interplin (RP-3), where per-point
  work around the call (node regeneration, assembly, mapping, corner weights) dominates, and the
  natural interpolation batch (a whole TG's values for many query points) belongs to WP-09's
  multi-point API. WP-36 measures dispatch and batch shapes in both interpolation operators; its
  result decides whether WP-17 covers them explicitly.
- **From WP-04** (rejected 2026-11-03): b0 rows are 3.05 points long at d10 L7; per-row
  machinery ≈ 2/3 of the row loop's instructions. With constant integrand the row loop is ≈ 118
  instr/point, of which call + `std::function` handler ≈ 21 (block-loop variant). A block of
  rows (all nodes of projected depth 1: n0 × nRows points, coordinates differ only in projected
  depths 0 and 1) is a natural batch: all points and weights exist before the first call; a
  batch per block removes the dispatch and the per-point spill / reload. The block loop itself
  was rejected for its complexity (+30 lines, pragmas) at 1.047x: if the batch design needs a
  block structure, reuse `results/WP-04/block-loop.patch` as a starting point, keep it as simple
  as possible and justify its complexity by the measured gain. L1 references:
  `micro/dsg/row_loop/...` and `micro/dsg/process_delta_tgs/equi/b0/d10/L7/s256`.
- **From WP-27** (accepted 2026-11-03): adaptive cached functions read a mode word per evaluation
  and time one point in 64 (rdtscp); with batches one mode check and one timed batch per call
  (no sampling) suffice. Keep `CachePolicy::Adaptive` bitwise identical in all modes.
- **Result** (WP-17 summary, NO-GAIN; **rejected** by the owner 2026-11-04, option a of a–d):
  evaluator objects (`std::unique_ptr<SourceFuncEvaluator>`, virtual `evaluateBlock`), blocks of
  ≤ 256 points over the leading rows, kernels sum per block, batch API + Python `fromBatch`.
  Judged e2e 0.960x (−1.6 s; quad b0 0.93–0.97, b1 0.96–0.98, interp/interplin 0.95–1.00 from the
  virtual per-point call), memory 1.003, refcheck OK. Cause: loop fission (evaluate a block, then
  sum) loses the overlap of the latency-bound integrand with the row work; b0 rows (3 points) are
  iterated twice. The removable per-point overhead of the old path is only ≈ 5–8 instructions:
  the "dispatch 4–9 %" of RP-1–RP-3 counted the unavoidable call → **no WP may rank on dispatch
  savings**. C++ batch callables 1.24–1.33x slower than per-point (`micro-batch-forms-t16.txt`).
  Not chosen: (b) WP-34 serial Python, (c) two paths (old per-point loops + block path for
  batch / Python / cached; expected judged ≈ 1.00x, Python 28x; against the one-path
  preference), (d) accept. Code saved (if the owner did) in `results/WP-17/batched-evaluation.patch`.

## WP-18 — Tensor-grid storage: shared 1D node arrays + struct of arrays (from D-5 and WP-22; memory; proposal)
- **Source**: RP-1 summary (NEW-D). Owner, 2026-10-28: include in the plan as a candidate WP;
  the change of the public `TensorGrid` storage is a proposal, adoption decided after the results.
- **Location**: `grids/tensor_grid.{hpp,cpp}` (per-dimension node lists), `grids/sparse_grid.{hpp,cpp}`,
  `tools/sparse_grid/sparse_grid_generation.*`, `SGGenInstr` node generation, operators reading
  the node lists, bindings `combigrid/build/pysgpp/`.
- **Hypothesis**: every tensor grid stores its own copies of its 1D node lists although they
  depend only on (dimension, level) for a given generation instruction; store each distinct
  list once per sparse grid and reference it from the tensor grids.
- **Evidence** (RP-1 heaptrack): node lists 64 MiB at `quad/dsg/equi-exp/b1/d20/L6` (21 % of the
  heap, 230 230 small allocations), 101 MiB at `quad/sg/*/b0/d2/L20` (16 %), 16.8 MiB at
  `quad/sg/equi-exp/b1/d20/L5` (≈ 50 k allocations, 29 %), 43 MiB at dsg b1 d15.
- **Expected gain**: memory −64 / −101 / −17 MiB on those cases; runtime: fewer allocations in
  generation (≤ 2 % except mivec) — small, measure.
- **Risk**: medium — public `TensorGrid` interface and ownership, copies of `SparseGrid`,
  `SparseGrid::operator==`, Python bindings.
- **Tests**: tensor grid / sparse grid construction and equality tests, all operator tests.
- **E2E filter**: full suite (memory of every case).
- **Functional change**: public `TensorGrid` storage, agreed as a proposal; observable results
  unchanged; the `SG_PYTHON=1` build must succeed.
- **Dependencies**: after WP-02 (it changes the DSG memory picture).
- **From WP-02** (accepted): the per-thread sub-trie vectors are gone, so the b1 d20 peak (RSS
  328 → 217 MiB) is now the DSG itself: 178 MB heap in the generation phase, of which node
  `DataVector`s 64 MB and per-tensor-grid `LvlMI`s 37 MB. WP-18's −64 MiB is therefore ≈ 30 % of
  that peak (d15: RSS 152 MiB, node lists 43 MiB). The per-TG `LvlMI` storage is a further lever
  outside WP-18's scope (RP-2 assesses it; → WP-22).
- **Coordinate with WP-22** (merged into this WP at RP-2, see below): both change how a
  sparse grid stores its tensor grids; design them together or in sequence so the storage and
  its public access change once.
- **From RP-2** (accepted; `results/RP-2/wp22-sizing.md`): **WP-22 merged into this WP** (same
  storage and accessors); its locations and hypothesis (entry WP-22 below) are part of the scope.
  Per entry of `std::vector<TensorGridCTData>`: 112 B inline + 3 allocations (level MI 4d B,
  counts 4d B, nodes); b1 d20: 25.8 + 18.4 + 18.4 + 63.8 MB (690 690 of the process's 692 268
  allocations). SoA (contiguous levels taken over from the generation, coefficient array, derived
  counts, flat nodes): −50 MB (d20; heap peak 178 MB), −36 MB (d15), −12 MB (sg b1 d20 L5), nil at
  sg d2 and mivec. Combined with shared node arrays: dsg b1 d20 **−96…−114 MB** (RSS 217 →
  ≈ 110–125 MiB), d15 −68…−78 MB, sg d2 −101 MB, sg b1 d20 −25 MB. Runtime: tensor-grid-list
  walks ≈ 18 ms of the serial DSG preparation (level copy + `comp1DWeights` max-level scan: 16.5 %
  of its samples, 40 % of its cache misses) + 3 allocations per grid in generation; per-grid
  operator setup ≤ 0.4 %. About half of the warm b1 generation is page faults of the grid (d20
  generation 51 → 61 ms rp-1 → rp-2 from what the previous phase freed; 30.5–31 ms with glibc
  trim/mmap thresholds disabled). Expected ≈ 0.03–0.07 s + node generation (≈ 35 % of CC SG
  generation). Public access affected: `getTensorGrid(idx/mi)`, `getTensorGrids()` span,
  iterators incl. a mutable one, `TensorGrid::getGPCntPerDim/getNodesPerDim` by reference, Python
  `mi` / `tensorGrid` properties and `TensorGridCTDataVector`. **Constraint**: the protected
  `perf_e2e.cpp:81` / `perf_reference.cpp:136-144` use `tgData.mi`, `.coefficient`,
  `.tensorGrid.*` → a proxy must keep these names, or the owner adapts the protected files (owner
  decides before the prompt).
- **Owner decisions 2026-11-13** (scheduled before WP-05):
  - **Mapped nodes only**: each sparse grid (SG and DSG) stores each distinct 1D node list once
    per dimension, already mapped to the domain with `tools::mapToDomain` (evaluated points stay
    bitwise identical; cache keys too). `TensorGrid::getNodesPerDim` and Python then return domain
    nodes: observable interface change, documented.
  - The operators read nodes from the grid instead of mapping per tensor grid; the per-thread
    `nodesPerDim` copies in `WeightedSumScratch` / `DeltaWeightedSumScratch` go away. Weights stay
    with WP-05.
  - **Nodes + SoA (WP-22) in one package**: the public storage changes once.
  - **Protected benchmarks** (`perf_e2e.cpp:81`, `perf_reference.cpp:136-144` read `tgData.mi`,
    `.coefficient`, `.tensorGrid.*`): the session designs freely and reports both variants (proxy
    keeping the names vs. adapting the protected files). If the protected files must change:
    BLOCKED with a drafted patch (worktree, WP-47 precedent).
  - Still a proposal: adoption after the results.
  - **Lazy construction for `SparseGrid`** (owner 2026-11-13, a suggestion to evaluate): build the
    global mapped node buffer on first use instead of at grid construction (grids never used with
    a node-reading operator pay nothing). Points to settle: thread-safe one-time initialization
    on a `const` grid under concurrent operator calls (e.g. `std::call_once` / atomic publish;
    preferably triggered outside the parallel region), copy / `clone()` / `operator==` semantics,
    the accessors (`getNodesPerDim`) triggering construction, and the peak-memory picture. Report
    lazy vs. eager (generation time, first-call cost, memory).
- **Added scope from RP-4 / WP-05**: sg d2 L20 per-thread `nodesPerDim` ≈ 268 MiB (16 × 16.8 MiB) +
  ≈ half of the kernel zero fill / page faults (0.33 s cc + 0.09 s equi) → ≈ 0.2 s; dsg b0 d3
  per-thread node scratch.
- **From WP-18 summary** (accepted 2026-11-15; owner's in-session choices: both tables eager
  (11-14), explicit domain / unit accessors without default iteration (11-15); owner applied
  `results/WP-18/protected-files.patch`): `SparseGridBase` holds `levels_`, `coefficients_`,
  `NodeTable` domain + unit (row = `firstRowOfDim[dim] + lvl`; equal-generator dimensions share
  rows), `OperatorDataCache`; views `TensorGridView`, `TensorGridCTDataView`, proxy iterator; SG
  quadrature / global interp read domain nodes, weights / basis values / cells stay on the unit
  table; DSG kernel copies only the row dimension's nodes (`rowNodes`). e2e 1.005x (sg equi d2 L20
  1.227x, cc d2 1.096x, dsg b1 d20 1.067x; dsg b0 d10 0.986, b0 d7 0.985 = placement), memory
  geomean 0.810 (27 MEM−, 1 MEM+ interplin/dsg b1 d2 +0.9 MiB), generation high d 5–18x faster,
  sg equi d2 L20 generation 30.5 → 36.5 ms (second table). Lazy vs. eager unit table: totals
  within noise. Follow-ups: WP-05 (weights keyed by table row or (rule, n); `weights1D` zero fill
  left: sg d2 L20 346 MiB ≈ 16 × 16.8 MiB); dead code + `DSGGlobalInterpIndex` regenerating
  regular nodes → code-hygiene backlog; not planned (special case / small gain): aliasing domain
  rows to unit rows on [0,1], unit + domain row generation in one parallel region (d2 L20
  +8–20 ms, +32 MiB; small interp cases +0.1 ms fork/join); adaptive-CT storage note → header.
- **Status**: accepted (2026-11-15, 14cf31e23).

## WP-19 — SG quadrature: load balancing at low d
- **Source**: RP-1 summary (NEW-C).
- **Location**: `operators/quadrature/quadrature.cpp` (parallel loop over the tensor grids).
- **Hypothesis**: at d2 a few huge tensor grids (41 grids for 16 threads) limit the parallelism
  to whole tensor grids; split huge grids into row ranges so threads share them.
- **Evidence**: thread scaling `quad/sg/cc-uq/b0/d2/L20` 4.2x, `quad/sg/equi-exp/b0/d2/L20` 6.2x
  at 16 threads; libgomp + OpenBLAS 17.4 % of the equi d2 samples.
- **Expected gain**: 0.1–0.3 s (d2 cases).
- **Risk**: low–medium (summation order → round-off, refcheck; determinism across runs).
- **Tests**: quadrature tests. **E2E filter**: `^quad/sg/` · **Functional change**: none.
- **Dependencies**: after WP-05 (it changes the d2 cost split).
- **From WP-05** (accepted 2026-11-15): `quad/sg/cc-uq/b0/d2/L20` 777 ms total / 707 ms operator;
  the one FFT of the largest CC row (n = 2^21+1, ≈ 356 ms, computed lazily by the first thread that
  needs it; the other TG with that row waits on `std::call_once`) is now the critical path → WP-56.
  A TG order / split that starts the largest-row TGs first or lets waiting threads work on other
  TGs overlaps with WP-56; RP-5 sizes both and may merge them. Re-size after RP-5.
- **From RP-5** (accepted 2026-11-15): merged into WP-56 (its row-split part runs there only if a
  tail ≥ 50 ms remains; equi d2: operator 310 ms vs. balanced 0.24 s). **Status**: dropped.

## WP-20 — `FlatNestedVector` under strict aliasing
- **Source**: owner, 2026-10-28: `FlatNestedVector` was designed around `-fno-strict-aliasing`
  being active; WP-14 removed the flag, so the design should be revisited. Owner chose an own WP
  before WP-02. Related: WP-14 summary — the dsg trie functions became uniformly ~5 % slower
  under strict aliasing, cause not attributed.
- **Location**: `miscellaneous/flat_nested_vector/flat_nested_vector.hpp`,
  `flat_nested_vector_view.hpp`; users (file search): `miscellaneous/ct_coefficient_trie/ct_coefficient_trie.hpp`,
  `operators/quadrature/deltas_sparse_grid_quadrature.{hpp,cpp}`,
  `miscellaneous/data_contexts/delta_quadrature_context.hpp`,
  `miscellaneous/data_contexts/quadrature_context.hpp`, `combigrid/benchmarks/perf/perf_micro.cpp`;
  tests `tests/miscellaneous/flat_nested_vector_test.cpp`, `tests/operators/quadrature/delta_quadrature_test.cpp`.
- **Hypothesis**: (1) constructs that relied on `-fno-strict-aliasing` (type punning through
  pointer casts, storage reuse across types) are UB now → fix regardless of the gain
  (`std::bit_cast`/`memcpy`/`std::start_lifetime_as` or a type-correct layout); (2) workarounds
  against aliasing pessimization (manual load hoisting, copies into locals, layout chosen for the
  old flag) may be obsolete, or the layout may now prevent GCC from using strict aliasing
  (e.g. offsets and payload of the same type still alias; `char`-typed storage aliases
  everything). Inspect the generated code of the hot users (`appendSubTrieChildren`,
  `updateCoeffSums`, `compRowWeights`, the SG quadrature context accesses) and attribute WP-14's
  −5 % with the `gcc-sa` toolchain variant (= judged flags + `-fno-strict-aliasing`, WP-14).
- **Evidence**: WP-14: quad/dsg 0.970x (`quad/dsg/equi-exp/b1/d20/L6` 6.67 → 7.03 s,
  `b0/d10/L7` 0.976x, `cc-uq/b0/d10/L7` 0.990x), quad/sg 0.995x. RP-1: trie work 66–79 % of
  the b1 d15/d20 cases, row loop 35–45 % of b0 d10.
- **Expected gain**: up to the WP-14 loss on quad/dsg (≤ ≈ 0.8 s; b1 d20 ≈ 0.36 s), more if the
  structure now gets better code than before WP-14; quad/sg small. Correctness fix if UB is found.
  Memory nil unless the layout changes. NO-GAIN is an acceptable outcome (report findings).
- **Scope**: the data structure, its accessors and how the users access it; no trie algorithm
  changes (WP-02).
- **Risk**: low–medium (shared by CTCoeffTrie and both quadrature operators).
- **Tests**: `flat_nested_vector_test.cpp` (extend: every access path, views, empty inner
  vectors, growth), delta quadrature + quadrature tests; `-Wstrict-aliasing=3/2` scan of
  combigrid (WP-14 method); ASan run.
- **Micro**: `micro/dsg/process_delta_tg/equi/b1/d20/L6`, `micro/dsg/process_delta_tg/equi/b0/d10/L7`,
  `micro/dsg/prepare/equi/b1/d20/L6`, `micro/quad/process_tg/equi/b0/d10/L4`; add a
  `FlatNestedVector` access case if useful. **E2E filter**: `^quad/`
- **Functional change**: none (internal data structure). **Dependencies**: before WP-02.

## RP-2 — Re-profiling after WP-20/WP-02
- **Source**: rule 7: two accepted optimizations since RP-1 (WP-20 quad/dsg 1.037x; WP-02
  quad/dsg 1.46x). WP-02 changed b1 d20/d15 by 5.34x/3.14x and shifted the b1 hot-spot ranking
  (d20: integrand 55–60 %, row loop 21 %, projection DFS 12 %).
- **Content** (no source changes): `calibrate`; snapshot `rp-2` of HEAD (the WP-02 accept
  commit; `baseline` and `rp-1` exist); `ab e2e baseline rp-2` (cumulative progress and peak
  memory, all cases; per-group change since RP-1 against the RP-1 numbers in ANALYSIS.md);
  `profile` of the top cases by absolute time (high d first, ≥ 1 per operator group); micro runs
  of the hot spots; section "Re-profiling RP-2" in ANALYSIS.md; re-ranked expected savings and
  new/changed WP proposals in the summary.
- **Questions**:
  - quad/dsg b0 d7/d10 (≈ 15.5 s, now the largest DSG part): are RP-1's row-loop vs. integrand
    shares (b0 d10 L7 equi-exp 44.8 / 50.5 %, cc-uq 35.0 / 61.1 %) unchanged? Re-estimate WP-04.
  - quad/dsg b1 d15/d20: split into integrand / row loop / projection DFS (`addChildren`) /
    serial preparation. Size WP-21 (sub-trie reuse per single-node-dimension set, per-grid
    `weights1D` view), e.g. count the distinct single-node-dimension sets per case.
  - mivec d10/d15/d20: is the closure still 78.6 / 96.6 / 97.6 % of the time? Confirm WP-03's
    ≈ 5.1 s, its −1.55 s first step, and whether it now ranks first.
  - quad/sg, interp, interplin: shares unchanged since RP-1? (WP-05/06/07/08/19 estimates.)
  - Code placement (from WP-02): measure op-cache miss rates of the other hot loops (SG
    quadrature row kernel, barycentric interpolation, linear-interpolation corner loop). Name
    the front-end-bound loops as candidates for alignment; propose only, no source changes.
  - `generation` of `quad/dsg/equi-exp/b1/d20/L6` was SLOWER in WP-02's projection A/B (50.97 →
    59.54 ms) with unchanged code, possibly from page faults. Check whether it persists (low
    priority).
  - Struct of arrays for the tensor grids (owner's idea, WP-22): size it in memory
    (bytes/allocations of levels, coefficient, `TensorGrid` per entry) and runtime (code that
    walks the tensor-grid list), and list the public C++/Python access it would change.
- **Memory**: cumulative peak memory baseline → rp-2 per case. Find the cases with the largest
  peak above the process floor and what dominates them (heap profile in separate runs, never
  during timing). b1 d20: the DSG itself (node lists 64 MB → WP-18; per-TG `LvlMI`s 37 MB →
  separate lever?). b0 dsg: WP-02's `MEM+` (→ WP-04 `TrieNode`). sg d2 L20: unchanged since
  RP-1 (→ WP-05)?
- **Result** (accepted 2026-10-29; `summaries/RP-2-reprofiling.md`): baseline → rp-2 e2e 70.03 →
  43.65 s (1.604x, 0 SLOWER; since RP-1 1.224x); memory geomean 1.017. Re-ranking applied above:
  WP-03 first, WP-04 1.5–2.5 s, WP-21 0.1–0.2 s, WP-22 merged into WP-18. No new hot spots.

## WP-21 — DSG b1: reuse projected sub-tries per single-node-dimension set
- **Source**: WP-02 summary (follow-ups).
- **Location**: `tools/operators/quadrature/projected_sub_trie_builder.{hpp,cpp}`
  (`ProjectedSubTrieBuilder`, `addChildren`), `operators/quadrature/deltas_sparse_grid_quadrature.{hpp,cpp}`
  (`compSubTrie`, the per-call `context.weights1D[dim]` view),
  `miscellaneous/data_scratches/delta_quadrature_scratch.hpp`.
- **Hypothesis**: since WP-02 a delta grid's sub-trie is projected onto its multi-node dimensions
  P. The weights of the single-node dimensions are folded into the coefficients. Delta grids
  with the same set of single-node dimensions share this projected coefficient function and
  differ only in the lower bound m_P. A per-thread cache keyed by that set, or a visit order
  that groups such delta grids, could skip most of the projection DFS. Also, the `weights1D`
  view (≈ 6 loads per call) could become precomputed per-delta-grid data.
- **Evidence** (WP-02, 16 threads, `quad/dsg/equi-exp/b1/d20/L6` 1.23 s): projection DFS
  (`addChildren`) 12 %, row loop 21 %, integrand 55–60 %; `.../b1/d15/L7` 1.22 s (split: RP-2).
- **Expected gain**: ≤ the DFS share, ≈ 0.1–0.3 s on b1 d15/d20; RP-2 sizes it. A cache may
  raise peak memory (report it).
- **Risk**: medium: cache keying and hit rate (visit order, threads), and round-off. Keep the
  double-double coefficient sums; results must be bitwise identical or pass refcheck OK.
- **Tests**: WP-02's delta quadrature tests (`Sub_Trie_Of_Delta_Tensor_Grids_High_Dimensions`,
  `Global_Weights_Of_Delta_Grid_Points_High_Dimensions`,
  `Delta_Tensor_Grids_Independent_Of_Visit_Order`, `Matches_Quadrature_High_Dimensions_Boundary_Offsets`).
- **Micro**: `micro/dsg/sub_tries/equi/b1/d20/L6/s256`, `micro/dsg/process_delta_tgs/equi/{b1/d20/L6/s256, b1/d15/L7/s128}`.
- **E2E filter**: `^quad/dsg/` · **Functional change**: none.
- **Dependencies**: after RP-2; same files as WP-04 (run after WP-04 if both are scheduled).
- **From RP-2** (accepted; `results/RP-2/wp21-sizing.md`): `quad/dsg/equi-exp/b1/d20/L6` (1.23 s):
  integrand 52.8 %, row loop 21.3 %, projection builder **13.6 %** (`addChildren` 12.0) + memset
  1.0; serial preparation 65.7 ms (5.4 % of the wall time; radix pass 64 % of the `CTCoeffTrie`
  constructor, level copy from `TensorGridCTData` 24 %); generation 61 ms. `.../b1/d15/L7`
  (1.22 s): 55.6 / 24.8 / 9.6 %. Single-node-dimension sets vs. delta grids: d20 60 460 vs.
  230 230 (3.8 per set), d15 16 384 vs. 170 544 (10.4). A per-set cache saves only 35 / 50 % of
  the 6.2e7 / 4.8e7 DFS visits (each set's smallest member must still be built). The DFS rejects
  44 / 42 % of its child iterations with `continue`; a slack bound with `break` removes them and
  is valid for any set. Levers: (a) slack `break` in `addChildren` (first), (b) per-set cache or a
  visit order grouping delta grids by set. Optional: serial preparation (radix pass, max levels
  from the instruction, exact trie-node reservation) ≤ 0.03–0.05 s and −8 MB at the b1 d20 peak.
  **Expected 0.1–0.2 s** (builder ≈ 0.31 s). Status: ready.
- **From RP-5** (accepted 2026-11-15): builder 0.245 s (d20 0.146, d15 0.099 s) → **0.1–0.15 s**;
  quad/dsg b1 row loop 0.56 s. Status: ready (rank 3).
- **From RP-6** (accepted 2026-11-18): builder 0.241 s (d20 0.143, d15 0.098 s) → 0.1–0.15 s
  unchanged. Status: ready (rank 2). **Re-ranking 2026-11-18**: rank 4 (one group, < 1 % of quad/dsg;
  WP-74's relative gain is larger).

- **Status** (2026-12-01): on hold (owner 12-01: only if it simplifies code or gains significantly; expected gains too low for more complex code). The slack `break` alone (S) qualifies only if measured significant.
- **From RP-8** (accepted 2026-12-18): b1 d15 / d20 `addChildren` 7.3 / 11.4 % [RP-7 8.2 / 12.4] (≈ 0.2 s; realistic
  0.1–0.15). **New**: refined DSGs — DSG `refine` costs the same as SG `refine`, but the next DSG quadrature builds the
  projected sub-tries of a refined b1 set (many single-node dimensions at level 0): d100 quadrature 72 ms at 16 t /
  532 ms at 1 t, `ProjectedSubTrieBuilder::addChildren` ≈ 292 ms = 55 % of the operator at 1 t (≈ −0.03…−0.04 s on
  `refine/`; more for users integrating several quantities on refined sets). Complexity (master's answer to the owner):
  lever (a) slack `break` = S (bound check, no new structures / memory; may need level-ordered children — check),
  lever (b) per-set cache / grouped visit order = M (new per-thread cache, keying / hit rate, possibly more memory).
  **Owner 2026-12-18**: stays **on hold** for now; revive when it turns out to reduce code complexity, enable other
  simplifications or improve performance significantly.
## WP-22 — Tensor grids of a sparse grid as struct of arrays (owner's idea; dropped: merged into WP-18)
- **Status**: dropped 2026-10-29 — merged into WP-18 (RP-2: runtime ≈ 0.03–0.07 s, memory
  −50 MB at dsg b1 d20; same storage and accessors as WP-18). The entry stays as WP-18's scope.
- **Source**: owner, 2026-10-29. `SparseGridBase` stores its tensor grids as an array of structs
  (`std::vector<TensorGridCTData>`: level multi-index, CT coefficient, `TensorGrid` per entry).
  A struct-of-arrays layout would avoid pointer chasing and improve memory locality.
- **Location**: `grids/sparse_grid.{hpp,cpp}` (`SparseGridBase`),
  `miscellaneous/tensor_grid/tensor_grid_combination_technique_data.hpp`,
  `grids/tensor_grid.{hpp,cpp}`, `tools/sparse_grid/sparse_grid_generation.*`, the `SGGenInstr`
  generation paths, consumers that walk the tensor grids (operators' per-TG setup, `CTCoeffTrie`
  construction, CT coefficients), bindings `combigrid/build/pysgpp/`.
- **Hypothesis**: every entry owns a heap-allocated level MI and its `TensorGrid`. Code that
  needs only levels or coefficients strides over whole entries and follows a pointer per
  tensor grid. Store the levels of all tensor grids in one `LvlMIVec` (MI-set generation already
  produces one), the coefficients in one array and the grid data separately. Per-dimension
  counts follow from level, `Lvl2GPCntFunc` and boundary offset; node lists → WP-18. Consumers
  read contiguous arrays; WP-02's column-major level copy in the trie construction may become
  unnecessary.
- **Evidence**: WP-02 heap profile `quad/dsg/equi-exp/b1/d20/L6`: per-TG `LvlMI`s 37 MB of the
  178 MB generation peak (RSS 217 MiB). WP-02's trie construction copies the levels column-major
  (transient; b0/d10 +1.5 MiB). Walking the tensor-grid list has not been a separate hot spot in
  any profile so far (per-grid-point loops, closure and trie dominate; generation ≤ 1–2 % of
  e2e except mivec). The cost may be hidden in generation and per-TG setup where tensor grids
  are tiny (b1 at high d). RP-2 sizes both.
- **Expected gain**: memory ≤ ≈ 37 MB at b1 d20 (more together with WP-18) and fewer
  allocations in generation; runtime unknown, likely small on the e2e suite (RP-2).
- **Risk**: medium–high: `SparseGrid`/`TensorGridCTData` are public (C++ and Python). Access by
  reference to an entry becomes a view/proxy. `SparseGrid::operator==`, copies and every operator
  are affected.
- **Tests**: sparse grid construction and equality tests, all operator tests; `SG_PYTHON=1`
  build and Python examples.
- **E2E filter**: full suite (generation of every case; memory).
- **Functional change**: internal layout; the public access to `TensorGridCTData` likely changes
  → proposal, the owner decides after the results (as WP-17/WP-18). Results unchanged (same
  tensor-grid order, bitwise expected).
- **Dependencies**: after RP-2 (sizing). Coordinate with WP-18 (same storage).

## WP-23 — Cross-library calls into `libsgppbase` (`base::DataVector`) (owner's question; measurement)
- **Source**: owner, 2026-10-29: hypothesis that `base::DataVector` operations cannot be inlined
  into combigrid because the class lives in the separately linked `libsgppbase.so` and is not
  header-only. LTO optimizes within one link unit only; WP-13's `-fno-semantic-interposition`
  affects calls inside a library only, and WP-11's `-fno-plt -Bsymbolic-functions` changed only
  how calls into base are made (no gain), not whether they can be inlined.
- **Location**: `base/src/sgpp/base/datatypes/DataVector.{hpp,cpp}` (read only unless the owner
  decides option (b)); combigrid paths that create or access `DataVector`s (SG/DSG row kernels and
  their scratch, `SourceFunc::evaluate` / `evaluateNormalizedInPlace`, interpolation operators,
  generation); the e2e integrands in `combigrid/benchmarks/` (protected: read only).
- **Hypothesis**: every `DataVector` member defined in `DataVector.cpp` is a PLT call from
  combigrid and from the integrands and blocks inlining / vectorization around it. Members
  inherited from `std::vector<double>` or defined in the header are unaffected. The impact depends
  on whether out-of-line members sit on per-point / per-row paths.
- **Content** (measurement; no source change kept):
  1. Inventory: base symbols referenced by `libsgppcombigrid.so` and the benchmark binaries
     (`nm -D --undefined-only` against the exports of `libsgppbase.so`, PLT call sites in
     `objdump -d`), classified per point / per row / per tensor grid / setup.
  2. Share: `perf report --sort dso,sym` of the top case of every group (high d first, 16
     threads): samples in `libsgppbase.so` plus the base PLT stubs; a per-call micro case if
     needed.
  3. Upper bound: A/B of the judged build against an experimental variant in which the hot base
     calls can be inlined (e.g. hot members moved into the header, or `BUILD_STATICLIB=1` with LTO
     across modules); full `ab e2e` + micro of the affected kernels; refcheck. Reverted afterwards.
  4. Options with expected gains: (a) combigrid-side inline access (e.g. raw `data()` / `size()`)
     on the hot paths, no interface change; (b) inline hot members in the base header (change of
     the base module → owner); (c) static linking / cross-module LTO (build configuration →
     owner).
- **Evidence**: none yet. No hot-spot table (setup, RP-1, RP-2) names a `DataVector` member of
  `libsgppbase`, but no profile was split by DSO. `libsgppbase` symbols appear in the RP-2 top
  lists `results/RP-2/profiles/quad_sg_{cc-uq,equi-exp}_b0_d2_L20-t16.txt` and
  `micro_gen_sparse_grid_cc_b1_d20_L5-t1.txt` (not read by the master). Candidates: `DataVector(n)`
  zero-filled scratch (10.7 / 17.8 % of the sg d2 samples at RP-1 → WP-05), node `DataVector`s in
  generation (→ WP-18), per-point `const DataVector&` accesses in the integrands (52–70 % of the
  time at high d).
- **Expected gain**: unknown; likely small in combigrid's own loops (no base symbol among the hot
  spots), possibly material if the integrands' per-point accesses are out-of-line calls.
- **Risk**: low (measurement; experimental variants are reverted).
- **Tests**: `perf.py test` for the experimental variant; refcheck.
- **Micro**: the existing `micro/*` cases of the affected kernels; add a per-call case if needed.
- **E2E filter**: full suite for the upper-bound A/B; top cases per group for the profiles.
- **Functional change**: none in this WP. Options (b) and (c), and any change of the base module or
  the build configuration, are decided by the owner after the results.
- **Dependencies**: none; scheduled after WP-03 (owner 2026-10-29). Its result feeds WP-25's
  question whether `SourceFunc` (and the cache) can move into the base module without losing
  inlining.
- **Result** (rejected, owner 2026-10-29: NO-GAIN; [summary](summaries/WP-23-cross-library-calls.md)):
  combigrid imports only `DataVector()`, `DataVector(n)`, `DataVector(init_list)`, `DataMatrix(r,c)`
  and base's global `operator new/delete`; no call per point or row (integrands use only
  `x.size()` / `x[k]`, inline). Share ≤ 0.09 % at d ≥ 7; sg d2 `DataVector(n, 0.0)` 2.2 / 3.0 % =
  zero-fill + page faults (→ WP-05). Upper bound (4 ctors inline): e2e 38.423 → 38.462 s (0.999x),
  micro 1.000x, `tg/iterate_mutable` micro 0.937 → (b)/(c) dropped. Variant without base's
  `operator new` replacement: 0.982x (false sharing in `computeNeighborGPWithWeight`), memory
  0.952 → WP-32, WP-33.

## WP-24 — Vector-valued source functions: exploration (owner's request; decision data)
- **Source**: owner, 2026-10-29. Support f: Ω → ℝ^m. Today `SourceFunc` wraps
  `double(const DataVector&)` only; multi-output problems need m separate operator runs
  (CLAUDE.md §6). First explore (this WP), then implement (WP-29); vector-specific optimizations
  later (WP-30). Owner: avoid two separate code paths (scalar vs. vector) if possible, but decide
  after the options and their performance impact are known.
- **Location** (read; prototypes only): `functions/source_functions/source_function.{hpp,cpp}`;
  all operators (`operators/quadrature/quadrature.cpp`, `deltas_sparse_grid_quadrature.{hpp,cpp}`,
  `operators/global_interpolation/*`, `operators/linear_interpolation/*`) and their scratches
  (`tools/operators/*`, `miscellaneous/data_scratches/*`); umbrella `sgpp_combigrid.hpp`; bindings
  `combigrid/build/pysgpp/`.
- **Questions**:
  - Output representation: runtime m (`DataVector` / `std::span<double>` out-parameter) vs.
    compile-time m (template parameter, `std::array`); scalar as m = 1 of the vector path vs. a
    separate scalar path (template on the value type or two code paths).
  - Operator results and layouts: quadrature returns m integrals, interpolation m values per point
    (with WP-09: points × m). Accumulation in the row kernels (m sums per row, SIMD over m), DSG
    coefficient sums, barycentric interpolation over a tensor of m-vectors (m innermost vs.
    outermost), linear-interpolation corners.
  - Performance (prototype the SG quadrature row kernel and one interpolation kernel, e.g.
    `interpolateFirstDim`, per candidate design): (1) scalar cost vs. today on cases equivalent to
    the judged e2e cases (must be ≈ 0 for the recommended design); (2) vector gain vs. m scalar
    runs for m = 1, 2, 4, 8, 32 at low and high d (grid-point and weight work amortized over m).
  - Interplay: WP-17 (batched evaluation: batch × m), WP-25 (cache records of m values), WP-09
    (multi-point interpolation), WP-23 (where `SourceFunc` lives; inlining), Python (numpy arrays,
    GIL path).
  - Interface: existing scalar C++ callers and Python callables keep working with unchanged
    results; list every public C++/Python change and the effect on the protected benchmarks
    (`perf_e2e.cpp`, `perf_reference.cpp` use the scalar API).
- **Deliverable**: summary with the options, measured scalar and vector costs, the recommended
  design, the API change list and an implementation plan (WP-29 scope, split per operator if
  large) → owner decides. No production code kept (prototypes in an unprotected comparison
  benchmark or reverted).
- **Expected gain**: decision data. Vector path: up to ≈ m-fold less grid work than m scalar runs
  (integrand cost unchanged).
- **Risk**: low (exploration). **E2E filter**: none required (prototype measurements).
- **Functional change**: none in this WP; WP-29 is an agreed interface extension whose form the
  owner decides after this WP.
- **Dependencies**: after WP-23 (owner 2026-10-29: before WP-04). Coordinate with WP-17, WP-25.
- **From WP-23**: `SourceFunc::evaluate` is LTO-inlined into all kernels; per point only the
  `std::function` indirect call remains; the integrands touch the `DataVector` only through inline
  `std::vector` members (no base call per point).
- **Result** (accepted 2026-10-30, [summary](summaries/WP-24-vector-valued-exploration.md)):
  designs compared on copies of the SG row loop, DSG row loop and per-TG global interpolation
  (1 thread, m = 1/2/4/8/32). Scalar cost (m = 1 vs. today): **T 0.974–1.001**; one path rt
  1.28–1.45 (SG) / 1.14–1.27 (DSG); compile-time m 1.11–1.21; row buffers 1.24–1.75; per-row batch
  1.15–1.41 (SG; b0 rows have 3 points); interp m-innermost 1.03–1.16, innerk 0.99–1.13. Production
  prototype of T (SG quad + global interp, `results/WP-24/production-prototype.patch`): e2e
  `^quad/sg/|^interp/|^mivec/` 16.254 → 16.107 s (1.009x, 0 SLOWER), memory 1.002, refcheck OK, 102/104
  reference cases bitwise (2 × 1 ulp). Vector gain vs. m scalar runs (m = 2/4/8/32): SG d10 L4
  1.39/1.67/2.12/2.56, SG b1 d20 1.44/1.66/2.05/2.37, SG d2 L16 0.82/1.01/1.19/1.33, DSG b0 d10 L7
  1.45/1.77/2.30/2.77, DSG b1 d20 1.30/1.43/1.71/1.89, interp cc d5 1.06…1.27, cheb1 d5 1.28…2.08
  (includes ILP of m independent latency-bound outputs). Runtime m ≈ compile-time m (≤ 5 %). Owner
  decisions → WP-29a–d.

## WP-25 — `SourceFunc` caching: design exploration (owner's request; decision data)
- **Source**: owner, 2026-10-29. The e2e functions are cheap, so caching is slower than
  recomputing (`constants::source_func::USE_CACHE = false`; the source-function cache and the
  persistent cache helpers in `miscellaneous/caching/` are not properly implemented, CLAUDE.md).
  Expensive functions need memory- or disk-based caching, and the per-evaluation overhead must be
  balanced. Requirements:
  1. Caching in `SourceFunc` or a subclass, independent of the operator (values cached by
     quadrature are usable for interpolation and vice versa).
  2. Three policies (templates?): none (today), always, adaptive (decides from the execution
     environment and the function whether to cache).
  3. A soft memory limit (e.g. 1 GB); the behavior at the limit is proposed by this WP (e.g. stop
     inserting, evict (LRU / CLOCK / cost-aware), spill to disk).
  4. A disk tier, temporary (files created on demand, used only during the run, deleted on
     termination, internal format) or persistent (an existing file is loaded on creation and kept
     after termination; at the end of every operator all evaluated values are in the files; writes
     may be deferred until then).
  5. Possibly move `SourceFunc` (with the cache) into the base module for reuse by other modules.
  External libraries are preferred over writing from scratch where they fit.
- **Questions**:
  - Gain bound: per e2e case, total evaluations vs. distinct points (duplicate evaluations of the
    CT; reduced representations such as Tasmanian/SGMK evaluate each point once, combigrid/claude/module-reference.md) and
    across operators on one sparse grid; break-even evaluation cost (ns) per design at 1 and 16
    threads.
  - **Prototype removed** (owner commit 6dfcf971a, 2026-10-29): `miscellaneous/caching/`
    `persistent_cache.hpp`, `serializer.hpp`, `source_function_caching/source_function_cache.
    {hpp,cpp}` are deleted. Read them for ideas with `git show 6dfcf971a^:<path>`; check which
    caching hooks remain (`constants::source_func::USE_CACHE`, `SourceFunc` members) and note
    CLAUDE.md lines that are now outdated (the owner edits CLAUDE.md).
  - Key: bitwise unit- or user-domain coordinates (are shared points of nested node families
    bitwise identical across tensor grids and levels: CC `cos`, equidistant, domain mapping since
    WP-01?) vs. quantized coordinates vs. discrete keys (node family, level, index per dimension).
    Operator independence and persistence across runs and domains need a stable key; hashing cost
    at d = 20.
  - In-memory structures: thread safety under the operators' OpenMP loops (sharded, lock-free,
    per-thread + merge), bytes per entry (key + m values, WP-24), eviction. Libraries to compare
    (license, SCons integration, speed): e.g. parallel-hashmap, Boost / Abseil flat maps with
    sharding, TBB `concurrent_hash_map`, libcuckoo. Disk: memory-mapped flat files, LMDB,
    RocksDB / LevelDB, SQLite, HDF5. Ideas from the removed `miscellaneous/caching/` prototype.
  - Policy mechanism: compile time (policy template: "none" costs nothing, but operators become
    templates or need type erasure) vs. run time (a branch per evaluation or per batch). "None"
    must cost nothing measurable on the judged suite.
  - Adaptive policy: inputs (measured cost of the first k evaluations, lookup / insert cost,
    expected hit rate from the sparse-grid structure, threads, free memory, disk speed), decision
    point (per operator call / per batch), hysteresis.
  - Memory limit: accounting (bytes per entry incl. allocator overhead), behavior at the limit,
    interplay with the disk tier.
  - Disk tier: file format (header with version, d, m, key scheme, domain / function id for
    validation), deferred writes and the flush at the end of each operator, crash safety, loading,
    concurrency, temporary-file location and cleanup (also on abnormal termination).
  - Interplay: WP-17 (batch lookup, evaluate the misses as a batch), WP-24 (vector records),
    WP-23 (a `SourceFunc` in `libsgppbase.so` is a cross-library call unless header-inline; since
    WP-13 `SourceFunc::evaluate` is called directly inside combigrid), Python callables (serial
    under the GIL, benefit most), the operator API (how a cache is passed and shared), and the
  planned dimension-adaptive refinement (header note): values of earlier refinement steps are
  reused when the MI set grows, which favors keys independent of operator and step.
- **Deliverable**: summary with design options, prototype measurements (lookup / insert ns at 1 /
  16 threads, hit rates, break-even costs, bytes per entry, disk throughput), library comparison,
  recommended design and implementation split (provisionally WP-26 in-memory + none / always +
  memory limit, WP-27 adaptive, WP-28 disk tier) → owner decides (dependencies, base-module move,
  limit behavior, default policy). No production code kept.
- **Measurement**: expensive-function cases in an unprotected comparison benchmark (as WP-09 /
  WP-17): an integrand with configurable cost, cross-operator reuse (quadrature, then
  interpolation), a Python callable. The owner decides whether cases enter the protected suites.
- **Expected gain**: decision data; expensive functions up to the duplicate-evaluation ratio, full
  reuse across operators and (persistent tier) across runs. Judged suite: unchanged.
- **Risk**: low (exploration).
- **Functional change**: none in this WP; caching is an agreed functional extension (owner
  2026-10-29) whose design the owner decides after this WP.
- **Dependencies**: after WP-24 (record layout) and WP-23 (cross-library inlining); before WP-04
  (owner 2026-10-29). Coordinate with WP-17.
- **From WP-23** (rejected; finding): `SourceFunc::evaluate` is LTO-inlined into all kernels (per
  point only the `std::function` indirect call). Moving `SourceFunc` (or a per-point cache lookup)
  into base keeps this only if those functions stay header-inline; otherwise every point gets a
  non-inlinable cross-library call. Base's global `operator new` replacement (64-byte aligned,
  whole process) affects the bytes per cache entry; WP-33 may change it.
- **From WP-24** (accepted 2026-10-30; design T): scalar `SourceFunc` stays as is and a separate
  `VectorSourceFunc(callable(point, std::span<double> out), nOutputs)` is added (WP-29); the
  cache must serve both types without merging them (the owner rejected the one-class variant T′)
  and keep `SourceFunc::evaluate` / `VectorSourceFunc::evaluate` header-inline or LTO-visible.
  Record = key + m doubles (m fixed per function → fixed-size records; m in the disk header); one
  lookup serves all m outputs; keys independent of m. The kernels will be templates over the value
  type (`tools::ScalarValues` / `VectorValues`), so a compile-time cache policy can ride on the
  same template parameter. WP-17's batches span several rows or a whole tensor grid (b0 rows have
  3 points) → batch lookups at that granularity. WP-29 runs after RP-3 and before the caching
  implementation (owner 2026-10-30); the caching WPs then add the cache to both types.
- **Result** (accepted 2026-10-30, summary `summaries/WP-25-caching-exploration.md`, all answers
  with numbers in `results/WP-25/design-options.md`): design **W** — a cached function is a plain
  `SourceFunc` whose stored callable looks the point up first; class, kernels and policy "none"
  unchanged (0 cost by construction). A run-time policy branch per evaluation cost 0.987x on the
  suite (15/38 SLOWER, all quadrature) → rejected. Gain bound (evaluations / distinct points): quad/sg
  2.8–13.6, quad/dsg 1.00, interp 2.2–7.8 per call / 34–499 over p calls, interplin 2.6–26, mivec
  1.5–5.5; e2e integrands (cost ≈ 0) always lose (0.10–0.33x). Break-even (always): SG 120–310 ns
  (1 t) / 270–630 ns (16 t); warm 85–160 / 120–220 ns. Python callables: cold 1.9–5.4x, warm
  1925–2502x at 16 t (hits skip the GIL). Kept: `benchmarks/perf/perf_cache_proto.hpp`
  (`micro/cache/...`, 292 cases, +~3 min per full `run micro`), `benchmarks/perf/perf_cache_counts.cpp`
  (gain bound, 25 s, 1.1 GiB), `tests/functions/source_functions/source_function_test.cpp`. Order
  (owner): WP-26 → WP-28 → WP-27 after WP-29a–d, before WP-04.

## WP-26 — `SourceFunc` caching: in-memory cache, policies none / always, soft memory limit
- **Source**: owner, 2026-10-29; design W per the owner's decision on WP-25 (2026-10-30).
- **Scope** (WP-25 design W): `SourceFunc` (and `VectorSourceFunc`, WP-29) keep no per-evaluation
  check; caching lives in the stored callable (cache held through a `shared_ptr`, copies share it).
  `SourceFunc` gets one member for the end-of-operator hook (null for plain functions, read once
  per operator call; all 4 operators call it). Key = bitwise user-domain point (XXH3: 3.6–18.6 ns
  at d 2–20); records key + m doubles. One shared table: 64 shards × spin lock + per-shard record
  arena (chunks of 128 records) + an index of 4-byte ids (Boost `unordered_flat_set` or own open
  addressing — decision 5): lookup 78 / 253 ns (1 t, n = 1e4 / 1e6, d = 10), 12 / 21 ns wall (16 t),
  insert 59 ns wall (16 t); 8 (d + m + 1) + ~10 bytes per entry. Soft limit: per-shard accounting,
  limit split evenly, stop inserting at the limit (WP-28 adds spill). Unified domain mapping: one
  helper with pinned (unfused) rounding, per TG node only, so quadrature and interpolation produce
  bitwise identical user-domain points (today 44–77 % overlap on non-unit domains; quadrature
  points move ≤ 1 ulp → refcheck) — decision 6. Python: `pysgpp.CachedSourceFunc` (+ vector
  variant after WP-29). Remove the removed prototype's dead leftovers: `constants::source_func::
  USE_CACHE`, `CacheId` (`type_defs.hpp`), comments in `tools/os/os.hpp`, `data_vector_hash.hpp`
  (`DataVectorHash` puts all dyadic keys into 1 of 256 shards), `sgpp_combigrid.hpp:18`.
- **Open decisions** (owner, before the prompt): (1) construction API: (A) `SourceFunc(func, cache)`
  constructor · (B) thin subclass `CachedSourceFunc` without virtuals (`cache()` / statistics,
  maps to `pysgpp.CachedSourceFunc`) · (C) factory `makeCachedSourceFunc` — WP-25 recommends B;
  (2) configuration: shared cache object (`std::make_shared<SourceFuncCache>(CacheConfig{…})`,
  shareable across functions / grids / calls, statistics, `flush()` / `clear()`) and/or a
  `CacheConfig` passed directly — recommends both; (3) `CacheConfig` contents for WP-26: policy
  (run-time field: always / adaptive; "none" = plain `SourceFunc`), memory limit (disk fields at
  WP-28, adaptive fields at WP-27); (4) `CachedVectorSourceFunc` on the same cache class (m =
  run-time record field); (5) index: Boost.Unordered (BSL-1.0, header-only, new library dependency;
  with TBB headers present needs `BOOST_UNORDERED_DISABLE_PARALLEL_ALGORITHMS`) vs. own open
  addressing (lock-free reference: lookups 22–44 % faster at 1 t, but no growth); (6) unify the
  domain mapping (round-off change on non-unit domains) for cross-operator hits; plus where the
  cache lives (base or combigrid; hit path ≥ 50 ns, `SourceFunc::evaluate` stays inline either way).
- **Owner (2026-10-31)**: decisions 1–6 and the cache location are not taken up front. The work
  session first works out each decision (options, advantages / disadvantages with numbers from
  WP-25 or quick measurements, impact on WP-27 / WP-28, Python, dimension-adaptive refinement,
  its recommendation), presents them to the owner **in the session** and waits; the owner decides
  together with the session; then it implements. Record the decisions in the summary.
- **From WP-29d**: Python `VectorSourceFunc` is a thin `std::function` adapter (`PyCallableHolder`
  `call` / `callVector`, registry template per function type), so a C++ cache wrapping either
  function type sits behind it unchanged; Python hits would also skip the GIL (WP-25: 1925–2502x
  warm at 16 t). `pysgpp.CachedSourceFunc` follows the `VectorSourceFunc.i` pattern
  (`COMBIGRID_SOURCE_FUNC_EXCEPTION` before `%extend`, python-bindings.md "How to extend" 6).
- **Measurement**: full judged A/B (no regression: plain `SourceFunc` unchanged, the hook is read
  once per operator call; unified mapping may shift quadrature at round-off); comparison benchmark
  `micro/cache/...` (`perf_cache_proto.hpp`) switched to or extended with the production cache:
  always vs. none on cheap and 1 µs functions, 1 / 16 threads, cross-operator reuse, Python
  callable; peak memory with and without the limit.
- **Tests**: cached == uncached bitwise for every operator, node family, boundary offsets 0 / 1,
  non-unit domains; cross-operator reuse (hits between quadrature and interpolation); limit
  behavior; concurrency (TSan only memory-capped); `source_function_test.cpp` (WP-25) stays green.
- **Functional change**: agreed (owner 2026-10-29 / 2026-10-30: design W); interface details per
  decisions 1–6.
- **Dependencies**: WP-25 accepted; after WP-29a–d, before WP-28 / WP-27 / WP-04 (owner
  2026-10-30); adds the cache to `SourceFunc` and `VectorSourceFunc`.
- **Accepted** (owner 2026-11-01; summary `summaries/WP-26-caching-in-memory.md`): decisions 1 B
  (`CachedSourceFunc : SourceFunc`, `CachedVectorSourceFunc`), 2 both (shared `SourceFuncCache` /
  own cache), 3 `SourceFuncCacheConfig{memoryLimit = 1 GiB, nShards = 64}`, 4 same cache class
  (m fixed by the first function), 5 Boost.Unordered ≥ 1.81 + XXH3 ≥ 0.8 (system headers, CI
  linux-full `libxxhash-dev`; detection in `tools/defines/dependencies_defines.hpp`, classes always
  compiled, constructors throw `base::dependency_exception` without them), 6 fused `std::fma`
  mapping (`tools::mapToDomain`) in all operators, location combigrid, NaN never stored. Owner's
  refactoring: virtual `finishOperatorCall()` (cost → WP-17), slicing rejected at compile time.

## WP-27 — `SourceFunc` caching: adaptive policy
- **Scope**: the adaptive policy per WP-25's cost model (measured evaluation cost, hit-rate
  estimate, threads, free memory, disk), decision point and hysteresis. Its overhead on cheap
  functions must be negligible (full judged A/B if it becomes the default).
- **From WP-25**: decide per operator call at the end-of-operator hook (time the first k misses,
  compare with the measured lookup cost and hit rate); "off" installs the raw callable — a
  per-evaluation bypass flag runs at 0.69–0.97x of "none". Compile-time policies not needed (2–5 ns
  near break-even, doubles the kernel code). Break-even numbers: WP-25 entry. Smallest value of
  the three caching WPs (only matters for functions near break-even).
- **Tests**: decisions for synthetic cheap / expensive functions (deterministic: injected cost
  measurements); results bitwise identical whatever the decision.
- **Dependencies**: WP-26 and WP-28 (owner 2026-10-30: 26 → 28 → 27); the owner decides the
  adaptive fields of `CacheConfig` before the prompt.
- **Owner (2026-11-01)**: as WP-26 / WP-28, **all** open decisions of the adaptive caching (config
  fields, `CachePolicy::Adaptive` semantics, decision point / hysteresis, "off" mechanism, interplay
  with the WP-28 storage policies) are worked out by the session (options, pros / cons with numbers,
  recommendation), presented to the owner **in the session** and decided before implementing.
- **From WP-28**: `CachePolicy` enum (MemoryOnly / TemporaryStorage / PersistentStorage) is
  extensible; `Adaptive` was left to WP-27 (spill / persist only above a measured cost). Storage
  policies pay for functions ≳ 10 µs (16 t) / ≳ 1–3 µs (1 t); spill only for clearly more expensive ones.
- **From WP-40** (accepted 2026-11-02): public headers stay library-free — new members of
  `SourceFuncCache` / the table / the store use forward-declared types or live in the `.cpp` /
  internal headers; run `combigrid/perf/results/WP-40/check_public_headers.sh` after header
  changes. `CachePolicy` / `SourceFuncCacheConfig` in the public header must not depend on
  `SGPP_COMBIGRID_*` macros. Cache micro baseline = the post-WP-40 `perf_micro` binary (129
  `micro/cache/...` cases: `production`, `sol`, `none`, `always` / `warm`, storage policies, disk).
- **From WP-26**: "off" per call needs a callable swap at the hook (operators get `const
  SourceFunc&`; races if one function runs in concurrent operator calls) or a per-evaluation flag
  (WP-25: 0.69–0.97x) → decide there; add the policy field to `SourceFuncCacheConfig` (aggregate →
  source-compatible). The hook is now virtual (`finishOperatorCall()`, overridden by the cached
  classes).
- **Accepted (owner 2026-11-03)** (`summaries/WP-27-caching-adaptive-policy.md`, decisions
  `results/WP-27/decisions.md`): `CachePolicy::Adaptive` (no new config field) switches among
  None / MemoryOnly (start) / TemporaryStorage; hit-rate-weighted rules c_f vs.
  E = (h c_hit + (1−h) o_miss) / h with factors 0.8 / 1.25 / 1.5 / 1.2 (`ADAPTIVE_*` in
  `constants.hpp`); in-call windows of 64 timed evaluations; cold start bound h = 1 until 2^16
  lookups; None left by probes (backoff 1…64); mode word in the adaptive callables only (plain
  `SourceFunc` / other policies unchanged); rdtscp timer, one point in P = 64 timed. Judged e2e
  0.999x, memory 1.003, refcheck OK; cost-0 functions 0.57–0.86x of plain (vs. "always"
  0.07–0.30x), 1 µs function 0.91–1.03x of "always". Follow-ups → WP-41, WP-42 (late);
  Adaptive as default not planned (owner 2026-11-03).

## WP-28 — `SourceFunc` caching: disk tier (temporary / persistent)
- **Scope**: per WP-25: temporary tier (files on demand, internal format, deleted at termination,
  also on abnormal exits where feasible) and persistent tier (load an existing file on creation,
  keep it after termination, all values evaluated by an operator in the files at its end; deferred
  writes allowed); spill from the memory limit; file validation; concurrency.
- **Measurement**: write / read throughput, cold vs. warm runs with the persistent cache, overhead
  vs. in-memory.
- **Tests**: persistence round trip (run, terminate, reload → same results, no evaluations),
  temporary cleanup, mismatched / corrupted files detected, limit + spill.
- **From WP-25**: flat file (header: magic, version, key scheme, d, m, function id; record count
  updated after the data = crash-safe tail), loaded at creation (26–70 ns/record at 16 t); new
  records = shard arena tails appended at the end of each operator (157–1569 ns/record incl. sync,
  38–260 MB/s on this SSD). Temporary: `O_TMPFILE` / `mkstemp` + `unlink` /
  `FILE_FLAG_DELETE_ON_CLOSE`. Memory primary, write-behind at the hook, spill + compact index at
  the limit (`results/WP-25/design-options.md` §11). Stores compared: LMDB lookup 0.7–1.2 µs
  (50–83 ns wall at 16 t), write 1–3.5 µs; RocksDB 3.6–4.4 µs (13–17 B/record compressed); SQLite
  10–13 µs; HDF5 bulk only; random disk hits (`pread` 1.4–1.6 µs) pay only for functions ≳ 5 µs.
  Not measured: cold-SSD hits, eviction hit rates under a limit.
- **Dependencies**: WP-26; before WP-27 (owner 2026-10-30: 26 → 28 → 27); the owner decides the
  disk fields of `CacheConfig` before the prompt.
- **Owner (2026-11-01)**: as WP-26, the disk fields of `SourceFuncCacheConfig` (temporary /
  persistent tier, path, function id / file validation, spill policy at the limit, flush timing)
  are worked out by the session (options, pros / cons with numbers, impact on WP-27, Python,
  dimension-adaptive refinement, recommendation), presented to the owner **in the session** and
  decided before implementing.
- **From WP-26** (accepted 2026-11-01): flush at the virtual `finishOperatorCall()` (arena tails
  per shard; `CachedSourceFunc` / `CachedVectorSourceFunc` override it, all 8 operator overloads
  call it once); one file per cache; needs a function id in the config. Table:
  `misc::BoostPointValueTable` (`miscellaneous/caching/boost_point_value_table_*`), shards (power
  of two ≤ 64) each `SpinLock` + counters in one cache line, `RecordArena` chunks of 128 records
  `[hash|x|f]`, index `boost::unordered_flat_set<uint32_t>`; soft limit split per shard (stop
  inserting); d fixed at the first lookup (other d bypass); NaN not stored. Limits below 64
  chunks store nothing; 0.4–1 % duplicate evaluations at 16 t on small grids. Library macros:
  `SGPP_COMBIGRID_COMPILE_BOOST_POINT_VALUE_TABLE` (only in `.cpp` / internal files). Python:
  `CachedSourceFunc.i`. Shard counters must stay in the lock's cache line (after the index: 16 t
  lookups 1.12–1.30x slower).

- **Summary (2026-11-01)**: PROPOSED (`summaries/WP-28-caching-disk-tier.md`, decisions
  `results/WP-28/decisions.md`): LMDB store (`misc::LmdbPointValueStore`), `CachePolicy`,
  `file`, `storageSpaceLimit`, `flush()`, `clear(bool)`; judged e2e 1.000x, memory 1.004.
  Owner's refactoring 1e279c1d0 (file moves / split of the LMDB store, `tools/caching/lmdb_tools`,
  `constants.hpp`, `SConstruct`, `SGppConfigure.py`, `perf_cache.hpp`) → re-check session
  (correctness + benchmarks) before the decision.
- **Accepted (owner 2026-11-02, ef1e4aaf4)** with the re-check (`summaries/WP-28-recheck.md`): owner's
  refactoring (store split into `misc::lmdb_point_value_store::FileInterface` / `ReadSlot` /
  `FileHeader`, `LMDBPointValueStore`, `tools/caching/lmdb_tools`, `constants::lmdb_point_value_store`,
  SCons `USE_LMDB`) + 4 fixes (no-Boost / no-LMDB builds, `CacheFileException` base in a named
  namespace); e2e 1.002x vs. WP-28-before, refcheck OK, disk numbers reproduced. Owner's decisions
  on the findings: default `storageSpaceLimit` = 32 GiB (`constants.hpp`; doc fixed by the owner);
  public headers reaching `lmdb.h` / `xxhash.h` / Boost → WP-40; `detectLMDB` / `USE_LMDB` match
  `detectGSL` / `detectZlib` (always run, auto-enable if found, `USE_X=1` aborts if missing) →
  by design, only `build-and-ci.md` lacks `USE_LMDB` (→ WP-40).

## WP-39 — Caching disk tier: append-only log write path + parallel load (from WP-28)
- **Owner decisions** (archived 2026-12-17): caching design W (bitwise user-domain keys, sharded table, stop inserting
  at the limit, public headers library-free, default `storageSpaceLimit` 32 GiB): HISTORY.md "Owner decisions (archive)".
- **Source**: WP-28 summary, "Profile shift / follow-ups".
- **Idea**: the persistent hook appends new records to an own append-only log (25–67 ns per
  record, `results/WP-28/iobench.cpp`) instead of serialized LMDB writes (0.72–3.23 µs per new
  point, one writer, ≈ one dirty 4 KiB page per record); LMDB (or own sorted index runs) only for
  points beyond memory; larger spill batches (4096 instead of 256: −30 %). Load persistent files
  in parallel (WP-25: 26–70 ns/record at 16 t vs. 0.15–0.27 µs serial; d20 16 t warm is
  load-bound: 0.44x vs. uncached).
- **Status**: planned; the owner places it (WP-27 accepted 2026-11-03). File format change →
  needs the owner's OK on compatibility with WP-28 files. Adaptive's TemporaryStorage mode uses
  the same write path (WP-41 re-measures if this runs first).

## WP-40 — Caching: library-free public headers + caching leftovers (from the WP-28 re-check)
- **Source**: WP-28 re-check summary, findings 2, 3 (doc only) and 5; owner 2026-11-02.
- **Finding**: the owner's refactoring 1e279c1d0 removed the store's pimpl and the forward
  declarations (left commented out, `// namespace misc {...}`). The umbrella / public
  `source_function_cache.hpp` now includes `boost_point_value_table.hpp` → shard →
  `boost/unordered`, `dependencies_defines.hpp` (`xxhash.h`, `lmdb.h`) →
  `lmdb_point_value_store_file_interface.hpp` (`lmdb.h`). User TUs need these headers, and the
  layouts of `Shard` / `FileInterface` depend on the configuration defines (a user TU compiled
  without `-DSGPP_COMBIGRID_DISABLE_*` against a library built with them sees different
  definitions: ODR). Breaks the CLAUDE.md rule "only `.cpp` / internal files include `xxhash.h` /
  `lmdb.h`". SWIG unaffected.
- **Scope**: (1) public headers library-free again: pimpl or forward declarations so that no
  public header (umbrella closure) includes `boost/unordered*`, `xxhash.h`, `lmdb.h` or depends on
  `SGPP_COMBIGRID_*` configuration macros for a class layout; the state at 73d6b3ac6 (pimpl
  `Impl`, forward-declared table) cost nothing (refactoring 0.999x) — keep at least its hot-path
  indirection count. Respect the owner's file structure (`miscellaneous/caching/...`, one type per
  file, no nested types: CLAUDE.md §5). (2) Leftovers in the caching files: "TODO: Document" on
  `FileInterface`, `ReadSlot`, `lmdb_tools`, `constants::lmdb_point_value_store`; "TODO: Cache
  design" in `cache_file_exception.hpp`; `lmdb_point_value_store_file_header.hpp` without
  `#pragma once` / `<cstdint>`; `read_slot.hpp` uses `MDB_txn` without `<lmdb.h>`;
  `file_interface.hpp` lacks `<memory>`, `<mutex>`, `<string>`; `lmdb_tools.{hpp,cpp}` lack
  `<cstddef>` / `<algorithm>`; quoted include in the stub branch of `lmdb_point_value_store.cpp`;
  `using namespace` in two `.cpp` files (cpplint). (3) `combigrid/claude/build-and-ci.md`: add
  `USE_LMDB` (same semantics as `USE_GSL` / `USE_ZLIB`) and the optional caching dependencies;
  CLAUDE.md §6 caching line if names change. (4) Stale name `misc::PointValueTable` in the
  `perf_cache.hpp` file comment; file list of `results/WP-28/tsan.sh` if files move; the dead
  `functions/source_functions/source_function_hook.hpp` (tracked, included nowhere; superseded by
  the virtual `finishOperatorCall()`, WP-26) → delete if confirmed unused (also bindings).
  (5) **Micro suite compaction** (owner 2026-11-02): remove the decided prototypes of both
  feature suites. Today `perf_micro --list` = 827 cases, of which 384 `micro/cache/...` and
  267 `micro/vec/...`; only ≈ 46 classic hot-spot cases.
  - Caching (`perf_cache_proto.hpp`, `perf_cache.hpp`): remove the prototype tables / variants
    `oldproto`, `boost_cfs`, `phmap`, `sharded_mutex`, `sharded_oa_spin`, `sharded_spin`,
    `perthread`, `bypass_*`, hashes `fnv_proto` / `wy` (≈ 255 cases; decided in WP-25 / WP-26,
    results kept in `results/WP-25/`, `results/WP-26/`). **Keep**: every `*production*` case,
    `op/.../none` (plain `SourceFunc` reference; move its registration into `perf_cache.hpp` if
    the proto header goes), `lookup|insert/sol`, `hash/xxh3`, `memory/production`, all WP-28
    `disk/*` + storage-policy `op` variants, and the flat-file prototypes `disk/flat_write`,
    `flat_write_sync`, `flat_load`, `pread_hit` (comparison for WP-39) — the latter **must delete
    their files** (`FlatFile` in `perf_cache_proto.hpp` leaves `/var/tmp/sgpp_perf_cache_*`;
    clean up as `perf_cache.hpp`'s `BenchFile`). Expected ≈ 130 cache cases afterwards.
  - Vector-valued (`perf_vector_proto.hpp`): remove the WP-24 prototype cases `micro/vec/...`
    (267; design T decided, WP-29's production `*_vec` / `*_scalar_x_m` cases in `perf_micro.cpp`
    cover the code). Keep helpers the production cases use (move them into `perf_micro.cpp` or a
    small header).
  - Existing kept case names keep their meaning (README rule). Delete headers that become empty.
    Report: case counts before / after, `perf_micro` build time and binary size before / after,
    whether `perf_cache_counts.cpp` depends on removed code (keep it working).
  - Update `perf/README.md` (layout, "Micro suite composition", classic-case filter if it can be
    simplified) and the `perf_cache.hpp` file comment.
- **Tests**: full suite (debug, normal, ASan); build matrix of the re-check
  (`-DSGPP_COMBIGRID_DISABLE_BOOST_POINT_TABLE`, `-DSGPP_COMBIGRID_DISABLE_LMDB_STORE`, both);
  a check that the umbrella header's include closure contains none of the three libraries
  (e.g. `g++ -H` / `-M` on a TU that includes `sgpp_combigrid.hpp`); Python rebuild
  (`SG_PYTHON=1`) + `python_checks.py`.
- **Benchmarks**: memory-only cache micro (`micro/cache/...`, the 42 cases of the re-check;
  production variants only after the compaction) and the disk cases; the kept cases must report
  the same numbers before / after the compaction (same names, same work); judged e2e: `.text` of the operators unchanged → filtered A/A suffices
  (WP-29d precedent), else full suite.
- **Expected gain**: none (hygiene / correctness); must stay runtime-neutral (cache lookups ±1 %).
  Micro suite ≈ 827 → ≈ 300 cases; faster `perf_micro` builds; less benchmark code to maintain.
  **Risk**: low–medium (an extra indirection on the lookup path). **Functional change**: none
  intended. **Dependencies**: WP-28 accepted. Before WP-27 (which extends the same classes).
- **Accepted (owner 2026-11-02)** (`summaries/WP-40-caching-headers-micro-compaction.md`):
  forward declarations only (`source_function_cache.hpp` → `misc::BoostPointValueTable` /
  `misc::LMDBPointValueStore`; table header → `boost_point_value_table::Shard`; store header →
  `FileInterface`); shard / file_interface / read_slot included only by `.cpp` files; no new
  indirection (`shards_` / `interface_` already `unique_ptr`). Repeatable check
  `results/WP-40/check_public_headers.sh` (no library header in the umbrella closure, no
  `SGPP_COMBIGRID_*` macro test in public headers, same closure with / without `DISABLE_*`).
  `CacheFileException`: `message_` member instead of the `MessageHolder` base (new test
  `tests/miscellaneous/cache_file_exception_test.cpp`); `source_function_hook.hpp` deleted;
  micro 827 → 305 cases (`perf_vector_proto.hpp` deleted, helpers in `perf_micro.cpp`;
  `op/.../none` registered in `perf_cache.hpp`; `FlatFile` cleans up); classic-case filter now
  `^micro/(?!cache/)(?!.*(_vec|_scalar_x_m)/)` (old one for pre-WP-40 snapshots). Judged e2e
  0.998x, memory 1.005, refcheck OK; 745 / 767 functions byte-identical (all cache lookup /
  insert code); flagged micro SLOWERs = placement in the rebuilt `perf_micro` binary (hybrid
  snapshot: library change alone neutral) → future cache micro A/Bs compare against the new
  binary. Follow-ups → WP-38.

## WP-41 — Adaptive caching: disk rule weighted by the number of active threads (from WP-27)
- **Owner decisions** (archived 2026-12-17): caching design W (bitwise user-domain keys, sharded table, stop inserting
  at the limit, public headers library-free, default `storageSpaceLimit` 32 GiB): HISTORY.md "Owner decisions (archive)".
- **Source**: WP-27 summary, "Profile shift / follow-ups"; owner 2026-11-03: plan late.
- **Finding**: the LMDB writes of TemporaryStorage are serialized, but the adaptive controller
  measures the miss overhead per thread. With memory limit 0, a 1 µs function and 16 threads the
  exploration MemoryOnly → TemporaryStorage → MemoryOnly → None within one call costs 244 ns per
  evaluation vs. 73 ns plain (TemporaryStorage policy 489 ns).
- **Idea**: weight the measured disk write cost (E_disk's miss overhead) with the number of
  threads active in the operator call (or measure wall-clock throughput of the serialized
  section), so the rule `c_f > 1.5 E_disk` (`ADAPTIVE_TO_DISK_FACTOR`) rejects the disk earlier.
  Expected: limit-0 exploration 244 → ≈ 80 ns at 16 t; 1 t unchanged.
- **Location**: `miscellaneous/caching/adaptive/` (pure rules `adaptive_rules`, controller
  `AdaptiveCacheController`, `CostSampleWindow`), `source_function_cache_adaptive.cpp`.
- **Tests**: `adaptive_cache_controller` with injected costs + thread count; bitwise results.
- **Benchmarks**: WP-27's adaptive micro cases (`perf_cache.hpp`, `results/WP-27/adaptive.md`);
  judged e2e unaffected (plain `SourceFunc`) → filtered A/A if `.text` of the operators unchanged.
- **Status**: planned (late; owner 2026-11-03). Storage-policy / Adaptive callers only. Relates to
  WP-39 (an append-only log would change the disk costs; re-measure if WP-39 runs first).

## WP-42 — Adaptive caching: "keep" hint / non-myopic decisions (from WP-27)
- **Owner decisions** (archived 2026-12-17): caching design W (bitwise user-domain keys, sharded table, stop inserting
  at the limit, public headers library-free, default `storageSpaceLimit` 32 GiB): HISTORY.md "Owner decisions (archive)".
- **Source**: WP-27 summary, "Profile shift / follow-ups"; owner 2026-11-03: plan late.
- **Finding**: decisions are myopic by design: an operator call with hit rate h = 0 (e.g. DSG
  quadrature, every point evaluated once) switches a 1 µs function to None, so later operators
  that would reuse the values find nothing: steady state 182 ns vs. 92 ns warm per evaluation.
- **Idea** (options to measure and present): (a) a user hint (config field or method, e.g.
  "keep values for later operators"), (b) count inserts as expected future hits (cost model
  with a reuse estimate across operator calls), (c) per-operator-call hit history across calls.
  Mind dimension-adaptive refinement (later steps reuse earlier values: PLAN header note).
- **Interface**: (a) adds public API → BLOCKED with options unless the owner decides in-session
  (as WP-26 / WP-27 / WP-28).
- **Tests / benchmarks**: as WP-41 (injected costs; adaptive micro cases; sequence DSG → SG on the
  same function).
- **Status**: planned (late; owner 2026-11-03).

## WP-43 — Final clean-up: phase references out of code documentation + phase leftovers
- **Source**: owner 2026-11-03 (rule "Comments stay general", CLAUDE.md §5). Always
  the **last** WP of the development phase (after every other WP, incl. late ones and the last
  RP); its scope grows with every WP that runs before it.
- **Scope**:
  1. **Code documentation**: find every comment / Doxygen block in `combigrid/` code (`src/`,
     `tests/`, `benchmarks/` except protected files, `build/pysgpp/*.i`, `examples/`) that names
     WP / RP ids, "owner", sessions, summaries, `perf/results/` paths, phase dates or A/B ratios
     without context (e.g. `grep -rnE 'WP-?[0-9]|RP-[0-9]|owner|work session|summar(y|ies)/|results/'`
     plus a manual pass). Rewrite each into self-contained wording that keeps the technical and
     optimization reasoning, incl. measurements where they justify the code (what was compared,
     on what, outcome), so any reader understands it without the phase's files; delete it only if
     it records nothing but history (who decided, when, in which WP). Move
     history worth keeping to `combigrid/claude/module-reference.md` (outside code: references
     allowed). Inventory before / after in the summary (file, line, old → new, category).
  2. **Phase leftovers**: commented-out code, stale TODOs, dead helpers and prototype code kept only
     for the phase (list them; delete only what no kept benchmark / test needs), file comments
     that name removed files, stale names in `combigrid/claude/*.md` and CLAUDE.md (report CLAUDE.md
     changes for the owner rather than editing protected wording).
  3. **Not touched**: protected files (baseline, reference results, tolerances, `perf.py`, e2e /
     reference / pre-existing benchmarks — list their violations for the owner instead),
     `combigrid/perf/` documents, summaries, `results/`, other SG++ modules.
- **Rules**: comments / docs / dead code only; no behavior change; `.i` files edited by hand (never
  clang-format); clang-format + cpplint on changed C++ files; Doxygen stays complete for the public
  API (`@brief`, `@param`, …). Rewritten blocks follow the documentation concept (owner 2026-12-05,
  PLAN.md header): headers compact intro → usage notes → details, `.cpp` comments compact.
- **Tests**: full suite (debug, normal), `SG_PYTHON=1` rebuild + Python examples, public-header
  check (`combigrid/perf/results/WP-40/check_public_headers.sh`).
- **Benchmarks**: `.text` of the operators expected unchanged → compare it; filtered A/A (WP-29d
  precedent) if identical, else full judged e2e; refcheck.
- **Expected gain**: none (readability / maintainability). **Risk**: low (accidentally deleting a
  comment that carried a needed invariant → keep the invariant, drop only the reference).
- **Status**: ready; scheduled last (owner 2026-11-03).

## WP-44 — DSG row loop light: single-pass row weights + header-inline `compRowWeights` (from WP-04)
- **Source**: WP-04 summary (rejected; "cheaper future option").
- **Location**: `tools/operators/quadrature/deltas_sparse_grid_quadrature_tools.{hpp,cpp}`
  (`compRowWeights`, `forEachGPWithGlobalWeight`).
- **Idea**: only parts a) + b) of WP-04: compute row weights in one pass (no `memset`, no second
  pass over the depth-0 nodes) and move `compRowWeights` into the header (a) alone made it too
  big for LTO to inline). No block loop, no pragmas. WP-04: −7 instr/point (227 → 221) on
  `micro/dsg/process_delta_tgs/equi/b0/d10/L7/s256`, cycles 59.1 → 57.1 /point; not measured e2e.
- **Expected gain**: ≈ 0.2–0.3 s on `^quad/dsg/` b0 (minimal; label it). **Risk**: low (bitwise
  results). **Dependencies**: none (WP-17 rejected 2026-11-04: row loop unchanged).
  Status: planned; the owner places it (WP-04 was rejected for complexity, this variant is ≈ +5 lines).
- **From WP-17**: its new L1 cases `micro/quad/row_loop/equi/{b0/d10,b1/d20}/L4` and
  `micro/dsg/row_loop_opaque/equi/b0/d10/L7/s256` (opaque constant integrand, row machinery only)
  were reverted with WP-17; re-add them (from `results/WP-17/batched-evaluation.patch` if saved)
  as L1 references.
- **From RP-5** (accepted 2026-11-15): b0 d7/d10 row loop 5.72 s (RP-4 5.50): `updateCoeffSums`
  1.88, `compRowWeights` 1.57, evaluate + `addScaled` 0.97, row / advance / dispatch 1.30 s →
  0.2–0.3 s unchanged (RP-5 ranks it second by saving; the owner places it).
- **From RP-6** (accepted 2026-11-18): row loop 5.74 s (`updateCoeffSums` 1.87, `compRowWeights`
  1.56, evaluate + `addScaled` 0.97, rest 1.34 s) → 0.2–0.3 s unchanged; second by saving after
  WP-77 (the owner places it).
- **Status** (2026-12-01): **on hold** (owner: small optimizations only if they simplify code or achieve
  significant gains; the expected gain is too low to justify more complex code).
- **From RP-7** (accepted 2026-12-15): row loop b0 d7 / d10 **6.06 s** (RP-6 5.74; +0.32 = placement): `updateCoeffSums`
  2.18, `compRowWeights` 1.59, evaluate + `addScaled` 0.96, rest 1.33 s; integrand 8.52 s → row weights 0.2–0.3 s
  unchanged. The row loop `forEachGPWithGlobalWeight` sits at the slow offset (inner loop offset 14 mod 64, since before
  WP-95; WP-100's mechanism): all 7 large `quad/dsg/` cases 0.969–0.988x vs. rp-6 = **+0.42 s with identical
  instructions** (op-cache misses ×1.24–1.46; `results/RP-7/dsg-placement-check.txt`, `placement.txt`).
- **Revived** (owner 2026-12-15, after RP-7): the WP-100 placement pin is **folded into this WP**; together one DSG
  row-loop session. **Type**: optimization — success = `^quad/dsg/` faster beyond noise, results bitwise
  (`perf_reference`), pin robust (placement check after a perturbation of unrelated code), suite elsewhere neutral.
  - **Part 1, pin** (measure separately first): WP-100's `[[gnu::used]]` on `forEachGPWithGlobalWeight` (always
    `endbr64`, inner loop at offset 30 mod 64 = the fast one; WP-100: `^quad/dsg/` 1.026x, −0.447 s, robust vs. the
    WP-99 flip; micro `row_loop` b0 d10 bimodal at offset 30 → judge it over several processes). Alternatives measured
    in WP-100: `[[gnu::nocf_check]]` (pins today's slow code), asm `.p2align 5` (1.024x, nops per row), flags (worse /
    costly / owner). Check tool `results/WP-100/placement.py`, variant builds `results/WP-100/variant.py`. The pin is
    a source attribute (no flag / build change); document why it is there (self-contained comment, CLAUDE.md §5).
  - **Part 2, row weights** (on the pinned loop): single-pass row weights + header-inline `compRowWeights` as above
    (≈ +5 lines; −7 instr/point in WP-04 → 0.2–0.3 s). Keep only if it gains on the pinned build; re-check the
    placement after it (the change moves code).
  - Expected: ≈ 0.6–0.7 s on `quad/dsg/` (≈ 3.5 % of 18.13 s); `expensive/` small (integrand-bound).
- **Placement**: master recommendation (2026-12-15) = first, before WP-128 (short session; later A/Bs of WP-128 / WP-109
  no longer see placement flips of the DSG row loop) — **confirmed by the owner 2026-12-15**. **Status**: **accepted**
  (owner 2026-12-16; commit pending).
- **Result** (WP-44 summary, 2026-12-16): Part 1 `[[gnu::used]]` on `forEachGPWithGlobalWeight` (always `endbr64`,
  inner loop offset 30; `@note` in the header) `quad/dsg` −0.49 s (1.026x); Part 2 single-pass `compRowWeights`, header
  `inline` (empty projected sub-trie → `std::fill_n`) −0.70 s (1.039x; instructions −2.9 %, store-forwarding failures
  827 → 102 M), loop now at offset 39 (fast, pinned). Together `quad/dsg` 18.136 → 17.008 s (1.066x, b0 d5 / d7 1.10x,
  d10 1.077x, b1 d15 / d20 1.054 / 1.037x), `interp/dsg` cc d2 / d3 1.03x, suite −1.14 s attributable (1.037x incl.
  `mivec` spikes), `expensive/` / `refine/` neutral; micro `row_loop` b0 1.25–1.40x (spread of the d7 cases gone);
  bitwise (`perf_reference` 0 lines); memory 0.999 (0 flags); +39 / −16 lines. Robust vs. 0.4 / 9.8 KB perturbations.
  Follow-up (owner 2026-12-16: **backlog note only**, no WP): other hot local functions flip their entry `endbr64`
  between commits too (`lin_interpolation::sumOverRows<ScalarValues>` Y → n, `ProjectedSubTrieBuilder::build` n → Y;
  `results/WP-44/hot_symbols.py`) → Documentation backlog W, LESSONS measurement note.

## WP-29 — Vector-valued source functions: implementation (WP-29a–d)
- **Source**: owner, 2026-10-29; design decided 2026-10-30 on WP-24 (design **T**).
- **Design T** (agreed interface extension): `SourceFunc` and every existing operator signature
  and scalar result unchanged. New `VectorSourceFunc(std::function<void(const base::DataVector&,
  std::span<double>)>, size_t nOutputs)` with `nOutputs()`, `evaluate(point, out)`,
  `evaluateNormalizedInPlace(point, area, out)` (header-inline / LTO-visible like `SourceFunc`).
  New overloads selected at compile time by the function type (no runtime dispatch):
  `quadrature(const VectorSourceFunc&, const SparseGrid&, std::span<double>)` + a
  `base::DataVector`-returning variant (Python); same for `DeltasSparseGrid`, `interpolate`,
  `interpolateLinear`. Kernels written once as templates over the value type
  (`tools::ScalarValues` = today's `double`, `tools::VectorValues` = runtime m, accumulators in
  per-thread buffers; small views passed by value, WP-01 locals rule); contexts take the source
  function out of `misc::*Context` (micro cases adapt). `InterpolationMethod`: new virtual
  `interpolate(pos, nodes, values /* n × m, node-major */, m, out)` with a default (scalar formula
  per output) for external subclasses; both built-in formulas override it (factors once per node,
  then output by output = "innerk"). Runtime m only (compile-time m ≤ 5 % better at m = 4).
- **Split** (one work session each): **(a)** `VectorSourceFunc`, value types, SG quadrature + mivec
  (as `results/WP-24/production-prototype.patch`), A/B `^quad/sg/|^mivec/`; **(b)** DSG
  (`processDeltaTensorGrid` over the value type; trie / global weights once per point for all m),
  A/B `^quad/dsg/`; **(c)** global interpolation (as the patch) + linear interpolation (corner loop),
  A/B `^interp/|^interplin/`; **(d)** Python bindings (`pysgpp.VectorSourceFunc(callable, nOutputs)`,
  callable(tuple) → sequence of m floats, length checked; exception registry +
  `COMBIGRID_SOURCE_FUNC_EXCEPTION` for the new overloads; overloads return a `DataVector`), Python
  example, `python-bindings.md`, `SG_PYTHON=1` build. **Docs** (owner 2026-10-30): each of WP-29b–d
  updates the vector-valued lines of CLAUDE.md §2/§6, `combigrid/claude/module-reference.md` (key
  classes, operators, "Known limitations") and `python-bindings.md` itself (state after WP-29a set
  by the master); other owner's files → list in the summary.
- **Measurement**: standard A/B per step on its filter (scalar path: no regression; WP-24's
  prototype: 1.009x, 0 SLOWER); vector gain in the kept comparison benchmark
  (`combigrid/benchmarks/perf/perf_vector_proto.hpp`, `micro/vec/...`) or new production-kernel
  cases, vs. m scalar runs (WP-24 reference numbers in its entry); peak memory.
- **Tests** (owner 2026-10-30: round-off, no bitwise pinning): component k of a vector run ==
  scalar run of component k within a few ulp / refcheck tolerance (WP-24 measured 1–14 ulp per TG
  in SG, ≤ 27 ulp in interpolation near 0 with the judged flags; bitwise with
  `-ffp-contract=off`) for equi / cc / cheb1, b0 / b1, shifted domains, d = 1–4, m = 1 / 3;
  existing tests unchanged.
- **Functional change**: agreed (owner 2026-10-30): the design-T interface above. Anything beyond it
  (changes of existing signatures or scalar results beyond a refcheck WARN, flags, dependencies)
  → BLOCKED.
- **Dependencies**: WP-24 decided; after RP-3, before WP-26–WP-28 (provisional) and WP-04 (owner
  2026-10-30). Caching (WP-26) later adds the cache to both types (record = key + m doubles).
- **From RP-3** ("before" picture, 16-thread profile shares, `results/RP-3/profile-splits.md`): (a) SG
  row loop 25.2 / 18.6 / 6.3 / 12.7 % (sg equi d10, cc d10, equi-sin d7, b1 d20), mivec d5 / d10
  `processTensorGrid` 15.2 / 11.8 % (integrand 76.9 / 70.2 %); (b) DSG row loop 43.2 / 33.1 % (b0 d10
  equi / cc), 43.3 / 33.8 % (d7), b1 d20 / d15 21.1 / 24.9 % + builder 13.1 / 9.0 %; (c)
  `interpolateFirstDim` + barycentric 22.6 / 22.6 / 26.0 % (cc d10 / d7 / d5), cheb1 d5 generic weights
  24.8 % + allocations 7.2 %; corner loop 28.1 / 25.8 % (d10 / d8). Dispatch inside these kernels 5–10 %
  (SG, DSG), ≤ 2.5 % (interp, interplin). Largest vector gain expected in DSG b0.
- **From WP-29a** (accepted 2026-10-30, [summary](summaries/WP-29a-vector-sg-quadrature.md)):
  `VectorSourceFunc(std::function<void(const DataVector&, std::span<double>)>, nOutputs)` in
  `functions/source_functions/vector_source_function.{hpp,cpp}` (defined in the `.cpp`, LTO-inlined;
  `out.size()` is an `assert`, `nOutputs = 0` throws `base::data_exception`); value types
  `ScalarValues` (`Acc = double`) / `VectorValues` (`Acc = double*`, runtime m, values + accumulator
  slots in a caller buffer of `bufferSize(m, nAccs)`; `zeroAcc`, `evaluate`, `addScaled`, `store`;
  header-inline, by value) in `miscellaneous/operators/value_types/` (owner's restructuring); SG
  `sumOverRows` one template; `processTensorGrid(context, SourceFunc|VectorSourceFunc, tg, scratch[,
  out])`; `misc::QuadratureContext` without the function; `QuadratureScratch(nDim, maxSum, nOutputs
  = 0)` holds `valueBuffer` + slot constants; overloads `quadrature(const VectorSourceFunc&, const
  SparseGrid&, std::span<double>)` (wrong size → `std::invalid_argument` since the owner's accept
  commit, not `base::data_exception` as the summary says) + `DataVector` variant;
  per-thread m-vectors combined in a critical section; both overloads `%ignore`d in `combigrid.i`.
  Tests `vector_source_function_test.cpp`, `vector_quadrature_test.cpp` (per TG same points in the
  same order as scalar, |Δ| ≤ 16 eps·|TG sum|). Measured: scalar 1.002x; vector (1 t, m =
  1/2/4/8/32) d10 L4 0.89/1.37/1.74/2.23/2.68, b1 d20 0.93/1.45/1.71/2.15/2.48, d2 L16
  0.66/0.78/1.02/1.18/1.29. Bitwise: 4 cc/uq reference cases (2 unchanged DSG) differ 1–8 ulp
  (LTO recompiles the CC FFT weights). For **(b)**: drop `sourceFunc` from `DeltaQuadratureContext`
  the same way, slots in `DeltaQuadratureScratch`. **(c)**: value types gain
  `evaluateNormalizedInPlace` / interpolation operations. **(d)**: remove the two `%ignore`s,
  `%ignore` the `std::function` ctors, add the `PyObject*` ctor, exception registry keyed by
  `VectorSourceFunc*`; Python gets the `DataVector` overload.
- **From WP-29b** (accepted 2026-10-31, [summary](summaries/WP-29b-vector-dsg-quadrature.md)):
  `tools::dsg_quadrature::processDeltaTensorGrid(context, SourceFunc | VectorSourceFunc, deltaTG,
  scratch[, out])` = TU-local template `sumWithGlobalWeights<ValueType>` around the unchanged row
  loop (`noinline`, `aligned(64)`; both instantiations 64-byte aligned); trie partial sums / global
  weights once per point for all m; `misc::DeltaQuadratureContext` without the function;
  `DeltaQuadratureScratch(nDim, maxSum, nOutputs = 0)`; `combineDeltaTensorGrids`; overloads
  `quadrature(const VectorSourceFunc&, const DeltasSparseGrid&, std::span<double>)` + `DataVector`
  variant (wrong size → `std::invalid_argument`). `updateCoeffSums` must stay header-inline (in the
  .cpp LTO stops inlining it into the scalar instantiation: e2e 0.992x). Measured: scalar 1.001x,
  memory 0.999; vector (1 t, m = 1/2/4/8/32) b0 d10 L7 0.95/1.62/1.87/2.41/2.96, b1 d20 L6
  0.93/1.41/1.49/1.79/1.96, incl. sub-tries 0.96/1.71/2.00/2.64/3.18; bitwise equal to scalar
  runs. DSG is not bound (SWIG never sees the header). For **(c)**: fix the stale comments
  `tools::{Scalar,Vector}Values` (`quadrature_scratch.hpp:29/38/42/105`, `scalar_values.hpp:11/13`,
  `quadrature_tools.cpp:220`) and `delta_quadrature_operator::` (`delta_quadrature_context.hpp:35`,
  `delta_quadrature_scratch.hpp:26/31/57/67`, `projected_sub_trie_builder.hpp:9/25/51`; comments
  only). For **(d)**: `combigrid.i:245–246` `%ignore quadrature_operator::processTensorGrid /
  getWeights` names a namespace that no longer exists. Dimension-adaptive: DSG contributions are
  per delta TG with global weights (not per-ℓ increments; error indicators from the SG kernel);
  weights and trie rebuilt per call (`prepare` b1 d20 114 ms at 1 t; incremental loop needs trie
  insertion).
- **From WP-29c** (accepted 2026-10-31, [summary](summaries/WP-29c-vector-interpolation.md)):
  `InterpolationMethod::interpolate(pos, nodes, values /* n × m */, m, out)` (default: scalar
  formula per output; both built-ins override with innerk; `OptBarycentricFormula` factors in
  64-node stack blocks, no allocation) + protected multi-output `hasTrivialResult`; per-TG kernels
  in `tools::global_interpolation` / `tools::lin_interpolation` (owner's refactor, see header
  "File layout"); `LinInterpScratch(nDim, nOutputs = 0)`; public `interpolate(VectorSourceFunc,
  point, sg, span)` / `interpolateLinear(...)` + `DataVector` variants (wrong size →
  `std::invalid_argument`). Measured (refactor vs. before): scalar e2e 0.999x, memory 1.004,
  refcheck OK (no WARN); vector (1 t, m = 1/2/4/8/32) interp cheb1 d5 0.98/1.36/1.66/1.89/2.12,
  cc d10 0.93/1.07/1.25/1.38/1.55, cc d2 0.82…1.55; interplin d10 1.01/1.00/1.20/1.24/1.44, d2
  0.89…1.59. Vector ≠ scalar by ~1 ulp per 1D step (GCC contracts the multi-output numerator
  loop's remainder; ≤ 11 eps · max |value|). Tests `interpolation_pinning_test.cpp` (384 golden
  values), `vector_interpolation_test.cpp`. **For (d)** (owner's accept 10-31: refactor leftovers
  go to WP-29d): ASan and the `SG_PYTHON=1` build were not re-run on the refactor; commented-out
  declarations/definitions and `TODO: Document` blocks in the two tools files; stale `noinline`
  comment `global_interpolation_tools.cpp:66` (attributes are commented out; LTO now inlines both
  collapse steps, measured ≈ 0); file-scope `using namespace` in both operator `.cpp` (cpplint
  `build/namespaces`); cpplint TODO warning `global_interpolation.cpp:40`; stale `%ignore
  global_interpolation::*` / `linear_interpolation::*` (`combigrid.i:239–242`);
  `module-reference.md` layout / key-classes lines lack the new tools files.
- **From WP-29d** (accepted 2026-10-31, [summary](summaries/WP-29d-vector-python-bindings.md)):
  `pysgpp.VectorSourceFunc(callable, nOutputs)` (new `VectorSourceFunc.i`; `%extend` ctor,
  `evaluate(point)` → `DataVector`) + `DataVector` overloads of `quadrature`, `interpolate`,
  `interpolateLinear` (span overloads and DSG quadrature stay unbound); `PyCallableHolder` split
  into `invoke` / `call` / `callVector` (wrong length → `ValueError`, non-number → `TypeError`,
  re-raised after the C++ call), registry template per function type. Python vector vs. m scalar
  runs: 1 t m = 4 1.42–1.60x, m = 32 2.02–2.46x, m = 1 0.68–0.76x; 16 t m = 32 24–31x (one GIL call
  per point instead of m; WP-34). Binding cost ≈ 27 ns per call. C++ cleanup (Doxygen, includes,
  no `using namespace`, stale `%ignore`s) with byte-identical `.text`. Gotcha documented:
  `COMBIGRID_SOURCE_FUNC_EXCEPTION` must precede the `%extend` block. Follow-ups → WP-37 (base
  `DataVector` iteration segfault), WP-38 (banner checker, leftovers).
- **Status**: WP-29a accepted (2026-10-30); WP-29b accepted (2026-10-31); WP-29c accepted
  (2026-10-31); WP-29d accepted (2026-10-31). WP-29 complete.

## WP-30 — Vector-valued source functions: specific optimizations (later)
- **Owner decisions** (archived 2026-12-17): vector-valued design T (component k == scalar k within round-off): HISTORY.md
  "Owner decisions (archive)".
- **Source**: owner, 2026-10-29 (low relevance, for later).
- **Scope**: optimizations that exploit m > 1 (SIMD over outputs, layouts, batching over outputs),
  from WP-24 / WP-29's findings. **Dependencies**: WP-29.
- **From WP-24**: in the comparison benchmark, row buffers (rowbuf) beat T's vector instantiation
  at m = 2–8 by ≤ 5 %, batch was worst at m = 32; interp m-innermost per node ("inner") had the best
  gain at m = 32 but ulp differences to the scalar run (innerk chosen); SG d2 L16 gains only
  0.82–1.33x (short rows). Measuring stick: `micro/vec/...` (`perf_vector_proto.hpp`).
- **From WP-29a**: production SG path at small m: m = 1 0.66–0.93x of a scalar run, d2 L16 m = 2
  0.78x (memory accumulators + m-loop per point); WP-24's rowbuf was ≤ 5 % better at m = 2–8. A
  single output belongs in `SourceFunc` (document); candidates: register accumulators for small m,
  rowbuf.
- **From WP-29b**: DSG vector path at m = 1 0.93–0.96x of `SourceFunc` (4–7 % slower).
- **From WP-29c**: interp m = 1 0.82–0.98x, interplin 0.89–1.01x of `SourceFunc` (worst cc d2:
  8193 three-node interpolations per TG); the out-of-line multi-output `hasTrivialResult`
  (0xc87 B) costs 5–7 % at n = 3; `std::function` call per point.
- **From WP-08**: interplin `tg_vec` d2 m4 / m8 0.987–0.994x after the corner-loop kernel (4
  corners per TG); vector d10 m1 1.04x of the scalar path.
- **From WP-06**: `sumOverRows<VectorValues>` is now out of line (shared by vector quadrature and
  vector interpolation): `micro/quad/process_tg_vec/equi/.../d10/L4/m1` 0.991x (−0.3 % instr, +1 %
  cycles; placement / loop codegen). interp `global_tg_vec` m1 / m4 1.19–2.05 / 1.06–1.28x faster.

## RP-3 — Re-profiling after WP-03
- **Source**: rule 7: WP-03 changed the mivec group by 5.08x (6.32 → 1.24 s) and its hot-spot
  ranking (closure gone; d10 `expSum` + `exp` ≈ 68 %, `processTensorGrid` 12 %, OpenBLAS 5.5 %).
  Scheduled after WP-23–WP-25 (measurement / explorations, independent of the mivec shares) and
  before the next code-changing WP (owner 2026-10-30: WP-29a).
- **Content** (no source changes): `calibrate`; snapshot `rp-3` of HEAD (`baseline`, `rp-2`
  exist); `ab e2e baseline rp-3` (cumulative progress and peak memory, all cases; per-group change
  since RP-2 against the RP-2 numbers in ANALYSIS.md); `profile` of the top cases by absolute time
  (high d first, ≥ 1 per operator group); micro runs of the hot spots; section "Re-profiling
  RP-3" in ANALYSIS.md; re-ranked expected savings and new/changed WP proposals in the summary.
- **Questions**:
  - mivec: split of the remaining 1.24 s (operator vs. generation; CT coefficients vs. closure vs.
    tensor-grid materialization); OpenBLAS start-up share of the short d15/d20 processes (WP-10).
  - quad/dsg, quad/sg, interp, interplin: shares unchanged since RP-2 (no code change there, but
    LTO may recompile unchanged code)? Confirm WP-04 (1.5–2.5 s), WP-17, WP-06/WP-08, WP-05.
  - Fold in the owner's decisions on WP-24/WP-25 (placement of WP-26–WP-29) into the ranking;
    confirm the ranks of WP-32 / WP-33 (WP-23: base share ≤ 0.09 % at d ≥ 7, options (b)/(c)
    rejected; nothing else to fold in). WP-24 (2026-10-30): WP-29a–d follow RP-3; RP-3's profiles
    are the "before" picture of the kernels WP-29 turns into templates (SG row loop, DSG row loop,
    `interpolateFirstDim`, corner loop) — give their per-function shares at the top cases.
  - WP-25 (accepted 2026-10-30): order fixed by the owner — RP-3 → WP-29a–d → WP-26 → WP-28 →
    WP-27 → WP-04 → WP-17; design W leaves the per-point path unchanged (nothing to size). The
    `std::function` dispatch share per operator (DSG b0, quad/sg) remains WP-17's estimate.
    `micro/cache/...` (292 cases, ~3 min) is not a hot spot: run micro with filters only.
- **Memory**: cumulative peak memory baseline → rp-3 per case (expected unchanged except mivec).
- **Dependencies**: WP-25 processed (accepted 2026-10-30); before WP-29a.
- **Result** (accepted 2026-10-30, [summary](summaries/RP-3-reprofiling.md)): baseline → rp-3 (0c6ecfc4b)
  e2e 69.92 → 38.45 s (1.818x; d ≥ 7 1.87x), 37 faster, 0 SLOWER; quad/sg 2.42x, quad/dsg 1.50x, interp
  1.16x, interplin 1.10x, mivec 7.42x; since RP-2 1.135x (all mivec). Memory geomean 1.014: 8 `MEM+`
  (sg d2 WP-01 scratch, 6 dsg b0 WP-02 slots), 3 `MEM−` (dsg b1 d15/d20, mivec d10). Shares unchanged
  since RP-2; ranks kept (ranking notes "After RP-3"); WP-10 dropped (owner).
- **Status**: accepted (2026-10-30).

## WP-31 — MI-set cleanups after WP-03: O(n·d) downwards-closedness test, dead helpers
- **Source**: WP-03 summary (follow-ups).
- **Location**: `tools/downwards_closedness.hpp` (`isMIVecDownwardsClosed`);
  `tools/multiindex_bounding_box_generation.hpp`, `tools/multiindex_domination.hpp`
  (`miVecDominatesMI`, marked "TODO Remove"; still included by
  `tests/multiindex_vector/multiindex_vector_component_wise_max_test.cpp`).
- **Hypothesis**: `isMIVecDownwardsClosed` tests all 2^d unit offsets per MI (d20: 10^6 lookups
  per MI); the d immediate predecessors ℓ − e_k (ℓ_k > 0) suffice → O(n·d) lookups. The two
  helper headers have no live users in `src/` since WP-03 → remove them (adapt the test).
- **Evidence**: WP-03 summary; not on pipeline paths (public `isDownwardsClosed()`, tests).
- **Expected gain**: e2e nil; `isDownwardsClosed()` ≈ 2^d/d fewer lookups at high d; less code.
- **Risk**: low. **Tests**: `MIVec_isDownwardsClosed` + pinning (closed / non-closed sets d1–d20,
  random with fixed seeds, old implementation as oracle at small d). **Micro**: add
  `micro/mivec/is_downwards_closed/*`. **E2E filter**: `^mivec/` (check only).
- **Functional change**: none (same results). If a removed header is part of the umbrella header
  or the SWIG interface → BLOCKED with options.
- **Dependencies**: WP-03 (accepted). Low priority (rank after WP-10).
- **From WP-29b** (small cleanups, add here): `operators/quadrature/quadrature.cpp` (SG) has a
  `using namespace` (cpplint `build/namespaces` once touched); `tensor_grid.cpp:34` unused variable
  `sum` (warning in normal builds).
- **Owner 2026-11-15**: the dead helpers and the WP-29b cleanups moved to the code-hygiene
  backlog; WP-31 keeps only the O(n·d) `isMIVecDownwardsClosed` (+ its pinning test / micro).
- **Status** (2026-12-01): ready · rank 2 (behind WP-09). Briefly on hold with the small optimizations, then taken off
  hold by the owner: the d-predecessor test is expected to be **simpler code** (plus ≈ 2^d/d fewer lookups at high d).
  Keep the change only if the new code is simpler or at least no more complex than today's 2^d-offset test.
- **Dropped 2026-12-09 (master)**: merged into **WP-121** (WP-118 plan §6: `isMIVecDownwardsClosed` 2^d → d backward
  lookups or the closure, within the MI-utility cleanup). Pinning test / micro case and the "simpler or no more complex"
  rule carry over.

## WP-32 — Cache-line-align combigrid's per-thread scratch and shared query data (from WP-23)
- **Source**: WP-23 summary (follow-up); owner 2026-10-29: plan it, then decide on base's
  allocator (WP-33).
- **Location**: per-thread scratches (`tools/operators/*` incl. `QuadratureScratch`,
  `miscellaneous/data_scratches/*` incl. `DeltaQuadratureScratch`), linear interpolation
  (`operators/linear_interpolation/*`, `computeNeighborGPWithWeight`), global interpolation, and
  data shared or written per thread inside one operator call (query point, per-thread result
  slots). Base's replacement `base/src/sgpp/base/tools/AlignedMemory.cpp` (read only; compiled out
  only for the measurement variant, as WP-23's V2).
- **Hypothesis**: base replaces the global `operator new/delete` with `posix_memalign(64)` for
  the whole process, so every allocation starts on its own cache line, and combigrid's per-thread
  data relies on this implicitly. With the standard allocator small per-thread objects of
  different threads share lines in the main thread's heap → false sharing. Align / pad
  combigrid's per-thread and per-thread-written data itself (`alignas(64)` /
  `std::hardware_destructive_interference_size`, padded per-thread slots, allocation inside the
  parallel region), independent of the global allocator. Also check for per-thread data packed
  into one allocation today (arrays of per-thread structs, vectors of scratch objects) that shares
  lines even with base's allocator.
- **Evidence** (WP-23 V2, without the replacement, vs. WP-23-before): e2e 38.50 → 39.22 s
  (0.982x); bimodal: interplin d8 1.53 → 2.20 s in 3/5 rounds (re-run 5/8 processes +20–25 %),
  interp cc d3 SLOWER 0.878, interplin d10 one round 3.0 s. `perf c2c` (IBS): in a slow process
  `computeNeighborGPWithWeight` has 375 cross-core cache loads vs. 1 in a fast one, on 2 cache
  lines of the main-thread heap (`results/WP-23/c2c-nonew-interplin-raw.txt`); the objects on the
  2 lines are not identified yet.
- **Content**: (1) identify the objects on the shared lines (c2c data addresses → allocation
  sites) and check every operator's per-thread data for the same pattern; (2) align / pad them in
  combigrid; (3) A/B in the judged build (no regression; report memory) and A/B on the V2 variant
  (bimodality gone; repeat the bimodal cases over ≥ 8 processes) → decision data for WP-33.
- **Expected gain**: ≈ 0 in the judged build; removes the false-sharing risk for allocators
  without 64-byte alignment (MinGW builds compile base's replacement out, WP-23); prerequisite of
  WP-33.
- **Risk**: low (padding; + ≤ 64 B per padded object). **Tests**: operator tests; results bitwise
  identical. **Micro**: the existing micro cases of the affected per-thread kernels
  (interp / interplin; case list in README.md).
  **E2E filter**: full suite (judged build); V2 variant: `^interplin/|^interp/` + the bimodal cases
  repeated.
- **Functional change**: none. The V2 variant is a measurement variant and is reverted; changing
  base's allocator is WP-33 (owner).
- **Dependencies**: WP-23 (finding). Rank confirmed by RP-3.
- **From WP-08**: interplin d8 L5 p256 at 16 t is bimodal in an identical binary (A/A rounds
  1.19–1.23 vs. 1.30–1.37 s, `results/WP-08/e2e-aa-d8.md`) — check memory layout / false sharing
  of per-thread scratch here.
- **Status** (2026-12-01): **on hold** (owner: small optimizations only if they simplify code or achieve
  significant gains; the expected gain is too low to justify more complex code).

## WP-33 — Base's global `operator new` replacement: drop / restrict / keep (from WP-23; needs decision)
- **Source**: WP-23 summary (V2); owner 2026-10-29: decide after WP-32's summary.
- **Location**: `base/src/sgpp/base/tools/AlignedMemory.cpp` (global `operator new/delete` →
  `posix_memalign(64)` for the whole process; compiled out on MinGW). Known dependent: datadriven's
  aligned AVX loads (WP-23); further dependents to be inventoried.
- **Options**: (a) drop the replacement; (b) restrict alignment to the types / modules that need
  it (aligned allocator or `operator new(std::size_t, std::align_val_t)` in datadriven); (c)
  align only large allocations; (d) keep it.
- **Evidence** (WP-23 V2, before WP-32): memory geomean 0.952, 16 `MEM−` (dsg b1 d15 151.1 →
  127.4 MiB, d20 217.3 → 194.0 MiB, sg b1 d10 25.9 → 22.4 MiB); generation 1.1–1.4x faster (mivec
  d10 7.6 → 5.6 ms); the e2e loss 0.982x came from false sharing (→ WP-32).
- **Expected gain**: memory ≈ −5 % geomean (secondary goal); ms in generation; runtime ≈ 0 after
  WP-32 (to be measured).
- **Risk**: medium — base module, allocation behavior of the whole process, every module
  (datadriven alignment, implicit reliance elsewhere).
- **Functional change**: yes (base module) → **needs decision**: the owner picks an option after
  WP-32's summary; then the prompt.
- **Dependencies**: WP-32 accepted.
- **Status** (2026-12-01): **on hold** (owner: depends on WP-32, which is on hold with the small optimizations).
- **From WP-139b1** (2026-12-21): new evidence for (c): `posix_memalign` sizes overflow glibc's tcache on tiny SG `interpolate` calls (slow
  `_int_memalign`, +1.4–2.5 µs per 3–8 µs call at ≥ 2 t) → WP-141 measures (c) next to its library-side fix.
- **From WP-141** (accepted 2026-12-23): (c) measured with a shim (aligned from 1 KiB on, else `malloc`; `results/WP-141/proto/{aligned_new_shim.c,
  upper_bounds.txt,other-operators.txt}`), tiny grids at 2 t: SG `interpolate` 1.02–1.74x, DSG `interpolate` 1.08–1.61x, SG `interpolateLinear`
  0.99–1.39x; 1 t ≈ 1.0–1.1x. After WP-141 it would still save ≈ 0.8–1.1 µs per d1 / d2 L1 call, ≈ 0 at d3 / d10. **Not measured**: e2e, memory,
  false sharing (→ WP-32). Judged suite does not track tiny calls → stays on hold.

## WP-34 — Python source functions: GIL contention under the operators' OpenMP loops (from WP-25)
- **Source**: WP-25 summary (follow-up; `results/WP-25/python-callable.md`, `python_callable.py`).
- **Finding**: a Python callable costs 0.66–5.3 µs per evaluation at 1 thread but 24–30 µs at
  16 threads (the OpenMP threads contend for the GIL; 36x slower than at 1 thread), independent of
  caching. A C++ cache in front helps on hits only (WP-26; warm 1925–2502x at 16 t); a dict inside
  the Python callable ≤ 1.27x at 16 t.
- **Options to measure**: (a) the bindings run an operator serially when its source function wraps
  a Python callable (thread count scoped to the call); (b) batched evaluation with one GIL
  acquisition per batch (WP-17's interface); (c) keep and document (python-bindings.md already says
  Python source functions run serially under the GIL).
- **Expected gain**: Python callers only, up to ≈ 36x per operator call at 16 threads; not in the
  judged suite (no e2e saving).
- **Risk**: low (a) / tied to WP-17 (b). Results may change within round-off where the reduction
  order depends on the thread count.
- **Functional change**: (a) changes the thread count used for Python callables → **needs
  decision** on the mechanism; Python bindings and `SG_PYTHON=1` build only.
- **Dependencies**: none for (a). Status: planned; the owner places it.
- **From WP-17** (rejected 2026-11-04): option (b) is gone (the batch path cost the judged suite
  0.960x). WP-17 measured a Python per-point callable at 25.1 µs (16 t) vs. 0.78 µs (1 t) ≈ 32x
  → option (a) keeps that gain without a kernel change; a two-path variant (WP-17 option c,
  `results/WP-17/batched-evaluation.patch`) would add NumPy batches (0.18 µs/point).
- **From WP-50** (accepted 2026-11-12): same for the DSG operators — a Python call ≈ 23 µs at 16 t
  vs. 0.6–0.9 µs at 1 t (1 t 30–40x faster for both grid types; `results/WP-50/python-dsg-timing.md`).
  Cheap option (c'): a hint "use `OMP_NUM_THREADS=1` with Python callables" in the Python examples
  / `python-bindings.md`.
- **From WP-107** (accepted 12-13): same under `refine` — d8, 40 000 requested points: plain 1.9 vs. 18.3 µs per call
  (1 vs. 16 t, 9.6x), cached 6.3 vs. 25.8 µs (4.1x) (`results/WP-107/python-refine-threads.md`, OPT=0 pysgpp); a
  raising callable now throws (D4) instead of returning NaN. Batched GIL path = vectorized `SourceFunc` interface.

## WP-35 — Fragile tests: near-zero relative tolerance, FMA-dependent cache precondition + audit (from WP-29a)
- **Source**: WP-29a summary (follow-ups; test runs); owner's PGO build 2026-11-07 (finding 2).
- **Finding**: 2 of 16 normal `perf.py test` runs in WP-29a failed one time-seeded test each: one
  uncaptured; the other the pre-existing `equidistant_nodes/sin_func_random_cube_3D` (seed
  1793379453: expected −1.7e-4 with a 1e-12 *relative* tolerance, b ≈ −a makes the exact value near
  0; `WP-29a-before` fails that seed 200/200). WP-02 saw one lost debug failure (log "Debug/normal
  test failures").
- **Finding 2** (owner's PGO build, 2026-11-07; analysed in the master session):
  `source_function_cache_storage/shared_cache_and_concurrent_operator_calls`
  (`cached_source_function_test.cpp:1045`) fails 100 % when its TU is compiled with
  `-fprofile-use` (`diskHits > 0` [0 <= 0]; library correct, results and reload OK). Cause: the
  test's `shiftedDomain` (`-0.5 + 0.1 * k`) is FMA-contracted under PGO (GCC's C++ default
  `-ffp-contract=fast`) → lower bound of dim 3 −0.19999999999999998 instead of
  −0.19999999999999996 → other point bits / hashes / shard distribution → all 6785 points fit in
  memory (452192 B counted; normal: 6778 in memory, 491488 B, 7 spilled, 56 disk hits). The same TU
  with PGO + `-ffp-contract=off` passes 30/30. The precondition "memory overflows" holds only by
  chance of the per-shard distribution (64 shards × 8 KiB, one 128-record arena chunk per shard).
- **Scope** (tests only): give that test an absolute floor (e.g. tolerance relative to the
  integrand's magnitude / the cube volume) and pin the failing seed as a fixed case; audit all
  time- or random-seeded tests in `combigrid/tests/` for the same pattern (relative tolerance on a
  possibly near-zero expected value) and for printing their seed on failure; run the full suite
  repeatedly (e.g. 200× the seeded suites, normal + debug) to catch the uncaptured failure.
  Finding 2: make the spill independent of the point bits (memory limit clearly below the points'
  footprint, or count-based) and `BOOST_REQUIRE` the precondition (points beyond memory exist)
  before checking `diskHits`; audit the other cache-storage / adaptive tests whose preconditions
  depend on the memory limit or on exact point bits. Verify with the test TUs built normally, with
  `-ffp-contract=off` and with explicit contraction (e.g. `-ffp-contract=fast` + PGO from a
  training run, or a variant computing the domain with `std::fma`).
- **From WP-47** (2026-11-12): new recurrence `equidistant_nodes/linear_func_unit_cube_1D` (SparseGrid
  quadrature, untouched; expected 0.0016 from a·0.5 + b, 1e-14 relative) failed once in a normal run,
  5/5 reruns passed → include in the audit.
- **From WP-52** (2026-11-13): caught with its seed: `equidistant_nodes/` and
  `clenshaw_curtis_nodes/linear_func_unit_cube_1D`, seed 1794588878, relative difference 1.6e-14 vs.
  tolerance 1e-14 (`a/2 + b` = 0.0079 cancels); pre-WP-52 debug build bitwise identical with that
  seed → pre-existing. Fix: absolute tolerance (scaled by |a|/2 + |b|) or bounded draws; pin the
  seed. 2 of ≈ 50 full-suite runs failed once each in WP-52.
- **From the WP-61 rework check** (2026-11-24): new timing-dependent flaky test
  `source_function_cache_adaptive/concurrent_operator_calls_on_one_function` (`modeSwitches >= 1`, got
  0): 2 of 60 suite runs both on 809b8cfe1 and the rework, always that check; alone 40/40 → make the
  precondition deterministic (not timing-dependent) or `BOOST_REQUIRE` it / restructure the check.
  `equidistant_nodes/sin_func_random_cube_3D` recurred (normal 1 of 3).
- **Owner 2026-11-24**: include `combigrid/tests/grids/grid_storage_pinning_test.cpp`: its tests fail
  when Eigen / Armadillo are missing (bitwise cc / mixed hashes are FFT-backend-specific; backlog H) →
  guard them as `quadrature_weights_test.cpp` does (`USE_EIGEN`) or pin backend-independent values;
  verify with builds without Eigen, without Armadillo and without both (as far as the build allows).
- **Expected gain**: e2e nil; reliable `perf.py test` in every work session.
- **Risk**: low; tolerances must stay tight enough to catch real errors (justify each new floor
  from the rule's error bound or measured round-off). **Micro / E2E**: none (no source change).
- **Functional change**: none (tests only). **Dependencies**: none. Status: **accepted** (2026-11-26;
  commit pending; summary `summaries/WP-35-fragile-tests.md`). Owner's follow-up rounds included: the
  no-FFT CC fallback (`genWeightsNaiveInplace`: table of exactly reduced cosines + compensated sums,
  1.4e4 → ≤ 2.61 eps / m) and pinning without stored bit patterns (`grid_storage_pinning`: 4896 golden
  values, tolerance 1e-12 (1 + |g|); `CC_PIN_HASH_DEBUG` removed).

## WP-36 — Interpolation operators: exploration after WP-29c (owner's request)
- **Source**: owner, 2026-10-31: WP-29c (+ the owner's refactor into
  `tools/operators/{global,linear}_interpolation/`) changed a significant part of both operators;
  explore them anew before any interpolation optimization (WP-06, WP-07, WP-08, WP-09) is
  implemented. **Measurement only**: no production source change (unprotected micro cases /
  comparison benchmarks may be added and kept, as WP-24/WP-25).
- **Location**: `operators/global_interpolation/`, `operators/linear_interpolation/`,
  `tools/operators/global_interpolation/global_interpolation_tools.{hpp,cpp}`
  (`processTensorGridInternal`, collapse steps, `getInterpolationCntPerDim`),
  `tools/operators/linear_interpolation/linear_interpolation_tools.{hpp,cpp}` (`sumOverCorners`,
  `computeNeighborGPWithWeight`), `InterpolationMethod` + barycentric formulas, value types,
  `TensorGrid` access used by both, `SourceFunc::evaluateNormalizedInPlace`.
- **Questions**: (1) Profile split of every `^interp/` / `^interplin/` e2e case (16 t; top cases by
  absolute time also at 1 t; d ≥ 7 first; method as RP-3, `results/RP-3/profile_split.py`):
  integrand, `std::function` dispatch, node regeneration, grid-point assembly, domain mapping,
  allocations (count per call: heap profiler, capped), `hasTrivialResult`, barycentric formulas
  (CC / generic weights), collapse steps, corner loop, OpenMP (regions per query point, schedule,
  libgomp spin, load balance over few TGs), op-cache / front-end stalls (cc d10 placement
  sensitivity ±1–4 %). (2) Speed-of-light per item (e.g. integrand-only loop over the same
  points). (3) Re-assess each hypothesis of WP-06, WP-07, WP-08 (still true after WP-29c? new
  locations; numbers) and propose re-scoped / merged / new WPs with expected savings by the
  ranking rule. (4) WP-09: evaluation counts per case (distinct points vs. evaluations; WP-25:
  34–499x over p calls), multi-point design options (a)/(b) incl. `VectorSourceFunc`, memory;
  interplin corner reuse across query points (quantify). (5) Batch shapes (WP-17 rejected 2026-11-04:
  per-point dispatch removal does not pay; removable overhead ≈ 5–8 instr/point): natural batch
  shapes in both operators (whole TG in global interpolation, corner sets in linear) only as
  input to WP-09's multi-point API, interplay with caching (WP-26: `findBatch`). (6) Parallelization alternatives
  (over TGs vs. query points vs. nested) as estimates. (7) Vector path at m = 1 (WP-30: interp
  0.82–0.98x, interplin 0.89–1.01x): what of it is shared with the scalar path.
- **Evidence (before)**: RP-3 (`results/RP-3/profile-splits.md`): `interpolateFirstDim` +
  barycentric 22.6 / 22.6 / 26.0 % (cc d10 / d7 / d5), cheb1 d5 generic weights 24.8 % +
  allocations 7.2 %, corner loop 28.1 / 25.8 % (d10 / d8), dispatch ≤ 2.5 %, integrand 67–71 %;
  rp-3 group times interp ≈ 5.7 s, interplin ≈ 4.5 s (16 t). WP-29c follow-ups (PLAN WP-06/07/08
  "From WP-29c" lines).
- **Measurement**: snapshot `WP-36` (= HEAD after WP-29d); `perf.py profile` of the interp /
  interplin cases; `run micro` of `micro/interp/*`, `micro/interplin/*` (+ new cases as needed);
  no A/B needed unless benchmarks change (then `ab micro` A/A on unchanged code); peak memory of
  the cases. Appends "Exploration WP-36: interpolation operators" to ANALYSIS.md.
- **Expected gain**: none directly; decision data (ranking of WP-06/07/08/09/17 for the
  interpolation groups, ≈ 10.2 s of e2e).
- **Risk**: low. **Tests**: none changed (pinning tests from WP-29c exist:
  `interpolation_pinning_test.cpp`, `vector_interpolation_test.cpp`).
- **E2E filter**: `^interp/|^interplin/` · **Functional change**: none (proposals only; interface
  ideas go into the summary as options for the owner).
- **Dependencies**: after WP-29d (touches the interpolation files: cleanup of the refactor). Before
  WP-06, WP-07, WP-08, WP-09 (owner). Placement relative to caching / WP-04 / WP-17: the owner's
  order (WP-26 → WP-28 → WP-27 → WP-04 → WP-17) stands; WP-36 is the first interpolation package
  (rank 7). It needs no decision and may be moved up (e.g. while the WP-26 API decisions are open).
- **Status**: accepted (2026-11-11). Results: ANALYSIS.md "Exploration WP-36", `results/WP-36/exploration.md`.

## WP-45 — `DeltasSparseGrid` global interpolation operator (from WP-36; owner 2026-11-11)
- **Source**: WP-36 follow-up (1), re-scoped by the owner (2026-11-11): "The current interpolation
  operator based on regular SparseGrid objects should stick conceptually to the regular combination
  technique approach. However, analogously to the DeltasSparseGrid variant of the quadrature
  operator, there should be a similar variant for interpolation (as global interpolation can also be
  represented as a sum of weights times function values)." → **no dedup in the `SparseGrid`
  operator** (that one gets WP-06); a new feature: `interpolate` overload(s) on `DeltasSparseGrid`.
- **Idea**: I(x) = Σ_ℓ c_ℓ Σ_{p ∈ TG ℓ} ∏_j L^{ℓ_j}_{p_j}(x_j) f(p) = Σ_{p ∈ SG} W_p(x) f(p): every
  distinct point evaluated once with its global weight W_p(x), as the DSG quadrature does with
  quadrature weights (1D weights → 1D Lagrange basis values at x_j per level, e.g. from the
  barycentric weights; nodes coinciding with x_j need the exact-node case). Reuse of the DSG
  quadrature machinery (trie / projection / row loop) to be checked by the session.
- **Evidence**: WP-36 per-call dedup prototype (16 t; per-TG gather, not global weights): cc
  1.69–3.90x vs. the `SparseGrid` operator (d10 1.97 → 0.73 s, d7 1.26 → 0.32 s, d5 1.44 → 0.39 s);
  evaluations ÷ 2.75–7.79; integrand 68–74 % of the cc cases.
- **Expected gain**: judged suite 0 (protected e2e cases use the `SparseGrid` operator); for DSG
  callers ≈ the prototype's 1.7–3.9x on cc problems. Measured against the `SparseGrid` operator on
  the 12 interp problems in the unprotected driver `perf_interp_explore` (+ micro cases).
- **Open design points (session)**: node families (nested cc / equi; non-nested cheb1 as the DSG
  supports it or not), `VectorSourceFunc` overload (all operators support it), Python exposure:
  C++-only in this WP (owner 2026-11-12: all DSG bindings together in WP-50), numerics vs. the `SparseGrid` operator (round-off; the equi d2
  Lebesgue case), memory, parallelization over points / query points.
- **Tests**: new: DSG interpolation == `SparseGrid` interpolation within round-off (cc / equi,
  b0 / b1, offsets, anisotropic MI sets, d = 1, m > 1, x on nodes); existing interpolation tests.
- **Dimension-adaptive refinement**: the DSG holds values per point → reuse across steps.
- **Judged-suite cases** (owner 2026-11-11; deliverable, WP-15 precedent): the session drafts new
  e2e cases `interp/dsg/...` (same problems, query points and sizes as the 8 `interp/sg/...`
  cases where the DSG supports the node family) plus reference cases and tolerances, as a patch
  in `results/WP-45/` against the protected `perf_e2e.cpp`, `perf_reference.cpp`, `reference/`
  (`reference.jsonl`, `tolerances.json`) and, only if unavoidable, `perf_problems.hpp`. It does
  not edit protected files: it applies the patch in a scratch copy / worktree, builds and runs
  the new cases there (timings, peak memory, refcheck against the drafted references), and
  reports the added e2e time. If WP-45 is accepted, the owner applies the patch and runs
  `perf.py protect --authorized-by-owner`. The new cases have no baseline (API absent at
  fed2cdb4e and in WP-45-before): they count from WP-45-after on (later A/Bs, RP-4), not in the
  cumulative "vs. baseline" numbers.
- **Functional change**: new public operator overload (agreed by the owner 2026-11-11).
- **From WP-47** (accepted 2026-11-12; summary `summaries/WP-47-dsg-linear-interpolation.md`):
  reusable: `misc::ClosureTrie` (`miscellaneous/closure_trie/`: λ → dense rank in d lookups, any
  downwards-closed set), per-grid `misc::OperatorDataCache` (`getOperatorData().get<T>(build)`:
  thread-safe, one lazily built object per type; the grid header names no operator type), the
  per-call store + three-pass skeleton in one parallel region with a serial work gate (libgomp
  makes futex syscalls at barriers even in `if(false)` regions → bypass regions below the gate),
  `evaluateInto` / `valueAt` in `ScalarValues` / `VectorValues`, the judged-case patch format
  (`results/WP-47/judged-cases.{md,patch}`). Global interpolation needs one value per DSG grid
  point (delta-TG order) instead of corner slots. WP-47's DSG operator is C++-only, not in the
  umbrella header (like the DSG quadrature).
- **Result** (accepted 2026-11-12; summary `summaries/WP-45-dsg-global-interpolation.md`):
  design (B) global weights W_p(x) = Σ_{ℓ ≥ m(p)} c_ℓ Π_k L_{k,ℓ_k,p_k}(x_k), i.e. the DSG
  quadrature's row loop (`CTCoeffTrie`, projected sub-tries, `processDeltaTensorGrid`) with 1D
  basis values instead of quadrature weights; one pass, no value store. New public virtual
  `InterpolationMethod::basisValues(pos, nodes, span)` (default O(n²) probing; one-pass overrides
  in both barycentric formulas; not SWIG-wrapped). Per-grid `misc::DSGGlobalInterpIndex` in the
  `OperatorDataCache`; per call one region (basis values per row, barrier, delta TGs largest first,
  `dynamic`), delta-TG sums added in grid order (bitwise thread-count independent); serial below
  `constants::global_interpolation::DSG_PARALLEL_MIN_GRID_POINTS` = 128. Nested nodes only (cheb1:
  the DSG constructor throws). C++-only (WP-50). Judged e2e 1.001x, refcheck OK; DSG vs. SG 3.4–8.5x
  (16 t); judged-case patch `results/WP-45/judged-cases.patch` (+6 e2e, refs 120 → 132, +0.82 s).
- **Status**: accepted (2026-11-12).

## WP-46 — Linear interpolation: each distinct corner once per call (from WP-36; merged into WP-08)
- **Source**: WP-36 summary, follow-up (2). **Owner 2026-11-11**: "I will decide on this with the
  first WP that touches the lin interpolation" → WP-08 prototypes and measures it as an option
  (no production dedup in the `SparseGrid` operator without the owner's decision).
- **Depends on**: WP-08 (weight table, corner order).
- **Hypothesis**: per call, a corner coordinate in dimension j is identified by the level at which
  it first appears in x's bracket chain (2 at level 0, 1 per finer level); distinct corners per
  call = Σ_{|λ|≤L} 2^{#zeros(λ)} (d10 L5 370,688 vs. 3.08M evaluations, ÷ 8.30; d8 ÷ 6.97, d5
  ÷ 6.73, d2 ÷ 1.94). Evaluate them once into a per-call deltas store (sparse λ → offset map:
  (L+1)^d too large at d10), then sum per TG over gathered corner values.
- **Expected gain**: ≈ 2.3–3.0 s (d ≥ 7 ≈ 2.1–2.8 s) of interplin 4.51 s — estimate, unmeasured;
  index / gather ≈ 5–15 ns per corner. Hashed cache (WP-26) is 0.60x at d10 → index-based only.
- **Plan**: prototype in `perf_interp_explore.cpp` first; production only after the owner sees it.
- **Decisions (owner)**: as WP-45 (evaluation count, per-call memory ≈ 3 MB at d10).
- **E2E filter**: `^interplin/`. **Status**: merged into WP-08 (as a measured option); dropped
  2026-11-11 → WP-47 (owner chose option (c): DSG variant, `SparseGrid` operator stays per-TG).

## WP-47 — `DeltasSparseGrid` linear interpolation operator (from WP-08 / WP-46; owner 2026-11-11)
- **Source**: WP-08 summary, cross-TG corner dedup, **owner option (c)** (2026-11-11): a
  `DeltasSparseGrid` variant of `interpolateLinear`; the `SparseGrid` operator stays with the
  per-TG kernel (as WP-45 for global interpolation). Owner 2026-11-11: **before WP-45**.
- **Idea** (WP-08 prototype `LinDedupIndex` / `runLinearDedup` in `perf_interp_explore.cpp`): per
  call, a corner coordinate in dimension j is identified by the level λ_j at which it first appears
  in x's bracket chain (+ 1 bit for the 2 coordinates of level 0); store with a block of
  2^#zeros(λ) slots per λ of the closure; index updated incrementally like the corners (no hash).
  Passes in one parallel region: mark the corners of all TGs → evaluate the marked slots → gather
  per TG with WP-08's weights and order (per-TG sums bitwise the kernel's). The DSG guarantees
  nested nodes (throws otherwise) and holds exactly the closure λ list → λ → slot index built once
  with the grid (trie / rank over the closure; the simplex rank fits complete grids only); CT
  coefficients from the closure.
- **Evidence** (WP-08, 16 t, 7 reps, vs. the new per-TG API; all within ≤ 2.0e-13): evaluations
  per call d10 3,075,072 → 370,688 (÷ 8.30), d8 ÷ 6.97, d5 ÷ 6.73, d2 ÷ 1.94; store d10 3.2 MiB,
  d8 415 KiB. Marking: d10 1.843 → 0.554 s (3.33x), d8 1.206 → 0.490 s (2.46x), d5 0.360 → 0.245 s
  (1.47x), d2 0.103 → 0.337 s (0.30x: 3 barriers per 6.8 µs call). d10 integrand floor ≈ 0.14 s;
  the rest is index walk + gather ≈ 33 ns per corner and pass → room for work.
- **Expected gain**: judged suite 0 (protected cases use the `SparseGrid` operator); DSG callers ≈
  the prototype's 1.5–3.3x at d ≥ 5 (more if index / gather get cheaper). Measured vs. the
  `SparseGrid` operator in the unprotected driver `perf_interp_explore` (+ micro cases).
- **Constraints**: the "all" variant (evaluating unused slots, d10 0.406 s) must not go into
  production — evaluations at non-corner points are observable. Small calls (d2) need a work gate
  or a serial path. Scalar + `VectorSourceFunc` overloads (all operators support both). The new
  operator's evaluation count / order differs from the `SparseGrid` operator (documented).
- **Open design points (session)**: index structure and where it lives (built with the DSG vs. on
  first use), node families the DSG accepts, parallelization (per TG vs. per slot), Python
  exposure (the DSG quadrature is C++-only), memory per call (distinct × (m·8 + 1) B), shared
  infrastructure that WP-45 can reuse (document it in the summary).
- **Tests**: new: DSG `interpolateLinear` == `SparseGrid` `interpolateLinear` within round-off
  (equi / cc, b0 / b1 / b2, offsets, anisotropic MI sets, d = 1 and d ≥ 11 beyond the weight table,
  m > 1, x on nodes / domain boundary, shifted domains); each distinct corner evaluated once
  (counting function); no evaluation outside the corners; existing linear interpolation tests.
- **Dimension-adaptive refinement**: values depend on x → no reuse across steps; per-λ
  contributions stay available in the gather pass; a trie index can grow incrementally.
- **Judged-suite cases** (as WP-45, WP-15 precedent): draft e2e cases `interplin/dsg/...` (same
  problems / query points / sizes as the 4 `interplin/sg/...` cases) + reference cases +
  tolerances as a patch in `results/WP-47/` against the protected `perf_e2e.cpp`,
  `perf_reference.cpp`, `reference/` (and `perf_problems.hpp` only if unavoidable); never edit
  protected files: apply it in a scratch copy / worktree, build and run there (timings, peak
  memory, refcheck vs. the drafted references), report the added e2e time. On acceptance the owner
  applies it and runs `perf.py protect --authorized-by-owner`. No baseline for the new cases.
- **Functional change**: new public operator overload (agreed by the owner 2026-11-11, option (c)).
- **Result** (summary 2026-11-12): **accepted** by the owner 2026-11-12 (commit pending). DSG vs.
  `SparseGrid` operator (16 t, `perf_interp_explore`): d10 1.971 → 0.432 s (4.56x), d8 3.28x, d5
  1.98x, d2 0.60x (1 t: 4.45 / 3.44 / 2.52 / 1.11x); judged `^interplin/` 1.005x, memory 1.001,
  refcheck OK. Infrastructure: `misc::ClosureTrie`, per-grid `misc::OperatorDataCache`
  (`DeltasSparseGrid::getOperatorData()`, lazily built index), `DSGLinInterpIndex` / `Query`,
  three passes (mark / evaluate / gather) with serial gate `DSG_PARALLEL_MIN_CORNER_VISITS` = 256,
  `evaluateInto` / `valueAt` in the value types. Owner applies `results/WP-47/judged-cases.patch`
  (+4 e2e `interplin/dsg/...`, references 104 → 120) and rehashes. Follow-ups: global slot weights
  → WP-49 (owner 2026-11-12); d2 single-buffer scratch (≈ 0.5 µs of 9–11 µs) not planned (owner).
- **Status**: accepted (2026-11-12).

## WP-48 — Operator drivers: `std::fma`-pinned CT combination + small-call gate (from WP-08)
- **Source**: WP-08 follow-ups. (1) The CT combination `result += c·v` in the operator drivers is
  contracted into an FMA or not depending on LTO inlining (WP-08: interplin d5 operator results
  moved by ≤ 7.1e-15 with an unchanged driver) → write it as `std::fma` (as `tools::mapToDomain`)
  so results do not depend on inlining. (2) interplin d2 L16 p16384 is region-bound (libgomp 71 %,
  WP-36): a work gate / thread cap for small calls saves ≈ 20 ms.
- **Risk**: (1) changes bits once (refcheck OK/WARN; the equi d2 Lebesgue case WARNs on FMA
  changes in `BarycentricFormula`, not in the drivers); all operators (quadrature SG / DSG, interp,
  interplin, scalar + vector). (2) threshold tuning; generalize only if other small cases gain.
- **E2E filter**: all (1), `^interplin/` (2).
- **From RP-6** (2026-11-18): interplin d2 SG 0.112 vs. DSG 0.155 s; (2) ≈ 0.02 s. **Status**: ready (low).
- **Extension (owner 2026-11-24, from the WP-61 summary / rework check)**: (1) becomes the **ordered
  compensated CT combination** in every remaining driver that combines through thread reductions:
  DSG quadrature (`reduction(+)` over delta TGs; scalar + vector, incl. mivec/dsg), SG `interpolate`,
  SG `interpolateLinear` (scalar + vector). Pattern of WP-61 (SG quadrature): the parallel loop writes
  each (delta) TG's contribution to slot i of a TG-indexed buffer (index by TG, not processing position,
  so WP-77's largest-first order stays bitwise neutral), then one serial pass
  `tools::numerics::compensatedDotProduct(s)<double>(coeffs, values)` / `CompensatedSum` (Neumaier +
  exact product error, independent of FMA contraction; WP-61: 2.2 ns/TG, 119 µs at nTG 54 264) →
  results bitwise 1 = 2 = 3 = 16 t and independent of LTO inlining (the `std::fma` pinning becomes
  unnecessary). Evidence: at 16 t, 46 of the 146 `perf_reference` cases (all DSG quadrature or SG
  interp / interplin) differ run to run (WP-61 rework, `results/WP-61/rework/reference_bits.txt`).
  The DSG interpolations are thread-count independent already (WP-45 / WP-49 ordered sums; keep them).
  Interpolation calls are per point: no per-call heap allocation of the buffer (per-thread / per-call
  scratch reused across calls, cf. existing scratch types). (2) the small-call gate stays as before.
  **Functional change agreed**: results become thread-count independent; 1 t bits change once
  (re-pin `grid_storage_pinning` etc.). **Order**: before WP-77 (owner). **E2E filter**: full suite.
- **Result** (accepted 2026-11-24; summary `summaries/WP-48-ordered-ct-combination.md`): all operators
  bitwise thread-count and run-to-run independent (`perf_reference` 0 of 146 cases vary at 1/2/3/16 t,
  before 53; new test `operators/thread_count_independent_operators_test.cpp`). New
  `tools::dsg_quadrature::estimateDeltaTensorGrids`, `tools::{global,lin}_interpolation::estimateTensorGrids`
  (TG-indexed slots, schedules unchanged) + `compensatedSum(s)` / `compensatedDotProduct(s)` (stack
  blocks of 8 accumulators). Judged 1.000x (interplin/sg d2 L16 1.117x), `expensive/` 1.000x, memory
  1.003. (2) gate refuted (static schedule's L2 locality, see LESSONS.md); thread-local TG buffer
  dropped (plain per-call vector). Follow-ups → WP-77 (interplin schedule), WP-86. **Status**: accepted.

## WP-49 — DSG linear interpolation: global slot weights instead of per-TG gathers (from WP-47)
- **Source**: WP-47 summary, profile shift / follow-up 1; planned by the owner 2026-11-12 (the d2
  single-buffer follow-up is not planned).
- **Location**: `tools/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation_tools.{hpp,cpp}`,
  `miscellaneous/data_contexts/deltas_sparse_grid_linear_interpolation_{index,query}.{hpp,cpp}`.
- **Hypothesis**: the gather pass walks the 2^d corners of every combination TG (≈ 10 ns per corner
  visit, walk-bound) and the mark pass does the same walk (≈ 8.5 ns). Instead compute one global
  weight per slot, W_slot(x) = Σ_ℓ c_ℓ Π_j w_j(ℓ_j), factorized along a trie over the box
  [λ, last-level(id)] as the DSG quadrature does, then I(x) = Σ_slot W_slot · f(slot). This drops
  the per-TG gather; whether marking can be derived from the weight pass (only slots that are
  corners of some combination TG may be evaluated — observable) is for the session.
- **Evidence** (WP-47, d10 L5, 1 t): integrand ≈ 40 %, gather 26 %, mark 22 %, evaluate 6 %;
  16 t d10 0.432 s, d8 0.371 s, d5 0.18–0.25 s (bimodal), d2 0.175 s.
- **Expected gain**: judged `interplin/dsg/` cases (in the suite once the owner applied WP-47's
  patch; ≈ 1.2 s per pass): ≈ 0.15–0.25 s (d ≥ 7 most of it); estimate.
- **Risk / trade-offs**: per-TG (per-MI) sums are lost → result bits change (refcheck OK/WARN
  expected; the refs are the unoptimized SG values) and per-MI contributions for refinement
  disappear from this path (owner 2026-10-29 note: report in the summary; options e.g. keep the
  gather path available). Memory: weights per slot (8 B × slots; d10 ≈ 2.9 MiB). Evaluation
  set and count must stay exactly WP-47's (counting-function tests).
- **Tests**: `dsg_linear_interpolation/*` (DSG == SG within round-off, counting function, vector),
  pinning `interpolation_pinning/Linear_Interpolation_Golden_Values`.
- **Micro**: `micro/interplin/dsg/*`, `micro/interplin/dsg_vec/*`. **E2E filter**: `^interplin/`.
- **Functional change**: none intended (operator results within round-off).
- **Dependencies**: WP-47 accepted; after WP-45 (may share the slot-weight trie idea).
- **From WP-45** (accepted 2026-11-12): global interpolation now runs as the DSG quadrature's row
  loop with 1D basis values (one pass, delta-TG sums in grid order → thread-count independent).
  That pattern evaluates every DSG point; interplin may evaluate only corners (observable) → only
  the weight factorization (trie over the box, ordered combination, `DSG_PARALLEL_MIN_GRID_POINTS`
  style gate) carries over. Unordered reductions made WP-45's results thread-count dependent.
- **From RP-4** (accepted 2026-11-13): gather + mark 0.40 s (d10 0.16, d8 0.15, d5 0.08 s) →
  0.15–0.25 s confirmed. **Scope extension** (RP-4 proposal, master 2026-11-13): the d2 call is
  serial (0.180 s at 1 t vs. 0.183 s at 16 t; 1.66x slower than SG d2 0.111 s; fixed cost ≈ 11 µs
  per call) → ≈ 0.07 s; include it here (WP-48's small-call gate then targets interplin/sg d2 only).
- **From RP-5** (accepted 2026-11-15): gather + mark 0.39 s (d10 0.165, d8 0.136, d5 0.077 s) →
  0.15–0.25 s confirmed; serial d2 0.178 s vs. SG 0.110 s (libgomp + OpenBLAS 64 %) ≈ 0.07 s.
- **Status**: accepted (2026-11-17; commit pending; summary `summaries/WP-49-dsg-interplin-slot-weights.md`).
  Sum factorization along the closure fibers (O(d · slots), not the box trie), marks by an "or"
  transform (evaluation set unchanged), fixed 16-leaf chunk sums (thread-count independent; d + 1
  barriers), context / slot-scratch split (`DSGLinInterpContext`, `DSGLinInterpSlotScratch`), gate
  `DSG_PARALLEL_MIN_CORNER_VISITS` 640. d2 stays serial (0.158 vs. SG 0.114 s). Refinement: the
  transposed transform gives I_ℓ f(x) for every closure MI in O(d · slots) (→ WP-63 … 72).

## WP-50 — Python bindings for `DeltasSparseGrid` and its operators (owner 2026-11-12)
- **Source**: master session 2026-11-12 (owner's question whether the DSG operators are exported):
  `DeltasSparseGrid`, its quadrature and its `interpolateLinear` (WP-47) are C++-only — only
  because their headers are not in the umbrella header (`claude/python-bindings.md` "Deliberately
  not exposed"); no earlier decision against it. Owner 2026-11-12: option (a) — one binding WP
  after WP-45 (WP-29d precedent), not inside WP-45.
- **Scope**: expose in pysgpp the `DeltasSparseGrid` class (construction from the generation
  instructions as `SparseGrid`, its public query methods), the DSG overloads of `quadrature`,
  `interpolateLinear` and (WP-45) `interpolate`, scalar + `VectorSourceFunc` (+ the cached source
  functions, as for `SparseGrid`): umbrella header entries, `combigrid.i` (`%ignore` internals such
  as `getOperatorData()` / `OperatorDataCache` and helpers in bound headers; `%extend` forwarders
  for methods in `SparseGridBase` and for types without typemap — `std::span`, `std::unique_ptr`,
  iterators; DataVector-returning vector overloads), docs (`claude/python-bindings.md` table +
  decisions, CLAUDE.md §2 "C++ only" notes, `claude/module-reference.md`), a Python example under
  `combigrid/examples/python/` (DSG vs. `SparseGrid`: same results, evaluation counts).
- **Constraints**: public headers stay free of Boost / xxHash / LMDB and of configuration-dependent
  layout (`combigrid/perf/results/WP-40/check_public_headers.sh`, 4 configurations); the umbrella
  header stays exactly the public API (internal headers pulled in transitively must not get bound
  — check SWIG's output for unintended wrappers, especially overloads merged into `interpolate`);
  never clang-format `.i` files. Python callables under the operators' OpenMP loops have the known
  GIL contention (WP-34): document, do not solve here.
- **Expected gain**: e2e nil (C++ libraries unchanged; check `.text` / A/A as WP-29d). Python DSG
  callers: the C++ DSG ratios (WP-47 interplin d10 4.56x, DSG quadrature) — larger with Python
  callables, since each saved evaluation also saves GIL time; measure 1 t and 16 t on the WP-29d
  Python benchmark pattern.
- **Tests**: all 10+ Python examples; new Python checks DSG == `SparseGrid` within round-off for
  each operator (scalar, vector, cached); wrong sizes raise; keep-alive of `MIVecSGGenInstr`'s
  `LvlMIVec` for DSGs (CLAUDE.md §6).
- **E2E filter**: `^quad/dsg/|^interp(lin)?/` (A/A expected). **Micro**: none.
- **Functional change**: new Python API (agreed by the owner 2026-11-12). **Dependencies**: WP-45
  accepted (its overloads included); WP-47 accepted.
- **From WP-45** (accepted 2026-11-12): overloads `interpolate(SourceFunc | VectorSourceFunc [,
  span], point, const DeltasSparseGrid&)` in `operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp`;
  bind like the DSG quadrature (float / DataVector); internals to keep out: `misc::DSGGlobalInterpIndex`,
  `tools::dsg_global_interpolation::*`, `generic_dsg_operator_context.hpp`; the new public virtual
  `InterpolationMethod::basisValues` is not wrapped (`InterpolationMethod` isn't). cheb1 → the DSG
  constructor throws (Python must raise). The judged suite holds `interp/dsg/...` (owner applies
  the WP-45 patch before this WP).
- **Status**: accepted (2026-11-12). Python 1 t 4.2–7.0x, 16 t 2.2–5.8x vs. the SG operators
  (speedup ≈ ratio of Python calls); C++ `.text` byte-identical, e2e A/A 1.002x / 0.998x, memory
  1.001, refcheck 132 OK. Follow-ups → WP-34 (OpenMP hint), WP-38 (`explicit` ctors, cpplint, perf
  README pitfall).

## WP-51 — DSG row loop at low d: split large delta TGs across threads (from WP-45)
- **Source**: WP-45 summary, profile shift / follow-ups 1 and 3.
- **Location**: `tools/operators/quadrature/deltas_sparse_grid_quadrature_tools.{hpp,cpp}`
  (`forEachGPWithGlobalWeight`, `processDeltaTensorGrid`; shared by the DSG quadrature and WP-45's
  DSG `interpolate` in `tools/operators/global_interpolation/deltas_sparse_grid_global_interpolation_tools.cpp`).
- **Hypothesis**: at low d a few delta TGs hold most points (cc d2 L12: largest 12,288 points ≈ 0.5
  of 0.82 ms per DSG interpolation call) and a delta TG is the unit of parallel work → critical
  path. Split the rows of large delta TGs into chunks processed by several threads (ordered
  combination of the chunk sums for determinism). Second: WP-45's largest-first delta-TG order
  paid 1.11–1.38x on its parallel cases, unlike an earlier DSG quadrature test → re-check for
  `quad/dsg` at low d.
- **Evidence**: WP-45 (16 t): `interp/dsg` cc d2 0.051 s for all points vs. d3 0.042 s; critical
  path analysis above. `quad/dsg` low-d thread scaling: not measured (session measures first).
- **Expected gain**: `interp/dsg` d2 ≈ 0.02–0.03 s per suite pass (est.); `quad/dsg` b0 low d unknown;
  if neither shows ≥ ≈ 2 % on its group → NO-GAIN.
- **Risk**: chunk sums change summation order (refcheck; results must stay bitwise thread-count
  independent as WP-45's); the row loop is `[[gnu::aligned(64)]]` and placement sensitive
  (WP-04, WP-17: do not touch its body without A/B).
- **From WP-44** (accepted 2026-12-16): the row loop is now pinned (`[[gnu::used]]`, inner loop offset 39) and
  `compRowWeights` is single-pass / header-inline → re-measure on that code; re-check the placement after any change
  (`results/WP-44/hot_symbols.py`, `results/WP-100/placement.py`).
- **Tests**: `dsg_global_interpolation/*` (serial == parallel bitwise), `quadratureDelta_*`,
  `vector_delta_quadrature`. **Micro**: `micro/interp/dsg/*`, `micro/dsg/*`.
- **E2E filter**: `^(quad/dsg|interp/dsg)/` · **Functional change**: none.
- **Dependencies**: WP-45 accepted; independent of WP-19 (SG analogue).
- **From RP-5**: ≤ 0.04 s unchanged (dsg equi d3 libgomp 23 %, interp/dsg cc d2 40 %).
- **From RP-6** (2026-11-18): the largest-first delta-TG order moves to WP-77; what remains is the
  row split of large delta TGs at low d: ≤ 0.04 s (dsg d3 libgomp 23 %, interp/dsg cc d2 39 %).
  Re-measure after WP-77.
- **After WP-77** (accepted 2026-11-25): the DSG delta-TG loop runs largest-first (`schedule(dynamic)`;
  quad/dsg b0 d3 L16 1.107x, d5 L12 1.03x); re-measure the remaining low-d critical path first.
- **Status**: ready (rank 4; low; measure first).
- **Status** (2026-12-01): **on hold** (owner: small optimizations only if they simplify code or achieve
  significant gains; the expected gain is too low to justify more complex code).
- **From RP-8** (accepted 2026-12-18): dsg d3 libgomp 15 % → ≤ 0.02 s; stays on hold.

## WP-52 — Shared weighted-sum kernels: operator-neutral names and place (owner 2026-11-13)
- **Source**: WP-06 summary, follow-up requested by the owner (2026-11-13). Refactoring only.
- **Finding**: code shared by several operators is named and placed as quadrature code:
  - SG (since WP-06): `tools::quadrature::sumOverRows` / `mapNodesOntoDomain` / `setUpIterDims`
    and `misc::QuadratureScratch` are also the global-interpolation kernel;
    `misc::GlobalInterpScratch` wraps `QuadratureScratch`.
  - DSG (since WP-45): `tools::dsg_quadrature::processDeltaTensorGrid` (+ `prepareDeltaTensorGrid`,
    `compSubTrie`, `updateCoeffSums`, `compRowWeights`, row loop `forEachGPWithGlobalWeight`),
    `misc::DeltaQuadratureScratch` and `ProjectedSubTrieBuilder` (`tools/operators/quadrature/`)
    also run the DSG global interpolation.
  - `dsg_quadrature::mapNodeIdx` / `NodeIdxLvlMapFunc` / `compNodeIdxLvlMapFuncs` (delta →
    regular node index) is DSG structure, used by `DSGGlobalInterpIndex`.
- **Scope** (proposal from the summary; the session settles names / paths in its spirit): move
  the weighted-sum kernels and their scratches to an operator-neutral place, e.g.
  `tools/operators/weighted_sum/` with names like `processWeightedTensorGrid`, `WeightedSumScratch`,
  `DeltaWeightedSumScratch`; move the node-index mapping next to the DSG generation tools; docs
  (Doxygen, `claude/module-reference.md`) say that quadrature (quadrature weights) and global
  interpolation (1D basis values) both use them. Stays quadrature-specific: `comp1DWeights`,
  `combineDeltaTensorGrids`, quadrature rules, `getWeights`. Already neutral, unchanged:
  `GenericDSGOperatorContext`, `CTCoeffTrie`, `OperatorDataCache`, `FlatNestedVec`, `ClosureTrie`.
  The DSG linear interpolation shares nothing with them. Optional: the stale cpplint warnings in
  `quadrature_tools.{hpp,cpp}` (WP-38) where the code moves.
- **Constraints**: no public API change, no Python impact (internals only; if an umbrella-header
  header changes, rebuild with `SG_PYTHON=1` and run the Python examples), results bitwise
  unchanged (refcheck identical to WP-52-before; tests unchanged except include paths / names).
  Keep `[[gnu::aligned(64)]]` on the DSG row loop and the explicit instantiations; no
  header-inline changes. Protected benchmarks must compile unchanged (else BLOCKED). Micro case
  names stay (the perf history references them).
- **Expected gain**: e2e nil; check placement neutrality (hot loops shift ±3–4 % with code moves:
  check op-cache misses before attributing; `.text` sizes of the kernels unchanged).
- **Tests**: all quadrature / DSG / global-interpolation suites incl. `interpolation_kernel_pinning/*`,
  `interpolation_pinning/*`, `dsg_global_interpolation/*`, `quadratureDelta_*`, vector suites.
- **Micro**: `micro/quad/process_tg*`, `micro/quad/process_all_tgs/*`, `micro/dsg/*`,
  `micro/interp/global_tg*`, `micro/interp/sg/*`, `micro/interp/dsg/*`.
- **E2E filter**: `^(quad/|interp/)` · **Functional change**: none.
- **Dependencies**: WP-06 accepted. Before RP-4 (RP-4 then profiles the final names).
- **Result** (accepted 2026-11-13, [summary](summaries/WP-52-weighted-sum-kernels.md)): as scoped,
  names chosen in-session (rename map in the summary and the header note above); plus the owner's
  review follow-up (one type per file: `misc::ProjectedTrieNode`, `misc::DoubleDouble` header-inline
  with test `double_double`; builder helpers as private members). e2e 0.999x, memory 0.998,
  refcheck identical, 1 t byte-identical; DSG types follow-up 1.000x. Placement: scalar
  `sumOverRows` moved from line offset 32 to 48 → `interp/sg/cc/b0/d10/L2/p8` 0.990x, micro
  `interp/sg/cc/b0/d8/L2` 0.983x (op-cache misses +9 / +20 %) → checked in RP-4 (owner). Fixed
  WP-38 leftovers in the moved code (`TODO: Document`, `TODO: Delete`, final newlines, banner +
  `@file` of `deltas_sparse_grid_generation.{hpp,cpp}`).
- **Status**: accepted (2026-11-13).

## RP-4 — Re-profiling after WP-08 / WP-06
- **Source**: rule 7: two accepted optimizations since RP-3 (WP-08 interplin 1.29x, WP-06
  interp/sg 1.35x ≥ 1.3x; both shifted their groups' hot spots). After WP-52 (refactoring).
- **Content** (no source changes): `calibrate`; snapshots `baseline` (if missing: `--commit
  fed2cdb4e`) and `rp-4` (HEAD); `ab e2e baseline rp-4` (cumulative progress and peak memory;
  the `interp/dsg`, `interplin/dsg` cases exist only from WP-47 / WP-45 on, not in `baseline` /
  `rp-3`: report their absolute times and shares); per-group change since RP-3 (ANALYSIS.md RP-3 numbers);
  `profile` of the top cases by absolute time (high d first, ≥ 1 per operator group incl. the DSG
  interpolation groups); micro runs of the hot spots; section "Re-profiling RP-4" in ANALYSIS.md;
  re-ranked expected savings and new / changed WP proposals in the summary.
- **Questions**: suite total and group sums now (interp/sg at the integrand floor?); re-size WP-07
  (remaining generic weights + DSG equi rows), WP-49 (≈ 0.15–0.25 s), WP-21 (0.1–0.2 s), WP-05
  (0.5–0.8 s, d ≤ 3, memory), WP-19, WP-51, WP-44 (≈ 0.2–0.3 s) against the new profile; quad/dsg
  (largest group, 46 % at RP-3) and quad/sg shares unchanged (LTO recompiles, WP-06 moved
  `sumOverRows` out of line for the vector instantiation)?; what now dominates interp / interplin
  (integrand vs. operator) and whether any operator-side lever ≥ ≈ 0.2 s remains.
- **Memory**: cumulative baseline → rp-4 per case (WP-06 MEM− cc d10 / d7, MEM+ cc d2).
- **Placement check** (owner 2026-11-13, from WP-52): WP-52 moved the scalar
  `tools::weighted_sum::sumOverRows` (1821 B) from 64-byte-line offset 32 to 48 → `interp/sg/cc/
  b0/d10/L2/p8` 0.990x (8 rounds), micro `interp/sg/cc/b0/d8/L2` 0.983x, op-cache misses +9 % (micro)
  / +20 % (e2e) at identical instructions; quadrature and other cases unchanged. Measure only: an
  experimental build with `[[gnu::aligned(64)]]` on `sumOverRows` (both instantiations; not kept,
  RP packages change no source) vs. rp-4 on `^interp/sg/` + `^quad/sg/` and the micro
  `interp/sg/*`, `quad/process_tg*` cases, with op-cache misses. WP-29c saw aligning the collapse
  templates raise op-cache misses 6x → report both directions; propose a small WP only if the
  effect is real (CI) and does not cost elsewhere.
- **Dependencies**: WP-52 accepted. **Status**: accepted (2026-11-13); results in the table,
  ANALYSIS.md "Re-profiling RP-4", `results/RP-4/`, summary `RP-4-reprofiling.md`.

## WP-53 — Benchmark integrands: pin their code placement + baseline re-measurement (from RP-4; owner 2026-11-13)
- **Source**: RP-4 summary ("Unchanged code, changed timings: the benchmark binary"); owner
  2026-11-13: align the integrands in `perf_problems.hpp` and re-measure the baseline.
- **Finding** (RP-4): the judged-case commits (007cf530f) changed only the protected
  `perf_e2e.cpp`, yet `perf::expSum` moved from 64-byte-line offset 16 (rp-3, WP-45-after) to 48
  (WP-50-before, rp-4). Hybrid snapshot `rp-4-binWP45` (rp-4 libraries + WP-45-after `perf_e2e`)
  vs. rp-4: dsg equi b0 d5 1.036 [1.029, 1.044], d7 1.022, mivec d5 1.063 [1.008, 1.121]; d3, cc
  d10, sg cc d2 noise. Cross-snapshot ratios on cheap integrands (`exp`) therefore carry ±2–6 %,
  and baseline → rp-4 understates the DSG equi gains by ≈ 2–4 %.
- **Location**: `combigrid/benchmarks/perf/perf_problems.hpp` (protected; integrands such as
  `perf::expSum` and every function on the per-evaluation call path of the e2e / micro pipelines:
  the `SourceFunc` callables, lambdas / `std::function` invokers as far as they live in the
  benchmark binary); possibly `perf_e2e.cpp` (protected). Baseline files `perf/baseline/`
  (protected: `e2e_t16.jsonl`, `calibration.json`, `noise_e2e.json`; `micro_t1.jsonl`,
  `noise_micro.json` if `perf_micro` uses the same integrands).
- **Task**: (1) Pin the start of every hot integrand-side function to a 64-byte line (e.g.
  `[[gnu::aligned(64)]]`, plus `noinline` where the code would otherwise be inlined into a
  layout-dependent caller); identical numerics. (2) Show that it works: two benchmark binaries
  that differ only in unrelated `perf_e2e.cpp` layout (e.g. the rp-4 and the WP-45-after
  `perf_e2e`, or an inserted unused function) on the same libraries → the RP-4 cases (dsg equi
  d3–d7, mivec d5, sg cc d2) within noise; report op-cache misses. (3) Re-measure the baseline:
  the baseline commit fed2cdb4e (pre-benchmark-move layout: `combigrid/examples/c++/benchmarks/perf/`) with the same pinning in its
  own benchmark sources; re-record the baseline files that depend on the benchmark binary, under the
  judged configuration (`calibrate` against the old files first: the machine must match). (4)
  Re-anchor: full `ab e2e` new baseline vs. HEAD + pinning (cumulative progress and memory per
  group, compared with RP-4's 1.933x).
- **Protected files**: the hook blocks edits; work in a temporary git worktree (WP-47 precedent)
  and deliver patches (current tree + baseline commit) and drafted baseline files in
  `results/WP-53/`, with the exact apply / copy / `perf.py protect --authorized-by-owner` recipe
  for the owner. `perf.py` (protected) must not change; if `snapshot --commit` needs a revision for
  the patched baseline, a detached commit in the temporary worktree (no branch, no push) is fine —
  report its hash so the owner can tag it. If the procedure needs a `perf.py` change → BLOCKED with
  options.
- **Expected gain**: none (measurement infrastructure). Future cross-snapshot ratios (RP-k, any
  A/B across a judged-suite edit) lose the ±2–6 % placement term.
- **Risk**: aligning may shift absolute times of the `exp` cases (the new baseline absorbs it);
  other placement-sensitive code in the binary (harness loop) — report. Reference outputs must stay
  bitwise identical (`refcheck`).
- **Functional change**: none in combigrid; benchmark sources and baseline files change (owner
  2026-11-13). **Dependencies**: RP-4 accepted. **Status**: dropped (owner 2026-11-13, option A, before
  its session ran): aligning the start fixes only the intra-line offset (absolute addresses / op-cache
  sets still move; library-side placement ±3–4 % stays), matters only across judged-suite edits (2 so
  far), < 0.5 % of the suite, and costs a long session + protected-file churn + a re-anchored baseline.
  Instead: caveat in the header, hybrid-snapshot check when a cross-snapshot ratio matters.

## WP-54 — TODO inventory of combigrid (owner 2026-11-15; measurement, no code change)
- **Source**: owner 2026-11-15 (code-hygiene backlog, item A2): many `TODO`s remain in the code,
  not all about hygiene → an overview first, before the hygiene exploration WP-55.
- **Scope**: every `TODO` / `FIXME` / `XXX` / `HACK` (any spelling, incl. `TODO(user)`) in
  `combigrid/` (`src/`, `tests/`, `benchmarks/` incl. protected files (report only), `examples/`,
  `build/pysgpp/*.i`, SConscripts). Per item: file:line, text, still valid (check the code),
  category (documentation / dead code / style-hygiene / missing functionality or feature /
  correctness or bug risk / performance / tests / build), proposed target (code-hygiene backlog,
  an existing WP, a new WP, owner decision, delete as obsolete), effort (S/M/L).
- **Deliverables**: `results/WP-54/todo-inventory.md` (table grouped by category, counts) + a
  machine-readable `todo-inventory.csv`; the summary lists the counts, the non-hygiene items
  (features, correctness, performance) and the items needing an owner decision.
- **Rules**: no source change (measurement-only: no pinning tests, snapshots or A/Bs; say so in
  the summary). **Dependencies**: none. **Status**: ready (low; before WP-55).

## WP-55 — Code-hygiene exploration (owner 2026-11-15; measurement, no code change)
- **Source**: owner 2026-11-15: collect all hygiene / clean-up findings (backlog below), then one
  explorative WP verifies them and finds unrecorded problems; afterwards the master plans the
  clean-up WPs from its summary.
- **Scope**: (1) **verify** every item of the code-hygiene backlog (still present, exact locations,
  effort, risk, public API / Python / protected-file impact, `.text` impact expected); (2) **find
  unrecorded problems** in `combigrid/`: compiler warnings of full debug + normal builds (GCC;
  optionally Clang `-Wall -Wextra`), the full cpplint output (counts per category; which are
  config / false positives), clang-format drift, Doxygen style deviations (section banners, `//`
  docs on public API, missing `@file` / `@brief` / `@param`; Doxygen warnings if available), the
  CLAUDE.md §5 conventions (banners, absolute includes, namespaces, no `using namespace` in
  headers, naming, one type per file, methods > 30 lines, declaration / definition split,
  TU-local helper placement), dead code (unreferenced functions / headers, commented-out code,
  stale `%ignore`s), umbrella header vs. public API, stale docs (`combigrid/claude/*.md`,
  CLAUDE.md: report only), and the follow-ups of all summaries in `perf/summaries/` not yet in
  the backlog; (3) the WP-54 TODO items of the hygiene categories.
- **Deliverables**: `results/WP-55/hygiene-inventory.md` (item, location, category, verified,
  effort, risk, needs owner decision?) and in the summary a **proposed split into clean-up WPs**
  (scope, order, size, risk, `.text`-identical or not, which need an owner decision: public API
  removals, cpplint configuration vs. fixes, the banner checker vs. other modules, the helper
  placement convention, `explicit` constructors already agreed 2026-11-12).
- **Rules**: no source change (measurement-only; say so in the summary); WP-43's phase-reference
  scope stays with WP-43 (always last) — list overlaps (phase leftovers) and propose where they go.
- **Dependencies**: WP-54 (summary written). **Status**: ready (low; after WP-54).
- **From WP-139d** (accepted 2026-12-24): the complete `src` was reviewed for simplifications; many backlog items are done or decided → start from
  `results/WP-139d/simplifications.md` (incl. "Recommended against") and verify only the rest.

## RP-5 — Re-profiling after WP-18 / WP-05
- **Source**: rule 7: two accepted optimizations since RP-4 (WP-18: memory geomean 0.810, e2e
  1.005x, generation shift; WP-05: `quad/sg/cc-uq/b0/d2/L20` 1.555x, memory 0.938).
- **Content** (no source changes): `calibrate`; snapshots `baseline` (if missing: `--commit
  fed2cdb4e`) and `rp-5` (HEAD after the owner's WP-05 commit); `ab e2e baseline rp-5` (cumulative
  progress and peak memory; `interp/dsg`, `interplin/dsg` cases absolute); per-group change since
  RP-4 (ANALYSIS.md RP-4 numbers or snapshot `rp-4` = 6ac45a05d; WP-18 patched the protected
  `perf_e2e.cpp` → benchmark-binary placement ±2–6 % on `exp` cases: check a ratio that matters
  with a hybrid snapshot as RP-4's `rp-4-binWP45`); `profile` of the top cases by absolute time
  (high d first, ≥ 1 per operator group); micro runs of the hot spots; section "Re-profiling RP-5"
  in ANALYSIS.md; re-ranked expected savings and new / changed WP proposals in the summary.
- **Questions**: (1) suite total and group sums; what dominates `quad/dsg` (largest group) and
  `quad/sg` now. (2) `quad/sg/cc-uq/b0/d2/L20` critical path: per-thread timeline / idle time, the
  largest-row FFT (≈ 356 ms of 707 ms), libgomp / OpenBLAS share → size WP-56 vs. WP-19 (merge?).
  (3) WP-05's `quad/dsg/cc-uq/b0/d10/L7` 0.978 (identical instructions, op-cache misses 0.16e9 →
  1.9e9): still at HEAD? which hot code moved (offsets of `forEachGPWithGlobalWeight` and its
  callees); measure-only experiment allowed (not kept, as RP-4's alignment check); propose a small
  WP only if the effect is real (CI) and fixable without costs elsewhere. (4) Re-size WP-49
  (0.15–0.25 s + d2 ≈ 0.07 s), WP-21 (0.1–0.2 s), WP-19, WP-56, WP-51 (≤ 0.04 s), WP-44 (0.2–0.3 s
  at b0 d7/d10), WP-57 (memory) against the new profile; any new lever ≥ ≈ 0.2 s.
- **Memory**: cumulative baseline → rp-5 per case; composition of the largest remaining peaks
  (sg cc d2 L20 310 MiB, sg equi d2 110 MiB, dsg b0 cases) with a heap profiler (memory-capped).
- **Dependencies**: WP-05 accepted and committed. **Status**: accepted (2026-11-15; summary
  `summaries/RP-5-reprofiling.md`): 1.973x, memory 0.724; WP-19 → WP-56; WP-05's d10 placement loss
  gone (op-cache set conflict, no WP); dsg b0 equi d7/d10 0.986–0.989 = WP-18's accepted cost; new WP-58.

## WP-56 — SG quadrature: CC weights of the largest rows off the critical path (from WP-05)
- **Source**: WP-05 summary, profile shift / follow-up 1.
- **Location**: `operators/quadrature/quadrature_rules/default_rules/clenshaw_curtis_quadrature_rule.cpp`
  (`genWeightsFFTInplace`), `miscellaneous/data_contexts/quadrature_weight_table.{hpp,cpp}`
  (`misc::QuadWeightTable`, lazy rows via `std::call_once`), `operators/quadrature/quadrature.cpp`
  (TG loop).
- **Hypothesis**: at cc d2 L20 the single FFT of the largest row (n = 2^21+1) costs ≈ 356 ms of the
  707 ms operator and runs on one thread while the TG that shares the row waits. Options: (a)
  cheaper transform: DCT-I / half-length real FFT of length m (≈ 2x fewer flops; changes bits at
  round-off); (b) parallel FFT for huge rows; (c) overlap: compute the largest rows first (task)
  while other threads process TGs that do not need them, or order TGs so that waiting does not
  idle (overlaps WP-19).
- **Evidence**: WP-05 (16 t): total 777 ms, operator 707 ms, largest row 356 ms (455 ms before the
  in-place rewrite); `micro/quadrule/cc_weights/n32769` 3.17 ms.
- **Expected gain**: ≈ 0.15–0.3 s on `quad/sg/cc-uq/b0/d2/L20` (estimate; RP-5 sizes it); other
  cases small (cc d3 L14 −7.6 ms from WP-05).
- **Risk**: (a) round-off change of the weights (refcheck; pinned golden hash in
  `quadrature_weights_test.cpp` must be re-pinned → owner); (b)/(c) thread-count independence of
  the weights must stay bitwise.
- **Tests**: `quadrature_weights/*`, CC rule tests, `grid_storage_pinning`. **Micro**:
  `micro/quadrule/cc_weights/*`, `micro/quad/operator/cc/b0/d2/L16`. **E2E filter**: `^quad/sg/`.
- **Functional change**: none intended ((a) changes weights at round-off → report).
- **Dependencies**: WP-05 accepted; RP-5 sizes it (may merge with WP-19).
- **From RP-5** (accepted 2026-11-15; `results/RP-5/timeline/`, `cc_fft_variants.cpp`,
  `cc-fft-variants.txt`): sampled call, operator 725 ms: threads idle / spinning 59 % (balanced ≈
  0.30 s); 13 threads done after ≈ 250 ms; critical thread: TG 185 ms → largest row 375 ms (≈ 25 %
  page faults) → own TG 130 ms; a second thread waits ≈ 260 ms in `call_once`. libgomp 11 % =
  barrier spin. FFT n = 2^21+1 at 1 t: 339 ms today, **120 ms** as a real FFT of length m (b non-zero
  at even indices only; max |Δ| 4.2e-22 at w ≈ 4.8e-7), 89 ms with a reused plan. Sizing: (a) alone
  −0.2…−0.25 s; (c) largest-row TGs first alone −0.15…−0.2 s; (a) + (c) −0.3…−0.35 s; (b) not
  needed; WP-19's row split then removes a ≈ 50–70 ms tail per d2 case. **WP-19 merged here.**
- **Owner (2026-11-15)**: implement (a) (round-off change of the weights accepted; re-pin the golden
  hash in `quadrature_weights_test.cpp`, report the weight differences). Also test computing the
  complete weight table as a precomputation step instead of the lazy on-demand fill, with dynamic
  scheduling / ordering the weight computations by row size. Sorting the tensor grids is probably
  unnecessary: a good scheduling strategy beat sorting in the past when threads need not wait on
  each other. WP-19's row split only if a tail ≥ 50 ms remains.
- **Result** (accepted 2026-11-15; commit pending): (a) real FFT of length m (micro cc weights
  2.0–2.3x; max |Δw| 4.2e-22, accuracy vs. high precision unchanged; `CC_PIN_HASH_DEBUG` and the
  cc / mixed `grid_storage_pinning` hashes re-pinned, the CC hash check needs `USE_EIGEN`) + (b) eager
  `QuadWeightTable::computeAllRows()` (orphaned `omp for schedule(dynamic, 1) nowait`, rows largest
  first; lazy `call_once` stays as wait / fallback) + TG loop `guided` → `dynamic` (SG quadrature and
  vector `combineTensorGrids`). cc d2 L20 792 → 438 ms (1.84x), equi b1 d10 L7 1.22x, mivec cc d10
  1.32x; −551 ms over 26 `^(quad|mivec)/` cases; equi d5 L10 +3 ms (0.981, unexplained); memory
  geomean 0.981 (cc d2 L20 323 → 195 MiB); refcheck WARN (known equi d2 only). Slabs (WP-19 row
  split) built and measured (further −60 / −70 ms on cc / equi d2 L20), dropped by the owner
  (complexity). Remaining tail: the level-20 row (≈ 205 ms under load) + its 6.3 M-point TG on one
  thread. Follow-ups: WP-59, WP-60, WP-61; backlog H.
- **Status**: accepted.

## WP-57 — Per-thread scratch without a zero-filled max-TG-size buffer (from WP-05)
- **Source**: WP-05 summary, follow-ups 3 and 4.
- **Location**: `miscellaneous/data_scratches/{weighted_sum,global_interpolation}_scratch.hpp`
  (`DeltaWeightedSumScratch::rowWeights`, `GlobalInterpScratch::basisValues`),
  `tools/operators/weighted_sum/weighted_sum_tools.cpp` (`compRowWeights`).
- **Hypothesis**: both are `DataVector(maxTGSumOverGPCntsPerDim)` per thread and call, zero-filled;
  `rowWeights` uses one row length only (`compRowWeights` zeroes `nGP0`) → grow on demand as
  `rowNodes`; `basisValues` (SG global interpolation) has the d2 page-fault cost WP-05 removed from
  the SG quadrature.
- **Expected gain**: judged ≈ 0 (suite DSG cases d ≥ 3: ≤ 1–2 MiB/thread); memory 16 MiB/thread for a
  DSG d2 L20 and the SG interpolation at d2; RP-5 reports the actual sizes.
- **Risk**: low; the DSG row loop is placement sensitive (do not touch its body without A/B).
- **Tests**: `dsg_global_interpolation/*`, `quadratureDelta_*`, interpolation pinning.
  **E2E filter**: `^(quad/dsg|interp/)` · **Functional change**: none.
- **Dependencies**: WP-05 accepted. **Status**: ready (low; memory).
- **From RP-5** (accepted 2026-11-15): judged memory target: on `quad/dsg/equi-exp/b0/d3/L16`
  (RSS 44 MiB, heap 22 MB) `DeltaWeightedSumScratch` takes 8.4 MB (16 × 512 KiB) → ≈ −19 % RSS.
  Runtime ≈ 0. Rank 5.
- **From RP-6** (2026-11-18): dsg b0 d3 L16 peak 44.3 MiB, −8 MB target unchanged. Rank 5.
- **Status** (2026-12-01): **on hold** (owner: small optimizations only if they simplify code or achieve
  significant gains; the expected gain is too low to justify more complex code).

## WP-58 — Domain node table shares the unit table's rows for the identity mapping (from RP-5; memory)
- **Source**: RP-5 summary, follow-up 7.
- **Location**: the `NodeTable`s of `SparseGridBase` / `DeltasSparseGrid` (WP-18: unit + domain table,
  one `DataVector` row per (dim, level)) and their construction in generation; views holding raw
  row pointers.
- **Hypothesis**: on the domain [0, 1] (per dimension) the mapping `tools::mapToDomain` = `fma(x, 1,
  0)` is bitwise the identity → the domain table can share the unit table's rows instead of copying
  them (per dimension whose domain is [0, 1], or for the whole grid).
- **Evidence** (RP-5 heaptrack): sg d2 L20 cases hold 33.5 MB of domain rows; equi d2 L20: 101 MB
  heap = unit + domain table + weight rows.
- **Expected gain**: memory −33.5 MB on both sg d2 L20 cases (equi ≈ −30 % RSS, cc ≈ −11 %);
  generation −(a few) ms; runtime ≈ 0.
- **Risk**: ownership / lifetime of shared rows (views hold raw pointers; copies / `clone()` of
  grids), the identity check must be exact (bitwise), cache keys use the domain bits (values
  unchanged). Keep the dimension-adaptive refinement note (PLAN header: growing tables).
- **Tests**: `grid_storage_pinning`, node-table / view tests of WP-18, a test that a [0, 1] grid
  shares rows and a shifted domain does not. **E2E filter**: `^quad/sg/.*/d2/` (memory) + full
  suite A/A for runtime · **Functional change**: none.
- **Dependencies**: WP-18 accepted. **Status**: **dropped** (2026-11-28): merged into WP-92 (WP-90 plan:
  the `[0, 1]` domain key returns the unit line itself; expected −32 MiB on both `quad/sg/*/b0/d2/L20`).
- **Owner 2026-11-28 (WP-90)**: the `NodeStorage` design replaces the `NodeTable`s → WP-58 is
  subsumed (domain lines on [0, 1] = unit lines).
- **Related memory note (WP-77 follow-up)**: the per-grid TG processing order is `std::size_t` (8 B per
  TG; DSG d20 L6 grid heap 19.35 → 21.19 MB); a `uint32_t` order halves it (−0.9 MiB) but needs a guard
  for nTG ≥ 2^32; the construction-time size-class buffer may stay in the allocator (avoiding it needs a
  second nGP pass). Small; fold into a memory session if convenient.

## WP-59 — Global interpolation: TG loop `schedule(guided)` → `schedule(dynamic)` (from WP-56)
- **Source**: WP-56 summary, follow-up 2.
- **Location**: the `SparseGrid` global-interpolation driver (`operators/global_interpolation/`, TG
  loop per query point) and the vector `combineTensorGrids` path of `interpolate`; the DSG
  interpolation path only if it has a comparable loop.
- **Hypothesis**: WP-56 found `schedule(dynamic)` faster than `guided` over the SG quadrature's TG
  loop (equi b1 d10 L7 1.19x, mivec d10 1.10x, b1 d15 1.03x): guided hands out large first chunks
  of TGs with very unequal sizes. The interpolation TG loop has the same shape.
- **Evidence**: WP-56 quadrature A/B only; interpolation not measured. `^interp/sg/` ≈ 4.2 s
  (RP-5).
- **Expected gain**: unknown, estimate 0–0.2 s on `^interp/sg/` (larger at b1 / high d); a cheap
  A/B (if ≈ 0: NO-GAIN, close).
- **Risk**: low; result bits may change if the per-thread reduction order depends on the
  schedule (check whether `interpolate` is bitwise thread-count independent today and keep it).
- **Tests**: interpolation pinning, `vector_interpolation/*`, global-interpolation tests.
  **Micro**: `micro/interp/*` (existing). **E2E filter**: `^interp/`.
- **From WP-76** (2026-11-17): the SG `interpolateLinear` TG loop is statically scheduled; under
  non-uniform cost (`expensive/` `-ramp`) interplin/sg rises 0.84 → 1.29 s vs. uniform, c1us
  efficiency 0.65–0.88 → include the SG `interplin` TG schedule (and the `expensive/` filter) in the
  A/B: `^(interp|interplin)/sg/|^expensive/(interp|interplin)/sg`.
- **Functional change**: none. **Dependencies**: WP-56 accepted.
- **From RP-6** (2026-11-18): plain guided → dynamic is predicted to lose on interp/sg (model d10 L2
  0.934 → 0.830, d2 0.595 → 0.706; net ≈ −0.05…−0.1 s) → the interp part becomes WP-77's
  largest-first order, the SG `interplin` schedule moves into WP-77. **Status**: dropped (merged
  into WP-77).

## WP-60 — DSG quadrature: share 1D weight rows via the unit node table (from WP-56)
- **Source**: WP-56 summary, follow-up 3.
- **Location**: DSG quadrature setup (`comp1DWeights`, `tools/operators/quadrature/
  deltas_sparse_grid_quadrature_tools.*`); `misc::QuadWeightTable` (WP-05 / WP-56) as the model.
- **Hypothesis**: `comp1DWeights` is serial and recomputes the rows of dimensions that share node
  lists; use the shared weight table (one row per unit-table row, eager parallel fill as WP-56).
- **Expected gain**: a few ms at `quad/dsg/cc-*/b0/d5/L12` (WP-56: dsg cc d5 L12 1.01x from the
  faster FFT alone); judged ≤ 0.02 s. Low; possibly merge with WP-57 / WP-51 sessions.
- **Risk**: low; weights must stay bitwise (same rule, same FFT). **Tests**: `quadratureDelta_*`,
  `quadrature_weights/*`. **E2E filter**: `^quad/dsg/` · **Functional change**: none.
- **From WP-73** (accepted 2026-11-18): the DSG quadrature's per-grid data is now
  `misc::DSGQuadIndex` (`miscellaneous/data_contexts/deltas_sparse_grid_quadrature_index.*`: delta-order
  1D weights + `CTCoeffTrie`), built through `tools::cross_call::getOperatorData` and cacheable via
  `QuadratureOptions` (default on after WP-82) → the shared weight rows go into that index; with the
  cache on, the gain applies to first calls only. `memoryBytes()` must stay correct.
- **From WP-82** (accepted 2026-11-18): the DSG option type is now `DeltasSparseGridQuadratureOptions`
  (default on). The serial index build is ≈ 20 % of a 16 t call on equi d3 L14 / b1 d15 L5 (4 ms;
  first calls and the `off` path) → also parallelize `comp1DWeights` per (dim, level). The index keeps
  the full 1D rule of every level (cc d2 L20: 64 MiB retained; owner: keep, documented) → sharing rows
  with the unit table also reduces retained memory; report `getCrossCallOperatorDataCacheBytes()`.
- **Owner 2026-11-28 (WP-90)**: rows are keyed by `NodeTable` rows today; after the `NodeStorage`
  implementation the shared weight rows key by node line → re-specify from WP-90's plan.
- **From WP-90** (accepted 2026-11-28): WP-92 keys `QuadWeightTable` by (node line, boundary choice) →
  WP-60 shares the DSG rows the same way, **after WP-92**. A later weight storage on the `NodeStorage`
  mechanism (with WP-62's rule table) is a follow-up of WP-90 (not planned).
- **From WP-92** (accepted 2026-11-29): SG `QuadWeightTable` rows = distinct (unit line, node count) of the
  grid's `misc::SGNodes` slots (dims with equal lines share rows, also across count functions) → the DSG
  rows can use the same key.
- **Dependencies**: WP-56 accepted; WP-92 accepted. **Status**: ready (low).
- **Status** (2026-12-01): **on hold** (owner: small optimizations only if they simplify code or achieve
  significant gains; the expected gain is too low to justify more complex code).
- **From WP-07** (2026-12-19): the 1D quadrature weights (`misc::QuadWeightTable` rows) depend only on (unit line, boundary
  choice) → they could be one more global `SharedCache` instance (WP-136), shared across grids and by SG + DSG (SG
  `quadrature` recomputes them per call by default). Unsized; a design option if this WP is revived.
- **From WP-07** (accepted 2026-12-20): the barycentric weights now are such an instance, the quadrature weights are not → the asymmetry
  is an input of WP-138.
- **From WP-138** (accepted 2026-12-20): mostly absorbed by WP-139b1 (DSG quadrature rows from the shared `NodeWeightTable`) → close this WP after
  139b1 if nothing is left.
- **Status** (2026-12-21): **dropped** — WP-139b1 computes each distinct row once (`comp1DWeights` on the table, rows shared by dimensions); left: the
  per-(dim, level) gather into delta order (one copy per dimension), < 0.02 s as before → below the on-hold bar.

## WP-61 — SG quadrature: bitwise thread-count-independent results (ordered per-TG sums) (from WP-56)
- **Source**: WP-56 summary, follow-up 4; planned low by the owner 2026-11-15.
- **Location**: `operators/quadrature/quadrature.cpp` (`reduction(+)` over threads, scalar and vector
  `combineTensorGrids`).
- **Hypothesis**: the OpenMP `reduction(+)` sums thread partials in an order that depends on the
  thread count and schedule (pre-existing). Store one result per TG (c_ℓ · Q_ℓ, nTG doubles / ×m)
  and sum them in TG order after the loop → bitwise independent of the thread count (as the DSG
  operators since WP-45).
- **Expected gain**: functional (reproducibility); runtime cost to measure (expected ≈ 0: one extra
  pass over nTG values; memory nTG × 8 B × m).
- **Risk**: result bits change once (refcheck OK expected; pinned golden values may need
  re-pinning → report). **Tests**: new test 1 t == 2 t == 16 t bitwise (scalar, vector, b0 / b1,
  cc / equi); quadrature pinning. **E2E filter**: `^(quad/sg|mivec)/`.
- **Functional change**: agreed by the owner (2026-11-15: plan as a low WP) — results become
  thread-count independent. **Dependencies**: WP-56 accepted.
- **Re-ranking 2026-11-18** (new ranking rule): rank 1, **before WP-77**. With per-TG results summed
  in TG order, WP-77's largest-first order leaves the SG quadrature / mivec results bitwise
  unchanged → one re-pinning (here) instead of one per WP, and WP-77 can verify bitwise. Check the
  per-TG result buffer against WP-77's order (index by TG, not by processing position).
- **From WP-83** (accepted 2026-11-22): `QuadWeightTable`'s constructor now obtains every row's rule
  serially (`rules_`, `lvl >= offset` → `getQuadRule(n, includeBoundary)`); the parallel
  `computeAllRows` only fills weights. cheb1 SG quadrature exists now (`FejerFirstQuadRule`) and is
  pinned against `textbookQuadrature`. At 16 t, `quad/sg/equi-exp/b1/d15/L6` differs by up to 5e-7
  absolute between rounds of one snapshot (the `reduction(+)` this WP removes).
  **Status**: **accepted** (2026-11-24, commit pending; incl. the owner's rework: concepts →
  `miscellaneous/cpp_concepts/` (`misc::OneOf`, `StdFloatingPoint`, `StaticCastableTo`,
  `ContiguousRangeCastableTo`), sums → `tools/numerics/` (`tools::numerics::CompensatedSum`,
  `compensatedSum / compensatedDotProduct(s)<OType>(ranges…)`), `FlatNestedVec(n1, …, nD)` shape
  constructor; verified bitwise == the proposed version, 1.000x). Follow-ups → WP-48 (extended), WP-35.

## WP-62 — Dimension-adaptive refinement: exploration + implementation plan (owner's request)
- **Source**: owner, 2026-11-17 (header note "Future feature: dimension-adaptive refinement",
  2026-10-29; thesis §8.2: highest-priority future work). Run by a Fable 5.2 session, **fully
  autonomous** (no questions to the owner; decisions become recommendations in the plan).
- **Goal**: not a production implementation. Explore and test approaches for a dimension-adaptive
  CT in combigrid and deliver a decision-ready implementation plan (decisions with options,
  measured evidence and a recommendation; WP split for the implementation).
- **Restrictions (owner 2026-11-17: keep them low, it is an exploration)**: prototypes may touch
  any combigrid code (incl. public API, `SparseGrid` / generation instructions / operators,
  bindings, new tests / examples / unprotected benchmarks) without BLOCKED stops. Only the
  protected perf files stay unchanged. Prototype code may stay in the tree (listed with a
  keep / revert recommendation; debug tests must pass at the end); if it changes code the judged
  suite runs, the summary carries a refcheck + `ab e2e` neutrality check.
- **Questions** (the session may add its own):
  1. State of the art: Gerstner–Griebel (old / active sets, Δ_ℓ indicators, work weighting),
     Nobile–Tamellini–Tempone profits, SGMK `adapt_sparse_grid` (profit indicators, **dimension
     buffering** for high d), Tasmanian (anisotropic / surplus refinement, estimated anisotropy),
     sparseSpACE (dimension-wise / spatial CT), Hegland / Chkifa–Cohen–Schwab. What fits a CT with
     full tensor grids, nested and non-nested node families (CC, equidistant doubling, cheb1,
     linear growth), boundary offset, vector-valued functions?
  2. Algorithm: indicators per operator (quadrature: Δ_ℓ integral; interpolation: Δ_ℓ on new
     points / validation points; vector: norm over outputs), work model (new points vs. all points
     of a TG), admissibility, stopping criteria (tolerance, evaluation / time budget), batch / bulk
     marking (several MIs per step to keep 16 threads busy), dimension buffering for d ≥ 20, and
     new techniques (e.g. sensitivity-based dimension activation, fitted anisotropy → a-priori
     growth, look-ahead).
  3. Incremental data structures vs. rebuild per step, with measured costs: CT coefficients (only
     ℓ − z, z ∈ {0,1}^d change; `computeCTCoeffs` = 64–71 % of mivec generation, d10 4.8 ms at
     16 t), closure (adding admissible MIs keeps the set closed), `SparseGrid` / `NodeTable` growth
     (WP-18 note: `setStorage` replaces everything, views hold raw row pointers), DSG rebuild per
     MI set (`prepare` b1 d20 114 ms at 1 t; immutable trie / index), zero-coefficient TGs (both
     instructions drop them, but Δ_ℓ indicators need Q_ℓ of the backward neighbours), reuse of
     per-TG operator results across steps, function values via `CachedSourceFunc` (bitwise
     user-domain keys, step-independent) or per-TG / per-point stores.
  4. API sketch (C++ + Python): driver class / generation instruction, pluggable indicator / work
     / buffering policies without hot-path virtual calls, per-step callbacks, results usable by all
     operators (SG and DSG), vector-valued (design T), caching (design W).
- **Evidence**: prototypes compared on test functions with known anisotropy / low effective
  dimension (Genz families with decaying coefficients, d = 2 … 100; the thesis UQ example):
  error vs. distinct evaluations and vs. wall time against the complete CT and a-priori
  anisotropic sets of equal budget; bookkeeping cost share for cheap / 1 µs / 1 ms functions.
- **Deliverable**: summary `summaries/WP-62-dimension-adaptive-exploration.md` + the plan
  `results/WP-62/plan.md` (decisions, recommended design, API, data-structure changes, WP split
  with scope / files / tests / benchmark cases / dependencies / risks, impact on the judged suite)
  → owner decides; the master turns the plan into implementation WPs. Progress log
  `results/WP-62/progress.md`, updated after every milestone (owner 2026-11-17), so partial
  results survive an interrupted session and a new session can resume from it.
- **Expected gain**: decision data (feature). Judged suite: unchanged unless prototypes stay.
- **Dependencies**: none in the code; runs on a clean tree (after WP-49 is committed). Earlier
  "refinement" notes: summaries WP-18 (+ `results/WP-18/design-and-obsolete-code.md`), WP-25,
  WP-26, WP-29a–c, WP-45, WP-47, WP-50, RP-3 / ANALYSIS.md (mivec generation split).
- **Status**: **accepted** (2026-11-17; commit pending). Result: plan `results/WP-62/plan.md`
  (design §3, decisions §5, WP split §6 → WP-63 … WP-72), literature, prototypes in
  `results/WP-62/proto/` (kept as evidence, untracked binaries). Headline: Gerstner–Griebel with
  profit 8.5–42x fewer evaluations than the complete CT at d = 10; d = 100 level-2 CT 80 001 points
  error 4.0e-3 vs. adaptive 7.5e-8 with 2e5; lazy selection 0.19–0.84x of GG's evaluations but
  blind to hidden interactions; incremental bookkeeping 10.5–47.5 ns per evaluation (d 10–100) vs.
  rebuild 73.7 ms per step at d = 100; standard CC growth 5–48x lower error at d = 100.
- **Decisions D1–D9** (plan §5): recorded as the session's recommendations, **open — the owner
  decides later** (2026-11-17): D1 GG (verified) default, lazy + exploration share 0.1 as option ·
  D2 profit |Δ| / work, safeguard w option (default 1) · D3 index value store for nested nodes,
  switchable off · D4 separate driver + owning instruction (no growable `SparseGrid`) · D5 θ = 0.5,
  maxBulk = 4 × threads · D6 dimension buffering option, off by default · D7 standard CC growth +
  generic nestedness as the first prerequisite WP · D8 tolerance = raw estimate η ≤ tol (relative to
  the first increment per output; factor documented) · D9 interpolation indicator: surplus / work
  (nested), indicator points (non-nested), quadrature indicator selectable.
- **Placement** (owner 2026-11-17): WP-63 … WP-72 are **not ranked** yet; the owner says when they
  fit. Library gaps found (no WP yet unless covered): cheb1 has no quadrature rule (documented
  only); offset 0 makes the coarsest grid 3^d points; 16 threads slower than 1 for cheap
  integrands in short regions (→ WP-48 / driver's work gate).

## WP-63 … WP-72 — Dimension-adaptive CT: implementation (from WP-62; plan §6)
**Superseded by WP-102** (accepted 2026-12-01; `results/WP-102/plan.md` is the current plan, the text below is
history / evidence): **WP-63** stays as an optional, independent WP — count-based `isNested(n, m)` + index maps only
(benefit: DSG and `NewPointCount` for custom C++ growth); **no** built-in standard CC growth (D7); the growth-function
doc fix moved to hygiene R. **WP-64** → WP-105 (R2), **WP-65** → WP-106 (R3), **WP-66** → WP-108 (R5, vector part only;
non-nested part obsolete: no result store, one inclusion–exclusion path for all families), **WP-67** → WP-110 (R7),
**WP-68** → WP-107 (R4); **WP-71** dropped (no value store); **WP-69 / 70 / 72** future, unplanned (lazy selection +
exploration share, dimension buffering, resume / persistence). The value / result store, owning-instruction hand-over,
`AdaptiveCombination` API and `perf_adaptive.cpp` name are superseded (engine + indicator; benchmark
`perf_dimension_adaptive_refinement.cpp`). The "From WP-NN" notes below stay valid as context.
- **From WP-91** (2026-11-29, for WP-63 / A1): keys are counts, lines never move, `NodeStorage` batches are
  incremental. Still level-based / doubling-only: `NodeFamily::isNested(Lvl2GPCntFunc)` (throws for unknown
  growths although the count-based delta generators handle any (m + 1) | (n + 1) for equi / CC) and
  `getNodeIdxMap*` → a count-based `isNested(n, m)` would make them consistent.
Common to all: **needs decision** (D1–D9 open) and **not ranked** (owner places them). Feature WPs:
tests first, an example, feature benchmarks in a new **unprotected** `perf_adaptive.cpp`; the
judged suite stays neutral (refcheck + `ab e2e` only where judged code is touched: WP-63). The
prompt points the session to `results/WP-62/plan.md` §3 (design, API sketch, data structures,
required changes) and to the prototypes in `results/WP-62/proto/` (reference, not to be copied
blindly). Suggested order (plan): 63 → 64 → 65 → 68 (first usable release, C++ + Python) → 66 → 67
→ 69 → 70 → 71 / 72. Related: WP-48 (share the work-gate threshold logic with the driver's
work-gated regions), WP-09 (A5's surplus has the same kernel shape; if WP-09 lands first, A5 uses
it), WP-34 (driver evaluates Python callables serially), WP-42 (index store makes the cache
unnecessary inside the driver), WP-31 not needed. CLAUDE.md §6 "Not implemented: dimension-adaptive
refinement" and module-reference "Known limitations" are updated by WP-65 / WP-68.
**From WP-90** (accepted 2026-11-28): nodes come from the `NodeStorage` (WP-91 / 92 / 93; lines never
move, level-free keys `(NodeFamily*, nInner, nInnerCoarser, interval)`) → WP-63 (A1) builds on WP-91's
count-based delta API `genDeltaNodes*(nInner, nInnerCoarser, …)`; growing grids add lines instead of
growing tables (the PLAN-header note on growing `NodeTable`s is obsolete). Judged refinement cases and
the per-sample `NodeStorage` reset of the e2e harness follow in **WP-95** (owner 2026-11-28).

| WP | Plan | Scope | Files | Tests | Benchmarks | Depends on | Decisions | Risk |
|---|---|---|---|---|---|---|---|---|
| WP-63 | A1 | Generic nestedness + standard CC growth 1, 3, 5, 9, …: `isNested` / level-to-level index maps from node lists instead of a known-function list (today throws "Unknown level-to-grid-point-count function"); new growth function (name open) incl. Python constant | `functions/level_to_grid_point_count_functions/*`, `node_families/**`, `grids/sparse_grid_core_attributes.cpp`, `tools/sparse_grid_generation/deltas_sparse_grid_generation.cpp`, `miscellaneous/data_contexts/deltas_sparse_grid_global_interpolation_index.cpp`, `Functions.i`, `tests/node_families/*` (WP-101) | DSG == SG for the new growth; unchanged structure hashes for doubling / linear | refcheck + `ab e2e '^(quad\|interp\|interplin)/dsg/'` neutral; micro `gen` | – | D7 (public API addition) | low; touches DSG generation |
| WP-64 | A2 | Core structures: sparse index set + hash, incremental CT coefficients, hierarchical 1D rule table (lazily extended), value / result store | `miscellaneous/adaptive/*`, `tools/adaptive/*` | coefficients == `computeCTCoeffs` on random admissible sequences (d 1 … 50); new nodes == `genDeltaNodes`; store layout == DSG delta grids; offsets 0 / 1; non-unit domains (`mapToDomain` bitwise) | `micro/adaptive/{insert,neighbours,coeffs,delta}` vs. rebuild numbers (plan §2.3) | 63 | D3, D4 | medium (kernel of everything) |
| WP-65 | A3 | Quadrature driver, scalar: GG selection, profit, bulk marking, budgets / tolerance, statistics, `step` / `refine`, owning generation instruction, work-gated OpenMP | `operators/adaptive/*` (public), new class in `sparse_grid_generation_instructions/`, umbrella header | estimate == `quadrature` on the handed-over SG / DSG; evaluations == DSG points; budget never overshot; d = 1; isotropic == complete CT sets; thread-count-independent set | `perf_adaptive`: Genz d 10 / 50 / 100, N(ε) and wall time at 1 / 16 t, cheap / 1 µs | 64, WP-85 (WP-101) | D1, D2, D4, D5, D8 | medium |
| WP-66 | A4 | Non-nested nodes (result store) + vector values (kernels templated over scalar / vector values; output norms) | WP-64 / 65 files | equidistant linear growth; vector output k == scalar run k; norms | `perf_adaptive` vector + non-nested | 65 | D3 | low–medium |
| WP-67 | A5 | Interpolation target: surplus indicator on new points (`InterpolationMethod::basisValues`), indicator points for non-nested nodes (cheb1) | `tools/adaptive/*`, driver | surplus == difference of library interpolants; validation-point errors vs. the NumPy model | error vs. points at fixed-seed validation points | 65 (66 for cheb1), WP-94 recommended (WP-101) | D9 | medium (surplus cost) |
| WP-68 | A6 | Python bindings + docs: `AdaptiveConfig`, `AdaptiveCombination` (`step`, `refine`, statistics, `genInstr`), example, `python-bindings.md`, `module-reference.md`, CLAUDE.md | `combigrid.i` (+ new `.i`), examples | as WP-50 (results == C++, exceptions, cached functions 0 extra calls) | evaluation counts with Python callables | 65 (66, 67 as available) | as WP-65 | low |
| WP-69 | B1 | Predicted (lazy) selection: prediction, exploration share, surprise diagnostics, allocation-free bookkeeping | driver | product functions exact; `inter` found with the share; share = 1 ⇒ verified behaviour | N(ε) ratios (plan §2.1) as regression numbers | 65 | D1 (only if lazy is an option) | medium |
| WP-70 | B2 | Dimension buffering (explored / activated dimensions) | driver | SGMK order on a reference case; d = 1000 smoke test | small-budget errors (plan §2.2) | 65 | D6 (only if option) | low |
| WP-71 | C1 | Operators on stored values (optional): DSG operators reading the driver's value blocks instead of calling f | DSG operator overloads | results == operators with a cached function | interpolation at many points without function calls | 65, WP-49, WP-74 (WP-101) | D3, D4 (API) | medium |
| WP-72 | C2 | Resume / persistence (optional): serialize the adaptive state, continue a run | `miscellaneous/adaptive/*` | round trip | – | 65 | D4 | low |

**From WP-49** (accepted 2026-11-17): the DSG lin-interp index now has fibers for any downwards-closed
set (O(d² · |closure|)); the transposed fiber transform would give I_ℓ f(x) for every closure MI in
O(d · slots) (helpful for A5 / C1); blocking: the index is immutable → invalidation / rebuild on growth.

**From WP-76** (2026-11-17): add `expensive/adapt/...` feature cases with the same integrands
(`perf::expensive<F, N, SHAPE>`, c1us / c100us, `-ramp`) and count evaluations per thread
(`results/WP-76/plan.md` §4) — in `perf_adaptive.cpp` (unprotected) unless the owner moves them into
the judged suite.

**From WP-83** (2026-11-22): 1D rules are per (n, includeBoundary) and stateless, weight rows per
(dim, level) independent → step-by-step refinement only adds rows; a loop that rebuilds the
`QuadWeightTable` recomputes every row (cheap except cheb1 / CC rows at levels ≥ 15). Equi / CC rules
below an offset ≥ 2 → WP-84 (relevant for refinement with offsets).

**From WP-77** (2026-11-25): the TG processing order is per grid (`getTGProcessingOrder()`, O(nTG) counting
sort in `computeMetaValues`) → a refined grid built anew from `MIVecSGGenInstr` recomputes it; an
in-place-growing grid would need an incremental merge into the size-class buckets (the floor total/4096
shifts slowly with the total).

**From WP-88** (accepted 2026-11-28): node families are now `NodeFamily` in `node_families/` (WP-63's
`functions/node_generation_functions/**` → `node_families/**`); the unused name-hash ids are removed, so a
family's identity is its singleton pointer (stable within a process). A persistent resume (C2 / WP-72,
D4) that serializes the setup needs a stable family name → a `name()` / enum would be cleaner than the
removed hashes (decide with D4). `NodeFamily` is copyable now that `const id_` is gone (→ hygiene
backlog N).

**From WP-89** (accepted 2026-11-28): grids store only `SGCoreAttributes` (`getCoreAttributes()`) and do
not depend on the instruction or its `LvlMIVec` after construction → a driver may grow / mutate its
`LvlMIVec` between steps without invalidating earlier grids, and can rebuild an instruction from a grid
via `static_cast<SGCoreAttributes&>(instr) = grid.getCoreAttributes()` (tested). `MIVecSGGenInstr` still
references the vector (WP-65's owning instruction stays relevant). Instructions compare with `==`
(`MIVecSGGenInstr`: downwards closures, may generate two closures — not O(1) per step). Grids still
regenerate everything per step (WP-63 … 72 scope).

**From WP-92** (accepted 2026-11-29): grids hold `misc::SGNodes` — slots per (dim, level) with
`firstSlotOfDim`, lines from the `NodeStorage` (count-based, level-free keys; lines never move). Growing a
dimension adds lines, but the slot array is re-laid out (views of the old layout dangle) → rebuild `SGNodes`
per step from one `getLines` batch (cheap; found lines are re-used) rather than patching it in place. No
blocking choice found.

**From WP-101** (accepted 2026-11-30; `results/WP-62/plan.md` now carries dated notes `> **Update (WP-101,
2026-11-30)**` — prompts point sessions to them; prototypes in `proto/` no longer build: WP-88 names + removed
`getQuadRule(n)`, fix = renames + `getQuadRule(n, boundary)`): no plan recommendation flips. Table changes beyond the
edited cells: **WP-63** + count-based `isNested(n, m)` / index maps on WP-91's rules, offset semantics of the new growth
(D7), the growth-function doc fix, `isNested` / `getNodeIdxMap*` docs, test of the boundary-only delta level (n, n) in a
DSG; **WP-64** nodes from `NodeStorage` lines, tests via `genDeltaNodes*(n, m, …)`; dependency on 63 weak (doubling
works today) → may run in parallel; directory / type names must not clash with adaptive caching (owner decision);
**WP-65** + owning instruction with `operator==` and all four `gen*`, own work-gate constant (WP-48's gate was refuted,
nothing to share), WP-77 largest-first batch order, compensated index-addressed combination (WP-61 / 48), capture-and-
rethrow (WP-85), `NodeStorage&` / `SGCoreAttributes` setup; tests + bitwise estimate at 1 / 2 / 3 / 16 t, `textbookQuadrature`
oracle; benchmarks + `expensive/adapt/...` (WP-76); **WP-66** + cheb1 quadrature cases (WP-83); **WP-67** `textbookInterpolate`
as oracle, WP-09 optional; **WP-68** + SWIG forwarder for the `unique_ptr` `genInstr()`, a fresh Python check script,
refinement remarks in `module-reference.md`; **WP-72** + stable names for node families and growth functions. Obsolete:
plan §3.4 cheb1-quadrature row (WP-83), sharing WP-48's gate, WP-18's growable `NodeTable`. Prerequisites: WP-85 before
65, WP-94 before 67, WP-84 only for offsets ≥ 2, hygiene O before 65 (driver copies `SGCoreAttributes`), WP-100 before
WP-63's DSG neutrality A/B (else read ±3 % on `quad/dsg/` as placement), WP-95 after 65 / 68. New owner sub-decisions:
D4 (setup type `SGCoreAttributes` vs. `SGGenInstr`, `NodeStorage` parameter, Python return type of `genInstr()`), D7
(standard CC growth counts inner nodes → meaningful only with offset 1: document, or define growth by total counts),
D8 (bitwise thread-count-independent η / stopping required?), naming ("adaptive" taken by the cache) before WP-64.

**Status** (WP-102, 2026-12-01): WP-63 ready (optional, independent; unranked) · WP-64 … 68 dropped (superseded by
WP-105 … 110) · WP-71 dropped · WP-69 / 70 / 72 future, unplanned.
- **From WP-138** (accepted 2026-12-20): **WP-63 dropped**, absorbed by WP-139c (nestedness from node positions, works for any nested growth; the growth
  1, 3, 5, 9 = a small custom `GrowthFunctionBase` class).

## WP-73 — Cross-call operator data cache: user control + per-operator flags (owner 2026-11-17; feature / API)
- **Source**: owner 2026-11-17 (question on cross-call weight tables). The owner's rule: data is stored
  across calls only where that gives a significant gain; the concern is **transparency to the user
  and consistency across operators**. Today (summaries WP-05 / 45 / 47 / 56): only the DSG
  interpolation operators keep per-grid data (`misc::DSGLinInterpIndex`, `misc::DSGGlobalInterpIndex`;
  built lazily on the first call in the DSG's generic `misc::OperatorDataCache`
  (`miscellaneous/operator_data_cache/`, one object per type, thread-safe; already a member of
  `SparseGridBase`: `mutable operatorData` + `getOperatorData()` in `grids/sparse_grid_base.hpp`,
  so `SparseGrid` has one too, unused; SWIG `%ignore`s `DeltasSparseGrid::getOperatorData` —
  check whether that line is still needed / complete), freed with the grid). Every other
  operator rebuilds its query-independent data per call (`misc::QuadWeightTable` lives for one
  `quadrature()` call; DSG `comp1DWeights` per call; SG `interpolate` barycentric weights per TG and
  dimension). Not visible to the user: retained memory (d2 L16 lin-interp index ≈ 2 MiB), slower
  first call, SG vs. DSG difference, no way to free it.
- **Scope (owner's decision 2026-11-17, quoted)**:
  1. "Adds an operation to `SparseGridBase` that allows the user to clear the `OperatorDataCache`."
     → the cache is already in `SparseGridBase` (owner 2026-11-17); add the public operations there.
  2. "Add an operation to view the content of the `OperatorDataCache` read-only."
  3. "Add flag(s) for the usage of the operator data cache with default values for each operator
     that control how operators use the operator data cache. The exact options for the flags
     depend on the operator. The most basic one would be a bool `use_cross_call_operator_data_cache`
     (set: read existing data if present and write afterwards if not present; not set: neither).
     The goal of the cross-call operator data cache is to allow operators to store generated data
     that are re-usable across operator calls. Re-usable under which conditions is up to each
     operator and its flags, but in all cases at least the sparse grid is the same. The default
     values for the flags are also up to the operations."
- **Work**:
  - **Inventory** (first): per operator × grid type (`quadrature`, `interpolate`, `interpolateLinear`
    on `SparseGrid` / `DeltasSparseGrid`, scalar + vector overloads) the query-independent data it
    builds, its build cost vs. one call's cost, its memory, and the conditions under which it is
    reusable (grid only? also interpolation method / quadrature rule / m?). Measure with a new
    unprotected micro "repeated calls on one grid, flag on / off" at representative sizes (at least
    `quad/sg/cc-uq/b0/d2/L20`-like, a high-d `quad/sg` and `quad/dsg` case, `interplin/dsg` d2 / d10,
    `interp/dsg` cc d7 / equi d3, `interp/sg` cheb1 / equi).
  - **Cache**: the existing `SparseGridBase::operatorData`; entries keyed by type **and** the operator's reuse conditions
    (today one object per type); each entry reports a description and its memory. Operators use
    it only through the flags.
  - **Clear**: public `SparseGridBase` method (name in-session, e.g. `clearOperatorDataCache()`).
    Its guarantees under concurrency follow the mechanism chosen below.
  - **Concurrency (open point, owner 2026-11-17)**: work out how the cache is protected against
    concurrent writes (two operators building / inserting entries, insert vs. clear, view vs.
    insert / clear, an operator still using an entry another thread clears). Owner: best is a
    mechanism that allows **no inconsistencies**, but it may cost performance; simply assuming a
    **single caller at all times** is weaker but also worth considering. Compare at least:
    (a) fully safe: e.g. build-once per key (lock / `call_once`), entries handed out as
    `shared_ptr` (clear drops only the cache's reference), lookups via a reader-writer lock or an
    atomically swapped immutable snapshot; (b) single caller: no synchronization, documented
    precondition, debug-build detection (e.g. an atomic in-use counter + `assert`); (c) in between,
    e.g. concurrent operator calls safe (as today), clear / view require no concurrent operator
    calls (documented + debug assert). Today concurrent first calls of the DSG interpolation
    operators share one index (tested; WP-47 lookup = one lock + scan, tens of ns per call):
    (b) drops that guarantee → a behavior change; recommend it only with numbers. Measure the
    per-call overhead of each variant on calls where it can matter (single-point
    `interpolateLinear` / `interpolate` on DSG d2 and d10, flag on, 1 thread and 16 threads calling
    concurrently; plus the judged cases), test the chosen variant (concurrent first calls, calls +
    clear + view under ASan; TSan if feasible under `MemoryMax`), and present the options with
    numbers in the summary; the owner decides there.
  - **View**: read-only, public, no internal types exposed (index / table types stay internal and
    unbound): e.g. a list of entry descriptors {operator, description / key, bytes} plus total
    bytes. Same in Python.
  - **Flags**: one options parameter per operator (e.g. an options struct with default member
    initializers as the last, defaulted argument; mechanism in-session, uniform across operators);
    name `useCrossCallOperatorDataCache` (owner 2026-11-17; C++ and Python); operator-specific extra options where the inventory finds them useful.
    Operators without reusable data: document that (and whether they still take the options for
    uniformity — propose).
  - **Defaults** (session proposes from the inventory, owner confirms in the summary; master's
    guidance from the owner's rule): on only where reuse saves significantly per call and memory is
    modest — expected: DSG `interpolate` / `interpolateLinear` on (= today's behavior), quadrature
    weight tables off (= today's behavior). Flag off on the DSG interpolation operators = index
    built per call and dropped.
  - **Docs**: Doxygen of every operator (`@note`: what is stored, when reused, memory order,
    default), the cache methods, `module-reference.md`, CLAUDE.md §2 / §6, `python-bindings.md`.
  - **Python**: clear / view in `COMBIGRID_SPARSE_GRID_BASE_METHODS`, options bound with the same
    defaults; rebuild `SG_PYTHON=1`, examples + `python_checks.py`.
- **Semantics to settle and test**: copies / `clone()` of a grid (recommend: empty cache — derived
  data), `operator==` ignores the cache, a throwing build stores nothing (as today), concurrent first
  calls per the chosen concurrency mechanism (today: they share one entry), vector and scalar overloads share entries where the data does
  not depend on m.
- **Expected gain**: judged suite neutral (defaults = today's behavior; SG operators with the flag
  off must not touch the cache: no lock on their path). Gains only for repeated calls with the flag
  on (sized by the inventory, e.g. CC weight table at cc d2 L20 per call).
- **Risk**: medium (public API of all operators + Python; concurrency of clear). Results must stay
  **bitwise** equal for flag on / off and first / later calls (same computations).
- **Tests**: new suite for the cache (clear → rebuild; view after calls / after clear; flag off →
  no entry created and none read (e.g. a build-count hook); results bitwise flag on / off; concurrent
  calls + clear (ASan; TSan if feasible under `MemoryMax`); copy semantics; Python tests); existing
  `dsg_linear_interpolation/*`, DSG global-interpolation tests, `operator_data_cache/*`,
  quadrature / interpolation pinning.
- **Benchmarks**: new micro cases (repeated calls, flag on / off; unprotected file); refcheck =
  before; `ab e2e` full suite neutral (memory reported).
- **Dependencies**: after **WP-49** (accepted 2026-11-17: the lin-interp index now holds fibers + leaf
  coefficients; per-call data split into `misc::DSGLinInterpContext` (read-only) and
  `misc::DSGLinInterpSlotScratch`; same files). Related: WP-60 (DSG quadrature
  weight rows → its shared table becomes that operator's cacheable entry; may follow WP-73), WP-07
  (cacheable barycentric weights for `interpolate` — the inventory decides whether WP-07 merges in),
  WP-09 (a multi-point API would amortize per-call data within one call), WP-63 … 72 (adaptive:
  growing MI sets need invalidation / new grids; the cache is keyed to an immutable grid — note
  helpful / blocking choices). Dimension-adaptive and Python-venv notes apply.
- **Functional change**: agreed (owner 2026-11-17, scope above). Anything beyond (other public API
  changes, changed default behavior of an operator, results not bitwise) → BLOCKED with options.
- **Status**: accepted (2026-11-18; summary `summaries/WP-73-operator-data-cache-control.md`).
  Owner's decisions: API as built; concurrency variant **(a)** (mutex + scan + `shared_ptr`, build-once
  per key; (a-rw) `shared_mutex` only if call rates ever matter); defaults: SG quadrature off, DSG
  interpolations on, **DSG quadrature on** (differs from the built default → WP-82); the DSG
  `interpolateLinear` orphaned-`omp for` bug fix (serial path inside a caller's parallel region).
  Result: suite 0.999x, `expensive/` 1.001x, memory 1.005 (0 flags), `interplin/dsg` d2 1.022x.

## WP-37 — pysgpp `DataVector`: iteration / bounds-checked indexing (from WP-29d; needs decision)
- **Source**: WP-29d summary (follow-ups).
- **Finding**: in Python, base's `DataVector` has an unchecked `__getitem__` and no `__iter__`, so
  `list(dv)`, `sum(dv)` and `for x in dv` read past the end and segfault (hit twice in WP-29d;
  documented in python-bindings.md and the vector example). Every vector operator now returns a
  `DataVector` to Python, so users hit it more often.
- **Scope**: `__iter__` (and/or `IndexError` from `__getitem__`, `__len__` check) in base's
  `DataVector.i`; check `DataMatrix` and other base containers for the same pattern; Python tests;
  revert the workaround notes in python-bindings.md / the example.
- **Expected gain**: e2e nil (Python usability / safety). **Risk**: low; base module (other
  modules' Python code may rely on the current behavior — check `SG_ALL=1` Python tests).
- **From WP-88** (2026-11-28): hit again (`list(DataVector)` → debug assertion in `__getitem__`).
- **Functional change**: yes (base's Python API) → **needs decision** (owner: do it, scope base vs.
  combigrid-only docs, placement). **Dependencies**: none.

## WP-38 — Code hygiene: copyright-banner check + combigrid leftovers (from WP-29d)
- **Source**: WP-29d summary (follow-ups).
- **Finding**: `tools/check_copyright_banners.py` evaluates `processFilePy(path) or
  processFile(path)`; `processFilePy` returns `True` for non-`.py` files, so C++ banners are never
  checked (only cpplint `legal/copyright` when a `.lint` target is stale). CLAUDE.md §5 claims the
  build fails otherwise (owner file). Leftovers: `TODO: Document` blocks in
  `tools/operators/quadrature/{quadrature_tools,deltas_sparse_grid_quadrature_tools}.hpp`,
  `// TODO: Delete` at `quadrature_tools.cpp:112`, missing banner on
  `tools/operators/global_interpolation/interpolation_methods/default_methods/barycentric_formula.{hpp,cpp}`,
  `-Wunused-variable` `sum` in `grids/tensor_grid.cpp:34`. **From WP-40**: commented-out
  `SourceFuncHook` lines in `functions/source_functions/source_function.cpp` (owner's code: remove
  only if dead); cpplint backlog of 1289 pre-existing messages in combigrid (mostly
  `build/include_order` of `<sgpp/...>`, missing banners in the node getters) — fix the banners;
  for the include-order class report the count and options (fix / filter in the cpplint config) to
  the owner. **From WP-08**: public `operators/linear_interpolation/linear_interpolation.hpp`
  includes the internal `linear_interpolation_scratch.hpp` (and thereby `constants.hpp`) without
  using it → drop the include (check the Python build).
  **From WP-50** (owner 2026-11-12: agreed C++ API change): make the converting constructors
  `SparseGrid(const SGGenInstr&)` and `DeltasSparseGrid(const SGGenInstr&)` `explicit` (fix
  implicit-conversion call sites in combigrid sources, tests, examples, benchmarks — protected
  benchmarks only if they compile unchanged, else BLOCKED; check the Python build: SWIG
  constructors are unaffected); cpplint false positive on the structured binding in
  `grids/deltas_sparse_grid.cpp:28` (suppress with `// NOLINT(...)` or config); `perf/README.md`
  pitfall: reading a snapshot's files (`cmp`, `objcopy`) before `ab e2e` raises that side's peak
  RSS by ≈ 0.8 MiB (fault-around of page-cached pages) → evict with `posix_fadvise(DONTNEED)` or
  compare `.text` afterwards (README only if not protected).
  **From WP-06**: stale cpplint warnings in `tools/operators/quadrature/quadrature_tools.{hpp,cpp}`
  (TODO without username, missing final newline) — **done in WP-52** (also `TODO: Delete` assert
  removed, banner + `@file` of `tools/sparse_grid_generation/deltas_sparse_grid_generation.{hpp,cpp}`).
- **Scope**: fix the checker's logic; run it over the repo; fix combigrid files. If the fixed
  checker fails files of other modules (the build would fail for everyone), do not change those
  modules: BLOCKED with options (fix all / restrict to combigrid / leave the checker). Leftovers:
  documentation and banner fixes; the `TODO: Delete` only if the code is dead.
- **Expected gain**: e2e nil; `.text` should stay byte-identical (check as WP-29d did; then a
  filtered A/A suffices). **Risk**: low. **Functional change**: none intended (build tooling
  behavior → BLOCKED if it affects other modules). **Dependencies**: none.
- **Status**: dropped (owner 2026-11-15): all items moved to the code-hygiene backlog (end of file).

## WP-12 — Toolchain re-measurement after WP-02/WP-03 (optional)
- **Source**: WP-11 summary: the Clang vs. GCC picture may change once WP-02 (DSG sub-tries, where
  Clang is slower) and WP-03 (MI closure, where Clang is 1.4–1.9x faster) changed the code.
- **Content**: `toolchain.py` build + snapshot of `gcc` (judged, incl. nosi) and `clang-thin`,
  refcheck, full e2e and micro A/B; no build-time measurements.
- **Status**: dropped (owner 2026-10-29, after WP-03): WP-03 replaced the closure algorithm where
  Clang led (1.4–1.9x; closure now ≤ 7.5 ms), Clang was slower on quadrature (0.96–0.98x), so a
  rerun would most likely confirm GCC. Revive only after large code changes.

## D-1 — Multi-point interpolation API (needs decision)
- **Idea**: `interpolate` / `interpolateLinear` evaluate the source function at all grid points
  of all tensor grids **for every query point** (64 points → 64x the evaluations). A batched
  overload (points → values) or a surrogate object that stores the function values per tensor
  grid evaluates each grid point once and interpolates all points from the stored values.
- **Expected gain**: interp/interplin e2e cases are dominated by integrand evaluations (52–57 %
  `cos` + integrand): ~#points-fold fewer evaluations, i.e. most of the 11.6 s of these groups; far more
  for real (expensive) source functions.
- **Interface**: new public API (and Python bindings); existing functions unchanged. Owner decides.
- **Decision (2026-10-24)**: approved as work package WP-09; adoption of the API is decided after
  its results.

## D-2 — `-fno-semantic-interposition` / visibility (needs decision)
- SG++ compiles with `-fPIC` without `-fno-semantic-interposition`: exported functions are never
  inlined, not even within their own translation unit (PLT calls of hot helpers such as
  `getWeightForGP`, `denormalizeDataVector`, `getGridPoint`). The flag (combigrid only, or all
  modules) would let GCC inline them. Re-measure after WP-01/WP-06/WP-08 (they remove the hottest
  PLT calls structurally).
- Effects explained to the owner 2026-10-24 (inlining/IPA/direct calls of exported functions in
  their own library, also across TUs with LTO; only breaks deliberate symbol interposition,
  e.g. LD_PRELOAD of an SG++ symbol; no API/ABI change; possible round-off changes from FMA
  contraction across former call boundaries). Still open; proposed: measurement-only WP after
  WP-01.
- Owner asked (2026-10-24) whether `-fPIC` itself can go. Facts given: `-fPIC` is added for every
  object on non-Windows platforms (`site_scons/SGppConfigure.py:107`, also with
  `BUILD_STATICLIB=1`); shared libraries and the Python module `_pysgpp_swig.so` require PIC;
  the PIC addressing itself is nearly free on x86-64, the cost is GCC's interposition rule.
  Variants for the measurement WP: `-fno-semantic-interposition` (compile time: inlining + direct
  calls), `-Wl,-Bsymbolic-functions` (link time: direct calls only), both; dropping `-fPIC` for
  static C++-only builds (GCC 15.2 here defaults to PIE) only as a reference point, since it
  changes the build model.
- WP-01 findings: on the SG quadrature path only `SourceFunc::evaluate@plt` is left per point
  (1.0–1.5 % of cycles; the `evaluate` wrapper 2–3 % more could be inlined) → ≲ 4 % there; per
  tensor grid `getWeights` and the trivial `TensorGrid` getters (out-of-line in tensor_grid.cpp).
- Owner 2026-10-25: measure in WP-11 together with Clang (ThinLTO and full LTO).
- **Decision (2026-10-25, after WP-11)**: first "judged configuration only", then switched by the
  owner to site_scons: `-fno-semantic-interposition` in `configureGNUCompiler` when `OPT=1`, not on
  win32/cygwin, all modules → WP-13. compileNormal.sh/perf.py unchanged, no baseline
  re-recording. `-fno-plt`/`-Bsymbolic-functions` not adopted (no gain).

## D-3 — Armadillo/OpenBLAS thread pool (needs decision, low)
- With `USE_ARMADILLO=1`, `libsgppbase.so` links Armadillo → OpenBLAS, whose thread pool spins at
  process start (5–18 % of the samples of cold single-pipeline runs). No measurable effect on warm
  runs. Options: not linking Armadillo when Eigen provides the FFT, or nothing.
- **Decision (2026-10-24)**: "Sure" → WP-10 (do not link Armadillo when Eigen provides the FFT).

## D-4 — Batched `SourceFunc` evaluation (needs decision → decided)
- **Idea** (RP-1): evaluate a row of points per call instead of one `std::function` dispatch per
  grid point; ≈ 1–1.5 s (4–9 % of the quad/sg and DSG kernels), enables vectorized integrands.
  Cost: public API + Python bindings.
- **Decision (2026-10-28)**: included as candidate WP-17; adoption decided after its results.

## D-5 — Shared 1D node arrays in `TensorGrid` (needs decision → decided; memory)
- **Idea** (RP-1): one node array per (dimension, level) instead of per-tensor-grid copies;
  −64 MiB (dsg b1 d20), −101 MiB (sg d2/L20), −17 MiB (sg b1 d20); 230 k fewer allocations.
  Cost: public `TensorGrid` storage.
- **Decision (2026-10-28)**: included as candidate WP-18; adoption decided after its results.

## WP-76 — Judged suite: cases with expensive source functions (owner 2026-11-17; benchmark extension)
- **Source**: owner 2026-11-17: "extend the judged suite by cases that use expensive source
  functions. Currently, the judged suite only contains cheap source functions. The session should
  come up with a plan for an extension, propose it to me with open decisions and then implement
  them afterwards." Runs before the next regular WP (WP-73).
- **Situation**: the e2e / reference suites (`perf_e2e.cpp`, `perf_problems.hpp`, `perf_reference.cpp`,
  `reference/`, `baseline/`, `perf.py`; all protected) use plain `SourceFunc` with cheap integrands
  (≈ 10–100 ns; `exp` / `cos` products), so they judge operator overhead. Real users of the CT often
  have expensive functions (µs … ms per point: ODE / PDE solves, simulations, Python callables);
  there the evaluation count, its parallel load balance (evaluations inside the operators' OpenMP
  loops, possibly with non-uniform cost), deduplication (DSG evaluates every point once; SG
  re-evaluates shared points) and caching (`CachedSourceFunc`, pays only ≳ 0.3 µs per point; disk
  tier ≳ 1–5 µs) dominate — none of this is judged today.
- **Phase 1 — plan (no protected-file edits)**: inventory of the current suite (cases, integrand
  costs measured per evaluation, time shares); design of the extension: cost levels (e.g. 1 µs, 10 µs,
  100 µs per evaluation), how cost is produced (deterministic work with known cost and exact
  reference values vs. timed spinning; reproducibility at boost off; thread scaling), uniform vs.
  non-uniform cost over the domain, which operators × grid types × d / L (high d first) and plain /
  cached / vector-valued variants, evaluation counts and total runtime per case (suite pass today ≈
  40 s, full A/B 18–23 min — budget), reference values and tolerances, case naming / grouping. Prototype
  the integrands in an unprotected file (micro or scratch build) to size them.
- **Open decisions to present** (at least; owner answers in-session, before phase 2): (D1) cost levels
  and cost model; (D2) case list and added runtime per pass; (D3) how the new cases enter the ranking
  (absolute time saved would let them dominate → separate group / weighting / reported separately);
  (D4) baseline values: none (reported absolutely, as `interp(lin)/dsg`) vs. measuring the new cases at
  the baseline commit fed2cdb4e (baseline file is protected; "never re-recorded" → only additive, owner);
  (D5) caching / vector / Python variants in or out of the judged suite (today: plain `SourceFunc`
  only, "judged numbers measure the operators only"); (D6) implementation route for protected files.
- **Phase 2 — implementation** of the agreed plan: unprotected parts directly; protected parts
  (`perf_problems.hpp`, `perf_e2e.cpp`, `perf_reference.cpp`, `reference/` incl. tolerances, `perf.py`)
  as a patch in the WP-45 / WP-47 format (`results/WP-76/judged-cases.{md,patch}`); the owner applies
  it and runs `perf.py protect --authorized-by-owner`; the session then verifies (`verify`, new
  reference values, `refcheck` 1 / 16 t, `run e2e` of the new cases, timing / variance check of each
  new case (≥ 8 rounds, CI), A/A of the full suite against the pre-patch suite for the old cases:
  benchmark-binary placement caveat ±2–6 % on `exp` cases, RP-4).
- **Deliverables**: plan (`results/WP-76/plan.md`), the decisions as answered, patch + its doc,
  measurements of the new cases (absolute; per-evaluation cost check), README "judged suite" section
  update proposal (protected? → in the patch), summary.
- **Risk**: suite runtime / noise (expensive cases at 16 t: scheduling noise, boost); case costs must
  not drift with compiler changes (deterministic work, `noinline`, no constant folding); exact
  references for expensive integrands.
- **Notes**: dimension-adaptive refinement (WP-62 plan; expensive functions are its main motivation)
  → design the cases so adaptive operators can be added later. RP-6 profiles the extended suite.
- **Functional change**: none to the library. Judged-suite change agreed by the owner (2026-11-17)
  within the decisions taken in-session. **Dependencies**: WP-49 committed. **Status**: accepted
  (2026-11-17; commit pending).
- **Result** (summary `summaries/WP-76-expensive-source-function-cases.md`): decisions D1 FMA-chain cost
  (`burnChain`, `COST_{1,100}US_ITERATIONS` 490 / 49 000) c1us + c100us, uniform + `ramp` (factor
  0.1–2.8 over x₀) on 3 cases; D2 full list; D3 group `expensive/` with its own sum line, **ranking
  unchanged**; D4 no baseline values, history baseline / RP-1…5 / HEAD (`results/WP-76/history/`);
  D5 plain judged + `-cached` (unranked) cases + vector micro extras; D6 in `perf_e2e.cpp` /
  `perf_problems.hpp`. 25 cases on the unit cube, b1, `exp` (list `results/WP-76/judged-table.md`):
  SG / DSG pairs quad d10 L4 / d20 L3 / d15 L5, mivec d15 S6 / d20 S10, interp cc d10 L3 p8 / d10 L4
  p16, interplin equi d5 L5 p16 / d10 L4 p16. 17.77 s + cached 1.05 s per pass; 8-round A/A within
  noise; reference 132 → 146. Owner added `noise-expensive.json` to `baseline/noise_e2e.json`.
  Efficiencies (evaluations × 1 t cost / 16 / time): quad 0.99, interp 0.95–0.99, mivec SG 0.42 /
  DSG 0.62, interplin/dsg d5 0.48, c1us 0.65–0.88 → WP-77, WP-59, WP-74, WP-78. Owner 2026-11-17: SG
  operators keep the standard CT (duplicate evaluations intended) → no dedup WP.

## RP-6 — Re-profiling after WP-56 / WP-49 (+ WP-73)
- **Source**: rule 7: two accepted optimizations since RP-5 (WP-56: cc d2 L20 1.84x, memory 0.981;
  WP-49: `interplin/dsg` d ≥ 5 1.50–1.58x, a group ≥ 1.3x). Runs after WP-73 (owner 2026-11-17).
- **Content** (no source changes): `calibrate`; snapshots `baseline` (if missing: `--commit
  fed2cdb4e`) and `rp-6` (HEAD after the owner's WP-73 commit); `ab e2e baseline rp-6` (cumulative
  progress and peak memory; `interp/dsg`, `interplin/dsg` absolute) and per-group change since RP-5
  (snapshot `rp-5` = 3261399ec; benchmark-binary placement caveat if `perf_e2e.cpp` changed);
  `profile` of the top cases by absolute time (high d first, ≥ 1 per operator group); micro runs of
  the hot spots; section "Re-profiling RP-6" in ANALYSIS.md; re-ranked savings and new / changed WP
  proposals in the summary.
- **Questions**: (1) suite total and group sums; what dominates `quad/dsg` and `quad/sg` now.
  (2) `interp/sg` at high d / small TGs: share of the 1D basis values → gain of a per-call basis-value
  table shared across TGs (owner's question 2026-11-17; not planned yet; relation to WP-73 / WP-07).
  (3) `interplin/dsg` after WP-49: barrier / libgomp share at d5 / d8 (16 t), transform share → size
  WP-74; list hot loops with `char` / `uint8_t` stores (→ WP-75). (4) WP-73 / WP-82 judged-suite
  neutrality (flag defaults; DSG quadrature on) visible? Cross-call cache memory per DSG quad case. (5) Re-size WP-21, WP-59, WP-51, WP-44, WP-57 / 58 / 60, WP-48
  (interplin/sg d2 vs. DSG d2 0.114 vs. 0.158 s); any new lever ≥ ≈ 0.2 s.
- **Expensive group** (WP-76, owner D3 2026-11-17: own sum line, not in the ranking metric; no
  baseline values): (6) group sums at rp-6 (`expensive/` and `expensive/ cached`); profile the worst-
  balanced cases: mivec/sg c100us d20 S10 (efficiency 0.42; TG-size distribution per thread, WP-56
  `dynamic` shift: rp-5 → HEAD mivec/sg c100us +4.6 %, ramp +3.2 %, c1us −14 %), mivec/dsg (0.62),
  interplin/dsg d5 (0.48), interplin/sg `-ramp`; size WP-77 (also its share in the cheap suite),
  WP-59's interplin part, WP-74. Cross-snapshot ratios to rp-5 span the WP-76 `perf_e2e.cpp` edit →
  benchmark-binary placement caveat (WP-76 A/A of the old cases 1.008x, `exp` quad / mivec up to
  1.080).
- **Memory**: cumulative baseline → rp-6 per case; largest remaining peaks.
- **Dependencies**: WP-49, WP-73 and WP-82 accepted and committed. **Status**: accepted (2026-11-18;
  2.014x, memory 0.716; re-ranking: WP-77 extended to rank 1, WP-59 merged into it, WP-74 extended,
  WP-75 dropped, interp/sg basis-value table: no WP).

## WP-74 — DSG linear interpolation: fused evaluation + vectorized fiber transform (from WP-49)
- **Source**: WP-49 summary, profile shift / follow-ups.
- **Location**: `tools/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation_tools.cpp`
  (`transformFiber`, `transformDimension`, `evaluateChunks`, `sumChunks`).
- **Hypothesis**: (a) fuse the evaluation into the last dimension's transform (chunk = fiber of dim
  d − 1): one barrier and one pass less per call (d + 1 barriers today); (b) vectorize the push
  transform over the inner index for fibers with many sub-index bits (d ≥ 8; loop is
  instruction-bound, ≈ 50 instr. per level step).
- **Evidence** (WP-49): 16 t d5: transform 17 %, libgomp + OpenBLAS ≈ 40 % of the samples; 1 t d10
  integrand ≈ 77 %, transform 1.8 %; d5 1 t transform 15 %.
- **From WP-76**: `expensive/interplin/dsg` d5 efficiency 0.48 at c100us (evaluation pass load
  balance; c1us lower) → also check the evaluation distribution over chunks.
- **Expected gain**: small, ≤ 0.03–0.05 s on `^interplin/dsg/` (estimate; RP-6 sizes it).
- **Risk**: chunk order must stay fixed (bitwise thread-count independence, WP-49 test);
  evaluation set unchanged.
- **Dropped earlier** (WP-49): pull formulation; register accumulation of the bracketing ids.
- **From RP-6** (accepted 2026-11-18; `results/RP-6/chunk-balance.md`): 16 t d5 / d8 / d10: libgomp
  28.9 / 18.3 / 12.1 % (35 / 43 / 33 ms), `transformFiber` 20.1 / 9.3 / 5.8 % (24 / 22 / 16 ms),
  evaluation pass 7 / 14 / 16 ms; d2 serial. New third part: the evaluation pass hands out 16-leaf
  chunks (efficiency 0.865 / 0.901 / 0.913; 1-leaf chunks 0.97–0.99) → **chunks by reached slots /
  1–4 leaves** (fixed chunk order keeps results thread-count independent); `expensive/interplin/dsg`
  d5 has 16 chunks for 16 threads (model 0.489 = measured 0.49). Expected: fused last transform
  (−1 of d + 1 barriers ≈ 14 ms) + vectorized fiber transform (≈ −30 ms) + chunks (≈ −0.03 s) ≈
  **0.05–0.08 s** on the suite, `expensive/` d5 0.345 → ≈ 0.19 s.
- **From WP-90** (accepted 2026-11-28; owner: WP-91 → 92 → 93 before WP-74): runs **after WP-93**; the
  kernels may read the `NodeStorage` lines instead of copying the delta nodes (optional).
- **From WP-93** (accepted 2026-11-30): `TensorGrid` holds `NodeLine` handles (`getLines()`,
  `includesBoundaryInDim`); views carry a cold `const SGNodesHandler*` (40 B). Nothing blocks WP-74.
- **Status**: on hold (owner 12-01: only if it simplifies code or gains significantly; expected gains too low for more complex code). Revisit only with a design that simplifies the code or a clearly larger gain.
- **From RP-8** (accepted 2026-12-18): `transformFiber` + `pushToIds` 5.8 / 9.6 / 21.1 / 7.5 % of interplin/dsg d10 /
  d8 / d5 / d2 → ≈ 0.05–0.06 s; no new evidence beyond the on-hold bar.

## WP-75 — Strict aliasing: byte-type stores in hot loops (from WP-49)
- **Source**: WP-49 summary (follow-ups).
- **Finding**: stores through `uint8_t` / `char` arrays may alias everything → the compiler reloads
  other pointers after each store (WP-49 reach flags `uint8_t` → `bool`: d2 9.6 → 9.1 µs, 5 %).
- **Work**: find combigrid hot loops that store into byte-type arrays (RP-6 lists candidates), switch
  to `bool` / non-char types where the A/B shows a gain.
- **Expected gain**: unknown (likely small).
- **From RP-6** (2026-11-18): no byte-type stores left in hot loops (the `uint8_t` arrays of
  `DSGLinInterpIndex` are written only at index build). **Status**: dropped (no candidates).

## WP-77 — SG quadrature / mivec: TG-loop load balance under expensive source functions (from WP-76)
- **Source**: WP-76 summary, profile shift / follow-ups 1 and 4.
- **Location**: the SG quadrature driver's TG loop (`operators/quadrature/`, `schedule(dynamic)`
  since WP-56) and its per-TG kernel (`tools/operators/quadrature/`); DSG quadrature delta-TG loop
  (mivec/dsg) only if the same cause shows.
- **Hypothesis**: few very large TGs end up last / on one thread: at 100 µs per evaluation the
  makespan is bound by the largest TGs. Options: largest-first TG order (cost ∝ TG size), splitting
  the rows of the largest TGs across threads (cf. WP-51 for DSG, WP-19's slabs dropped by the owner
  2026-11-15 in WP-56 — re-measure only with new evidence), chunk size 1.
- **Evidence** (WP-76, 16 t): mivec c100us efficiency SG **0.42** / DSG **0.62** (`expensive/mivec/sg`
  d20 S10 2.16 s, perfect-balance bound ≈ 0.91 s; `-ramp` 2.48 s); quad SG / DSG 0.99. WP-56 shift
  rp-5 → HEAD: mivec/sg c100us +4.6 %, ramp +3.2 %, c1us −14 %. Cheap-suite share unknown → RP-6.
- **Expected gain**: expensive group up to ≈ −1.2 s on mivec/sg d20 (reported separately, D3);
  cheap suite: RP-6 sizes it (WP-56: guided → dynamic on mivec d10 1.10x).
- **Risk**: result bits change with the reduction order (SG quadrature is not thread-count
  independent today, WP-61); refcheck must stay OK.
- **Tests**: quadrature pinning, `vector_*` quadrature tests. **E2E filter**: `^(quad|mivec)/sg/|^expensive/(quad|mivec)/`.
- **Functional change**: none. **Dependencies**: RP-6 (sizes it).
- **From RP-6** (accepted 2026-11-18; `results/RP-6/schedule-sim.md`, `tg-sizes.jsonl`): extended to
  the **largest-first TG order** in all TG loops with non-uniform TG cost. Makespan model (cost of a
  TG = its points) reproduces `expensive/mivec/sg` c100us exactly (dynamic 2.157 vs. measured 2.156 s;
  guided 2.060 = rp-5). Scope:
  - SG quadrature / mivec TG loop (`dynamic` in TG order today) → largest first;
  - DSG quadrature delta-TG loop (absorbs WP-51's order part; the d10 tail is 0.75 % = 41 ms per call);
  - SG global interpolation TG loop (`guided` today; absorbs WP-59: plain guided → dynamic is
    predicted to **lose**, d10 L2 0.934 → 0.830, d2 0.595 → 0.706; largest-first 0.908 at d10 L2);
  - SG `interpolateLinear` TG loop `static` → chunked dynamic (uniform cost 2^d corners per TG, so
    no size order; suite ≈ 0, `expensive/` `-ramp` 1.29 → ≈ 1.06 s; from WP-59 / WP-76).
  Implementation hint: one per-grid size order (e.g. O(nTG) counting sort by ⌊log2 nGP⌋, or a
  permutation computed at generation / kept with the grid); reduction order changes (SG quadrature
  is not thread-count independent today, WP-61); DSG results must stay bitwise thread-count
  independent (ordered sums).
  **Optional second variant (owner 2026-11-18)**: split TGs above the balanced share into row ranges
  (ordered combination of the partial sums). Measured as a separate variant on top of the order; the
  owner decides on the summary (WP-19's slabs had been dropped 2026-11-15; new evidence:
  `expensive/mivec/sg` c100us order 2.16 → 1.56 s, split → bound 0.91 s; cheap suite: only mivec d15
  S10, largest TG 1.36x balanced, and sg d2).
  **Expected**: suite ≈ 0.25–0.4 s (mivec d10 / d5 ≈ 0.11, DSG b0 d7–d3 ≈ 0.13, sg d2 L20 ×2 ≈
  0.05–0.1, quad/sg b0 ≤ 0.05, interp/sg ≈ 0.03–0.08 s); `expensive/` ≈ 1.1–1.6 s (mivec sg c100us
  −0.6, dsg c100us 0.88 → 0.55, sg c1us −0.18 s, ramp similar).
  **E2E filter**: `^(quad|mivec|interp|interplin)/sg/|^quad/dsg/|^expensive/`.
- **Re-ranking 2026-11-18**: rank 2, after WP-61 (SG quadrature results then stay bitwise under the
  new order; the DSG operators are ordered already; check whether SG `interpolate` is bitwise
  thread-count independent and keep its current property). **Status**: in progress (prompt 2026-11-24).
- **Correction 2026-11-24** (WP-61 rework check): DSG quadrature and SG interp / interplin were **not**
  thread-count independent (`reduction(+)`; 46 of 146 reference cases differ run to run at 16 t); only
  the DSG interpolations were. WP-48 (extended, owner 11-24) runs first and gives every operator a
  TG-indexed buffer + ordered compensated combination → WP-77 must stay bitwise neutral in all
  operators (verify at 1 and 16 t). WP-61 is accepted (SG quadrature buffer indexed by TG).
- **From WP-48** (accepted 2026-11-24): every driver now writes per-TG values into TG-indexed slots
  (`estimateTensorGrids` / `estimateDeltaTensorGrids`) and combines them serially in TG order → any
  processing order is bitwise neutral; verify with `thread_count_independent_operators` +
  `thread_count_independent_quadrature` and `perf_reference` bits at 1/2/3/16 t (WP-48's
  `results/WP-48/reference_bits.py`). **SG interplin**: `schedule(static)` keeps each thread's TGs (2^16-node
  rows at d2 L16) in its own L2 across the per-point calls; one thread over all 33 TGs is 2x slower
  (12 vs. 5.8 µs per call) → a dynamic schedule there may lose more on `interplin/sg` d2 than the
  `expensive/` `-ramp` case gains (1.29 → ≈ 1.06 s, RP-6 model): A/B `^(expensive/)?interplin/sg/`
  separately and keep static if it loses (RP-6: uniform TG cost → no size order for interplin).
- **From WP-77** (accepted 2026-11-25; summary `summaries/WP-77-tg-load-balance.md`): per-grid order
  `SparseGridBase::getTGProcessingOrder()` (computed in `computeMetaValues`; size class = bit width + 3
  mantissa bits of nGP, stable O(nTG) counting sort, TGs < total/4096 points keep index order;
  `tools/sparse_grid/tensor_grid_processing_order.{hpp,cpp}`), `schedule(dynamic)` in SG quad / mivec,
  DSG quad, SG interp; SG interplin dynamic in index order (owner in-session: `-ramp` 1.18x is worth d2
  L16 −4 %). Suite 1.011x (−0.39 s), `expensive/` 1.117x (−1.86 s); bitwise unchanged. Split variant
  dropped (owner 2026-11-25; LESSONS.md). **Status**: accepted.
- **From WP-116**: the processing index and size classes are replaced by the canonical largest-first storage order
  (WP-117); the floor (total/4096) and `schedule(dynamic)` stay.

## WP-78 — Caching: `CachedSourceFunc` overhead at ≈ 1 µs functions × 16 threads (from WP-76)
- **Owner decisions** (archived 2026-12-17): caching design W (bitwise user-domain keys, sharded table, stop inserting
  at the limit, public headers library-free, default `storageSpaceLimit` 32 GiB): HISTORY.md "Owner decisions (archive)".
- **Source**: WP-76 summary, follow-up "cache overhead at c1us × 16 t".
- **Evidence**: `expensive/interplin/sg/...-cached` d8 c1us efficiency 0.20 (16 t); at c100us the cache
  matches the DSG (quad/sg d10 L4 0.576 vs. DSG 0.571 s; plain SG 1.535 s). WP-26 break-even SG
  270–630 ns at 16 t.
- **Work**: profile the cached c1us cases (shard locks, insert path, hash), propose fixes; judged
  plain-`SourceFunc` cases must stay untouched.
- **Expected gain**: caching callers only (cached cases are unranked). **Status**: planned (owner
  places it).
- **From RP-7** (accepted 2026-12-15): cached c1us interplin d8 efficiency **0.43** (was 0.20 in WP-76); `find` 18.2 % ≈
  integrand 18.5 %; table work ≈ 0.12 s over the judged cached cases → ≈ −0.06 s; `XXH3_hashLong` 9.3 % at 1 t (400-B
  keys at d50) → compact keys (WP-130) help both. RP-7 suggestion: WP-78 + WP-130 in one session (same insert path),
  after WP-128.
- **From RP-8** (accepted 2026-12-18): unchanged — cached interplin d8 `find` 18.5 % ≈ integrand 18.0 %, table ≈ 30 % ≈
  43 ms; ≈ −0.06 s. With WP-130 (same insert path; WP-130 now also holds the cache-teardown item).

## WP-79 — Textbook operator variants: naive, easy-to-understand CT per tensor grid (owner 2026-11-17; feature / API)
- **Source**: owner 2026-11-17: "a new 'textbook' variant for each of the operators. Their main
  purpose is to be very easy to understand and show the 'textbook' implementation of the respective
  operator (i.e. solving the problem for each tensor grid independently, using easy to understand
  standard-solvers for the individual tensor grids). These implementations should still fit into the
  complete SG++ combigrid module setting but they should mainly focus on understandability. These
  variants should have a specific naming such that it's clear for users that these are naive,
  textbook variants (specific naming up for decision in the session)."
- **Placement**: owner 2026-11-17: after RP-6, before the next optimization WP.
- **Scope**: one textbook variant per operator on a plain `SparseGrid`: `quadrature`, `interpolate`
  (global), `interpolateLinear`. Each computes `Σ_ℓ c_ℓ · Op_ℓ(f)` with a plain loop over the tensor
  grids, solving each tensor grid independently with a standard method, e.g.: quadrature = tensor
  product of 1D rules (weights w_i = ∫ L_i of the 1D Lagrange basis, or the rule the grid's node family
  defines), global interpolation = tensor-product Lagrange interpolation (`InterpolationMethod`
  semantics), linear interpolation = multilinear interpolation in the enclosing cell. Session
  inventories the overloads (scalar `SourceFunc` / `VectorSourceFunc`, single point / multi-point,
  domains, boundary offsets, node families). **No DSG variants** (owner 2026-11-17: the DSG operators
  are the opposite of the textbook CT). **Scalar and / or vector-valued** source functions: open
  decision for the session (owner answers in-session), but in every case **one core** per operator
  (owner 2026-11-17): no separate scalar and vector code paths — if both are offered, one is a thin
  wrapper of the other's core.
- **Rules**: understandability first: straight-line code, no OpenMP, no caches / scratch reuse /
  sum factorization / weight tables, no shared optimized kernels (`tools::dsg_weighted_sum`, row
  loops, slot weights); reusing the grid's public data (views, `getUnitNodeTable()` /
  `getDomainNodeTable()`, `tools::mapToDomain`, node / growth functions) is fine and keeps the
  results in the module setting (same evaluation points, bitwise the same domain mapping). Doxygen
  with the math (`@f$…@f$`), complexity and a pointer to the optimized operator; CLAUDE.md §5
  conventions (files under `operators/` or a dedicated subdirectory, methods ≤ 30 lines where
  readability allows). **Exception to the `tools/` rule** (owner 2026-11-17): all internal helpers
  of a textbook operator live in that operator's own `.cpp` (anonymous namespace), not in `tools/` /
  `miscellaneous/` — one file per operator reads top to bottom (they stay compact). Numerically robust standard choices (no ill-conditioned
  Vandermonde systems at the tested levels; document the level range where the method is sound).
- **Naming (decision in-session)**: present 2–4 options to the owner before implementing, e.g.
  namespace `sgpp::combigrid::textbook::quadrature(...)`, prefix `textbookQuadrature(...)`, suffix
  `quadratureNaive(...)`; same names in Python; consistent with C++ / SWIG flat module (namespaces
  dropped in pysgpp → the name itself must carry "textbook").
- **Integration**: umbrella header + Python bindings (`combigrid.i`, `%ignore` internal helpers,
  rebuild `SG_PYTHON=1`, `python_checks.py`), C++ + Python example, docs (`module-reference.md`,
  CLAUDE.md §2, `python-bindings.md`).
- **Tests**: new suite: textbook == optimized operator within round-off on small grids (d 1–4,
  several levels, node families, b0 / b1, offsets, non-unit domains, vector m > 1); exactness on
  polynomials of the grid's span (CT exact on its hierarchical increments); same set of evaluation
  points as the optimized operator (counting `SourceFunc`). Python tests.
- **Benchmarks**: not in the judged suite. Unprotected micro cases "textbook vs. optimized" at small
  sizes (for the docs' speed note); `ab e2e` full suite neutral (new library code may shift
  placement), refcheck = before.
- **Expected gain**: none (teaching / reference implementations; may serve as test oracles).
- **Risk**: low–medium (public API surface + Python; tolerances of the comparisons).
- **Functional change**: agreed (owner 2026-11-17: new public textbook operators); naming decided
  in-session. Changes to existing operators → BLOCKED with options.
- **Status**: accepted (2026-11-21, commit pending; incl. the owner's rework). Follow-ups → WP-83,
  backlog K.

## WP-80 — Grid-evaluation operator: evaluate a source function on all grid points (owner 2026-11-17; feature / API)
- **Source**: owner 2026-11-17: "an 'evaluation' operator. It should simply evaluate a given source
  function on all grid points of a given sparse grid. It should try to avoid duplicate evaluations.
  How this is achieved is up to the work session to decide. Its main purpose is to fill up the cache
  of source functions and for testing cases. It should not be restricted to caching source
  functions. The name is also up for decision."
- **Placement**: unranked (owner 2026-11-17: places it later).
- **Scope**: a new public operator evaluating `f` once per distinct grid point of a sparse grid, for
  any `SourceFunc` / `VectorSourceFunc` (plain or cached; works the same way, no caching-specific
  API). Grid types: `SparseGrid` (all node families, nested and non-nested, boundary offsets,
  domains) and `DeltasSparseGrid` (every point once by construction) — session confirms both.
  It is not a CT operator: deduplication here does not touch the owner's "standard CT" rule for the
  `SparseGrid` operators.
- **Open decisions (owner answers in-session, before implementing)**:
  - **Name** (C++ and Python; pysgpp drops namespaces → the name must be clear on its own), e.g.
    `evaluate`, `evaluateOnGridPoints`, `evaluateAllGridPoints`, `sampleSourceFunc`.
  - **Result**: none (side effect only: cache warm-up; cheapest, no memory), and / or the distinct
    points + values (testing; memory at high d, e.g. dsg b1 d20), e.g. an option or two overloads.
    Order of returned points must be deterministic (thread-count independent).
  - **Deduplication mechanism** (session's choice, presented with numbers): e.g. structural (nested
    node families: delta sets per (dim, level) as in the DSG generation; non-nested: only identical
    1D nodes coincide) vs. bitwise hashing of the domain points; cost per point vs. the evaluation
    cost; evaluation count must equal the number of distinct domain points (bitwise, after
    `tools::mapToDomain`) or document the remaining duplicates.
- **Requirements**: the evaluated points are bitwise the points the other operators evaluate (unit
  nodes mapped with `tools::mapToDomain`) so a warm-up gives 100 % cache hits in later operator
  calls; the end-of-operator hook `finishOperatorCall()` is called once (persistent cache files
  written); OpenMP in the driver (gated by `constants.hpp` as the other operators); exceptions from
  `f` behave as in the other operators; vector-valued with one core (no separate scalar / vector
  paths, cf. WP-79). CLAUDE.md §5 conventions (internals under `tools/operators/<name>/`), Doxygen
  (purpose: cache warm-up, testing; duplicates avoided; memory).
- **Integration**: umbrella header, Python bindings (`combigrid.i`; rebuild `SG_PYTHON=1`,
  `python_checks.py`), example (cache warm-up then operators), docs (`module-reference.md`, CLAUDE.md
  §2, `python-bindings.md`).
- **Tests**: counting `SourceFunc`: evaluations == distinct grid points (SG nested / non-nested, b0 /
  b1, offsets, non-unit domains, DSG, d 1 … high); returned values == f at the points; cached function
  warmed by the operator → later `quadrature` / `interpolate` / `interpolateLinear` (SG + DSG) cause
  0 misses; persistent policy writes the file; thread-count-independent output; vector m > 1;
  Python tests.
- **Benchmarks**: unprotected micro / feature cases (warm-up time vs. one operator call with a cold
  cache; dedup overhead per point at cheap and expensive functions, e.g. WP-76's `perf::expensive`
  c1us / c100us); judged suite neutral (`ab e2e` full suite, refcheck = before).
- **Related**: WP-73 (a dedup index could become a cross-call cache entry — note, do not
  implement unless WP-73's flags make it trivial), WP-71 (adaptive C1: operators on stored values),
  WP-79 (textbook variants; one-core rule), caching WPs (WP-78 overhead at 1 µs × 16 t).
- **Expected gain**: none on the judged suite; callers warming caches avoid the SG duplicate
  evaluations of the operators' first calls (WP-76: quad/sg d10 L4 c100us plain 1.535 s vs. cached
  0.576 s).
- **Risk**: low–medium (public API + Python; dedup memory at high d).
- **Functional change**: agreed (owner 2026-11-17: new public operator); name, result form and
  mechanism decided in-session. Changes to existing operators → BLOCKED with options.
- **From WP-90** (accepted 2026-11-28): schedule **after WP-92** (reads the grid's nodes via
  `getDomainNodes`; `NodeTable` getters are gone then).
- **Status**: ready · unranked (owner places it).

## WP-81 — Explanation / visualization foundations: exploration + requirements with the owner (owner 2026-11-17; feature exploration)
- **Source**: owner 2026-11-17: "Work package(s) that lay the foundations for later examples that can
  be used to explain and visualize the functionality of this module. It should consist of
  functionality such as specific helper operations that return relevant information for end-users,
  operations that can be used to generate informative strings for console outputs or Jupyter
  notebooks or similar use cases. There should also be the possibility to generate plots of tensor
  grids, sparse grids, tensor grid tableaus (including e.g. CT coefficients), source functions on
  tensor grids, operator results on tensor grids / sparse grids (e.g. the lin. interpolant). This
  functionality should probably start with an explorative work package that collects ideas and
  formulates requirements together with me."
- **Placement**: unranked (owner 2026-11-17: places it later). Implementation WPs follow from its plan.
- **Character**: exploration, **interactive**: the session collects ideas, presents them grouped with
  open questions, and formulates the requirements **together with the owner in-session** (as WP-76);
  no library changes (prototypes in `results/WP-81/` or a scratch build only).
- **Areas to explore** (seed list, extend):
  1. *Information helpers* (public queries for end users): grid-point counts (sum over TGs vs.
     distinct), per-TG sizes / levels / CT coefficients, MI-set properties (downwards closed,
     maximal / active indices, coefficient sum = 1), 1D node lists per (dim, level) on unit / domain,
     node family / growth / boundary settings, memory, DSG delta sets, evaluation counts of an
     operator call; what exists today (getters, `toTensorGridCTData()`, cache `statistics()`) vs. gaps.
  2. *String representations*: `toString` / `operator<<`, Python `__str__` / `__repr__`, Jupyter rich
     output (`_repr_html_` / `_repr_markdown_` / `_repr_latex_`); summary vs. detailed levels; text
     tableaus (MI grid with CT coefficients for d = 2, lists for d > 2); generation instructions,
     grids, source-function caches, operator results.
  3. *Plots*: tensor grids (d = 1, 2, 3; higher d via projections / slices), sparse grids (union of
     TG points, multiplicity / colouring by TG or level, DSG delta points), TG tableaus (MI grid with
     CT coefficients and TG thumbnails, the classic CT figure), source functions on TGs (heat map /
     surface), operator results on TGs / SGs (per-TG interpolants and their combination, lin.
     interpolant, global interpolant, quadrature convergence vs. level), later adaptive refinement
     steps (WP-62 plan) and textbook vs. optimized (WP-79).
- **Questions to settle with the owner**:
  - Split of responsibilities: C++ produces data (structured info / plot-ready arrays), Python plots?
    Combigrid depends only on `base` → no plotting library in C++; plotting dependency (matplotlib /
    plotly / others) optional, where it lives (pysgpp-side pure-Python module, e.g. under
    `combigrid/python/` or a pysgpp extension, vs. a separate package), how it is installed / tested
    (CI has no display; data-level tests vs. image comparison). Inventory existing SG++ visualization
    (e.g. pysgpp extensions' plotting modules, base printers) to reuse or match style.
  - API style: free functions vs. methods; naming; which internal data become public (read-only)
    without exposing internal types (cf. WP-73 view); vector-valued results; domains.
  - High-d handling; size limits (no accidental plots of 10^6 points); determinism.
  - Notebook examples as the target use (which examples later; WP-80 grid-evaluation operator and
    WP-79 textbook variants as building blocks).
  - Python `.venv/`: plotting libraries are not installed today (check) — installing into `.venv/` only
    with the owner's consent.
- **Deliverables**: `results/WP-81/requirements.md` (agreed requirements, owner's answers quoted),
  `results/WP-81/plan.md` (design sketch, API sketch, dependencies, test strategy, split into
  implementation WPs with scope / files / tests / dependencies / risk, in the WP-62 plan format),
  optional prototypes (scripts / images) in `results/WP-81/`, summary.
- **Constraints for later WPs** (record in the plan): public API → umbrella header + Python bindings;
  CLAUDE.md §5 conventions; operators unchanged and judged suite neutral (no cost on operator paths);
  dimension-adaptive notes (do not block growing MI sets).
- **Functional change**: none in this WP (exploration). Implementation WPs: new public API agreed in
  principle (owner 2026-11-17), concrete API per the agreed requirements.
- **Status**: ready · unranked (owner places it).

## WP-82 — DSG quadrature: cross-call operator data cache on by default (owner 2026-11-18; behavior change agreed)
- **Source**: WP-73 summary; owner's decision 2026-11-18 on the proposed defaults: "DSG quad on too"
  (WP-73 built and proposed: quadratures off, DSG interpolations on).
- **Location**: `operators/quadrature/quadrature_options.hpp` (`QuadratureOptions`, today one struct
  with `useCrossCallOperatorDataCache = false` for both grid types), DSG quadrature overloads
  (`operators/quadrature/deltas_sparse_grid_quadrature.{hpp,cpp}`), SWIG defaults (`combigrid.i`),
  Doxygen `@note`s, `module-reference.md` (cross-call cache paragraph: defaults),
  `python-bindings.md`, WP-73 tests that assert the defaults
  (`tests/operators/cross_call_operator_data_test.cpp`).
- **Work**: make the default **on for `DeltasSparseGrid` quadrature, off for `SparseGrid`
  quadrature** (SG weight table: cc d2 L20 = 32 MiB retained → stays off). The mechanism is the
  session's choice, uniform with WP-73's style and transparent to the user, e.g. separate option
  types per grid type (`QuadratureOptions` / a DSG-specific one) or per-overload default arguments
  (`QuadratureOptions{.useCrossCallOperatorDataCache = true}`); C++ and Python must agree (Python
  default checked in a test). Changing the name / type of a public option struct → document it.
- **Expected gain**: judged suite neutral (one quadrature call per e2e process; the index is built
  in the call anyway → peak RSS unchanged or + retained index, ≤ 0.4–2 MiB, report); repeated DSG
  quadrature calls on one grid 1.02–1.03x (1 t) / 1.03–1.15x (16 t) (WP-73 micro
  `micro/crosscall/quad_dsg/*`).
- **Risk**: low (default flip; results bitwise on / off — WP-73 tests). Concurrency: DSG quadratures
  now take the cache lock (WP-73 variant (a); tens of ns per call).
- **Tests**: WP-73's `cross_call_operator_data/*` defaults test updated (DSG quad: one build shared
  by repeated / scalar / vector calls; SG quad: none); `repeated_operator_calls/*`; Python default
  (`python_checks.py` from `results/WP-73/`).
- **Benchmarks**: `ab micro` `crosscall/quad_dsg`; `ab e2e` filter `^quad/dsg/|^mivec/dsg|^expensive/.*dsg`
  (or the full suite if quick enough), memory reported; refcheck = before.
- **Functional change**: agreed (owner 2026-11-18: DSG quadrature retains its per-grid data by
  default). Anything beyond → BLOCKED with options.
- **Dependencies**: WP-73 accepted and committed. **Status**: accepted (2026-11-18; owner: large-index
  retention (cc d2 L20 64 MiB) kept as documented, option (a); no cap / dimension rule).

## WP-83 — SG quadrature with cheb1 nodes: `std::terminate` fix + Chebyshev (first kind) quadrature rule (owner 2026-11-21; bug fix + feature)
- **Source**: WP-79 summary, follow-up 1; owner 2026-11-21: fix the termination and add a quadrature
  rule for cheb1 nodes. **Placement**: owner 2026-11-21: before WP-61 (same SG quadrature driver).
- **Bug**: with Chebyshev nodes of the first kind ("cheb1"), the family's `getQuadRule(n)` throws
  `not_implemented_exception` **inside** the OpenMP region of the SG `quadrature` (weight table /
  TG loop) → `std::terminate` instead of a catchable exception (`textbookQuadrature` throws cleanly).
  Fix: obtain / validate the 1D rules of all used (dim, level) rows serially before any parallel
  region (or a generic capture-and-rethrow if that is simpler); audit the other throw sites reachable
  inside the SG / DSG quadrature parallel regions (DSG: nested families only) and report other
  operators' cases as follow-ups.
- **Feature**: a quadrature rule for cheb1 nodes (interpolatory rule on the Chebyshev points of the
  first kind = **Fejér's first rule**, weights positive, exact for degree n − 1; FFT / DCT-based
  computation like the CC rule (Waldvogel 2006) or the closed cosine sum — session chooses, numerically
  sound at all levels the grids allow; weights on [0, 1] like the other rules). Registered as the
  family's rule (`getQuadRule`), so `quadrature`, `textbookQuadrature` and Python get it; public
  class (if any) in the umbrella header + `combigrid.i`; docs (`module-reference.md`,
  `python-bindings.md` if bound). DSG quadrature: cheb1 is not nested → unchanged.
- **Tests**: cheb1 quadrature exactness (polynomials up to degree n − 1 per dimension, d 1–4),
  weights vs. a high-precision reference (mpmath in `.venv/`), positivity / symmetry / sum = 1;
  `quadrature` == `textbookQuadrature` for cheb1 (scalar + vector); families without a rule (if any
  remain) throw a catchable exception at 1 and 16 threads; existing quadrature pinning bitwise.
- **Benchmarks**: unprotected micro cases for cheb1 weight generation (vs. CC at equal n) and a cheb1
  SG quadrature; `ab e2e` `^(quad|mivec)/sg/|^expensive/(quad|mivec)/` neutral (rule set-up moved out
  of the region), refcheck = before.
- **Expected gain**: none (bug fix + feature). **Risk**: low (new rule; driver set-up order).
- **Functional change**: agreed (owner 2026-11-21): cheb1 quadrature supported; the termination becomes
  a normal exception where a rule is still missing. Changes to existing results → BLOCKED with options.
- **Result** (accepted 2026-11-22, commit pending; incl. the owner's rework): owner decisions in-session
  (11-22): additive virtual `NodeGenFunc::getQuadRule(nNodes, includeBoundary)` (default →
  `getQuadRule(nNodes)`; equi / CC bitwise unchanged; cheb1 overrides it); with boundary nodes the
  interpolatory rule (Fejér inner weights corrected by the closed-form endpoint weight W = −O(1/m²)).
  Internal `quadrature_rules::FejerFirstQuadRule(includeBoundary)` (Bluestein FFT, one Eigen plan;
  Armadillo path; O(n²) without FFT backend). Rules obtained serially in `QuadWeightTable`; textbook +
  DSG `comp1DWeights` pass the boundary flag. Judged 0.996x (noise), `expensive/` 0.999x, memory 1.003;
  cheb1 rule ≈ 4.8x CC at equal n.
- **Follow-ups**: (1) equi / CC below an offset ≥ 2 → **WP-84** (owner 11-22). (2) Remaining throw
  sites inside OpenMP regions (user `evaluate`, `bad_alloc` of scratch, `getInterpolationMethod` in
  SG interpolation's `fillBasisValues`) → **WP-85** (owner 11-22). (3) Rule cost (K + 1 sincos of the
  final chirp, 3 transient buffers; 96 MiB at a level-20 row): only 1D / 2D cheb1 grids at levels ≥ 15
  → not planned (unrealistic levels). (4) Adaptive refinement: rebuilding the `QuadWeightTable`
  recomputes every row (cheap except cheb1 / CC rows at levels ≥ 15) → note in WP-63 … 72.
  (5) Case realism: no judged / reference case uses cheb1 quadrature (protected `quad/sg/cheb1-*`
  case → owner).
- **Status**: accepted (2026-11-22).

## WP-84 — Quadrature rules for grids without boundary nodes: equi / CC below an offset ≥ 2 (from WP-83; owner 2026-11-22)
- **Source**: WP-83 summary, follow-up 2; owner 2026-11-22: plan as a new WP (functional change
  agreed). **Placement**: unranked (owner places it).
- **Problem**: for levels below a boundary offset ≥ 2, the equi / CC families' rules (which assume
  boundary nodes) are applied to inner-only nodes (e.g. Simpson weights on {¼, ½, ¾}: x² off by
  0.0625). The convergence order is kept, but `quadrature` ≠ ∫ of the interpolant there (cheb1 does
  this correctly since WP-83 via `getQuadRule(n, includeBoundary)`).
- **Change**: equi / CC override the virtual `NodeFamily::getQuadRule(n, includeBoundary)` (renamed from `NodeGenFunc` in
  WP-88; the two-argument overload is pure virtual since WP-88, equi / CC currently ignore `includeBoundary`)
  with rules for inner-only nodes consistent with the interpolant: CC inner nodes → Fejér's second
  rule (interpolatory, positive; FFT like the CC rule); equi inner nodes → the session determines what
  the closed equi rule is and proposes the inner-only counterpart (an interpolatory open Newton–Cotes
  rule has negative weights at high n → if no stable consistent rule exists, BLOCKED with options).
  Same rules in `quadrature`, `textbookQuadrature`, DSG (`comp1DWeights`, nested families) and Python.
- **Tests**: exactness on the interpolant's polynomial space of inner-only TGs (d 1–4, offsets 2 / 3),
  `quadrature` == `textbookQuadrature`, weights vs. mpmath; results at b0 / b1 bitwise unchanged
  (`perf_reference` diff of the snapshots, README Pitfalls; since WP-35 the tests pin golden values
  with tolerance 1e-12 (1 + |g|), no bit patterns).
- **Expected gain**: none (correctness). **Risk**: results at b ≥ 2 change (no judged / reference case
  has b ≥ 2 → report); rule stability at high n (equi).
- **Functional change**: agreed (owner 2026-11-22): results at offsets ≥ 2 change. Changes at b0 / b1 →
  BLOCKED. Relevant for dimension-adaptive refinement with offsets (WP-63 … 72).
- **Status**: **accepted** (2026-12-04; fda7bfde9) · owner-placed (WP-102: refinement prerequisite).
- **Result** (summary `summaries/WP-84-inner-only-quad-rules.md`): owner 12-02 chose the composite counterpart for equi
  (closed equi = composite Simpson / trapezoidal, not ∫ of `interpolate`; open Newton–Cotes Σ|w| 6e16 at n = 63): inner
  Simpson h/3·(7, −1, 5, 2, 4, …), inner trapezoidal h·(2, ½, 1, …); CC → `FejerSecondQuadRule`. Owner review 12-04:
  `ClenshawCurtisQuadRule` closed only, weights in `tools::quadrature::genClenshawCurtisWeights{,FFT,Naive}`, FFT in
  `tools::fourier` (`forwardRealDFT`, `convolveCyclicallyConjugated`, `requireFFTBackend`), `chebyshev_integrals`.
  Judged 1.000x, memory 1.000; b0 / b1 bitwise; cold CC inner rows 7–14x. Follow-ups → WP-112, WP-106 note, hygiene P / E.

## WP-85 — Exceptions inside the operators' OpenMP regions: generic capture-and-rethrow (from WP-83; owner 2026-11-22)
- **Source**: WP-83 summary, follow-up 3 (audit); owner 2026-11-22: plan as a new WP.
- **Problem**: an exception that leaves an OpenMP region calls `std::terminate`. Remaining throw sites
  after WP-83: user C++ source functions throwing from `evaluate` (all operators), `bad_alloc` of
  per-thread scratch, `getInterpolationMethod` inside the SG global interpolation region
  (`fillBasisValues`; built-in families never throw, user families could). Python callables are
  captured already; the source-function cache defers its errors to `finishOperatorCall`.
- **Change**: one generic helper (e.g. under `tools/`) that captures the first exception of a region
  (`std::exception_ptr` + flag), lets the other iterations skip cheaply, and rethrows after the region;
  applied to the TG / point / row loops of all operators (SG + DSG quadrature, `interpolate`,
  `interpolateLinear`, scalar + vector, index builds), incl. the serial small-call paths if they share
  code. Cross-call cache: nothing partial stays cached after a failed call (as WP-83 for the weight
  table). CLAUDE.md §6 gotcha updated.
- **Expected gain**: none (robustness); runtime ≈ 0 expected (zero-cost EH on the non-throwing path),
  to measure (try / catch may block inlining / vectorization in hot loops → per TG / chunk, not per point).
- **Tests**: a C++ source function throwing at a chosen point → the same exception type at 1 and 16
  threads for every operator; the next call on the same grid works and gives the bitwise result;
  `bad_alloc` path if testable. **E2E filter**: full judged suite (all drivers touched).
- **Interactions**: same loops as WP-61 / WP-77 / WP-48 → after WP-77 (wraps the final loop form; WP-77
  accepted 2026-11-25: TG loops iterate `getTGProcessingOrder()` with `schedule(dynamic)`, SG interplin
  dynamic in index order).
- **Functional change**: agreed (owner 2026-11-22): `std::terminate` → catchable exception.
- **Status**: **accepted** (2026-12-04; 862b364e9) · owner-placed (WP-102: refinement prerequisite).
- **Result** (summary `summaries/WP-85-omp-exception-rethrow.md`): internal `tools::parallel::ParallelExceptionCapture`
  (`tools/parallel/`; `run(body)` skips after the first capture, `construct<T>` → `optional` scratch, `rethrowIfFailed()`;
  no OpenMP in its interface) per TG / weight-table row / basis row / chunk in SG + DSG quad / interp / interplin (scalar +
  vector); `QuadWeightTable::computeAllRows(exceptions)`; DSG interplin `evaluateChunks` builds its scratch itself
  (named `evaluateChunk`, see LESSONS). Index builds and textbook operators serial (unchanged). Nothing partial cached
  (failed weight rows unpublished, `call_once` retries). Several throwing items → which exception arrives may depend on
  the schedule. Bitwise unchanged at 1 / 16 t; judged 1.010x (DSG row-loop placement), `interp/sg/cc` d5–d10
  0.980–0.987 (placement), `expensive/` 1.001x, memory 1.005; helper 16.3 ns / item, tiny SG calls +115 instructions
  (+30–40 ns). Tests `parallel_exception_capture`, `operator_exceptions` (6 operators × cache × threads × grids; user
  node families; Python checks). Owner 12-04: a failed call keeps skipping `finishOperatorCall` (deferred cache errors
  surface at the next call).

## WP-86 — SG interpolations: per-call overhead of tiny grids (from WP-48)
- **Source**: WP-48 summary, follow-ups 2 and 3.
- **Location**: SG `interpolate` / `interpolateLinear` drivers (`operators/{global,linear}_interpolation/`,
  `tools/operators/{global,linear}_interpolation/`), per-thread scratch `misc::GlobalInterpScratch` /
  `misc::LinInterpScratch` (several heap allocations per thread per call).
- **Hypothesis**: µs calls pay the OpenMP region wake-up and per-call scratch allocations. (a) a call
  whose total work is tiny (e.g. interplin with nTG = 1: 2^d corners) runs on the calling thread;
  (b) per-thread scratch reused across calls (thread-local) instead of allocated per call.
- **Evidence** (WP-48): interplin/sg d1 L10 0.44 µs serial vs. 4.7 µs at 16 t per call, d2 L8 3.9 vs.
  5.3 µs. Counter-evidence: a thread-local TG value buffer gained nothing (a few-KiB malloc is negligible)
  → (b) is uncertain, measure first; a serial gate on interplin/sg d2 L16 is 2x slower (L2 locality of the
  static schedule) and a corner-count gate ignores the source-function cost (expensive functions would
  serialize; SG `interpolate` with nTG = 1 evaluates a whole TG → no gate there by TG count).
- **Expected gain**: judged suite 0 (no tiny-grid case); only untracked tiny grids / many-point loops
  (case realism: the owner may add a case or leave it).
- **Tests**: interpolation suites, `thread_count_independent_operators`. **Micro**:
  `micro/interplin/sg/equi/b1/d1/L10`, `micro/interplin/sg/equi/b1/d2/L16` (+ an expensive-f d1 case).
  **E2E filter**: `^(expensive/)?interp(lin)?/sg/`.
- **From WP-77** (accepted 2026-11-25): SG interplin is now `schedule(dynamic)` (index order): 1-t calls of
  1–90 µs 2–4 % slower (hand-out), d2 L16 p16384 0.959 (static kept each thread's TG rows in L2). A
  static schedule for cheap calls (by grid size or a per-call cost estimate) could win both back, if it
  pays its complexity (expensive / position-dependent functions need dynamic: `-ramp` 1.18x). SG
  `interpolate` at 1 t is 0.4–0.9 % slower in micro (dynamic vs. guided hand-out), not visible at 16 t.
- **From WP-85** (accepted 2026-12-04): each SG interpolation call pays ≈ 30–40 ns more (capture object, optional
  scratch, rethrow check; interplin/sg d1 L10 +115 instructions; `results/WP-85/percall_instructions.md`).
- **Functional change**: none. **Status**: planned (rank 24, low).
- **Status** (2026-12-01): **on hold** (owner: small optimizations only if they simplify code or achieve
  significant gains; the expected gain is too low to justify more complex code).
- **Status** (2026-12-17): **dropped** (owner 2026-12-16 in WP-128 D7: closed; WP-128 reviewed every small-call
  gate: SG interpolations stay ungated as the WP-48 policy, DSG `interpolate`'s gate dropped).

## WP-87 — Caching: wait on in-flight keys in `SourceFuncCache` (from WP-77)
- **Owner decisions** (archived 2026-12-17): caching design W (bitwise user-domain keys, sharded table, stop inserting
  at the limit, public headers library-free, default `storageSpaceLimit` 32 GiB): HISTORY.md "Owner decisions (archive)".
- **Source**: WP-77 summary, follow-up 1; owner 2026-11-25: optional improvement for later, not
  important, needs a decision later.
- **Location**: `SourceFuncCache` lookup / insert path (`CachedSourceFunc` / `CachedVectorSourceFunc`).
- **Hypothesis**: two threads that miss the same key both evaluate the source function. Since WP-77's
  largest-first order the largest TGs (which overlap in many points) run concurrently → more duplicate
  evaluations. Marking a key as in flight and letting other threads wait for its value removes them.
- **Evidence** (WP-77, `results/WP-77/cached_eval_count.cpp`): cached SG quad d10 L4 c100us 97.1–98.0 k
  instead of 90.56 k underlying evaluations per call (≈ 7 k duplicates × 100 µs); `expensive/` cached
  1.043 → 1.089 s (SG quad c100us-cached 0.927, interp cached 0.976).
- **Expected gain**: cached callers only (cached cases unranked): turns the +7 % into a gain at 100 µs;
  costs at ≈ 1 µs functions (waiting, extra state per entry) must stay ≈ 0 (cf. WP-78).
- **Risk**: deadlock / starvation (exception in the evaluating thread, WP-85), extra memory per entry,
  interaction with the storage policies and the memory limit; lasting complexity M.
- **Interactions**: WP-78 (same insert path; size together), WP-85 (exceptions).
- **Status**: planned (optional, later; owner decides). WP-102: refinement batches share points of common backward
  neighbours → placed after WP-106 (R3) counts the duplicates.
- **From WP-106**: refinement from a root start has **0** duplicates (new candidates of one round never share an
  unevaluated point; their meet is older); only a first call computing a whole closure has them: d10 L3 352 / 43 489
  (0.8 %), d50 L2 174 / 63 887 (0.3 %; concurrency-dependent) → low priority for refinement.
- **From RP-7** (accepted 2026-12-15): `expensive/quad/sg/…/d10/L4/c100us-cached` still 0.929x vs. rp-6 (577.6 →
  620.9 ms, +43 ms) — the WP-77 duplicate evaluations; unchanged priority (owner decides).

## WP-88 — Preparation for dimension-adaptive refinement: renames + removal of the unused ids (owner 2026-11-28; refactoring / API)
- **Source**: owner 2026-11-28 (first WP of the preparation for the dimension-adaptive refinement).
  **Placement**: owner — next WP (before WP-74).
- **Scope** (owner's list):
  1. Files `sg_gen_instr.{hpp,cpp}` → `sparse_grid_generation_instruction.{hpp,cpp}` (consistency).
  2. `NodeGenFunc` → `NodeFamily`: the base class, all descendants, their file names (directory names:
     session proposes, e.g. `functions/node_generation_functions/` → `node_families/`), the getters
     `get*NodeGenFunc()` → `get*Nodes()` (e.g. `getClenshawCurtisNodes()`), and all uses (C++, tests,
     examples, benchmarks, SWIG `.i`, Python examples / tests, docs in `combigrid/claude/`). Owner:
     "search and report anything additionally that I have forgotten" → the session lists every further
     candidate (e.g. setter `setNodeGenFunc`, type aliases, members / parameters named `nodeGenFunc`,
     `NodeGenFuncs` containers, Doxygen text, Python constants) in the summary **and asks the owner
     in-session before applying** anything beyond the owner's list.
  3. Remove the unused id attributes of the node families, interpolation methods, … (all such ids:
     session inventories them) and everything obsolete afterwards (e.g. the hashing built on them);
     simplify the barycentric formula machinery (fewer states without ids: e.g. the formula lookup /
     `getBarycentricFormula` with its mutex, per-id variants).
- **Agreed interface changes** (owner 2026-11-28): the renames above (C++ and Python names; no
  deprecated aliases unless the owner asks) and the removal of the ids, their getters and the hashing.
  Anything else observable (results beyond bitwise, behavior of equality / cache keys / node-table row
  sharing if any of them uses an id today) → ask the owner in-session or BLOCKED.
- **Protected files**: protected benchmarks (`perf_e2e.cpp`, `perf_reference.cpp`, problems / harness,
  pre-existing benchmarks) use the old names → the session prepares a patch
  (`results/WP-88/protected.patch`) and the **owner applies it in-session** + `perf.py protect
  --authorized-by-owner` before the after-snapshot. Benchmark-binary placement (PLAN header, RP-4): an
  edit of `perf_e2e.cpp` can shift cheap `exp` cases by ±2–6 % → check suspicious shifts with a hybrid
  snapshot.
- **Expected gain**: none (refactoring); results bitwise unchanged (`perf_reference` snapshot diff),
  e2e ≈ 1.000x, memory ≈ 1.000. A simplified barycentric path may change FMA placement → known WARN
  case `interp/sg/equi/b0/d2/L5/cos-shifted`; any other change → report.
- **Tests**: existing tests renamed (no weakened checks), all suites pass; Python bindings rebuilt
  (`SG_PYTHON=1`), Python examples / tests run; build without Eigen / Armadillo and the ASan build
  compile and pass; no leftover old names (`grep` of the whole repo outside `perf/` history files and
  the thesis).
- **Micro / e2e**: `micro/interp/barycentric_1d/*`, `micro/interp/global_tg/*`; full `ab e2e` (renames
  touch every case's generation).
- **Interactions**: WP-07 (barycentric weights cache per node family and n — keyed by pointer after
  this WP), WP-63 (A1: generic nestedness, same node-family files), WP-84 (equi / CC `getQuadRule`
  overrides, same classes), WP-73 (cross-call operator data keys: check whether they use ids). PLAN
  entries keep the old names (functions located by name); after acceptance the master adds a rename
  note to the PLAN header (done).
- **Result** (summary `summaries/WP-88-renames-and-id-removal.md`): as scoped; owner's in-session answers
  Q1–Q4 in `results/WP-88/inventory.md` (CC class `SecondTypeChebyshevNodes` without alias; class names
  `SGGenInstr` etc. kept; `SGGenInstr::clone()` kept). Bitwise unchanged, suite 1.000x, memory 1.004;
  by-product interp/sg equi d3 1.116x, cheb1 d3 1.030x. New test `node_family_singletons_test.cpp`.
- **Status**: accepted (2026-11-28, 4e1aecfcd).

## WP-89 — Sparse grids store only the grid-defining attributes, not the generation instruction (owner 2026-11-28; refactoring / API)
- **Source**: owner 2026-11-28 (second preparation step for the dimension-adaptive refinement).
  **Placement**: owner — next WP (before WP-74).
- **Scope** (owner): sparse grids currently hold a copy of the `SGGenInstr` that created them. Move the
  grid-defining attributes (e.g. node families, domain, level-to-grid-point-count function, boundary
  level offset — the session inventories them) into a **new class** from which `SGGenInstr` inherits;
  the sparse grids (`SparseGridBase` / `SparseGrid` / `DeltasSparseGrid`, and any other holder) store only
  that part. `SGGenInstr::clone()` (owner wrote "copy()"; the session identifies the method) becomes
  obsolete → remove it with every mention (overrides, callers, tests, SWIG, docs, CLAUDE.md §6 gotcha
  "`clone()` copies the reference"). The session **proposes the class name** (and file / getter names)
  and asks the owner in-session before applying it.
- **Agreed interface changes** (owner 2026-11-28): the new base class, `SGGenInstr` deriving from it,
  sparse grids exposing that part instead of the instruction (getter return type / name), removal of
  `clone()`. Anything else observable → ask in-session or BLOCKED.
- **Check / settle**: lifetime of `MIVecSGGenInstr`'s `LvlMIVec` reference (a grid that no longer stores
  the instruction should not depend on it any more → update CLAUDE.md §6, python-bindings.md, Python
  keep-alive); `SparseGrid::operator==`, cross-call operator data keys and `grid_storage_pinning` if they
  read the stored instruction; SWIG (`combigrid.i`: new class wrapped, `%extend` forwarders if methods move
  into an unwrapped base); protected benchmarks that use `clone()` / the grid's instruction → patch
  `results/WP-89/protected.patch`, applied by the owner in-session (as WP-88).
- **Expected gain**: none (refactoring); results bitwise unchanged; memory ≈ 1.000 (possibly a little less
  per grid).
- **Benchmarks** (owner 2026-11-28: small refactoring, no extensive benchmarking): tests (debug + normal,
  Python), refcheck, `perf_reference` before / after diff (bitwise), one reduced `ab e2e` sanity run on
  a small filter (one case per operator × SG / DSG, generation included); micro only if a hot path changes.
- **Interactions**: WP-63 … 72 (WP-65 adds an owning generation instruction for the adaptive driver; plan
  §3 of `results/WP-62/plan.md`), WP-73 (cross-call data keys), WP-80 (grid evaluation reads the grid's
  domain / node families).
- **Result** (summary `summaries/WP-89-grid-defining-attributes.md`): new public `SGCoreAttributes`
  (`grids/sparse_grid_core_attributes.{hpp,cpp}`; owner's name) = domain, node families, count functions,
  boundary offset + their getters / setters / helpers; `SGGenInstr : SGCoreAttributes` keeps the `gen*`
  virtuals; grids store `const SGCoreAttributes` (`getCoreAttributes()`; Python returns a copy);
  `clone()` + `getGenInstr()` removed; grids no longer depend on the instruction or its `LvlMIVec`.
  In-session additions (owner): `SGCoreAttributes::operator==`, pure-virtual `SGGenInstr::operator==`
  (`typeid` + attributes + `maxLvl` / downwards closure), public `MIVec::operator==` (sequence), all in
  Python. Bitwise unchanged (146 cases, 1 / 16 t), reduced e2e 1.002x (noise), memory 1.000 (0 flags),
  refcheck = known WARN; no protected patch.
- **Status**: accepted (2026-11-28, 624acb583).

## WP-90 — `NodeStorage`: central lazy node storage replacing the `NodeTable`s — analysis + design with the owner, then implementation plan (owner 2026-11-28; design exploration)
- **Source**: owner 2026-11-28 (third preparation step for the dimension-adaptive refinement).
  **Placement**: owner — next WP (before WP-74).
- **Character**: analysis + architecture design, **interactive**: overview of the code base → design →
  present it to the owner and get approval in-session → write the implementation plan for the next
  WP(s). Questions, counter-proposals, problems / caveats explicitly encouraged by the owner. No
  library changes kept (prototypes / measurements in `results/WP-90/` or a scratch build).
- **Owner's requirements** (2026-11-28, condensed; quote the original in the prompt):
  1. A `NodeStorage` stores **all kinds of nodes** the module needs, in particular those of the grids
     (`SparseGrid`, `DeltasSparseGrid`, `TensorGrid`, `TensorGridView`, …). Main operation: **query
     nodes for some arguments**. Independent of levels and dimensions: arguments such as the
     `NodeFamily`, number of nodes, include boundary, regular vs. delta, …. Grids and other concepts
     reference their nodes in it (e.g. `std::span`).
  2. **Lazy**: a line is generated on its first query.
  3. **Deletion modes** per stored line: delete when no longer used by anyone, or keep until explicitly
     deleted (e.g. `NodeStorage::clear()`). Mode from three thresholds: storage attribute (1) "do not
     delete if not more than x nodes", storage attribute (2) "always delete if more than x nodes and no
     longer in use", per-`NodeFamily` suggestion (3) "always keep if no more than x nodes";
     mode decided by `min{max{(1), (3)}, (2)}`. Session may suggest changes / additions; **simplicity
     (internal and for users) over a sophisticated retention system**.
  3a. (owner 2026-11-28, follow-up) Nodes **with and without boundary** can live in the **same memory**:
     the storage hands out views that include or exclude the boundary nodes (e.g. boundary nodes at the
     ends of a line → the inner view is a sub-span).
  3b. (owner 2026-11-28, follow-up) **Minimum**: one static, global `NodeStorage` instance that everyone
     uses. **Nice-to-have, low priority**: custom storages (the user passes a `NodeStorage` at grid
     construction, e.g. `SparseGrid`; default = the global one) — only if possible without complex /
     extensive machinery and without runtime / memory costs.
  4. Analyze every current way nodes are stored (`NodeTable`s etc.); rewrite them for the new system.
     **Clean, flawless integration** is very important; changes and full rewrites of parts are
     acceptable and partly intended (`NodeTable` most likely removed).
  5. The use cases matter as much as the storage: **owning grids** (no views) count as owning users of
     their nodes; their connection to their nodes depends on nothing external except the
     `NodeStorage` (they stay independent objects, as today).
- **Facts for the session** (master; verify in code): storage since WP-18 = two `NodeTable`s per grid
  (unit [0,1] + domain, one `DataVector` row per (dim, level), rows shared by dimensions with equal
  family + count function, row = `firstRowOfDim[dim] + lvl`); domain nodes via `tools::mapToDomain`
  (bitwise the points of all operators and the source-function cache keys → values must stay bitwise);
  views hold raw row pointers; consumers keyed by unit rows: `QuadWeightTable`, `DSGQuadIndex`
  (cross-call cache, `memoryBytes()`), `DSGGlobalInterpIndex` (still regenerates regular SG nodes,
  hygiene D5), DSG lin-interp index; `NodeFamily` singletons, identity = pointer (WP-88);
  `SGCoreAttributes` (WP-89) = domain, families, count functions, boundary offset.
- **Questions the design must answer** (seed list): ownership / lifetime (grid holds a handle / shared
  ownership of lines and of the storage; global instance: static-initialization / destruction order vs. grids with static lifetime; optional custom storage per grid; Python lifetime);
  domain nodes (stored lines with the interval as an argument vs. unit lines + mapping; WP-58 sharing
  on [0,1]); delta lines vs. regular lines for nested families (slices of one line?); exact meaning of
  the threshold formula (which threshold, ≤ vs. <, defaults, per-family values); thread safety of lazy
  generation and release (concurrent queries; operator hot paths must not lock or touch reference
  counts); hot-path access (spans → hoisted raw pointers; WP-18 lessons); growth for refinement (no
  reallocation of referenced lines); grid equality / copies; cross-call operator data keyed by lines;
  memory reporting; Python exposure (replacement for `getUnitNodeTable()` / `getDomainNodeTable()`);
  tests (portability rules) and benchmarks (generation, memory, operator neutrality) for the
  implementation WPs.
- **Interactions**: WP-58 (domain rows sharing unit rows; likely subsumed → the plan says so), WP-60
  (weight rows shared via unit rows; key changes), hygiene D5 (`DSGGlobalInterpIndex` nodes), WP-73 /
  WP-82 (cross-call data and its retention semantics — keep the two concepts consistent), WP-80 (grid
  evaluation reads the grid's nodes), WP-63 … 72 (refinement: growing grids, plan
  `results/WP-62/plan.md`), WP-74 (DSG lin. interp. kernels read node rows; the order of WP-74 and the
  implementation WP is a plan question).
- **Deliverables**: `results/WP-90/inventory.md` (all current node storage / consumers), `design.md`
  (architecture, API sketch, decisions with the owner's answers quoted), `plan.md` (implementation
  WP(s): scope / files / tests / benchmarks / dependencies / risk, WP-62 plan format), optional
  prototypes / measurements, summary.
- **Functional change**: none in this WP. Implementation WP(s): new public `NodeStorage`, removal of
  `NodeTable`, changed grid node accessors and the integration rewrite agreed in principle (owner
  2026-11-28); concrete API per the approved design.
- **Result** (summary `summaries/WP-90-node-storage-design.md`; `results/WP-90/{inventory,design,plan}.md`,
  prototypes `proto/`): design approved in-session — lines keyed by `(NodeFamily*, nInner,
  nInnerCoarser, interval)` (level-free; `nInnerCoarser > 0` = delta line), one allocation per line incl.
  the boundary nodes (inner view = sub-span), domain lines = `mapToDomain` copies, the [0, 1] key returns
  the unit line (subsumes WP-58); users hold `shared_ptr` handles (`NodeLine`), views raw pointers;
  storage keeps `{weak, retained}` per key; unit lines retained iff `nStored ≤ min{max{K, S_f}, R}`
  (K = 4096, R = 2^20, built-in S_f = 0), domain lines never retained; `clear()` drops only the
  storage's references; never-destroyed global instance + optional custom storage per grid
  (`NodeStorage&`). Prototype: bitwise node facts 12.6 M nodes / 0 mismatches; stress 50 / 50 runs at
  16 t + 3 / 3 TSan clean; lookup of 14 existing lines 5.0 µs; cold cc d2 L20 unit lines +1.3–3.7 ms
  vs. a plain loop. Estimated effects: memory −32 MiB on both `quad/sg/*/b0/d2/L20`, −1 MiB
  `quad/dsg/equi-exp/b0/d3/L16`; generation −4 … −7 ms sg d2 L20; operators neutral. Plan: WP-91 → 92
  → 93 before WP-74 (owner 2026-11-28: accepted, placed next).
- **Status**: accepted (2026-11-28, fd9163a3b).

## WP-91 — `NodeStorage` core: lazy shared node lines + count-based delta API (from WP-90; owner 2026-11-28; architecture / API)
- **Source**: WP-90 plan §2 / §3 (`results/WP-90/plan.md`; design `results/WP-90/design.md`, approved by
  the owner in-session). **Placement**: owner 2026-11-28 — next (WP-91 → WP-92 → WP-93 → WP-74).
- **Scope**: public `NodeLineKey` (+ hash), `misc::NodeLineData`, `NodeLine` (handle), `NodeStorage`
  (lazy batch queries; parallel generation of the own lines with per-line `exception_ptr`, rethrown
  after the region; wait only after the own lines; retention `min{max{K, S_f}, R}` for unit lines,
  domain lines never retained; `clear()` keeps in-use lines valid and findable; threshold setters
  re-classify; `nLines` / `nRetainedLines` / `memoryBytes`), `getGlobalNodeStorage()` (never
  destroyed); `NodeFamily`: delta generators by counts `genDeltaNodes*(nInner, nInnerCoarser, …)` +
  `getSuggestedKeepThreshold()` (default 0); the one library caller of the delta API
  (`tools/sparse_grid_generation/node_table_generation.cpp: genRow`) adapted; umbrella header; SWIG
  (`NodeLineKey`, `NodeLine`, `NodeStorage`, getter, changed `NodeFamily` methods; Python
  `NodeStorage()` with keyword thresholds, `NodeLine.nodes(includeBoundary)` → `DataVector` copy, `clear`,
  `nLines`, `nRetainedLines`, `memoryBytes`, threshold getters / setters). Grids still use `NodeTable`s.
- **Files**: new `node_storage/{node_line_key,node_line_key_hash,node_line,node_storage,
  node_storage_getter}.{hpp,cpp}`, `miscellaneous/node_storage/node_line_data.hpp`; changed
  `node_families/*` (incl. the missing banner of `node_family.{hpp,cpp}`), `node_table_generation.cpp`,
  `sgpp_combigrid.hpp`, `combigrid.i`, `constants.hpp` (`constants::node_storage`: K = 4096, R = 2^20).
- **Implementation notes** (plan §3): start from `results/WP-90/proto/node_storage_proto.hpp` (not
  from scratch), but generate directly into the line buffer (span overload of the generators or a
  `DataVector` buffer) instead of copying; own lines largest first; one lock pass per batch (mark
  created lines in the batch vector instead of the prototype's `unordered_set`); keep the
  `MIN_NODES_FOR_CONCURRENCY` gating; document the batch semantics (duplicate keys share one line; a
  batch from inside an OpenMP region generates serially). **Deadlock rule** (prototype v1 hung): the
  generation never queries the storage or waits; domain lines are mapped from phase-1 handles.
- **Tests**: new `node_storage_test`: lazy generation; bitwise == family generators (regular, delta,
  boundary / inner views, 3 families, levels 0–20); level-0 delta == regular (same object); [0, 1]
  domain key → the unit line object; shifted interval == `mapToDomain` bitwise; retention boundaries
  (n = T retained, T + 1 released; K vs. S_f vs. R via a test family with S_f > 0; domain lines never
  retained); `clear()` keeps in-use lines valid / findable; setters re-classify; handles outlive a
  destroyed custom storage; non-nested delta key throws and leaves the storage usable (also from the
  parallel path); concurrency stress (16 `std::thread`s, prototype driver as a Boost test, small
  sizes, thread count from the machine). Adapted: `delta_node_families_test` (count API). TSan run of
  the stress test (no OpenMP, `results/WP-28/tsan.sh`-style); ASan run. Python: `SG_PYTHON=1` build +
  WP-50-style checks.
- **Benchmarks**: new micro (`perf_micro.cpp`): `micro/node_storage/lookup_hit/{d20L6,d2L20}` (batch of
  existing lines), `micro/node_storage/cold/{cc,equi}/d2L20` (16 t) vs. `micro/gen/sg/*` today;
  refcheck (`nodeChecksum` bitwise: delta API change) + `ab e2e '^quad/dsg/'` (neutral).
- **Expected gain**: none (architecture); judged suite neutral. **Memory**: none yet.
- **Risk**: low–medium (concurrency; public `NodeFamily` change). **Functional change**: agreed (owner
  2026-11-28, WP-90 design): new public classes, `NodeFamily` delta API by counts.
- **Dependencies**: WP-90 accepted. **Status**: accepted (2026-11-29, commit pending; summary
  `summaries/WP-91-node-storage-core.md`).

## WP-92 — Grids + consumers on `NodeStorage`, `NodeTable` removed (from WP-90; owner 2026-11-28; architecture / API)
- **Source**: WP-90 plan §2 / §3. **Placement**: owner 2026-11-28 — after WP-91.
- **Scope**: `SparseGridBase` holds `misc::GridNodes` (lines, unit / domain slots `{ptr, n, line}`,
  `firstSlotOfDim`, `maxLvl`, `NodeStorage*`); grid generation = de-duplicated key batch → slots
  (regular `(f, func(l), 0, I_dim)`, boundary view iff `l ≥ offset`; delta `(f, func(l), l > 0 ?
  func(l − 1) : 0, I_dim)`, boundary view iff `l == offset`; one `getLines` for unit and one for domain
  keys; [0, 1] domain slots = unit lines); constructors `SparseGrid` / `DeltasSparseGrid(genInstr,
  NodeStorage& = getGlobalNodeStorage())`; accessors `getUnitNodes` / `getDomainNodes` / `nNodes` /
  `maxLvl` / `getNodeStorage` replace `getUnitNodeTable` / `getDomainNodeTable`; `TensorGridView` +
  `TensorGridCTDataIterator` read the slots (`nodeVectorInDim` removed; textbook helpers on spans);
  `computeMetaValues` from the slots; `QuadWeightTable` keyed by (line, boundary choice); `DSGQuadIndex`
  `maxLvl`; `DSGGlobalInterpIndex` regular lines from the storage (hygiene **D5**);
  `DSGLinInterpIndex::collectDeltaNodes` from `getUnitNodes`; remove `NodeTable`,
  `node_table_generation.*`, dead `extensive_sparse_grid*` / `fast_quadrature.cpp` (hygiene **D2**);
  SWIG (constructor overloads + keep-alive, accessors, `getNodeStorage`); docs (CLAUDE.md §2 / §6 —
  add "a custom `NodeStorage` must outlive its grids", "views point into the grid's lines; a
  `TensorGrid` copy holds its own references" — module reference, python-bindings, Doxygen).
  `operator==` semantics unchanged. Slots never outlive `lines_` (members of the same grid).
- **Files**: new `miscellaneous/grid_nodes/{grid_nodes,node_slot}.{hpp,cpp}`,
  `tools/sparse_grid_generation/grid_node_generation.{hpp,cpp}`; changed `grids/*` (minus
  `node_table.*`), `miscellaneous/iterators/tensor_grid_ct_data_iterator.hpp`,
  `miscellaneous/data_contexts/{quadrature_weight_table,deltas_sparse_grid_global_interpolation_index,
  deltas_sparse_grid_linear_interpolation_index}.*`, `tools/operators/quadrature/
  deltas_sparse_grid_quadrature_tools.cpp`, `operators/textbook/*`, `constants.hpp`, `combigrid.i`,
  tests, `perf_micro.cpp` (unprotected), docs (≈ 70 files like WP-18). Protected files: none change
  (`perf_e2e.cpp` / `perf_reference.cpp` use only kept accessors).
- **Tests**: pin first (pass on unchanged code): `grid_storage_pinning`, `sparse_grid_core_attributes_test`,
  `grid_outlives_generation_instruction_test`, operator / kernel pinning suites, caching tests
  (evaluated points). Rewrite `sparse_grid_storage_test` on the new accessors: unit nodes == family
  bitwise, domain == `mapToDomain`(unit), [0, 1] domain nodes **are** the unit lines (same pointer),
  shifted not; slots per dim incl. mixed families / unequal intervals / offsets 0 / 1 / 2 / d = 1 /
  empty MI set; SG and DSG of one family share lines, two SGs with different offsets share; grid nodes
  valid after `clear()`; a grid on a custom storage uses only that storage; views == copies;
  `QuadWeightTable` rows == today's bitwise; `DSGGlobalInterpIndex` nodes == old regenerated nodes
  bitwise; concurrent grid construction from several `std::thread`s (overlapping families) → identical
  results; Python checks (accessors, custom-storage keep-alive, `getNodeStorage().nLines()`); ASan.
- **Benchmarks**: refcheck (1 / 16 t, bitwise, `nodeChecksum`); **full** `ab e2e` + `expensive/`
  (expect `MEM−` on both `quad/sg/*/b0/d2/L20` ≈ −32 MiB, `quad/dsg/equi-exp/b0/d3/L16` −1 MiB;
  generation −4 … −7 ms there); micro `gen/*`, `micro/dsg/row_loop/*`, `micro/interplin/sg/*` d2 (view
  access), `micro/interp/global_tg/*`.
- **Expected gain**: memory as above (sg d2 L20 ≈ −9 % RSS equi, −4 % cc); runtime neutral.
- **Risk**: medium–high (lifetime / dangling slots, hot-path access, bitwise nodes, Python, size).
  **Functional change**: agreed (owner 2026-11-28, WP-90 design): accessors replaced, `NodeTable`
  removed, constructors take an optional storage.
- **Retention vs. e2e** (WP-90 feedback): later samples of an e2e case find the small lines (≤ 4096
  nodes) retained → generation < 0.1 ms optimistic; report if it is visible. No harness change here:
  owner 2026-11-28 → WP-95 (after the refinement).
- **From WP-91** (summary, accepted 2026-11-29): names as implemented — `NodeFamily::getSuggestedNodeStorageKeepThreshold()`,
  `constants::node_storage::MIN_NODES_FOR_CONCURRENCY` (also used by the `NodeTable` generation until this WP),
  delta generators `genDeltaNodes*(nInnerNodes, nInnerNodesOfCoarserSet, …)` (equi / CC nested iff
  (m + 1) | (n + 1); cheb1 only (n, 0) / (n, n)), span overloads `genNodesWithoutBoundary(n, std::span<double>)`
  (pure virtual) with `using NodeFamily::gen…` lines in the three families; internal
  `miscellaneous/node_storage/node_storage_entry.hpp`; SWIG `combigrid.i` has a wrapper-local alias
  `namespace constants = sgpp::combigrid::constants` for default arguments. Lookup of existing lines
  247 ns / key (3.46 µs per d20 L6 batch); cold d2 L20 at 16 t: cc 43.4 ms / equi 3.8 ms vs. today's
  `gen/sg/cc/b0/d2/L20` 63 ms.
- **Added scope (owner 2026-11-29)**: remove the in-place `base::DataVector& out` overloads of the
  `NodeFamily` generators (`genNodes*(n, DataVector&, …, startIdx)`), keep the span and out-of-place
  variants; **no rename** of the virtuals (the `using` lines stay). Python loses the in-place `DataVector`
  variants (document in `python-bindings.md`).
- **Candidate (from WP-91, session decides after measuring)**: cold sg d2 L20 generation is bounded by the
  single largest line (2^21 + 1 nodes on one thread: 43 of 63 ms at 16 t); generating one line in
  parallel chunks would cut it to a few ms. Keep it generic (no special path per family) or report it as
  a follow-up.
- **Dependencies**: WP-91 (accepted). Merges WP-58 (dropped) and hygiene D2 / D5. **Status**: **accepted**
  (owner 2026-11-29, commit pending; summary `summaries/WP-92-grids-on-node-storage.md`).
- **Result**: nodes bitwise (146 reference cases, 1 / 16 t); suite 35.983 → 35.897 s (1.002x, noise),
  `expensive/` 1.002x; `MEM−` sg equi d2 L20 131.3 → 102.2 MiB, cc-uq d2 L20 199.2 → 178.7 MiB; `MEM+`
  interplin/dsg b1 d2 L16 +0.9 MiB; generation sg equi d2 L20 2.4x, cc 1.2x, dsg d3 L16 1.6x. Costs:
  `quad/sg/cc-uq/b0/d2/L20` operator 0.933 (uq only, cause unknown → WP-96); small shifted grids generation
  +10 … 95 µs (→ WP-97); parallel chunks for one large line not done (→ WP-98). As implemented:
  `misc::SGNodes` (`miscellaneous/sparse_grid_nodes/`, slots `misc::NodeSlot {nodes, nNodes, line}` 16 B,
  `firstSlotOfDim`, `maxLvl`, `NodeStorage*`; no default constructor), `getSGNodes()`,
  `tools::sparse_grid_node_generation::genSGNodes` (one `getLines` batch), protected base constructor
  `SparseGridBase(coreAttributes, mis, deltaNodes, nodeStorage)` (owner in-session: no `setStorage()`);
  `TensorGridView` still 32 B.

## WP-93 — `TensorGrid` on line handles (from WP-90; owner 2026-11-28; architecture / API)
- **Source**: WP-90 plan §2 / §3. **Placement**: owner 2026-11-28 — after WP-92, before WP-74.
- **Scope**: `TensorGrid` = per dimension `NodeLine` + boundary choice + cached pointer / count;
  constructors `TensorGrid()` and from `(std::vector<NodeLine>, boundary choice per dim)`;
  `TensorGridView::toTensorGrid()` shares the grid's lines (view gets a cold `const NodeLine*`,
  32 → 40 B); raw-node constructors removed; node API = the view's (`nGPInDim`, `nodesInDim`,
  `nodeSpanInDim`, `getNodesPerDim()` by value, `getGPCntPerDim`, `getGridPoint`); grid-point iterators
  on a per-dimension pointer array; SWIG (constructors; `getNodesPerDim` name unchanged).
- **Files**: `grids/tensor_grid.*`, `grids/tensor_grid_view.*`, `miscellaneous/iterators/
  tensor_grid_iterator.hpp`, `miscellaneous/tensor_grid/*`, `combigrid.i`,
  `tests/operators/quadrature/delta_quadrature_test.cpp`, `tests/grids/tensor_grid_iterator_test.cpp`,
  `perf_micro.cpp` / `perf_interp_sol.hpp` / `perf_interp_explore.cpp` (unprotected), docs.
- **Tests**: pin first: `tensor_grid_iterator_test`, `toTensorGrid` / `toTensorGridCTData` tests in
  `sparse_grid_storage_test`, `delta_quadrature_test`; new: a `TensorGrid` from a view shares the
  lines (same pointers, outlives the grid), iterators yield the same points in the same order (golden
  list incl. d = 1, inner-only and boundary dims), `getNodesPerDim()` == the view's; Python
  `getDomainTensorGrid(i).tensorGrid.getNodesPerDim()` unchanged values.
- **Benchmarks**: micro `micro/interplin/sg/equi/b1/d2/*`, `micro/interp/global_tg/*`,
  `micro/dsg/row_loop/*` (view 40 B; WP-18: by-value views +15 % at d2) + `ab e2e '^(interp|interplin)/'`.
  **Fallback**: if a kernel loses, keep the view at 32 B and offer `toTensorGrid()` through
  `TensorGridCTDataView` / the grid (which holds the handles).
- **Expected gain**: none (architecture). **Risk**: low–medium (view size on hot paths, Python API of
  `TensorGrid`). **Functional change**: agreed (owner 2026-11-28, WP-90 design).
- **From WP-92** (accepted 2026-11-29): grids hold `misc::SGNodes` (`getSGNodes()`): per (dim, level) unit /
  domain `misc::NodeSlot {nodes, nNodes, line}` (16 B; `line` = the `NodeLine` the slot points into),
  `firstSlotOfDim`, `maxLvl`; `TensorGridView` (32 B) and `TensorGridCTDataIterator` read the slots;
  `nodeVectorInDim` removed (textbook helpers on spans). On [0, 1] domain slots point into the unit lines.
  The handles a `TensorGrid` copy needs are reachable through the slots' `line`. The row-loop micro
  `micro/dsg/row_loop/equi/b0/d10/L7/s256` is bimodal (op-cache placement, 124 vs. 200 ms per sample) →
  judge it with many rounds / processes.
- **From WP-99** (accepted 2026-11-29): `misc::SGNodes` → `misc::SGNodesHandler` (`getSGNodesHandler()`,
  member `nodeHandler_`, files `sparse_grid_nodes_handler.*`); `misc::NodeSlot` removed — a slot is a
  `std::span<const double>` (16 B); the line of each slot is in parallel arrays of the handler
  (`unitLineIdx` / `domainLineIdx` + `lines()`); `firstSlotOfDim()` / `unitSlots()` / `domainSlots()` return
  spans; `TensorGridView::nodesInDim` returns a span (`nodeSpanInDim` and the pointer variant are gone);
  the view keeps its raw-pointer members (owner: point 3 left as is). Line access for `toTensorGrid()`: a
  cold `const SGNodesHandler*` in the view (32 → 40 B) + the handler's line indices. `DSGLinInterpIndex` /
  `DSGGlobalInterpIndex` hold a `const SGNodesHandler&` (grids immovable). LTO placement: WP-99 found that
  `quad/dsg/` moves ±3 % with the row loop's LTO partition (`endbr64`, 16 B) → judge `quad/dsg/` shifts via
  instruction counts / op-cache misses (WP-100 pending).
- **Dependencies**: WP-92, WP-99 (accepted). **Status**: accepted (owner 2026-11-30; summary
  `summaries/WP-93-tensor-grid-line-handles.md`; results in HISTORY.md).

## WP-94 — `InterpolationMethod::basisValues` on spans (from WP-90; public interface)
- **Source**: WP-90 summary, follow-ups (plan §6).
- **Location**: `InterpolationMethod::basisValues(pos, const std::vector<double>&, …)` (public virtual,
  WP-45); SG global interpolation's `fillBasisValues` copies the nodes of every TG and dimension into a
  vector per call.
- **Hypothesis**: a `std::span<const double>` signature removes the per-TG-per-dimension copy on the
  SG global-interpolation hot path (nodes then come straight from the storage lines).
- **Expected gain**: unsized (copy share of `interp/sg` unknown → measure first). **Risk**: low;
  public interface change (user interpolation methods), SWIG.
- **From WP-92** (accepted 2026-11-29): `DSGGlobalInterpIndex` takes its regular unit lines from the storage
  but still copies them into `std::vector`s for `basisValues` → with spans it could hold `NodeLine`s
  (completes hygiene D5; `memoryBytes()` drops by the copies).
- **Dependencies**: WP-92 (accepted). WP-102: before WP-110 (R7).
- **Decision** (owner 2026-12-18, option (a)): span signature `std::span<const double>` for the nodes of the public
  virtual `basisValues` (user subclasses adapt; SWIG checked); **Type**: refactoring / clean-up — success = cleaner API
  (no per-TG-per-dimension node copy in SG `fillBasisValues`, `DSGGlobalInterpIndex` holds `NodeLine`s instead of
  vector copies, hygiene D5 done), performance neutral or better, results bitwise; the copy share of `interp/sg` is
  measured in-session. RP-8 follows later, before the next optimization WP. Owner in-session (2026-12-18): extended to `interpolate`
  (both overloads) and `hasTrivialResult`; unused value-type helpers removed. **Status**: **accepted** (2026-12-18;
  14519d76d): suite 1.010x, `expensive/` 1.000x, bitwise; SG basis-value fill cc 1.09–1.47x, DSG index build 1.06–1.13x;
  copy share of `interp/sg` 0.005 % (cc d8 L2) … 0.1 % (cc d2 L12), 0.9 % (cc d2 L4); memory 1.000 (1 MEM−: d2 L12 −4 %,
  the per-thread node scratch), kept DSG index −3.5 … −19 %. Costs: micro `barycentric_1d/opt_cc/n9` 0.984 (+0.5 ns; GCC
  no longer inlines `hasTrivialResult` into the scalar `interpolate`, which no operator calls), `basis_values_sg/equi`
  0.990 (placement: branch aliasing in libm `log`). User subclasses must adapt their override signatures; braced lists
  no longer convert. Follow-ups: WP-07 (generic weights), WP-110 note, hygiene AE, Docs AA.

## WP-95 — Benchmarks after the dimension-adaptive refinement: refinement cases + `NodeStorage` reset per e2e sample (owner 2026-11-28; benchmark / measurement)
- **Source**: WP-90 summary, feedback; owner 2026-11-28: "solve the problem introduced to the benchmarks
  by the new global nodes caching after the dimension-adaptive refinement was implemented because this
  would also require new benchmark cases covering it, so it would make sense to have a work package for
  these benchmarking matters."
- **Placement**: owner — **after the dimension-adaptive refinement** (WP-63 … 72, at least the first
  usable release WP-63 → 64 → 65 → 68); unranked otherwise. WP-102 (owner order): after WP-108 (R5), before WP-109 (R6).
- **Problem 1 (retention)**: the e2e harness re-creates the grid per sample in one process → since
  WP-91 / 92 the global `NodeStorage` keeps small lines (≤ K = 4096 nodes; more for families with a
  suggested keep threshold S_f > 0) alive between samples → later samples' generation is warm, the
  generation metric optimistic (< 0.1 ms with the built-in families; grows with retained / expensive
  families and with refinement, which re-queries lines step by step). Options for the session: per-sample
  `getGlobalNodeStorage().clear()` (cold every sample), a separate cold / warm metric, or a per-case
  custom storage; the cost of the reset itself must stay outside the timed region.
- **Problem 2 (coverage)**: judged-suite cases for the refinement (driver of WP-65 and later parts: e.g.
  quadrature driver at high d with cheap and `expensive/` integrands, step-wise growth, warm vs. cold
  storage / caches); reference cases (`perf_reference`) if the results are deterministic. WP-62 / WP-63 …
  72 feature benchmarks (`perf_adaptive.cpp`, unprotected) are the starting point.
- **Protected files**: `perf_e2e.cpp`, `perf_reference.cpp`, `perf.py`, reference results / tolerances —
  changes by patch, the owner applies and rehashes (procedure of WP-76).
- **Tests / checks**: A/A of the existing cases before / after the harness change (old cases' numbers
  comparable; generation metric shift reported), refcheck unchanged for old cases, new cases stable
  (noise per README).
- **Expected gain**: none (measurement quality, coverage). **Risk**: low (benchmarks only); history
  break of the generation metric → document.
- **From WP-92** (accepted 2026-11-29): visible in the 1-t micro `gen/*` numbers (repeated constructions find
  small unit lines retained); e2e generation of the large cases unaffected.
- **Dependencies**: WP-91 / WP-92 (storage), WP-63 … 72 (refinement). **Status**: planned · owner-placed
  (after the refinement).
- **From WP-122** (accepted 12-13): refinement hot spots (`micro/dim_adapt_ref/refine_steps10` d100): grid's per-step
  sort ≈ 24 % (`largestFirstOrder` + `radixKeys` + `isTailSumLex`), meta pass 10 %, closure inserts ≈ 8 %, engine point
  counts 5.7 %. Candidates once judged cases exist: merge-based re-sort (old order + sorted new MIs; owner 12-08: "not
  planned" → open decision), v6 (grid keeps point counts: `refine_steps10` 1.07–1.10x, but DSG generation 16 t
  0.76–0.81x from first-touch of later allocations, 4 MEM+; a `SparseGrid`-only hand-over needs a per-type switch).
  Refinement test suites ≈ 4.5 s debug (`matches_reference…` 2.8 s). Micro `reconstruct` renamed `refine_adds_nothing`.
- **Owner 2026-12-14 (procedure, replaces the master's "small set" proposal)**: the session **proposes** an extension of
  the benchmark suite for the dimension-adaptive refinement covering **cheaper and more expensive source functions**;
  the owner and the session then **decide together in-session** what goes into the suite; only then is it implemented
  (protected files by patch, the owner applies and rehashes). **Type**: exploration + implementation of the agreed
  cases (benchmark / measurement) — success = proposal (cases, metrics, rationale, run time, noise / stability numbers,
  reference cases if deterministic) agreed with the owner, the agreed cases added, the `NodeStorage` retention problem
  solved, old cases comparable (A/A), refcheck unchanged for old cases.
- **From WP-108** (accepted 2026-12-14): `perf_dimension_adaptive_refinement` (unprotected; 74 scalar + 48 vector cases:
  gain / product, cheap / c1us, plain / cached, d10 … d100) is the natural source of the judged refinement cases; it is
  outside `perf.py` snapshots today — WP-108 A/B'd it with `results/WP-108/tools/ab_dar.py` (interleaved), which becomes
  unnecessary once refinement cases sit in the e2e harness. Refinement A/Bs at 16 t
  are sensitive to libgomp spin-waiting next to serial engine code (0.991x default vs. 0.998x passive): judged runs keep
  the default policy (what users get); report the passive number where differences are small. Tests / examples read
  `getIntegral()[0]` (now a `DataVector`).
- **Result** (accepted 2026-12-14; summary `summaries/WP-95-refinement-benchmarks.md`, decisions `results/WP-95/decisions.md`):
  12 e2e cases — `refine/` (cheap: gauss d100 10 steps / one call / no boundary nodes, osc d50, cont d2 / d5 deep levels)
  and `refine/ expensive` (E1–E5 c1us / c100us incl. cached, V1 vector m4) — with own sum lines (not in the suite sum),
  metrics `refine` + recorded `indicator` / `engine` / `update`; 9 reference cases; per-run `NodeStorage` reset. SG only:
  DSG refinement cases with WP-109. **Status**: accepted.

## WP-99 — Clean-up / simplification after WP-92 (owner 2026-11-29; refactoring / API)
- **Source**: owner 2026-11-29, points noticed while reading WP-92's top-level code. **Placement**: owner —
  next, before WP-93.
- **Procedure** (owner): (1) analyse the relevant code, form an opinion on each point, propose a plan per
  point (counter-proposals welcome) and agree it with the owner in-session; (2) implement the agreed plan.
- **Owner's points** (verbatim in substance; `GridNodes` = WP-92's working name of `misc::SGNodes`):
  1. Rename `SGNodes` → `SGNodesHandler`, the `SparseGridBase` member → `nodeHandler_`.
  2. Why do `firstSlotOfDim()`, `unitSlots()`, `domainSlots()` return raw pointers instead of a reference /
     `std::span`? (→ point 6)
  3. `TensorGridView::firstSlotOfDim_` / `slots_`: pointers → references?
  4. Replace `misc::NodeSlot` with a `std::span`.
  5. Remove `double* TensorGridView::nodesInDim`, keep only the `std::span<const double>` variant
     (`nodeSpanInDim`), renamed to `nodesInDim`.
  6. `SGNodes::firstSlotOfDim()` / `unitSlots()` / `domainSlots()` return a `std::span` (or similar).
  7. Simplify `DSGLinInterpIndex::collectDeltaNodes`.
- **Constraints to weigh**: `TensorGridView` is passed by value on hot paths (32 B; WP-18: larger by-value
  views cost up to +15 % at d2) and must stay copy-assignable where it is stored / iterated (reference
  members delete assignment); WP-93 plans to reach each dimension's `NodeLine` through the slot's `line`
  (view 32 → 40 B, `toTensorGrid()` shares lines) → point 4 must keep a path to the lines (e.g. in
  `SGNodes`, indexed like the slots); SWIG (`TensorGridView` / accessors exposed? `%extend` forwarders);
  naming conventions (CLAUDE.md §5), one type per file, methods ≤ 30 lines.
- **Benchmarks**: micro `micro/interplin/sg/equi/b1/d2/*`, `micro/interp/global_tg/*`,
  `micro/dsg/row_loop/*` (bimodal d10 case: many rounds), `gen/*`; reduced `ab e2e` cross-section of the
  interp / interplin / quad cases of WP-92 (`e2e-final.md` style); refcheck bitwise.
- **Expected gain**: none (readability / API hygiene). **Risk**: low–medium (hot-path view layout, Python).
- **Functional change**: agreed in-session per point (internal names / accessors; public `TensorGridView`
  accessor rename `nodeSpanInDim` → `nodesInDim`).
- **Dependencies**: WP-92 accepted. **Status**: accepted (2026-11-29; commit pending; summary
  `summaries/WP-99-sg-nodes-cleanup.md`).

## WP-96 — Investigation: `quad/sg/cc-uq/b0/d2/L20` operator shift + interplin/dsg b1 d2 memory after WP-92 (from WP-92; measurement)
- **Source**: WP-92 summary, gain vs. cost + follow-up 1 (WP-92 accepted 2026-11-29 with these costs).
- **Observation**: `quad/sg/cc-uq/b0/d2/L20` operator 361.3 → 378.5 ms (0.933 [0.895, 0.973] at 8 rounds;
  total 0.978, within noise). Reproduced in a standalone loop (same grid, uq formula: median 353.7 → 365.0 ms,
  n = 20), **not** with an `exp` integrand. Ruled out by WP-92: evaluated points, weight rows, TG order,
  integrand code (64-byte shift, same cache-line offset), THP, `MALLOC_MMAP_THRESHOLD_`; whole-process IPC
  1.94 vs. 1.88. Remaining candidate: placement of node / weight buffers now that the domain copy is gone (on
  [0, 1] the operator reads the 16 MiB unit line directly). Second item: `MEM+`
  `interplin/dsg/equi/b1/d2/L16/p16384` 21.4 → 22.3 MiB (r8 21.3 → 22.2; candidate: lines allocated by two
  parallel phases touch more malloc arenas).
- **Method**: per-thread timelines of the TG loop (A = WP-92-before, B = HEAD), `perf stat` / `perf c2c` /
  page-fault and cache counters on the uq case vs. an `exp` case, buffer alignment / offset
  experiments (16 MiB line vs. weight row; alias at 4 KiB / 2 MiB), malloc arena stats for the memory case.
- **Expected gain**: ≈ 17 ms on one case if a cheap generic fix exists (e.g. alignment of line buffers);
  otherwise a documented placement effect (LESSONS.md). **Risk**: low (measurement; a fix only if generic).
- **Benchmarks**: `ab e2e '^quad/sg/.*/d2/L20|^interplin/dsg/equi/b1/d2/'` (≥ 8 rounds) + micro `gen/*`.
- **From WP-99**: first check the LTO-partition mechanism WP-99 found for the DSG row loop (`….lto_priv`
  promotion → `endbr64` → 16 B shift) on the SG weighted-sum loop, WP-92-before vs. after; WP-100 measures
  placement options and may already explain / fix this case.
- **Functional change**: none. **Dependencies**: WP-92 accepted; after WP-100. **Status**: dropped (owner 2026-12-01):
  **merged into WP-100** (same placement mechanism likely); scope, method and benchmarks above move there.

## WP-97 — Grid generation of small grids: concurrency gate + domain-line cost (from WP-92)
- **Source**: WP-92 summary, follow-ups 2 and 3.
- **Location**: `NodeStorage` batch generation (`constants::node_storage::MIN_NODES_FOR_CONCURRENCY` = 2^14),
  `tools::sparse_grid_node_generation::genSGNodes` (key collection, hashing per key).
- **Observation**: small shifted-domain grids generate 10 … 95 µs slower than with `NodeTable`
  (`interp/sg/cc/b0/d2/L12` 215 → 310 µs, `interp/sg/cc/b0/d10/L2` 51 → 79 µs; ≤ 0.12 % of their totals):
  (a) domain lines are never retained → every construction re-creates them (handle + buffer allocation, lock
  pass, hashing ≈ 0.4 µs / line; key collection ≈ 3 µs at d5 L6); (b) the gate counts only the lines a batch
  must generate → cc d2 L12's two non-retained unit lines (12 290 nodes) generate serially (≈ 240 µs).
- **Options**: (b) lower the gate to 2^12 … 2^13 or gate by the largest own line / by a per-family cost
  (measure equi first: cheap nodes); (a) per-dimension de-duplication instead of hashing every key (≈ −3 µs
  at d5 L6), a cheaper storage path for domain lines.
- **Expected gain**: judged ≈ 0 (generation of small grids; realistic for many small-grid constructions,
  e.g. refinement steps). **Risk**: low. **Benchmarks**: micro `gen/*` (+ small shifted cases),
  `ab e2e '^interp/sg/cc/b0/d(2/L12|10/L2)'` (generation metric).
- **Functional change**: none. **Dependencies**: WP-92 accepted. **Status**: planned (low).
- **Status** (2026-12-01): **on hold** (owner: small optimizations only if they simplify code or achieve
  significant gains; the expected gain is too low to justify more complex code).
- **Status** (2026-12-17): **dropped** (owner 2026-12-16 in WP-128 D7: closed). The gate part is done by WP-128
  D4b (`MIN_NODES_FOR_CONCURRENCY` 16384 → 4096: sg d1 / d2 L12 generation ≈ 355 → 200 µs at 4 / 16 t); the domain-line
  part stays unaddressed (≤ 0.12 % of the small cases' totals).

## WP-98 — `NodeStorage`: one large line in parallel chunks (from WP-91 / WP-92; needs decision)
- **Source**: WP-91 candidate, WP-92 summary "Attempts not kept" (not implemented).
- **Observation**: cold sg cc d2 L20 generation is bounded by the single largest line (2^21 + 1 nodes on one
  thread: 43 of 63 ms at 16 t, WP-91); lines > R = 2^20 are never retained → every e2e sample pays it.
- **Options** (owner): (A) generic — a sub-range generator `NodeFamily::genNodes…(n, first, count, span)`
  (new virtual; public interface, user families must implement or get a serial default) used by the storage
  for lines above a threshold; (B) OpenMP inside each built-in family's generator (per family, no interface
  change; nested-parallel care inside the storage's own parallel phase). Master: (A) with a serial default
  fits "generic over dispatch lists".
- **Expected gain**: cold cc d2 L20 generation ≈ −35 … −40 ms per construction (both `quad/sg/cc-uq/b0/d2/L20`
  and refinement steps with huge lines); equi lines are cheap (3.8 ms cold). **Risk**: low–medium
  (bitwise nodes per chunk, CC cos evaluation order). **Benchmarks**: micro `gen/sg/cc/b0/d2/L20(/shifted)`,
  `ab e2e '^quad/sg/.*/d2/L20'`.
- **Dependencies**: WP-92 accepted. **Status**: needs decision (interface).
- **From WP-07** (2026-12-19): WP-136 extracts the storage's generation machinery into a template → WP-98 only after it;
  WP-136's phase 1 checks that "one value generated in parallel chunks" stays possible with the template's interface.
- **From WP-136** (2026-12-19): possible without an interface change of the template (items above a cost are generated
  outside the parallel loop, their generator opens its own region): prototype cold cc d2 L20 44 → 8.7 ms at 16 t, bitwise
  (model for CC). The `NodeFamily` question (A / B) remains the owner's.
- **From WP-138** (accepted 2026-12-20): stays independent; the virtual would go into `NodeFamilyBase` → decide / implement after WP-139b2.
- **From WP-139b2** (accepted 2026-12-23): `NodeFamilyBase` exists (`node_families/node_family_base.hpp`) → the virtual of option (A) can go there; decision (A / B) still open.
- **From WP-139d** (accepted 2026-12-24): `NodeFamilyBase` has 5 instead of 12 generating functions (virtual: `genInnerNodes(out)`, `genDeltaNodes(n, m, out)`); the
  framing with 0 and 1 lives in `node_cache.cpp`. Option (A) would add a third generating virtual next to them; decision still open.

## WP-100 — Stable code placement of hot loops under LTO (from WP-99; measurement → owner decision)
- **Source**: WP-99 summary, follow-up 1; owner 2026-11-29: add it, the session measures every option, the
  owner chooses afterwards.
- **Observation** (WP-99, `perf stat` on `quad/dsg/equi-exp/b0/d7/L10`, 16 t): instructions identical (3.414e11),
  cycles +4 %, op-cache misses 99.6 M → 167 M. The scalar `forEachGPWithGlobalWeight` (`[[gnu::aligned(64)]]`
  since WP-02) was `….lto_priv.0` before (other LTO partition than its caller → cross-partition visible →
  `endbr64`), afterwards in its caller's partition without `endbr64` → every hot loop 16 B away. All 8
  `quad/dsg/` cases 0.964–0.977 (≈ 0.39 s). Partition assignment follows the code size of the whole library →
  flips with unrelated changes (also PLAN header "Code placement", WP-02 / WP-05 / WP-52 / WP-88 / RP-4 notes).
- **Options to measure**: (F1) `-flto-partition=one`; (F2) `-flto-partition=balanced` with a fixed
  `--param lto-partitions=N` / `-flto=N`; (F3) `-falign-loops=32` (or 64) for combigrid; (S1) explicit alignment
  of the row loop in source (e.g. `asm(".p2align 5")` / a compiler-specific loop-align attribute before the loop);
  (S2) move `forEachGPWithGlobalWeight` into the TU of its only callers (fixes partition membership); combinations.
  For each: robustness = perturb unrelated code (e.g. add / remove a dead exported function, the WP-99-before vs.
  after pair) and check the row loop's address / `endbr64` and `quad/dsg/` stay put; build time (F1 serializes
  LTO); effect on the other hot loops (SG `sumOverRows`, interp kernels, `cc-uq` d2 L20 = merged WP-96 part).
- **Benchmarks**: `ab e2e '^quad/dsg/'` + a cross-section `^(quad|interp|interplin)/(sg|dsg)/` per promising
  option (≥ 5 rounds), micro `dsg/row_loop/*` over several processes (bimodality), `perf stat` instructions /
  cycles / op-cache misses, symbol addresses (`nm` / `objdump`), build time.
- **Expected gain**: average ≈ 0, possibly + 2–4 % on `quad/dsg/` if the good placement can be fixed; main value =
  stable measurements for every later DSG WP (WP-21, WP-51, WP-60, WP-44, WP-74). **Risk**: low (measurement);
  flag / build changes are adopted only after the owner's decision (`perf.py build normal` / site_scons /
  `compileNormal.sh`; the baseline keeps its own flags).
- **Functional change**: none in code; flags = owner decision (finish with the options' data, status PROPOSED or
  BLOCKED with a recommendation; implement a source option only if it is generic and measured neutral elsewhere).
- **From WP-93** (accepted 2026-11-30): second instance of the same mechanism — `forEachGPWithGlobalWeight`
  (scalar) body byte-identical (840 instructions, size 0xf47), moved by +0x3c0 (0x975c0 → 0x97980, both 64 B
  aligned); instructions per 4 samples 3.5987e9 vs. 3.5988e9, op-cache misses +10–30 %; micro
  `micro/dsg/row_loop/equi/b0/d10/L7/s256` (10 rounds) 0.846 [0.736, 0.972], cc / equi b0 d7 L10 s64 0.913 / 0.956,
  b1 d20 1.006; the build lands in the slow mode (124 vs. 200 ms per sample) more often. e2e `quad/dsg/` unchanged
  (1.000–1.002) → the micro is more placement-sensitive than e2e; the 64 B alignment alone does not fix it
  (both addresses aligned) → check what differs (op-cache set / 32 B window of the inner loop, alignment of the
  inner loop rather than the function). Pair WP-93-before / WP-93-after = another robustness test case.
- **Merged WP-96** (owner 2026-12-01; entry WP-96 = details): (a) `quad/sg/cc-uq/b0/d2/L20` operator 361.3 → 378.5 ms since
  WP-92 (0.933 [0.895, 0.973], 8 rounds; reproduced standalone with the uq integrand only, not with `exp`; ruled out:
  points, weight rows, TG order, integrand code, THP, `MALLOC_MMAP_THRESHOLD_`) — check first whether the LTO
  partition / `endbr64` mechanism applies to the SG weighted-sum loop (WP-92-before vs. after); else buffer placement
  (16 MiB unit line vs. weight rows, 4 KiB / 2 MiB aliasing), `perf stat` / `perf c2c` / per-thread timelines;
  (b) `MEM+` `interplin/dsg/equi/b1/d2/L16/p16384` 21.4 → 22.3 MiB (candidate: malloc arenas touched by two parallel
  line-allocation phases; arena stats). Fix only if generic (e.g. line-buffer alignment); else documented as placement
  (LESSONS.md). Extra benchmark: `ab e2e '^quad/sg/.*/d2/L20|^interplin/dsg/equi/b1/d2/'` (≥ 8 rounds) + micro `gen/*`.
- **Dependencies**: WP-99 accepted. **Status**: ready (prompt written 2026-11-30, on hold; owner 11-30: after D1–D9 = after WP-102;
  prompt rewritten for the merged WP-96 part). **Status**: in progress (prompt issued 2026-12-01).
- **Result** (summary `summaries/WP-100-lto-code-placement.md`, 2026-12-01): mechanism confirmed (row loop byte-identical
  apart from the entry `endbr64`; inner loop +0x91e = offset 30 mod 64 with it, +0x90e = 14 without; `endbr64` iff LTO
  promotes to `.lto_priv`). Options (`^quad/dsg/` vs. default): `[[gnu::used]]` 1.026x and pins the WP-99 flip (micro
  `row_loop` b0 d10 0.729, bimodal at offset 30); `[[gnu::nocf_check]]` 1.000x, pins today's code; asm `.p2align 5` 1.024x;
  `-flto-partition=one` 0.992x, build +70 %; `--param=lto-partitions=8` no pin; `1to1` 1.023x but 3 SG quad 0.98;
  `-falign-loops=32` 1.023x, mod 32 only; `-fcf-protection=none` 1.004x, drops CET. `[[gnu::cf_check]]` no effect on local
  functions. Merged WP-96: cc-uq d2 L20 operator identical at 1 t, the 16-t loss is idle time (fewer cycles) → documented;
  interplin/dsg b1 d2 +0.9 MiB = malloc arenas, HEAD already lower → nothing to fix. Tooling: `results/WP-100/`
  (`placement.py`, `variant.py`, A/B chains). **Status**: rejected (owner 2026-12-02: save the findings, keep the code
  unchanged; no pin / flag adopted). Revivable: the `[[gnu::used]]` / `nocf_check` pin (one attribute) if placement noise
  hampers a later DSG WP.

## WP-101 — Refresh of the WP-62 plan: notes where later WPs changed its basis (owner 2026-11-30; documentation)
- **Source**: owner 2026-11-30 (master's answer to "work before a first refinement implementation?"). The WP-62 plan
  (`results/WP-62/plan.md`, 2026-11-17) predates WP-73 / 82 / 83 / 79 / 61 / 48 / 77 / 35 / 88 / 89 / 90 / 91 / 92 / 99 / 93.
- **Scope**: **add notes only** — never delete or rewrite the original text (owner). Next to every statement
  whose basis changed (names, files, API, data structures, measured costs, required changes to existing code,
  decision rationales D1–D9, WP split §6, impact §7), add a dated, marked note (e.g. a blockquote
  `> **Update (WP-101, 2026-11-30)**: …`) saying what changed, through which WP, and what it means for the plan
  (now simpler / obsolete / still needed / new requirement). Recommendations may be commented, not replaced.
  Plus a short note block at the top of the plan (what was checked, against which commit, where the notes are).
- **Known changes to check** (from PLAN.md's WP-63 … 72 notes): renames WP-88; `SGCoreAttributes` WP-89; `NodeStorage`
  / count-based delta API / never-moving level-free lines WP-90 / 91; `SGNodesHandler` + `NodeTable` removed
  (no `setStorage`) WP-92 / 99; `TensorGrid` on line handles WP-93; cross-call operator data cache WP-73 / 82;
  cheb1 quadrature (Fejér-1) WP-83; `getQuadRule(n, includeBoundary)` + WP-84 (offset ≥ 2); compensated ordered
  combination / bitwise thread-count independence WP-61 / 48; largest-first TG order WP-77; textbook operators
  WP-79; DSG lin-interp index WP-49; expensive cases WP-76.
- **Method**: read the plan, PLAN.md's WP-62 / WP-63 … 72 entries, the listed summaries and the current code / tests
  where a note needs a fact; no source change, no benchmarks; prototypes in `results/WP-62/proto/` are not
  updated (a note may say which ones no longer build against the current API, if checked cheaply).
- **Deliverables**: annotated `results/WP-62/plan.md`; summary `summaries/WP-101-wp62-plan-refresh.md` (list of
  notes by plan section, decisions D1–D9 whose basis changed, proposed changes to the WP-63 … 72 table / new
  prerequisite WPs for the master). **Expected gain**: none (decision basis for D1–D9).
- **Ignore** the branch `optimizations-dim-adap-ref-snapshot` (owner 2026-11-30): not a source for the refresh.
- **Effort**: < 1 session. **Functional change**: none. **Dependencies**: WP-93 accepted.
- **Status**: accepted (owner 2026-11-30; plan +417 lines of notes, 0 removed; summary
  `summaries/WP-101-wp62-plan-refresh.md`; proposals → WP-63 … 72 "From WP-101").

## WP-102 — Dimension-adaptive refinement: decisions with the owner + updated implementation plan (owner 2026-11-30; interactive design session)
- **Source**: owner 2026-11-30: before WP-100, a session that presents the full current refinement plan and the
  decisions already made, answers the owner's questions, settles the open decisions together with the owner and
  updates the implementation plan accordingly.
- **Inputs**: `results/WP-62/plan.md` (+ WP-101's dated notes), `results/WP-62/{literature,progress}.md`, summaries WP-62 /
  WP-101, PLAN.md WP-62 / WP-63 … 72 (incl. "From WP-NN" notes) and the header note "Future feature".
- **Open decisions**: D1–D9 (plan §5) + WP-101 sub-decisions (D4 setup type / `NodeStorage&` / Python `genInstr()` type;
  D7 CC growth offset semantics; D8 bitwise η / stopping; naming vs. adaptive caching); scope of the first release
  (offsets ≥ 2 → WP-84), prerequisites (WP-85, hygiene O, WP-94 before A5), order / placement of WP-63 … 72, WP-95.
- **Deliverables**: decision record `results/WP-102/decisions.md` (each decision: options, evidence, owner's answer, date);
  consolidated plan `results/WP-102/plan.md` (current design, API, data structures, WP split with scope / files / tests /
  benchmarks / dependencies / risks); WP-62's plan keeps its text and WP-101 notes (only a pointer note added); summary
  with proposed PLAN.md changes (master applies them). Small cheap measurements allowed if a decision needs one.
- **Functional change**: none in code (design only). **Dependencies**: WP-101 accepted. **Effort**: 1 session (interactive).
- **Status**: accepted (2026-12-01; design). Result: decision record + consolidated plan; R0–R8 → WP-103 … 111.

## WP-103 … WP-111 — Dimension-adaptive refinement R0–R8 (from WP-102; owner 2026-11-30)
- **Owner decisions** (archived 2026-12-17): the refinement design decisions (WP-102 … WP-108, closure types, TG
  order) are in HISTORY.md "Owner decisions (archive)"; `results/WP-102/decisions.md`, `results/WP-118/plan.md` §7.
Common to all: plan **`results/WP-102/plan.md`** (read first; §2 decisions, §3 design, §5 WP table) + **`results/WP-103/plan.md`**
(architecture + exact engine / indicator interface §4, decided by the owner 2026-12-05 §8; supersedes WP-102 §3.3 / §3.6), rationale
`results/WP-102/decisions.md`, raw evidence `results/WP-62/plan.md` (+ WP-101 notes; its value store, owning
instruction, `AdaptiveCombination` API and WP split are superseded). Names: dirs / files `dimension_adaptive_refinement`
(`src/…/dimension_adaptive_refinement/`, `tools/…`, `miscellaneous/…`, `tests/…`, examples), C++ prefix `DimAdaptRef`,
method / function `refine`. Feature WPs: tests first, an example, feature benchmarks in the new **unprotected**
`combigrid/benchmarks/perf/perf_dimension_adaptive_refinement.cpp`; the judged suite stays neutral (refcheck + `ab e2e`
only where judged code is touched: WP-104). Reproducibility: nice-to-have only (owner, WP-102): deterministic sums where
easy, no guarantee, document where it does not hold (default maxBulk, `maxSeconds`). Design T (vector values) is
designed in from WP-105 on. User-defined indicators: C++ only. Order (owner): WP-100 → WP-84 → WP-85 → 103 → 104 → WP-116 → WP-117 → 105 → WP-118 → WP-119
→ 106 → 107 → 108 → WP-95 → 109 → WP-94 → 110 → 111 (WP-113 bug fix inserted before 103, owner 12-04; WP-116 TG-ordering exploration inserted before 105, owner 12-05; WP-117 = its implementation, before 105; WP-118 closure exploration + WP-119 polishing of R2's internals inserted before 106, owner 12-09). Owner housekeeping before WP-105 (done 12-05): delete the untracked
`src/sgpp/combigrid/{,tools/,miscellaneous/}refinement/` dirs + stale `tests/refinement/*.os|.lint`.

### WP-103 — R0: architecture study (autonomous; may ask the owner at any time)
- **Scope** (plan §3.6, §3.3): compare (1) in-place growth and (2) a new grid per refinement call for `SparseGrid` and
  `DeltasSparseGrid`: incremental CT coefficients (adding ℓ changes 2^{nnz(ℓ)} entries), SG "only c ≠ 0" invariant,
  WP-77 TG processing order (incremental bucket merge vs. O(nTG) recompute), `misc::SGNodesHandler` slot re-layout
  (views dangle; lines never move), cross-call operator data invalidation (WP-73 / 82), immutable DSG indices / tries
  (`DSGQuadIndex`, `CTCoeffTrie`, lin-interp fibers WP-49), `const` / thread safety, copy semantics, Python. New grid
  per call: constructor from (MIs, coefficients) or an owning generation instruction (pure-virtual `operator==` + four
  `gen*`, WP-89) without closure / `computeCTCoeffs`.
- **Deliverables**: `results/WP-103/plan.md`: recommendation (owner decides at a checkpoint), first grid type, API form
  (member `grid.refine(…)` for in-place, free `refine(grid, …)` returning a new grid; D4c), engine-state placement
  (reconstructed per call "maximal MIs = active" vs. kept with the grid), the exact engine / indicator interface (batch
  call, vector-aware, lifecycle hooks, compatibility check with the grid, `memoryBytes()`, no per-point virtuals),
  indicator vs. "Target" naming proposal, internal namespaces (`tools::dim_adapt_ref` proposed), R1's (WP-104) scope;
  summary with proposed PLAN.md updates for WP-104 … 111.
- **Measurements**: per-call cost of both variants at d = 10 / 50 / 100 on today's code (WP-62 §2.3: rebuild with closure
  + `computeCTCoeffs` 73.7 ms per step at d = 100, ≈ 114 s per run; incremental bookkeeping 10.5 / 28 / 47.5 ns per
  evaluation at d = 10 / 50 / 100). Prototypes in `results/WP-103/` only, checked against `tools::computeCTCoeffs` / the
  operators; no production source change.
- **Dependencies**: WP-84, WP-85 (owner order). **Decisions**: D4 rest (owner at checkpoints). **Effort**: 1–2 sessions.
  **Risk**: medium (design quality). **Functional change**: none (study).
- **Status**: **accepted** (2026-12-05; f71df85b4; design) · owner-placed (after WP-85 / WP-113).
- **Result** (summary `summaries/WP-103-refinement-architecture.md`, plan `results/WP-103/plan.md`, prototypes `proto/`):
  owner's checkpoint (12-05) took all recommendations: **1b** member `SparseGrid::refine(DimAdaptRefIndicator&, const
  DimAdaptRefCriteria& = {})` → `DimAdaptRefStatistics`; engine on its own set, then one protected
  `SparseGridBase::assignTensorGrids` swaps the TG state in and clears the cross-call cache (strong guarantee; views
  invalidated, node spans stay valid). Rejected: new grid per call (grids neither copyable nor movable), per-round
  in-place growth. First type `SparseGrid` (DSG index rebuild ≤ 105 ms vs. SG operator data 0.03 ms). State
  reconstructed per call ("maximal MIs = active"; SG 2.0 / 21 / 48 ms, DSG 0.8 / 5.2 / 11.3 ms at d = 10 / 50 / 100);
  kept state = R8 option. Indicator: batch call on MI indices of an engine-owned context, layout-independent, 4 hooks,
  per-MI data keyed by MI content. Namespaces `tools::dim_adapt_ref` / `misc::dim_adapt_ref`. Numbers (synthetic GG
  sets 4 892 / 17 794 / 22 033 MIs, CC, doubling, b1, 1 t): rebuild 6.2 / 195 / 727 ms vs. grid from (MIs,
  incremental coefficients) 0.18 / 1.7 / 4.4 ms; grid-free Q_ℓ = `quadrature` speed; Σ c Q needs compensated sums
  (plain double up to 2e-9 at d = 100). 18 / 18 prototype checks OK.

### WP-104 — R1: preparatory grid changes
- **Scope** (From WP-103, `results/WP-103/plan.md` §4.1 / §6): protected `SparseGridBase::assignTensorGrids(std::pair<LvlMIVec,
  std::vector<CTCoeffType>> mis, bool deltaNodes)`: replaces levels + coefficients, regenerates node slots from the
  grid's `NodeStorage`, recomputes meta values (max sizes, WP-77 TG order), clears the cross-call operator data cache;
  strong exception guarantee (`nodeHandler_` built into a local, then swapped in); constructor and it share one helper
  (slots + meta), construction path otherwise unchanged. Nothing public (`refine` comes in WP-105). Docs of
  `SparseGridBase` (view validity: views / ranges / level / coefficient / order spans invalidated; node spans of kept
  (dim, level) pairs stay valid). **Files**: `grids/sparse_grid_base.{hpp,cpp}` (judged code). Size ≈ 60 lines + tests.
- **Tests**: pinning first (`tests/grids/`, `tests/sparse_grid_generation*`); new `tests/grids/sparse_grid_assign_tensor_grids.cpp`
  via a test subclass exposing the method: assign == fresh grid of the same set (levels, coefficients, `maxLvl`, `nNodes`,
  node spans, `getMaxTGGPCnt`, `getMaxTGSumOverGPCntsPerDim`, `getTGProcessingOrder`, `operator==`, `quadrature` /
  `interpolate` bitwise) for growth (new levels, MIs turning c = 0 / ≠ 0), SG (`deltaNodes` false) and DSG (true), d = 1,
  offsets 0 / 1 / 2, non-unit domain, cheb1 + equi + CC, custom `NodeStorage`; node spans taken before stay valid;
  cross-call cache empty afterwards (`nOperatorDataBuilds` grows on the next DSG call); an exception in node
  generation leaves the grid unchanged.
- **Benchmarks**: refcheck + `ab e2e` on `mivec/` + `quad/sg/` + `quad/dsg/` (construction path; neutral expected); WP-100
  adopted no pin (owner 12-02) → read ±3 % on `quad/dsg/` as placement (`results/WP-100/placement.py`). No micro case
  (the primitive is benchmarked in WP-105's feature suite).
- **Dependencies**: WP-103 (accepted). **Decisions**: interface owner-agreed in WP-103; separate WP, not folded into R2
  (owner 12-05: clean judged-code A/B). **Effort**: < 1 session. **Complexity**: S. **Risk**: medium (judged code).
  **Status**: **accepted** (2026-12-05; f4f749d20) · owner-placed.
- **Result** (summary `summaries/WP-104-assign-tensor-grids.md`): the owner re-scoped the interface in-session (replaces
  WP-103 §4.1): `SparseGridBase` stays general (no node kind, no MI-set structure, no `deltaNodes` parameter); protected
  **virtual** `assignTensorGrids(mis)` overridden per grid type (subtypes chain to their parent's override); protected
  `(const SGCoreAttributes&, NodeStorage&)` constructor without TGs per type; public constructors = that one + own
  `assignTensorGrids` (overload chosen by `static_cast<const SGCoreAttributes&>(genInstr)`; passing the instruction
  assigns twice — CLAUDE.md §6 pitfall). Base: non-virtual `setTensorGrids(mis, SGNodesHandler)` (clears the cross-call
  cache, moves state in, `computeMetaValues()` unchanged). **Exceptions (owner: simple code over guarantees)**: checks /
  node generation throw → grid unchanged; a later exception (only `bad_alloc` in `computeMetaValues`) → grid may only be
  destroyed or assigned again; no `clearTensorGrids()`. Coefficients stay an argument. SG asserts c ≠ 0 (debug); DSG
  does not check the closure. Judged 1.001x, micro `gen/` 1.003x, memory 1.001; 9 new test cases (incl. a derived type
  with own state). Not kept: v1 (WP-103 §4.1 design, strong guarantee, bitwise), v2 (static `computeMetaValues`, strong
  guarantee), v3 (+ `clearTensorGrids()`) — all neutral; replaced for simplicity / extensibility.

### WP-105 — R2: engine core (old WP-64)
- **Scope** (plan §3.2–3.4): state reconstruction, admissibility, incremental coefficients, selection + bulk marking
  (θ = 0.5, maxBulk = 4 × threads, configurable), all criteria (`relTolerance` / `absTolerance` per output,
  `minTensorGrids`, `maxTensorGrids`, `maxEvaluations` = requested points never overshot, `maxSeconds`, `maxLevel` per
  ℓ_k), tolerance variants (i) error contributions and (ii) on the ranking value — **both implemented, owner decides
  in-session**; ask the owner: `minTensorGrids` vs. hard budgets, `maxTensorGrids` per call or total; indicator
  interface (vector-aware), statistics, `refine` API, own work-gate constant in `constants.hpp` (WP-48's gate was
  refuted), WP-77 largest-first batch order, WP-85 helper; indicator naming decided at the latest here.
  From WP-85 (accepted): helper `tools::parallel::ParallelExceptionCapture` (`run` per work item, never per point;
  `construct` for per-thread scratch; `rethrowIfFailed` after the join; hot body as a named function, CLAUDE.md §6).
- **Files**: `dimension_adaptive_refinement/*`, `tools/dimension_adaptive_refinement/*`,
  `miscellaneous/dimension_adaptive_refinement/*`, umbrella header. **Tests**: coefficients == `computeCTCoeffs` on
  random admissible sequences (d = 1 … 50); synthetic indicators (known rankings, budgets never overshot, maxLevel,
  minTensorGrids, start from complete / root-only grid, set downwards closed); exceptions at 1 / 16 t.
  **Benchmarks**: micro insert / neighbours / coefficients vs. WP-62 §2.3.
- **Dependencies**: WP-104, WP-84, WP-85, WP-116 (accepted), **WP-117** (canonical storage order; see "From WP-116"), owner housekeeping (done). **Decisions**: D1, D4, D5, D8 (done) + in-session points.
  **Risk**: medium (kernel). **Status**: **accepted** (2026-12-09; 381e0c597) · owner-placed. **Owner**: accepted, but the
  internals need polishing / simplification → **WP-118** (closure type + simplification review) → **WP-119** (implementation).
- **Result** (summary `summaries/WP-105-refinement-engine-core.md`): engine `tools::dim_adapt_ref::refine(grid, storesZeroCoeffs, …)`
  (state per call: closure + "maximal = active" in one hash pass; GG + bulk marking, ties lexicographic; candidates of a
  selected MI all-or-nothing; own node slots with one level of headroom; O(nnz) point counts); set `misc::dim_adapt_ref`
  (sparse keys + Zobrist hash, `MIKeyIndex`, `MISet` with incremental coefficients + Gray-code backward box,
  `MIRecordMap<T>`); public `SparseGrid::refine(DimAdaptRefIndicator&, const DimAdaptRefCriteria& = {})` →
  `DimAdaptRefStatistics`, `DimAdaptRefIndicator` (hooks begin / computeBatch / markedOld / end, not on exceptions;
  `memoryBytes`, `clear`, `adoptCoreAttributes`), `DimAdaptRefContext`, `DimAdaptRefBatch`, `DimAdaptRefStopReason`;
  `forEachInBatch` + gate `constants::dim_adapt_ref::MIN_BATCH_POINTS_FOR_CONCURRENCY` = 2048. Owner 12-08: budgets win over
  `minTensorGrids`; `maxTensorGrids` per call; tolerance (i) only (Σ active error contributions ≤ max(rel · root's, abs) per
  output). Engine choices: `maxLevel` bounds every component; `maxEvaluations` counts MIs added by the call (not the initial
  batch); a bounding criterion is required; indicator values ≥ 0, not NaN; empty grids rejected. Python: three types
  opaque in `combigrid.i`. Numbers (1 t, d = 10 / 50 / 100): 1.57 / 2.01 / 2.09 µs per MI; reconstruction 1.3 / 3.9 / 6.2 ms;
  refine adding nothing 2.1 / 7.1 / 11.5 ms; `assignTensorGrids` 0.48 / 6.0 / 15.9 ms, of which the canonical sort
  0.27 / 4.0 / 9.8 ms (3 / 10 / 12–16 % of a refine call); 16-t process 1.0x (WP-103's 2.4–2.7x not reproduced). Judged
  code bitwise, e2e 1.001x, memory 0.993.
- **From WP-103** (`results/WP-103/plan.md` §4.2 / §4.3 / §5, prototype `proto/engine_proto.hpp`): `SparseGrid::refine`
  member (1b) = `tools::dim_adapt_ref::refine(*this, /*storesZeroCoeffs=*/false, indicator, criteria)` +
  `assignTensorGrids`; new TG order: old grid's in order, then MIs turned c ≠ 0, then new MIs in insertion order. Context +
  batch + indicator interface as §4.2 / §4.3 (indicator independent of the grid's layout; engine-owned slots with
  headroom; per-MI data keyed by MI content, `MIRecordMap`); state reconstructed per call (§5) — make it cheaper with
  sparse MI keys (mean nnz 2.5–3.3 at d = 10 … 100) + additive (Zobrist) hash + hash-based closure (Gray-code
  backward-box walk, O(1) neighbour hashes). Benchmarks also: reconstruction / replacement per call vs. WP-103 §2,
  bookkeeping per MI vs. §2 **also in a 16-thread process** (prototype's serial bookkeeping ran 2.7x / 2.4x slower there
  at d = 10 / 50, 1.0x at d = 100; uninvestigated — master-thread placement?). Tests also: strong exception guarantee
  of `refine`, TG order of the refined grid, indicator reset on changed core attributes. Naming decided:
  `DimAdaptRefIndicator`; namespaces `tools::dim_adapt_ref` / `misc::dim_adapt_ref`.
- **From WP-104** (accepted; owner's re-scoped interface, replaces WP-103 §4.1): `refine` ends with the grid's own
  (virtual, protected) `assignTensorGrids({mis, coeffs})` — no `deltaNodes` flag; the engine filters c = 0 itself (SG only
  asserts it in debug builds). Exception behavior (owner: simple code over guarantees): engine, checks and node generation
  run before any member is set → grid unchanged if they throw; only a `bad_alloc` in `computeMetaValues` leaves a grid
  that may only be destroyed or assigned again → the planned test "strong exception guarantee of `refine`" becomes
  "grid unchanged when the engine / indicator / node generation throws"; do not add guarantee machinery beyond that.
  The cross-call cache is cleared by `setTensorGrids`; node spans of kept (dim, level) pairs stay valid.
- **From WP-116** (accepted; replaces the WP-103 order rule above): the engine passes (MIs, coefficients) **in any
  order**; `assignTensorGrids` sorts them (WP-117, canonical largest-first + sum-lex tail). No processing-order
  maintenance. Test "TG order of the refined grid" → "refined grid == fresh grid of the same set (sequence and results
  bitwise)". The engine's own batch order (largest first for the indicator's `computeBatch`) is unaffected.
- **From WP-117** (accepted 2026-12-08): `assignTensorGrids` sorts any input; an input "old grid in canonical order + new
  MIs appended" fails the sortedness check and pays the full serial radix + cycle walk (≈ +33 ms at 16 t / +43 ms at
  1 t for DSG d20 L6 size, ≈ 0 for small grids). Owner 12-08: no optimization planned and no workaround in the engine
  (it passes any order); the per-call benchmarks (replacement vs. WP-103 §2) **report the sort's share** of a refine call
  (evidence for the not-planned follow-up 1 in the WP-117 entry). `operator==` is now O(nTG·d) (usable in tests of
  "refined == fresh").

### WP-106 — R3: built-in quadrature indicators (old WP-65)
- **Scope** (plan §3.5): `QuadratureGain(f)` (Q_ℓ per MI kept in the indicator; Δ_ℓ Q by inclusion–exclusion over the
  backward box; reuse the SG quadrature per-TG kernel; rules `getQuadRule(n, includeBoundary)`), `TensorGridPointCount`,
  `NewPointCount` (nested dims; non-nested: fall back to n(ℓ_k) or throw — decide + document), `Ratio(gain, cost)`;
  example; C++ docs; CLAUDE.md §6 / module reference "not implemented" updated.
- **Tests**: estimate == `quadrature` / `textbookQuadrature` on the result (SG and DSG); evaluation counts plain vs.
  cached; all families incl. cheb1, offsets 0 / 1 / 2, non-unit domains, d = 1; indicator data reused across calls;
  indicator change. **Benchmarks** (`perf_dimension_adaptive_refinement.cpp`): Genz d = 10 / 50 / 100, cheap / 1 µs /
  `expensive/` integrands (`perf::expensive<F, N, SHAPE>`, WP-76), plain / cached, N(ε), wall time 1 / 16 t, per-thread
  load (→ chunking decision in WP-111), cache duplicates (→ WP-87).
- **Expected** (WP-62 prototype): `ggp` 8.5–42x fewer evaluations than the complete CT at d = 10; without a cache 2.0–2.8x
  the evaluations of value reuse (docs recommend `CachedSourceFunc`). **Dependencies**: WP-105, **WP-119 … 122** (owner 12-09). **Decisions**: D2, D3,
  D8. **Risk**: medium. **Type**: feature. **Status**: **accepted** (2026-12-13; 2e09b7c97) · owner-placed.
- **Result** (summary `summaries/WP-106-quadrature-indicators.md`, decisions `results/WP-106/decisions.md`): four built-ins
  `DimAdaptRefQuadGainIndicator(const SourceFunc&)` (rvalue ctor deleted; ranking = |Δ_ℓ Q|·|Ω|; Q per MI in `MIRecordMap`;
  first call on an unseen grid computes the whole closure; `getIntegral()` compensated), `DimAdaptRefTGPointCountIndicator`
  (1/nGP), `DimAdaptRefNewPointsIndicator` (1/new points, generic bitwise count per (dim, level); +inf for none),
  `DimAdaptRefCompositeProductIndicator(first, second)` (product of ranking values, 0 · inf = 0; forwards the first's error
  contributions and all hooks). Owner in-session: better MI ranks higher (option A); names provisional (hygiene AA);
  NewPoints = generic exact count (option a). Judged code bitwise; e2e `^quad/sg/` 1.000x; memory 1.006; refinement micro
  ±3.5 % placement; src 1 097 new lines incl. Doxygen; no Python bindings (WP-107).
- **From WP-122** (accepted 12-13; final names): `DimAdaptRefContext` is a **plain struct** (C++ only), valid per hook,
  public fields `coreAttributes`, `closure` (lookups, coefficients, hashes), `nodes`, `active` (span), `nGP` (span, O(1)),
  members `getDomainTensorGrid` / `getUnitTensorGrid` / `getNodeStorage` (no forwarders, no `NOT_FOUND`);
  `DimAdaptRefStatistics::preparationSeconds` (was `reconstructionSeconds`), `initialBatchSize` kept; new
  `MIDownwardsClosure::getMaximalFlags()`; engine `DimAdaptRefEngine(coreAttributes, closure, nodeHandler, indicator,
  criteria)` without grid dependency (SG refine hands its own handler → nodes once per call; DSG / tests pass a fresh
  regular handler). Point counts: computed by the engine per call in O(nnz), saturating (protects `maxEvaluations`).
  Feature benchmarks: report `preparation_ms` (micro `refine_adds_nothing`) and the sort share; hot spots of
  `refine_steps10` d100: per-step sort ≈ 24 %, meta pass 10 %, closure inserts ≈ 8 %, engine counts 5.7 %.
- **From WP-84**: `QuadratureGain` can use `getQuadRule(n, includeBoundary)` at every offset (inner-only rules are
  stateless singletons like the others). Equi quadrature (all offsets) is ∫ of the piecewise-quadratic / -linear
  interpolant, **not** of `interpolate`'s global polynomial → docs; an indicator comparing quadrature with
  interpolation-based surpluses must not assume they agree for equi.
- **From WP-103**: built-ins evaluate through the engine context (no grid access, no `QuadratureContext` change: own
  weights per (dim, level) + the `weighted_sum` kernel; prototype matched `quadrature`'s speed); Σ Δ_ℓ Q with a
  compensated sum (plain double up to 2e-9 off at d = 100); the first call on a non-refined grid computes Q of the
  whole closure.
- **From WP-118**: per-MI indicator data in `MIRecordMap<T>` on the shared open-addressing table with dense keys (lookups by
  (context, index) / dense MI); context gives access to the grid's closure (coefficient subclass) instead of `getMISet()`;
  active = maximal at the start of every call (old maximal MIs re-activated each call: one extra indicator value each);
  check the summaries of WP-119 … 122 for the final names. **WP-119**: `DimAdaptRefContext::getCTCoeffMIClosure()`,
  `getMI(idx)`; lazy strategies: call `coefficients()` serially before concurrent reads (the engine does before each batch).
- **From WP-105** (accepted 12-09; internals may change in WP-119 — check its summary): indicator contract = values depend
  on ℓ and its backward box only, per-call indices, per-MI data keyed by content (`MIRecordMap`); hooks not called on
  exceptions; batch gate 2048 points tuned with one `exp` per point (cheap f; re-check with real indicators); serial
  bookkeeping right after a parallel batch is 1.05–1.2x slower (libgomp spin-wait) → measure in the feature benchmarks;
  deep 1D refinement with doubling growth needs lines of 2^(ℓ+1) nodes (unbounded d = 1 hit OOM) → document `maxLevel`;
  CLAUDE.md §6 "not implemented: dimension-adaptive refinement" is outdated (owner's file; engine + `SparseGrid::refine`
  exist, indicators R3, Python R4, DSG R6).

### WP-107 — R4: Python + docs (old WP-68) → first usable release
- **Scope**: bindings for the built-in indicators, criteria, statistics, `refine`; Python keeps f / indicators alive;
  `python-bindings.md`, module reference (refinement remarks: TG order, DSG per-MI contributions, cross-call cache).
  **Files**: `combigrid.i` (+ new `.i`), `examples/python/`. **Tests**: fresh Python check script (results == C++,
  exceptions, cached f → 0 extra calls). **Benchmarks**: evaluation counts with Python callables (GIL, WP-34).
- **Dependencies**: WP-106 (accepted 12-13). **Risk**: low. **Type**: feature. **Status**: **accepted** (2026-12-13; da2a4a678) · owner-placed.
- **Result** (summary `summaries/WP-107-python-and-docs.md`, decisions `results/WP-107/decisions.md`): `MIClosure.i` (closure
  types with copies instead of views, checked indices, `RegularCTCoeffStrategy` as `%shared_ptr` with a concrete-class
  `out` typemap — a new built-in strategy needs an entry), `DimensionAdaptiveRefinement.i` (criteria, statistics, four
  built-ins with keep-alive, indicator registry → `refine` re-raises the Python exception); D1 context / batch out of the
  umbrella header, D2 strategy bound, D3 `MIView` unchanged (rule in the module reference), D4 a raising Python callable
  throws (operators stop at the failure), D5 CLAUDE.md §2 / §6 / §7 applied; `nodes` → `nodeHandler` (owner approved
  in-session, hygiene AA part done); `getCoefficients` returns `std::vector<int>` (GIL helper gone). Python == C++ bitwise;
  judged C++ bitwise, e2e 0.999x, memory 1.010 (1 MEM+ = library floor). Python refine d8: 1.9 vs. 18.3 µs per call
  (1 vs. 16 t), cached 6.3 vs. 25.8 µs.
- **From WP-106** (accepted 12-13): bind the four built-ins (`DimAdaptRefQuadGainIndicator` takes f **by reference**, rvalue
  ctor deleted → Python keep-alive of f; composite keeps both parts alive); names provisional — the owner may rename them
  later (owner 2026-12-13: names and the `DimAdaptRefContext::nodes` → `nodeHandler` rename stay in hygiene AA, not in
  WP-107; Python binds the current names, a later rename changes both).
  R4 CLAUDE.md draft (`results/WP-122/claude-md-draft.md`) already extended by WP-106 (built-ins, by-reference gotcha).
  Docs: a per-call `maxEvaluations` below the best MI's candidates adds nothing (stop `MaxEvaluations`; root at d = 100
  needs 5·d points; example uses 20 000); `maxEvaluations` counts requested points (cached real evaluations ≈ 35–55 %);
  cost indicators alone refine cheapest first (budgets only); recommendation gain × 1/cost vs. gain is case-dependent
  (feature traces mixed, as WP-62). Python check: evaluation counts with Python callables (GIL, WP-34).
- **From WP-103**: bind `SparseGrid.refine` directly (member of a wrapped class); indicators keep f / children alive
  (`%pythonappend`); document that `getLevels()` proxies show the refined content and C++ views are invalidated.
- **Owner 2026-12-05**: code docs follow the documentation concept (PLAN.md header): header blocks = compact intro →
  usage notes / restrictions → details; `.cpp` comments compact. Detailed refinement docs are manual material later.
- **From WP-122** (accepted 12-13): CLAUDE.md text drafted in `results/WP-122/claude-md-draft.md` (§2 paragraph; §6
  "Not implemented" replaced + 3 gotchas: refine invalidates / adds nothing, destroy-only after an exception, indicator
  contract; grid-type note; §7 after WP-107) → present to the owner (owner's file). Owner TODO `sgpp_combigrid.hpp:81`
  ("all exposed, e.g. context?"): context and batch reach C++ users through `dim_adapt_ref_indicator.hpp` → they can
  leave the umbrella header (= Python API; context stays opaque in Python, D2 11-30). `MIView` → `std::span`: owner
  12-12 "no change now" → decide module-wide here.
- **From WP-105**: `combigrid.i` declares `DimAdaptRefIndicator` / criteria / statistics opaque and namespace-qualified
  (unqualified names → SWIG compile error); nothing `%ignore`d yet. WP-118 / 119 may change the internal context
  accessors before the Python API is frozen here.
- **From WP-119** (owner): Python bindings of the closure types (`MIDownwardsClosure`, `CTCoeffMIClosure`, strategies)
  here; `std::span` parameters, `operator[]` and `unique_ptr<CTCoeffStrategy>` constructors need `%extend` / `%ignore`.
- **CLAUDE.md (owner 12-09: update with R4)**: §6 "Not implemented: dimension-adaptive refinement" → engine +
  `SparseGrid::refine` + built-in indicators + Python exist (DSG from R6); new gotcha: `refine` invalidates views; an
  exception from indicator / node generation may leave the grid destroy-only (WP-120, owner D4; invalid criteria throw
  before any change) — WP-122 drafts this text. CLAUDE.md is the owner's file → the session drafts the text
  in its summary (or edits it if the owner agrees in-session).
- **From WP-124 (owner 2026-12-11: keep, note for R4)**: Python `getCoefficients([selection])` forwarder on both grids
  (tuple of ints; added by WP-124 without prior agreement, since removing the pair API left Python without bulk
  coefficient access) — review it with the R4 API (consistency with `getTensorGridMIs()` copies, selection argument,
  closure-type bindings); it builds the tuple under `PyGILState_Ensure` (`swig -threads`; without it `PyTuple_New`
  segfaulted) → every `%extend` returning a `PyObject*` must take the GIL. Coefficient strategy attribute
  (`setCTCoeffStrategy` / `getCTCoeffStrategy`) is C++ only (`%ignore`) → bind with the strategies here or keep C++ only.

### WP-108 — R5: vector values (old WP-66, vector part)
- **Scope**: design T inside the indicators; output norms (default max of the relative increments); per-output
  tolerance. **Tests**: component k == scalar run k (round-off); norms. **Benchmarks**: vector vs. m scalar runs.
- **Dependencies**: WP-107 (accepted 12-13; interface vector-ready since WP-105). **Risk**: low–medium. **Type**: feature.
  **Status**: **accepted** (2026-12-14; 0b21dfceb) · owner-placed. Result: summary WP-108 / HISTORY.md. Follow-ups
  hard / soft criteria + pluggable termination checker (D7) and Python-callable norms: **not planned** (owner 12-14).
- **From WP-107** (accepted 12-13): Python — register `VectorSourceFunc`s in the indicator registry (the template
  `raisePendingSourceFuncError` already handles them) and bind the vector variants like the scalar built-ins
  (`DimensionAdaptiveRefinement.i`); extend `results/WP-107/python_checks.py`-style checks (C++ == Python bitwise,
  exceptions, keep-alive). Python callables are GIL-bound under refine (16 t ≈ 10x slower than 1 t); a batched GIL path
  would need a vectorized `SourceFunc` interface (WP-34; not in R5's scope unless the owner says so).

### WP-109 — R6: second grid type
- **Scope** (From WP-103): `DeltasSparseGrid::refine` = same engine with `storesZeroCoeffs = true` (no closure;
  reconstruction 11.3 ms vs. SG 48 ms at d = 100 / 22k MIs) + nested-family check; the DSG quadrature index is rebuilt
  after every call (≤ 105 ms at d = 100 / 22k MIs, serial `misc::DSGQuadIndex` → WP-115). **Tests / benchmarks**: as
  WP-105 / 106 for it.
- **From WP-104**: `DeltasSparseGrid::assignTensorGrids` expects the **whole closure** (incl. c = 0 MIs) and does not
  check it (debug assert at most) → the engine must pass it; the nested-family check sits in the DSG's protected
  constructor (not repeated per assignment).
- **From WP-116**: the DSG sorts in `setTensorGrids` too (WP-117) → the engine passes the whole closure in any order;
  refined == fresh DSG of the same set.
- **From WP-118** (owner D3): after WP-120 both grid types store the whole closure (coefficient subclass) in
  `SparseGridBase`; DSG refine works on it in place (no `storesZeroCoeffs`, no reconstruction) and `refine` moves to
  `SparseGridBase` here (owner: not earlier).
- **From WP-122**: the engine takes `(coreAttributes, closure, nodeHandler, …)` and asserts a regular-node handler; SG
  passes its own (protected `SparseGridBase::getNodeHandler()`), the DSG must pass a fresh regular handler (delta
  nodes; covered by the DSG engine test and micro `engine`). Point counts are not kept in the grid (owner v8).
- **From WP-107**: Python — when `refine` moves to `SparseGridBase`, add it to `COMBIGRID_SPARSE_GRID_BASE_METHODS`
  and make the refine `%exception` (registry re-raise) per grid class.
- **From WP-95**: the judged `refine/` groups are SG-only; add DSG refinement cases (+ reference cases) by protected
  patch in this WP (procedure of WP-95: patch, owner applies and rehashes; noise entries from an A/A).
- **From WP-127**: the incremental re-sort lives in `CTCoeffMIClosure::sortLargestFirst` (remembered sum-lex ranges,
  kept through insertions) → DSG refine benefits without extra work; the test `SparseGridBase_tensor_grid_order/
  Grown_Closures_Equal_Fresh_Grids` already covers grown closures assigned back to a DSG. Any `permute` of the closure
  drops the ranges (next sort = full sort).
- **Dependencies**: WP-107 (WP-108), WP-95 before it (owner order); RP-7 before it (rule 7, accepted 2026-12-15); WP-128
  before it (owner 2026-12-15: DSG refine gets the re-tuned batch gate). **Decisions**:
  D4 (done in WP-103). **Risk**: medium. **Status**: **accepted** (owner 2026-12-18; 7f51fd3eb). **Type** (2026-12-17):
  feature + the merged WP-115 index part (faster rebuild, bitwise); open API details decided in-session with the owner.
- **Merged WP-115** (owner 2026-12-15, after RP-7): the DSG quadrature index (`misc::DSGQuadIndex`) is rebuilt after every
  DSG refine call; serial build on refined sets 0.4 / 20 / **65 ms** at d10 / d50 / d100 (RP-7, `results/RP-7/dsg-index.md`)
  = 3.5x a whole SG refine call at d100 → measure its phases on refined DSGs and parallelize the dominant part or update
  the index incrementally (results bitwise); entry WP-115 = details.
- **Result** (accepted 2026-12-18; `results/WP-109/decisions.md`): `SparseGridBase::refine` **pure virtual** (owner D1
  revised: no refinability promise per grid type), `SparseGrid::refine` unchanged (`override`), new
  `DeltasSparseGrid::refine` (engine on a call-local regular `SGNodeHandler`, 12–28 µs at d10–100; ~10 duplicated lines,
  no shared helper (owner)); DSG semantics = SG (D2: indicators on regular TGs, budgets in regular points, same set and
  bitwise statistics), cache cleared (D3); Python on both classes. Ex WP-115 (D4): `CTCoeffTrie` from the lexicographic
  order (LSD radix, mixed-radix digits ≤ 4096 buckets) + first differences, one allocation → index build refined d10 /
  d50 / d100 2.97 / 5.59 / 5.13x (96.8 → 18.8 ms at d100), complete equi b1 d20 L6 2.97x; e2e `quad/dsg/equi-exp/b1`
  d15 / d20 1.022 / 1.036x, rest within noise (suite part 1.004x, `refine/` 1.005x, `refine/ expensive` 1.006x);
  memory 0.973 (6 MEM−: b1 d20 81.2 → 52.5 MiB, d15 50.7 → 34.3 MiB; 0 MEM+); bitwise (`perf_reference` 155 records 0
  diff lines); 3 new protected `refine/dsg/.../then-quad-osc/*` e2e + reference cases (155 → 158) and noise entries
  (owner applied). src +253 / −143 (≈ half docs).

### WP-110 — R7: interpolation indicators (old WP-67)
- **Scope**: surplus / indicator points / quadrature-based indicators for interpolation; **D9 decided in-session**.
  **Tests**: surplus == difference of library interpolants (`textbookInterpolate` oracle); validation-point errors vs.
  the WP-62 NumPy model. **Benchmarks**: error vs. points at fixed-seed validation points.
- **Dependencies**: WP-107, WP-94 (before); WP-09 optional. **Risk**: medium (surplus cost; least validated part).
  **Status**: **accepted** (owner 2026-12-25; 33b250c00; `summaries/WP-110-interpolation-indicators.md`). **Type**: feature.
- **From WP-94** (accepted 2026-12-18): all `InterpolationMethod` parameters are spans → per-TG / per-MI basis values
  or interpolants come straight from the grid's node lines (`getUnitNodes(dim, lvl)`) without scratch vectors; the
  scalar `interpolate` is on no operator path today (only `basisValues`). Generic families (equi / cheb1) recompute
  O(n²) log-space weights per call (≈ 85 % of a generic basis-value fill) → WP-07 before / with this WP if the
  indicators evaluate many 1D interpolants (owner).
- **From RP-8** (accepted 2026-12-18; `results/RP-8/wp07-sizing.md`): model P · k · 2^k basis-value calls per candidate
  MI (P validation / indicator points, k refined dimensions); uncached generic weights dominate for k ≤ 2 (≥ 17x the
  tensor sum); k = 3, n = 65, P = 100: 89 ms vs. 0.4 ms per MI with WP-07. Design input beyond WP-07: (dimension,
  level, point) basis-value tables shared across MIs.
- **From WP-07** (2026-12-19): order WP-136 → WP-07 → WP-110; the indicators fetch the cached weights once per
  (dimension, level) and evaluate many points; basis values at a point belong in a plain (dimension, level, point) table
  per call / indicator, not in a global cache.
- **From WP-136** (2026-12-19): the cache fits refinement: handles keep lines across steps, a batch may mix hits and
  misses, hits no longer allocate.
- **From WP-07** (accepted 2026-12-20): fetch `getInterpolationMethod(n, includeBoundary)` once per (dimension, level) — or build a
  `misc::InterpMethodTable` on the refinement's node handler — and evaluate many points; weights survive `refine` steps. The
  interface may change with WP-138 / WP-139 → write this WP's prompt against their result.
- **From WP-138** (accepted 2026-12-20): write the prompt against WP-139b / c: no global weight cache and no `InterpMethodTable` any more; weights come
  from `NodeWeightTable` / `genWeights(NodeSet, out)`, and the indicator keeps its own weight table across `refine` steps. Supersedes the
  WP-07 notes above. Generic (equidistant) O(n²) weights are then computed once per grid / indicator.
- **From WP-139b2** (accepted 2026-12-23): reuse the quadrature indicator's pattern: a `misc::NodeWeightTable` kept across calls, `extend` (computed rows are
  taken over, not moved) + `computeAllRowsSerially` before the batch loop, with the method's weight function. Not lazily inside the parallel loop
  (0.965x, +30 % memory on `refine/sg/cc-cont/b0/d2`).
- **From WP-139c** (accepted 2026-12-24): `refine` on a DSG checks the nestedness of new levels only (any growth; throws for a level that is not nested); the
  delta orders (`misc::DeltaNodeOrders`) are rebuilt after every `refine` with the other operator data.
- **From WP-139d** (accepted 2026-12-24): usable as they are: `forEachInBackwardBox` (`tools/multiindex/backward_box.hpp`; at most 62 non-zero components),
  `NodeWeightTable::extend`, `tools::parallel::forEachWithScratch` (replaces `forEachInBatch`), `GlobalInterpContext` (methods + weight table, both grid types,
  no grid reference). Afterwards decide: `MIRecordMap` functions used only by tests, and `SharedCache` as a template (one user) if WP-110 / 137 bring no second.
- **Master's design notes for the prompt** (2026-12-24, derived, not measured): (1) nested levels: Δ_ℓ f = ⊗_k (U_{ℓ_k} − U_{ℓ_k−1}) f at the nodes of ℓ needs only the
  values of f on the tensor grid ℓ and is 0 outside its new points → no 2^nnz tensor grids, no records of values; the 1D matrices have m_k · n(ℓ_k − 1) entries →
  quadratic for long 1D lines (d2 deep levels) → bound the points. (2) any family: I_ℓ f at P fixed points is a vector-valued Q_ℓ (record width m · P, same
  walk over the backward box as the gain indicator; 200 points × 22k MIs ≈ 35 MB) → may share the gain indicator's code.
- **Result** (accepted 2026-12-25; decisions `results/WP-110/decisions.md`): one generic indicator `DimAdaptRefInterpGainIndicator(f[, points])`: max over P = 64 fixed
  points of |Δ_ℓ f| = one weighted sum over tensor grid ℓ with 1D difference weights (U_l − U_{l−1}) U_l; no backward box, no surplus variant. Non-nested levels:
  approximation (U_{ℓ−1} applied to the interpolant on ℓ). `interpolateLinear`: not now (owner; hat-function weights would fit, not measured).

### WP-111 — R8: tuning (end of the refinement; 256-core machine)
- **Scope**: θ / maxBulk (fixed vs. 4 × threads), load balance + chunking of large TGs (WP-77 split model
  `results/WP-77/split-sim.md`), work-gate threshold; on the 16-thread machine and a 256-core machine (owner provides
  access). **Tests**: unchanged results for fixed parameters. **Benchmarks**: `perf_dimension_adaptive_refinement` at
  16 / 256 t.
- **Dependencies**: WP-106 (+ WP-108, WP-110 as available). **Decisions**: D5, load balance. **Risk**: low–medium.
  **Status**: planned · owner-placed (last of the refinement).
- **Owner 2026-12-25**: the compute server is available, somewhat less powerful than expected (fewer than 256 cores); the owner gives the details when this WP is due →
  ask for them before writing the prompt and adapt the thread counts ("256" below).
- **From WP-103**: option "engine state kept in the grid's cross-call cache" (an entry `refine` updates instead of
  clearing; ≈ 9 MB dense / 1 MB sparse at d = 100 / 22k MIs) if iterative many-call use matters (reconstruction is
  O(nMI) per call: 100 calls at d = 100 ≈ 2.5 s); serial bookkeeping at 16 threads (WP-103 §2 slowdown, if WP-105 left it).
- **From WP-116**: the storage order is the processing order since WP-117. A per-call cost model (e.g. expensive f,
  chunks of large TGs) needs an operator-local work list and must not reorder the grid.
- **From WP-105** (if WP-118 / 119 leave them): at d = 100 forward lookups in all d dimensions per refined MI (d × 28 ns)
  dominate the bookkeeping; the engine's dense level copy (8.8 MB at d = 100) causes most first-touch page faults → no
  dense copy, reserve from the grid size; libgomp spin-wait after parallel batches (1.05–1.2x on the following serial
  bookkeeping); batch gate re-tuning with real indicators; canonical sort 10–16 % of a refine call at d = 50 / 100
  (WP-117 follow-up 1).
- **From WP-106**: per-thread load of parallel batches (mean / max evaluations) 0.40–0.69 (d10), 0.75–0.96 (d50),
  0.82–0.99 (d100); 1 → 16 t 2.2–5.3x (cheap), 3.9–8.2x (1 µs); `OMP_WAIT_POLICY=passive`: serial engine part 1.15–1.2x
  faster at d50 / d100 (call 1.02–1.10x), d10 cheap calls 0.81–0.94x (`results/WP-106/feature/threads-and-waitpolicy.md`);
  indicator memory ≈ 600 B per MI at d100 (dense keys) → sparse keys; batch gate itself → WP-128 (whichever runs first
  takes it; reuse `perf_dimension_adaptive_refinement` + the env-override technique).
- **From WP-108**: the gain indicator keeps m doubles per MI for vector f (+ the dense keys above); spin-wait again
  visible (scalar pipelines 0.991x default vs. 0.998x passive) → reducing serial work right after parallel batches helps
  both; vector cases (m = 4 / 16) in `perf_dimension_adaptive_refinement` for the tuning runs.
- **From WP-95**: judged cases for the tuning: `refine/ expensive` E2 (load balance) and `refine/` cont d2 / d5 deep
  levels (L1 / L2). The gain indicator parallelizes over the MIs of a batch only → 1 → 16 t scaling 1.8x at d2, 6x at d3,
  10x at d5 (L1) → candidate: intra-TG parallelism of the gain kernel for large TGs (fits "chunking of large TGs").
  Step-wise refinement (10 calls vs. one, gauss d100): engine 93 vs. 51 ms = per-call preparation → the "engine state
  kept in the cross-call cache" option above has a judged case (R1 vs. R2).
- **From WP-127** (accepted 2026-12-15): `refine_steps10` d100 (1 t) after the incremental re-sort: sort 24 → 8 %; the
  grid's meta pass (`computeMetaValues`: point counts of all MIs per step) 10.9 % is now the largest grid-side item →
  candidate: incremental meta pass (only new / changed MIs; WP-122 v6 "grid keeps point counts" was dropped for
  first-touch effects, see LESSONS); engine items next (`pointCount`, `storeBatchValues`, `isAdmissible`, candidate
  `memcmp`). RP-7 sizes them.
- **From RP-7** (accepted 2026-12-15; `results/RP-7/refine-shares*.md`, 1-t profiles): cheap high-d cases are engine +
  update 58–79 % of `refine` (d100 s10 at 16 t: indicator 59 / engine 98 / update 29 ms); low d / c100us are indicator
  93–100 %. (a) **Low-d gain kernel** (intra-TG parallelism of large TGs): cont d2 1 → 16 t only 1.74x → ≈ **−0.28 s**
  on `refine/` (27 %), the largest item here. (b) Spin-wait: serial engine slower at 16 t than at 1 / 4 t (d100 s10 79 /
  76 → 98 ms; bnone 140 → 172 ms); passive `refine/` −86 ms (8 %) → ≈ −0.09 s (less serial work after batches, docs
  note). (c) Per-call preparation (s10 vs. s1, d100): engine +45 ms (+19 rounds), ≤ 4–5 ms per call → "engine state
  kept" ≤ 36–45 ms. (d) Incremental meta pass: `computeMetaValues` ≈ 16 ms (d100 s10), 23 ms (bnone) → ≈ −0.04 s.
  (e) Page faults: kernel 7–13 % of 1-t e2e refinement runs, 19–35 % of refinement micro cases (buffer reuse).
  The batch gate goes to WP-128 (owner 2026-12-15: before WP-109). Profile the engine at 1 t (16-t profiles are
  67–81 % libgomp spin).
- **From WP-128** (accepted 2026-12-17): the refinement batch loop has **no gate** any more (every batch opens a region);
  `MIN_TG_FOR_CONCURRENCY` / `MIN_MIS_FOR_CONCURRENCY` / `DWC_MIN_MI_FOR_CONCURRENCY` / `MIN_NODES_FOR_CONCURRENCY` =
  1000 / 256 / 256 / 4096, measured on the 8-core / 16-thread machine. On 256 cores re-check the region start cost per
  batch and the DSG `interpolateLinear` gate (640 corner visits, chunk-limited). More regions → `OMP_WAIT_POLICY=passive`
  pays a wake-up each (`refine/…/cc-cont/b1/d5` 0.968 passive, 1.000 default).
- **From WP-109** (accepted 2026-12-18): refinement timings move ±10–25 % with the allocation order of the update's large
  buffers (closure permute 8.8 MB at d100; glibc mmap threshold): releasing the engine before the update made SG
  `refine` d50 0.765x, `refine_steps10` d100 0.860x → candidate: reuse the permute buffers / avoid fresh mmaps (SG and
  DSG; fits RP-7 item (e) page faults). DSG refine = SG engine + call-local regular nodes (12–28 µs) + index rebuild
  (d100 18.8 ms serial, was 96.8) → DSG tuning follows SG's. `perf_dimension_adaptive_refinement.cpp` (`dar/`) is
  SG-only; a DSG variant if the tuning runs need it; judged DSG cases: `refine/dsg/.../then-quad-osc/*` (3).
- **From RP-8** (accepted 2026-12-18; `results/RP-8/refine-shares*.md`): cheap high-d cases engine + update 64–83 % of
  `refine` (d100 s10 indicator 44 / engine 93 / update 21 ms; bnone 43 / 171 / 36); low d / c100us indicator 93–100 %.
  Re-sized: (a) low-d gain kernel unchanged **≈ −0.27 s** (cont d2 333 ms, 1.77x 1 → 16 t), the largest item; (b)
  spin-wait ≈ −0.06 s engine (passive −45 ms on `refine/`); (c) per-call preparation ≤ 41 ms; (d) incremental meta
  pass ≈ −0.04 s (`computeMetaValues` 15 / 24 ms on d100 s10 / bnone); (e) page faults: kernel 8–21 % of 1-t runs,
  in-run 2–5 % of `refine` (warm e2e numbers additionally contain glibc's returned-memory faults, 8–16 %). **New** (f):
  c100us batch load balance — d10 1 → 16 t 6.1x vs. d20 8.7x, libgomp 51 % (146 MIs in 14 rounds) → ≈ −0.05 s per
  c100us d10 case (SG + DSG). DSG `refine` = SG `refine` within 1 ms → DSG tuning follows SG's; the next DSG operator
  call's sub-trie build is WP-21's. **Owner 2026-12-18**: buffer reuse across `refine` calls (item e) stays a measured
  option here — **weigh code complexity** (state kept between calls vs. the simple-code refinement decision).
- **From WP-110** (accepted 2026-12-25): two judged interpolation-gain cases: d100 cheap (`refine` 141 ms: indicator 61, engine 64, update 15) and d50 1 µs cached
  (133 ms: indicator 109). Indicator items: 1D difference weights O(P n²) once per level (2049 nodes: 75 ms serial, 13 ms at 16 t); deep 1D lines (d2, 1M points)
  54 vs. 25 ms for the quadrature gain; vector f ≈ 0.2 µs per grid point at m = 16. It also parallelizes over the MIs of a batch → same intra-TG question.
- **From WP-129** (accepted 2026-12-25): the scaling is opt-in, so the refined MIs and the tuned work profile of the default norms are unchanged. WP-144 (before RP-9) may
  change when a call stops, only where it stops at the root today.
- **From WP-144** (accepted 2026-12-26): with a relative tolerance the initial batch also contains the root's neighbours (≤ d small MIs). WP-145 (before RP-9) may change the ranking → tune θ / maxBulk on its
  result. For "engine state kept between calls": today multi-indices refined without an admissible candidate count as active again in the next call (kept state would remove that).

## WP-112 — FFT machinery: Bluestein for the closed CC rule + simplification review (from WP-84; owner 2026-12-04)
- **Source**: WP-84 summary, follow-up 2; owner 2026-12-04: new WP that also reviews the complete FFT machinery for
  simplifications. **Placement**: unranked (owner places it).
- **Problem**: the closed CC rule of n nodes needs a real DFT of length m = n − 1; kissfft runs an O(p²) DFT for a large
  prime factor p (WP-84: inner CC rows of length 2(2^ℓ − 1) with Mersenne primes 8191 / 131071 / 524287: n = 16383
  433 ms, n = 262143 150.6 s, n = 1048575 > 59 min — fixed there by Fejér-2, whose FFT length is a power of two).
  Doubling growth is safe (m = 2^{ℓ+1}); **linear growth** and custom count functions are not. Fejér-1 (cheb1) already
  uses Bluestein (`tools::fourier::convolveCyclicallyConjugated`, one plan for its 3 forward transforms).
- **Change**: (1) bound the closed CC cost for any m (e.g. Bluestein / chirp-z through the existing convolution helper
  when m has a large prime factor, or always if not slower on powers of two — measure); (2) review all FFT / Chebyshev-
  weight code for simplifications: `tools/fourier/discrete_fourier_transform.{hpp,cpp}` (only TU with backend code:
  `forwardRealDFT`, `convolveCyclicallyConjugated`, `reducedAngle` / `unitRoot`, `requireFFTBackend`),
  `tools/operators/quadrature/quadrature_rules/{clenshaw_curtis_weights,chebyshev_integrals}.{hpp,cpp}`, the CC /
  Fejér-1 / Fejér-2 rules (FFT-vs-naive dispatch, temporaries, in-place variants), backend selection (Eigen /
  Armadillo / none; build-and-ci.md "FFT backend"); propose / apply simplifications that keep the code generic.
- **Constraints**: weights at doubling sizes (n = 2^k ± 1) and the closed CC / cheb1 rules for n ≤ 300 should stay
  bitwise (`perf_reference` diff, weight dumps as in WP-84); changes elsewhere within round-off (functional change
  only if results move beyond a refcheck WARN → BLOCKED). Mind FMA contraction across TUs (LESSONS, WP-84).
- **Tests**: existing `clenshaw_curtis_quadrature_rule`, `fejer_first_quadrature_rule`, `inner_node_quadrature_rules`,
  `tools_fourier_discrete_fourier_transform`, `tools_quadrature_chebyshev_integrals`; new: closed CC at m with a large
  prime factor (e.g. n = 8192, 131072) vs. the naive / long-double reference; all fallback builds (no backend,
  Armadillo only, Eigen).
- **Benchmarks**: micro `quadrule/` (`cc_weights/n33 · n1025 · n1048577`, `inner_weights/cc/*`, cheb1 rows), new
  closed-CC case at a prime-heavy m (e.g. linear growth); e2e `^(expensive/)?(quad|mivec)/` (judged cases use doubling
  → expected neutral).
- **Expected gain**: none judged; O(p²) → O(m log m) for linear growth / custom counts (minutes → ms at m ≈ 10⁵);
  lasting complexity should drop (simplification review). **Risk**: low–medium (bitwise weights, backend branches).
- **Dependencies**: WP-84 accepted. **Status**: ready · unranked (owner places it).
- **From WP-138** (accepted 2026-12-20): stays independent; the rule formulas stay as functions inside the new rule classes → locations change with WP-139b1.

## WP-113 — Complete-SG generation inside a caller's parallel region: silently wrong grid (from WP-85)
- **Source**: WP-85 summary, "Profile shift / follow-ups" (bug found, not fixed); reproducer
  `results/WP-85/nested_gen.cpp`.
- **Problem**: `populateMIVec` (`complete_sparse_grid_generation.cpp`, ≈ line 208) splits the work into partitions
  sized by `omp_get_max_threads()` and maps partition k to thread ID k (`num_threads(part.size() − 1)`). Inside a
  user's `#pragma omp parallel` (nested parallelism off = default) the inner team has 1 thread → only partition 0 is
  filled → **wrong MI set without an error**: `CompleteSGGenInstr(12, 6)` (17 640 MIs) built inside a parallel region ≠
  outside (`operator==` false, different quadrature); equal with `OMP_MAX_ACTIVE_LEVELS=2`.
- **Change**: worksharing loop over the partitions (as `paretoMaxima` does), so the result does not depend on the
  team size; audit every other region of combigrid that maps work to `omp_get_thread_num()` / assumes the requested
  team size (operators, generation, `NodeStorage`, caching) for the same pattern. Remove the stale
  `multiindex_vector_component_wise_max.tpp` (same pattern, included nowhere) if the audit confirms it is unused.
- **Tests**: generation inside a caller's parallel region (and with `omp_set_num_threads` / `num_threads` smaller than
  the partition count) == generation outside, for several (maxLvl, d), incl. the WP-85 reproducer case; same for any
  further site the audit finds.
- **Expected gain**: none (correctness); generation runtime ≈ unchanged (micro generation cases + refcheck; e2e filter
  `^quad/sg/|^mivec/` or the generation-heavy cases).
- **Interactions**: refinement (WP-104 / 105) generates grids, possibly from callers' threads → fix before.
  **Effort**: < 1 session. **Complexity**: S. **Functional change**: bug fix (results inside parallel regions become
  correct; elsewhere bitwise unchanged).
- **Status**: **accepted** (2026-12-04; 6390d5ca9) · owner-placed (owner 2026-12-04: before WP-103).
- **Result** (summary `summaries/WP-113-nested-parallel-generation.md`): `populateMIVec` uses `#pragma omp parallel for
  num_threads(nPartitions) schedule(static) if (nPartitions > 1)` over the partitions (each MI at its own index → order
  and content independent of the team). WP-85 reproducer: inside a region now bitwise equal to outside. Audit of every
  `#pragma omp` in `combigrid/src`: no other live thread-ID mapping. Removed the stale
  `multiindex_vector_component_wise_max.tpp`, unused `<omp.h>`; banner + final newline added (cpplint). New suite
  `complete_sparse_grid_generation_team_size` (in region nested off / nested on / max-active-levels 0 / 1–3 threads;
  2 of 4 cases failed on the old code). New micro `micro/gen/complete_mis_with_coeffs/d6/L12`. CLAUDE.md §6 gotcha
  (never map work to `omp_get_thread_num()` assuming the requested team size). `perf_reference` bitwise (1 / 16 t),
  refcheck = known WARN; judged 1.002x (35.862 → 35.803 s), `expensive/` 1.000x, memory 1.004 (0 flags).
  Follow-ups → WP-114 (threshold), hygiene T (dead thread-ID code, unwrapped region, missing banners).

## WP-114 — Complete-SG generation: parallel MI population threshold (from WP-113)
- **Source**: WP-113 summary, "Profile shift / follow-ups".
- **Problem**: `populateMIVec` goes parallel from `CSG_MIN_MI_FOR_CONCURRENCY = 1000` MIs (`constants.hpp`), but
  `micro/gen/complete_mis_with_coeffs/d6/L12` takes 1.0 ms at 1 thread and 2.5 ms at 16 threads; `d20/L6` gains only
  45 → 42 ms from 16 threads (population is not the bottleneck of generation).
- **Change**: measure the crossover; retune the threshold or drop the parallel population (serial loop; simpler code,
  removes the region that is not wrapped in `ParallelExceptionCapture`).
- **Expected gain**: ≈ 1–2 ms per complete-SG generation at mid sizes; e2e nil (generation sums ≈ 175 ms over 73
  cases). **Effort**: < 0.5 session. **Complexity**: S (dropping = less code).
- **Status**: **dropped** (master 2026-12-13: merged into WP-128, the owner's review of all parallelism thresholds,
  which judges exactly "drop or retune"). Was: on hold (owner 12-01), unranked.

## WP-115 — Parallel construction of `misc::DSGQuadIndex` (from WP-103)
- **Source**: WP-103 summary, "Profile shift / follow-ups".
- **Problem**: the DSG quadrature index is built serially: 105 ms at d = 100 / 22k MIs (WP-103 prototype, judged build).
  It is rebuilt after every DSG refinement call (WP-109) and on every first DSG quadrature of a large grid (cross-call
  cache off or cleared).
- **Change**: measure the build phases on large DSGs (d = 10 / 50 / 100, refinement-like sets and complete grids), then
  parallelize the dominant part (or make it cheaper) without changing the index (results bitwise).
- **Expected gain**: up to ≈ 100 ms per DSG refine call / first DSG quadrature at d = 100 (16 t); judged suite: the
  `quad/dsg/` cases with the cache rebuild per sample, if any (measure first).
- **Interactions**: WP-109 (R6) — before or with it. **Effort**: ≈ 1 session. **Complexity**: S–M. **Risk**: low–medium.
- **Status**: planned · unranked (owner places it; master: before / with WP-109; small-optimization bar of 12-01 applies
  unless the refinement makes it significant).
- **From RP-7** (accepted 2026-12-15): index build on refined sets (serial, judged build) 0.4 / 20 / **65 ms** at d10 /
  d50 / d100 = 3.5x a whole SG refine call at d100 (`results/RP-7/dsg-index.md`, probe `dsg_index_probe.cpp`).
- **Merged into WP-109** (owner 2026-12-15): WP-109 makes the rebuild per DSG refine call; parallel build or incremental
  update of the index there (results bitwise). **Status**: **dropped** (merged into WP-109; done there, accepted
  2026-12-18: lexicographic-order trie build, refined d100 96.8 → 18.8 ms serial — no parallelism needed).

## WP-116 — Tensor-grid ordering: exploration + planning with the owner (owner 2026-12-05)
- **Source**: owner 2026-12-05 (during WP-104). Exploration / planning, decided **together with the owner** in-session
  (as WP-102); no change of library code (prototypes / measurements in `results/WP-116/` allowed).
- **Today** (from PLAN / summaries; the session verifies in the code): a grid stores its tensor grids in the order they
  are provided (`CompleteSGGenInstr`: its population order; `MIVecSGGenInstr`: downwards closure in colexicographic
  order (WP-03), zero coefficients dropped; `DeltasSparseGrid` keeps the whole closure) and additionally a
  largest-first processing order as an index vector (WP-77, `getTGProcessingOrder`, recomputed in
  `assignTensorGrids` since WP-104). Refinement plan (WP-103, for WP-105): refined grid = old TGs in order, then MIs
  turned c ≠ 0, then new MIs in insertion order; processing order incremental (bucket merge) vs. O(nTG) recompute open.
- **Question**: change the default storage order (e.g. store largest-first directly and drop the index vector; a
  canonical order independent of the input) or overhaul the ordering system — considering **every use where the order
  matters**, not only the refinement.
- **Inventory first** (every use of the TG order, incl. implicit ones): operator TG loops / load balance (WP-77;
  cost models per operator); result combination in TG order (SG quadrature compensated in storage order, WP-61; DSG
  delta sums in grid order; interpolations) → bitwise results depend on the order (e.g. refined vs. freshly built grid
  with the same MI set; thread-count independence must stay); public access by index (`getDomainTensorGrid(i)`,
  ranges, `getLevels()`, Python), users' expectations and docs; `operator==`; node slots (`misc::SGNodesHandler`) and
  memory locality; generation (sort cost, parallel population), DSG structures (`DSGQuadIndex`, tries, any reliance on
  predecessors-first / colex order); refinement (indices stable across calls?, per-MI data keyed by content,
  incremental order maintenance, WP-105 / 109); caching (duplicate evaluations when overlapping large TGs run
  concurrently, WP-87); tests / golden values / `perf_reference` that pin an order.
- **Options to compare** (at least): (a) today (provided order + processing index); (b) storage = largest-first with a
  canonical tie-break, no index; (c) canonical storage order (e.g. colex or by |ℓ|₁) + processing index; (d) overhaul,
  e.g. order as a grid attribute / policy, per-operator processing orders, stable MI handles across refinements.
  Criteria: lasting complexity (weighs most), performance (load balance, locality, generation and refine cost;
  cheap measurements, e.g. permuted-order A/B of the operators), reproducibility, API / observable behavior (a change
  of the visible order is an interface change → owner), memory.
- **Deliverables**: inventory + options with evidence, decisions with the owner (`results/WP-116/decisions.md`),
  plan of the implementation WPs (or changes to WP-105 / WP-109 / WP-77's code); documentation findings → Documentation
  backlog.
- **Interactions**: WP-104 (order recomputed in `assignTensorGrids`), WP-105 (refined order + incremental processing
  order) — best decided **before WP-105** to avoid rework; WP-109 (DSG refine), WP-77, WP-61, WP-87, WP-115.
- **Effort**: ≈ 1 session (+ owner time). **Complexity**: none (planning); outcome S–M. **Risk**: low.
- **Status**: **accepted** (2026-12-05; commit pending; design) · owner-placed (after WP-104, before WP-105).
- **From WP-104** (accepted): the TG order (`computeMetaValues`) is recomputed in the base's non-virtual
  `setTensorGrids`, called by every grid type's virtual `assignTensorGrids` override (also by the public constructors).
- **Result** (summary `summaries/WP-116-tg-ordering.md`; `results/WP-116/` inventory / options / decisions / plan, prototype
  `proto/`): owner decisions O1–O5 (`decisions.md`): **storage order = largest first, sorted by the grid on every
  assignment**: ≥ total/4096 points first by decreasing count, rest (and ties) **canonical sum-lex** (|ℓ|₁ ascending, then
  lexicographic, dim 0 most significant); no processing index, no size classes; refinement passes any order (O3); DSG
  `interpolate` compensation → WP-09 (O2); cleanups + docs in one WP-117 before WP-105 (O4 / O5). Evidence: compensated
  operators (SG quad / interp / interplin, DSG quad) and DSG interplin bitwise under 5 storage permutations (1700+
  results); DSG `interpolate` differs (CC median 2.4e-15, equi high levels up to 100 %, round-off-dominated); `exfs`
  0.993–1.003 on 22 e2e-like cases; colex tail +3.5 % / unfloored sort +1.8 % on DSG b1 d20 L6. Owner (12-05): WP-117
  includes the optional `operator==` sequence comparison.

## WP-117 — Canonical largest-first tensor-grid storage order (+ cleanups) (from WP-116; owner 2026-12-05)
- **Source**: WP-116 (`results/WP-116/plan.md` §1, decisions `decisions.md`, prototype `proto/order_proto.cpp`).
- **Scope**:
  1. **Sort on every assignment** in the common `SparseGridBase::setTensorGrids` (SG, DSG, refine, future types).
     Order (`exfs`): TGs with ≥ total/4096 grid points first, by decreasing grid-point count; all others in **sum-lex**
     order (|ℓ|₁ ascending, then lexicographic, dim 0 most significant); ties in sum-lex order. nGP and |ℓ|₁ per TG from
     the existing parallel pass (node counts from the slots, as `computeMetaValues`). Sortedness check O(n·d), parallel
     (complete-grid inputs are already sum-lex); unsorted inputs: LSD radix sort (one counting pass per dimension, then
     by |ℓ|₁), parallel if needed; stable partition by the floor; exact stable sort of the ≤ 4096 head TGs; permutation
     of levels + coefficients **in place** (cycle walk, no second copy). The node handler does not depend on the order.
  2. **Drop the index machinery**: `getTGProcessingOrder`, `tgProcessingOrder_`, `tools::sparse_grid::sizeClassOf` /
     `orderBySizeClassDescending` / `largestFirstOrder` + header / source / test (`tools/sparse_grid/tensor_grid_processing_order.*`,
     `tensor_grid_processing_order_test.cpp`). `constants::sparse_grid_storage::SMALL_TG_POINT_SHARE_DIVISOR` stays (doc:
     "sum-lex tail" instead of "keep index order").
  3. **Operator loops in storage order**: SG quadrature (scalar + vector), DSG quadrature, SG interpolate:
     `schedule(dynamic)` over `0 … nTG−1`; SG interplin unchanged. DSG interpolate: drop `DSGGlobalInterpIndex::tgsBySize_`
     (−8 B/TG in the cross-call cache), loop in storage order; `rowsBySize_` stays.
  4. **Drop `partitionForExtensiveSG` / `areTGsCorrectlyPartitionedForExtensiveSG`** + the dead `populateExtensiveSG`
     comment (`tools/sparse_grid_generation/extensive_sparse_grid_generation.*`); `MIVecSGGenInstr::genFull/ReducedMIVecWithCoeffs`
     output = colex closure (c = 0 no longer first; owner-agreed visible change); `SparseGrid` generation saves a full MI copy.
  5. **`operator==` as a sequence comparison** (O(nTG·d) instead of O(nTG²); owner 12-05: included) — resolves the TODO
     there; the CLAUDE.md §6 O(nTG²) gotcha becomes outdated (report to the owner; CLAUDE.md is the owner's file).
  6. **Docs**: the order contract in the `SparseGridBase` class docs (accessors "in their order" → the contract),
     `combigrid/claude/module-reference.md` (storage, schedules, WP-77 paragraph), CLAUDE.md §2 if it mentions an order
     (report to the owner), the `combigrid.i` comment on `getTGProcessingOrder`, Python docstrings if any.
- **Order contract** (text for the docs): "The tensor grids are stored and processed largest first: first those with at
  least 1/4096 of all grid points, by decreasing number of grid points. Then the others in increasing order of |ℓ|₁ and,
  within a sum, lexicographically (dimension 0 most significant). Ties are in the same order. The order depends only on
  the multi-indices and the node counts, not on how the grid was built (complete, MIVec, refined) or on the order the
  multi-indices were passed in. Indices are not stable across assignments (refinement). Operator results do not depend on
  the order (compensated combinations; DSG `interpolate` from WP-09 on)."
- **Tests**: new `tests/grids/sparse_grid_tensor_grid_order_test.cpp` (contract on SG + DSG: complete, MIVec, assigned
  shuffled / reversed → same sequence; head sorted exactly, tail sum-lex; d = 1; all TGs equal size; one TG; b0 / b1 / b2;
  equi / cc / cheb1; non-unit domain; any permutation == fresh grid: levels, coefficients, operators bitwise incl. DSG
  interpolate; `operator==` on permuted inputs). Re-pinned (order ≠ generator output): `sparse_grid_storage_test`
  `Struct_Of_Arrays_And_Views`, `complete_sparse_grid_generation_team_size_test`,
  `multiindex_vector_sparse_grid_generation_instruction_test`, `complete_multiindex_vector_generation_test` (partition
  tests removed), `sparse_grid_assign_tensor_grids_test` (processing order → storage order). Unchanged and must pass:
  `thread_count_independent_*`, `grid_storage_pinning`, `repeated_operator_calls`, `textbook_operators`.
- **Benchmarks**: L1 `micro/gen/dsg/equi/b1/d20/L6`, `micro/gen/sg/equi/b1/d10/L7`, `micro/mivec/...`; new micro cases for
  the sort on unsorted input (MIVec DSG d10 S12, a shuffled assignment of DSG d15 L7). L2/L3: full e2e incl. `expensive/`
  (every pipeline's generation and the operator loops change). Reference: WARN expected on `interp/dsg/equi/b0/d1/L6` (×1.41)
  and `interp/dsg/equi/b0/d2/L5` (×1.27) (round-off-dominated, error ≈ 0.6 either way; `results/WP-116/refcheck-dsg-interp.txt`);
  every other case's bits expected unchanged (`bits.txt`) → diff `perf_reference` before / after. Memory: MEM− on large DSGs.
- **Acceptance points for the owner**: generation cost at DSG b1 d20 L6 / d15 L7 / MIVec vs. today's index (≈ 2 ms at 1 t;
  serial prototype 11.6 ms sorted / 90 ms shuffled at d20 L6 — optimize: parallel O(n·d) passes, in-place permutation);
  operators neutral.
- **Python**: `getTGProcessingOrder` is not bound (comment only); `getLevels()` order changes. Rebuild with `SG_PYTHON=1`,
  run the examples.
- **Dependencies**: WP-104 (accepted); before WP-105. **Functional change** (owner-agreed, WP-116 O1 / O1b / O4): visible TG
  order of grids and of `MIVecSGGenInstr` outputs. **Effort**: ≈ 1 session. **Complexity**: S (net code reduction
  expected). **Risk**: low–medium (judged generation path, visible order).
- **Status**: **accepted** (2026-12-08; commit pending) · owner-placed. Result: HISTORY.md; summary
  `summaries/WP-117-canonical-tg-order.md`.
- **Follow-ups — potential later optimizations, not planned (owner 2026-12-08; follow-up 1 revived as WP-127, owner 2026-12-13)**; no WP number, revive only with new
  evidence (e.g. WP-105's sort share of a refine call, a realistic many-small-grids workload):
  1. *"Canonical + new" inputs* (refinement: old grid in canonical order + a few new / changed MIs): the sortedness check
     fails → full serial radix (d + 1 passes) + cycle walk (shuffled DSG d20 L6: 5.6 → 38.4 ms at 16 t, 48 ms at 1 t).
     Adaptive path: keep the sorted run, sort only the remainder, merge (O(n·d) one pass); generic, complexity S.
  2. *Parallel radix passes* (per-partition histograms) above ≈ 1e5 TGs — any shuffled input; more code, less gain for (1).
  3. *Small grids* (< 10 000 TGs, serial, most TGs above the floor): +10…120 µs per build from the head size sort + head
     move (`gen/sg/equi/b0/d5/L10` 102 → 266 µs): skip the move when the head is already in front; counting sort over
     distinct sizes. Falls under the 12-01 small-optimization rule.
  **Evidence from WP-105** (12-09): the sort is 0.27 / 4.0 / 9.8 ms (1 t) of a refine call at d = 10 / 50 / 100
  ≈ 3 / 10 / 12–16 % → relevant for follow-up 1 if refinement calls are frequent; decide with WP-118 / 119 or R8.
  Notes: `crosscall/interp_dsg/build/cc/b0/d2/L12` +0.2 ms (`CTCoeffTrie` build depends on the insertion order, now
  largest first instead of sum-lex). MIVec generation pays the sort (MIVec output = colex closure ≠ sum-lex):
  e2e `expensive/mivec/dsg` d20 3.24 → 3.80 ms, d15 1.12 → 1.21 ms.

## WP-118 — Downwards-closure type + simplification of the refinement internals: exploration + design (from WP-105; owner 2026-12-09)
- **Source**: WP-105 summary ("Profile shift / follow-ups", owner idea 12-09). Owner 12-09: WP-105 accepted, but its
  internals **need polishing / simplification** → this exploration, then its implementation **WP-119**, both before R3
  (WP-106 is the first heavy user of the context / `MIRecordMap`; R4 freezes the Python API).
- **Scope**:
  1. **Inventory** of every closure / lookup / coefficient structure and its consumers: `genMIVecDownwardsClosure`,
     `MIVecSGGenInstr`, `MIVecLookup`, `ClosureTrie`, `CTCoeffTrie`, `computeCTCoeffs`, the DSG whole closure, WP-105's
     `misc::dim_adapt_ref` (sparse keys, `MIKeyIndex`, `MISet`, `MIRecordMap`, `SparseMIEntry`) and
     `tools::dim_adapt_ref` (state reconstruction, active queue, batch loop, point counter); consumers: generation, DSG
     operators / indices, refinement engine, R3 indicators, Opticom (future).
  2. **Simplification review of WP-105's internals** (owner's polishing request; ≈ 2 600 lines in 30 files): what can be
     merged, dropped or written more simply; what the closure type replaces; which engine choices add complexity for
     little gain. Output: a concrete list for WP-119.
  3. **Interface proposal** `MIDownwardsClosure` (name open): keys (sparse / dense), hash index, optional dense levels,
     insert / neighbour lookups; coefficients by **composition** (policy: CT incremental on insert, Opticom global
     recompute, user-given) rather than a derived class.
  4. **Grid integration**: closure kept by the grid (eager vs. lazy) vs. reconstructed per call (today 1.3 / 3.9 / 6.2 ms at
     d = 10 / 50 / 100; also removes the `storesZeroCoeffs` split); measure judged generation and refine per-call cost for
     d = 2 … 100 (sparse keys pay at high d — measure d ≤ 5 too).
  5. **Opticom requirements** (no incremental update, zero coefficients rare). 6. **Migration order**: refinement internals
     first (WP-119), judged code (generation, DSG) last in separate WPs.
- **Cautions (WP-105)**: keep the grids' judged layout (contiguous `LvlMIVec`, canonical largest-first order, WP-117) and
  add the closure beside it, not as the storage; eager index ≈ 270 ns per MI (≈ 60 ms for a DSG d20 L6 with ~230k MIs
  vs. ~20 ms construction today) → lazy (first `refine` / operators that profit); keep it internal until refinement and
  Opticom have used it (`MIVec` is public + Python-bound).
- **Deliverables**: `results/WP-118/plan.md` (inventory, simplification list, interface, measurements, migration order,
  WP-119 scope + later WPs), prototypes only in `results/WP-118/`; owner checkpoint(s) in-session.
- **Dependencies**: WP-105 (accepted). **Effort**: ≈ 1 session. **Risk**: design quality. **Functional change**: none
  (study; no production source change). **Status**: **accepted** (2026-12-09; 38f4bbb0d) · owner-placed.
- **Result** (summary `summaries/WP-118-closure-type-exploration.md`, plan `results/WP-118/plan.md`): inventory of 14
  closure / lookup / coefficient structures (overlaps: two hash indices, `MISet` stores every MI twice, per-call
  reconstruction, two coefficient computations); owner checkpoint decisions D1–D8 (plan §7): coefficient-independent
  `misc::MIDownwardsClosure` (dense levels, additive hash, open addressing, neighbour lookups, per-dim max, maximal MIs
  as incremental meta-value, one **virtual** insertion primitive) + coefficient subclass owning all CT coefficients via a
  `CTCoeffStrategy` (regular: incremental + batch d-sweep + init from known coefficients; Opticom later: lazy recompute);
  grids store it (V1); exceptions in an in-place refine may leave the grid destroy-only (D4); active = maximal per call
  (D5); split WP-119 → 120 → 121 → 122 (D6); generation cost budget (D7). Prototype (1 t, tuned allocator): engine
  1.02 / 1.04 / 1.26 / 1.26 / 1.22 / 1.18 / 1.16x at d = 2 / 3 / 5 / 10 / 20 / 50 / 100; forward lookups before a
  candidate are redundant (active MI has no forward neighbour); eager dense index on DSG d20 L6 generation +76 % → lazy.

## WP-119 — Closure types + refinement engine on them (from WP-118; owner 2026-12-09)
- **Source**: WP-118 plan §3, §4 (S1–S9), §6 (scope), §7 (owner decisions D1, D2, D5, D6). Order (owner): WP-119 →
  WP-120 → WP-121 → WP-122 → WP-106 → WP-107.
- **Scope** (no judged code):
  1. New internal types: `misc::MIDownwardsClosure` (name proposed by the owner; contiguous dense levels, additive hash
     `mi_hash` (kept, moves with the closure), open-addressing index; `find`, forward / backward neighbour (O(1) hash),
     one **virtual** insertion primitive + non-virtual wrappers (e.g. `insertNeighbour`), per-dimension maximum,
     **maximal MIs as meta-value** maintained incrementally, construction from any MI set (one-pass closure)) and the
     **coefficient subclass** (name open, e.g. `misc::CTCoeffMIClosure`; overrides the insertion: base insert, then
     informs its strategy; coefficient of an MI, all / non-zero MIs with coefficients) with `std::unique_ptr<CTCoeffStrategy>`;
     only the **regular** strategy (incremental Gray-code backward-box update from `MISet`, batch d-sweep on the index,
     initialisation from known coefficients); interface designed for a lazy Opticom strategy (dirty on insert,
     recompute on access) but not implemented; no user-given strategy. Shared open-addressing table / hash helper
     (from `MIKeyIndex`, sparse-key part removed).
  2. Engine rebuilt on the subclass: **S1** dense keys only (`SparseMIEntry`, `MIKeyIndex` sparse part, `MISet` removed;
     no zero-component probes / `equalsProbe` / `equalsNeighbour` / `buildCandidateKey`); **S2** coefficients only
     through the subclass (`insertWithCoefficient` gone); **S3** no forward lookup before a candidate (assert the
     invariant "active MI has no forward neighbour"); **S4** candidates = (dimension, points), count O(1) from the parent
     (n_k(ℓ_k+1) / n_k(ℓ_k), saturating; `TensorGridPointCounter`'s lvl-0 product gone); **S5** point counts from
     `Lvl2GPCntFunc` + boundary rule, nodes only for the set's levels (no headroom lines: 2.2 ms per call at d = 2 / L16);
     **S6** maximal MIs from the meta-value (`reconstructState` → closure construction from the grid's MIs; per-call
     construction stays until WP-120); **S7** `MIRecordMap<T>` on the shared table (dense keys; lookups by (context,
     index) / dense MI; its keys are not closed → table, not the closure class); **S8** engine tidy-up (criteria by
     value, `size_t` in the public context, context refers to closure + nodes instead of 5 references, private
     operations documented / TODOs closed; engine 555 → ≈ 350 lines); **S9** `refinement.{hpp,cpp}` merged into the
     engine, `RefinementResult` → statistics + grown closure. Directory `miscellaneous/dimension_adaptive_refinement/`
     keeps only `MIRecordMap` (or it moves next to the closure). Not dropped: `ActiveQueue`, `criteria_validation`,
     `batch_loop` (small, used by R3).
- **Behaviour**: none changed — results bitwise to WP-105's oracles (naive reference, `computeCTCoeffs`, fresh grid);
  exception guarantee unchanged (engine still works on its own copy until WP-120); public refine API unchanged.
  Internal API changes: `DimAdaptRefContext::getMISet()` → closure access (named after the type); `MIRecordMap` lookups.
- **Tests**: closure (lookups, maximal meta-value == brute force, construction == `genMIVecDownwardsClosure` set,
  virtual insertion through a base reference keeps coefficients in sync), regular strategy == `computeCTCoeffs` at every
  prefix (d = 1 … 50), batch == incremental, a test-only lazy strategy (computes once per access burst); `mi_set_test` →
  closure / subclass tests (same oracles); WP-105's `sparse_grid_refine_test` / `sparse_grid_refine_exceptions_test`
  unchanged except internal-API adaptations.
- **Benchmarks**: `micro/dim_adapt_ref/…` (engine, reconstruct, refine keep their names; `mi_set_insert` / `neighbours`
  → new names) vs. WP-105, allocation-heavy cases in their own process + default and tuned allocator (LESSONS.md);
  e2e neutrality `^(quad/sg|mivec)/`.
- **Evidence** (WP-118 prototype `results/WP-118/proto/`, 70 / 70 checks): engine 1.02–1.26x at d = 2 … 100 (tuned),
  d50 default allocator 35.9 → 19.7 ms; forward lookups 10–15 % of the engine at d ≥ 10.
- **Expected**: engine ≈ 1.2x faster bookkeeping; ≈ −600 net library lines (2 583 → ≈ 2 000 incl. the new general
  types), 30 → ≈ 24 files. **Risk**: low–medium (new types; prototype passes the oracles).
- **Dependencies**: WP-118 (accepted). **Effort**: ≈ 1 session. **Status**: **accepted** (2026-12-09, commit pending) · owner-placed.
- **Result** ([summary](summaries/WP-119-closure-types-engine.md)): types in `multiindices/` (namespace `sgpp::combigrid`,
  umbrella header, not Python-bound yet; owner in-session: not `misc`, `levels()` → `operator[]`, deep copies via
  `CTCoeffStrategy::clone()`, no template); engine 1.08–1.11x tuned, refine bitwise; costs: per-call state 0.70–0.91x,
  insert 469 / 557 / 820 ns per MI (d10 / 50 / 100); −600 lines missed (general types ≈ 50 % docs).

## WP-120 — Grids store the closure (judged code; from WP-118; owner 2026-12-09)
- **Source**: WP-118 plan §3.3, §6 (WP-120 scope + "Which tensor grids each operation sees"), §7 (D3, D4, D7, D8).
- **Scope**: `SparseGridBase` stores the coefficient subclass (V1: canonical largest-first order over the whole closure,
  non-zero TGs as a contiguous prefix, c = 0 MIs after it; sorting permutes levels, hashes, coefficients, maximal flags
  together; index built lazily and remapped through the permutation, no rehash); `SparseGrid` / `DeltasSparseGrid`
  differ only in the exposed TGs and node slots; refine stays on `SparseGrid` (DSG refine + moving `refine` up: WP-109).
  Generation through the strategy: complete grids hand over the closure + closed-form coefficients (initialisation);
  `MIVecSGGenInstr` hands over its closure, the batch d-sweep replaces `computeCTCoeffs` there (1.7–4.7x at 1 t;
  measure at 16 t). In-place `SparseGrid::refine`: no reconstruction, sort + node slots once at the end;
  `storesZeroCoeffs` and `RefinementResult`'s MI copy disappear (S10).
- **Owner decisions at the start** (present, then implement): (1) `getLevels()` (`const LvlMIVec&`, Python-bound,
  ≈ 28 call sites): (a) `LvlMIVecView` of the exposed TGs + Python `%extend` copy (recommended), (b) whole closure + new
  getter for the exposed TGs (silent change), (c) separate `LvlMIVec` of the non-zero TGs (2x levels); also
  `operator==` (closure + coefficients vs. exposed sequence), `getCoefficients` span of the prefix. (2) Confirm the
  per-operation table (D8; plan §6): a grid's TGs = the ones it combines (SG prefix, DSG all) + one const accessor to
  the whole closure; by-MI TG lookup through the closure's hash; protected `perf_reference` / `perf_e2e` keep `nTG()` /
  TG iteration meaning for `SparseGrid`.
- **Functional change agreed (owner D4, 2026-12-09)**: an exception from the indicator or node generation during an
  in-place refine may leave the grid destroy-only (as every non-const grid operation, like `assignTensorGrids`);
  invalid criteria still throw before any change. Docs + exceptions test adapted.
- **Open check**: with a non-regular strategy (Opticom) a maximal MI can get c = 0 → compute SG meta values / node
  slots from the exposed TGs, keep node slots for the whole closure (refinement needs them).
- **Evidence / expected**: refine per call −1.5 / −13 / −26 ms (default allocator; tuned −1.0 / −4.2 / −6.4 ms) at
  d = 10 / 50 / 100; operators neutral (same prefix layout); MIVec SG d10 S12 stores 2 724 → 14 384 MIs, ≈ +0.6 ms on
  16.8 ms generation; complete SG at d ≥ 10 unchanged; owner accepts reasonable generation / memory increases (D7).
- **Tests / benchmarks**: all grid / operator / refine tests; refcheck (structure bitwise); judged A/B `micro/gen/…`,
  full e2e suite + memory; `SG_PYTHON=1` + Python examples (getter changes).
- **From WP-119** (accepted 12-09): types `MIDownwardsClosure` / `CTCoeffMIClosure` / `CTCoeffStrategy` /
  `RegularCTCoeffStrategy` in `multiindices/` (public C++, not Python-bound), `misc::MIHashIndex`; context accessors
  `getCTCoeffMIClosure()` / `getMI(idx)`, `getCoefficient` no longer `noexcept`. WP-119 made a refine call that adds
  nothing 0.91 / 0.75 / 0.70x slower (tuned, d10 / 50 / 100; d100 13.6 → 19.3 ms; `reconstruct` d100 ≈ 35 % closure
  construction, ≈ 12 % initial point counts). **Owner 12-09**: getting this back is nice to have only, like any
  optimization without significant downsides (e.g. code complexity); the runtime of **realistic refinement calls** (that
  add MIs) matters much more → judge the refinement by realistic calls (`micro/dim_adapt_ref/{engine,refine}` default +
  tuned), report the empty call only as a side number. Batch CT coefficients vs. `computeCTCoeffs` (1 t, final refinement sets) 2.1 / 6.1 / 9.3x (d10 / 50 / 100).
  Owner: `SparseGridBase::getLevels()` gets **renamed** (name open; part of start decision 1). Behaviour detail: a node
  generation failing for a level of the first round now throws after `beginRefinement` (no headroom lines) — with D4
  this becomes "grid may be destroy-only".
- **Dependencies**: WP-119 (accepted). **Risk**: medium–high (judged storage, public getters, bindings). **Status**:
  **accepted** (2026-12-10; b460559e9) · owner-placed.
- **Result** (summary `WP-120-grids-store-closure.md`): owner decisions (1) `getLevels()` → `getTensorGridMIs()`
  (`LvlMIVecView`; Python copy), `operator==` = closure + coefficients as sequences + nodes, (2) `enum class TGSelection
  {NonZeroCoeff, All}` on `nTG`, ranges, `getTensorGridMIs`, `getCoefficients`, by-MI lookup (no-arg = grid type's
  default: SG `NonZeroCoeff`, DSG `All`), layout A for both types (c ≠ 0 first, then c = 0, each canonical). Lazy
  thread-safe closure index, `permute`, `SGGenInstr::genCTCoeffMIClosure()` (MIVec: parallel batch sweep replaces
  `computeCTCoeffs`), in-place refine (D4). Realistic refine calls 1.30–1.57x, MIVec generation 1.42–2.50x, suite
  1.011x, memory 1.002; complete-grid generation 0.92–0.95x (micro); OpenBLAS-window regressions on 2 short mivec
  cases (→ WP-123). SG results bitwise, DSG with c = 0 MIs round-off (agreed order).

## WP-121 — Code-base cleanup around `MIDownwardsClosure` (from WP-118; owner 2026-12-09)
- **Type**: refactoring / clean-up (+ test-suite runtime).
- **Why**: once grids store the closure (WP-120), code that manages levels, coefficients, closures and lookups on its own
  becomes redundant or simpler (module-wide, centred on the closure type; WP-122 does the same for the refinement).
- **Scope** (plan §6): grids (`SparseGridBase` / `SparseGrid` / `DeltasSparseGrid` storage + WP-117 sort / permutation /
  sortedness check on the closure, `assignTensorGrids` / `setTensorGrids` signature → closure, `operator==`,
  `computeMetaValues`, lookup by MI, `TensorGridCTDataIterator` / views); generation (`SGGenInstr::genFull /
  genReducedMIVecWithCoeffs`, `MIVecSGGenInstr`, `CompleteSGGenInstr` closed forms as the regular strategy's
  initialisation, `deltas_sparse_grid_generation`, node generation from the closure's per-dim maxima); MI utilities
  (`MIVec::lookup` / `MIVecLookup` + functors, `computeCTCoeffs` / `Naive` / `Single`, `isMIVecDownwardsClosed` 2^d → d
  lookups or the closure (**absorbs WP-31**), `genMIVecDownwardsClosure`, `paretoMaxima` for closed sets = maximal MIs,
  `downwards_closedness`); operators' TG access, textbook operators, DSG indices (keep `ClosureTrie` / `CTCoeffTrie` for
  their access pattern; check construction / `findLeaf` against the closure), cross-call operator data; `combigrid.i`;
  tests, micro benchmarks (`micro/mivec/…`, `micro/gen/…`), examples, module reference / Doxygen.
- **Output**: prioritized list (lines, risk, judged impact) + implementation of the internal items in-session; public-API
  items (`MIVec` members incl. retire / keep `MIVecLookup`, generation-instruction getters, `getLevels`) as owner
  decisions with options.
- **Evidence**: tests unchanged + passing; refcheck OK (structure bitwise); judged A/B `micro/gen/…`, `micro/mivec/…`,
  full e2e if grid / operator code changes; `SG_PYTHON=1` + Python examples if the umbrella header changes.
- **Test-suite runtime** (owner 2026-12-09): the whole Boost suite (`test_combigrid_boost`) takes ≈ **346 s** — too long.
  Measure per-suite / per-case times (e.g. `--report_level=detailed`, `--log_level=test_suite` timestamps; debug and
  normal build), find the dominant cases and cut their cost (sizes, repetitions, redundant oracles / sweeps, naive
  references at high d, cases made obsolete by the closure) without losing coverage or portability (CLAUDE.md §4:
  scope may adapt to the environment, every branch stays covered); report before / after times per build. Refinement-test
  items (WP-105 / 119 suites) may be listed for WP-122 instead if they depend on its cleanup.
- **Expected**: less duplicated code; judged neutral or better (e.g. generation without `MIVecLookup`); a markedly
  shorter test run. **Risk**: medium (judged code, public API). **Dependencies**: WP-120, WP-124, WP-125 (accepted). **Status**: **accepted**
  (2026-12-12; 94aae41d2) · owner-placed.
- **Result** (summary `summaries/WP-121-closure-codebase-cleanup.md`; owner decisions `results/WP-121/decisions.md`):
  `computeCTCoeffs` / `Naive` / `Single` + `tools/combitech_coefficients/` deleted (umbrella header, `combigrid.i`; protected
  `perf_reference.cpp` / `benchmarks/multiindex_vector` patched by the owner + rehashed; micro `mivec/ct_coeffs`,
  `dim_adapt_ref/ct_coeffs_compute` retired; tests use a brute-force oracle); `MIVecLookup` + functors / `LvlMIVecLookup` /
  `MIVec::lookup()` → header-only `misc::MIVecNeighbourIndex<T>` (`isMIVecDownwardsClosed` d backward lookups per MI, in
  its header; Pareto maxima d forward lookups; **WP-31 done**); `canonicalOrder` → `tools::sparse_grid::largestFirstOrder`
  per part + stable c ≠ 0 / c = 0 partition in `CTCoeffMIClosure::sortTensorGrids`; `genCompleteSGMIs` emits c ≠ 0 first
  (each part sum-lex) → complete grids need no sort; closure ctor maxima serial below `MIN_TG_FOR_CONCURRENCY`;
  `CTCoeffMIClosure(MIDownwardsClosure[, coefficients], strategy)`, renames `getMI` / `getCoefficients` / `getCoefficient`,
  `permuteRows(std::span<T>, …)`; `MIVecSGGenInstr` owns an `MIDownwardsClosure` (`explicit (LvlMIVec)` closing ctor,
  `explicit (MIDownwardsClosure)`, set-equality `operator==`, Python keep-alive removed); shared `misc::groupByDepth` /
  `copyColumns` for `CTCoeffTrie` (c ≠ 0 prefix, asserted) and `ClosureTrie` (**`CTCoeffTrie` prefix item done**); dead
  code (node-lookup builder + test, `misc::PairHash`, stale `multiindex_vector.cpp`). Tests debug 264.7 → 176.5 s, normal
  83.3 → 47.6 s (coverage kept). Results bitwise; suite 0.989x (placement), `expensive/` 1.000x, memory 0.997; complete
  generation 1.04–1.66x (WP-120's regression gone); MI-vector setup + generation +0.1–2.2 ms (owner 12-12: (c) accept
  for now); `refine_steps10` 0.937 / 0.966 / 0.992x → WP-122.
- **From WP-120** (accepted 12-10; observed, not measured unless noted):
  - Public API (owner decisions with options): `SGGenInstr` — grids use only `genCTCoeffMIClosure()` → `genFull /
    ReducedMIVec[WithCoeffs]` as non-virtual helpers on the closure (one virtual per instruction; Python-bound);
    `computeCTCoeffs` / `MIVecLookup` / `MIVec::lookup()` have no production user left (tests, micro,
    `isMIVecDownwardsClosed`) → retire, or forward to the closure (`isDownwardsClosed` 2^d → d lookups per MI);
    read-only utilities (`CTCoeffMIClosure` ctors, `genMIVecDownwardsClosure`, `isDownwardsClosed`) taking
    `LvlMIVecView` (removes `LvlMIVec(grid.getTensorGridMIs())` copies in tests).
  - Internal: drop `CTCoeffMIClosure(const LvlMIVec&, span)` (tests / micro only); `tensorGrids(nonZeroOnly)` after the
    generation item. **Complete-grid generation +7–9 %** (micro DSG d20 L6 19.7 → 21.3 ms, d15 L7 0.92x, SG equi b1 d10
    L7 0.95x default / 0.78x tuned): skip split + order vectors when all c ≠ 0 (every complete grid with d > L), parallel
    maxima pass in the closure ctor (was `computeComponentWiseMax`). Closure levels as `LvlMIVec` carry `MIVec`'s caches
    + an aliasing check per append (`ct_coeffs_batch` 0.89–0.94x) → plain vector + `LvlMIVecView` (needs a buffer
    hand-over from `MIVec` for `ofDownwardsClosedSet`). DSG `CTCoeffTrie` could take the `NonZeroCoeff` prefix and drop
    its zero check. DSG operators +1–4 % unexplained (also cases with unchanged order) → check for a layout effect.
  - Measure generation changes at 16 t also with `OPENBLAS_NUM_THREADS=1` (LESSONS WP-120 note) unless WP-123 settled it.
- **From WP-124** (accepted 12-11): **done** — `SGGenInstr` has one virtual `genCTCoeffMIClosure()` (`genFull / ReducedMIVec
  [WithCoeffs]` removed, not kept as helpers), `CompleteSGGenInstr` closed forms as the regular strategy's initialisation
  (`typeid` check), `MIVecSGGenInstr` via `downwardsClosure()`, `CTCoeffMIClosure(const LvlMIVec&, span)` dropped,
  `tensorGrids(nonZeroOnly)` removed, `MIDownwardsClosure` construction simplified. **Changed**: closure ctors take
  `LvlMIVec` **by value** (buffer hand-over; a view would force a copy) → the `LvlMIVecView` item stays open only for
  `genMIVecDownwardsClosure` / `isDownwardsClosed`; "closure levels as plain vector": the by-value ctor is the hand-over
  point. **Still open**: complete-grid generation +7–9 % (split / order vectors, serial maxima), `computeCTCoeffs` (kept:
  protected `perf_reference.cpp`) / `MIVecLookup` / `isMIVecDownwardsClosed`, DSG `CTCoeffTrie` prefix, test-suite
  runtime. Closing ctor from an lvalue copies the whole buffer, then hashes (`ct_coeffs_batch` d50 / d100 0.98x; no judged
  user) → optional overload hashing while copying, if a consumer appears. cpplint: `MIVecSGGenInstr(const LvlMIVec&)`
  not `explicit` (public API; = hygiene B6 / V). `SGCoreAttributes::operator==` compares strategies by type → a
  parameterised strategy (Opticom) needs a virtual equality.
- **From WP-125** (accepted 12-11): **done** — "`assignTensorGrids` / `setTensorGrids` signature → closure" (both removed;
  one protected `updateClosureDependentData()` after `getClosure()` changes), `SparseGridBase` TODOs (rename
  `setTensorGrids`, virtual `computeMetaValues` → virtual update), node-kind code out of SG / DSG (`SGNodeHandler(storage,
  deltaNodes)` + `update`). Coefficients now live in `CTCoeffMIClosure` (strategies stateless) → re-check the DSG
  `CTCoeffTrie` prefix item against `nNonZeroPrefix()`. Rest unchanged.

## WP-122 — Final cleanup of the refinement code (from WP-118; owner 2026-12-09)
- **Type**: refactoring / clean-up.
- **Why**: WP-119 / 120 change the refinement in two steps with transition code; a last review on the final state before
  R3 builds on the context / `MIRecordMap` and R4 freezes the Python API.
- **Scope** (plan §6): public API (`DimAdaptRefContext` accessors / index type, `DimAdaptRefIndicator` hooks /
  `adoptCoreAttributes`, `DimAdaptRefBatch`, `DimAdaptRefCriteria`, `DimAdaptRefStatistics` (e.g. `reconstructionSeconds`,
  `initialBatchSize`), `DimAdaptRefStopReason`, `SparseGrid::refine` docs); engine + helpers (leftovers of the per-call
  closure construction, `RefinementResult`, `criteria_validation`, `ActiveQueue`, `batch_loop`, constants; methods > 30
  lines, TODOs); closure types (members without consumers, virtual insertion path, naming, directory / namespace layout
  `misc::dim_adapt_ref` vs. the closure's own); grid-side refinement members / docs; tests (duplicated helpers, naive
  reference, transition-only cases); `micro/dim_adapt_ref/…` cases whose meaning disappeared; documentation (module
  reference, Doxygen, the CLAUDE.md text drafted for R4 — §6 "Not implemented" + gotchas: refine invalidates views,
  exception leaves a destroy-only grid — Documentation backlog N / O).
- **Output**: prioritized list + implementation of internal items; public-API items (context, statistics, criteria) as
  owner decisions with options. **Evidence**: WP-105 / 119 / 120 tests unchanged + passing (bitwise);
  `micro/dim_adapt_ref/…`, `micro/gen/…` neutral; e2e `^(quad/sg|mivec)/` if grid code is touched; `SG_PYTHON=1` if an
  umbrella-header type changes.
- **From WP-119**: closure insert is now the largest bookkeeping item (≈ 10 of 22.8 ms engine at d50, ≈ 18 of 43.3 at
  d100; 469 / 557 / 820 ns per MI vs. 315 / 229 / 271 before): O(d) compares per box member + maximal-flag lookups that
  duplicate the Gray walk's → options: per-dim max in the primitive's backward loop, let the strategy reuse the
  primitive's backward neighbours, `insertNeighbour` with the parent. Line target missed (1 449 code lines; general types
  docs-heavy) → trim once WP-120 / 121 use them. `DimAdaptRefContext` → struct (owner follow-up after WP-120).
  `MIView` → `std::span` case by case (owner). Measure the insert options with `micro/dim_adapt_ref/closure_insert`.
- **Expected**: smaller consistent refinement code; no performance change. **Risk**: low. **Dependencies**: WP-121, WP-126.
  **Status**: **accepted** (2026-12-13; 5ed9fbc80) · owner-placed (before WP-106).
- **From WP-120** (accepted 12-10): nodes twice per refine (engine builds its own regular-node handler, the grid
  regenerates its handler afterwards) → for SG start from the grid's handler and hand the engine's back (not DSG /
  WP-109: delta nodes); point counts twice (engine per call for all closure MIs ≈ 12 % of state preparation at d100, and
  `computeMetaValues`, discarded) → keep them in the grid; the engine needs `const SparseGridBase&` only for core
  attributes + node storage → pass those; merge the one-line `refine()` wrapper into the class (S9 leftover); active =
  maximal at the start: copy the closure's flag array instead of the per-MI `isMaximal` loop; d100 allocator bimodality:
  reserve the closure from `maxTensorGrids`; `reconstructionSeconds` now means "state preparation" → rename or drop;
  context → struct; open TODOs in `ct_coeff_strategy.hpp` (`coefficients()` docs, lazy-strategy concurrency) and
  `ct_coeff_mi_closure.hpp` (`operator[]` → (MI, coefficient), rename `tensorGrids()`); micro cases whose meaning is gone:
  retire / rename `reconstruct_state`, `assign_input_copy`, `ct_coeffs_compute`; `engine` now runs on a copied closure.
  Judge by `micro/dim_adapt_ref/refine_steps10` (new in WP-120; realistic calls) + `refine` / `engine` tuned.
- **From WP-124** (accepted 12-11): TODO "rename `tensorGrids()`" obsolete (removed); micro `reconstruct_state` retired
  (its ctor is gone), `assign_input_copy` / `ct_coeffs_compute` remain; open TODOs unchanged (`ct_coeff_strategy.hpp`
  `coefficients()` docs / lazy concurrency, `ct_coeff_mi_closure.hpp` `operator[]` → (MI, coefficient)). New
  `CTCoeffStrategy::cloneWithoutState()`: subclasses of a concrete strategy must override `clone` + `cloneWithoutState`
  (`@warning`) — review with the virtual insertion path.
- **From WP-125** (accepted 12-11): **done** — one-line `refine()` wrapper merged (engine class `DimAdaptRefEngine`, files
  `dim_adapt_ref_engine.*`), TODOs in `ct_coeff_strategy.hpp` (docs, lazy concurrency → once flag) and
  `ct_coeff_mi_closure.hpp` (`operator[]` → pair), `cloneWithoutState` removed (strategies hold no closure state), micro
  `assign_*` re-implemented (same names / work). **Still open**: nodes twice per refine (engine handler + grid update;
  `SGNodeHandler::update` is a no-op only for unchanged levels → hand the engine's handler over), point counts twice,
  context → struct, `reconstructionSeconds` naming, micro `ct_coeffs_compute`; **insert cost** now +≈ 100 of ≈ 7000
  instructions per insert (`CTCoeffMIClosure::insert` wrapper + strategy call through a span; single `refine` / `engine`
  calls tuned 0.97–0.98x, `closure_insert` 0.965–0.99x) → options: `RegularCTCoeffStrategy` appends itself, or a
  non-virtual fast path; judge with `refine_steps10` (realistic, neutral now) + `closure_insert`.
- **From WP-121** (accepted 12-12): `micro/dim_adapt_ref/ct_coeffs_compute` **retired**. **New cost**: the grid sorts after
  every refinement step (stable c ≠ 0 / c = 0 partition permute of closure, index, flags, coefficients, scratch, then each
  part's order permute): `permuteRows` / `MIHashIndex::permute` 5.7 % → 12.1 % of `refine_steps10` d10; `refine_steps10`
  0.937 / 0.966 / 0.992x (d10 / 50 / 100; tuned 0.944 / 0.967 / 0.984). A composed permutation was tuned 1.03–1.08x but
  default-allocator d50 / d100 0.915 / 0.858x (fresh n·d buffer per step; LESSONS) → retry with a reused scratch (owner).
  **MI-vector pipeline** (instruction closes + indexes, grid copies, then sorts an unsorted closure): +0.1–2.2 ms setup +
  generation (`mivec/sg/cc-exp/b1/d20/S7` 0.924x); owner 12-12 **(c) accept for now**; options if the sort work here makes
  them natural: (a) the instruction keeps its closure sorted / partition-free (e.g. sum-lex output; −1 ms at d10), (b)
  composed permute with reused scratch (needs a scratch owner, e.g. the grid) — present as owner decisions with numbers.
  Owner TODO: `sortTensorGrids` → `sortLargestFirst`. Default-allocator bimodality of refine / engine d100 unchanged (judge
  tuned). Test-suite runtime next: `complete_grids_are_exact_on_the_spaces_of_their_rules` (5.1 s debug), golden-value
  pins, refinement suites.
- **From WP-126** (accepted 12-12): **done** — owner TODO `sortTensorGrids` → `sortLargestFirst`; hygiene C (dead files),
  T (commented-out partition code), all of Y; WP-118 §6 "not migrated: `genMIVecDownwardsClosure`" (deleted). `MIVec` is a
  plain list; every set question is a `MIDownwardsClosure` member (`sameSet`, `getLvlSum(s)`, `getMIs()`, maxima); one
  neighbour lookup `misc::findNeighbourRow`. **Changed**: the closure stores level sums (4 B / MI) and permutes levels,
  level sums and maximal flags in one multi-array `tools::permuteRows` walk → the per-step sort cost includes them
  (`closure_insert` 0.98–0.99x tuned from the extra sum per insert); option (b) (composed permute with reused scratch)
  can build on the multi-array `permuteRows`. **Opportunity** (only if it simplifies or gains significantly, owner 12-01
  rule): `permuteRows` copies 1-entry rows via `memmove` with a runtime width → a width-1 path would speed up the
  coefficient / hash walks (shuffled assignment: walk + memmove ≈ 18 % of the call). Placement: the shared header lookup
  costs the closing constructor ≈ 2.5 % vs. a TU-local copy (i-cache) → a candidate only if options (a) / (b) are done.
  **Unchanged**: point counts twice, nodes twice, insert cost.

- **Result** (summary `summaries/WP-122-refinement-final-cleanup.md`, decisions `results/WP-122/decisions.md`; accepted
  2026-12-13): owner decisions — context = plain struct (fields + tensor-grid getters, `.cpp` deleted, 153 → 75 lines),
  `reconstructionSeconds` → `preparationSeconds`, `initialBatchSize` kept, `MIView` unchanged (WP-107). Engine without
  `SparseGridBase` dependency, extends the grid's node handler (nodes once per call; owner renamed `nodes` →
  `nodeHandler`); active = copy of `getMaximalFlags()`; `ActiveQueue` tie-break via `getMI`; doc / TODO fixes; micro
  `reconstruct` → `refine_adds_nothing`; module reference updated; CLAUDE.md draft for R4. Point-count hand-over v6
  measured and dropped by the owner (v8). src −78 lines net; results bitwise; e2e 1.008x (noise), memory 1.006 (0 flags);
  refinement micro 0.98–1.04x. Not done (recorded): insert-path options (strategy reusing backward neighbours, non-virtual
  fast path ≈ 1.4 %), `permuteRows` width-1 (≤ 2 %), closure reserve from `maxTensorGrids`, `RegularCTCoeffStrategy`
  `final` (API restriction → hygiene Z), MI-vector options (a) / (b) (no sort change here).

## WP-124 — Pre-cleanup: the owner's biggest points (owner 2026-12-10)
- **Type**: refactoring / clean-up.
- **Why**: before the two planned clean-up WPs (WP-121 module-wide around the closure, WP-122 refinement code) the owner
  wants a small package that cleans up the biggest points the owner noticed; the owner states them to the work session
  directly (not recorded here beforehand).
- **Scope**: the owner's points only; agree scope / interface changes with the owner in-session. Check the planned
  clean-ups (WP-121 / 122 entries incl. "From WP-119 / 120", Code-hygiene backlog, `results/WP-118/plan.md` §6) for
  overlap: take items that belong to a point naturally, avoid half-doing a planned item, report which planned items are
  done / obsolete / changed so WP-121 / 122 can be updated.
- **Evidence**: tests unchanged + passing; refcheck (structure / results bitwise where no numerics change); judged A/B
  (micro of the touched code; e2e when grid / generation / operator code changes; `SG_PYTHON=1` + Python examples when
  the umbrella header or bindings change).
- **Dependencies**: WP-120 (accepted). **Risk**: depends on the points (low–medium). **Effort**: 1 session (small).
  **Status**: **accepted** (2026-12-11; 7b8be9c95) · owner-placed (before WP-121).
- **Result** (summary `summaries/WP-124-pre-cleanup.md`): only owner point 1 (generation still designed around
  `pair<LvlMIVec, vector<CTCoeffType>>`): one virtual `genCTCoeffMIClosure()`; strategy in `SGCoreAttributes`
  (`cloneWithoutState()`); closure ctors `(nDim)` / `(LvlMIVec, bool assumeDownwardsClosed = false)`; complete closed
  forms only for the exact regular strategy (`typeid`); Python `getCoefficients([selection])` forwarder (not agreed
  beforehand; owner 12-11: keep, note in WP-107). Results bitwise, suite 1.000x, memory 1.002. The owner's further
  points → **WP-125**.

## WP-125 — Pre-cleanup 2: the owner's further points (owner 2026-12-11)
- **Type**: refactoring / clean-up.
- **Why**: WP-124 covered only the owner's first point; the owner has further clean-up points before WP-121 / 122 and
  states them to the work session directly (not recorded here beforehand).
- **Scope**: as WP-124 — the owner's points only; agree scope / interface changes with the owner in-session. Check the
  planned clean-ups (WP-121 / 122 entries incl. "From WP-119 / 120 / 124", Code-hygiene backlog,
  `results/WP-118/plan.md` §6) for overlap: take items that belong to a point naturally, avoid half-doing a planned
  item, report which planned items are done / obsolete / changed.
- **Evidence**: tests unchanged + passing; refcheck (bitwise where no numerics change); judged A/B (micro of the touched
  code; e2e when grid / generation / operator code changes; generation at 16 t also with `OPENBLAS_NUM_THREADS=1`,
  LESSONS WP-120 note; `SG_PYTHON=1` + Python examples when the umbrella header or bindings change).
- **Dependencies**: WP-124 (accepted). **Risk**: depends on the points (low–medium). **Effort**: 1 session (small).
  **Status**: **accepted** (2026-12-11; 6ad876c88) · owner-placed (before WP-121).
- **Result** (summary `summaries/WP-125-pre-cleanup-2.md`; owner point 2): protected virtual
  `SparseGridBase::updateClosureDependentData()` (cache clear → node-handler update → sort + meta) replaces
  `assignTensorGrids` / `setTensorGrids` / `tensorGridsUpdated`; ctors = `getClosure() = genInstr.genCTCoeffMIClosure();`
  + qualified update; base ctor `(attributes, misc::SGNodeHandler, TGSelection)`. `SGNodesHandler` → `SGNodeHandler`
  (hygiene U done) with `update(coreAttributes, maxLvls)` (no-op if unchanged, built aside). `CTCoeffMIClosure` owns the
  coefficients (+ once flag for lazy strategies, `nNonZeroPrefix()`, `operator[]` → pair, `mi(idx)`,
  `currentCoefficients()` unchecked); `CTCoeffStrategy` = `compute` / `inserted` / `memoryBytes` / `clone`
  (`cloneWithoutState` etc. removed). Engine `DimAdaptRefEngine` finished (wrapper removed; ctor bug fixed: validated the
  moved-from criteria). Owner rejected `addTensorGrids` per batch after the cost estimate. Behaviour: a failed update no
  longer leaves the grid unchanged (destroy / update again). Results bitwise; suite 1.000x; memory 1.003.

## WP-126 — Pre-cleanup 3: the owner's further points (owner 2026-12-12)
- **Type**: refactoring / clean-up.
- **Why**: after WP-121 the owner has further personal clean-up points before the refinement cleanup (WP-122) and
  states them to the work session directly (not recorded here beforehand), as in WP-124 / 125.
- **Scope**: the owner's points only; agree scope / interface changes with the owner in-session. Check the planned
  clean-ups (WP-122 entry incl. "From WP-119 / 120 / 124 / 125 / 121", Code-hygiene backlog incl. Y, `results/WP-118/plan.md`
  §6) for overlap: take items that belong to a point naturally, avoid half-doing a planned item, report which planned
  items are done / obsolete / changed so WP-122 can be updated.
- **Evidence**: tests unchanged + passing; refcheck (bitwise where no numerics change; `perf_reference` diff); judged A/B
  (micro of the touched code; e2e when grid / generation / operator code changes; generation at 16 t also with
  `OPENBLAS_NUM_THREADS=1`, LESSONS WP-120 note; operator deltas in untouched code: `perf stat` instructions first,
  LESSONS WP-121 note; `SG_PYTHON=1` + Python examples when the umbrella header or bindings change).
- **Dependencies**: WP-121 (accepted). **Risk**: depends on the points (low–medium). **Effort**: 1 session (small).
  **Status**: **accepted** (2026-12-12; d5c75b9a5) · owner-placed (before WP-122).
- **Result** (summary `summaries/WP-126-pre-cleanup-3.md`, decisions `results/WP-126/decisions.md`; owner point 3: one
  landscape for MI lists and sets): composition, not inheritance (`MIVec`'s write interface would break the closure's
  invariants). `MIVec` = container: `downwardsClosure`, `componentWiseMax`, `paretoMaxima`, `moveMI` (use `vec[d] =
  vec[s]`) and the cache machinery removed; read-only `isDownwardsClosed()` on `MIVec` / `MIVecView` (owner moved it from
  the closure to the list types; `tools::isDownwardsClosed`, explicitly instantiated). `MIDownwardsClosure`: `sameSet`,
  level sums `getLvlSum(s)` (`LvlType`), `levels()` → `getMIs()` (`LvlMIVecView`), maxima + level sums in one pass;
  `CTCoeffMIClosure` keeps its `LvlMIVec` ctors. `misc::findNeighbourRow` shared by closure lookups and the list check.
  Multi-array `tools::permuteRows`. `sortTensorGrids` → `sortLargestFirst(nGP)`. Python option (i): set methods removed
  from `LvlMIVec`, closure bindings with WP-107. 10 files deleted; src −991 lines. Results bitwise; suite / `expensive/`
  / OpenBLAS = 1 subset 1.000x; memory 1.007 (2 MEM+ ≈ +0.6 MiB); complete-grid generation 1.15–1.22x (d15 / d20);
  `dsg_assign_shuffled` 0.96x tuned, `complete_closure/d6/L12` 0.94x (+21 µs).

## WP-127 — Refinement steps: merge the new MIs into the canonical order instead of a full re-sort (owner 2026-12-13; from WP-122 / WP-117 / WP-121)
- **Type**: optimization — success = refinement calls measurably faster (`micro/dim_adapt_ref/refine_steps10` d10 / 50 / 100
  tuned + default allocator; e2e refinement cases if WP-95 has added them), order and results bitwise unchanged, generation /
  suite neutral, lasting complexity small.
- **Why**: every closure change ends in `updateClosureDependentData()`, which sorts the whole closure into the canonical
  largest-first order (c ≠ 0 / c = 0 partition, per part: head ≥ total/4096 points by count, rest sum-lex via radix keys,
  `isTailSumLex` check, then `tools::permuteRows` / `MIHashIndex::permute` walks). After a refinement step the old part is
  already canonical and only a few MIs are new, so a full radix sort + permutation is mostly wasted.
- **Evidence**: WP-122 profile of `refine_steps10` d100: sort ≈ 24 % (`largestFirstOrder` + `radixKeys` + `isTailSumLex`),
  meta pass 10 %, inserts ≈ 8 %. WP-105: sort 0.27 / 4.0 / 9.8 ms (1 t) of a refine call ≈ 3 / 10 / 12–16 % (d10 / 50 / 100).
  WP-121: sort after every step made `permuteRows` / `MIHashIndex::permute` 5.7 → 12.1 % of `refine_steps10` d10
  (0.937 / 0.966 / 0.992x). WP-117 (follow-up 1, owner 12-08 "not planned", revived 12-13): a "canonical + new" input fails
  the sortedness check → full serial radix (d + 1 passes) + cycle walk (shuffled DSG d20 L6 5.6 → 38.4 ms at 16 t).
- **Idea** (session designs and measures): detect the canonical run, sort only the new / moved MIs, merge in one O(n·d)
  pass (or O(n + k log k) with an index-based merge). Complications to handle generically: coefficient updates move
  existing MIs between the c ≠ 0 and c = 0 parts; the head threshold (total/4096) shifts as the total grows (MIs cross the
  head boundary); point counts / level sums / maximal flags / coefficients / hash index must follow (multi-array
  `permuteRows`, WP-126). Optional in the same session (present as owner decisions with numbers): WP-121 options (a) the
  instruction keeps its closure sorted / partition-free (MI-vector pipeline −≈ 1 ms at d10) and (b) composed permutation
  with a reused scratch (dropped earlier only for the fresh n·d buffer per step).
- **Expected gain**: refinement steps up to ≈ 1.1–1.3x at d50 / d100 (sort share → merge share); judged suite neutral (no
  refinement case before WP-95); DSG refine (WP-109) benefits as well.
- **Risk**: order contract (CLAUDE.md §6 "Tensor-grid order") must hold exactly → test merged order == full sort for random
  refinements, shuffled inputs, partition and head-boundary moves, both grid types; complexity S–M.
- **Dependencies**: WP-122 (accepted). Better after WP-95 (judged refinement cases), before WP-109. **Status**: planned ·
  **owner-placed** (2026-12-13: after WP-95, before WP-109).
- **From WP-106** (real indicators, 16 t): grid update after a refine call (per-step sort + meta) 0.4–6 % at d10, 3–11 % at
  d50, **4–17 %** at d100 (`results/WP-106/feature/pipelines-t16.md`).
- **From WP-95** (accepted 2026-12-14): judged cases now exist — `refine/` metric `update` (grid update after each call)
  and `refine` (8-round A/A: `update` CIs ±0.2–4 %, cheap cases ≤ ±1 %). Step-wise vs. one call for the same set (gauss
  d100, R1 vs. R2): update 52 vs. 6 ms, engine 93 vs. 51 ms (the engine's per-call preparation is not this WP's target →
  WP-111); no boundary nodes (N1, d100): engine 170 + update 74 of 299 ms. ab filter `^refine/` (+ `^(quad/sg|mivec)/`
  for generation neutrality); refinement differences < ≈ 2 %: add an `OMP_WAIT_POLICY=passive` run.
  **Status** (2026-12-15): **accepted** (commit pending; summary `summaries/WP-127-merge-resort.md`, result HISTORY.md).
  Rule 7: 2nd accepted optimization since RP-6 → **RP-7** before WP-109.
- **Result**: the closure remembers its sum-lex ranges (`sumLexRanges_`; kept through insertions, reset by `permute`);
  `sortLargestFirst` checks, else builds one index order of the whole set (partition as indices, kept ranges + radix-sorted
  rest, `std::inplace_merge`, heads stable-sorted by size) and permutes once. `refine/` 1.072–1.088x, `update` 1.58–1.83x,
  bitwise. Owner 12-15: WP-121 option (b) kept in this form (no n·d gather, no scratch owner), option (a) skipped; index
  list instead of sub-views (sub-views need a partition permute + range remapping). Costs accepted: complete-SG
  generation micro 0.96–0.98x (heads not in front: two extra O(n) passes), `dsg_assign_shuffled` 0.91–0.96x (index-list
  radix; contiguous special path not done: dispatch, unrealistic input).

## WP-129 — Vector refinement: outputs of very different magnitudes (owner 2026-12-14; from WP-108)
- **Owner decisions** (archived 2026-12-17): the refinement design decisions (WP-102 … WP-108, closure types, TG
  order) are in HISTORY.md "Owner decisions (archive)"; `results/WP-102/decisions.md`, `results/WP-118/plan.md` §7.
- **Source**: WP-108 summary (follow-up "automatic per-output scaling"); owner 2026-12-14: plan a WP targeted at the
  problem; it proposes possible fixes, then the implementation is discussed with the owner.
- **Problem**: the ranking and the tolerance use a norm of the m absolute error contributions abs(Δ_ℓ Q_k) · vol(Ω)
  (default max). Outputs of much larger magnitude dominate; small outputs get only absolute accuracy (WP-108 example:
  rel. error 3.4e-6 with the max norm vs. 1.2e-7 with `weightedMaxNorm(1 / magnitude)`). Realistic for UQ / physics
  outputs (moments, quantities with different units). Today's workaround: `weightedMaxNorm(1 / abs(Q_k))` with
  magnitudes known in advance or from a pilot `refine` call (`getIntegral()`).
- **Constraints found in WP-108**: `VectorNorm` = `std::function<double(std::span<const double>)>`, stateless, one
  argument; output norms must not depend on the call history and are run serially (ranking after the batch's parallel
  loop; tolerance in the engine); scalar results bitwise (a single value is returned unchanged); no Python-callable
  norms. An automatic scaling needs a reference per output (e.g. the root's increment, or the current integral), a
  floor for outputs ≈ 0, and a stable definition across repeated `refine` calls (re-asked indicator values,
  `MIRecordMap` cache by content).
- **Procedure** (owner): (1) analyse, propose possible fixes with pros / cons (e.g. scaling inside the gain indicator by
  the root's per-output contribution or the current Q_k, a two-argument / contextual norm, a relative-norm option in
  the criteria, documentation-only), effect on the WP-108 example and on bitwise scalar results, API and Python impact;
  (2) discuss with the owner; (3) implementation as agreed (same or follow-up session, owner decides).
- **Type**: exploration (then feature by decision). **Expected gain**: functional (relative accuracy per output without
  prior knowledge); performance neutral. **Risk**: low–medium (semantics of the tolerance; repeated calls).
- **Dependencies**: WP-108 (accepted); after WP-110 (R7: its interpolation indicators give per-output contributions too →
  one fix for both), before WP-111 (R8: a scaling can change which MIs are refined, i.e. the tuned work profile).
  **Status**: **accepted** (owner 2026-12-25; 9ed6a19fa; `summaries/WP-129-output-magnitudes.md`) · **owner-placed** (2026-12-14: after WP-110, before WP-111).
- **From WP-110** (accepted 2026-12-25): `DimAdaptRefInterpGainIndicator` has the same `setOutputNorm` and the same scalar / vector handling as the quadrature
  gain (≈ 25 duplicated lines) → the fix should cover both; a common base of the two fits here. It keeps m values per MI (per output the largest |Δ_ℓ f_k|
  over its points), its tolerances refer to the estimated maximum interpolation error (no volume factor). Known gap of all gain indicators, relevant for the
  floor of a per-output scale: an output that is 0 at the root's points meets any relative tolerance at once.
- **Master's design notes for the prompt** (2026-12-25, derived, not measured): (1) two places judge the outputs: the ranking (`setOutputNorm` of the indicator) and
  the stop (`criteria.outputNorm`); the engine already has the per-output estimate and root contributions, so a per-output relative stop needs no new data, the
  ranking does. (2) The root is in every backward box → a scale from the root's contribution keeps the rule "value depends on the MI and its backward box only"
  and is the same in every call; a scale from the current Q_k is not. (3) The root's value can be 0 or far from the output's magnitude → floor / other reference.
- **Result** (accepted 2026-12-25): option A, two opt-in helpers (`relativeMaxNorm`, `estimateOutputMagnitudes`); the root's contribution (note 2) measured and refuted as a
  reference. Options, decisions, numbers: `results/WP-129/{options,decisions,matrix}.md`. The common base of the two gain indicators was not built (option A does not touch them).

## WP-128 — Review of all parallelism thresholds of the module (owner 2026-12-13; from WP-106)
- **Source**: WP-106 summary ("Parallelism thresholds"); owner 2026-12-13: plan a WP for later that looks at **all**
  thresholds for parallelism in the module and judges (1) whether each is necessary or could be dropped to simplify code
  and (2) whether its value is well chosen. **Placement**: unranked (owner: for later).
- **Type**: exploration with implementation of the clear cases (type fixed when the prompt is written; owner decides
  whether drops / retunings happen in the same session or in follow-ups) — success = inventory of every threshold /
  concurrency gate (`constants.hpp` and local ones: operators, generation, closure / sort / maxima, `NodeStorage`
  concurrency gate, refinement batches) with its purpose, the crossover measured on the judged machine (1 / 16 t, cheap and
  expensive integrands where a source function is involved), a verdict per threshold (drop the parallel path / keep and
  retune / keep), and the judged suite neutral or better for every change made.
- **Evidence**: refinement `constants::dim_adapt_ref::MIN_BATCH_POINTS_FOR_CONCURRENCY = 2048` (tuned in WP-105 with one
  `exp` per point) is too high for real indicators: gate 1 (parallel whenever ≥ 2 MIs) best or within 5 % everywhere; 2048
  costs 1.10–1.17x cheap d10, 1.19–1.33x 1 µs d10, 1.0–1.17x d100, 3.3x / 5.5x at 100 µs (plain / cached: 529 vs. 162 ms,
  339 vs. 62 ms) (`results/WP-106/feature/gate.md`). Options there: ≤ 256; count only the MIs that need evaluations (the
  initial batch counts known ones too); a cost-aware or adaptive gate (cost per evaluation decides). Complete-SG
  population `CSG_MIN_MI_FOR_CONCURRENCY = 1000` (WP-113 → WP-114, merged here): d6 L12 1.0 ms at 1 t vs. 2.5 ms at 16 t,
  d20 L6 45 → 42 ms; dropping the parallel population also removes a region not wrapped in `ParallelExceptionCapture`
  (hygiene T). Closure maxima / sort parallel only from `MIN_TG_FOR_CONCURRENCY` MIs (WP-121 / 126: OpenBLAS window).
- **Measurement notes**: thresholds measured right after a parallel region are skewed by libgomp's spin-wait
  (`OMP_WAIT_POLICY=passive`: serial engine part 1.15–1.2x faster at d50 / d100, d10 cheap 0.81–0.94x; WP-106
  `threads-and-waitpolicy.md`) and, in Armadillo builds, by OpenBLAS's pool (WP-123; `OPENBLAS_NUM_THREADS=1` subset);
  env-override technique of WP-106 (`SGPP_DAR_GATE`, reverted) for sweeps; reuse `perf_dimension_adaptive_refinement`.
  Thresholds must stay sensible on other machines (fewer / more cores; WP-111's 256-core machine).
- **Expected gain**: refinement calls up to 1.1–1.33x (cheap / 1 µs) and 3–5x (100 µs) at the batch gate; ms per
  generation elsewhere; judged suite ≈ neutral (to be measured); less code where a parallel path is dropped.
- **Risk**: low–medium (determinism of results across thread counts must hold where it held; regressions on small
  calls). **Complexity**: S or negative.
- **Interactions**: WP-111 (R8: work-gate threshold — whichever runs first takes the refinement gate), WP-123 (OpenBLAS),
  WP-86 / WP-97 (small-call gates; on hold, owner 12-01) may be folded in if dropping a gate simplifies code.
- **Status**: planned · **owner-placed** (2026-12-15: before WP-109; was: unranked, for later).
- **From WP-95**: judged cases for the refinement batch gate: `refine/ expensive` E4 / E5 (c100us, plain / cached; the
  gate study's 3.3–5.5x cases) plus the cheap / c1us cases of `refine/`; per-run `NodeStorage` reset in `perf_e2e`
  (thresholds of node generation now measured cold in every sample).
- **From RP-7** (accepted 2026-12-15): c100us cases E4 / E5 scale 1 → 16 t only 1.87x / 1.71x (531 / 549 ms = 1.08 s of
  `refine/ expensive` 1.65 s); with WP-106's gate-1 numbers ≈ **−0.7…−0.8 s** (45 % of the group) = the largest measured
  lever after RP-7. OpenBLAS pool 20–24 % of the samples in the c100us refinement processes (WP-123 window; check the
  sweeps with `OPENBLAS_NUM_THREADS=1` too). Complete-SG population / generation thresholds: no new numbers.
- **Placement** (owner 2026-12-15): **before WP-109** (was "for later"); WP-128 takes the refinement batch gate (not
  WP-111). Order: ~~WP-44~~ (accepted 2026-12-16) → WP-128 → WP-109.
- **Type / procedure** (owner 2026-12-16): **exploration + implementation with in-session decisions** — the session
  explores (inventory, crossovers, verdicts), **interviews the owner**, suggests the changes, and implements those the
  owner agrees to (decisions recorded in `results/WP-128/decisions.md`, as WP-95). Success = inventory + verdicts with
  numbers, the agreed changes implemented and tested, judged suite neutral or better per change. **Status**: **accepted** (owner 2026-12-17;
  828bfe357).
- **Result** (summary `summaries/WP-128-parallelism-thresholds.md`, decisions `results/WP-128/decisions.md`, inventory
  `results/WP-128/inventory.md`): 8 gated regions swept at 1 / 4 / 16 t. D1 refinement batch gate dropped completely
  (`forEachInBatch` always opens its region; `batch_loop.cpp` deleted); D2 `populateMIVec` used `num_threads(nPartitions)`
  → team shrink, libgomp recreates the threads in the next full-team region (≈ +1 ms at 16 t) → full team +
  `ParallelExceptionCapture`, gate kept; D3 `MIN_TG_FOR_CONCURRENCY` 10000 → 1000, `MIN_MIS_FOR_CONCURRENCY` 1000 → 256,
  `DWC_MIN_MI_FOR_CONCURRENCY` 10000 → 256; D4b `MIN_NODES_FOR_CONCURRENCY` 16384 → 4096 (gate 0 measured worse, both
  allocation variants); D5 DSG `interpolate` gate dropped (serial path removed; tiny cheap calls +1–6 µs, c1us d2 L3
  127 → 35 µs, c100us 11.3 → 2.4 ms); D6 DSG `interpolateLinear` gate 640 kept; D7 WP-86 / WP-97 closed. Judged:
  `refine/ expensive` 2.03x, `refine/` 1.026x, suite / `expensive/` 1.001x, bitwise (perf_reference 0 diff, 1 / 16 t),
  memory 0.989. `OMP_WAIT_POLICY=passive`: `refine/…/cc-cont/b1/d5` 0.968 (wake-up per extra region). Gate policy and
  the never-shrink-the-team rule are in `constants.hpp` and CLAUDE.md §6.

## WP-123 — OpenBLAS thread pool vs. combigrid's OpenMP regions (exploration; from WP-120; owner 2026-12-10)
- **Type**: exploration.
- **Source**: WP-120 summary ("Profile shift / follow-ups"); revisits WP-10 / D-3 (dropped 2026-10-30 on RP-3's data:
  judged `total` unchanged, only cold first-call latency) on new evidence.
- **Evidence**: with the judged build (`USE_EIGEN=1 USE_ARMADILLO=1`) every process starts OpenBLAS's pool (15 threads
  busy-wait after start; RP-3: OpenMP barrier wake-ups then complete only once per 4-ms tick, first operator call
  +63…+130 ms, `results/RP-3/openblas-cold-start.md`). WP-120: MIVec generation's new parallel batch sweep falls into
  that window after the warm-up's operator → `mivec/sg/cc-exp/b1/d15/S10/n300` 19.8 → 102 ms, `d20/S7/n300` 2.2 → 17.4 ms,
  intermittently (5 of 8 processes); `OMP_WAIT_POLICY=active` no help; `OPENBLAS_NUM_THREADS=1` → neutral (d15 0.982x,
  d20 1.025x; `results/WP-120/e2e-mivec-openblas1.md`); `computeCTCoeffs`' regions (before) escaped it — why is open;
  a sweep structured like `computeCTCoeffs` stalled too. 16-t generation timings ≤ 1.1 ms swing 0.25–15x from it.
  combigrid uses Eigen for the CC FFT when both are set → the pool may be pure overhead for combigrid users.
- **Questions**: (1) mechanism: which OpenMP regions fall into the window, when the pool goes to sleep
  (`OPENBLAS` busy-wait / timeout settings), why `computeCTCoeffs` escaped (timing, region count, team reuse);
  (2) who needs Armadillo / OpenBLAS (base, other modules, Python build; `ldd`); (3) realism: does it hit realistic
  use (short programs, Python scripts with several short calls, refinement loops alternating operator calls and
  generation) and how much; (4) how much of the judged suite / `expensive/` / micro numbers it distorts (full e2e with
  and without `OPENBLAS_NUM_THREADS=1`, A/A spread).
- **Options to measure / describe** (owner decides; build / flag / rule changes need the owner): (a) not linking
  Armadillo when Eigen provides the FFT (WP-10's build change), (b) `openblas_set_num_threads(1)` or equivalent where
  combigrid controls it (library vs. benchmarks / examples; side effects on other SG++ modules), (c) judged
  configuration with `OPENBLAS_NUM_THREADS=1` (measurement rule + protected `perf.py` → owner), (d) code-side
  mitigation (if the mechanism allows a generic one), (e) leave it, document it (user note + measurement note).
- **Output**: summary with mechanism, per-option gains (judged suite, affected cases, cold start, memory floor),
  cost / risk, recommendation; no library change (exploration); scripts / data in `results/WP-123/`.
- **Dependencies**: WP-120 (accepted). **Risk**: low (exploration). **Effort**: ≤ 1 session. **Status**: ready ·
  **unranked** (owner 2026-12-11: leave unranked; master had proposed before WP-121, whose generation A/Bs it distorts).
- **From WP-95**: `mivec/sg/cc-exp/b1/d15|d20` show 60–110 ms generation spikes in the first sample of ≈ 1 in 3
  processes, with and without the per-run `NodeStorage` reset (bimodal; likely this window) → include in the mechanism
  check.
- **From RP-7** (accepted 2026-12-15): still present — `mivec` d15 generation per round 1.4 / 9.0 / 80 / 89 / 9.1 ms, d20
  1.9–15 ms; OpenBLAS pool 19 / 40 % of the samples in mivec d15 / d20 and 20–24 % in the c100us refinement processes
  (affects WP-128's sweeps).
- **From WP-128** (accepted 2026-12-17): a second mechanism exists — `num_threads(k)` below the team size made libgomp end
  the surplus pool threads, and the next full-team region recreated them (≈ +1 ms at 16 t; fixed in `populateMIVec`).
  WP-121's "+1.2–2 ms (OpenBLAS window)" on small-grid generation matches this mechanism; the `mivec` d15 / d20
  bimodality (no complete-SG generation involved) does not → re-read the LESSONS attributions. With default OpenBLAS
  the 4-t small-grid rows stay bimodal per process (1–3 ms stalls in 4-ms ticks, before and after;
  `results/WP-128/sweeps/beforeafter-defaultblas.md`); DSG `interpolate` on tiny grids now opens a region and is exposed
  (`interp d1 L2` 5 µs → 2 ms in one process). `OPENBLAS_NUM_THREADS=1` A/B: totals neutral or better, mivec generation
  1.04–1.86x (`results/WP-128/e2e-openblas1.md`).
- **From RP-8** (accepted 2026-12-18): still visible after WP-128's team-shrink fix — mivec d15 +70–80 ms in all 10 rp-8
  rounds (d20 in rp-7's; the spike moves with the binary), `OPENBLAS_NUM_THREADS=1` removes it; ±0.08 s on suite sums
  (mivec rp-7 → rp-8 0.925x is this spike; operators 0.99x). RP-8 recommends the exploration (users with Armadillo).
- **From WP-139d** (accepted 2026-12-24): `mivec/sg/…/d15/S10` generation again bimodal: 7 of 15 processes stalled (≈ 75 ms) before, 8 of 15 after
  (`results/WP-139d/e2e-repeat-mivec.md`); operator 0.998x.

## WP-130 — Caching at high d: compact keys / arena for `SourceFuncCache` (from WP-95)
- **Owner decisions** (archived 2026-12-17): caching design W (bitwise user-domain keys, sharded table, stop inserting
  at the limit, public headers library-free, default `storageSpaceLimit` 32 GiB): HISTORY.md "Owner decisions (archive)".
- **Type**: optimization (memory first, then runtime) — type confirmed when the prompt is written.
- **Source**: WP-95 summary ("`CachedSourceFunc` at high d"), found while selecting cached refinement cases.
- **Evidence**: keys are the d user-domain coordinates (8d bytes per point) → d100 with ≈ 1 M entries 731 MiB
  (`refine/` candidate d100 cheap-cached, not chosen); destruction ≈ 100 ns per entry (109 ms); a fresh process pays
  first-touch (E1 188 ms per process vs. 129 ms in a long-lived one). Judged: `refine/ expensive` cached cases c1us d50
  ≈ 195 MiB, V1 m4 205 MiB.
- **Idea** (session designs): compact keys (e.g. per-entry arena / slab storage instead of per-entry allocations,
  shared key storage, or key compression where the bit-pattern contract allows it), cheaper destruction (bulk free).
  Constraints: keys stay user-domain bit patterns (`tools::mapToDomain`), disk tier / LMDB format compatibility (WP-28),
  thread safety of the sharded table, public headers free of Boost / xxHash / LMDB.
- **Expected gain**: memory of cached high-d runs (order of the key share; unsized), destruction / first-touch time;
  plain `SourceFunc` cases untouched. **Risk**: medium (cache internals, disk format). **Complexity**: S–M.
- **Interactions**: WP-78 (same insert path; size together or after), WP-87 (in-flight keys), WP-39 (disk log).
- **Status**: planned · **unranked** (owner places it).
- **From RP-7** (accepted 2026-12-15): teardown 29–31 ms per cached d50 refinement run (16 % of it), cache ≈ 160 MiB after
  1 M requested points (cached refinement d50 194 MiB peak vs. plain d100 31 MiB); `XXH3_hashLong` 9.3 % at 1 t (400-B
  keys) → ≈ −0.06 s + ≈ 160 MiB at d50; one session with WP-78 suggested (same insert path), after WP-128.
- **From RP-8** (accepted 2026-12-18): cached refine d50 table ≈ 21 % + kernel 16 % + teardown ≈ 29–30 ms per process;
  3 judged cached d50-class cases → ≈ −0.09 s `refine/ expensive` from teardown alone (warm runs: glibc returning freed
  memory between samples adds page faults, `results/RP-8/malloc-tunables.md`: cached d50 1.44–1.49x with trimming off).
  **Owner 2026-12-18**: the page-fault findings fold into existing WPs (this one: bulk free / arena so teardown and
  re-faulting shrink; WP-134; WP-111's buffer reuse) — **code complexity must be weighed when implementing**. No
  library-side allocator tuning (`mallopt` would change the user's process; documentation note only).

## WP-131 — Application example for the paper on the module rework: candidate search (owner 2026-12-17)
- **Source**: owner 2026-12-17: a small paper on the rework of the combigrid module needs an application example that is
  more advanced and complex than the thesis's (`combigrid/claude/bachelor-thesis/06-application.md`: |sin| quadrature,
  cos interpolation, forward UQ of the closed-form attenuation model u(x) = Π exp(−x_k / d)) and **more expensive per
  function evaluation**. Owner's ideas (not requirements): solving a PDE with the module's quadrature; using
  dimension-adaptive refinement (new functionality; nice, not strictly necessary); preCICE (https://precice.org/,
  University of Stuttgart) as a possible related framework.
- **Type**: exploration (literature / web search, no library change, no builds, no measurements) — success = a ranked
  long list of candidate application examples with sources, a shortlist of 3–5 with a recommendation, presented to the
  owner in the session (owner: "after this is done, it should present its findings to me").
- **Concurrency**: runs **in parallel to WP-128** (owner 2026-12-17). It must not interfere: no builds, no `perf.py`, no
  test / benchmark / example runs, no CPU-heavy commands (WP-128's measurements need an idle machine; foreign load
  invalidates its reports), no package installs, no git state changes; writes only `combigrid/perf/results/WP-131/` and
  its summary; reads anything. **Feasibility by reasoning only** (owner 2026-12-17: early planning stage): fit to the
  module is judged from docs / API knowledge, no practical tests or prototypes (those come in later WPs).
- **Candidate criteria** (session refines them): realistic and citable problem; cost per evaluation ≫ module overhead
  (ms … s, e.g. a PDE solve) so caching, parallel evaluation and refinement budgets matter; parameter dimension where the
  CT pays (≈ 5 … 50+) and anisotropy (dimension-adaptive refinement shows its benefit); smoothness of the
  parameter-to-output map vs. the module's nodes (global polynomial / CC: spectral convergence for analytic dependence;
  linear interpolation otherwise); a reference value or convergence check; open-source solver, total cost of a paper run
  on the 16-core machine (hours, not days); fit to the module's features (quadrature / expectations and moments,
  surrogate interpolation, `VectorSourceFunc` for several QoIs, `CachedSourceFunc` (persistent storage = restartable
  runs), refinement indicators / budgets, Python bindings) and its limitations (`module-reference.md`; e.g. no densities
  in the operators (ρ multiplied into f), no Leja nodes, DSG refine / interpolation indicators still planned (WP-109 /
  110), Python callables at 16 t are GIL-bound (WP-34), nested parallelism / BLAS pools inside the solver (WP-123)).
  Distinguish (A) parametric / UQ problems (f = one deterministic solve per parameter point; fits the module directly)
  from (B) the classical CT for PDEs (solve on each anisotropic grid, combine the solutions; the module's operators take
  a pointwise source function — check whether and how that could be expressed or what would be missing) and (C) other
  high-d integrals / surrogates (physics, finance, …).
- **Expected effect**: decision basis for the paper example; possibly follow-up WPs (example implementation, missing
  features). **Risk**: none for the code. **Effort**: 1 session.
- **Status**: **accepted** (owner 2026-12-17; b9e1a3dd0). Proposal S1 cookies + S4 Feynman–Kac; the owner defers the
  choice until the practical tests (WP-132 / WP-133). Owner answers (`results/WP-131/decisions.md`): SG++-side code in C++
  (external solvers behind a C++ `SourceFunc` fine), a small framework comparison welcome but not required, compute budget
  4–24 h in total on the laptop (12 GB) or a 256-thread / ≥ 1 TB server, Docker OK, preCICE stays an option, no
  level-aware source function for now (if ever: a user-defined SG operator).

## WP-132 — Application example: practical feasibility test, part 1 (S1 cookies, S4 Feynman–Kac, S2 KL diffusion)
- **Source**: WP-131 summary ("Proposed follow-up WP"); owner 2026-12-17: split in two WPs, placement by the owner later.
- **Type**: exploration (practical) — success = a measured **go / no-go per option** with numbers (basis for the owner's
  choice of the paper example); no library change. Prototypes = small C++ programs against the module in
  `results/WP-132/proto/` (not in `examples/`); option details in `results/WP-131/shortlist.md` / `candidates.md`.
- **Owner constraints (2026-12-17)**: SG++-side code in C++ (external solvers in their own language behind a C++
  `SourceFunc`); Docker OK; paper-run budget 4–24 h in total on the laptop (12 GB) or a 256-thread / ≥ 1 TB server; a small
  framework comparison welcome, not required; no level-aware source function.
- **Per option, measure**: (1) time + peak memory per evaluation, solver threads pinned to 1 (`OMP_NUM_THREADS`, BLAS in
  containers, Cantera); (2) throughput at 1 / 4 / 16 module threads (256 if the server is available): one server with
  concurrent requests vs. one container / process per thread; (3) smoothness: 1D scans of the QoI per parameter (kinks,
  solver-tolerance noise), NaN / failure rate at the box corners; (4) correctness hooks (below); (5) module features on a
  real run: `CachedSourceFunc` + `PersistentStorage` (kill + restart), `maxSeconds` / `maxEvaluations` budgets, SG + cache
  vs. DSG evaluation counts; (6) with the server: module overhead at 256 threads with a cheap f (generation, refinement
  bookkeeping, operators; WP-128 tuned gates on 16 threads) — report, don't tune.
- **Deliver per option**: measured cost, memory, concurrency model, smoothness verdict, reference match, projected full
  paper-run time (laptop and server), implementation effort, risks, go / no-go; ranked recommendation in
  `results/WP-132/feasibility.md`, presented to the owner in the session, decisions recorded. Budget ≈ 1–2 h compute per
  option on the laptop.
- **Setup**: installs need the owner's consent at session start (see options); UM-Bridge client header-only (`umbridge.h`
  + cpp-httplib + nlohmann/json, vendored into `proto/`, not into the SConstruct); Eigen is an optional SG++ dependency.
- **Concurrency**: loads the machine (containers, solvers) → **never in parallel with a measurement WP on the same
  machine**; memory caps on the laptop (`systemd-run --user --scope -p MemoryMax=…`).
- **Report on the way**: missing / awkward module features (densities / inverse-CDF maps, NaN handling in refinement,
  custom count functions from Python, Leja nodes) and documentation items.
- **Options (order)**: **S1** cookies problem (UM-Bridge Docker image `linusseelinger/cookies-problem`, FEniCS diffusion,
  d = 8, QoI ∫_F u; check: a custom `Lvl2GPCntFunc` (inner counts 1, 1, 3, 7, …, boundary offset 1) reproduces SGMK's point
  counts 1 / 17 / 145 / 849 and the published E[Ψ] for w ≤ 3, DSG accepts it (`isNested`)) → **S4** Feynman–Kac path
  integral (Gerstner & Griebel 2003 §5.2, d = 32, closed form; check: error trend random walk vs. Brownian bridge vs.
  GG 2003 Fig. 8 at small budgets; inverse-CDF faces → boundary offset) → **S2** own KL random-diffusion PDE (Eigen solver,
  d = 10–50; check: discretization error below the SG error, refinement follows the KL decay at d = 10 / 20).
- **Expected effect**: go / no-go for the three cheapest / likeliest options; WP-133 only if still needed.
  **Effort**: 1 session. **Risk**: none for the code.
- **Status**: planned · **unranked** (owner places it; 2026-12-17).

## WP-133 — Application example: practical feasibility test, part 2 (S3 ignition delay, L2-Sea, S5 preCICE)
- **Source**: WP-131 summary ("Proposed follow-up WP"); owner 2026-12-17: split in two WPs, placement by the owner later.
- **Type**: exploration (practical) — success = a measured **go / no-go per option** with numbers (basis for the owner's
  choice of the paper example); no library change. Prototypes = small C++ programs against the module in
  `results/WP-133/proto/` (not in `examples/`); option details in `results/WP-131/shortlist.md` / `candidates.md`.
- **Owner constraints (2026-12-17)**: SG++-side code in C++ (external solvers in their own language behind a C++
  `SourceFunc`); Docker OK; paper-run budget 4–24 h in total on the laptop (12 GB) or a 256-thread / ≥ 1 TB server; a small
  framework comparison welcome, not required; no level-aware source function.
- **Per option, measure**: (1) time + peak memory per evaluation, solver threads pinned to 1 (`OMP_NUM_THREADS`, BLAS in
  containers, Cantera); (2) throughput at 1 / 4 / 16 module threads (256 if the server is available): one server with
  concurrent requests vs. one container / process per thread; (3) smoothness: 1D scans of the QoI per parameter (kinks,
  solver-tolerance noise), NaN / failure rate at the box corners; (4) correctness hooks (below); (5) module features on a
  real run: `CachedSourceFunc` + `PersistentStorage` (kill + restart), `maxSeconds` / `maxEvaluations` budgets, SG + cache
  vs. DSG evaluation counts; (6) with the server: module overhead at 256 threads with a cheap f (generation, refinement
  bookkeeping, operators; WP-128 tuned gates on 16 threads) — report, don't tune.
- **Deliver per option**: measured cost, memory, concurrency model, smoothness verdict, reference match, projected full
  paper-run time (laptop and server), implementation effort, risks, go / no-go; ranked recommendation in
  `results/WP-133/feasibility.md`, presented to the owner in the session, decisions recorded. Budget ≈ 1–2 h compute per
  option on the laptop.
- **Setup**: installs need the owner's consent at session start (see options); UM-Bridge client header-only (`umbridge.h`
  + cpp-httplib + nlohmann/json, vendored into `proto/`, not into the SConstruct); Eigen is an optional SG++ dependency.
- **Concurrency**: loads the machine (containers, solvers) → **never in parallel with a measurement WP on the same
  machine**; memory caps on the laptop (`systemd-run --user --scope -p MemoryMax=…`).
- **Report on the way**: missing / awkward module features (densities / inverse-CDF maps, NaN handling in refinement,
  custom count functions from Python, Leja nodes) and documentation items.
- **Options (order)**: **S3** H₂–O₂ ignition delay (Cantera C++ API, d = 8–19, vector outputs; Huan & Marzouk 2013 used
  Gerstner–Griebel CC quadrature on it; check solver-tolerance noise) → **L2-Sea** d = 16 shape + operating UQ (UM-Bridge
  Docker image `linusseelinger/model-l2-sea`, 30–35 s per evaluation (WP-131, published), no published d = 16 reference;
  failure rate at extreme shapes) → **S5** preCICE elastic-tube-1d (C++ toy solvers via process launch, 1–2 min per run,
  d = 3–6; isolation of concurrent coupled runs, time-averaging noise).
- **Dependencies**: after WP-132 (soft: only if the owner still wants these options after its results).
  **Effort**: 1 session. **Risk**: none for the code.
- **Status**: planned · **unranked** (owner places it; 2026-12-17).

## WP-134 — Complete-SG closure generation at high d (from WP-128)
- **Source**: WP-128 summary ("Profile shift / follow-ups").
- **Type**: exploration first (where the time goes), then optimization if a lever shows (type fixed in the prompt).
- **Evidence**: `CompleteSGGenInstr(4, 50)` / `(3, 100)` closure generation 76–86 ms, barely scaling with the thread
  count; the MI population is ≈ 3 % of it (WP-128 sweeps). The rest (closure insert / index, coefficients, sort, meta
  values, nodes) is unprofiled.
- **Realism**: complete start grids of high-d refinement (d50 / d100 with small L) and complete-SG users at high d;
  the judged suite has no such generation item (`refine/` cases start from the root or small grids).
- **Expected gain**: unsized (≤ 76–86 ms per generation at d50 / d100). **Effort**: ≤ 1 session. **Risk**: low.
- **Status**: planned · **unranked** (owner places it; 2026-12-17).
- **From RP-8** (accepted 2026-12-18; `results/RP-8/gen-probe.md`, `gen_probe.cpp`): `CompleteSGGenInstr(4, 50)` (316k
  MIs) / `(3, 100)` (177k MIs), CC b1, cold storage: closure 78 / 83 ms at 1 t, **74 / 80 ms at 16 t**; grid
  construction 81 / 87 ms (16 t). 1-t profile: **kernel 60 %** (page faults on fresh MI / closure buffers), `memset`
  4.7 %, `computeMetaValues` 14.9 %, `populateMIVecSerial` 10.8 %, `isSumLex` 5.6 %, `computeMaxLvlsAndLvlSums` 4.1 %
  (≈ 63 MB MI data at d50). Lever: first touch / zero-fill / copies of the MI buffers, not the population loop →
  ≈ −40…−50 ms per generation. **Owner 2026-12-18**: re-scoped to this (page-fault items folded into existing WPs);
  weigh code complexity (e.g. a default-init allocation helper is acceptable only if small).

## WP-135 — `misc::ClosureTrie` built like the new `CTCoeffTrie` (from WP-109)
- **Source**: WP-109 summary ("Profile shift / follow-ups").
- **Type**: refactoring / clean-up with a possible gain (type fixed in the prompt).
- **Location**: `miscellaneous/closure_trie/` (DSG linear-interpolation index), `miscellaneous/tries/trie_depth_grouping.hpp`
  (`misc::groupByDepth` / `copyColumns`).
- **Hypothesis**: `ClosureTrie` still uses `groupByDepth` (per-parent counting sorts on a column copy); WP-109 replaced
  that for `CTCoeffTrie` by one lexicographic sort (LSD radix, mixed-radix digits) + first differences of neighbours and
  one allocation (refined d100 96.8 → 18.8 ms, −16…−29 MiB on b1 d15 / d20). The same construction applies; if
  `ClosureTrie` is the last user, `groupByDepth` / `copyColumns` go away (less code); a shared builder for both tries is
  a design option.
- **Expected gain**: unsized — `ClosureTrie` build cost on judged `interplin/dsg` grids and refined high-d DSGs unknown
  (measure first); memory: no column copy. Bar (owner 12-01): small optimizations only if they simplify code or gain
  significantly → simplification is the main argument. **Effort**: ≤ 1 session. **Risk**: low (tests vs. a naive
  reference as in WP-109's `ct_coefficient_trie_test.cpp`; results bitwise).
- **Status**: planned · **unranked** (owner places it; 2026-12-18).
- **From RP-8** (accepted 2026-12-18): `interplin_dsg/build` 5.2 / 1.7 / 0.2 ms (d2 / d10 / d5, 1 t) → ≤ 0.005 s judged;
  clean-up value only.
- **From WP-139d** (accepted 2026-12-24), item 16: wider option — one radix sort of level rows for the tensor-grid order (owner's TODO in `tensor_grid_order.cpp`),
  `CTCoeffTrie` and `ClosureTrie`; `tries/` goes away; ≈ −150 lines, effort L, touches judged code (`index_build`, generation). Scope is chosen with the prompt.

## WP-136 — `SharedCache`: general cache template extracted from `NodeStorage` (from WP-07; owner 2026-12-19)
- **Source**: WP-07 summary, "Design decisions" and "Proposed WP A". **Type**: refactoring / clean-up — success = nodes
  bitwise, `micro/node_storage/*`, `micro/gen/*` and the e2e `generation` metric without regression, less node-specific
  code in the generic parts, all checks pass.
- **Owner decisions (2026-12-18 / 19)**: internal template for shared, immutable, lazily generated objects; every cache its
  own instance (typed keys / values, own lock, retention, `clear()`, memory count; "generation never queries its own
  storage" stays valid); not for the source-function cache (at most small internal parts, only if simpler); generic parts
  lose node-specific names; the session also looks for optimizations of the current design with the use cases in mind;
  public `NodeStorage` → **`NodeCache`** as a name-only last step (breaks the public C++ and Python API, incl.
  `getGlobalNodeStorage`, `getNodeStorage`, `getSuggestedNodeStorageKeepThreshold`; src 22 files, tests 10, benchmarks 3
  (one protected), `.i` 1, docs); a function that clears all global caches; the protected `perf_e2e.cpp` calls it.
- **Owner 2026-12-19 (master session)**: order confirmed: measure → extract → rename → WP-07 → optimize (WP-137, separate,
  only if justified); the session also updates the renamed names in CLAUDE.md and `combigrid/claude/*.md`.
- **Location**: `node_storage.{hpp,cpp}` (≈ 200 of the 356 `.cpp` lines are generic, estimate), `misc::NodeLineData` (state
  machine), `misc::NodeStorageEntry`, `constants::node_storage`; `NodeLine` / `NodeLineKey` stay.
- **Phase 1 (measurements / prototypes; owner checkpoint)**: review the design for the use cases node lines, barycentric
  weights, 1D quadrature weights (`misc::QuadWeightTable`), later density weights. Find optimizations that would change the
  template's **interface** (batches, handles, retention hooks) so that the extraction does not block them; the
  optimizations themselves come later (WP-137). Starting point: hit 98 (unit) – 252 ns (unit / shifted) per key
  (`micro/node_storage/lookup_hit`), plain locked map ≈ 20–30 ns (model). Candidates: allocations per batch,
  `weak_ptr::lock`, the extra unit-line query of domain keys, a path for hit-only batches, `shared_mutex` / shards,
  concurrent user calls (no benchmark yet → add one); WP-98's parallel chunks of one value must stay possible.
- **Phase 2**: `misc::SharedCache<Key, Value, Hash>` (once-per-key generation, batches, shared handles, waiting, errors,
  retention, sweep, `clear()`, counts, `memoryBytes()`); generator passed per call, retention rule and cost estimate from the
  instance; composition (the storage holds the template, API unchanged until the rename).
- **`clearGlobalCaches()`** (name open): clears only process-wide caches of data (today the node storage), not per-grid
  cross-call data, custom storages or source-function caches. Hook at `perf_e2e.cpp:723` calls it → WP-07's cache is
  covered without another harness change; then `perf.py protect --authorized-by-owner` (owner).
- **Check**: keys identify a family by its pointer; a custom family destroyed while its lines are retained could hand its
  address to another family, which would get stale nodes (existing behavior, untested) → document or fix.
- **Measurement notes**: the `perf_e2e.cpp` edit moves the integrands in the benchmark binary (RP-4, WP-95: ±1–6 % on some
  cheap `exp` / `uq` cases), and no hybrid snapshot is possible across renamed symbols (WP-88) → take an intermediate
  snapshot after the extraction (before the rename and the harness edit) and judge the performance on that one.
- **Tests**: `node_storage_test`, TSan (`results/WP-91/tsan.sh`), ASan, Python checks; template tests with a non-node
  value type. **E2E filter**: full suite once; `generation` metric. **Risk**: medium (concurrency code, API rename).
- **Effort**: 1–2 sessions. **Dependencies**: none. **Status**: **accepted** (owner 2026-12-19).
- **Result** (`summaries/WP-136-shared-cache.md`): `misc::SharedCache<Key, Value, Hash, Policy>`, `NodeCache` = thin class
  around one instance (`.cpp` 356 → 115 lines; generic part ≈ 570 lines incl. docs), `clearGlobalCaches()`, rename done.
  `perf_reference` bitwise at 1 / 16 t; suite 1.000x, `refine/` 0.986x (allocator state at d100, not the code), memory
  1.006 (4 `MEM+`, same cause); `lookup_hit` 3.1–3.7x; slower: `lookup_hit_concurrent/d20L6` 0.917 (all threads only look
  up; no library path). Stale nodes after address reuse: confirmed, deferred by the owner → WP-138.

## WP-137 — `SharedCache`: optimization of lookup / concurrency (from WP-07)
- **Source**: WP-07 summary (order proposal). **Type**: optimization.
- **Scope**: the improvements WP-136's phase 1 measured but left out; only if the numbers justify it, judged with two real
  users (node lines, barycentric weights). **Expected gain**: unsized; a hit costs 98–252 ns per key (d20 L6: 14 keys =
  3.5 µs per batch), judged suite ≈ 0.
- **From WP-136** (2026-12-19; prototype, ns per batch of 14 keys, serial / 16 t only looking up; "no region" variant, i.e.
  what WP-136 implements: 1264 / 52482): hit path `find(keys, out)` 570 / 28342; + `shared_mutex` 573 / 8402 (reference
  counts alone 127 / 8077 → shards cannot beat it); handle copied instead of `weak_ptr::lock` ≈ −3 %; caller's result
  buffer 483 serial. All fit without changing existing methods; no library path contends today → low priority.
- **From WP-07** (accepted 2026-12-20): hits cost 74–77 ns; with two real users still no contention in a library path → stays low priority.
- **Dependencies**: WP-136, WP-07 (both accepted). **Status**: planned · low priority, unranked.
- **From WP-138** (accepted 2026-12-20): WP-139b1 removes the barycentric weight cache → one user left (node lines); stays low. WP-139d asks whether
  `SharedCache` is still worth a template (the plan keeps it for later weight caches).
- **From WP-139b1** (accepted 2026-12-21): the barycentric weight cache is gone → one user (node lines); stays low.
- **From WP-139b2** (accepted 2026-12-23): lookups are linear in the number of cached custom families with equal counts; optional family hash → analysis in WP-139d.
- **From WP-139d** (accepted 2026-12-24): `SharedCache` stays a template (tested on its own; the difficult part would not shrink; ≈ 150 lines at stake); look again if
  WP-110 / 137 bring no second user. Family `hash()` not recommended: +0.35 ms for 100 different families in one d100 grid, +0.14 ms per grid after 1,000 families.
- **From WP-110** (accepted 2026-12-25): no second user (its weights depend on the indicator's points and live with the indicator) → still one user (node lines).

## WP-138 — Node families, interpolation methods, quadrature rules: re-design exploration (owner 2026-12-20)
- **Type**: exploration (until 2026-12-20: bug fix "custom node families can get wrong nodes from the cache"; now one
  requirement of the re-design). Success = a re-design plan **agreed with the owner** that WP-139 can implement. No library change.
- **Source** (owner 2026-12-20, accepting WP-07): node families, interpolation methods and quadrature rules are represented and
  stored in a way that is not ideal and not consistent; WP-07 increased the inconsistencies and the resulting complexity.
- **Procedure** (owner): (1) the session waits for the owner's own points before it starts exploring; (2) analysis of how these
  concepts and everything related are implemented today: problems, complex code that could be simpler, architecture improvements,
  inconsistencies; (3) it may discuss topics and ask the owner at any time; (4) it presents a re-design proposal; (5) discussion →
  agreed plan; (6) a follow-up WP (WP-139) implements it.
- **Goals** (owner): represent the concepts such that the code using them is simple, efficient, modular, …. (Significant) API
  changes are expected and probably required.
- **Inputs**: `summaries/WP-07-barycentric-weight-cache.md`, `results/WP-07/{decisions,interface-options}.md` (the owner's decisions there
  are a starting point and may be revisited with the owner), `summaries/WP-136-shared-cache.md`, `summaries/WP-90-node-storage-design.md`, WP-84
  (rules with / without boundary nodes), WP-88 (ids removed, identity = address), WP-94 (spans). Known asymmetries: methods come
  as `shared_ptr` for exactly n nodes, node getters as raw pointers to singletons; barycentric weights are cached globally, 1D quadrature
  weights per grid / call (`misc::QuadWeightTable`, cf. WP-60).
- **Related entries the plan should place** (absorb, keep, drop or enable): WP-63 (count-based `isNested(n, m)`, index maps), WP-98
  (sub-range generator), WP-60, WP-112 (FFT / Chebyshev weights), WP-137, WP-09, WP-110 (first new user); hygiene N, R, AE; not implemented
  today: Leja nodes, dimension-wise boundary offsets.
- **Known bug to cover** (from WP-136; `results/WP-136/decisions.md` no. 4): node lines (since WP-07 also barycentric weights) are keyed by the `NodeFamily`'s address and retained. (1) A family created at the address of a
  destroyed one silently gets the old nodes (local "x^p" family, p = 1, 2, 3: middle node 0.5 each time instead of 0.5 /
  0.25 / 0.125; `results/WP-136/proto/use_cases.cpp`). (2) `setKeepThreshold` / `setReleaseThreshold` call the family of
  every live line, also destroyed ones: ASan heap-use-after-free (`proto/dangling_family.cpp`). Built-in families are
  static singletons → unaffected.
- **Options for the bug** (input; the re-design may remove it by construction): (A; recommended by WP-136 + master) unique id per `NodeFamily` object in the cache's internal key only, suggested
  threshold read at the query, ≈ 30 lines, the pointer stays in `NodeLineKey`; (B) `~NodeFamily` removes its entries from
  all caches (registry of caches); (C) document only. Master, to check with (A): copying / assigning a family object (a
  copy needs its own id; an assignment changes the nodes of an existing object).
- **Tests for the bug** (with WP-139): both prototypes as regression tests (the second under ASan), copy / assignment.
- **Deliverables**: `results/WP-138/` (owner's points, analysis, proposal, decisions, agreed plan), summary. **Effort**: 1–2
  sessions. **Dependencies**: WP-07, WP-136 (accepted). **Status**: **accepted** (owner 2026-12-20; ce44ad9d9). Result:
  `results/WP-138/plan.md` (agreed as a whole), `summaries/WP-138-node-family-redesign.md`.

## WP-139a … 139d — Re-design of node families, rules, methods, growth functions: implementation (from WP-138)
- **Common**: scope and design = `results/WP-138/plan.md` (agreed with the owner 2026-12-20; §2 design, §3 result / API changes, §4 WPs, §6
  risks); reasons and prototypes in `results/WP-138/` (`analysis.md`, `proposal.md`, `code-overview.md`, `proto/`). Names not used in the
  owner's decisions may be adjusted. **Order**: a → b1 → b2 → c → d → WP-110; each WP is acceptable on its own. Every WP leaves all tests
  green and the Python bindings building; CLAUDE.md / module reference are updated with the change they describe.
- Bitwise for the built-in families except: cc interpolation without boundary nodes (139a), last bits of equi / cheb1 interpolation (139b1).

### WP-139a — cc interpolation without boundary nodes (bug fix)
- **Type**: bug fix (functional change agreed by the owner; judged like a refactoring: correct + neutral). **Effort**: < 1 session.
- **Location**: `node_families/` `SecondTypeChebyshevNodes::getInterpolationMethod` (ignores `includeBoundary`).
- **Problem**: global `interpolate` with cc nodes is wrong on levels ≥ 2 without boundary nodes (offset ≥ 3 or no boundary): a cubic is
  off by up to 4.8e-4, the textbook operator by 1e-17. Verified for the SG; the DSG uses the same method. The oracle tests stop at offset 2.
- **Change**: today's architecture, `getBarycentricFormula(*this, nNodes, false)` for node sets without boundary. Offset 2: last bits may change.
- **Tests**: oracle comparison (`tests/operators/textbook_operators_test.cpp`) to offset 3 and "no boundary", SG + DSG, scalar + vector;
  polynomial exactness per level (`results/WP-138/proto/inner_cc_interpolation.cpp`).
- **Note** (master): the generic weights cost O(n²) per node set (cached afterwards) → cc without boundary at high levels (d1 / d2) gets an
  expensive first call until 139b1's closed form; the session measures it per level and asks the owner if it matters.
- **Judge**: refcheck unchanged (no reference case has offset ≥ 2); `ab e2e '^interp/'` neutral. **Status**: **accepted** (owner 2026-12-20; `summaries/WP-139a-cc-interpolation-without-boundary.md`).

### WP-139b1 — Handle, `NodeSet`, stateless rules / methods, weight table (plan 139b, steps 1–2)
- **Type**: refactoring. **Dependencies**: 139a. **Effort**: 1–2 sessions.
- **Scope**: `SharedObject`, `NodeSet`; `QuadRuleBase` / `InterpolationMethodBase` with `genWeights(NodeSet, out)`; getters of rule / method without
  arguments; one `basisValues` kernel; closed-form weights for both Chebyshev families, **generic weights for equidistant nodes**;
  `misc::NodeWeightTable` for SG quadrature, SG / DSG interpolation, DSG quadrature, kept through the cross-call cache (new option for SG
  `interpolate`, on by default; SG quadrature off); remove `InterpMethodTable`, `BarycentricWeightCache` and `InterpolationMethod::interpolate`.
- **Interim state** (from the owner's split): node families are still `NodeFamily*` → `NodeSet` holds a pointer until 139b2; a kept table must not
  outlive the grid's families (as today).
- **Check first**: whether protected / pre-existing benchmarks besides the plan's list call `getQuadRule(n, …)` / `getInterpolationMethod(n, …)`
  (e.g. micro `quadrule/`, `sol/interp_tg`) → patch for the owner.
- **Tests**: pin before: all operators, offsets 0–3 and none, mixed families, 1 / 16 t. New: custom rule, custom method, family with nodes +
  rule only, exceptions from `genWeights` in the parallel region, `NodeSet` generates no nodes for built-in rules.
- **Judge**: full e2e; micro `quad/`, `interp/`, `quadrule/`, `node_storage/`, `gen/` at 1 / 16 t (`OPENBLAS_NUM_THREADS=1`). Watch: tiny
  grids, `quad/sg/cc*/b0/d2/L20` (no barrier before the TG loop), first-type cases. **Status**: **accepted** (owner 2026-12-21; f5bde0f8b;
  `summaries/WP-139b1-shared-rules-methods-weight-table.md`). **Result**: src −856 / tests −417 lines (15 fewer files); quadrature, multilinear and cc
  with boundary bitwise; cc bnone L14 first call 1.35 s → 1.0 ms, error 2.0e-8 → 1.6e-14 (L16 21.6 s → 5.4 ms); cheb1 with boundary L13 1.2e-10 →
  8.4e-15; equi / cheb1 interpolation last bits (refcheck = the 3 known WARNs); suite 0.997x, `expensive/` 1.000x, `refine/` 0.986x, memory 1.002
  (3 `MEM+`: refine d100 ×2 = arena layout (heaptrack identical), dsg equi d3 L16 +1.4 MiB). Costs accepted by the owner: tiny SG `interpolate` at
  ≥ 2 t +1.4–2.5 µs (→ WP-141), weights per call with the option off / cleared caches on equi grids (d2 L7 0.27 → 1.04 ms).
- **From WP-139a** (accepted 2026-12-20):
  - cc without boundary nodes uses the generic O(n²) weights for now: first call at 16 t L12 85 ms, L14 1.35 s, L16 21.6 s (was ≤ 3.5 ms); error
    for smooth f L10 1.7e-11, L12 2.4e-10, L14 2.0e-8 at the domain ends (round-off of the log sums). The closed form must restore both.
  - **Acceptance test**: error ≤ ~1e-12 at L12–L14 without boundary nodes, incl. x = 0 and x = 1; first-call cost back to about ms.
  - Closed form (−1)^i sin²θ_i, or from the nodes alone (−1)^i x_i (1 − x_i): equally accurate, ≤ 3.2e-14 up to n = 32767
    (`results/WP-139a/proto/weight_accuracy.txt`, `weights_from_nodes.txt`); fits weights computed from a `NodeSet`.
  - Results of cc without boundary nodes change by more than last bits at high levels (more accurate): expected, not a regression.
  - cheb1 (same log sums) probably loses accuracy near the ends at high levels, too (not measured): measure before / after.
  - `tests/operators/global_interpolation/interpolation_without_boundary_nodes_test.cpp` uses none of the removed classes and must stay green.

### WP-140 — Protected reference case(s): cc interpolation without boundary nodes (from WP-139a)
- **Type**: refactoring / clean-up (test coverage; no library change). **Dependencies**: 139b1 (owner 2026-12-20: values from the more accurate
  closed-form weights); before 139b2, whose refactoring it then guards. **Effort**: < 1 session (small).
- **Problem**: no judged or reference interpolation case has a level with more than one inner node and no boundary nodes → refcheck could not see
  the WP-139a bug.
- **Change**: at least one `interp/…/bnone` case in `perf_reference` (cc, SG; DSG if cheap), recorded values checked against the textbook
  operator. Benchmark and reference results are protected: the session prepares the patch, the owner applies and rehashes. Existing
  reference values stay untouched.
- **Extra cases** (owner 2026-12-21: yes): offset b2 / b3 cases (equi + CC, SG + DSG; no reference / e2e case has b ≥ 2, WP-84 was judged by micro
  cases only) and `quad/sg/cheb1-*` in the same patch.
- **Judge**: existing reference cases bitwise; the new case fails on ce44ad9d9 (bug) and passes on HEAD. **Status**: **accepted** (owner 2026-12-22;
  54811e015; `summaries/WP-140-reference-cases-offsets.md`). **Result**: 20 cases (offsets b2 / b3 quadrature d3 L4 + interpolation d3 L3, cc bnone d2 L5, cheb1
  quadrature b0 / b3), 4 of them FAIL on ce44ad9d9; the 158 old records bitwise; tolerances unchanged; +≈ 60 ms per `perf_reference` run.
- **From WP-139b1** (accepted 2026-12-21): cc without boundary now uses the closed form (−1)^i x_i (1 − x_i): SG error ≤ 1e-12 up to L14 incl. x = 0 / 1;
  the DSG stays at 1.6e-11 (L12) / 1.4e-10 (L14) at the domain ends (plain sum in delta order, Numerics A) → a DSG case needs a tolerance for that or
  a level where both agree. `tests/operators/global_interpolation/high_level_interpolation_accuracy_test.cpp` covers L12–14 already (test, not refcheck).

### WP-139b2 — Families as values, per-call rule / method, indicator, Python, docs (plan 139b, steps 3–6)
- **Type**: refactoring with agreed breaking API changes. **Dependencies**: 139b1. **Effort**: 1–2 sessions.
- **Scope**: `NodeFamily` = handle in core attributes, cache keys (own their family), node handler; node getters and the per-family keep threshold removed;
  `rule` / `method` option per call (C++ only); refinement indicator on the table (prototype first: rows taken over while levels are added;
  if complicated keep `QuadWeightsPerLevel` and report); Python, examples, docs.
- **Protected patches** (owner): `perf_problems.hpp` + one line each in the 5 files of plan §3.
- **Covers the custom-family cache bug** (WP-138 entry above): both reproducers `results/WP-136/proto/` as regression tests (second under ASan).
- **Judge**: as 139b1; additionally generation at d = 100 (shared pointers in keys), `refine/`. **Status**: **accepted** (owner 2026-12-23; part A 65490c4ab, rest:
  6843b55a4; `summaries/WP-139b2-families-as-values.md`). **Result**: as planned, except that the per-family keep suggestion
  `getSuggestedNodeCacheKeepThreshold` stays (owner 2026-12-23; safe with owning keys); suite 1.000x, memory 1.003, 188 reference cases bitwise, 0 WARN.
  Costs (micro): per-call weight table +2 allocations (+0.3–0.5 µs at 1 t, tiny grids), d100 L0 generation 12.9 → 14.4 µs, 16 t building d100 L1 grids
  from one shared instruction 0.72x (≈ +37 µs thread time per grid).
  Judging note: `perf_problems.hpp` is compiled into `perf_e2e` → its patch can move the integrands there (±2–6 % on cheap `exp` cases, header
  "Benchmark-binary placement"); a hybrid snapshot is impossible across the ABI break → compare integrand placement / instructions instead.
- **From WP-139b1** (accepted 2026-12-21): `NodeSet` and kept `NodeWeightTable`s hold `NodeFamily*` (interim) → handles here; `SharedObject::operator==`
  (today: same object) gets `Base::equals` for families; `QuadWeightsPerLevel` (keyed by `NodeSet`, linear search) → table rows (the indicator item);
  `NodeSet::nodes()` first call not thread-safe (copies are) → keep or fix with the handle. Option off / cleared caches on equi grids recompute O(n²)
  weights per call (d2 L7 0.27 → 1.04 ms, 16 t 45 µs → 0.94 ms); a wrapper rule / method with a cache (plan "weight caches later") would restore
  sharing across grids — not in scope unless the owner asks. The owner left a `TODO` question in `global_interpolation_tools.hpp` (answer it in-session).
  WP-141 (allocation-free SG interpolation scratch) follows this WP: keep the per-thread scratch simple to change.
- **From WP-140 — first step, before any library change** (owner 2026-12-22: yes to both; protected patch, the owner applies, rehashes and best
  commits it on its own, so that rejecting 139b2 would not undo it; `WP-139b2-before` is taken afterwards):
  1. **Replace** the four equi interpolation cases `interp/{sg,dsg}/equi/b0/d1/L6/cos-shifted` and `interp/{sg,dsg}/equi/b0/d2/L5/cos-shifted` by L3
     versions. Reason: amplified round-off, up to 0.6 / 1.0 away from the true CT value (`results/WP-140/oracles-existing.txt`); three of them are
     the known WARNs. Expected refcheck afterwards: 0 WARN. The d3 L4 (≈ 2e-9) and d5 L3 equi cases stay.
  2. **Add** multilinear interpolation with b ≥ 2 (SG + DSG, equi + cc) and cheb1 global interpolation with b ≥ 1 (SG only). Choose small sizes by
     sensitivity as WP-140 did; check with the 60-digit oracle (`results/WP-140/ct_oracle.py`, extend it for multilinear) and the textbook operators.
  All other reference values stay bitwise; tolerances unchanged. The API patches of plan §3 are a second, later patch.

### WP-139c — Nestedness by node positions + growth functions (absorbs WP-63)
- **Type**: feature + clean-up. **Dependencies**: 139b2. **Effort**: 1–2 sessions.
- **Scope**: `positionsInFinerSet` (default: compare nodes, tolerance 4e-15; overrides equi / second type), delta nodes, DSG check per dimension on
  consecutive levels (construction + `refine`), one shared delta order; then `GrowthFunction` (`DoublingGrowth`, `LinearGrowth(first, step)`)
  instead of `Lvl2GPCntFunc` (≈ 400 mechanical places), Python, examples, docs. Protected patches: `perf_problems.hpp`, `multiindex_vector_benchmark.cpp`.
- **Tests**: the 43 combinations of `results/WP-138/proto/unusual_growths.cpp`; non-nested growths throw; DSG `refine` with a custom growth.
- **Judge**: refcheck bitwise; `ab e2e '^(expensive/)?(quad|interp|interplin)/dsg/'`, `'^refine/dsg'`; micro `gen/`. **Status**: **accepted** (owner 2026-12-24; part A 2064fe69c, rest:
  4aebad9b6; `summaries/WP-139c-nestedness-growth-functions.md`). **Result**: as planned; part A has 7 cases (equi, cc, cheb1; even counts). Suite 1.001x, memory 1.000,
  195 reference cases bitwise. A DSG checks only the levels it has (cheb1 + doubling growth: accepted up to level 1, throws from level 2). Costs (micro): 16 t
  building d100 L1 grids from one shared instruction 0.68x SG / 0.71x DSG (on top of 139b2's 0.72x), DSG generation equi d2 L20 1.36 → 1.80 ms (positions
  check on long node sets), ≈ +1.5 µs per d100 grid. The final version (check up front) was re-measured on 8 DSG cases only (SG code unchanged).
- **From WP-140** (accepted 2026-12-22): the equidistant trapezoidal rule (even counts) is never reached by refcheck, as the doubling growth gives odd
  counts → with free growths add a reference case with even counts (protected patch; `results/WP-140/ct_oracle.py` as the oracle).
- **From WP-139b2** (accepted 2026-12-23): `GrowthFunctionBase` gets a pure virtual `operator==` like `NodeFamilyBase` (instead of the plan's `equals`; owner:
  simplicity); rename `genNodesWithoutBoundary(n, out)` → `genInnerNodes(out)` and `genDeltaNodes*` here (left by 139b2, since this WP rewrites them);
  handle aliases stay next to their base classes (`SharedObject::operator==` needs the complete class, `static_assert`); a nestedness check per
  (dim, level) must not copy handles (reference counts, 0.26x with 16 t on one shared instruction).

### WP-139d — Simplification review of the complete module (owner)
- **Type**: refactoring / clean-up. **Dependencies**: 139c. First a list for the owner, then the agreed changes. Candidates: plan §4 (139d).
  Overlap with WP-54 / WP-55 (hygiene) → check the backlog there. **Status**: **accepted** (owner 2026-12-24; groups 1 / 2: 0dfaa77f3, e21a9896e;
  group 3: 20d2bf33d; `summaries/WP-139d-simplification-review.md`).
- **From WP-139b2** (accepted 2026-12-23), candidates: merge `tools::dim_adapt_ref::tensorGridQuadrature` and `tools::quadrature::processTensorGrid`
  (both read a `NodeWeightTable` now); `SGCoreAttributes::resize` (unused; fills new dimensions with equidistant nodes and, since 139c, doubling growth) → remove (= hygiene O).
- **From WP-141** (accepted 2026-12-23), candidate: drop `weightsOfDim` in favour of `iterDims[dim].weights` (`results/WP-141/proto/variant-v2.patch`; fewer
  members and allocations, but the input is compacted in place = a rule for three callers).
- **From WP-139c** (accepted 2026-12-24), candidates: (1) **reference counts**: the family and growth handles per dimension cost ≈ half of the throughput when 16
  threads build d100 grids from one shared instruction (139b2 0.72x, then 139c 0.68x SG / 0.71x DSG). Idea, not tried: handles of built-in objects without a
  control block (a `shared_ptr` to a static object counts nothing) → could remove both costs; prototype and measure (`gen/{sg,dsg}_concurrent/cc/b1/d100/L1`,
  `gen/sg/cc/b1/d100/L0`) and check that `==` and the lifetime of static objects stay correct. (2) `tools/math/power.hpp` has no user left in the library (one
  include in a protected benchmark → patch for the owner). (3) Convenience overloads of `NodeFamilyBase` (`genNodes…`, `genDeltaNodes…WithBoundary`,
  `DataVector` versions) are used by tests and Python only (the library uses the two in-place `…WithBoundary` ones).
- **Analysis: optional `virtual size_t hash() const` of `NodeFamilyBase`** (owner 2026-12-23: worth analyzing incl. other use cases, but most likely
  not significant enough to justify the code; no implementation without the owner's decision). Today the cache hash ignores the family → lookups are
  linear in the number of cached custom families with equal counts: d5 L4 grid 29 → 147 µs → 1.7 ms after 1 / 1,000 / 10,000 families; bare hash map
  with 10,000: 79 µs → 66 ns (`results/WP-139b2/family-hash/`). Built-in families: no effect. To answer: gain for realistic numbers of
  families, other users (growth functions of 139c, later weight caches keyed by `NodeSet`, deduplication of `NodeWeightTable` rows, WP-137), cost in
  code and pitfalls (a hash inconsistent with `==` silently breaks sharing). Alternative today: `clearGlobalCaches()` between sweeps (documented).
- **Result**: items 1–13, F1, F2 of `results/WP-139d/simplifications.md` done; 14 → WP-143, 15 (`FlatNestedVec`) not done (stays a general container, owner),
  16 → WP-135. `src` −2,982 lines; objects without data members exist once per class and are not counted; `CTCoeffStrategy` is a value; one SG quadrature
  kernel; `tools::parallel::forEachWithScratch`; `tools/multiindex/backward_box.hpp`. Not proposed again without new reasons: section "Recommended against" of the
  list. `hash()` for families: not recommended (`results/WP-139d/family-hash.md`). **Costs**: `quad/operator` equi b0 / cc b2 d2 L16 0.982x / 0.989x,
  `interp/dsg_fresh_index/equi/b0/d2/L1` 0.941x (+3 µs) at 16 t (placement / timing according to the session; instruction counts of the equi and DSG cases unchanged at 1 t).

## WP-141 — SG global interpolation: allocation-free per-thread scratch (from WP-139b1)
- **Type**: optimization (removes a regression accepted with WP-139b1). **Effort**: < 1 session. **Owner** 2026-12-21: after WP-139b2, before 139c
  (master: 139b2 rewrites the same operator code; a regression fix, so the 12-01 small-optimization bar does not apply).
- **Problem** (WP-139b1, `results/WP-139b1/proto/tiny_call_split.{cpp,txt}`): tiny SG `interpolate` calls at ≥ 2 t got +1.4–2.5 µs on 3–8 µs calls
  (micro `interp/sg/cc/b0/d2/L1` 16 t 4.75 → 6.84 µs, `interp/sg/equi/b0/d2/L1` 16 t 5.34 → 6.74 µs; 1 t neutral or faster). The calls make fewer
  allocations than before (20 vs. 23 per call) but overflow glibc's tcache (7 chunks per size class) for base's global aligned `operator new`
  (`posix_memalign(64)`, `base/src/sgpp/base/tools/AlignedMemory.cpp`) → slow `_int_memalign` path (callgrind 2.3x instructions, all in malloc).
  `GLIBC_TUNABLES=glibc.malloc.tcache_count=64`: after is faster than before (2.85 vs. 2.99 µs at 2 t). Same effect as WP-07's unexplained "slow mode".
- **Change**: per-thread scratch of the SG global interpolation without allocations per call (e.g. thread-local reuse, or one block per call
  instead of many small ones); check whether SG `interpolateLinear` / DSG `interpolate` show the same pattern. **Compare** the root-cause fix
  WP-33 option (c) (base's aligned `operator new` only for large allocations) as a measurement only: base change → BLOCKED with numbers if better.
- **Also re-measure**: `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap` 0.94x and +5 MiB RSS (WP-139b1, WP-07, WP-136: arena layout,
  heaptrack identical).
- **Context**: WP-86 (thread-local scratch for tiny SG calls; dropped 12-16 in WP-128 D7, judged 0; WP-48: a few-KiB malloc negligible — the
  tcache overflow is the new evidence). Tiny SG grids are not in the suite (WP-48 case-realism note).
- **Tests**: thread-count-independent / exception tests of `interpolate` (scratch reuse after a throwing call), vector overloads.
- **Judge**: micro `interp/sg/*` d1 / d2 small levels at 1 / 2 / 16 t (`OPENBLAS_NUM_THREADS=1`; allocation count per call), `ab e2e '^interp/sg/|^refine/'`;
  bitwise. **Dependencies**: WP-139b2 (accepted). **Status**: **accepted** (owner 2026-12-23; 748f6cb2e;
  `summaries/WP-141-interpolation-allocations.md`).
- **Owner's bound** (2026-12-23): only a fix that does **not increase code complexity** (ideally reduces it). Otherwise, if performance is not badly
  impacted, accept today's cost and close the WP (`NO-GAIN` with the numbers). **No `boost::container::small_vector`** (WP-139b2's idea): Boost stays
  an optional dependency.
- **From WP-139b2** (accepted 2026-12-23): per-thread scratch unchanged. Weight tables built per call (option off, first call; SG `quadrature` by
  default) make 2 more allocations (slot offsets, list of blocks): micro `interp/sg_fresh_table/equi/b0/d2/L1` 5.12 → 5.60 µs at 1 t → in scope under
  the same bound. With kept weights (default) 11 allocations per call (`results/WP-139b2/proto/count_allocations.{cpp,txt}`).
- **Result**: five lists per iterated dimension in `misc::WeightedSumScratch` → one list of `misc::IteratedDim`: 9 → 5 allocations per thread and call
  (call at 2 t 20 → 12, 1 t 11 → 7); no reuse across calls. Micro 2 / 16 t 1.05–1.22x on d1–d3 L0 / L1, cc d2 L1 16 t 6.39 → 5.33 µs (before WP-139b1:
  4.75, measured then); suite 1.002x, `refine/` 1.017x (allocator state), memory 0.998, 188 cases bitwise. **Accepted costs**: tiny SG `quadrature` and
  option-off calls at 2–4 t partly slower (`quad cc d3 L1` 2 t 8.1 → 9.6–11.4 µs; mutex sleeps, → WP-142). The d100 refinement case
  `…/s10/n2M/cheap` is neutral (1.002x; fixed mmap threshold 1.015x).
- **Not kept, available**: v2 (no `weightsOfDim`, input compacted in place; another 0.1–0.35 µs mostly; `results/WP-141/proto/variant-v2.patch`).
- **Cause corrected**: glibc 2.43 keeps 16 chunks per size, not 7; aligned allocation gets slow from the 9th (≤ 24 B) / 5th (40–128 B) held chunk on;
  a larger `tcache_count` no longer helps. DSG `interpolate` has the same pattern (d2 L1 32, d10 L1 113 allocations at 2 t), SG `interpolateLinear` not (6).

## WP-142 — `NodeWeightTable`: row-mutex sleeps on tiny grids (from WP-141)
- **Type**: optimization. **Source**: WP-141 summary. **Effort**: < 1 session.
- **Problem**: on tiny grids two threads want the same weight-table row at the same moment and one sleeps on its mutex (futex; up to 0.14 sleeps per call,
  before WP-141 0.03; any timing shift moves it). Affects calls that build a table: SG `quadrature` by default, `interpolate` with the option off or on its first call.
  Default `interpolate` (kept weights) never sleeps. Evidence: `results/WP-141/proto/{context-switches,quad-threads}.txt`; `interpolate` equi d2 L1 with
  a new table 33 µs at 16 t vs. 5.5 µs at 1 t.
- **Options**: rows of tables with few nodes computed before the parallel region; or a short spin before sleeping.
- **Expected gain**: a few µs per tiny call at ≥ 2 t; judged suite ≈ 0 (not tracked). Bar: only with no or minimal added complexity (owner 12-01).
- **Dependencies**: after WP-139d (may restructure the table's users); RP-9 first (rule 7). **Status**: planned · low priority, unranked.
- **From WP-139d** (accepted 2026-12-24): the dependency is met; `QuadratureContext` / `QuadratureScratch` are gone, SG quadrature runs one kernel
  (`processTensorGrid(f, tg, weightTable, scratch)`) in `forEachWithScratch`, whose `beforeLoop` is a possible place for early rows.

## WP-143 — `MI` / `MIView` / `MIRef`: one set of comparisons (from WP-139d)
- **Type**: refactoring / clean-up. **Source**: WP-139d, item 14 of `results/WP-139d/simplifications.md` (owner 2026-12-24: own small work package later).
- **Problem**: the same comparison semantics are written twice: 18 friends + 10 helpers in `MI`, 6 templates + 3 helpers for the views.
- **Change**: one set of comparisons for all three; concepts instead of `enable_if`; no pre-C++20 branches; `static_assert` lists into the tests.
- **Expected effect**: ≈ −200 lines, performance neutral. **Interface**: comparisons with `std::vector` may change → agree with the owner in the session; Python
  bindings of the MI types to be checked.
- **Risk**: low. **Effort**: M (≤ 1 session). **Related**: hygiene Z (`MI<T>` stays a template, WP-139d "Recommended against").
- **Dependencies**: WP-139d (accepted). **Status**: planned · **unranked** (owner places it).

## WP-144 — Refinement: f = 0 at the root in all outputs stops the call at once (from WP-129; owner 2026-12-25)
- **Type**: feature (fix of a stopping rule; changes some results, the owner decides how in the session). **Source**: WP-129 summary and `results/WP-129/options.md`
  (finding 6, decision 4); the gap was already noted in WP-110. Owner 2026-12-25: its own small WP, before RP-9.
- **Problem**: the tolerance holds if the norm of η (sum of the active MIs' error contributions per output) ≤ max(rel · norm of the root's contribution, abs). If f is 0 at the
  root's points in all outputs, both sides are 0 → the call stops after one evaluation with 100 % error, for scalar functions too.
- **Correction** (master, 2026-12-25): WP-129's "only a pilot call without a tolerance gets past it" is wrong: `criteria.minTensorGrids` (added per call) delays the tolerance
  and is the documented workaround (module reference). Open are therefore the default behavior and the reference of `relTolerance`.
- **Master's notes, derived from the documented rule, not checked in the code**: (1) with a root contribution of 0 the relative threshold stays 0 after the root is refined, so a
  call with only `relTolerance` would then run into its budget; the same if the root is ≈ 1e-17 by round-off. (2) `minTensorGrids` counts per call: a higher default would let
  every later call that already meets the tolerance add tensor grids again. (3) WP-129 measured the references: root's contribution and current |Q_k| are bad, max |f_k| at 64
  points is good.
- **Options to compare**: (a) tolerance valid only once the root is refined; (b) higher default of `minTensorGrids`; (c) as (a), only if the root's contribution is 0; (d) other
  reference of `relTolerance` if the root's contribution is 0; (e) docs / statistics only. Cost of (a) – (c): d more tensor grids where a call stops at the root today.
- **Known limit**: no help if f is also 0 at the first neighbours → document.
- **Tests**: scalar and vector f with f = 0 at the root, both gains and a composite, SG and DSG, abs / rel tolerance, start from the root and from a larger grid, repeated calls,
  budget below the root's candidates; f ≡ 0 and constant f; unchanged results elsewhere (existing refinement suites, 197 reference cases bitwise).
- **Benchmarks**: `dim_adapt_ref/*` micro cases, `^refine/` e2e cases (all stop by budget, so they should not change). **Expected gain**: functional; performance neutral.
  **Risk**: low. **Effort**: ≤ 1 session.
- **Dependencies**: WP-129 (accepted). **Status**: **accepted** (owner 2026-12-26; commit pending; `summaries/WP-144-root-zero-tolerance.md`) · **owner-placed** (2026-12-25: before RP-9).
- **Result** (accepted 2026-12-26): the owner's own rule: option (d3) with the delay of (a) for the relative criterion only; new field `relToleranceReference`. All three master's notes confirmed.
  Options, decisions, numbers: `results/WP-144/{options,decisions,matrix,user-inputs}.md`. Remaining weaknesses → WP-145.

## WP-145 — Refinement: multi-indices with contribution 0 are never refined (from WP-144; owner 2026-12-26)
- **Type**: exploration (options with numbers → the owner decides in the session), then feature as agreed. **Source**: WP-144 summary, follow-ups 1–4, and `results/WP-144/user-inputs.md`,
  sections 3 and 4. Owner 2026-12-26: before RP-9.
- **Problem (a), the main one**: the engine refines the multi-indices with the largest values first (those below θ times the best are not marked) and stops when η, the sum of the active contributions,
  meets the tolerance. A multi-index with contribution 0 is therefore never refined while others have a value, and it is invisible in η. sin(2πx₀)·exp(x₁) is 0 along x₁ at x₀ = ½: (0, 1) has the
  value 0 and stays active, (1, 1) never becomes a candidate → `Tolerance` with 20 % error at an estimate of 1e-11. Independent of the value at the root (f + 1 behaves the same).
- **Problem (b)**: interpolation gain with `LinearGrowth`: symmetric functions have increments of exactly 0 on every second level (levels not nested) → tolerance met with 10–40 % error. At least a
  `@warning`, whatever is decided for (a).
- **Problem (c)**: contributions that are only round-off: quadrature with integral 0 by symmetry (x on [−1, 1]) never meets a relative tolerance (since WP-144 also from the root) → budget used up,
  endless without one (296 calls of the check that ended well before; 405 with ReLU and f ≡ 0). The engine cannot tell 1e-17 from a function in small units; idea of WP-144: the quadrature gain reports the round-off
  level of its values (Σ w |f| · 2^-52), at some cost in the hot kernel.
- **Problem (d), small**: a further call on a finished grid may refine again (1 of 135): multi-indices refined without an admissible candidate count as active again.
- **Evidence** (WP-144): silent failures (tolerance reported, error > 100x the tolerance or > 1 %) with `relTolerance` only: sin·exp interpolation 125 of 162, quadrature 94 of 324; g-function quadrature
  177 of 456; Ishigami interpolation 46 of 57; with `bulkThreshold` = 0: 3 / 1 / 43 / 0. Its cost on other functions: median 1.6x (d2), 2.1x (d5), 1.4x (d10), 9x (d30) evaluations. All functions that are 0 at the
  root: 270 of 1,602 (`relTolerance` 1e-4), recommended robust settings 296 (235 before WP-144); 453 calls report the tolerance instead of the budget since WP-144, 147 of them were better before.
- **Earlier evidence** (WP-62, prototypes): Gerstner–Griebel's weight w = 0.999 between gain and cost (the summary's suggestion) needed 4–6x the evaluations of w = 1 at d10 and did not reach 1e-4
  at d50 (`results/WP-62/plan.md` §2, D2); the owner made it "future" in WP-102. θ = 0.1 instead of 0.5: up to +50 % evaluations. That interaction case had nonzero contributions on both axes; the
  case here (exactly 0 on an axis) was not measured then → check whether the reason still applies, especially for a rule that touches only contributions of 0.
- **Options to compare**: (1) documentation + robust settings only; (2) weight between gain and cost, as a composite indicator or engine option; (3) a small share of every batch for the cheapest / oldest
  active multi-indices; (4) rules only for contributions of 0 (master's ideas, not measured): the root's d neighbours are always refined before a tolerance counts (adds up to d(d−1)/2 pairs of
  level 1: 435 at d30, 4,950 at d100), or multi-indices with contribution 0 are refined once when the tolerance is met, and the call goes on if something appears; (5) report instead of prevent:
  statistics field with the number of active multi-indices never looked behind. For each: silent failures, evaluations on the other functions (d = 2 … 100), code size, default or opt-in.
- **Constraints**: values depend only on the MI and its backward box; no dependence on the call history; simple code (owner, WP-102 … 128); additive functions have contributions of 0 on all pairs (a rule that
  keeps refining zeros explodes there). A changed default changes the refined grids: judged `refine/` cases and refinement reference cases then differ → the owner decides default vs. opt-in, and
  protected files change by the owner's patch only.
- **Tests**: the functions above, both gains and a composite, SG and DSG, vector f, abs / rel tolerance, budgets, repeated calls; unchanged results elsewhere (as agreed). **Benchmarks**:
  `results/WP-144/user-inputs/` (reuse: ≈ 30 s per library), `dim_adapt_ref/*` micro, `^refine/` e2e.
- **Expected gain**: functional; performance neutral per evaluation, evaluations as measured. **Risk**: medium (ranking of every refinement). **Effort**: 1–2 sessions.
- **Dependencies**: WP-144 (accepted); before RP-9 and WP-111 (both depend on the refined grids). **Status**: ready · **owner-placed** (2026-12-26: before RP-9).

## RP-9 — Re-profiling after WP-07 / WP-141 (+ the node-family re-design WP-139a … d)
- **Type**: re-profiling — success = measurements + re-ranked / new WP proposals; no source changes.
- **Source**: rule 7: two accepted optimizations since RP-8 (WP-07 0.998x, WP-141 1.002x; both neutral on the suite). Due before the next optimization
  WP; master: after WP-129, before WP-111, so that the re-design and the refinement features are covered. Content as RP-8 (details with the prompt).
- **From WP-110** (accepted 2026-12-25): first judged values of the two `refine/…/interp/…` cases (not in `rp-8` → absolute only, sums of `refine/` and `refine/
  expensive` also without them); profile the interpolation gain (d100 cheap, d50 1 µs cached). 197 reference cases.
- **From WP-129** (accepted 2026-12-25): neutral, no new judged cases. Owner 2026-12-25: WP-144 runs first, so RP-9 covers its stopping rule.
- **From WP-144** (accepted 2026-12-26): neutral; the judged cases stop by budget and do not exercise the new tolerance check (its cost: `results/WP-144/tolerance_cost.cpp`, d100, 20,000 MIs: no change).
  Owner 2026-12-26: WP-145 runs first; if it changes the default ranking, `refine/` sums are not comparable with `rp-8` (other grids) → compare per evaluation or with the old ranking.
- **Dependencies**: none hard. **Status**: planned.

## RP-7 — Re-profiling after WP-77 / WP-127 (+ first cumulative view of the refinement groups)
- **Type**: re-profiling — success = measurements + re-ranked / new WP proposals; no source changes.
- **Source**: rule 7: two accepted optimizations since RP-6 (WP-77: largest-first TG order, suite 1.011x, `expensive/`
  1.117x; WP-127: incremental re-sort, `refine/` 1.07–1.09x, `update` 1.6–1.8x, profile shift in `refine_steps10`).
  Since RP-6 (37a84e1af, 2026-11-18) many refactorings / features changed storage and order (WP-92 node storage,
  WP-117 canonical order, WP-120 closure storage, WP-121 … 126 clean-ups) and added the refinement (WP-104 … 108) and
  its judged groups (WP-95), each ≈ 1.000x on the suite.
- **Content** (no source changes): `calibrate`; snapshots `baseline` (if missing: `--commit fed2cdb4e`), `rp-6` (if
  missing: `--commit 37a84e1af`) and `rp-7` (HEAD after the owner's WP-127 commit); `ab e2e baseline rp-7` (cumulative
  progress and peak memory; groups without baseline values absolute) and `ab e2e rp-6 rp-7` per group (benchmark-binary
  placement caveat: `perf_e2e.cpp` changed in WP-95; its per-run `NodeStorage` reset adds ≈ +10 µs generation median =
  history break); `refine/` groups vs. `WP-95-after` (if missing: `--commit 7277f0da4`; `OMP_WAIT_POLICY=passive`
  cross-check for differences < ≈ 2 %); `refcheck`; `profile` of the top cases by absolute time (high d first, ≥ 1 per
  operator group, + `refine/` d100 step-wise / bnone, d50 osc, cont d2 / d5, `refine/ expensive` load-balance case);
  micro runs of the hot spots; section "Re-profiling RP-7" in ANALYSIS.md; summary with re-ranked savings and new /
  changed WP proposals; refresh PLAN.md's "Ranking inputs" group totals (rp-7).
- **Questions**: (1) suite total, group sums, `expensive/`, cached, `refine/` + `refine/ expensive`; did any operator
  group's hot-spot ranking shift since RP-6 (storage / order refactorings)? (2) Refinement: shares of engine /
  indicator / update per case and thread count; size the WP-111 items (per-call engine preparation, R1 vs. R2 93 vs.
  51 ms; incremental meta pass, 10.9 % of `refine_steps10` d100 after WP-127; spin-wait after parallel batches), the
  batch gate (WP-128) and WP-115 (DSG quad index rebuild, for WP-109). (3) Caching: cached-case overhead at 1 µs × 16 t
  (WP-78) and high-d key memory / destruction (WP-130) — sizes and suggested order. (4) WP-123: mivec first-sample
  spikes / OpenBLAS window still present? (5) On-hold small WPs (owner 12-01): only report one that became significant
  (≥ ≈ 0.2 s or ≥ 10 % of a group) or simplifies code; any new lever of that size. (6) Memory: cumulative baseline →
  rp-7 per case, largest remaining peaks, cached refinement d100.
- **Notes**: avoid A/B rounds around midnight (logrotate tripped micro foreign-load WARNs in WP-127); full e2e A/B ≈ 20
  min + refinement groups ≈ 1 min.
- **Dependencies**: WP-127 accepted and committed (55b52accf). **Status**: **accepted** (owner 2026-12-15; commit
  pending; summary `summaries/RP-7-reprofiling.md`, ANALYSIS.md "Re-profiling RP-7", `results/RP-7/`).
- **Result**: rp-7 = 55b52accf. baseline → rp-7 (38 common cases) 69.76 → 34.79 s (**2.005x**; d ≥ 7 1.97x), memory
  geomean 0.720; suite 36.33 → 36.38 s (0.999x vs. rp-6: WP-77 −0.38 s cancelled by the DSG row-loop placement flip
  +0.42 s → WP-44 with the WP-100 pin); `expensive/` 17.75 → 15.69 s (1.131x), cached 1.031x, `refine/` 1.124 → 1.044 s
  (1.077x), `refine/ expensive` 1.015x. No operator hot-spot shift (quad/dsg row loop 6.06 s, quad/sg `sumOverRows`
  0.55 s). Levers: WP-128 batch gate ≈ −0.7…−0.8 s (`refine/ expensive`), WP-111 low-d gain kernel ≈ −0.28 s (`refine/`),
  spin-wait ≈ −0.09 s, WP-115 65 ms per DSG index rebuild at d100 (→ WP-109), WP-78 + WP-130 ≈ −0.06 s each + memory.
  Owner 2026-12-15: WP-44 revived with the pin folded in, WP-128 before WP-109, WP-115 merged into WP-109.

## RP-8 — Re-profiling after WP-44 / WP-128 (+ first profile of `refine/dsg`, WP-07 sizing)
- **Type**: re-profiling — success = measurements + re-ranked / new WP proposals; no source changes.
- **Source**: rule 7: two accepted optimizations since RP-7 (WP-44: DSG row-loop placement pin, `quad/dsg` 1.066x;
  WP-128: parallelism gates, `refine/ expensive` 2.03x). Also since RP-7 (55b52accf): WP-109 (DSG `refine`, `CTCoeffTrie`
  index build 3–5.6x, 3 new protected `refine/dsg` e2e + reference cases), WP-94 (`InterpolationMethod` on spans,
  1.010x), WP-131 (no code).
- **Content** (no source changes): `calibrate`; snapshots `baseline` (if missing: `--commit fed2cdb4e`), `rp-7` (if
  missing: `--commit 55b52accf`) and `rp-8` (HEAD 14519d76d); `ab e2e baseline rp-8` (cumulative progress + peak memory;
  groups without baseline values absolute), `ab e2e rp-7 rp-8` per group (incl. `refine/`, `refine/ expensive`;
  `OMP_WAIT_POLICY=passive` cross-check for differences < ≈ 2 %); `refcheck`; `profile` of the top cases by absolute time
  (high d first, ≥ 1 per operator group, + `refine/` d100 step-wise / bnone, cont d2 / d5, `refine/ expensive`
  load-balance case, the 3 `refine/dsg` cases; refinement also at 1 t: 16-t profiles are mostly libgomp spin); micro runs
  of the hot spots; section "Re-profiling RP-8" in ANALYSIS.md; summary with re-ranked savings and new / changed WP
  proposals; refresh PLAN.md's "Ranking inputs" group totals (rp-8).
- **Questions**: (1) suite total, group sums, `expensive/`, cached, `refine/` + `refine/ expensive`; does WP-44's
  placement pin hold in `quad/dsg` (RP-7: +0.42 s placement flip)? Hot-spot ranking shifts? (2) Refinement after WP-128 /
  WP-109: engine / indicator / update shares per case (SG and DSG), DSG `refine` vs. SG `refine` (call-local regular
  nodes, quadrature index rebuild ≈ 19 ms at d100 by the next call); re-size WP-111's items (low-d gain kernel RP-7
  ≈ −0.28 s, spin-wait ≈ −0.09 s, per-call preparation, incremental meta pass ≈ −0.04 s, page faults). (3) **Size WP-07**
  (owner 12-18: next after RP-8): generic weights share in `interp/(sg|dsg)/(cheb1|equi)` e2e and micro
  (`barycentric_1d/generic/*`, `basis_values_sg/{equi,cheb1}`, `global_tg/cheb1`), cost per call vs. n, cached-weights
  speed-of-light; for WP-110 a rough model (basis-value calls per MI on generic families). (4) Re-check the caching pair
  WP-78 + WP-130, WP-123 (OpenBLAS window after WP-128's team-shrink fix), WP-134 (complete-SG generation d50 / d100),
  WP-135 (`ClosureTrie` build) and the on-hold small WPs (74, 21, 51, 57, 60) against the new profile.
- **Status**: **accepted** (2026-12-18; owner; 8a08a72da). **Result**: rp-8 = 14519d76d, baseline → rp-8 **2.069x**
  (38 cases 69.84 → 33.75 s; d ≥ 7 2.04x), memory 0.699; suite 35.35 s (1.029x vs. rp-7: WP-44 −1.09 s, OpenBLAS spike
  +0.08 s on mivec), quad/dsg 48.2 % of the suite; `expensive/` 15.68 s (1.001x), cached 1.009 s, `refine/` 0.987 s
  (1.031x; with `refine/dsg` 1.228 s), `refine/ expensive` 0.806 s (**2.035x**, WP-128; with `refine/dsg` 1.207 s); WP-44's
  pin holds (row loop byte-identical); no hot-spot ranking shift; refcheck only the 3 known WARNs. Levers: WP-111 low-d
  gain kernel ≈ −0.27 s, page faults / buffer reuse (folded into WP-130 / WP-134 / WP-111, owner 12-18), WP-21 ≈ 0.2 s +
  refined-DSG quadrature (stays on hold, owner 12-18), WP-111 spin-wait ≈ −0.06 s / c100us load balance ≈ −0.05 s, WP-78
  + WP-130 ≈ −0.06 s each; WP-07 ≈ 0.01 s judged (value: WP-110). Details: ANALYSIS.md "Re-profiling RP-8",
  `summaries/RP-8-reprofiling.md`.

## Code-hygiene backlog (owner 2026-11-15; input of WP-55, then clean-up WPs)
Every reported, not yet completed hygiene / clean-up finding goes here (the master appends new ones
from summaries; WP-55 verifies them; no piecemeal fixes before the clean-up WPs). Source in brackets.
- **A. Owner 2026-11-15**
  1. Lint warnings of a full combigrid build: cpplint (WP-40: 1289 pre-existing messages, mostly
     `build/include_order` of `<sgpp/...>`, missing banners in the node getters → fix vs. filter
     in the cpplint config) and compiler warnings (e.g. `-Wunused-variable` `sum`
     `grids/tensor_grid.cpp:34` under NDEBUG [WP-29b, WP-08]).
  2. Many `TODO`s, not all about hygiene → overview first (WP-54).
  3. Inconsistent documentation style (e.g. section banners `/******** Helpers ********/`) →
     one Doxygen style (CLAUDE.md §5). Target structure (owner 2026-12-05): documentation concept (PLAN.md
     header) — header blocks compact intro → usage notes → details; `.cpp` comments compact. Whether existing
     docs are restructured retroactively: open decision (STATUS).
  4. TU-local internal helpers placed inconsistently: older code declares them in headers in an
     internal namespace, newer code keeps them in anonymous namespaces of the `.cpp` → one
     convention. **Target** (owner 2026-12-12): CLAUDE.md §5 guideline "Internal helpers" (single caller, not
     worth exposing, small, definable TU-locally → anonymous namespace in the caller's `.cpp`; otherwise `tools/` /
     `miscellaneous/` / a member, as fits; textbook operators keep all helpers in their `.cpp`). A style guideline,
     not a hard rule: deviations where beneficial; move existing helpers only where it reads better.
- **B. From WP-38** (dropped 2026-11-15; WP-29d / WP-40 / WP-08 / WP-50)
  1. `tools/check_copyright_banners.py`: `processFilePy(path) or processFile(path)` — `processFilePy`
     returns `True` for non-`.py` files, so C++ banners are never checked; CLAUDE.md §5 claims the
     build fails otherwise. A fixed checker may fail other modules (options: fix all / restrict to
     combigrid / leave it → owner).
  2. Missing banners: `tools/operators/global_interpolation/interpolation_methods/default_methods/
     barycentric_formula.{hpp,cpp}`, node getters (cpplint). `barycentric_formula.{hpp,cpp}`: **done by WP-94**.
  3. `TODO: Document` blocks in `tools/operators/quadrature/{quadrature_tools,
     deltas_sparse_grid_quadrature_tools}.hpp` (partly done in WP-52: verify).
  4. Commented-out `SourceFuncHook` lines in `functions/source_functions/source_function.cpp`
     (owner's code: remove only if dead). **Done by WP-139d**.
  5. Public `operators/linear_interpolation/linear_interpolation.hpp` includes the internal
     `linear_interpolation_scratch.hpp` (→ `constants.hpp`) without using it (check Python build). **Done by WP-139d**
     (item 13; verify).
  6. `explicit` converting constructors `SparseGrid(const SGGenInstr&)`,
     `DeltasSparseGrid(const SGGenInstr&)` (owner-agreed C++ API change 2026-11-12; protected
     benchmarks only if they compile unchanged, else BLOCKED; SWIG unaffected).
  7. cpplint false positive on the structured binding in `grids/deltas_sparse_grid.cpp:28`
     (`// NOLINT(...)` or config).
  8. `perf/README.md` pitfall (phase docs): reading a snapshot's files before `ab e2e` raises that
     side's peak RSS by ≈ 0.8 MiB (fault-around) → evict with `posix_fadvise(DONTNEED)` or compare
     `.text` afterwards (only if README is not protected).
- **C. From WP-31 / WP-29b**: dead `tools/multiindex_bounding_box_generation.hpp`,
  `tools/multiindex_domination.hpp` (`miVecDominatesMI`, "TODO Remove"; still included by
  `tests/multiindex_vector/multiindex_vector_component_wise_max_test.cpp`; check umbrella / SWIG);
  file-scope `using namespace` in `operators/quadrature/quadrature.cpp` (cpplint `build/namespaces`).
  Dead files **done by WP-126**; the `using namespace` item stays open.
- **D. From WP-18** (`results/WP-18/design-and-obsolete-code.md`, ranked)
  1. Fully commented-out `tools/sparse_grid_generation/sparse_grid_generation_node_lookup.{hpp,cpp}`
     + `SGGenNodeLookup` alias (`type_defs.hpp`) + `constants::sg_gen_node_lookup` → delete.
  2. `grids/extensive_sparse_grid.{hpp,cpp}` + commented-out `operators/quadrature/fast_quadrature.*`
     (written against the removed TG-vector storage; `DeltasSparseGrid` keeps coefficient-0 TGs) →
     delete (public? → owner). **Done by WP-92** (accepted 11-29).
  3. `tools::quadrature::getQuadRulesForAllDims` (both overloads; no caller) → delete.
  4. Public `TensorGrid::getNeighborsForLinInterpolation` (no operator uses it; one test) → delete
     or keep as stand-alone API (owner). **Deleted by WP-139d**.
  5. `DSGGlobalInterpIndex` still generates the regular SG nodes of every level (could read the
     unit table; runtime ≈ 0). **Done by WP-92** (regular lines from the `NodeStorage`), except that it
     still copies them into `std::vector`s for `basisValues` (→ WP-94; **done by WP-94**: the index holds `NodeLine`s).
  6. Consider later: view-based grid-point iterator for `TensorGridView` (iterate a sparse grid's
     tensor grids without `toTensorGrid()` copies).
- **G. From WP-05**: missing copyright banners in
  `operators/quadrature/quadrature_rules/default_rules/clenshaw_curtis_quadrature_rule.{hpp,cpp}`
  (cpplint); `miscellaneous/data_contexts/quadrature_context.hpp` file comment "TODO: Document";
  commented-out `operators/quadrature/fast_quadrature.cpp` still references the removed
  `getQuadRulesForTensorGrid` (→ D2). D3 (`getQuadRulesForAllDims`) done by WP-05. CC rule banners
  added by WP-56 (verify the `.hpp`). `quadrature_context.hpp` is gone since WP-139d (also I).
- **H. From WP-56**: pinning part **done by WP-35** (no stored bit patterns; no-FFT CC fallback
  rewritten); remaining: naive CC weight path TODOs documented by WP-56 (→ WP-54 inventory; verify
  they survived WP-35's rewrite).
- **M. From WP-35**: `quadrature_test.cpp` equi / cc suites still duplicate the other 11 cases per
  node family (could be parameterized like the 6 moved into shared helpers); 3 pre-existing
  `-Wsign-conversion` hints in `cached_source_function_test.cpp` (≈ lines 261, 539, 564).
- **I. From WP-73**: stale `results/WP-50/python_checks.py` / `results/WP-29d/python_checks.py`
  (call `getTensorGrids`, removed by WP-18; results only, not code); `TODO: Document` in
  `operators/quadrature/quadrature.hpp` / `miscellaneous/data_contexts/quadrature_context.hpp`
  (one removed by WP-73; → G).
- **J. From WP-82**: stale `results/WP-73/python_checks.py` / `results/WP-73/tsan_driver.cpp` pass
  `QuadratureOptions` to the DSG quadrature (now `DeltasSparseGridQuadratureOptions`; results only).
- **K. From WP-79** (owner 2026-11-21): `interpolateLinear` (SG / DSG) docs: without boundary nodes the
  cell next to the boundary reaches to the domain boundary and `f` is evaluated there (outside the
  grid's nodes) — add a sentence to the optimized operators' Doxygen (the textbook header has it).
- **L. From the WP-61 rework check** (owner 2026-11-24): redundant `%extend VectorSourceFunc::evaluate`
  in the SWIG interface → drop it (removes SWIG warning 509; then `python-bindings.md` expects 389
  only); rebuild with `SG_PYTHON=1`, run the Python examples. (`cpp_concepts.hpp` with four concepts in
  one header: kept by the owner.)
- **N. From WP-88** (WP-90: the banner of `node_families/node_family.{hpp,cpp}` → WP-91): the `node_families/getter/*.{hpp,cpp}` files lack the banner (pre-existing, = A1 / B2
  "node getters"; only the two rewritten barycentric getters got it); `NodeFamily` keeps `TODO: Document`
  blocks; `NodeFamily` is copyable since `const id_` is gone (delete its copy operations?); stale
  git-ignored `*.os` / `*.lint` under `node_families/`. → covered by WP-139b2 (WP-138 plan §5).
- **O. From WP-89**: `SGCoreAttributes::resize()` is unused, leaves null node families / count functions (no longer null since WP-139c; → WP-139d)
  and can desynchronize `MIVecSGGenInstr::nDim()` from its `LvlMIVec` → remove?; `setLvl2GPCntFuncForDim`
  uses `.at`, the other per-dim setters do not (make consistent); `SparseGridBase::nDim_` duplicates
  `coreAttributes_.nDim()` (kept for the inline `noexcept` getter); ~~the three generation-instruction
  headers lack the banner, use `#ifndef` guards and keep `TODO: Document` on the `gen*` methods (= A1 / G)~~ (done by WP-124);
  commented-out `fast_quadrature.cpp` has no trailing newline (→ D2). WP-139d: `resize` removed, the per-dim setters check the dimension and the list setters
  the length; `nDim_` stays open.
- **P. From WP-91**: Python check scripts `results/WP-50`, `WP-79`, `WP-82`, `WP-83` `/python_checks.py` use
  pre-WP-88 names (stale, results only; WP-88 / 89 / 91 scripts pass; WP-84 confirmed WP-83's passes after renaming); pre-existing cpplint warnings in
  `node_families/equidistant_nodes.cpp` (`TODO`, `else [[unlikely]]`) reappear whenever the file is re-linted.
  The `node_families/` + `getter/` banners of N were added by WP-91.
- **Q. From WP-93**: `miscellaneous/iterators/tensor_grid_iterator.hpp` file comment still names a
  `TensorGridPoint` type (the element is `TensorGridIteratorElement`); Python `TensorGrid.getGridPoint(idx)` is
  unchecked (as before; out-of-range index → UB from Python).
- **R. From WP-101** (→ WP-139b / c, WP-138 plan §5): `level_to_grid_point_count_functions.hpp` docs say doubling = 2^{ℓ−1} + 1 ("standard nested CC
  growth") and linear = ℓ, the code returns 2^{ℓ+1} − 1 and ℓ + 1 **inner** nodes ("standard" also clashes with the
  plan's standard CC growth 1, 3, 5, 9; → WP-63 or clean-up); commented-out one-argument `getQuadRule(n)` in
  `node_family.hpp`; `NodeFamily::isNested` / `getNodeIdxMap*` "TODO: Document" (→ WP-63); untracked stale `.os` /
  `.lint` artifacts + an empty dir under `src/…/{miscellaneous,tools}/refinement/` (owner deletes them before an
  implementation session uses these names). WP-102 (D7): no new growth function → the growth-function doc fix is a
  plain hygiene item (independent of WP-63); housekeeping before WP-105 (R2; new name `dimension_adaptive_refinement`).
- **S. From WP-85** (audited, nothing to do): `NodeStorage`'s line generation keeps its own per-line capture (all lines
  run, first error by line index, failed lines erased; deterministic, needs per-line errors → the helper does not fit).
  MI-set / generation regions (CT coefficients, `paretoMaxima`, `downwards_closedness`, component-wise max,
  `populateMIVec`, `computeMetaValues`) call no user code; only `bad_alloc` of small scratch could terminate → not
  wrapped. Stale `multiindex_vector_component_wise_max.tpp` (included nowhere) → WP-113 (removed there).
- **T. From WP-113**: dead code with the thread-ID partition pattern (`omp_get_thread_num() == k`):
  `multiindex_vector_component_wise_max.cpp` (entirely commented out) and commented-out blocks in `paretoMaxima.cpp` /
  `sparse_grid_generation_node_lookup.cpp` → delete. `populateMIVec`'s region is not wrapped in
  `ParallelExceptionCapture` (only `bad_alloc` of small `barPos` vectors; as S) → gone if WP-114 drops the parallel
  population. 61 of 297 tracked `combigrid/src` `.cpp` / `.hpp` lack the copyright banner (cpplint reports it only when
  a file is re-linted → surprise warnings in later WPs) → one-off banner pass (with B1 / E's CLAUDE.md §5 claim).
  WP-126: the commented-out partition code is gone (component-wise max, `paretoMaxima`; node lookup with WP-121); the
  `populateMIVec` and banner parts stay open. WP-128 (D2): `populateMIVec` now hands its partitions to the full team
  inside `ParallelExceptionCapture` → that part is done; the banner part stays open.
- **U. Owner 2026-12-05**: rename the class `misc::SGNodesHandler` → `SGNodeHandler` (file names, includes, members /
  variables named after it, tests, SWIG `.i` if it appears, `combigrid/claude/*.md`; CLAUDE.md mentions → report to the
  owner, owner file). **Done by WP-125** (incl. CLAUDE.md, owner-agreed).
- **V. From WP-104**: pre-existing cpplint findings resurfaced on re-lint: `TODO` in `SparseGrid(Base)::operator==` (resolved by WP-117),
  quotes include in `textbook_global_interpolation.cpp`, "should be explicit" on the public `SparseGrid(const
  SGGenInstr&, NodeStorage& = …)` (= B6; public API change, owner-agreed 11-12).
- **W. From WP-117**: micro cases `micro/dsg/sub_tries`, `dsg/process_delta_tgs`, `dsg/row_loop` select every k-th TG by
  storage index → they silently change workload with every order change; select TGs by MI (or rename) — benchmark
  tooling (check whether the cases are protected; owner if so).
- **X. From WP-117**: `combigrid/examples/python/cached_func_full_sg_quadrature_interpolation.py` comment "with several
  threads, the operators sum the tensor grids in a varying order" is outdated since WP-48 / WP-61 (thread-count independent).
- **Y. From WP-121**: consistency leftovers — `computeParetoMaxDWC` placement vs. the now header-only closedness check
  (summary: still with the Pareto code); `tools/multiindex_vector/multiindex_vector_component_wise_max.hpp` uses an
  include guard (`#pragma once` rule); `MIVec` caches `componentWiseMax` / `paretoMaxima` could go like `lookup()` did
  (public API → owner decision). **Done by WP-126** (all three).
- **Z. From WP-126**: consistency leftovers — `MI<T>`, `MIVec<T>` and the views are templates instantiated only with
  `unsigned int` (`LvlType` = `GPCntType`); `constants::mi_vec` holds only the closedness threshold (rename together with
  the `TODO: Rename namespace` of `sparse_grid_storage`?); `MIDownwardsClosure(LvlMIVec(0, k))` (zero-dimensional) keeps
  one empty MI (the deleted colex generator returned none; no user, untested → define + test); stale
  `results/WP-121/python_checks.py` (removed `LvlMIVec.paretoMaxima`; results only, as P). WP-122: `RegularCTCoeffStrategy`
  `final` would remove its `clone` `@warning` (API restriction → owner). WP-139d: `clone` is gone (strategies are values); de-templating `MI<T>` / `MIVec<T>`
  recommended against.
- **AA. From WP-106** (owner 12-13): names of the built-in indicators (`DimAdaptRefQuadGainIndicator`,
  `DimAdaptRefNewPointsIndicator`, `DimAdaptRefTGPointCountIndicator`, `DimAdaptRefCompositeProductIndicator`) are
  provisional — the owner may change them, at the latest before WP-107 freezes the Python names (rejected: `…Product`,
  `…RankingProduct`, a `DAR` prefix; `results/WP-106/decisions.md`). Owner review TODOs (staged with WP-106):
  `dim_adapt_ref_context.hpp` "Rename to nodeHandler" (field `nodes`; **done by WP-107**, owner approved in-session), `tools/dimension_adaptive_refinement/quad_gain_tools.hpp`
  "Simplify / unify code with the regular quadrature operator code?" (QuadGain's per-TG quadrature reuses the SG
  `weighted_sum` kernel with own weights per (dim, level)). WP-107: Python binds the current names (owner 12-13: a
  later rename changes C++ and Python together; the `.i` files and the indicator registry name the classes). WP-139d: the "simplify / unify" TODO is
  resolved (one SG quadrature kernel).
- **AB. From WP-107**: per-WP Python check scripts go stale (12 of 23 fail on names removed in WP-88 / WP-126; WP-106 /
  124 only on their "not bound yet" asserts; cf. I, J, P, Z) → a maintained Python test suite run by SCons
  (`RUN_PYTHON_TESTS`) built from the current scripts (WP-85 exceptions, WP-107 refinement / closures) would catch binding
  breaks (needs the owner: suite / build change). WP-109: WP-107's `python_checks.py` predates WP-108 (`getIntegral()` →
  `DataVector`) and fails at `math.isnan` (the session ran an adapted copy).
- **AC. From WP-95**: `perf_dimension_adaptive_refinement` (unprotected feature benchmark) could reuse the protected Genz
  functions of `perf_problems.hpp` instead of its own copies; `results/WP-108/tools/ab_dar.py` is obsolete for judged
  A/Bs (keep as history).
- **AD. From RP-7**: `tools/sparse_grid/tensor_grid_order.cpp:21` `// TODO:` without a user name (cpplint
  `readability/todo` warning in every build; from WP-127). RP-8: same warning in `quadrature_weight_table.hpp:63`,
  `generic_dsg_operator_context.hpp:22`, `sparse_grid_core_attributes.hpp:184` (re-check after WP-139d; the TODO in `tensor_grid_order.cpp` → WP-135).
- **AF. From WP-139d** (master's check): CLAUDE.md §6 (OpenMP, thread numbers) names `populateMIVec` as its example; the function went away with the rewritten
  generator → **done** (2026-12-24, master on the owner's request: `genCompleteSGMIs`).
- **AG. From WP-110**: `MIRecordMap` functions used by tests only: `find(mi)`, the non-const `find`, both single-value `insert`s, `size`, `recordWidth` (both gain
  indicators use `find(context, idx)` and `insert(context, idx, span)`) → remove; the tests' `SyntheticIndicator` needs adapting.
- **AH. From WP-129**: `results/WP-108/python_checks.py` / `cpp_reference.cpp` use names removed in WP-138 / 139c (`ClenshawCurtisNodes()`, `setGrowthFunction` now;
  results only, cf. I, J, P, AB). The two gain indicators share ≈ 25 duplicated lines (scalar / vector handling, `setOutputNorm`) → common base if they are touched again.
- **AI. From WP-144**: `results/WP-139c/ptest.sh` is not executable (tracked as 100644) → `git update-index --chmod=+x` or call it with `bash`.
- **AE. From WP-94**: the multi-output `InterpolationMethod::interpolate(pos, nodes, values, nOutputs, out)` keeps
  `nOutputs` next to the sized `out` span (redundant, asserted equal); dropping it = a further public interface change
  (owner) — fold into a later API clean-up if the signature is touched again. → gone with WP-139b1 (method `interpolate` removed).
- **E. Owner files / docs outdated** (report to the owner; STATUS): ANALYSIS.md WP-29c symbol names; SG++ install docs
  (optional Boost ≥ 1.81 / xxHash ≥ 0.8, LMDB, CI `liblmdb-dev`). Done: CLAUDE.md §6 `getQuadRule` [WP-101 / WP-84] (WP-85,
  owner 12-04); CLAUDE.md §6 `tools::cross_operator_call` [WP-103], §6 order gotcha replacing "`operator==` is O(nTG²)" and
  §2 order remark [WP-117] (master on the owner's request, 2026-12-08); CLAUDE.md §5 no longer claims a banner-check build
  failure (B1's checker bug itself stays open). WP-107 (owner D5): CLAUDE.md §2 / §6 / §7 refinement text applied
  ("not implemented: refinement" replaced, refine gotchas, Python essentials).
- **F. Overlap with WP-43** (stays last): phase references in code docs; its "phase leftovers"
  (commented-out code, stale TODOs, dead prototype code) may move into the clean-up WPs (WP-55
  proposes).

## Numerics backlog (owner 2026-11-24; input of a later numerics-optimization phase)
Round-off and other numerical-quality findings (accuracy, cancellation, conditioning, reproducibility)
that are not fixed within the current WPs. The master appends new ones from summaries and owner
remarks; the numerics phase verifies, measures and plans them. Source in brackets.
- **A. DSG interpolations without compensated combination** (owner's question after WP-48): DSG
  `interpolate` (WP-45) and DSG `interpolateLinear` (WP-49) combine in a fixed order (bitwise
  thread-count independent) but, according to their summaries, with plain sums; every other operator
  uses the compensated combination (`tools::numerics`, Neumaier + exact product errors; WP-61 / WP-48).
  WP-48 left them out by scope (target: `reduction(+)` drivers), not after a measurement. Evidence for
  a gap: SG quadrature's plain ordered sum had round-off up to 1.9e-8 at nTG 54k (up to 300x the
  discretization error) vs. ≈ 1 ulp compensated (WP-61); the DSG operators fold the CT coefficients
  into per-point weights, so their cancellation differs (unmeasured). To do: confirm in the code what
  is summed (per delta TG / per point weights), measure round-off vs. a high-precision reference
  (high d, many delta TGs; high-degree equi / Lebesgue cases, cf. WP-45's thread-count-dependent v1)
  and the cost; adopt the compensated sums only if accuracy gains at negligible cost (bits change
  once → functional, owner decides). Independent of WP-77 (does not touch the DSG interpolations).
  [WP-139b1] Evidence: DSG `interpolate` at the domain ends without boundary nodes (cc) 1.6e-11 (L12) / 1.4e-10 (L14) / 1.5e-9 (L16) vs. SG
  5.6e-15 / 1.6e-14 / 6.7e-14 with the same weights → ~n·eps from the plain delta-order sum.
- **B. CC-weight FFT sensitive to LTO codegen** [WP-104]: an unrelated change moved LTO partitions → GCC compiled
  `tools::fourier::forwardRealDFT` / Eigen kissfft differently (FMA contractions 7 → 1) → CC weights for n ≥ 257 differ in
  0.2 % of the values by ≤ 1.9e-13 relative (reference case `quad/dsg/cc/b0/d2/L10/uq-unit` 1 ulp). Same effect as WP-84's
  TU moves (LESSONS.md). Pinning options: `-ffp-contract=off` for `tools/fourier/` (flag change → owner; cf. the 11-15
  "not now"), or the FFT in its own TU without cross-TU inlining. Only matters if bitwise stability across builds does.
  WP-125: an intermediate build moved 9 CC quadrature reference values by 1–4 ulp (`FejerSecondQuadRule::
  genWeightsInplace` / `forwardRealDFT` untouched; the final build bitwise again; owner accepted the intermediate
  state as "A"). New option: `-ffp-contract=off` locally (function attribute / pragma) on the weight generators only →
  layout-independent weights (changes results once; owner decision).
- **C. Generic barycentric weights at high n** [WP-139a]: round-off of the O(n²) log sums grows with n (cc without boundary nodes: error 1.7e-11 at
  n = 2047, 2.0e-8 at 32767, at the domain ends only; inside ≤ 4.2e-12). Both Chebyshev families get closed forms in WP-139b1; custom
  families (and equi, useless there anyway) keep the sums. Compensated sums: 9.0e-11 at 32767, still O(n²). Done in WP-139b1 for both
  Chebyshev families (cheb1 from the angles: from the nodes it lost 2.2e-11 at 1025 / 1.5e-5 at 2^20 nodes); remaining: custom families.
- **D. Equidistant global interpolation at high levels** [WP-140]: deviation from the 60-digit CT 4e-13 (d5 L3), 2e-9 (d3 L4), up to 1.0 (d2 L5) and
  0.6 (d1 L6): conditioning of the nodes, not a bug (the textbook operator is as far off) → at most a documented limit or a warning.
- Related, recorded elsewhere: CC weights with `-ffp-contract=off` (STATUS open decisions, "not now"
  11-15); the refcheck WARN case `interp/sg/equi/b0/d2/L5/cos-shifted` (Lebesgue ≈ 1e16; FMA placement
  in `BarycentricFormula::evaluateFormula`); textbook Lagrange product range (LESSONS.md, WP-79).

## Documentation backlog (owner 2026-12-05; input of the documentation: manual, wiki, header docs, AI-agent docs)
Everything that comes up and may matter when the documentation is written later (documentation concept: PLAN.md
header): behavior worth explaining, gotchas, design rationale, optimization and numerics notes, limitations,
examples, structure ideas, sources to draw from. Not for code-doc fixes that are hygiene (wrong / missing Doxygen →
**Code-hygiene backlog**) or numerical-quality work (→ **Numerics backlog**); cross-references to them are fine. The
master appends new items from summaries (section "Profile shift / follow-ups") and owner remarks; each item names its
source in brackets and, where known, the target (manual level: new user / advanced / developer; wiki; header; AI docs).
- **A. Concept and tooling** [owner 2026-12-05]: structure, header-doc rules and the Doxygen option (generated
  API-reference part from Doxygen LaTeX / XML; direct inclusion likely hard) — PLAN.md header "Documentation concept".
  Manual written once the code is finished; afterwards kept current with every code change.
- **B. Existing sources to draw from** [master 2026-12-05]: CLAUDE.md (overview, pipeline, gotchas §6, not-implemented
  list); `combigrid/claude/module-reference.md` (layout, key classes, design rationale, vocabulary, known limitations,
  thesis discrepancies); `combigrid/claude/python-bindings.md` (Python differences → manual, not C++ headers);
  `combigrid/claude/bachelor-thesis/` (math, proofs, algorithms; predates refactors: code wins); `combigrid/perf/`
  ANALYSIS.md, HISTORY.md, summaries (optimization notes: what was compared, on what, outcome); examples
  (`combigrid/examples/c++/`, `python/`). The AI-agent docs may later reuse or replace CLAUDE.md + `combigrid/claude/`.
- **C. Standard CT vs. DSG operators** [owner 2026-11-17, WP-45 / WP-79]: operators on a plain `SparseGrid` implement
  the standard CT (duplicate evaluations intended, no more than the standard CT needs); the `DeltasSparseGrid`
  variants are the performance alternative (each grid point / distinct corner once per call) and may deviate
  (evaluation count / order); textbook operators = serial reference versions and test oracles (manual: advanced).
- **D. Cross-call operator data cache** [WP-73, WP-82]: on by default for the DSG operators, off for SG quadrature;
  what is stored and reused per operator; retained memory can be large (cc d2 L20: 64 MiB, kept as documented —
  owner option (a)); results independent of the option (manual: advanced, with a memory note).
- **E. Source-function caching** [WP-76 … 78, owner 10-30 … 11-02, STATUS]: policies (MemoryOnly / storage / Adaptive)
  and when they pay (functions ≳ 0.3 µs; Adaptive vs. plain on cheap functions 0.57–0.91x); default
  `storageSpaceLimit` 32 GiB; build dependencies (Boost ≥ 1.81, xxHash ≥ 0.8, LMDB) and the throwing fallback; Python
  callables are slow at 16 threads (GIL, WP-34) (manual: user + advanced; install docs: hygiene E).
- **F. Interpolation behavior** [WP-79 → hygiene K; owner 2026-11-13]: `interpolateLinear` without boundary nodes
  evaluates `f` on the domain boundary (cell next to the boundary); inf / NaN at a grid point with an on-node query
  gives NaN (0·inf), as in the DSG operator (manual: gotchas per operator).
- **G. Quadrature rules** [WP-83, WP-84]: rule per node family with and without boundary nodes (equi Simpson /
  trapezoidal with extended end panels, CC / Fejér 2, cheb1 interpolatory / Fejér 1); boundary level offset semantics
  (manual: numerics).
- **H. Reproducibility and parallelism** [CLAUDE.md §5 / §6, WP-45 / 48 / 61 / 85]: which operators are bitwise
  independent of the thread count and where not; compensated combination (`tools::numerics`); exceptions inside
  OpenMP regions are rethrown (manual: advanced / developer).
- **I. Performance configuration and pitfalls** [CLAUDE.md §3, WP-13 / 14 / 99 / 100, RP-4]: recommended build
  (`-O3`, LTO, `-march=native`, Eigen / Armadillo, `-fno-semantic-interposition`), strict aliasing, code-placement
  effects (±3–4 % with unchanged code) — how to benchmark the library reliably (manual: developer).
- **J. Dimension-adaptive refinement** [WP-102 / 103, WP-107]: architecture (engine + exchangeable indicator, in-place
  `SparseGrid::refine`, start from any grid), TG order, DSG per-MI contributions, cross-call cache, `getLevels()` proxies
  and invalidated C++ views; detailed docs are manual material (headers stay compact) (manual: user + advanced).
- **K. Extension guides** [CLAUDE.md §6]: new grid types (WP-125: protected virtual `updateClosureDependentData()`
  (override calls the parent's first) replaces `assignTensorGrids`; protected `(SGCoreAttributes, NodeStorage&)` ctor
  passes `misc::SGNodeHandler(storage, deltaNodes)` + default `TGSelection`; older notes below say `assignTensorGrids`;
  protected constructor,
  `static_cast<const SGCoreAttributes&>` pitfall), new node families (quadrature rule with / without boundary, delta
  generators; WP-104: override chain, protected `(SGCoreAttributes, NodeStorage&)` constructor, public constructor =
  empty + own `assignTensorGrids`, the pitfall gives correct results at double construction cost without any warning and
  is not testable from outside; after an exception only destroy / assign again (owner: simple code over guarantees);
  coefficients are an argument → other combination schemes possible; DSG expects the whole closure, unchecked; view
  validity after an assignment: views / ranges / level / coefficient / order spans invalidated, node spans of kept
  (dim, level) pairs stay valid; +8 B vptr per grid), new operators with per-grid data (`getOperatorData`, `memoryBytes()`), OpenMP rules
  (`ParallelExceptionCapture`, orphaned worksharing, no thread-number mapping) (manual: developer).
- **L. Tensor-grid order contract** [WP-116 / WP-117]: indices are positions in a canonical largest-first order (≥ 1/4096
  of the points by count, then sum-lex), not the generator's order; same set → same grid from any source; not stable
  across assignments / refinement; results order-independent (DSG `interpolate` from WP-09 on); why the floor and the
  sum-lex tail (locality of tiny delta TGs, +1.8 … 3.5 % otherwise) (manual: user (indices) + developer (rationale); header).
  WP-117: `operator==` is a cheap sequence comparison now (O(nTG·d)); generation cost of the sort (sorted inputs ≈ check
  only, "shuffled" / refinement inputs full radix); `MIVecSGGenInstr` outputs are the colex closure (c = 0 no longer first).
  Caveat for "results order-independent": Neumaier-compensated sums are not strictly order-independent (rare 1-ulp
  flips; WP-117 saw one from code generation alone) — "within ≈ 1 ulp" is the honest statement.
- **M. Equidistant global interpolation is round-off-dominated at high levels** [WP-116]: DSG `interpolate` on equi
  nodes moves by up to 100 % under a mere reordering of the summation (Lebesgue constant); compensated combination
  (WP-09) fixes only the combination's cancellation, not the per-TG conditioning (manual: numerics; cf. the
  `interp/sg/equi/b0/d2/L5` refcheck WARN).
- **N. Dimension-adaptive refinement details** [WP-105]: indicator contract (values depend on ℓ and its backward box
  only; per-call MI indices; per-MI data keyed by content; hooks not called on exceptions, like `finishOperatorCall`);
  criteria semantics — budgets per call and winning over `minTensorGrids`, `maxEvaluations` counts MIs added by the call
  (not the initial batch), `maxLevel` bounds every component (needed for deep 1D refinement with doubling growth: lines of
  2^(ℓ+1) nodes), a bounding criterion is required; why tolerance variant (ii) was dropped (η / max ranking 644 … 3 683x,
  gain / cost 1.6–2.1e5x); `refine` invalidates views, grid unchanged when engine / indicator / node generation throw
  (manual: user + advanced; header; CLAUDE.md §6 gotcha — owner's file). WP-122: `refine` hands the grid's node handler
  to the engine (nodes built once per call); the context is a plain struct valid only during a hook; active =
  `getMaximalFlags()`; candidate point counts saturate at `SIZE_MAX` (budget protection), the grid keeps no counts (a
  kept array cost 16-t generation via first-touch of later allocations). WP-106: built-ins — `QuadGain` takes f by
  reference (rvalue ctor deleted), its first call on an unseen grid computes Q of the whole closure (also c = 0 MIs),
  `getIntegral()` (Σ c_ℓ Q_ℓ, compensated) vs. `quadrature` (same value within round-off); every indicator ranks the
  better MI higher (cost indicators = 1 / cost, cheapest first; alone they are function-independent, budgets only);
  composite = product of ranking values (pass the gain first: its error contributions drive the tolerance); `NewPoints`
  counts bitwise-new domain nodes = the cache's misses (cheb1 doubling shares nodes); equi quadrature = ∫ of the
  piecewise-polynomial rule (WP-84); a per-call `maxEvaluations` below the best MI's candidates adds nothing; cached runs
  need 33–57 % of the plain evaluations, root-start refinement has no concurrent duplicate misses; after an exception the
  indicator stays usable (grid destroy-only) (manual: user + advanced; header; example).
- **O. Downwards-closure type and grid storage** [WP-118]: invariant "an active MI has no forward neighbour"; maximal
  MIs as a closure meta-value, active = maximal per call (old maximal MIs re-activated: harmless, one indicator value
  each); a `SparseGrid`'s tensor grids = its c ≠ 0 MIs, the whole closure (incl. c = 0) via one accessor (WP-120);
  an exception during an in-place refine may leave the grid destroy-only (WP-120; **supersedes N's "grid unchanged"**
  from WP-120 on); dense keys at d = 100 = 400 B per MI (`LvlType` 4 B); index rebuilt / remapped after sorts;
  coefficient strategies (regular incremental / batch, Opticom lazy) (manual: advanced / developer; header docs).
  WP-119: active = maximal at the start of a call; active MIs never have forward neighbours; coefficients only through
  `CTCoeffMIClosure` (lazy strategies: call `coefficients()` serially before concurrent reads); a regular-strategy insert
  costs 2^nnz lookups (nnz ≥ 63 impossible: the closure would hold ≥ 2^63 MIs); context `nGP` O(d); closure types copy
  deeply (strategy `clone()`).
  WP-120: `TGSelection {NonZeroCoeff, All}` semantics and defaults per grid type (SG c ≠ 0, DSG all), prefix layout
  (c ≠ 0 first, then c = 0, each canonical; by-index access to any i < `nTG(All)`); lazy closure index (thread-safe;
  copying concurrently with a first lookup is not supported); refine destroy-only on indicator / node exceptions; a
  refine that adds nothing leaves the grid unchanged; Python `getTensorGridMIs` returns a copy (no keep-alive)
  (manual: user + advanced; header).
  WP-124: generation = one virtual `genCTCoeffMIClosure()`; coefficient strategy as a core attribute — a prototype
  shared by attribute copies, new closures get `cloneWithoutState()` (no state leaks from a prototype that computed),
  default = one shared static regular strategy, C++ only; complete grids hand their closed-form coefficients only to the
  exact `RegularCTCoeffStrategy` type (subclasses compute); `assumeDownwardsClosed = true` takes a closed set over
  (asserted in debug builds, index stays lazy); `operator==` compares strategy types (manual: advanced / developer; header).
  WP-125 (supersedes WP-124's `cloneWithoutState` note): the closure owns its coefficients, strategies only compute
  (`compute`, `inserted` → false = lazy, recomputed at the next read; thread-safe via a once flag — supersedes WP-119's
  "call `coefficients()` serially"); `nNonZeroPrefix()` valid after `sortTensorGrids` only; `closure[i]` = (MI, coeff),
  `mi(i)` never computes; grids read coefficients unchecked after their update (`currentCoefficients`, asserted); every
  closure change goes through `getClosure()` + `updateClosureDependentData()`; after an exception during the update the
  grid may only be destroyed or updated again (node handler itself stays unchanged) (manual: developer; header).
  WP-121: CT coefficients only through `RegularCTCoeffStrategy` / `CTCoeffMIClosure` (no free `computeCTCoeffs`);
  `MIVecSGGenInstr` owns the closure of its input (closing ctor drops duplicates, appends missing backward neighbours;
  `operator==` = set equality, independent of input order); `genCompleteSGMIs` output order (c ≠ 0 first, each part
  sum-lex) lets complete grids skip the sort, MI-vector grids pay close + index + copy + sort (+0.1–2.2 ms, accepted);
  `isMIVecDownwardsClosed` costs d lookups per MI; `CTCoeffTrie` holds only c ≠ 0 TGs (manual: user + developer; header).
  WP-126: `MIVec` / `MIVecView` = list (order, duplicates; read-only `isDownwardsClosed`, d lookups per MI),
  `MIDownwardsClosure` = *the* set type (closure, maxima, Pareto maxima, lookups, level sums, set equality `sameSet`);
  the Pareto maxima of a list = the maximal MIs of its closure; composition instead of inheritance (a list's write
  interface would break the set's invariants) (manual: advanced / developer; header).
- **P. OpenBLAS thread pool in Armadillo builds** [RP-3, WP-10, WP-120 → WP-123]: with `USE_ARMADILLO=1` every process
  starts OpenBLAS's pool; its busy-wait slows the first operator call (+63…+130 ms) and OpenMP regions shortly after an
  operator (short generations 5–11x); `OPENBLAS_NUM_THREADS=1` avoids it; recommendation depends on WP-123 (manual:
  user (performance tips) + developer (benchmarking); install docs).
- **Q. SWIG `%extend` returning Python objects** [WP-124]: pysgpp is built with `swig -threads` → an `%extend` that
  creates `PyObject*`s (e.g. `PyTuple_New`) must take the GIL (`PyGILState_Ensure` / `Release`), otherwise it segfaults
  (manual: developer; `combigrid/claude/python-bindings.md`).
- **R. Python API of the refinement and closures** [WP-107]: closures return copies (`LvlMI`, `LvlMIVec`, tuples), indices
  checked (`IndexError`), C++ asserts of `insert` / `find` become `RuntimeError`; `permute`, `sortLargestFirst`,
  `nNonZeroPrefix`, `assumeDownwardsClosed` and the given-coefficient constructors are not bound; grids'
  `getCTCoeffMIClosure()` is a copy (refine changes the closure); indicators keep their source function / parts alive,
  a composite of the same object twice is refused; a raising Python callable throws (operators and `refine` stop at the
  failure and re-raise the Python exception; the indicator stays usable); every `std::exception` → `RuntimeError`;
  Python callables are GIL-bound (refine d8: 16 t ≈ 10x slower than 1 t → `OMP_NUM_THREADS=1` hint for cheap callables);
  cached f after refine: quadrature needs 0 new evaluations; context / batch and user-defined indicators are C++ only
  (outside the umbrella header) (manual: user (Python) + developer (registry, typemaps); `python-bindings.md`; example).
- **S. Vector-valued refinement and output norms** [WP-108]: one vector run (m outputs) replaces m scalar runs (2.3–11x,
  evaluations 1 vs. m budgets); ranking = norm of the m contributions abs(Δ_ℓ Q_k) · vol(Ω), tolerance on the same norm
  (`criteria.outputNorm`; was per output before); `VectorNorm` is a general concept (`functions/norms/`; built-ins take
  absolute values, return a single value unchanged); the default max norm gives small outputs only absolute accuracy
  (example: rel. error 3.4e-6 vs. 1.2e-7 with `weightedMaxNorm(1 / magnitude)`); deep increments reach ≈ 1e-16 abs(Q),
  so with large budgets the ranking is round-off; `getIntegral()` is a `DataVector` also for scalar f; no Python-callable
  norms (manual: user (vector UQ outputs, choosing a norm) + developer; header; module reference; examples
  `vector_func_dimension_adaptive_quadrature.{cpp,py}`).
- **T. Refinement benchmarks and boundary nodes** [WP-95]: without boundary nodes gauss d100 at 2 M points reaches rel.
  error 2.2e-7 vs. 8.9e-6 with boundary nodes (b1) — boundary nodes cost points without gain for functions not
  concentrated at the boundary; refined sets are stable across builds (O0 vs. O3 + FMA identical); cached high-d runs
  hold 8d bytes of key per point (d100 ≈ 1 M entries 731 MiB; destruction ≈ 100 ns per entry) → memory note; judged
  refinement A/Bs: wait-policy cross-check (manual: user (choosing the boundary offset, caching memory) + developer
  (benchmarking); header docs of `SourceFuncCache`).
- **U. Incremental re-sort of grown closures** [WP-127]: the closure remembers its sum-lex ranges from the last
  `sortLargestFirst`; insertions keep them, so a copy of a grid's closure grown by insertions and assigned back re-sorts
  incrementally (merge instead of a full radix sort); any `permute` drops that knowledge (next sort = full sort); the
  order contract is unchanged (manual: developer (grid update, refinement cost); header docs done; module reference
  updated by WP-127).
- **V. Wait policy, cache teardown, DSG index cost** [RP-7]: `OMP_WAIT_POLICY=passive` speeds up refinement-heavy
  programs (cheap f, high d) by 1.1–1.17x (the serial engine runs next to spinning pool threads); a `CachedSourceFunc`
  at d50 holds ≈ 160 MiB after 1 M requested points and needs ≈ 30 ms to destroy; the DSG quadrature of a refined d100
  set pays ≈ 65 ms (serial) for its index on the first call (until WP-109 / 115 changes it) (manual: user (performance
  tips, caching memory) + developer; header docs of `SourceFuncCache` / `refine`).
- **W. Code placement and the row-loop pin** [WP-44]: with LTO, a local hot function gets an entry `endbr64`
  (`-fcf-protection`) only if it is promoted to a cross-partition symbol, which depends on the code size of unrelated
  code → its inner loop shifts by 4–16 B within the 64-byte op-cache window (`quad/dsg` ±3 % with identical
  instructions); `[[gnu::used]]` makes the function count as referenced from outside → always `endbr64`, stable placement
  (applied to `forEachGPWithGlobalWeight`, `@note` there); other hot local functions still flip
  (`lin_interpolation::sumOverRows<ScalarValues>`, `ProjectedSubTrieBuilder::build`); check tools
  `results/WP-100/placement.py`, `results/WP-44/hot_symbols.py` (manual: developer (benchmarking pitfalls, placement);
  perf README Pitfalls / AI-agent docs).
- **X. Application examples / expensive external simulators** [WP-131; owner 2026-12-17: densities as a note only, no WP]:
  (1) reproducing the "standard" CC point sequence 1, 3, 5, 9, … needs a custom count function (built-in doubling gives
  1, 5, 9 / 3, 5, 9 with / without boundary); (2) recipe "expensive external simulator": `CachedSourceFunc` with
  `PersistentStorage` (restartable runs), refinement budgets, solver threads = 1 inside the module's threads; (3) expectation
  = `quadrature / |Ω|` for uniform inputs; (4) **densities**: no weighted quadrature / inverse-CDF maps — the density is
  multiplied into f or inputs are mapped by hand (unbounded inputs need a large boundary offset); (5) class-B gap: the
  classical CT of PDE solutions (solve per anisotropic grid, combine) is not expressible with the pointwise `SourceFunc`
  (node values depend on the TG, cache keys on points); user code can combine per-TG data via the public TG views +
  coefficients (= a user-defined operator; owner: no level-aware source function for now); (6) limitations met: no Leja
  nodes, `Lvl2GPCntFunc` custom functions C++ only (est.), refinement throws on NaN (failing solver runs); (7) Python HTTP /
  subprocess callables release the GIL while waiting (to verify). Candidate list: `results/WP-131/` (manual: user level,
  examples; wiki: application overview).
- **Y. Parallelism gates, team size, wait policy** [WP-128]: (1) gate policy: gates only on passes with a fixed, cheap
  cost per item (generation, closures, nodes); loops that call the source function have none (exception: DSG
  `interpolateLinear`, one sum chunk below 640 corner visits); refinement batches always run in a region; values
  measured on 8 cores / 16 threads (`constants.hpp` comments); (2) never shrink the team (`num_threads(k)` below the
  default): libgomp ends the surplus pool threads and the next full-team region recreates them (≈ +1 ms at 16 t);
  (3) `OMP_WAIT_POLICY=passive` pays a wake-up per region (refinement with many small batches −3 %); (4) allocation
  placement: buffers allocated by worker threads land in their malloc arenas → read-shared structures next to per-thread
  scratch 1–3 % slower (WP-128 gate-0 node-storage variant); (5) tiny DSG `interpolate` calls with cheap functions cost
  +1–6 µs (always parallel) and are exposed to the OpenBLAS pool window (WP-123). (manual: developer (parallelism
  rules, performance notes), user (`OMP_WAIT_POLICY`, `OPENBLAS_NUM_THREADS`); CLAUDE.md §6 has (1) / (2).)
- **Z. Refining a `DeltasSparseGrid`** [WP-109]: refining a DSG = refining its MI set — indicators see regular TGs (the
  DSG hands the engine call-local regular nodes), the gain indicator uses the SG quadrature kernel, budgets count regular
  points, SG and DSG grow the same set with bitwise equal statistics; the DSG pays off after the refinement (further
  quantities on the refined set without a cache); a cached f during refinement evaluates exactly the DSG's distinct
  points (`cacheInserts` = DSG `sumGP`); the quadrature index is rebuilt by the next call (d100 ≈ 19 ms serial);
  `SparseGridBase::refine` is pure virtual (a grid type may refine differently or throw); overrides must repeat the
  default argument (manual: user (SG vs. DSG for adaptive runs) + developer (new grid types); header docs done;
  CLAUDE.md / module reference updated by WP-109).
- **AA. `InterpolationMethod` contract** [WP-94]: every input is a read-only view (`std::span`) valid only during the
  call — no keeping pointers; calls may run concurrently (implementations must be thread-safe); `std::vector`s convert,
  braced lists (`{0.5}`) do not before C++26; only `basisValues` is on an operator path since WP-06 (the scalar /
  multi-output `interpolate` serve users and the default `basisValues`, which probes `interpolate` with unit values);
  the default multi-output `interpolate` gathers each output's strided values (node-major layout). The kept DSG
  interpolation index holds its regular unit lines alive (shared with SGs of the same family / count; not counted in
  `memoryBytes()`); it survives `NodeStorage::clear()`. Generic families (equi / cheb1) pay O(n²) log-space weights per
  call (WP-07). (manual: developer (custom interpolation methods: header `@code` example exists), advanced user (memory
  accounting of the cross-call cache); header docs done by WP-94.)
- **AB. Refinement, allocator and OpenBLAS effects** [RP-8]: DSG `refine` costs the same as SG `refine`; the first
  operator call on the refined DSG builds the operator data (d100 quadrature 72 ms at 16 t, mostly projected sub-tries)
  — users who refine a DSG pay this once per operator type. Programs that build or refine many grids in one process:
  glibc's trim / mmap thresholds (`mallopt`, `GLIBC_TUNABLES=glibc.malloc.trim_threshold=…:glibc.malloc.mmap_threshold=…`)
  speed refinement up 1.1–1.5x (cached d50 up to 1.49x) at a somewhat higher peak RSS; the library does not change
  them. OpenBLAS (pulled in via Armadillo) can add 70–100 ms to a short program region; `OPENBLAS_NUM_THREADS=1` avoids
  it. Generic-family (equi / cheb1) global interpolation costs ≈ 8.6 ns · n² per 1D call until WP-07. (manual: advanced
  user / performance notes.)
- **AC. Where cached data belongs** [WP-07]: data determined by (node family, count, boundary choice) → a shared global
  cache (node lines, barycentric weights, possibly 1D quadrature weights); DSG weights in delta order need all coarser
  levels → cross-call data of the grid; basis values at a point → a plain (dimension, level, point) table per call /
  indicator. Separate cache instances instead of one storage: typed keys, own lock and retention, and generation never
  queries its own cache (no deadlock). Never look up under a lock inside a tensor-grid loop: fetch handles once per call
  (n = 63, 16 t: 223 ns vs. 2.5–6.0 µs). (manual: developer (caches, custom interpolation methods).)
- **AD. Node families and global caches** [WP-136]: a custom node family must outlive every use of its lines, incl. lines
  the cache retains (until WP-138 is fixed). `clearGlobalCaches()` clears only process-wide data caches, not custom node
  caches, cross-call data of grids or source-function caches. `#pragma omp parallel if (false)` still costs ≈ 1.2 µs (≈ 2 µs
  inside a region) → branch around the region on hot small paths. New global caches: instance of `misc::SharedCache`
  (key + hash, value, policy, generator, getter). (manual: advanced user (custom families), developer (caches, OpenMP).)
- **AE. Interpolation methods are bound to a node set** [WP-07]: `NodeFamily::getInterpolationMethod(n, includeBoundary)` returns a method
  valid for exactly these n unit nodes (equi / cheb1 hold cached weights); arbitrary nodes → `getBarycentricFormula()` (computes
  O(n²) weights per call). Custom families should return `getBarycentricFormula(*this, n, includeBoundary)` to share cached
  weights. Fetch methods outside hot loops. (manual: advanced user (custom families), developer; wording depends on WP-138 / WP-139.)
- **AF. Nodes, rules, methods and growths** [WP-138]: document per rule / method which nodes it fits (a rule combined with unsuitable nodes gives
  wrong results silently); global interpolation on equidistant nodes is usable up to about level 4 only; "growth" counts **inner** nodes (without 0 and 1);
  cheb1 nodes are nested for 1, 3, 9, 27. After WP-139b / c, AC – AE need rewording (no global weight cache; methods no longer bound to a
  node set; cached lines keep their family alive). SWIG: no trailing `requires` on members, `%ignore` only the template constructor
  of a handle. (manual: new user (choice of nodes), advanced user (custom families / rules / growths), developer (SWIG).)
- **AG. Interpolation without boundary nodes** [WP-139a]: near the domain ends it is an extrapolation (outside the inner nodes), its condition
  grows with n; `getOptBarycentricFormula()` only for second-type nodes with boundary nodes; generic weights cost O(n²) at the first call
  (custom families; cc only until WP-139b1). (manual: new user (boundary offset), advanced user (custom families).)
- **AH. Rules, methods, weight tables after the re-design part 1** [WP-139b1]: headers now name per rule / method the node sets it fits; custom rules /
  methods are C++ only (`QuadRuleBase` / `InterpolationMethodBase`, `genWeights(const NodeSet&, out)`); `NodeSet::nodes()` fetches the line on the
  first call and that call is not thread-safe (copies are); SG `interpolate` keeps its weights per grid by default (option, cross-call cache) — off or
  after clearing, equi weights cost O(n²) per call; DSG interpolation is less accurate than SG at the domain ends without boundary nodes (plain sum,
  Numerics A); base's aligned `operator new` makes many small allocations held at once slow (→ AK). AC, AE, AG are outdated now (no global weight cache, methods not bound to n, closed forms for both Chebyshev
  families). (manual: advanced user (custom rules / methods), developer (weight tables, allocation); header docs.)
- **AI. Accuracy of 1D rules inside the CT; limits of equidistant nodes** [WP-140]: at high levels the combination hides errors of coarse 1D rules → test
  custom rules / methods in 1D or at low levels. Global interpolation on equidistant nodes loses all digits from about level 5 (65 nodes per
  dimension; Numerics D) → Chebyshev / Clenshaw–Curtis nodes or `interpolateLinear`. (manual: new user (choice of nodes), advanced user (custom
  rules / methods).)
- **AJ. Node families as values, per-call rules / methods** [WP-139b2]: custom families need no lifetime rules any more (supersedes the lifetime part of AD); every
  custom family defines `operator==` over its class and all parameters (a forgotten parameter gives silently wrong nodes; no `= default`); a class
  derived from a built-in family equals only itself unless it overrides the operator, and inherits delta nodes, rule and method; `cond ?
  ClenshawCurtisNodes() : EquidistantNodes()` needs `NodeFamily(…)` on one side; Python lists need `NodeFamily(…)` elements. A family wrapped twice gives
  equal grids, but unequal core attributes, no shared lines, and an indicator drops its data. Lines of distinct custom families stay in the global cache
  until `clearGlobalCaches()` (parameter sweeps). A per-call `rule` / `method` pays for its weights in every call; one rule for all dimensions is
  silently wrong on grids with mixed families → list per dimension. Many threads building grids from one shared instruction contend on its reference
  counts (d100: 0.72x) → one instruction per thread (**outdated since WP-139d** for classes without data members, → AM). (manual: advanced user (custom families, rules), developer; header docs mostly done.)
- **AK. Many calls on tiny grids; many small allocations** [WP-141]: keep the grid and the default options (weights stay with the grid) and use one
  thread: `OMP_NUM_THREADS=1` is the fastest setting there (cc d2 L1 `interpolate` 2.0 µs vs. 5.6 µs at 16 t). Developers: base's 64-byte aligned
  `operator new` gets slow from the 9th (≤ 24 B) / 5th (40–128 B) chunk of a size class held at once (glibc 2.43) → few lists of structs instead of
  many parallel lists in per-call scratch. (manual: advanced user (performance), developer (allocation).)
- **AL. Nested growths; growth functions as values** [WP-139c]: which growths are nested: equidistant / Clenshaw–Curtis if n + 1 divides n' + 1, first-type
  Chebyshev if n' / n is odd (n = inner nodes; e.g. 1, 3, 9, 27). The DSG checks only the levels it has, so a grid may be valid until a refinement reaches a
  level that is not nested. The standard CC growth (1, 3, 5, 9 points) is a small custom class with offset 1 (example in `growth_function_base.hpp`). A custom
  family needs nodes, rule and `==` only (positions and delta nodes have defaults). After a refinement stopped by `maxLevel` in every dimension, a call with a
  higher limit may add nothing (a full box has no admissible neighbour). (manual: new user (choice of growth), advanced user (custom growths, DSG,
  refinement); header docs partly done.)
- **AM. Values without reference counts; strategies as values; custom indicators** [WP-139d]: an object of a class without data members (all built-ins but
  `LinearGrowth`) exists once per class, is never destroyed and not counted → threads may share one instruction (d100, 16 t: 2.0–2.2x); two such objects are always
  equal, whatever their `==` does. `CTCoeffStrategy` is a value like `NodeFamily`: custom strategies define `operator==`, no `clone`; Python: compare with `==`, not
  `isinstance`. Custom indicators (C++) run their batches through `tools::parallel::forEachWithScratch`. `MI::toLinearIndex` is the inverse of
  `TensorGrid::getGridPoint(idx)`: the first dimension runs fastest. Points and lists of the wrong size throw `std::invalid_argument`. Sweeps over ≥ 1,000 custom
  families: `clearGlobalCaches()` between grids keeps generation at 25 µs instead of 163 µs (d5 L4). (manual: advanced user (custom classes, sweeps), developer;
  header docs mostly done.)
- **AN. Refinement for interpolation** [WP-110]: why the quadrature gain is no substitute (exactly linear or symmetric effects integrate to 0 and are never refined;
  borehole d8: error stuck at 27 vs. 1.3e-3; its error estimate is far too small, median 0.015 of the true error); formula of the 1D difference weights
  (Δ_ℓ f at a point = one weighted sum over tensor grid ℓ; exact for nested nodes, approximation otherwise); the estimate is conservative (median 3–5x, d100
  4–8x, max 44x); 64 fixed points can miss local features → own points; (a function that is 0 at the root's points: solved for `relTolerance` by WP-144, → AP); equidistant nodes follow the Runge divergence; `textbookInterpolate` underflows from 1025 nodes per line. Example: borehole function (C++ /
  Python). (manual: new user (choice of indicator), advanced user (own points, tolerances), developer (difference weights); header docs mostly done.)
- **AO. Relative accuracy per output** [WP-129]: outputs of very different magnitudes need `relativeMaxNorm(estimateOutputMagnitudes(f, domain))` in both places
  (`gain.setOutputNorm`, `criteria.outputNorm`; only the stop wastes evaluations, only the ranking may stop too early); `relTolerance` stays relative to the root's
  contribution (stricter where f is small there: 44k instead of 15.5k evaluations, interpolation d30), `absTolerance` then means the relative accuracy of every output
  (quadrature: magnitudes × volume of the domain); a pilot call with `relativeMaxNorm(gain.getIntegral())` needs no extra evaluations, but fails for integrals ≈ 0; an
  output of pure round-off (≈ 1e-17) uses up the budget → set its magnitude to 0; the interpolation gain's tolerance is an estimate (true error 1.6x the tolerance in
  one test); narrow peaks can be missed by the 64 points. Rationale: why not the root's contribution or the current integral as the scale. (manual: advanced user
  (vector functions, tolerances), developer (rationale); header docs mostly done.)
- **AP. Tolerances of the refinement** [WP-144]: the two tolerances are a logical OR on one error estimate; `absTolerance` also counts on a grid with only the root (f ≈ 0 at the center ends the call after one
  evaluation, also next to a relative tolerance), `relTolerance` only once the root is refined, relative to the root's contribution or, if that is 0 or round-off, to the sum over its neighbours
  (`relToleranceReference`). Many textbook functions are 0 at the center of their domain (Ishigami, sphere, Rastrigin, Griewank, Sobol' g with a₀ = 0, payoffs). Robust settings: `relTolerance`, a small
  `absTolerance`, `minTensorGrids` = 1 for the first call, always a budget. Limits: integral 0 by symmetry never meets a relative tolerance (endless without a budget); interactions behind
  contributions of 0 are missed (sin(2πx₀)·exp(x₁): 20 % error; check with `bulkThreshold` = 0; → WP-145); f = 0 on all axes through the center needs a larger start grid; interpolation gain with
  `LinearGrowth` on symmetric functions (10–40 % error). (manual: new user (robust settings), advanced user (limits), developer (rationale of the reference); header docs mostly done.)
