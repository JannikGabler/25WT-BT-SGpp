# WP-44 — DSG row loop: placement pin + single-pass row weights

Status: PROPOSED · Type: optimization · Date: 2026-12-16 (session 2026-12-15, paused, resumed for the full-suite A/B) ·
Base commit: be42203ff (source = 55b52accf = snapshot `WP-44-before`)
Recommendation: accept — `quad/dsg` 9 of 9 faster (1.037–1.102x), −1.13 s on the suite (1.066x on `quad/dsg`, about twice the planned 0.6–0.7 s), results bitwise, memory neutral, +25 lines (mostly the pin's `@note`).
Machine: `perf.py calibrate` session start e2e 1.008 / 1.009, micro 0.996 / 1.001; before the full-suite A/B e2e 1.057 / 1.054 (repeat 1.058 / 1.055), micro 0.995 / 0.997 (`calibrate.txt`; within the 7 % band; A/B is relative)

## Change
- Part 1 (pin, WP-100's finding): `[[gnu::used]]` on `forEachGPWithGlobalWeight`. Counts as referenced from outside → under `-fcf-protection` (GCC default) it always starts with `endbr64`; before, it got one only if LTO promoted it to a cross-partition symbol (depends on unrelated code size: the rp-6 / rp-7 flip). Inner loop at offset 30 instead of 14 of its 64-byte op-cache window; instructions identical (code hash = rp-6 = WP-100 `v-used`). `@note` explains why / effect / why not a flag.
- Part 2: `compRowWeights` single pass (first projected node initializes `rowWeights`, the others add; `std::fill_n` only for an empty projected sub-trie) and defined `inline` in the header (single pass and inlining measured together, not separately). Fewer instructions and almost no store-to-load forwarding failures (zeroing pass followed by the accumulating loads; `perf stat` below).
- Files: `tools/operators/weighted_sum/deltas_sparse_grid_weighted_sum_tools.{hpp,cpp}` (+39 / −16). Not in the umbrella header → no Python impact. No doc change outside the header needed.

## Gain vs. cost
- Gain (e2e 16 t, full suite, 5 rounds): `quad/dsg` 18.136 → 17.008 s (−1.127 s, 1.066x), every case faster (b0 d5 / d7 1.10x, d10 1.077x, cc-uq 1.058–1.074x, b1 d15 / d20 1.054 / 1.037x); `interp/dsg` 0.831 → 0.814 s (cc d2 / d3 1.03x; noise in the per-part runs). Suite 36.520 → 35.224 s (−1.295 s, 1.037x); of it 158 ms are the known `mivec/sg` d15 / d20 generation spikes (A 3 / 3 of 5 rounds, B 1 / 2 of 5; SG generation untouched) → ≈ −1.14 s attributable. `expensive/` 1.000x, `refine/` 0.999x, SG cases neutral.
- Per part (`^(quad|interp)/dsg/`, 5 rounds): Part 1 `quad/dsg` 19.080 → 18.592 s (−488 ms, 1.026x; 8 of 9 faster 1.015–1.047, d3 noise); Part 2 18.584 → 17.886 s (−698 ms, 1.039x; 9 of 9 faster 1.024–1.061).
- Memory: geomean B/A 0.999, 0 MEM+, 0 MEM−; largest B/A `quad/sg/cc-uq/b0/d3/L14` 14.8 → 15.6 MiB (1.053, unflagged, SG, untouched). Floor A 10.7, B 10.4 MiB.
- API / functionality: none. Results bitwise (the single pass can only turn an all-zero row weight −0 into +0, which never changes a sum).
- Maintainability: one attribute + 9-line `@note`; `compRowWeights` moves from `.cpp` to header (+1 branch for the empty sub-trie). Header-inline per CLAUDE.md §5 justified by the measured Part 2 gain.

## Tests
- Pinning (passed debug `--repeat 3` on the unchanged code): `delta_quadrature_test.cpp` (`quadratureDelta_internals/Global_Weights_Of_Delta_Grid_Points*` b0 / b1 / b2 / b1000, `Delta_Tensor_Grids_Independent_Of_Visit_Order`, `Matches_Quadrature_*`), `vector_quadrature_test.cpp`, DSG global interpolation tests (reach the new empty-sub-trie branch: query point on a node → all projected coefficients 0; confirmed by gdb breakpoint).
- New / extended tests: none needed (both branches covered).
- Results: debug `test --repeat 3` ✓ (before and after) · normal `--repeat 3` ✓ · ASan not run (no allocation / lifetime change; the only new index `nodes[0]` is guarded by the empty check).

## Reference check
- `perf.py refcheck`: WARN (1 and 16 t), the 3 known pre-existing lines, identical on `WP-44-before` (`interp/{sg,dsg}/equi/b0/d2/L5/cos-shifted`, `interp/dsg/equi/b0/d1/L6/cos-shifted`). `perf_reference` diff before vs part1 and before vs after: **0 lines** at 1 and 16 t.

## Benchmarks (A = WP-44-before, B = WP-44-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread, 10 rounds; `micro.md`, per part `micro-part1/2.md`):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| dsg/row_loop/equi/b0/d7/L10/s64 | 124.32 ms | 91.30 ms | 1.398 | [1.323, 1.478] |
| dsg/row_loop/cc/b0/d7/L10/s64 | 123.21 ms | 91.15 ms | 1.358 | [1.283, 1.438] |
| dsg/row_loop/equi/b0/d10/L7/s256 | 128.41 ms | 104.56 ms | 1.251 | [1.211, 1.293] |
| dsg/row_loop/equi/b1/d20/L6/s256 | 30.93 ms | 30.15 ms | 1.030 | [1.016, 1.044] |
| dsg/process_delta_tgs (4 cases) | | | 1.013–1.047 | all faster |
| dsg/process_delta_tg (3 cases) | | | 1.037–1.060 | all faster |
| quad/process_tg/equi/b0/d10/L4 (control) | 13.90 ms | 13.90 ms | 1.001 | [0.994, 1.007] |

Part 1 alone: row_loop b0 1.02–1.05 (only d10 beyond noise), rest noise. Part 2 also removes the per-process spread of the d7 row-loop cases (108–135 ms → 91 ms in all 10 processes). Sum 1.149 → 1.031 s (1.115x).

L2/L3 e2e (16 threads, full suite, `e2e.md`; `total` ≈ `operator` in every case):

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| quad/dsg/cc-uq/b0/d10/L7 | total | 7.059 s | 6.674 s | 1.058 | [1.052, 1.064] |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.533 s | 5.137 s | 1.077 | [1.073, 1.081] |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.489 s | 1.391 s | 1.071 | [1.065, 1.077] |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.188 s | 1.127 s | 1.054 | [1.050, 1.058] |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.183 s | 1.076 s | 1.102 | [1.093, 1.110] |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.147 s | 1.107 s | 1.037 | [1.033, 1.041] |
| quad/dsg/cc-uq/b0/d5/L12 | total | 247.41 ms | 230.21 ms | 1.073 | [1.069, 1.078] |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.78 ms | 185.97 ms | 1.102 | [1.096, 1.107] |
| quad/dsg/equi-exp/b0/d3/L16 | total | 84.31 ms | 80.01 ms | 1.057 | [1.051, 1.062] |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.65 ms | 50.21 ms | 1.031 | [1.027, 1.035] |
| interp/dsg/cc/b0/d3/L9/p64 | total | 43.17 ms | 41.97 ms | 1.032 | [1.024, 1.041] |

Sum of medians: suite A = 36.520 s, B = 35.224 s, saved = 1.295 s (≈ 1.14 s without the `mivec` spikes) · `expensive/` 15.694 → 15.693 s · `refine/` 1.019 → 1.021 s. 0 SLOWER; `interplin/dsg/equi/b1` d5 / d8 geomean 0.86 / 0.89 "noise" with equal medians (one outlier round). Round 5 foreign load 2.0 % (≤ threshold, no WARN). Full reports: `combigrid/perf/results/WP-44/`.

Peak memory: geomean B/A = 0.999, 0 flags (see Gain vs. cost) · process floor A = 10.7 MiB, B = 10.4 MiB.

`perf stat`, `quad/dsg/equi-exp/b0/d7/L10`, 16 t, median of 3 processes (`perfstat.txt`), before → part1 → after: operator 1213 → 1158 → 1098 ms; cycles 155.7 → 148.4 → 140.9 G; instructions 342.2 → 342.3 → 332.3 G (−2.9 %); op-cache misses 325 → 244 → 225 M; store-forwarding failures (`ls_bad_status2.stli_other`) 691 → 827 → 102 M. Before run 3 was an outlier (1302 ms, 1.46 G op-cache misses).

## Attempts not kept
- none (robustness variants were placement checks, not candidates: see below).

## Profile shift / follow-ups
- Placement robustness (`placement.txt`, `build_variants.sh`): the pin on the rp-6 commit gives Part 1's code / offset; 9.8 KB and 0.4 KB dead-code perturbations keep offset 30 (Part 1) / 39 (Part 2); unpinned stays at 14. Part 2 moved the loop to offset 39 (function 0xf47 → 0x130e bytes), measured fast; the pin keeps it there.
- Other hot *local* functions flip their entry `endbr64` between rp-6 and rp-7 too (`hot_symbols.py`): `lin_interpolation::sumOverRows<ScalarValues>` (8.4 % of interplin profiles) Y → n, `ProjectedSubTrieBuilder::build` n → Y. Exported hot functions always have it. Cheap protection: `[[gnu::used]]` on alignment-sensitive hot local functions, or a `hot_symbols.py` / `placement.py` check after each change (candidate small WP).
- WP-100's 1-thread row-loop bimodality (≈ 200 ms at d10) did not occur in 20 processes.
- Documentation backlog (README Pitfalls / LESSONS): the pin's mechanism (LTO partition promotion ↔ `endbr64` ↔ loop offset) and the placement check tools (`results/WP-100/placement.py`, `results/WP-44/hot_symbols.py`).
- `mivec/sg` d15 / d20 generation spikes (60–110 ms, both snapshots) still blur suite sums by ≈ 0.15 s.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
