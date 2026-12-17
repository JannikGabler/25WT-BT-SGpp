# WP-128 — inventory of the parallelism thresholds / concurrency gates (exploration)

Machine: Ryzen 7 5825U, 8 cores / 16 threads, boost off, judged build (`perf.py build normal`), `OMP_PROC_BIND=close
OMP_PLACES=threads`. Sweeps: temporary sweep build (`WP-128-sweep`, every gate read from `SGPP_GATE_<NAME>`; removed
again) and `tools/gate_sweep.cpp` (one process per case; per thread count one block; gate values alternate run by run;
median of 15–41 runs; a small cc quadrature before every timed run (`prime`); each sweep with the default OpenBLAS and
with `OPENBLAS_NUM_THREADS=1` — no difference anywhere in these sweeps). Raw: `sweeps/*.txt`, tables:
`python3 tools/summarize_sweeps.py sweeps/<file>`. e2e sweeps: `tools/e2e_gate_sweep.py` (perf_e2e of the sweep build,
1 warm-up + 1 sample per process, rounds interleaved).

## Gated parallel regions

| # | Threshold (constant) | Location | Gates | Value | Measured crossover (4 / 16 t) |
|---|---|---|---|---|---|
| G1 | `dim_adapt_ref::MIN_BATCH_POINTS_FOR_CONCURRENCY` | `tools/dimension_adaptive_refinement/batch_loop.cpp` `runsInParallel` | indicator batch loop (`forEachInBatch`): ≥ 2 MIs and ≥ gate points | 2048 | gate 1 best or within noise on all 12 `refine/` cases |
| G2 | `sg_gen_instr::CSG_MIN_MI_FOR_CONCURRENCY` + `FSG_MIN_MI_PER_THREAD` | `tools/sparse_grid_generation_instructions/complete_sparse_grid_generation.cpp` `populateMIVec` (+ `tools/concurrency.{hpp,cpp}`, only caller) | complete-SG MI population, partitions of ≥ 500 MIs, **`num_threads(nPartitions)`** | 1000 / 500 | parallel pays from 1001 MIs (42 → 36 µs) |
| G3 | `sparse_grid_storage::MIN_TG_FOR_CONCURRENCY` | `SparseGridBase::computeMetaValues`, `MIDownwardsClosure::computeMaxLvlsAndLvlSums`, `tensor_grid_order.cpp` `isSumLex` / `radixKeys` | streaming passes over the closure (levels, sums, maxima, sort keys) | 10000 | 1001–3003 MIs (with the G2 team fixed) |
| G4 | `ct_coefficients::MIN_MIS_FOR_CONCURRENCY` | `RegularCTCoeffStrategy::compute` | CT-coefficient sweeps (d sweeps of hash lookups) | 1000 | ≈ 200–350 MIs |
| G5 | `mi_vec::DWC_MIN_MI_FOR_CONCURRENCY` | `tools/multiindex_vector/downwards_closedness.hpp` | `MIVecView::isDownwardsClosed` (public; internally only a debug assert) | 10000 | < 286 MIs (2x at 286) |
| G6 | `node_storage::MIN_NODES_FOR_CONCURRENCY` | `NodeStorage::generateOwn` | node-line generation of a batch (≥ 2 lines, not inside a parallel region) | 16384 | ≈ 4096 nodes |
| G7 | `lin_interpolation::DSG_PARALLEL_MIN_CORNER_VISITS` | `tools/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation_tools.cpp` `runInParallel` | DSG `interpolateLinear` region | 640 | cheap: right; expensive: little parallelism below (one sum chunk = 16 leaves) |
| G8 | `global_interpolation::DSG_PARALLEL_MIN_GRID_POINTS` | `tools/operators/global_interpolation/deltas_sparse_grid_global_interpolation_tools.cpp` `runInParallel` | DSG `interpolate` region | 128 | cheap ≈ 50–100 points; c1us ≈ 15–30; c100us ≥ 9 |

Ungated (always parallel): SG / DSG quadrature (`estimate(Delta)TensorGrids`, incl. the weight-table rows), SG
`interpolate` / `interpolateLinear` (WP-48: no gate). Fixed partitionings (not gates): `ORDER_CHECK_PARTITIONS = 64`,
`DSG_SUM_CHUNK_LEAVES = 16`, refinement default `maxBulk = 4 × threads`.

## Finding: team-size change after the complete-SG population (G2)

`#pragma omp parallel for num_threads(nPartitions)` opens a team smaller than the default whenever 1000 ≤ #MIs <
16 × 500. libgomp then ends the surplus pool threads, and the next full-team region creates them again: ≈ +1 ms at
16 t (`sweeps/teamsize.txt`; `sg d10 L5` (3003 MIs), TG gate 1000: 1338 µs with the small team vs. 219 µs with the
full team; serial passes 267–299 µs; without `OMP_PROC_BIND` up to 20–32 ms medians). The cost lands in whatever
region follows (the closure passes, the node batch, or the first operator call). The WP-121 observation "+1.2–2 ms
generation of small grids (OpenBLAS window)" for parallel maxima from 10 000 entries matches this mechanism (complete
grids with a partial-team population); likely misattributed. The judged suite does not see it (operators take ≥ 7 ms;
`e2e-csgteam.txt`: sum 0.999x, all differences = known bimodal processes).

## Sweep numbers (medians; 4 t / 16 t)

- G1 (`e2e-dar.txt`, judged `refine/` cases, 16 t, 5 rounds), total ms at 2048 / 256 / 1:
  c100us plain d10 530 / 200 / 161 (3.28x); c100us cached d20 547 / 132 / 107 (5.11x); c1us d100 133 / 127 / 127
  (1.048x); c1us cached d50 176 / 173 / 174; d10 L3 59.3 / 58.4 / 58.0; m4 192 / 185 / 188; cheap: 0.998–1.018x.
  Sum `refine/ expensive` 1637 → 815 ms (gate 1), cheap `refine/` 1023 → 1016 ms.
- G2 (`csg.txt`, `csg3.txt`; parallel vs. serial population): 1001 MIs 36 / 42 µs; 3003 55 / 84 µs; 18564 109 / 343 µs;
  43758 0.23 / 1.16 ms; 230230 2.4 / 7.4 ms; d50 L4 / d100 L3: 76 / 79 ms and 83 / 86 ms (dominated by other work).
- G3 (`tg2.txt`, sg and dsg alike, 16 t; gate 1000 vs. 10000): 1001 MIs 121 / 125 µs (4 t 114 / 124); 1287 130 / 135;
  3003 219 / 268; 3876 287 / 382; 8008 440 / 665; ≥ 19448 equal (both parallel); 286 MIs equal.
- G4 (`ct.txt`, `ct2.txt`; mivec generation, 16 t; gate 250 vs. 1000): 738 MIs 516 / 815 µs; 356 171 / 206; 336
  140 / 160; 193 / 179: ±5 % (gate 100: 122 vs. 129 µs).
- G5 (`dwc.txt`, `dwc2.txt`; 16 t, gate 250 vs. 10000): 286 MIs 18.6 / 37.7 µs; 1001 46 / 132; 3003 140 / 551; 8008
  0.44 / 1.71 ms.
- G6 (`nodes2.txt`, `nodes3.txt`; 16 t, gate 4096 vs. 16384): d1 L12 cc 200 / 359 µs; d2 L12 207 / 364; d3 L10 136 /
  136 (gate 0: 97); d2 L8: gate ≤ 1024 +3 µs (34 vs. 31); small grids (d2 L3–L10, d5 L5): equal.
- G7 (`dsglin.txt`, 16 t, gate 0 vs. 640): cheap 4–19 visits ×: 3.8 → 10 µs; c1us d2 L6 33 → 26 µs, d4 L2 117 → 126;
  c100us d2 L6 2.8 → 1.4 ms, d3 L3 6.2 → 5.0 ms, others equal (one chunk).
- G8 (`dsgglob.txt`, 16 t, gate 0 vs. 128; points = grid points of the DSG): cheap d1 L2 (9 pts) 5.6 → 11.5 µs, d1 L4
  9 → 14, d2 L2 11.5 → 15, d2 L3 equal; c1us d1 L4 39 → 28, d2 L2 57 → 24, d2 L3 128 → 36; c100us d1 L2 0.91 → 0.41 ms,
  d2 L2 4.9 → 1.2 ms, d2 L3 11.3 → 2.4 ms.
