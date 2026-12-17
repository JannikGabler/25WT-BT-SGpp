# WP-131 — Application-example candidates (long list)

Exploration for the paper on the combigrid rework. No code was written or run. Every feasibility statement is
**reasoning only**, and every cost or runtime marked *(est.)* is my estimate. Numbers marked *(pub.)* come from a
source listed in [sources.md](sources.md). If a number comes from a fetched summary rather than verbatim text, it
is marked *(pub., summary)*.

## Final criteria (refined from the prompt)

| # | Criterion | Why it matters for this paper |
|---|---|---|
| K1 | **Citable**: a peer-reviewed source or an established benchmark with a fixed setup | reviewers can check it, and it adds credibility beyond thesis §6 |
| K2 | **Cost per evaluation** of ms … s (ideally 0.1–10 s), clearly above the module overhead (µs) | parallel evaluation, caching and budgets then matter, unlike thesis §6.3 |
| K3 | **Parameter dimension** d ≈ 5 … 50, ideally with **anisotropic** importance | the CT pays off here, and dimension-adaptive refinement has something to find |
| K4 | **Smooth** (ideally analytic) parameter-to-output map | spectral convergence of CC / global polynomials. Kinks call for `interpolateLinear` or smoothing |
| K5 | **Reference**: a published value, a closed form, or at least a convergence / MC check | the accuracy claim |
| K6 | **Setup**: open-source solver callable from C++ (or Python with the GIL released); a paper run of hours, not days, on 16 cores / 12–64 GB | feasibility in a later WP |
| K7 | **Feature coverage**: quadrature / moments, surrogate (interpolate), vector outputs, caching (incl. persistent / restart), refinement + budgets, DSG, Python | shows what the rework added |
| K8 | **Comparability** with other frameworks (SGMK, Tasmanian, sparseSpACE, Chaospy, UQLab, Dakota) | only if the paper wants a comparison |
| K9 | **Community relevance**: Stuttgart SC / SG++ / DisCoTec / sparseSpACE work, UM-Bridge, preCICE | audience and reviewers |

Scores in the table: ++ strong, + good, o neutral, − weak, −− fails.

## Classes

- **A**: parametric / UQ. f = one deterministic solve per parameter point. This fits the pointwise `SourceFunc` design
  directly.
- **B**: classical CT for PDEs (solve on each anisotropic full grid, combine the solutions). The value at a node
  depends on the tensor grid (TG) it belongs to. The current API cannot express this, see §B.
- **C**: other high-dimensional integrals and surrogates.

### "Solving a PDE with the module's quadrature": interpretations found

| Interpretation | Class | Candidates |
|---|---|---|
| (i) Stochastic collocation: integrate a QoI of PDE solves over the parameter space (moments, surrogate) | A | A1, A2, A3, A6, A7, A8, A9, A10 |
| (ii) Classical CT: solve the PDE on every TG of the CT and combine the discrete solutions | B | B1, B2 |
| (iii) Multi-index stochastic collocation (MISC): mesh levels as extra CT dimensions + quadrature over the parameters | B (hybrid A/B) | B3 |
| (iv) Probabilistic representation: the PDE solution at a point *is* a high-dimensional integral (Feynman–Kac path integral, option pricing PDE) | C | C1, C2 |
| (v) Bayesian inversion with a PDE forward model: posterior moments as ratios of integrals | A | A8 |

## Long list

| ID | Candidate | Cl. | d | Cost / eval | Ref. value | K1 | K2 | K3 | K4 | K5 | K6 | K7 | K8 | K9 | Effort |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A1 | **Cookies problem** (UM-Bridge forward-UQ benchmark, FEniCS diffusion with 8 random inclusions) | A | 8 | unpublished; 0.3–3 s *(est.)* | **yes**: E[Ψ] for SGMK CC Smolyak w = 0…5 *(pub.)* | ++ | ++ | + | ++ | ++ | + | ++ | ++ | + | M |
| A2 | **Elliptic diffusion with KL random field** (Nobile–Tempone–Webster stochastic collocation), own solver | A | 5–50+ | ms–s, tunable *(est.)* | convergence + MC only | ++ | + | ++ | ++ | o | ++ | ++ | + | + | M |
| A3 | **L2-Sea** ship resistance (UM-Bridge; Fortran potential-flow BEM) | A | 2 (benchmark) / 16 (model) | 30–35 s on one core *(pub., summary)* | none published | + | + | + | o? | − | o | + | + | + | M |
| A4 | Other UM-Bridge models: Euler–Bernoulli beam, Tsunami (ExaHyPE), composite wrinkle | A | 3 / 2 / 346 | beam cheap *(est.)*, tsunami 1–15 min, composite ≈57 min *(pub., summary)* | MC figures only (beam) | + | o | −− | ? | − | o | o | + | o | M |
| A5 | **Plasma microinstability** with GENE (Farcaş et al., sensitivity-driven dimension-adaptive SG) | A | 3–12 | 5–90 min on 32 cores *(pub., summary)* | none | ++ | −− | ++ | + | − | −− | + | o | ++ | L+ |
| A6 | **H₂–O₂ ignition delay** with uncertain rate constants (Cantera; Huan & Marzouk, Najm/Reagan) | A | 8–19+ | 5–50 ms *(est.)* | none (self-convergence / MC) | ++ | + | ++ | + | o | + | ++ | + | o | M |
| A7 | **CO₂ storage benchmark** (Köppel et al., Stuttgart SimTech; SG++ used there) | A | 3 | unpublished | **MC 10⁴ samples**, data on Zenodo *(pub., summary)* | ++ | ? | −− | + | ++ | o | + (m = 250) | ++ | ++ | M |
| A8 | **Bayesian inverse problem**: posterior moments by sparse quadrature (Schillings & Schwab) | A | 10–100 | per PDE solve | depends on the setup | ++ | + | ++ | −/o | o | + | + (ratio = 2 outputs) | o | o | M–L |
| A9 | **preCICE coupled UQ**: elastic-tube-1d FSI (or partitioned heat conduction) with uncertain parameters | A | 3–6 | 1–2 min per run *(pub., tutorial)* | none (heat: manufactured solution) | o | + | − | + | − | − | + | o | ++ | L |
| A10 | **Battery DFN model** GSA (PyBaMM; Zonta et al. 2025: 24 parameters) | A | 24 | 0.1–1 s *(est.)* | none | + | + | ++ | o | − | − (Python) | + | o | o | M–L |
| B1 | **Classical CT for a d-dim PDE** (Griebel–Schneider–Zenger 1992; DisCoTec / sparseSpACE) | B | 2–6 (space) | one full-grid solve per TG | exact solution (manufactured) | ++ | + | o | ++ | ++ | −− (API) | o | + | ++ | L (+feature) |
| B2 | CT for **multi-asset Black–Scholes** (Reisinger & Wittum line of work) | B | 2–6 | one full-grid solve per TG | closed form (geometric basket) | + | + | o | o (kink) | ++ | −− (API) | o | o | o | L (+feature) |
| B3 | **MISC**: multi-index stochastic collocation (Haji-Ali, Nobile, Tamellini, Tempone 2016) | B/A | params + mesh dims | per solve, level-dependent | convergence | ++ | ++ | ++ | ++ | o | − (hack) | ++ | o | + | L |
| C1 | **Feynman–Kac path integral** for a parabolic PDE (Gerstner & Griebel 2003 §5.2) | C | 32 | µs *(est.)* | **closed form** u = (t+1)/(x²+1) *(pub.)* | ++ | −− | ++ | + | ++ | ++ | + | + | ++ | S |
| C2 | Finance: **CMO** (GG 2003 §5.3, d = 256) / Asian & basket options (Holtz 2011, Gerstner habil.) | C | 16–256 | µs *(est.)* | QMC reference only | ++ | −− | ++ | o/− (kinks) | o | ++ | + | + | + | S–M |
| C3 | **Genz functions** (UM-Bridge "Genz integration and surrogate" propagation benchmark) | C | any | µs | closed form | + | −− | + | ++ | ++ | ++ | + | ++ | o | S |

## Candidate notes

### A1 — Cookies problem (UM-Bridge forward-UQ benchmark)

- **Problem**: −div(a ∇u) = f on [0,1]², homogeneous Dirichlet conditions, f = 100 on F = [0.4,0.6]². The coefficient is
  a = 1 + Σ_{n=1..8} y_n χ_n(x), with 8 circular "cookies" (radius 0.13; 4 at the corners (0.2/0.8, 0.2/0.8), 4 at
  the edge midpoints (0.5, 0.2), (0.2, 0.5), …). The QoI is Ψ = ∫_F u. The benchmark draws y_n i.i.d. U[−0.99, −0.2].
  A parabolic variant (TR-AB2 adaptive time stepping, T = 10) and an advection option exist in the same container.
- **Source**: UM-Bridge benchmark library (model page + propagation benchmark + GitHub README); Seelinger et al.,
  arXiv:2402.13768. Problem origin: Bäck, Nobile, Tamellini, Tempone (2011), DOI 10.1007/978-3-642-15337-2_3
  (that paper uses 8 and 4 random variables). Further cited: Ballani et al. 2015 (10.1137/140960980), Kressner
  et al. 2011 (10.1137/100799010).
- **d** = 8. **Output**: Ψ (1 value).
- **Cost**: not published. Default config: Q1 elements on a 400 × 400 quad mesh (≈1.6·10⁵ DOFs), direct solver.
  *(est.)* 0.3–3 s per solve including FEniCS assembly and HTTP. The parabolic variant costs much more (est.).
- **Software**: legacy FEniCS (Python) in the Docker image `linusseelinger/cookies-problem`, served over the
  UM-Bridge HTTP protocol. Clients: header-only C++ (`umbridge.h`, `HTTPModel::Evaluate`) or Python.
- **Reference** *(pub.)*: E[Ψ] from SGMK, Clenshaw–Curtis Smolyak, w = 0…5 with 1 / 17 / 145 / 849 / 3 937 / 15 713 points:
  0.062255…, 0.064176…, 0.0642064…, 0.06420264…, 0.0642023507, **0.0642023672**. No variance is published. The
  page notes that the values differ from Bäck et al. because of a different mesh.
- **Features**: quadrature (E[Ψ]), a `VectorSourceFunc` (Ψ, Ψ²) for the variance, `CachedSourceFunc` with
  `PersistentStorage` (a restartable run, re-use across grids and calls), `SparseGrid` + cache vs. `DeltasSparseGrid`
  (each point once), refinement with gain × new points and an `maxEvaluations` / `maxSeconds` budget, and an `interpolate`
  surrogate evaluated at 10⁵ MC samples (density / CDF of Ψ). C++ and Python both possible.
- **Feasibility (reasoning)**: f is a black-box HTTP call, so it fits a `SourceFunc` directly. The uniform density on
  the box needs no weight (E = Q / |Ω|, |Ω| = 0.79⁸). The module's CC family has the same nodes as SGMK's CC, but
  the built-in count `doublingLvl2GPCntFunction` gives 1, 5, 9, 17, … (offset 1) or 3, 5, 9, … (offset 0) points per
  level, not SGMK's 1, 3, 5, 9, 17. A custom `Lvl2GPCntFunc` (C++ function pointer: inner counts 1, 1, 3, 7, … with
  boundary offset 1) should reproduce SGMK's grids point for point *(est.; check that `isNested` accepts it for the
  DSG)*. Then the w = 0…5 table can be matched exactly, which is a strong correctness check.
- **Risks**: Docker is needed. It is unknown whether the server handles concurrent requests; if not, run 16
  containers on 16 ports with a thread-safe client pool. Memory of 16 FEniCS containers is maybe 0.5–1 GB each *(est.)*,
  which matters on a 12 GB machine (lower `Fidelity` there). The solver's own threads (BLAS / OpenMP inside the container)
  should be pinned to 1. Anisotropy is mild, since the two groups (corner vs. edge cookies) are symmetric, so refinement
  gains over the complete grid are modest *(est.)*. Legacy FEniCS is end-of-life, but the image is frozen.
- **Fit**: best overall. A real PDE, s-scale cost, a published reference with the same node family, a benchmark built
  for exactly this comparison (SGMK runs it through UM-Bridge), and an open container.

### A2 — Elliptic diffusion with a Karhunen–Loève random field (own solver)

- **Problem**: −div(a(x, y) ∇u) = f with log a (or a) given by a truncated KL expansion with decaying eigenvalues, y ∈ [−1,1]^d
  or Gaussian mapped to the box. QoI: a functional (∫u over a subdomain, u at points: vector output). This is the
  canonical stochastic-collocation test problem.
- **Source**: Nobile, Tempone, Webster, "An anisotropic sparse grid stochastic collocation method for PDEs with random
  input data", SINUM 46(5) 2411–2442 (2008) (MOX report 04/2007), with the isotropic companion paper (Sandia /
  OSTI preprint). The setup details (domain, correlation length, d) are not taken from the paper in this WP and must
  be read before implementing.
- **d**: free (5 … 50+). The KL decay gives a tunable, known anisotropy, ideal to show refinement (the selected levels
  per dimension follow the eigenvalue decay).
- **Cost**: tunable *(est.)*: 2D FD / FEM, 128² → ~10 ms, 512² → ~0.3–1 s with a sparse direct solver (Eigen, single
  thread per evaluation).
- **Software**: own C++ code (Eigen is already an optional SG++ dependency), or scikit-fem / FEniCSx from Python (GIL).
- **Reference**: none published for an own setup. Use self-convergence (high-level CT), MC, and the closed-form
  1D case as a sanity check.
- **Features**: all (quadrature, vector QoIs, caching, refinement with budgets, DSG, surrogate), and it scales d.
- **Risks**: own solver code (correctness, maintenance); no external reference number (weaker K5); Gaussian (log-normal)
  inputs need an inverse-CDF map and no boundary points (boundary offset).
- **Fit**: strongest showcase of *refinement at higher d*. A natural second example or an alternative to A1.

### A3 — L2-Sea (UM-Bridge)

- **Problem**: total resistance of a DTMB-5415-type hull at calm water. Model input [16]: Froude number (0.25–0.41),
  draft (−6.776 to −5.544) and 14 shape variables in [−1, 1]. Output [5]: R_T in N plus 4 geometric constraints.
  The propagation benchmark uses only the 2 operational inputs (triangular / Beta densities).
- **Source**: UM-Bridge model and benchmark pages; Pellegrini et al. 2022, DOI 10.3390/math10030481; Seelinger et
  al. §5.1 (SGMK surrogate on L2-Sea, run on a cloud cluster).
- **Cost** *(pub., summary)*: about 30–35 s per evaluation on one core (fidelity not stated). Config `fidelity` 1…7.
- **Feasibility**: the published benchmark has d = 2 (no CT benefit). A d = 14 shape-UQ would be our own setup, without a
  reference. The non-uniform densities must be multiplied into f. Smoothness over the shape variables is unknown, and
  the BEM may fail for extreme shapes.
- **Fit**: a good "expensive engineering" story, but either d is too low or there is no reference. An alternative if
  the paper wants a realistic engineering model.

### A4 — Other UM-Bridge models (beam, Tsunami, composite)

- Euler–Bernoulli beam: propagation benchmark d = 3, U[1, 1.05]³, QoI = displacements at 2 nodes (vector), MC
  figures only. Tsunami (ExaHyPE ADER-DG): d = 2, 1 min (smoothed) to 15 min (full) per run *(pub., summary)*.
  Composite wrinkle (dune-composites): d = 346, ≈57 min on one core *(pub., summary)*.
- **Fit**: too few dimensions or far too expensive. Listed for completeness only.

### A5 — Plasma microinstability with GENE (Farcaş et al.)

- **Source**: Farcaş, Görler, Bungartz, Jenko, Neckel, "Sensitivity-driven adaptive sparse stochastic
  approximations in plasma microinstability analysis", J. Comput. Phys. (arXiv:1812.00080). The follow-up
  Farcaş et al., Commun. Eng. 2022 (DOI 10.1038/s44172-022-00045-0) could not be read (paywall redirect).
- **Facts** *(pub.)*: d = 3, 8 and 12 (ASDEX Upgrade). Linear GENE runs take "roughly between five and 90 minutes"
  (summary) on 32 cores. The 12D case needed ≤ 546 evaluations (sensitivity-driven) vs. ≤ 2 283 (standard adaptive),
  "up to 13.3 fewer" evaluations. Weighted Leja points, Lagrange interpolation / pseudo-spectral projection.
- **Feasibility**: GENE access requires an application, and 500+ runs × 5–90 min × 32 cores far exceeds a workstation
  budget. The module has no Leja nodes, and the sensitivity-driven indicator is not available (custom indicators are
  C++ only, but possible). The UM-Bridge GS2 model (d = 2) is too small.
- **Fit**: cite as motivation (dimension-adaptive SG on an expensive simulator, TUM / Bungartz context), not as the example.

### A6 — H₂–O₂ ignition delay with uncertain rate constants (Cantera)

- **Problem**: constant-pressure adiabatic homogeneous ignition of H₂/O₂ (/N₂). Uncertain multiplicative factors on
  the Arrhenius pre-exponentials (log-uniform) and possibly activation energies. QoI: log ignition delay at several
  initial temperatures / equivalence ratios (vector output, m ≈ 5–10).
- **Sources**: Huan & Marzouk, J. Comput. Phys. 232 (2013) 288–317, DOI 10.1016/j.jcp.2012.08.013. They build polynomial-chaos
  surrogates of exactly this model with **dimension-adaptive sparse quadrature (Gerstner–Griebel) on Clenshaw–Curtis
  rules**, using a 19-reaction H₂–O₂ mechanism (Yetter–Dryer–Rabitz), Cantera 1.7 + CVODE, and ignition delay = time
  of peak heat release (summary). Reagan, Najm et al. (Combust. Theory Model. 2004; Int. J. Chem. Kinet. 37 (2005) 368–382):
  PC UQ of H₂–O₂ ignition. Najm's review: a reduced ignition model with 8 uncertain pre-exponentials + 5 enthalpies
  needs ≈20 000 LHS-MC runs.
- **d**: 8–19 (one factor per reaction), optionally more (activation energies). The importance is strongly anisotropic:
  a few chain-branching reactions dominate *(domain knowledge, est.)*, which shows refinement well.
- **Cost** *(est.)*: 5–50 ms per ignition for a ~10-species mechanism with CVODES (stiff), times m conditions per
  evaluation if each output is a separate reactor run.
- **Software**: Cantera (BSD-3, C++ and Python APIs). In C++, use one `Solution` / reactor network per thread (thread-local);
  no GIL.
- **Reference**: none published for an own setup. Use self-convergence and MC. Huan & Marzouk's setup could be
  replicated partly (only 2 parameters inferred there).
- **Features**: vector outputs (several conditions), refinement (anisotropy), caching, surrogate (sensitivity /
  distribution of ignition delay), quadrature (moments).
- **Risks**: the cost is at the low end of K2 (borderline expensive). The integration tolerances of the ODE solver add
  noise that limits attainable accuracy (set them tight). Cantera's own threading is unclear. Mechanism choice and
  uncertainty factors must be justified from the literature (one more reading step).
- **Fit**: good. A different field (combustion), a direct precedent with Gerstner–Griebel refinement, and realistic
  anisotropy. A medium-cost alternative to A1.

### A7 — CO₂ storage benchmark (Köppel et al.)

- **Source**: Köppel et al., "Comparison of data-driven uncertainty quantification methods for a carbon dioxide storage
  benchmark scenario", Comput. Geosci. 23 (2019) 339–354, DOI 10.1007/s10596-018-9785-x, arXiv:1802.03064 (with
  Franzelin and Pflüger; spatially adaptive sparse grids via SG++ *(pub., summary)*).
- **Facts**: d = 3 (injection rate, relative-permeability exponent, porosity), output = CO₂ saturation at 250 cells
  after 100 days (mean and std), reference = MC with 10⁴ samples, executables and data provided (Zenodo
  10.5281/zenodo.933827, summary). The solver is a central-upwind FV scheme with RK2.
- **Feasibility**: easy to wrap if the executables still run, and a nice m = 250 vector output. But d = 3 shows no CT
  advantage, and the published comparison is against *spatially adaptive* SG++ (other module).
- **Fit**: strong community link, weak in dimension. Possibly a cross-check against old SG++ results, not the headline.

### A8 — Bayesian inverse problem: posterior moments by sparse quadrature

- **Source**: Schillings & Schwab, "Sparse, adaptive Smolyak quadratures for Bayesian inverse problems", Inverse
  Problems 2013 (ETH SAM report 2012-37). Posterior expectations = ratio of two prior integrals, computed by
  adaptive Smolyak quadrature. The authors report convergence matching best N-term rates (conference abstract).
- **Feasibility**: a `VectorSourceFunc` with outputs (Z-integrand, QoI · Z-integrand) and the gain indicator with a
  suitable output norm. This fits well (an example of vector outputs). Forward model: A2's solver or UM-Bridge
  inference benchmarks (Poisson, p-Poisson; not read in detail).
- **Risks**: with informative data the posterior concentrates, and the integrand becomes peaky and badly resolved
  by global polynomials on the prior box *(reasoning)*. The setup choices (noise level, data) strongly affect the result.
- **Fit**: an attractive extension of A2, not a standalone first example.

### A9 — preCICE: UQ of a partitioned coupled simulation

- **Facts** (preCICE website): the elastic-tube-1d tutorial (1D unsteady incompressible flow in a flexible tube: E = 10 000,
  inlet 10 + 3 sin(10πt), N = 100 cells) has C++, Python and Rust toy solvers, and "running the simulation takes just
  1–2 minutes". Partitioned heat conduction (FEniCS / FEniCSx / Nutils / OpenFOAM / G+Smo) has a manufactured solution.
  The site has **no UQ documentation and no UM-Bridge / EasyVVUQ integration**. The tooling page only lists parameter-study
  helpers (`prepesthel`, `ajaust/parameter-study-precice`). Reference paper: Chourdakis et al., preCICE v2, Open Res.
  Europe 2:51 (2022), DOI 10.12688/openreseurope.14445.2.
- **Feasibility (reasoning)**: f = a script that writes a config with the parameter values, launches both participants
  (two processes), waits, and parses a watch-point output (pressure / diameter at x = 5, possibly time-averaged → vector).
  It is callable from C++ (`posix_spawn` / `std::system`) or Python (`subprocess` releases the GIL while waiting).
  Concurrent runs need separate run directories and socket exchange directories. d is naturally small (E, ρ, inlet
  amplitude / frequency, κ, τ: 3–6).
- **Cost**: 1–2 min per run (2 processes) → 16 cores ≈ 8 runs in parallel → ~250–500 runs per hour *(est.)*.
- **Risks**: orchestration effort and robustness (failed coupling runs → NaN, retries), low d, no reference values,
  time-dependent outputs (an oscillating response may be non-smooth in frequency-type parameters).
- **Fit**: high community relevance (Stuttgart, US3) and novelty (UQ of preCICE cases is undocumented), but weak on
  K3 / K5 / K6. Better as a "future work / outlook" mention or a second, small demonstration.

### A10 — Battery DFN model (PyBaMM)

- **Source**: Zonta et al. 2025, "Time-dependent global sensitivity analysis of the Doyle-Fuller-Newman model",
  arXiv:2502.17275: time-dependent GSA of **24 DFN parameters** under a drive cycle with sparse PCE. That PyBaMM was used
  is likely (cites the PyBaMM manual) but not confirmed. Runtime was not read.
- **Feasibility**: PyBaMM is Python only. 16 module threads serialize on the GIL unless PyBaMM's solver releases it
  (unknown). A process pool behind a C++ `SourceFunc` (or multiprocessing in Python) would avoid that. Solver failures
  at parameter extremes → NaN (the cache does not store NaN; refinement throws on NaN indicator values).
- **Fit**: attractive d and an application-oriented field, but Python / GIL and robustness risks. No reference.

### B — Classical combination technique for PDEs: what the API lacks

- **The gap**: a `SourceFunc` receives only the point x. In the classical CT the value at a node depends on the TG
  ℓ (u_ℓ(x) ≠ u_ℓ'(x) at a shared node), and the cache keys on points only. The module therefore cannot combine PDE
  solutions today. A user can still take the CT bookkeeping from it: MI set / closure, coefficients `getCoefficients()`,
  TG views with domain nodes (`getDomainTensorGrid(i)`), and dimension-adaptive MI-set growth with a custom C++
  indicator whose value is |Δ_ℓ QoI| of solves (allowed: values depend only on the MI and its backward box). They
  then do the combination Σ c_ℓ I_ℓ u_ℓ by hand.
- **Smallest feature that closes it** (follow-up, not designed here): a *level-aware source function* f(ℓ, x)
  (or a per-TG batch callback "solve TG ℓ, return all node values") with cache keys (ℓ, x). Then
  `interpolateLinear(f, x, sg)` = Σ c_ℓ I_ℓ[u_ℓ](x) is exactly the classical CT, and `quadrature` gives the CT of a
  linear functional. The operators already parallelize over TGs (one solve per thread).

#### B1 — Classical CT for a d-dimensional PDE

- **Sources**: Griebel, Schneider, Zenger, "A combination technique for the solution of sparse grid problems", in
  *Iterative Methods in Linear Algebra* (Beauwens, de Groen eds.), Elsevier / North-Holland 1992, 263–281 (the paper that introduced the CT).
  Comparable frameworks: DisCoTec (Pollinger, Hurler, Van Craen, Obersteiner, Pflüger, JOSS 10(106) 7018 (2025), DOI
  10.21105/joss.07018: MPI, black-box time-stepping solvers, GENE / SeLaLib, 4–6D, up to 524 288 cores) and sparseSpACE
  (Obersteiner; Python; README: integration, interpolation, UQ, density estimation, regression, "PDE calculations").
- **Example**: Poisson / heat equation in d = 2…6 on [0,1]^d with a manufactured solution. Each TG = an anisotropic FD grid
  (equidistant nodes, boundary offset 0). Combine with `interpolateLinear`.
- **Fit**: most "CT-like" and Stuttgart-relevant (DisCoTec), but impossible without the feature. Each TG solve is cheap
  unless d ≥ 4. The paper would then be about a new feature, not the rework.

#### B2 — CT for multi-asset Black–Scholes

- **Sources**: Reisinger & Wittum, "Efficient hierarchical approximation of high-dimensional option pricing problems",
  SIAM J. Sci. Comput. 29(1) (2007) (PCA-based asymptotic expansion into low-dimensional PDEs; whether it uses the CT
  itself was not confirmed); Leentvaar & Oosterlee 2008 (CT for basket options; not read).
- **Fit**: same API gap as B1, plus payoff kinks. Low priority.

#### B3 — Multi-index stochastic collocation (MISC)

- **Source**: Haji-Ali, Nobile, Tamellini, Tempone, "Multi-index stochastic collocation for random PDEs", CMAME 306
  (2016) 95–122, DOI 10.1016/j.cma.2016.03.029. Convergence: FoCM 16(6) (2016) 1555–1605, DOI 10.1007/s10208-016-9327-7.
- **Idea**: the CT over (mesh levels, parameter levels). Each MI = (mesh resolution α, collocation level β); the
  estimator Σ c_(α,β) Q_β[QoI(u_α)].
- **Feasibility (reasoning)**: possible **with today's API, as a hack**: add one CT dimension per mesh direction whose
  node family has a single node per level, *placed at a level-specific coordinate* (custom C++ `NodeFamily` + constant
  count `Lvl2GPCntFunc` = 1, per-dimension families exist). f decodes the mesh level from that coordinate, and quadrature
  over the 1-point dimensions has weight 1 on [0,1]. The quadrature-gain refinement then selects mesh and parameter levels
  jointly, as MISC does. *(Estimate: needs a practical test. A non-nested custom family excludes the DSG, and the cache keys
  stay correct because the coordinate encodes the level.)* The level-aware source function would make this clean.
- **Fit**: scientifically the most interesting B-type use and a strong refinement showcase, but a research project of
  its own.

### C1 — Feynman–Kac path integral (Gerstner & Griebel 2003, §5.2)

- **Source**: Gerstner & Griebel, "Dimension-adaptive tensor-product quadrature", Computing 71 (2003) 65–87, DOI
  10.1007/s00607-003-0015-5. This is the algorithm that `SparseGrid::refine` implements.
- **Problem** (read from the paper): u_t = ½ u_xx + v(x,t) u, u(x,0) = 1/(x²+1), with
  v = 1/(t+1) + 1/(x²+1) − 4x²/(x²+1)². The exact solution is u = (t+1)/(x²+1). u(x,t) = E[f(ξ(t)) exp(∫ v)] with a
  Wiener path discretized in d = 32 steps by random walk or **Brownian bridge** (t = 0.02, x = 0). Fig. 8: with the
  Brownian bridge the dimension-adaptive method reaches errors ≈ 10⁻⁷…10⁻⁸ with ~10⁵ evaluations, while the conventional SG and
  random-walk variants need ~10⁸ for ~10⁻⁶ (read off the log–log plot, approximate). The maximum level per dimension
  decays with the dimension index.
- **Feasibility**: a few lines. Gaussian increments via the inverse normal CDF on (0,1)^32 (no boundary points: a large
  boundary offset). Patterson rules there; CC / Fejér here, so the counts differ but the trend should match *(est.)*.
- **Cost**: µs (fails K2). It shows refinement (random walk vs. Brownian bridge: isotropic vs. strongly anisotropic) and
  "a PDE solved by quadrature", with a closed form.
- **Fit**: an ideal *second*, cheap example: it reproduces the original dimension-adaptive paper with the new module.

### C2 — Finance: CMO, Asian / basket options

- **Sources**: GG 2003 §5.3 (CMO, d = 256, QMC reference, Brownian bridge; Caflisch–Morokoff–Owen 1997); Holtz,
  *Sparse Grid Quadrature in High Dimensions with Applications in Finance and Insurance*, LNCSE 77, Springer 2011,
  DOI 10.1007/978-3-642-16004-2; Gerstner's habilitation (Asian / path-dependent options). Holtz reports SG methods
  faster and more accurate than (Q)MC "even at hundreds of dimensions" (blurb).
- **Fit**: cheap per evaluation, and option payoffs have kinks (need smoothing / conditioning). High d is good
  for refinement, but K2 fails. Mention, don't build.

### C3 — Genz functions (UM-Bridge propagation benchmark)

- Closed form, any d, standard in every SG framework (the existing combigrid tests / benchmarks already use Genz-type
  functions). It is useful only to calibrate a framework comparison over the same UM-Bridge protocol, not as an application.
