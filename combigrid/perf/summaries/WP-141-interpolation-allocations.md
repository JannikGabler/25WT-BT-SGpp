# WP-141 — SG global interpolation: fewer allocations per call (tiny grids)

Status: PROPOSED · Type: optimization · Date: 2026-12-23 · Base commit: 6843b55a4
Recommendation: accept — tiny SG `interpolate` calls 1.05–1.22x faster at 2 / 16 t, less code in the row loop. **Owner decision needed**: (1) the change adds one small
struct (`misc::IteratedDim`, on the bound's list "new classes"); (2) tiny SG `quadrature` calls at 2–4 t get slower in some cases (row-mutex collisions, below).
Machine: `perf.py calibrate` ratios e2e 1.007 / 1.002, micro 0.998 / 0.996

## Change
- `misc::WeightedSumScratch`: the five parallel lists per iterated dimension (dimension, node count, nodes, weights, node index) are one list of `misc::IteratedDim`
  (32 bytes) → 4 allocations fewer per thread and call (9 → 5; a call at 2 t: 20 → 12, at 1 t: 11 → 7). `sumOverRows`, `updateWeightProducts`, `setUpIterDims` read the struct.
- No reuse across calls, no new lifetime rule, no special path, no option; results bitwise equal.
- Files: `miscellaneous/data_scratches/{weighted_sum_scratch,iterated_dimension (new)}.hpp`, `tools/operators/weighted_sum/weighted_sum_tools.{hpp,cpp}`,
  `combigrid/claude/module-reference.md` (class + allocator note). Existing files +29 / −52 lines; new file 36 lines, mostly banner and docs.

## Gain vs. cost
- Gain: 0.2–1.1 µs per default call at ≥ 2 t for d1–d3 L0/L1 (micro), 1 t 1.02–1.07x. Judged e2e: neutral (suite 1.002x, `refine/` 1.017x = allocator state).
  At d1 / d2 about half of what an allocator without the slow path would give, at d3 almost all (table below). Of WP-139b1's regression (cc d2 L1 16 t
  4.75 → 6.84 µs, measured then) about 0.6 µs remain (now 5.33).
- Cost, **tiny SG `quadrature` (table per call by default) and `interpolate` with the option off**: at 2 t `quad cc d3 L1` 8.1 → 9.6–11.4 µs, `cc d2 L2` 0.71x in one series and
  1.02x in another, `interp option off equi d2 L1` 8.3 → 9.5 µs; at 4 t `quad` 0.87–1.12x. Others gain; 1 t 1.04–1.16x, 8 / 16 t 0.94–1.21x. Cause: two threads want the same
  weight-table row at the same moment and sleep on its mutex. Time follows the futex sleeps (`proto/context-switches.txt`), not the allocations. Exists on HEAD too (`quad cc d2 L2`);
  any timing shift moves it. Default `interpolate` (kept weights) never sleeps.
- Memory: geomean B/A 0.998; 3 `MEM-` / 1 `MEM+` in `refine/` d100, all gone with a fixed mmap threshold (0.994–1.008).
- API / functionality: none (no umbrella header, no Python change).
- Maintainability / readability: 5 members → 1, 8 loop locals → 3, one index instead of five lists; one more file with a plain struct (like `ProjectedTrieNode`).

## Tests
- Pinning tests (passed on the unchanged code): `interpolation_kernel_pinning`, `interpolation_pinning`, `vector_global_interpolation`, `operator_exceptions`,
  `repeated_operator_calls`, `thread_count_independent_operators`, the quadrature suites.
- New tests: none (nothing is reused across calls, so the reuse tests of the prompt do not apply).
- Results: debug 3x ✓ · normal 3x ✓ · ASan ✓. The three repeats ran side by side with `OMP_NUM_THREADS=5` and different seeds.

## Reference check
- `perf.py refcheck`: OK, 188 / 0 / 0 at 1 and 16 threads; `perf_reference` records bitwise equal before / after at 1 and 16 t.

## Benchmarks (A = WP-141-before, B = WP-141-after; speedup = A/B)
L1 micro, `OPENBLAS_NUM_THREADS=1` at 2 / 16 t (`micro-t{1,2,16}.md`); no case `SLOWER`:

| case (`micro/interp/`) | 1 t | 2 t | 16 t |
|---|---|---|---|
| `sg/cc/b0/d1/L0` | 1.66 → 1.57 µs, 1.060 | 4.32 → 3.62, 1.202 | 7.05 → 6.00, 1.157 |
| `sg/cc/b0/d2/L1` | 3.38 → 3.30, 1.024 | 4.31 → 4.09, 1.052 | 6.39 → 5.33, 1.207 |
| `sg/equi/b0/d2/L1` | 3.40 → 3.27, 1.035 | 4.34 → 4.11, 1.056 | 6.44 → 5.38, 1.182 |
| `sg/cc/b0/d3/L2` | 37.1 → 36.7, 1.015 | 21.5 → 20.6, 1.051 | 10.7 → 10.3, 1.033 |
| `sg_fresh_table/equi/b0/d2/L1` | 5.54 → 5.10, 1.087 | 7.35 → 6.31, 1.174 | 32.8 → 32.6, noise |
| `quad/process_tg/{equi,cc}/b0/d10/L4` (hot row loop) | 1.025 / 1.020 | – | – |

Allocator bound, own program (`proto/tiny_calls.cpp`, `proto/v1.txt`; default `interpolate`, µs, "shim" = WP-33 (c): `operator new` aligned from 1 KiB on, else `malloc`):

| grid | 2 t: before / this / shim | 16 t: before / this / shim |
|---|---|---|
| cc d1 L1 | 4.53 / 3.71 / 2.64 | 6.22 / 5.44 / 4.58 |
| cc d2 L1 | 4.75 / 3.96 / 3.01 | 6.38 / 5.61 / 4.79 |
| cc d3 L1 | 5.22 / 4.05 / 3.97 | 6.13 / 4.97 / 4.92 |
| cc d10 L1 (b1) | 5.17 / 4.91 / 5.06 | 5.26 / 5.10 / 5.41 |

L2/L3 e2e (16 t, `e2e.md`), sums of `total`: suite 13.226 → 13.196 s (1.002x), `expensive/` 10.098 → 10.102 s, `refine/` 1.247 → 1.226 s, `refine/ expensive` 1.221 → 1.218 s.
One `SLOWER`: `quad/sg/cc-uq/b0/d2/L20` 0.947 [0.907, 0.990]; repeated with 12 rounds 0.982 [0.947, 1.019] = noise (`quad-d2-L20.md`; a loss of a few % is not excluded).
`refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: 1.002 [0.991, 1.012], 33.4 → 33.6 MiB; with `mmap_threshold=131072` 1.015 [1.012, 1.017], 27.6 → 27.5 MiB (8 rounds each).

## Attempts not kept
- **v2** = this + no `weightsOfDim` (callers write `iterDims[dim].weights`, compacted in place; `proto/variant-v2.patch`): default calls mostly another 0.1–0.35 µs faster (16 t d2 L1 5.64 → 5.32; 2 t d3 L1 not),
  but an input that is overwritten in place is a new rule for three callers, and `quad cc d3 L1` hit 16 µs (mutex). Available if the owner prefers it.
- **v3** = this + no temporary buffer in the weight table's sort (`proto/variant-v3.patch`): ≤ 0.3 µs on calls with a new table, default calls unchanged; not worth a longer sort key.
- The two extra allocations of a per-call table (slot offsets, block list): no simpler form found, both are needed by growing tables; not measured.

## Profile shift / follow-ups
- **Correction of the cause** (LESSONS, WP-139b1): glibc 2.43 keeps 16 chunks per size, not 7. `posix_memalign(64)` gets slow from the 9th held chunk (≤ 24 B) / 5th (40–128 B) on
  (`proto/tcache_knee.txt`), presumably because the remainders of the aligned carving fill the lists. `tcache_count=64` no longer helps (0.85–1.14x).
- **WP-33 (c) input**: clearly better on tiny calls and for every operator: at 2 t SG `interpolate` 1.02–1.74x, DSG `interpolate` 1.08–1.61x, SG `interpolateLinear` 0.99–1.39x; 1 t ≈ 1.0–1.1x.
  Not measured: e2e, memory, false sharing (WP-23: 0.982x without base's `operator new`; WP-32).
- **Same pattern elsewhere**: DSG `interpolate` yes (d2 L1 32, d10 L1 113 allocations at 2 t; not covered by this change). SG `interpolateLinear` no (6 allocations).
- **New idea**: row mutex of `NodeWeightTable` on tiny grids: up to 0.14 sleeps per call with this change (HEAD 0.03, v2 0.6), equi d2 L1 with a new table 33 µs at 16 t vs. 5.5 µs at 1 t. Options: tables of few nodes computed
  before the region, or a short spin before sleeping. Affects SG `quadrature` by default.
- Docs: keep the grid and default options for many calls on tiny grids; `OMP_NUM_THREADS=1` is the fastest setting there (cc d2 L1 2.0 µs vs. 5.6 µs at 16 t).

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`). **Careful**: it also reverts the master's uncommitted docs
(`CLAUDE.md`, `module-reference.md`, `perf/*.md`): commit them first or pass `--keep`.
