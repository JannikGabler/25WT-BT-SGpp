# WP-131 — Sources consulted

Read on 2026-12-17 via web search / web fetch. "Read" = page or abstract read. "Summary" = only an automated
summary of a long page was available (numbers from it are marked *(pub., summary)* in the reports). "Not read" =
unreachable; listed so it is not mistaken for a checked source. No papers were downloaded into the repo.

## Repository (context)

- `combigrid/claude/bachelor-thesis/06-application.md`, `README.md`: thesis §6 examples (baseline to exceed).
- `CLAUDE.md`, `combigrid/claude/module-reference.md` (key classes, known limitations): module features and gaps.
- `combigrid/examples/python/gauss_func_dimension_adaptive_quadrature.py`: the current refinement example (setup pattern).
- `combigrid/src/sgpp/combigrid/type_defs.hpp` (`Lvl2GPCntFunc` = function pointer) and
  `functions/level_to_grid_point_count_functions/`: whether custom level-to-count functions are possible (S1).

## UM-Bridge

- https://um-bridge-benchmarks.readthedocs.io/en/docs/ (read): benchmark index, models, clients table (C++, Python,
  SGMK, MUQ, QMCPy, …; no SG++).
- https://um-bridge-benchmarks.readthedocs.io/en/docs/models/fenics-cookies-problem.html (read): cookies PDE, 8 inputs,
  QoI, FEniCS config (N = 400, Fidelity 4), Docker image, cited papers.
- https://um-bridge-benchmarks.readthedocs.io/en/docs/forward-benchmarks/cookies-problem-propagation.html and
  https://github.com/UM-Bridge/benchmarks/tree/main/benchmarks/cookies-problem-propagation (read): U[−0.99, −0.2]⁸,
  the E[Ψ] reference table (SGMK CC Smolyak w = 0…5).
- …/models/muq-beam.html, l2-sea.html, exahype-tsunami.html, gs2.html, dune-composites.html (read): dimensions, outputs, solvers.
- …/forward-benchmarks/l2-sea-propagation.html, muq-beam-propagation.html (read): propagation setups, no reference numbers.
- …/umbridge/clients.html (read): C++ header-only client `umbridge.h`, SGMK client.
- Seelinger et al., "Democratizing Uncertainty Quantification", arXiv:2402.13768 (abstract read, HTML first part read, rest
  summary): benchmark library, client table, L2-Sea ≈30–35 s / eval, composite ≈57 min, tsunami 1–15 min (summary).
- https://um-bridge-benchmarks.readthedocs.io/en/docs/models/cookies-problem.html: 404 (not read).

## Sparse-grid UQ literature

- Piazzola & Tamellini, "The Sparse Grids Matlab Kit …", arXiv:2203.09314 v3 (read up to §4.3): CT-based SGMK,
  a-priori / adaptive grids, parallel evaluation via the Parallel Toolbox, evaluation recycling 30–50 %, UM-Bridge in 3 lines.
  No PDE example in the verbatim part; the journal is not given on arXiv.
- Nobile, Tempone, Webster, "An anisotropic sparse grid stochastic collocation method for PDEs with random input data",
  SINUM 46(5) 2411–2442 (2008); MOX report 04/2007 (search result: abstract-level facts only).
- Bäck, Nobile, Tamellini, Tempone, "Stochastic spectral Galerkin and collocation methods for PDEs with random
  coefficients: a numerical comparison", LNCSE 76 (2011) 43–62, DOI 10.1007/978-3-642-15337-2_3 (search result: test cases
  with 8 and 4 random variables). The origin of the cookies problem.
- Haji-Ali, Nobile, Tamellini, Tempone, "Multi-index stochastic collocation for random PDEs", CMAME 306 (2016) 95–122,
  DOI 10.1016/j.cma.2016.03.029; FoCM 16(6) (2016) 1555–1605, DOI 10.1007/s10208-016-9327-7 (search result: abstract-level).
- Schillings & Schwab, "Sparse, adaptive Smolyak quadratures for Bayesian inverse problems", Inverse Problems 2013;
  ETH SAM report 2012-37 (search result: abstract-level).
- Farcaş, Görler, Bungartz, Jenko, Neckel, "Sensitivity-driven adaptive sparse stochastic approximations in plasma
  microinstability analysis", J. Comput. Phys., arXiv:1812.00080 (abstract read, body partly summary): GENE, d = 3/8/12,
  5–90 min per run, 546 vs. 2 283 evaluations, 13.3× fewer.
- Farcaş et al., "A general framework for quantifying uncertainty at scale", Commun. Eng. 2022, DOI
  10.1038/s44172-022-00045-0: **not read** (authentication redirect); only a search snippet (8 inputs, fusion turbulent
  transport).
- Köppel et al., "Comparison of data-driven uncertainty quantification methods for a carbon dioxide storage benchmark
  scenario", Comput. Geosci. 23 (2019) 339–354, DOI 10.1007/s10596-018-9785-x, arXiv:1802.03064 (read first part, rest
  summary): M = 3, 250-cell saturation output, MC 10⁴ reference, data / executables provided; SG++ (summary).
- Rehme, "B-splines on sparse grids for uncertainty quantification", PhD thesis, Univ. Stuttgart 2021
  (elib.uni-stuttgart.de, search result only): chapters on CO₂ storage, a DC engine, tsunami.
- Rehme, Franzelin, Pflüger, RESS 209 (2021) 107430: cited in thesis §6.3, not re-read.

## Dimension-adaptive quadrature, finance, CT for PDEs

- Gerstner & Griebel, "Dimension-adaptive tensor-product quadrature", Computing 71 (2003) 65–87, DOI
  10.1007/s00607-003-0015-5; PDF https://ins.uni-bonn.de/media/public/publication-media/dimadapt.pdf (pp. 12–20
  read): §5.1 2D tests, §5.2 Feynman–Kac path integral d = 32 with closed form, §5.3 CMO d = 256, Figs. 8–9.
- Holtz, *Sparse Grid Quadrature in High Dimensions with Applications in Finance and Insurance*, LNCSE 77, Springer 2011,
  DOI 10.1007/978-3-642-16004-2 (search result: scope, chapters).
- Gerstner, habilitation (ins.uni-bonn.de, search result only): Asian / path-dependent options.
- Griebel & Holtz 2008 (dimension-wise integration in finance; search result only).
- Griebel, Schneider, Zenger, "A combination technique for the solution of sparse grid problems", Iterative Methods in
  Linear Algebra, Elsevier 1992, 263–281 (bibliographic records only; full text not read).
- Reisinger & Wittum, "Efficient hierarchical approximation of high-dimensional option pricing problems", SIAM J. Sci.
  Comput. 29(1) 2007 (search result: PCA / asymptotic expansion; CT use not confirmed).
- Leentvaar & Oosterlee 2008 (CT for basket options): title only, not read.
- DisCoTec: Pollinger, Hurler, Van Craen, Obersteiner, Pflüger, JOSS 10(106) 7018 (2025), DOI 10.21105/joss.07018 (landing page)
  and https://github.com/SGpp/DisCoTec (README read): black-box time-stepping solvers, GENE / SeLaLib, 4–6D, 524 288 cores.
- sparseSpACE: https://github.com/obersteiner/sparseSpACE (README read): spatially adaptive CT, integration, interpolation,
  UQ (chaospy), "PDE calculations". Obersteiner & Bungartz SISC 2021: not read.

## Chemical kinetics

- Huan & Marzouk, "Simulation-based optimal Bayesian experimental design for nonlinear systems", J. Comput. Phys. 232
  (2013) 288–317, DOI 10.1016/j.jcp.2012.08.013, arXiv:1108.4146 (abstract + intro read; §6 summary): dimension-adaptive
  sparse quadrature (Gerstner–Griebel) with CC rules on H₂–O₂ autoignition, 19-reaction mechanism, Cantera 1.7 + CVODE.
- Reagan, Najm, Pébay, Knio, Ghanem, Int. J. Chem. Kinet. 37 (2005) 368–382, and Reagan et al., Combust. Theory Model.
  2004 (search results: abstract-level): PC UQ of H₂–O₂ ignition.
- Najm et al., review of UQ in reacting flows (core.ac.uk/download/71305254.pdf; search snippet): 8 pre-exponentials + 5
  enthalpies, ≈20 000 LHS runs.
- core.ac.uk/download/4424008.pdf (thesis on dimension-adaptive quadrature for kinetics): 403, **not read**.

## Batteries

- Zonta et al., "Time-dependent global sensitivity analysis of the Doyle-Fuller-Newman model", arXiv:2502.17275 (search
  result only): 24 DFN parameters, sparse PCE; PyBaMM likely, not confirmed.

## preCICE

- https://precice.org/tutorials/overview/ (read): tutorial list, solvers and languages.
- https://precice.org/tutorials/elastic-tube-1d/ (read): physics, parameters, C++ / Python / Rust solvers, "1–2 minutes".
- https://precice.org/tutorials/partitioned-heat-conduction/, …/oscillator/, …/perpendicular-flap/ (read).
- https://precice.org/docs/tooling/overview/ (read): `prepesthel`, `ajaust/parameter-study-precice`; no UQ tooling.
- https://precice.org/community/projects/, https://precice.org/docs/fundamentals/literature-guide/ (read): no UQ /
  UM-Bridge / EasyVVUQ mention.
- Chourdakis et al., "preCICE v2: A sustainable and user-friendly coupling library", Open Res. Europe 2:51 (2022), DOI
  10.12688/openreseurope.14445.2 (from the literature guide).
