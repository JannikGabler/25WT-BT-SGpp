# WP-95 — owner decisions (in-session, 2026-12-14)

Details, numbers and alternatives: `proposal.md` (§1–8 proposal, §9 addenda).

| # | Decision |
|---|---|
| D1 | `NodeStorage` retention: per-run reset. Harness hook `Suite::setBeforePipelineRun`; `perf_e2e` sets it to `getGlobalNodeStorage().clear()`, outside the timed region. |
| D2 | Refinement case set: the recommended 9 cases R1–R3, E1–E5, V1. |
| D3 | Metrics: `PipelineRun::record`; phases `setup` / `generation` / `refine`; recorded `indicator` / `engine` / `update`. `perf.py ab` default metrics `total,operator,generation,refine,update`. |
| D4 | Grouping: two sum lines, `refine/` (cheap) and `refine/ expensive` (c1us / c100us); cached cases ranked; not part of the suite's sum line. |
| D5 | Reference cases at reduced budgets (refined set with coefficients in `ints`). |
| D6 | Noise entries from an 8-round A/A for `baseline/noise_e2e.json` (separate patch). |
| D7 | `perf.py` shows `OMP_WAIT_POLICY` in the report's environment line; passive-policy cross-check for refinement differences below ≈ 2 %. |
| D8 | Low d with deep levels: L1 `cc-cont/b0/d2 … n16M` and L2 `cc-cont/b1/d5 … n16M` added (Genz `cont` in `perf_problems.hpp`, reference case at d2). |
| D9 | No boundary nodes: N1 `cc-gauss/bnone/d100 … n1M` added (+ reference case). No extra node families, no b2, no other integrand families. |

Final set: 12 e2e cases (`refine/` 6, `refine/ expensive` 6) and 9 reference cases.

Patches:
- `refinement-cases.patch` (applied by the owner, rehashed);
- `noise-refine.patch` (`baseline/noise_e2e.json`: +12 entries; applied by the owner, rehashed).
