---
name: perf-work
description: Standard procedure of a work session of the combigrid development phase (SG++; optimizations, refactorings / clean-ups, features, explorations, re-profilings): exactly one work package (WP) from combigrid/perf/PLAN.md, with pinning tests, before/after snapshots, reference check, A/B benchmarks at all levels and a fixed-format summary. Use when a prompt asks to carry out a combigrid work package (development phase, formerly optimization phase) or refers to the perf-work procedure.
---

# Work session procedure (combigrid development phase)

**Phase scope** (owner 2026-12-10): WPs are optimizations, refactorings / clean-ups, features, explorations or
re-profilings. Performance is measured on every code change and should not regress significantly without the
owner's consent. Only optimization WPs need a gain. The prompt states the WP's **type**; its success criterion:

| Type | Success = |
|---|---|
| optimization | a gain beyond noise on the relevant cases (otherwise `NO-GAIN`) |
| refactoring / clean-up | the WP's goal (simpler / less / clearer code, the listed points) with no significant performance regression |
| feature | the feature works and is tested (own benchmarks where useful); existing code without significant regression |
| exploration | a decision basis: findings, options with numbers, recommendation (no library change unless the prompt says so) |
| re-profiling | the RP content of the prompt (profiles, cumulative A/B, re-ranking proposal; no source change) |

Do not hunt for speedups in a non-optimization WP; report opportunities as follow-ups.

You carry out **exactly one work package** given in the prompt of the master session. The owner
reviews and commits afterwards; the master plans the next step from your summary alone. Command
reference and methodology: `combigrid/perf/README.md` (read it first). `perf.py` below means
`python3 combigrid/perf/scripts/perf.py` (run from the repo root; the path contains spaces).
`NN` is the WP number from the prompt.

## Rules

1. **Scope**: one coherent change, the one in the prompt. Ideas beyond it go into the
   summary ("Follow-ups"), not into the code.
2. **No commits**, no pushes, no branch switches. Leave the result in the working tree.
3. **Protected files** (baseline, reference, tolerances, `perf.py`, `perf_e2e.cpp`,
   `perf_reference.cpp`, `perf_harness.hpp`, `perf_problems.hpp`, pre-existing benchmarks) are
   never changed. A hook blocks edits; `perf.py verify` must pass at start and end.
4. **Functional or interface changes** (public API or observable behavior, results beyond a
   refcheck WARN, new dependencies, compiler flags, build configuration) are not made on your
   own. If the WP turns out to need one: stop before implementing it, finish with status
   `BLOCKED` and describe the options with their expected gain — unless the prompt quotes the
   owner's decision for it, or the WP is a feature WP whose prompt says the decisions are made
   **in the session**: then present the options (pros / cons with numbers, recommendation) to the
   owner, wait for the decision and record it in the summary. Internal helpers in
   `*_operator` / `tools` / `misc` namespaces may change; keep the Python bindings
   (`combigrid/build/pysgpp/`) working: if a header in the umbrella header changes, rebuild with
   `SG_PYTHON=1` and run the Python checks (CLAUDE.md §7), and say so in the summary.
5. **Tests first**: tests that pin the current behavior of the code you change are written (or
   identified) and **pass on the unchanged code** before you change it. New code gets new tests.
6. **Evidence at every level**: L1 micro-benchmark at the changed spot, L2 phase (`operator`
   or `generation` metric) and L3 end-to-end (`total`, 16 threads) for all e2e cases that
   exercise the changed code. Acceptance is decided by the owner, never by you. `ab e2e` also
   reports the peak memory (max RSS) per case: report it alongside the runtime.
7. **Honest reporting**: speedups inside the CI noise band are "within noise". Even minimal gains
   may be proposed, but say that they are minimal and weigh them against the costs (API,
   functionality, maintainability, readability).
8. **Failed variants** you try and drop are reverted by you and recorded in the summary (what,
   numbers, why). The final state you leave is your best variant (or nothing, see step 7).
9. **One measurement at a time** on an idle machine: no builds or other heavy commands while
   `perf.py run/ab/profile` runs. If `envcheck` fails, fix or wait; `--no-envcheck` only for
   exploratory numbers that do not go into the summary. A report with a foreign-CPU-load WARN
   (another process was busy during the measurement) is repeated, not used.
10. Code style per CLAUDE.md (banner, includes, Doxygen, naming, one type per file, methods
    ≤ 30 lines). Efficiency matters: no allocations on hot paths, measure claims, prefer generic
    designs over special-case dispatch (see the user memories, if available).
11. **Environment**: Python other than `perf.py` runs with the repo's `.venv/bin/python` (NumPy,
    SciPy, SymPy; the system Python has none). Sanitizer / heap-profiler runs and anything that
    may need several GB run under `systemd-run --user --scope -q -p MemoryMax=8G` (12 GB laptop).
    Documentation affected by the change (CLAUDE.md, `combigrid/claude/*.md`, Doxygen) is
    updated by the session; list it under "Change".

## Steps

**0. Orient** (keep it short)
- Read the prompt, `combigrid/perf/README.md`, the code at the WP location, and the "Do not
  retry" entries quoted in the prompt.
- `git status --short`: tracked files must be unmodified (the owner commits after every session);
  untracked files outside `combigrid/` (e.g. the owner's `compile*.sh`) belong to the owner —
  leave them alone. Anything else: ask the user before you start.
- `perf.py verify`, `perf.py envcheck` and `perf.py calibrate` (records whether the machine runs
  the baseline binaries like at baseline time; put the ratios into the summary). If the snapshot
  `baseline` is missing (`combigrid/perf/.work/snapshots/baseline`), build it first:
  `perf.py snapshot baseline --commit $(git log --diff-filter=A --format=%h -- combigrid/perf/baseline/e2e_t16.jsonl)`.

**1. Pin the behavior** (before changing source code)
- Identify existing tests covering the code; add or extend Boost tests in `combigrid/tests/`
  (mirror the src layout; CLAUDE.md §4) so that the results/structure of the code you change are
  pinned, including edge cases (d = 1, boundary offsets 0/1, non-unit domains, empty/size-1
  grids where applicable).
- `perf.py build debug` then `perf.py test --repeat 3` on the **unchanged** source: must pass.
  Record which tests pin the behavior. No test is known to be flaky (since WP-35): any failure is
  real (replay a clock seed: README Pitfalls). The tests pin golden values with tolerances, not bit
  patterns: show "bitwise unchanged" by the snapshot `perf_reference` diff (README Pitfalls).

**2. Micro-benchmark at the spot**
- Use an existing `micro/...` case or add one to `perf_micro.cpp` (README: "Adding a
  micro-benchmark"). It must compile against the unchanged code.
- The micro suite has 305 cases (WP-40), most of them feature benchmarks (129 `micro/cache/`,
  130 vector-valued `*_vec` / `*_scalar_x_m`): **always run micro with `--filter`** (README:
  "Micro suite composition").

**3. "Before" snapshot**
- `perf.py build normal`, `perf.py test`, `perf.py snapshot WP-NN-before`.
- `perf.py refcheck --snapshot WP-NN-before` must be OK (otherwise the environment is broken:
  stop and report).
- Optional: `perf.py profile <case> --snapshot WP-NN-before` to confirm the hot spot.

**4. Implement**
- Iterate in the debug build (asserts on): `perf.py build debug`, `perf.py test`. For quick
  performance checks of variants: `perf.py build normal` + `perf.py run micro --filter ...`.
- Drop and revert variants that do not meet the WP's success criterion (or cost more than they give;
  record them for the summary).

**5. Verify**
- Debug: `perf.py build debug`, `perf.py test --repeat 3`.
- ASan (if memory handling, indexing or lifetimes changed): `perf.py build asan`, `perf.py test`
  (memory-capped, rule 11). Concurrency of the cache changed: TSan via
  `combigrid/perf/results/WP-28/tsan.sh` (README: "Profiling and tools").
- Configuration-dependent code (optional libraries, `SGPP_COMBIGRID_DISABLE_*`): build and test
  the fallbacks too (CLAUDE.md §6).
- Normal: `perf.py build normal`, `perf.py test --repeat 3`,
  `perf.py refcheck --save combigrid/perf/results/WP-NN/refcheck.txt`.
  FAIL → fix (or BLOCKED if inherent); WARN/INFO → keep only if justified, state it.

**6. Measure**
- `perf.py snapshot WP-NN-after`.
- Let the machine settle after the last build; micro before e2e (README: "A/B methodology").
- L1: `perf.py ab micro WP-NN-before WP-NN-after --filter '<spot cases>' --save combigrid/perf/results/WP-NN --name micro`
- L2+L3: `perf.py ab e2e WP-NN-before WP-NN-after --filter '<relevant cases>' --save combigrid/perf/results/WP-NN --name e2e`
  (relevant = every case that runs the changed code; the prompt names them; if in doubt, the
  full suite, ≈ 18–23 min). If CIs are too wide to decide, repeat with `--rounds 8` (more
  processes help; more samples per process do not). The e2e suite uses plain `SourceFunc`
  only: feature changes (vector values, caching) are judged by their own micro cases plus an
  e2e A/B that must stay neutral. Small shifts (±3–4 %) of untouched hot loops are code
  placement (README: "Pitfalls"): check before attributing them.
- Optional: `perf.py profile` of the main case after the change ("profile shift").

**7. Assess** (by the WP's type, table above)
- Gain vs. cost: absolute time saved (sum line), high-d cases first; API/functionality impact;
  maintainability/readability.
- Memory: peak-RSS change from the `ab e2e` report (geomean B/A, `MEM+`/`MEM-` cases) is weighed
  in the decision; runtime stays the ranking metric, a memory reduction is a valid secondary gain.
- Optimization WPs: if no variant gains beyond noise on any relevant case: status `NO-GAIN`, recommend
  reject, but leave the final variant in the tree for the owner's review (the owner runs `perf.py reject`).
- Other types: judge the WP's goal; performance must show no significant regression. A significant regression
  → state it with numbers and its cause, status `PROPOSED` with "owner decision needed" (or remove it if possible).

**8. Summary** — `combigrid/perf/summaries/WP-NN-<slug>.md`, filled in from
`combigrid/perf/summaries/TEMPLATE.md` (fixed headings, ≤ ~80 lines, numbers from the saved
reports). Then `perf.py verify`, `git status --short`, and end with a short message to the user:
status, recommendation, headline numbers, summary path.

## Status values

- `PROPOSED`: the change works, evidence complete, awaiting the owner's decision.
- `NO-GAIN` (optimization WPs only): implemented and measured, no gain beyond noise; recommendation: reject.
- `BLOCKED`: needs a decision (functional/interface/flag change) or is not feasible; nothing
  half-done remains in the tree except tests/benchmarks that are useful on their own (list them).
- `ABORTED`: environment/tooling problem; describe it.
