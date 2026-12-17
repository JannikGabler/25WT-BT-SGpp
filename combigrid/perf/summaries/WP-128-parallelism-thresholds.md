# WP-128 — Review of all parallelism thresholds of the combigrid module

Status: PROPOSED · Type: exploration + implementation (in-session decisions) · Date: 2026-12-17 · Base commit: 5159411b1
Recommendation: accept — every agreed change is implemented and bitwise result-neutral; `refine/ expensive` 2.03x (1.635 → 0.803 s); suite and `expensive/` neutral (1.001x); results bitwise unchanged; −79 net source lines.
Machine: `perf.py calibrate` ratios e2e 1.055 / micro 1.000 at start, 1.000 / 0.997–1.002 at the pause, 1.013 / 0.997–1.001 after the reboot before the final e2e A/B (1.000 = as at baseline time)

## Change
- Inventory of the 8 gated regions plus the ungated ones, swept at 1 / 4 / 16 t: `results/WP-128/inventory.md`, decisions D1–D7 (+ D4b): `decisions.md`. Table below.
- **Team-size finding** (fixed, D2): `populateMIVec`'s `num_threads(nPartitions)` shrank the team (1000–8000 MIs); libgomp then ends the surplus pool threads and the next full-team region recreates them: ≈ +1 ms at 16 t (`sweeps/teamsize.txt`: `sg d10 L5` 1338 vs. 219 µs). It likely also explains WP-121's "+1.2–2 ms (OpenBLAS window)". Now the full team plus `ParallelExceptionCapture` (hygiene item T done).
- Refinement batch loop: **no gate at all** (D1). `forEachInBatch` always opens its region; `runsInParallel`, `batch_loop.cpp`, the constant and the unused `context` parameter are gone.
- DSG global interpolation: **no gate** (D5). Serial path, `runInParallel`, the constant and `DSGGlobalInterpIndex::nGridPoints` are gone.
- Values: `MIN_TG_FOR_CONCURRENCY` 10000 → 1000, `MIN_MIS_FOR_CONCURRENCY` 1000 → 256, `DWC_MIN_MI_FOR_CONCURRENCY` 10000 → 256 (D3), `MIN_NODES_FOR_CONCURRENCY` 16384 → 4096 (D4b). Every constant has a self-contained measurement comment; the `constants.hpp` header explains the gate policy and the team-size rule.
- Docs: CLAUDE.md §6 (OpenMP: never shrink the team; gate policy; `forEachInBatch`), `combigrid/claude/module-reference.md` (6 places).
- Files: `constants.hpp`; `tools/dimension_adaptive_refinement/batch_loop.{hpp,cpp (deleted)}`; `dim_adapt_ref_quad_gain_indicator.cpp`; `tools/sparse_grid_generation_instructions/complete_sparse_grid_generation.cpp`; `mi_downwards_closure.cpp` (comment); `deltas_sparse_grid_global_interpolation{.hpp,.cpp}` + `_tools.{hpp,cpp}`; `deltas_sparse_grid_global_interpolation_index.{hpp,cpp}`; tests (below); `perf_dimension_adaptive_refinement.cpp`, `perf_dim_adapt_ref_micro.hpp` (load probe / comments).

| # | Threshold | Location | Purpose | Before → after | Measured crossover (4 / 16 t) | Verdict → owner |
|---|---|---|---|---|---|---|
| G1 | `dim_adapt_ref::MIN_BATCH_POINTS_FOR_CONCURRENCY` | `batch_loop` | indicator batches | 2048 → **none** | gate 1 best or within noise on all 12 `refine/` cases | too high → D1 drop completely |
| G2 | `CSG_MIN_MI_FOR_CONCURRENCY` / `FSG_MIN_MI_PER_THREAD` | `populateMIVec` | complete-SG MI population | 1000 / 500 (kept) | pays from 1001 MIs (42 → 36 µs; 230k: 7.4 → 2.4 ms) | right; team bug → D2 full team + capture |
| G3 | `MIN_TG_FOR_CONCURRENCY` | closure sums/maxima, grid meta, sort check, radix keys | streaming MI passes | 10000 → **1000** | 1001–3003 MIs (3003: 268 → 219 µs) | too high → D3 |
| G4 | `MIN_MIS_FOR_CONCURRENCY` | `RegularCTCoeffStrategy::compute` | CT sweeps | 1000 → **256** | ≈ 200–350 (738: 815 → 516 µs) | too high → D3 |
| G5 | `DWC_MIN_MI_FOR_CONCURRENCY` | `isDownwardsClosed` | public check / debug assert | 10000 → **256** | < 286 (2x at 286) | too high → D3 (constant kept) |
| G6 | `MIN_NODES_FOR_CONCURRENCY` | `NodeStorage::generateOwn` | node-line batches | 16384 → **4096** | ≈ 4096 nodes (d2 L12: 364 → 207 µs) | too high → D4b (gate 0 measured worse) |
| G7 | `DSG_PARALLEL_MIN_CORNER_VISITS` | DSG `interpolateLinear` | region gate | 640 (kept) | cheap right; expensive: one sum chunk below | right → D6 keep |
| G8 | `DSG_PARALLEL_MIN_GRID_POINTS` | DSG `interpolate` | region gate | 128 → **none** | cheap 50–100 pts, c1us 15–30, c100us < 9 | ignores cost → D5 drop |

## Gain vs. cost
- Goal: inventory + verdict per threshold with numbers ✓; 2 gates and 1 serial path dropped, 4 values corrected, 1 team-size bug fixed; src +122 / −201 lines (net −79, `git diff --stat HEAD -- combigrid/src`; most added lines are measurement comments).
- Performance (16 t, 5 rounds): `refine/ expensive` 1.635 → 0.803 s (2.03x, −831 ms); `refine/` 1.023 → 0.997 s (1.026x); suite 35.31 → 35.27 s (1.001x); `expensive/` 15.687 → 15.674 s (1.001x); no `total` SLOWER (85 cases). Small-grid generation / DSG interpolation at 4 / 16 t: table below (`sweeps/beforeafter.md`).
- Memory: geomean B/A 0.989; 16 MEM− (−3…−7 %, ≈ −0.5 MiB), 2 MEM+: `quad/dsg/cc-uq/b0/d5/L12` 19.7 → 20.3 MiB, `refine/…/d20/…/c100us-cached` 14.4 → 15.1 MiB (more threads touch malloc arenas early).
- API / functionality: none (internal `tools` helpers changed; results bitwise unchanged). Observable: DSG `interpolate` on tiny grids with cheap functions +1–6 µs per call (D5, agreed); `OMP_WAIT_POLICY=passive` makes the extra regions cost more (below).
- Maintainability: two code paths fewer (serial batch loop, DSG global serial path); one constant fewer; gate policy written down.

## Tests
- Pinning (passed on the unchanged code, debug ×3): `dsg_global_interpolation/*` incl. `Serial_Path_Equals_Parallel_Path`, `DeltasSparseGrid_Operators_Are_Bitwise_Equal_At_All_Thread_Counts`, complete-SG team-size / generation tests, `MaxLvlsAndLvlSumsIndependentOfThreadCount`, `RandomParallelExample`, DWC random tests, `NodeStorage_*`, refinement `values_do_not_depend_on_the_thread_count`, `explicit_max_bulk_is_thread_count_independent`, `vector_values_do_not_depend_on_the_thread_count`.
- New / changed: `Small_Grids_Are_Thread_Count_Independent` (replaces the serial-path test: tiny DSGs at 1 / 3 / 16 t and inside a caller's region), `MaxLvlsAndLvlSumsIndependentOfThreadCount` (both sides of the gate), `Batches_Below_And_Above_The_Parallel_Threshold` (node storage), `nGridPoints` check removed.
- Results: debug `--repeat 3` ✓ · normal `--repeat 3` ✓ · ASan ✓ (final tree; + `NodeStorage_*` stress at 10× iterations ✓). Earlier, on the intermediate gate-0 tree, 1 of 6 full ASan runs reported "1 failure" whose output my `| tail` cut off; 5 further runs and 3 stress runs were clean, and the node-storage code involved was reverted (D4b). The failure stays unidentified.
- Python: not rebuilt. No bound header changed except doc comments; the bindings use only `constants::node_storage::DEFAULT_*` (unchanged).

## Reference check
- `perf.py refcheck`: WARN (1 and 16 t), the 3 known pre-existing lines (`interp/{sg,dsg}/equi/b0/d2/L5/cos-shifted`, `interp/dsg/equi/b0/d1/L6/cos-shifted`), identical on `WP-128-before`. `perf_reference` before vs. after: 0 diff lines at 1 and 16 t (155 records); after 1 t vs. 16 t: 0.

## Benchmarks (A = WP-128-before, B = WP-128-after; speedup = A/B, > 1 is faster)
L1 micro (1 t, 69 cases, `micro.md`): sum 955.1 → 957.4 ms (0.998x); 3 SLOWER ≤ 1.5 %: `gen/sg/equi/b0/d5/L10` 0.985, `gen/dsg_assign_shuffled/…/d20/L6` 0.987, `batch_loop/parallel/k2/p32` 0.995 (code unchanged at 1 t: placement / noise); batch loop p32–p2048 0.995–1.003.

L2/L3 e2e (16 t, full suite, 5 rounds, foreign load ≤ 0.4 %, `e2e.md`; replaces the invalid `e2e-foreignload-warn.md`, 4 % foreign load):

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| refine/…/d10/root/…/s1/n10k/c100us | total | 530.3 ms | 161.7 ms | 3.280 | [3.268, 3.293] |
| refine/…/d20/root/…/s5/n20k/c100us-cached | total | 547.6 ms | 107.4 ms | 5.098 | [5.079, 5.117] |
| refine/sg/cc-osc/b1/d50/…/s10/n2M/cheap | total / update | 85.4 / 15.4 ms | 80.0 / 10.6 ms | 1.071 / 1.454 | [1.061, 1.081] |
| refine/sg/cc-cont/b1/d5/…/cheap | total | 69.1 ms | 69.2 ms | 1.000 | [0.992, 1.008] |
| refine/ root grids (10 of 12 cases) | generation | 22–44 µs | 29–48 µs | 0.77–0.96 | +2–7 µs (cause not isolated; no gate applies to a 1-MI grid) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 427 µs | 336 µs | 1.239 | [1.170, 1.311] |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 262 µs | 177 µs | 1.470 | [1.427, 1.515] |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 506 µs | 274 µs | 1.837 | [1.748, 1.931] |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 3.58 ms | 3.67 ms | 0.973 | [0.947, 1.000] |

Sum of medians: suite 35.308 → 35.272 s (1.001x) · `expensive/` 1.001x · `refine/` 1.026x · `refine/ expensive` 2.034x. Other totals within noise (bimodal `interplin d5/d8`, `mivec d20 S7`: wide CIs, medians not worse). `OPENBLAS_NUM_THREADS=1` A/B (`e2e-openblas1.md`): totals neutral or better, mivec generation 1.04–1.86x.
`OMP_WAIT_POLICY=passive` cross-check (`e2e-refine-passive.md`, `…-cont-passive-r10.md`): `refine/` 1.015x, `refine/ expensive` 2.036x; but `refine/sg/cc-cont/b1/d5` 0.968 [0.962, 0.975] (70.2 → 72.6 ms; update 2.63 → 3.58 ms, rest in the batches): with sleeping threads every additional region (D1 per batch, D3 lower gates) pays a wake-up. Default policy (judged): 1.000.

Small grids, generation / DSG `interpolate` per call (`sweeps/beforeafter.md`, `OPENBLAS_NUM_THREADS=1`, medians of 3 process pairs):

| case | 4 t before → after | 16 t before → after |
|---|---|---|
| csg d6 L8 (3003 MIs, population) | 50.8 → 35.6 µs (1.43x) | 64.3 → 41.9 µs (1.53x) |
| sg d10 L6 (8008 TGs) | 684 → 514 µs (1.33x) | 649 → 433 µs (1.50x) |
| sg d1 L12 / d2 L12 (node lines) | 355 → 196 / 364 → 205 µs (1.8x) | 353 → 210 / 364 → 215 µs (1.7x) |
| sg d2 L6 (28 TGs, untouched gates) | 24.8 → 26.7 µs (0.93x) | 25.2 → 24.9 µs (1.01x) |
| mivec d15 S6 n300 (738 MIs) | 697 → 475 µs (1.47x) | 692 → 374 µs (1.85x) |
| DSG interp d1 L2 cheap / d2 L3 cheap | 7.2 → 11.1 / 12.9 → 13.7 µs | 7.1 → 13.3 / 12.9 → 13.5 µs |
| DSG interp d2 L3 c1us / c100us | 127 → 41 µs / 11.3 → 3.0 ms | 127 → 35 µs / 11.3 → 2.4 ms |

## Attempts not kept
- Gate 0 for `NodeStorage` (first D4 answer), allocation by the worker threads: `quad/sg/equi-exp/b1/d10/L7` operator 237.7 → 241.8 ms median (30 paired processes; p90 239 → 248), d7 L7 +0.4…1 %: small lines in the workers' malloc arenas.
- Same, buffers allocated on the calling thread and filled in parallel: small lines fine (paired 1.000), but `interplin/dsg/equi/b1/d2/L16` generation 1.21 → 1.43 ms, `quad/sg/cc-uq/b0/d2/L20` operator −1…−3 %, 1-thread micro `refine` d50 0.94x. → D4b gate 4096.
- Temporary sweep build (`SGPP_GATE_*` env overrides, `WP-128-sweep`) and the population team-size toggle: measurement only, removed.

## Profile shift / follow-ups
- WP-111 (R8 tuning) must know: the batch loop has no gate (D1); G3/G4/G5/G6 are now 1000 / 256 / 256 / 4096, measured on 8 cores. On 256 cores, re-check the region start cost per batch, and G7 (lin. interp, chunk-limited).
- The "OpenBLAS window" attributions in LESSONS (WP-120 mivec bimodality, WP-121 +1.2–2 ms) should be re-read with the team-size mechanism in mind (WP-123): the mivec processes stay bimodal (no CSG involved there), the WP-121 small-grid case matches team recreation.
- WP-123 (OpenBLAS window): with default OpenBLAS the 4-t small-grid rows are bimodal per process (1–3 ms stalls in 4 ms ticks, before and after alike; `sweeps/beforeafter-defaultblas.md`); D5 makes tiny DSG `interpolate` calls open a region and so exposes them (`interp d1 L2` 5 µs → 2 ms in one process).
- `OMP_WAIT_POLICY=passive` users pay a wake-up per region; more regions now (D1, D3): −3 % on `refine/…/cc-cont/b1/d5`. Root-grid generation of the `refine/` cases +2–7 µs, unexplained (negligible vs. ≥ 58 ms totals).
- Allocation placement: thread-arena allocations near per-thread scratch slowed a read-shared structure by 1–3 %. This matters for any future "allocate in the worker" design (documentation backlog: a performance note).
- `CompleteSGGenInstr(4, 50) / (3, 100)` closure generation takes 76–86 ms and barely scales (population ≈ 3 %): candidate for a generation WP.
- Refinement default `maxBulk = 4 × threads` makes refined sets thread-count dependent by default (known; not a gate, untouched).
- WP-86 / WP-97: close (D7; master bookkeeping).
- Index: files of this session were staged mid-session by someone else; at the end the index is empty again (the `batch_loop.cpp` deletion is now an unstaged ` D`: commit it with `git rm` / `git add -A`). `results/WP-128/tools/gate_sweep` is a compiled binary (build artifact): do not commit it.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
