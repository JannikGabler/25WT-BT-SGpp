# WP-131 — Shortlist and recommendation

Five candidates from [candidates.md](candidates.md). All runtimes are **estimates** *(est.)* derived from the cost
per evaluation and 16 cores, unless marked *(pub.)*. Nothing was prototyped.

| # | Candidate | Cl. | d | Cost / eval | Features shown | Reference | Effort | Role |
|---|---|---|---|---|---|---|---|---|
| S1 | **Cookies problem** (UM-Bridge, FEniCS) | A | 8 | ~0.3–3 s *(est.)* | quad, vector moments, cache (persistent / restart), SG vs. DSG, refinement + budgets, surrogate, Python or C++ | E[Ψ] SGMK w = 0…5 *(pub.)* | M | **primary (recommended)** |
| S2 | **KL random-diffusion PDE**, own solver | A | 10–50 | 10 ms–1 s, tunable *(est.)* | all, plus refinement following a known anisotropy | convergence / MC | M | alternative primary, or a high-d companion |
| S3 | **H₂–O₂ ignition delay** (Cantera) | A | 8–19 | 5–50 ms *(est.)* | vector outputs (several conditions), refinement, surrogate, cache | convergence / MC | M | alternative primary (non-PDE application) |
| S4 | **Feynman–Kac path integral** (Gerstner & Griebel 2003 §5.2) | C | 32 | µs | refinement (random walk vs. Brownian bridge), quad, closed form | exact u = (t+1)/(x²+1) *(pub.)* | S | **secondary (recommended)** |
| S5 | **preCICE elastic-tube-1d** UQ | A | 3–6 | 1–2 min *(pub., tutorial)* | quad, cache (persistent / restart), budgets (`maxSeconds`), vector outputs | none | L | optional (community relevance) |

**Owner (2026-12-17)**: the choice is deferred; all five options stay open. The SG++-side code is C++; the budget is 4–24 h
on up to a 256-thread / ≥ 1 TB server, which also makes A3 (L2-Sea, d = 16) viable. Details: [decisions.md](decisions.md).
The runtime estimates below assume 16 cores; on the server they shrink by up to ≈16× for evaluation-bound runs.

## Recommendation

**S1 (cookies) as the main application, plus S4 (Feynman–Kac) as a short second example.** If the owner wants the
main example to show refinement at higher d, use **S2** instead of (or next to) S4.

Reasons:
1. S1 is an **established forward-UQ benchmark** with a **published reference table computed with Clenshaw–Curtis
   Smolyak grids** (SGMK, w = 0…5, up to 15 713 points). The module has the same node family, so with a custom count
   function the numbers can be matched point for point (a strong correctness statement), and convergence beyond the table
   is checkable.
2. Each evaluation is a **real PDE solve** at the s scale (vs. µs in thesis §6.3). Parallel evaluation, the
   **persistent cache** (restartable, shared across levels, grids and refinement calls), the `DeltasSparseGrid`
   (each point once) and **budgets** all become visible in wall time.
3. It is **comparable by construction**: SGMK runs the same container through UM-Bridge, so a comparison with another
   framework (if wanted) costs little. Tasmanian / Chaospy could call the same HTTP model.
4. Moderate effort: Docker + the header-only UM-Bridge C++ client (or the Python client). No own PDE code.
5. S4 complements S1 where S1 is weak: S1 has mild anisotropy (d = 8, two symmetric groups of inclusions), while S4
   shows dimension-adaptive refinement dramatically (orders of magnitude, published) on a "PDE solved by quadrature"
   with a closed form. It costs a few lines and reproduces the original paper of the implemented algorithm.

Weaknesses of the pair: S1's anisotropy is mild, so the refinement gain over a complete grid is modest *(est.)*. S4 is
cheap per evaluation, so it says nothing about runtime. S2 would fix both at the price of own solver code and no
external reference.

## S1 — Cookies problem

- **What is computed**: E[Ψ] and Var[Ψ] (vector f = (Ψ, Ψ²)), y ~ U[−0.99, −0.2]⁸, Ψ = ∫_{[0.4,0.6]²} u. Then a surrogate
  of Ψ evaluated at 10⁵ MC points (PDF / CDF of Ψ, compared with a small MC run of true solves).
- **Grids / operators**: CC nodes; a custom `Lvl2GPCntFunc` (inner counts 1, 1, 3, 7, …, boundary offset 1) reproduces
  SGMK's 1, 3, 5, 9, 17 rule, and with it the published grids w = 0…5 (point counts 1 / 17 / 145 / 849 / 3 937 / 15 713). Runs:
  (a) complete grids L = 0…5 with `quadrature` on `SparseGrid` + `CachedSourceFunc` vs. `DeltasSparseGrid`;
  (b) `refine` with gain × new points, starting from the root, with `maxEvaluations` matching the table's point counts;
  (c) `interpolate` (DSG global interpolation) as the surrogate.
- **Caching**: `PersistentStorage` (LMDB) file. All runs share one cache, so the whole study costs about the number of
  distinct points ever requested, and an interrupted run restarts for free. The paper can report "evaluations requested vs.
  performed".
- **Runtime** *(est.)*: ≈15.7 k solves for everything up to w = 5 (nested), ×1–3 s / 16 parallel ≈ **15–50 min**.
  Refinement runs reuse the cache, so their extra cost is small. An optional MC check (10⁴ solves) adds ≈ 10–30 min.
- **Paper figures / tables**: (1) error of E[Ψ] vs. #solves: complete SG++, SGMK table, adaptive, MC; (2) table:
  requested vs. performed evaluations and wall time (SG + cache, DSG, adaptive); (3) wall time vs. thread / container
  count; (4) the PDF of Ψ from the surrogate vs. MC; (5) the levels the refinement picks per inclusion (corner vs.
  edge group).
- **Pros**: citable benchmark with reference values, real solver, low setup cost, framework comparison ready, almost every
  feature shown.
- **Cons**: Docker dependency; concurrency of the model server unknown; mild anisotropy; legacy FEniCS image (frozen,
  end-of-life library); only one scalar output (vector use = moments).
- **First practical checks**: (1) the solve time per evaluation at the default `Fidelity` = 4 and the memory per container;
  (2) whether one container serves concurrent requests (else 16 containers + client pool) and whether its internal BLAS
  threads must be pinned; (3) the custom count function: same grids and E[Ψ] as the SGMK table for w ≤ 3 (cheap), DSG
  accepts it as nested; (4) the Python route: does a Python `SourceFunc` doing HTTP scale over 16 threads (the GIL is
  released during socket I/O *(est.)*) or is C++ needed?

## S2 — KL random-diffusion PDE (own solver)

- **What is computed**: −div(a(x,y)∇u) = 1 on [0,1]² (FD or Q1, Eigen sparse Cholesky, 1 thread / solve), log a = KL
  expansion with d = 10 / 20 / 50 terms and a prescribed eigenvalue decay. QoIs: ∫u and u at a few sensor points (vector).
- **Grids / operators**: CC, `refine` with gain × new points (`DimAdaptRefQuadGainIndicator(VectorSourceFunc)` +
  output norm), complete SG as a baseline at small d, the DSG surrogate.
- **Runtime** *(est.)*: 0.05–0.5 s per solve, ≤ 10⁴ solves per run → 1–60 min per run. A d-sweep of three runs is ≲ 3 h.
- **Figures**: levels per dimension vs. KL eigenvalue; error vs. #solves for d = 10/20/50 (adaptive vs. complete);
  vector-output norm effect.
- **Pros**: tunable d and cost, known anisotropy, no external software, the canonical SC test case (Nobile–Tempone–Webster).
  It also later enables MISC (B3).
- **Cons**: own solver code to write and verify; no published reference number; log-normal inputs need an inverse-CDF map
  (no boundary points).
- **First practical checks**: solver accuracy vs. mesh (the discretization error must sit below the SG error); the
  inverse-CDF map with boundary offset; refinement behavior at d = 50 (doubling growth, `maxLevel`).

## S3 — H₂–O₂ ignition delay (Cantera)

- **What is computed**: log ignition delay at m ≈ 6 initial temperatures (vector f), d = 8–19 log-uniform rate
  factors. E / Var / Sobol-type main effects from the surrogate.
- **Grids / operators**: CC, refinement with a vector gain indicator, a cached f, the DSG surrogate.
- **Runtime** *(est.)*: 5–50 ms per reactor run × 6 conditions per point, ≤ 10⁵ points → minutes to ≈ 1 h.
- **Figures**: refinement levels per reaction (which reactions matter), error vs. evaluations, ignition-delay
  uncertainty bands vs. temperature.
- **Pros**: a realistic application with strong anisotropy and a direct precedent (Huan & Marzouk 2013 used Gerstner–Griebel
  dimension-adaptive CC quadrature on this model); Cantera is BSD with a C++ API.
- **Cons**: a cost at the low end of "expensive"; ODE tolerance noise limits accuracy; the uncertainty factors need a literature
  justification; no reference value.
- **First practical checks**: time per ignition run; smoothness / noise of log τ vs. a rate factor (1D scan); thread
  safety of per-thread Cantera objects.

## S4 — Feynman–Kac path integral (secondary example)

- **What is computed**: u(0, 0.02) of u_t = ½u_xx + v u, exact (t+1)/(x²+1), as a 32-dimensional Gaussian integral (inverse
  normal CDF on (0,1)³², no boundary points). Random walk vs. Brownian bridge path construction.
- **Grids / operators**: `quadrature` on complete grids and `refine` (gain indicator, `maxEvaluations` sweep).
- **Runtime**: seconds to minutes at 16 threads (µs per evaluation).
- **Figure**: a replica of GG 2003 Fig. 8: error vs. evaluations (4 curves) + max level per dimension.
- **Pros**: closed form, the classic showcase of the implemented algorithm, "a PDE solved by quadrature", trivial setup.
- **Cons**: cheap evaluation (no runtime story); Patterson vs. CC / Fejér rules → the curves will not match exactly.
- **First practical checks**: whether the inverse-CDF singularity at the box faces needs a larger boundary offset or a
  truncated domain; that the Brownian-bridge anisotropy is picked up within a reasonable `maxLevel`.

## S5 — preCICE elastic-tube-1d (optional)

- **What is computed**: the mean and std of the time-averaged watch-point pressure / diameter (vector) under 3–6
  uncertain parameters (E, ρ, inlet amplitude, κ …), with C++ toy solvers.
- **Runtime** *(est.)*: 1–2 min per coupled run, ~8 concurrent runs (2 processes each) → a few hundred runs ≈ 1–2 h.
- **Pros**: preCICE / Stuttgart relevance; UQ of preCICE cases is undocumented on the preCICE site (novelty); `maxSeconds`
  budgets and a persistent cache are natural for minute-scale runs.
- **Cons**: process orchestration (configs, exchange directories, failures → NaN handling), low d, no reference, toy
  physics. Weak as the main example.
- **First practical checks**: whether two concurrent coupled runs interfere (sockets / exchange directories); the
  per-run time with reduced end time; smoothness of the chosen QoI in each parameter.
