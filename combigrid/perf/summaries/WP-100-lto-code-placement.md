# WP-100 — Stable code placement of hot loops under LTO (+ merged WP-96)

Status: PROPOSED · Date: 2026-12-01 · Base commit: e18157919
Recommendation: owner decision needed — keep the source pin `[[gnu::used]]` on `forEachGPWithGlobalWeight` (bitwise neutral; `quad/dsg/` 1.012–1.037x, −447 ms; robust against the WP-99 flip), or the zero-change pin `nocf_check`; adopt no flag.
Machine: `perf.py calibrate` ratios e2e 1.002 / 1.001, micro 0.995 / 0.997 (burst / sustained; before the final A/Bs 1.001 / 0.998, 0.996 / 1.003)

## Change
- Mechanism confirmed (`results/WP-100/placement.py`, `placement-matrix.md`). The scalar row loop is byte-identical apart from the entry `endbr64`. With it, the hot unrolled loop sits at +0x91e (offset 30 mod 64); without it at +0x90e (offset 14). Whether the function has the `endbr64` depends only on whether LTO promotes it (`.lto_priv`). A/B of these two otherwise identical builds: all 9 `quad/dsg/` 1.013–1.036x faster at offset 30.
- `deltas_sparse_grid_weighted_sum_tools.hpp`: `[[gnu::used]]` on `forEachGPWithGlobalWeight` (+ `@note`). The compiler then treats the function as referenced from outside, so under `-fcf-protection` it always gets the `endbr64`, whatever the LTO partitioning. The emitted code equals the `.lto_priv` version of WP-99-before (same hash). Without `-fcf-protection`, no function has an `endbr64`, so the placement is fixed in that configuration as well. `[[gnu::cf_check]]` does not do this for local functions (tested).
- Files: `combigrid/src/sgpp/combigrid/tools/operators/weighted_sum/deltas_sparse_grid_weighted_sum_tools.hpp`; tooling in `results/WP-100/` (variant builds of a commit / patch / flags, placement report, A/B chains, part B scripts).

## Gain vs. cost
- Gain: e2e cross-section `^(quad|interp|interplin)/(sg|dsg)/` 35.207 → 34.760 s (**1.013x, −447 ms**). All 9 `quad/dsg/` 1.012–1.037x (d10 equi 5.536 → 5.378 s, cc-uq d10 6.975 → 6.825 s). `interp/dsg` (same row loop) 1.013–1.022. No case SLOWER. This recovers WP-99's placement loss (WP-99-before level 5.371 s).
- Robustness (the WP's main value; `^quad/dsg/` sums, 5 rounds):
  - WP-99 pair rebuilt with the pin (commit 45640c71f vs HEAD): 17.599 vs 17.629 s, 0.998x (cases 0.993–1.000). With default flags the same pair gives 0.964–0.977.
  - A 9.8 KB dead-code perturbation moves the loop by 4 KiB-offset only: 1.001x.
  - Three perturbations with default flags (0.4 / 3.4 / 9.8 KB, early / late TU) never flipped the `endbr64`; only the commit pair did. Flips are rarer than the 4 KiB drift, which is neutral on e2e.
- Micro (1 t, 10 rounds): `micro/dsg/row_loop/equi/b0/d10/L7/s256` **0.729** (128 → 199 ms). The other row-loop b0 cases are 0.93 / 0.95 and b1 d20 1.007; process_all_tgs, interp and interplin are within noise. Mechanism: at offset 30 the 1-thread micro is bimodal again within each process (≈ 124 vs. ≈ 200 ms; LESSONS "Bimodal row-loop micro" dates from WP-92, also offset 30). At offset 14 it ran at 129 ms in all 20 processes. No placement is fast for both the 16-thread e2e and the 1-thread micro; e2e (L3) ranks.
- Memory: geomean B/A 1.006, 0 flags; largest `quad/sg/cc-uq/b0/d2/L20` 171.9 → 182.1 MiB (1.059, spread 9.7 / 8.4 %, unflagged, code not involved).
- API / functionality: none; results bitwise identical (`perf_reference` 1 / 16 t, 146 cases each).
- Maintainability: one attribute + a 9-line note. GCC / Clang attribute; compilers without it ignore it.

## Tests
- Pinning tests (passed on the unchanged code): all DSG quadrature / global-interpolation tests (`deltas_sparse_grid_*`, `quadrature_test`, `dsg_global_interpolation`); bitwise equality shown by the reference diff.
- New / extended tests: none (no behavior change).
- Results: debug `test --repeat 3` ✓ (before and after) · normal `--repeat 3` ✓ · ASan n.a. (attribute only).

## Reference check
- `perf.py refcheck`: WARN, the known `interp/sg/equi/b0/d2/L5/cos-shifted` (×2.34, unchanged since earlier WPs; identical on WP-100-before). Reference outputs before = after bitwise.

## Benchmarks (A = WP-100-before, B = WP-100-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread, 10 rounds; `micro.md`):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| micro/dsg/row_loop/equi/b0/d10/L7/s256 | 128.22 ms | 199.45 ms | 0.729 | [0.651, 0.817] |
| micro/dsg/row_loop/cc/b0/d7/L10/s64 | 89.26 ms | 93.66 ms | 0.952 | [0.907, 0.999] |
| micro/dsg/row_loop/equi/b1/d20/L6/s256 | 30.98 ms | 30.77 ms | 1.007 | [1.000, 1.013] |
| micro/quad/process_all_tgs/cc/b1/d10/L5 | 44.04 ms | 43.99 ms | 1.003 | [0.994, 1.012] |

L2/L3 e2e (16 threads, 5 rounds; `e2e.md`):

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.535 s | 5.377 s | 1.029 | [1.025, 1.032] |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.975 s | 6.825 s | 1.024 | [1.018, 1.030] |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.181 s | 1.139 s | 1.037 | [1.033, 1.041] |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.194 s | 1.171 s | 1.020 | [1.012, 1.028] |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.155 s | 1.141 s | 1.012 | [1.008, 1.015] |
| interp/dsg/cc/b0/d5/L6/p64 | total | 176.42 ms | 174.57 ms | 1.013 | [1.000, 1.027] |

Sum of medians (48 cases): A = 35.207 s, B = 34.760 s, saved = 447 ms · Full reports: `combigrid/perf/results/WP-100/`

Peak memory: geomean B/A = 1.006, 0 MEM flags · process floor A = 10.5 MiB, B = 10.6 MiB

Options (all on `^quad/dsg/` vs default = WP-100-before; "WP-99 flip" = HEAD and 45640c71f built with the option; full build 16 j: default ≈ 255–330 s):

| option | WP-99 flip pinned? | `quad/dsg/` sum vs default | other effects / cost |
|---|---|---|---|
| S `[[gnu::used]]` (kept) | yes (both `endbr64`, +0x91e) | 1.026x (−452 ms) | micro row_loop bimodal (0.73) |
| S `[[gnu::nocf_check]]` | yes (both none, +0x90e); `.text` = today | 1.000x (identical code) | none: freezes today's numbers |
| S asm `.p2align 5` before the loop | yes (offset 26 both) | 1.024x | nops per row, asm in source; micro 0.916 |
| F1 `-flto-partition=one` | yes (no promotion, +0x90e) | 0.992x | full build 433 s (+70 %), incremental rebuild 15 → 40 s |
| F2 `--param=lto-partitions=8` | **no** (old commit still flips) | = default (HEAD byte-identical) | – |
| `-flto-partition=1to1` | yes (both `.lto_priv`, +0x91e) | 1.023x | cross-section 1.012x but 3 SG quad SLOWER 0.981–0.986; build 320 s, incr. 19 s |
| F3 `-falign-loops=32` | mod 32 only (offset 14 vs 46 mod 64) | 1.023x (b1 / d3 ≈ 1.00) | every loop padded; GCC does not align this loop head |
| `-fcf-protection=none` | yes (no `endbr64` anywhere) | 1.004x | drops CET hardening (distribution default) |

## Attempts not kept
- `[[gnu::cf_check]]`: no effect on local functions (no `endbr64` emitted).
- Flags F1 / F2 / F3 / `1to1` / `cfnone`, asm `.p2align`: measured as above, not adopted (flags = owner decision; asm variant reverted). Snapshots `v-*` in `.work/snapshots/`.

## Profile shift / follow-ups
- Part B, cc-uq d2 L20 (merged WP-96): not the part-A mechanism. `sumOverRows` is identical and at the same offset (mod 64 = 8) in WP-92-before / after, and is not `.lto_priv`. At **1 thread the operator is identical** (2720 vs 2720 ms, 3 + 3 processes; cycles −1.8 %, op-cache misses −27 %). At 16 t the after build has *fewer* total cycles (−5 %) but more operator wall time, so the loss is idle time / critical path at 16 t, not slower code. No generic fix identified → documented effect (`partB-perfstat*.txt`). Follow-up if wanted: per-thread TG timelines of that case.
- Part B memory (`interplin/dsg/equi/b1/d2/L16/p16384` +0.9 MiB in WP-92): malloc arenas. With `MALLOC_ARENA_MAX=1`, before / after are 21.5–21.8 / 21.4–21.8 MiB (8 processes each). HEAD is at 18.6–19.7 MiB (WP-99 removed the index copy) → nothing to fix (`partB-peak-rss.txt`).
- LESSONS update suggested: the bimodal row-loop micro belongs to the offset-30 placement. Later DSG WPs judge `micro/dsg/row_loop` b0 over ≥ 10 processes, or by e2e.
- Other hot functions are not pinned (`sumOverRows` is exported → always `endbr64`, stable). Same check for a new hot `noinline` local function: `placement.py`.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
