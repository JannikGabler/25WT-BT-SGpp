# WP-131 — Owner decisions

Status: **answered 2026-12-17** (the main-example choice is deferred by the owner). The shortlist was presented on
2026-12-17.

## Open questions put to the owner

| # | Question | Session's proposal |
|---|---|---|
| Q1 | Main example: cookies (S1), the own KL-diffusion PDE (S2), ignition delay (S3), or another? | S1 + S4 as the second example (S2 if refinement at higher d matters more than a published reference) |
| Q2 | C++ or Python for the example code? | C++ for the runs (no GIL, UM-Bridge C++ client); a Python variant if the paper wants to show pysgpp |
| Q3 | Comparison with other frameworks (SGMK via UM-Bridge, Tasmanian, …): yes / no? | Optional. S1 makes SGMK cheap to include (same model, same nodes) |
| Q4 | Runtime / machine budget for the paper run (laptop 12 GB vs. a 16-core workstation; hours)? | ≤ a few hours on 16 cores; S1 ≈ 15–50 min (est.) |
| Q5 | Is Docker (UM-Bridge containers) acceptable as a dependency of the example? | Yes (example only, not the library) |
| Q6 | preCICE: include (S5) as a small demo, mention in the outlook only, or drop? | Mention in the outlook |
| Q7 | Follow-up feature "level-aware source function" (classical CT of PDE solutions / clean MISC): plan it or not? | Record it as a candidate WP; not needed for the paper example |

## Owner reactions (2026-12-17)

| # | Decision |
|---|---|
| Q1 | **Open, decided later.** Keep all viable options (S1–S5) for now. |
| Q2 | All SG++-related code runs **in C++** as far as possible. (External solvers in their own language behind a C++ `SourceFunc` are fine, e.g. FEniCS in the UM-Bridge container.) |
| Q3 | A framework comparison is **not required and not large-scale, but welcome if possible**. |
| Q4 | At least the laptop (12 GB); probably a **server with 256 threads and ≥ 1 TB memory**. Total compute budget **4–24 h** for everything. |
| Q5 | **Docker is acceptable** for the example. |
| Q6 | preCICE (S5) **stays an option** (see Q1). |
| Q7 | **No** level-aware source function for now. If ever, it would be a **custom (user-defined) SG operator**. |

## Consequences (session's reading of the answers)

- **Budget**: 4–24 h on 256 threads is ≈ 10³–6·10³ core-hours, far beyond the earlier "hours on 16 cores"
  assumption. Effects (estimates):
  - S1 (cookies): the default study (~15.7 k solves) would take minutes. There is room for a higher `Fidelity`, level
    w = 6, the parabolic variant, or an MC check with 10⁵ solves.
  - **A3 (L2-Sea, d = 16 shape + operating UQ) becomes viable**: 30–35 s per evaluation × 10⁴–10⁵ evaluations / 256 ≈
    0.3–4 h. It has no published reference for d = 16 (own setup), so it is an extra viable option.
  - S5 (preCICE): several thousand coupled runs fit, so d = 6 at higher levels is possible.
  - A5 (GENE) stays out (code access, 32 cores × 5–90 min per run).
- **New regime for the module**: 256 threads. WP-128 tunes the work gates on a 16-thread machine. The example
  runs are dominated by the source function (no gates there), but generation / refinement bookkeeping at 256 threads
  and the solver's own threads (pin BLAS / OpenMP threads of the containers / Cantera to 1) belong in the practical
  test. Process count: 256 UM-Bridge containers or one server with a request queue (memory is no issue at ≥ 1 TB).
- **C++ only**: S1 uses the header-only UM-Bridge C++ client (`umbridge.h`, needs cpp-httplib + nlohmann/json:
  example-only dependencies). S2 uses an own Eigen solver, S3 the Cantera C++ API, S4 is pure C++, and S5 the C++ toy
  solvers via process launch. The Python GIL question drops out.
- **Comparison (small)**: S1 offers it almost for free (SGMK table, same nodes). Otherwise, one small SGMK or Tasmanian run on
  S1 or S4.
- **Q7**: the class-B gap stays documented only. Possibility to note for later: user code can already combine
  per-TG data with the public TG views + coefficients, i.e. a user-defined operator.
