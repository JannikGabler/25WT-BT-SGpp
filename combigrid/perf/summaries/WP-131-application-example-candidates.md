# WP-131 — Application example for the paper: candidate search

Status: PROPOSED (decision basis delivered; owner answered 2026-12-17, the main-example choice is deferred:
`results/WP-131/decisions.md`) · Type: exploration · Date: 2026-12-17 · Base commit: 5159411b1
Recommendation: accept as the decision basis. Session's proposal: the UM-Bridge **cookies problem** as the main
example plus the **Feynman–Kac path integral** (Gerstner & Griebel 2003) as a short second example. Owner keeps S1–S5
(and, given the server budget, L2-Sea) open.
Owner (2026-12-17): SG++-side code in C++; a small framework comparison is welcome, not required; compute 4–24 h total
on the laptop or a 256-thread / ≥ 1 TB server; Docker OK; preCICE stays an option; no level-aware source
function for now (if ever: a user-defined SG operator).
Machine: `perf.py calibrate` not run (exploration concurrent to WP-128; nothing executed)

## Change
- No code, build, test or benchmark change. Web research and reading only (concurrent to WP-128, as instructed).
- Files: `results/WP-131/candidates.md` (criteria K1–K9, a 16-candidate long list in classes A/B/C, the
  interpretations of "solving a PDE with quadrature", a note per candidate), `shortlist.md` (5 candidates with
  sketches, runtime estimates, first practical checks, recommendation), `sources.md` (every source, with its read
  status), `decisions.md` (open questions, the owner's answers of 2026-12-17 and what follows from them).

## Gain vs. cost
- Findings:
  - **Cookies problem** (UM-Bridge forward-UQ benchmark; FEniCS diffusion, d = 8, U[−0.99,−0.2]⁸, QoI ∫_F u). It has a
    published E[Ψ] table computed with SGMK **Clenshaw–Curtis** Smolyak grids w = 0…5 (1 … 15 713 points), an open
    Docker image and a header-only C++ client. Each solve takes s-scale time (est. 0.3–3 s; unpublished). Paper run
    ≈ 15–50 min on 16 cores (est.). It shows the persistent cache (restart), SG vs. DSG, refinement + budgets, vector
    moments and the surrogate, and enables a cheap SGMK comparison.
  - **Feynman–Kac path integral** (GG 2003 §5.2, d = 32, closed form). "A PDE solved by quadrature". The published
    random-walk vs. Brownian-bridge contrast showcases dimension-adaptive refinement. µs per evaluation, a few lines of code.
  - Alternatives: an own **KL random-diffusion PDE** (d = 10–50, tunable cost, known anisotropy, no external reference);
    **H₂–O₂ ignition delay** with Cantera (d = 8–19, vector outputs; Huan & Marzouk 2013 used Gerstner–Griebel CC quadrature on it).
    **preCICE elastic-tube-1d** (1–2 min / run, d = 3–6) is relevant but weak (orchestration, low d, no reference).
    The preCICE site has no UQ tooling.
  - Rejected as main example: GENE plasma UQ (5–90 min × 32 cores per run), L2-Sea (benchmark d = 2), CO₂ benchmark (d = 3),
    finance / Genz (µs per evaluation), PyBaMM (Python / GIL, robustness).
  - Class B (classical CT of PDE solutions): **not expressible** with the pointwise `SourceFunc` (node values depend on
    the TG, cache keys on points). MISC looks possible today only through a hack (1-node custom `NodeFamily` per mesh
    dimension encoding the level, est.).
- Memory: n/a. API / functionality: none. Maintainability: none (no code).

## Tests
- Not applicable (exploration, no code change, concurrent to WP-128).

## Reference check
- Not applicable (exploration, no code change, concurrent to WP-128).

## Benchmarks (A = WP-131-before, B = WP-131-after; speedup = A/B, > 1 is faster)
Not applicable (exploration, no code change, concurrent to WP-128).

## Attempts not kept
- None. Unreachable sources (Commun. Eng. 2022 paywall, a core.ac.uk thesis 403, the old cookies URL 404) are listed in
  `sources.md` and not used for numbers.

## Profile shift / follow-ups
- **Practical feasibility test** of the open options: the proposed WP draft is below ("Proposed follow-up WP").
- **Example implementation WP** (`combigrid/examples/`, C++) after the owner's choice; data / figures for the paper;
  optionally a small SGMK / Tasmanian comparison.
- **Not planned (owner 2026-12-17): level-aware source function** f(ℓ, x) for the classical CT of PDE solutions /
  a clean MISC. If ever, it would be a user-defined SG operator. Keep the gap documented (see Documentation below).
- **Feature candidate: densities / weighted quadrature** (Beta, Gaussian via weights or inverse-CDF maps). Every UQ
  example multiplies ρ into f or maps by hand; unbounded inputs need a large boundary offset.
- **Documentation**: (1) how to reproduce the "standard" CC 1, 3, 5, 9 point sequence (custom count function; the built-in
  doubling gives 1, 5, 9 / 3, 5, 9); (2) recipe "expensive external simulator" (cache with `PersistentStorage`,
  budgets, solver threads = 1 inside module threads); (3) the expectation = `quadrature / |Ω|` convention for uniform
  inputs; (4) Python HTTP / subprocess callables release the GIL while waiting (to verify).
- Possible missing features met on the way (not needed for S1): Leja nodes (used by Farcaş et al.), a Python-side custom
  `Lvl2GPCntFunc` (function pointer, C++ only, est.), NaN-tolerant refinement for failing solver runs (refine throws on NaN).

### Proposed follow-up WP: practical feasibility test of the application-example options (master: assign a number)

- **Type**: exploration (practical). Success = a measured **go / no-go per option** with numbers, the basis for the
  owner's choice of the paper example (owner 2026-12-17: choice deferred until then). No library change.
- **Options under test** (details: `results/WP-131/shortlist.md`, `candidates.md`): S1 cookies (UM-Bridge, Docker),
  S2 KL random-diffusion PDE (own Eigen solver), S3 H₂–O₂ ignition delay (Cantera C++), S4 Feynman–Kac path integral
  (GG 2003 §5.2), S5 preCICE elastic-tube-1d (C++ toy solvers), A3 L2-Sea d = 16 (UM-Bridge, Docker).
- **Owner constraints (2026-12-17)**: SG++-side code in **C++** (external solvers in their own language behind a C++
  `SourceFunc`); **Docker OK**; paper-run budget **4–24 h in total** on the laptop (12 GB) or a **256-thread / ≥ 1 TB server**;
  a small framework comparison is welcome, not required; no level-aware source function / CT-of-PDE-solutions feature.
- **Per option, measure** (prototypes as small C++ programs against the module, kept in `results/WP-NNN/proto/`, not
  in `examples/`):
  1. Time and peak memory per evaluation (for S1 / L2-Sea per container and per fidelity), solver threads pinned to 1
     (`OMP_NUM_THREADS` / BLAS inside containers / Cantera).
  2. Throughput at 1, 4 and 16 module threads, plus 256 if the server is available: one server with concurrent requests
     vs. one container / process per thread (S1, L2-Sea, S5); isolation of concurrent coupled runs (S5).
  3. Smoothness: 1D scans of the QoI per parameter (kinks, solver-tolerance noise: S3 tolerances, S5 time averaging),
     and failure / NaN rate at the parameter-box corners (L2-Sea extreme shapes, S5, S3).
  4. Correctness hooks: **S1** a custom `Lvl2GPCntFunc` (inner counts 1, 1, 3, 7, …, boundary offset 1) reproduces SGMK's point
     counts 1 / 17 / 145 / 849 and the published E[Ψ] for w ≤ 3 (agreement to solver round-off expected, est.), and the DSG
     accepts it (`isNested`); **S4** the error trend of random walk vs. Brownian bridge vs. GG 2003 Fig. 8 at small budgets
     (inverse-CDF faces: boundary offset); **S2** discretization error below the SG error, refinement follows the KL decay at
     d = 10 / 20.
  5. Module features on a real run: `CachedSourceFunc` with `PersistentStorage` (kill and restart a run), `maxSeconds` /
     `maxEvaluations` budgets, SG + cache vs. DSG evaluation counts.
  6. If the server is available: module overhead at 256 threads with a cheap f (generation, refinement bookkeeping, operators;
     the thresholds come from WP-128 on 16 threads). Report, don't tune.
- **Per option, deliver**: measured cost, memory, concurrency model, smoothness verdict, reference match, the
  **projected full paper-run time** (laptop and server), the implementation effort, risks, go / no-go. Also a
  ranked recommendation (`results/WP-NNN/feasibility.md`), presented to the owner in the session, with the decisions recorded.
- **Budget / order**: cap each option at ~1–2 h of compute on the laptop. Order S1 → S4 → S2 → S3 → L2-Sea → S5 (cheap and
  likely first). The master may split it into two WPs (S1 + S4 + S2, then S3 + L2-Sea + S5).
- **Setup needing owner consent at session start** (package installs): Docker images `linusseelinger/cookies-problem`,
  `linusseelinger/model-l2-sea`; header-only `umbridge.h` + cpp-httplib + nlohmann/json (vendored into `proto/`, not into
  the SConstruct); Cantera (C++ library); preCICE + tutorials. Eigen is already an optional SG++ dependency.
- **Concurrency**: loads the machine (containers, solvers). It must **not run in parallel with a measurement WP** (e.g. WP-128).
  Memory caps per the session rules on the laptop (`systemd-run --user --scope -p MemoryMax=…`).
- **Report on the way**: missing or awkward module features (densities / inverse-CDF maps, NaN handling in refinement,
  custom count functions from Python, Leja nodes) and documentation items (see the bullets above).

## Revert
Delete `combigrid/perf/results/WP-131/` and this summary (no other files touched).
