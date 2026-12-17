# WP-128 — resume plan (session paused 2026-12-17)

**Completed 2026-12-17**: all "Remaining" items done; summary written (`combigrid/perf/summaries/WP-128-parallelism-thresholds.md`).

Work session of WP-128 (review of all parallelism thresholds; type exploration + implementation with in-session
owner decisions). Paused by the owner during the repeated final full-suite A/B. Exploration, owner interview,
implementation, tests and checks are **complete**; only the final measurements and the write-up remain. Follow the
skill `perf-work` from step 6 (remaining items below). Do not reopen decisions; they are final (`decisions.md`).

## State of the working tree (final code; do not change source unless a check fails)
- Owner decisions D1–D7 + D4b (`decisions.md`), implemented:
  - D1: `tools/dimension_adaptive_refinement/batch_loop.hpp`: `forEachInBatch` always opens one parallel region (no
    gate, no `if`, no serial path, `context` parameter removed); `batch_loop.cpp` deleted (`git rm`); constant
    `dim_adapt_ref::MIN_BATCH_POINTS_FOR_CONCURRENCY` removed; callers in `dim_adapt_ref_quad_gain_indicator.cpp`,
    `tests/dimension_adaptive_refinement/dim_adapt_ref_test_tools.hpp`, `benchmarks/perf/perf_dimension_adaptive_refinement.cpp`
    (load probe records every batch) updated.
  - D2: `complete_sparse_grid_generation.cpp` `populateMIVec`: no `num_threads(nPartitions)` (full team; a smaller
    team makes libgomp end and later recreate pool threads, ≈ +1 ms at 16 t), wrapped in `ParallelExceptionCapture`.
  - D3: `constants.hpp`: `MIN_TG_FOR_CONCURRENCY` 10000 → 1000, `MIN_MIS_FOR_CONCURRENCY` 1000 → 256,
    `DWC_MIN_MI_FOR_CONCURRENCY` 10000 → 256 (3 constants kept).
  - D4b: `node_storage::MIN_NODES_FOR_CONCURRENCY` 16384 → 4096; `node_storage.{hpp,cpp}` = HEAD (original allocation
    by the filling threads). Gate 0 (first D4 answer) was measured worse in two variants, see `decisions.md`.
  - D5: DSG global interpolation without gate: serial path, `runInParallel`, `global_interpolation::DSG_PARALLEL_MIN_GRID_POINTS`
    and `DSGGlobalInterpIndex::nGridPoints` removed; `evaluateInterpolant` lost its `parallel` parameter.
  - D6: DSG lin. interpolation gate 640 kept (measurement comment added). D7: WP-86 / WP-97 to be closed (master).
  - Every changed constant has a self-contained measurement comment; `constants.hpp` header: gate policy + team rule.
  - Docs: `CLAUDE.md` §6 (OpenMP: never shrink the team; gate policy; `forEachInBatch` wording),
    `combigrid/claude/module-reference.md` (6 places).
  - Tests: `deltas_sparse_grid_global_interpolation_test.cpp` (`Small_Grids_Are_Thread_Count_Independent` replaces
    `Serial_Path_Equals_Parallel_Path`; `nGridPoints` check removed), `mi_downwards_closure_construction_test.cpp`
    (both sides of the gate), `node_storage_test.cpp` (`Batches_Below_And_Above_The_Parallel_Threshold`; the gate
    check in `Error_In_The_Parallel_Generation` kept).
- **Index**: someone staged an intermediate snapshot of this session's files mid-session (incl. the binary
  `results/WP-128/tools/gate_sweep`, a build artifact; and older versions of node-storage tests / docs). Do not
  touch the index; tell the owner (the working tree is authoritative; `git diff` vs. `git diff --cached` differ).
- In-tree build = **normal** build of the final state (= snapshot `WP-128-after`, re-taken with `--force` for the
  final state). Snapshots: `WP-128-before` (HEAD 5159411b1), `WP-128-after` (final), measurement-only:
  `WP-128-sweep` (env-overridable gates, `SGPP_GATE_*`), `WP-128-v1-nodegate`, `WP-128-v2-serialalloc` (D4 variants).
- `PLAN.md` / `STATUS.md` / `HISTORY.md` are staged by the master: not part of this WP, leave them.
- A concurrent research session (WP-131) may run: it only reads / searches; still check the foreign-CPU-load line
  of every report (> 2 % → repeat, rule 9).

## Done (results in this directory)
- verify OK, envcheck OK; calibrate start e2e 1.056 / 1.054, micro 1.000 / 0.997 (`calibrate.txt`); end e2e
  1.000 / 1.000, micro 0.997 / 1.002 (`calibrate-end.txt`).
- Inventory + sweeps + crossovers: `inventory.md`, `sweeps/*.txt` (tables: `python3 tools/summarize_sweeps.py
  sweeps/<file>`), team-size finding `sweeps/teamsize.txt`, refinement gate e2e sweep `sweeps/e2e-dar.txt`,
  population-team e2e `sweeps/e2e-csgteam.txt`. Tools: `tools/gate_sweep.cpp`, `run_sweeps.sh`, `e2e_gate_sweep.py`,
  `pairs.py` (paired processes), `run_beforeafter.sh` + `summarize_beforeafter.py`.
- Tests on the final tree: debug `--repeat 3` ✓, ASan full suite ✓ + `NodeStorage_*` stress
  (`SGPP_NODE_STORAGE_STRESS_ITERATIONS=1500`) ✓, normal `--repeat 3` ✓. Pinning tests passed on the unchanged code
  (debug ×3). History: on an intermediate gate-0 tree, 1 of 6 ASan runs reported "1 failure" (output lost by a
  `| tail`); 5 further full runs + 3 stress runs clean; the node-storage code involved was reverted (D4b).
- refcheck (final): WARN, the 3 known pre-existing lines, identical to `refcheck-before.txt` (`refcheck.txt`).
- Bitwise: `perf_reference` before vs. final after: 0 diff lines at 1 and 16 t (155 records); after 1 t vs. 16 t: 0
  (`perf_reference_diff.txt`).
- Final micro A/B (`micro.md`, 1 t, 76 cases): 0.998x; 3 SLOWER ≤ 1.5 % (`gen/sg/equi/b0/d5/L10` 0.985,
  `dsg_assign_shuffled` d20 0.987, `batch_loop/parallel/k2/p32` 0.995 = an unchanged micro loop → placement / noise).
- Final `OPENBLAS_NUM_THREADS=1` A/B (`e2e-openblas1.md`, mivec / equi-exp / cont / interplin d2): totals neutral or
  better (suite part 1.007x); generation 1.04–1.86x faster on mivec; refine start grids +5 µs.
- Final full e2e A/B #1 (`e2e-foreignload-warn.md`): **invalid** (round 2: 4.0 % foreign load). Indicative: suite
  1.001x, `expensive/` 0.995x (−85 ms, needs the repeat to judge), `refine/` 1.026x, `refine/ expensive` 2.021x
  (1.641 → 0.812 s), memory geomean 0.993, no `total` SLOWER.
- Earlier full A/Bs of the gate-0 states (`e2e-gate0-*`) and the D4 variant analysis (`pairs-*.txt`,
  `e2e-after-vs-v1.md`, `e2e-v1-nodegate.md`, `e2e-quad-sg-r8.md`, `micro-refine-*.md`, `hot_symbols.txt`).
- Small grids at 4 / 16 t (`sweeps/beforeafter.txt`, default OpenBLAS): 16 t rows valid (e.g. csg d6 L8 1.52x, sg
  d10 L5 1.38x, sg d15 L4 1.44x, mivec d15 S6 1.92x, sg d1 / d2 L12 1.7–1.8x, DSG interp c1us 3.6x, c100us 4.7x,
  cheap d1 L2 5.2 → 11.5 µs); the 4 t rows are bimodal per process (1–3 ms stalls in 4 ms ticks = OpenBLAS
  busy-wait window, before and after alike; `interp d1 L2` hit only on the after side because it now opens a region).
  The `dwc` row is invalid (the driver instantiates the header template with the current constant on both sides).

## Remaining (in this order; machine idle, one measurement at a time)
1. `python3 combigrid/perf/scripts/perf.py verify` and `envcheck`.
2. Full e2e A/B again (≈ 20 min; replaces the invalid one):
   `python3 combigrid/perf/scripts/perf.py ab e2e WP-128-before WP-128-after --save combigrid/perf/results/WP-128 --name e2e`
   Check the foreign-load line (repeat if > 2 %). If `expensive/` is still < 1 beyond noise, look at the flagged
   cases (only generation-phase changes and the DSG interp region touch that group; refine/ expensive must stay ≈ 2x).
   Refinement cheap differences < 2 %: add an `OMP_WAIT_POLICY=passive` cross-check with filter `'^refine/'`.
3. Small-grid table with OpenBLAS out of the way (keep the default-BLAS file as evidence):
   `mv combigrid/perf/results/WP-128/sweeps/beforeafter.txt combigrid/perf/results/WP-128/sweeps/beforeafter-defaultblas.txt`;
   `OPENBLAS_NUM_THREADS=1 bash combigrid/perf/results/WP-128/tools/run_beforeafter.sh combigrid/perf/results/WP-128/sweeps/beforeafter.txt`;
   `python3 combigrid/perf/results/WP-128/tools/summarize_beforeafter.py combigrid/perf/results/WP-128/sweeps/beforeafter.txt > .../sweeps/beforeafter.md`;
   drop the `dwc` row from the summary (invalid, see above); delete the compiled `tools/gate_sweep-WP-128-*`
   binaries afterwards.
4. Fill the summary `combigrid/perf/summaries/WP-128-parallelism-thresholds.md` (drafted; placeholders `⟨…⟩`):
   e2e numbers (sum lines per group, flagged cases, memory), micro (above), small-grid table, src line counts
   (`git diff --stat HEAD -- combigrid/src`: +162 / −230 at the gate-0 state; recount), calibrate ratios (above).
   Keep ≤ ~80 lines; the inventory table is already in. Mention: D4b history, the OpenBLAS-window observation
   on 4-t short regions (input for WP-123; D5 makes tiny DSG interp calls open a region), the staged index, the
   unidentified ASan failure (intermediate tree), WP-111 handover (batch loop has no gate; new values).
5. `perf.py verify`, `git status --short`, short final message to the owner (status PROPOSED, recommendation
   accept, headline numbers: `refine/ expensive` ≈ 2.0x (−0.83 s), c100us cases 3.2x / 5.1x, suite neutral,
   bitwise unchanged).

## Prompt for the resuming session
"You are a work session of the combigrid development phase of SG++. Resume WP-128 (review of all parallelism
thresholds) from `combigrid/perf/results/WP-128/RESUME.md`: follow the skill `perf-work` from step 6, do the
'Remaining' items in order, do not change source code or reopen the owner's decisions (`decisions.md`) unless a
check fails, do not commit, do not touch the git index. Python via `.venv/bin/python`; memory-cap heavy runs.
End with the summary `combigrid/perf/summaries/WP-128-parallelism-thresholds.md` and a short message: status,
recommendation, headline numbers."
