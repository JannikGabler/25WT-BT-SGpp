# WP-128 — owner decisions (in-session, 2026-12-16)

Inventory, sweep method and all numbers: `inventory.md` (raw data `sweeps/`). Numbers below: medians, judged build,
16 threads unless noted.

| # | Question | Options (numbers) | Owner's answer |
|---|---|---|---|
| D1 | G1 refinement batch gate `MIN_BATCH_POINTS_FOR_CONCURRENCY = 2048` | (a) parallel from 2 MIs (gate 1): `refine/ expensive` 1637 → 815 ms (c100us 3.28x / 5.11x, c1us 1.01–1.05x), cheap `refine/` 1023 → 1016 ms, worst 0.998x; (b) 256 points: c100us 2.6x / 4.1x; (c) keep | **Drop the gate completely**, no condition on the parallel region at all (simplest code; also 1-MI batches run in the region). |
| D2 | G2 complete-SG population `CSG_MIN_MI_FOR_CONCURRENCY = 1000` / `FSG_MIN_MI_PER_THREAD = 500`; finding: `num_threads(nPartitions)` shrinks the team (1000–8000 MIs) → libgomp ends the surplus threads, the next full-team region pays ≈ +1 ms to recreate them | (a) full team (partitions by the worksharing loop) + `ParallelExceptionCapture`, gate kept (population 1001 MIs 42 → 36 µs, 230k 7.4 → 2.4 ms); (b) drop the parallel population (+0.006–5 ms per generation; removes `tools/concurrency.*`); (c) keep | **(a) full team + capture.** |
| D3 | G3–G5 MI-set passes: `MIN_TG_FOR_CONCURRENCY = 10000` (break-even 1001–3003 MIs; 3003: 268 → 219 µs, 8008: 665 → 440 µs), `MIN_MIS_FOR_CONCURRENCY = 1000` (break-even ≈ 200–350; 738: 815 → 516 µs), `DWC_MIN_MI_FOR_CONCURRENCY = 10000` (286 MIs already 2x) | (a) TG 1000, CT 256 also used for DWC (constant merged); (b) same values, 3 constants kept; (c) only TG and CT; (d) keep | **(b) TG 1000, CT 256, DWC 256; keep the 3 constants.** |
| D4 | G6 `NodeStorage` gate `MIN_NODES_FOR_CONCURRENCY = 16384` | (a) 4096 (d1 L12 359 → 200 µs, d2 L12 364 → 207 µs, no loss); (b) 0 = parallel whenever ≥ 2 lines (d3 L10 136 → 97 µs; d2 L8 +3 µs); (c) keep | (first answer: (b) drop the node count; **revised in D4b**) |
| D4b | Follow-up to D4: with gate 0, where the buffers end up matters: (1) allocated by the worker threads (original code): small lines in the workers' malloc arenas, SG quadrature on such grids 1–3 % slower (`quad/sg/equi-exp/b1/d10/L7` operator 237.7 → 241.8 ms median, 30 paired processes); (2) all buffers allocated on the calling thread, filled in parallel: small lines fine again, but huge lines lose (`interplin/dsg/equi/b1/d2/L16` generation 1.21 → 1.43 ms, `quad/sg/cc-uq/b0/d2/L20` operator −1…−3 %, 1-thread micro `refine` d50 0.94x); (3) gate 4096 with the original allocation: keeps the mid-size gains, avoids both | **(3) gate 4096** (`MIN_NODES_FOR_CONCURRENCY` 16384 → 4096, original allocation code). |
| D5 | G8 DSG global interpolation gate `DSG_PARALLEL_MIN_GRID_POINTS = 128` | (a) drop (always parallel, as the SG operators per WP-48; cheap tiny grids +3–6 µs ≈ 2x; c1us d2 L3 128 → 36 µs, c100us d2 L3 11.3 → 2.4 ms); (b) 32 points; (c) keep | **(a) drop the gate** (serial path, `runInParallel` and the constant removed). |
| D6 | G7 DSG linear interpolation gate `DSG_PARALLEL_MIN_CORNER_VISITS = 640` | (a) keep (below it one sum chunk of 16 leaves: little parallel work; cheap 3.8 → 10 µs if dropped; expensive ≤ 2x in a few cases, c1us d4 L2 worse); (b) drop | **(a) keep 640.** |
| D7 | Fold in WP-86 / WP-97 (small-call gates of the SG interpolations / small-grid generation, on hold) | (a) leave on hold; (b) close them; (c) fold in | **(b) close them** (bookkeeping by the master session). |

Notes:
- D1: results do not depend on the gate (indicator values written by position; refined sets identical, checked with
  `perf_reference` at 1 and 16 t and the refinement thread-count tests).
- D4 / D4b: variants (1) and (2) were implemented and measured (`pairs-*.txt`, `e2e-after-vs-v1.md`,
  `micro-refine-*.md`; reports of the gate-0 states: `e2e-gate0-*`), then replaced by the gate.
- D2: the population's result does not depend on the partitioning (each MI follows from its index), so handing the
  partitions to the full team changes no result.
