# WP-44 — resume plan (session paused 2026-12-15, 17:58)

Work session of WP-44 (DSG row loop: placement pin + single-pass row weights; type optimization), paused by the
owner during the final full-suite A/B. Implementation, tests and checks are complete; only measurements and the
write-up remain. Follow the skill `perf-work` from step 6 (remaining items below).

## State of the working tree (do not rebuild unless the tree changed)
- Source change (uncommitted, both parts):
  `combigrid/src/sgpp/combigrid/tools/operators/weighted_sum/deltas_sparse_grid_weighted_sum_tools.{hpp,cpp}`:
  - Part 1: `[[gnu::used]]` on `forEachGPWithGlobalWeight` + `@note` (why, effect, why not a flag).
  - Part 2: `compRowWeights` moved into the header (`inline`), single pass (the first node initializes, the others
    add; `std::fill_n` only if the projected sub-trie is empty); definition removed from the `.cpp`; `<algorithm>`,
    `<vector>` added to the header.
- `PLAN.md` / `STATUS.md` are staged by the master (WP-44 "in progress"): not part of this WP, leave them.
- In-tree build = normal build of the final state (= snapshot `WP-44-after`).
- Snapshots (`combigrid/perf/.work/snapshots/`): `WP-44-before` (HEAD 55b52accf), `WP-44-part1` (pin only),
  `WP-44-after` (pin + row weights); robustness variants `v44-rp6-used`, `v44-def-plarge`, `v44-p1-plarge`,
  `v44-p1-psmall`, `v44-p2-plarge`, `v44-p2-psmall`.

## Done (results in this directory)
- verify OK; envcheck OK; calibrate at start e2e 1.008 / 1.009, micro 0.996 / 1.001; before micro 1.009 / 1.004,
  1.000 / 1.003 (`calibrate.txt`).
- Tests: debug `--repeat 3` ✓ on the unchanged code, after Part 2 debug ×3 ✓, normal ×3 ✓. Pinning tests:
  `delta_quadrature_test.cpp` (`quadratureDelta_internals/Global_Weights_Of_Delta_Grid_Points*` b0/b1/b2/b1000,
  `Delta_Tensor_Grids_Independent_Of_Visit_Order`, `Matches_Quadrature_*`), `vector_quadrature_test.cpp`, DSG global
  interpolation tests. The new empty-sub-trie branch (`fill_n`) is reached by the DSG global interpolation tests
  (gdb breakpoint: query point on a node → basis values 0 → all projected coefficients 0). No new tests needed.
- Bitwise: `perf_reference` 1 / 16 t, before vs part1 and before vs after: 0 diff lines (`reference-diff.txt`).
  Note for the summary: the single pass can only change the sign of an all-zero row weight (−0 vs +0), which
  never changes a sum.
- refcheck (after): WARN, the 3 known pre-existing cases (`interp/{sg,dsg}/equi/b0/d2/L5/cos-shifted`,
  `interp/dsg/equi/b0/d1/L6/cos-shifted`), identical on WP-44-before (`refcheck.txt`).
- Placement (`placement.txt`, tool `results/WP-100/placement.py`):
  - before / rp-7: no `endbr64`, inner loop +0x90e (offset 14); part1: `endbr64`, +0x91e (offset 30), code hash =
    rp-6 = WP-100 `v-used`; after: `endbr64`, function 0xf47 → 0x130e bytes, inner loop +0xb27 (offset 39).
  - Robustness: pin on the rp-6 commit (known flip pair rp-6 / rp-7) → same code / offset as part1; 9.8 KB and
    0.4 KB dead-code perturbations keep the offset after Part 1 (30) and after Part 2 (39); the 9.8 KB perturbation
    does not flip the unpinned build (offset 14), as in WP-100. Builds: `build_variants.sh` / `.log`.
- Micro (1 t, 10 rounds; `micro-part1`, `micro-part2`, `micro` = before vs after): Part 1 row_loop b0 1.02–1.05x
  (d10 L7 1.021 faster, others noise); WP-100's bimodality (≈ 200 ms at d10) did not occur in 20 processes.
  Part 2: row_loop b0 1.21–1.33x, b1 d20 1.024, process_delta_tgs 1.016–1.045, process_delta_tg 1.034–1.070;
  control `quad/process_tg` 1.003. Total before → after 1.149 → 1.031 s (1.115x). Part 2 also removes the
  per-process spread of the d7 row-loop cases (108–135 ms → 91 ms in all 10 processes).
- e2e per part, `^(quad|interp)/dsg/`, 16 t, 5 rounds (`e2e-part1`, `e2e-part2`):
  - Part 1: quad/dsg 8 of 9 faster 1.015–1.047 (d3 noise), sum 19.080 → 18.592 s (−488 ms, 1.026x).
  - Part 2: quad/dsg 9 of 9 faster 1.024–1.061, sum 18.584 → 17.886 s (−698 ms, 1.039x).
  - interp/dsg: within noise in both.
- Exploratory `perf stat`, `quad/dsg/equi-exp/b0/d7/L10`, 2 processes each (`pstat.sh`): operator 1213 → 1168 →
  1110 ms; cycles 153.7 → 148.5 → 140.8 G; instructions 342.2 → 342.4 → 332.5 G; op-cache misses 351 → 270 →
  243 M.
- Follow-up finding (`hot_symbols.py WP-44-before rp-6`): other hot *local* functions flip their entry `endbr64`
  too between rp-6 and rp-7: `lin_interpolation::sumOverRows<ScalarValues>` (8.4 % in interplin profiles) Y → n,
  `ProjectedSubTrieBuilder::build` n → Y; `addChildren`, `XXH3_hashLong_64b_default` local without. Exported
  hot functions (`weighted_sum::sumOverRows`, `transformFiber`, `BoostPointValueTable::find`) always have it.
  Generic cheap protection (report only): `[[gnu::used]]` on hot local functions whose loops are
  alignment-sensitive, or check them with `hot_symbols.py` / `placement.py` after each change.

## Remaining (in this order; machine idle, no builds in between)
1. `python3 combigrid/perf/scripts/perf.py envcheck` and `calibrate` (record the ratios).
2. Full suite once, before vs after (≈ 20–25 min; also memory):
   `python3 combigrid/perf/scripts/perf.py ab e2e WP-44-before WP-44-after --save combigrid/perf/results/WP-44 --name e2e`
   Check: suite neutral elsewhere (SG `sumOverRows`, interp kernels, `cc-uq` d2 L20), `expensive/` small,
   memory (geomean, MEM flags). A foreign-load WARN → repeat.
3. Final `perf stat` (3 processes each):
   `bash combigrid/perf/results/WP-44/pstat.sh quad/dsg/equi-exp/b0/d7/L10 3 WP-44-before WP-44-part1 WP-44-after > combigrid/perf/results/WP-44/perfstat.txt`
4. Summary `combigrid/perf/summaries/WP-44-dsg-row-loop-pin.md` from `TEMPLATE.md` (≤ ~80 lines; per-part
   numbers from the saved reports; attempts not kept: none; follow-ups: the local-function flip finding above,
   the micro bimodality not reproduced, Part 2 moved the loop to offset 39 (measured fast; the pin keeps it).
   Documentation backlog: the pin's mechanism, the `hot_symbols.py` / `placement.py` check).
5. `python3 combigrid/perf/scripts/perf.py verify`, `git status --short` (only the two source files + this
   directory + the summary are new / changed by the WP), final message: status PROPOSED, recommendation accept,
   headline numbers per part.
