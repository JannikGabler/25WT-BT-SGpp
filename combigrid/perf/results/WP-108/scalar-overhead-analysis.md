# WP-108 — where the scalar refinement's 1–3 % come from

Variants (snapshots in `.work/snapshots/WP-108-*`; dar binaries in `.work/WP-108/<v>/`):
v1 = generic strided walk; v2 = + separate scalar walk (sum in a register); v3 = v1 + range insert
of records (= final, `WP-108-after`).

## Scalar dar pipelines, 16 threads (`tools/ab_dar.py`, 5 rounds × 5 samples)

| comparison | cases | sum of medians A/B | SLOWER / faster |
|---|---|---|---|
| before → v1, cheap only, 3 rounds | 36 | 0.980 | 8 / 1 |
| before → v2, cheap plain d50/d100 | 12 | 0.975 | 11 / 0 |
| before → v3, cheap plain d50/d100 | 12 | 0.978 | 11 / 0 |
| before → after, all scalar cases (`dar/scalar-t16.md`) | 74 | 0.991 | 28 / 2 |
| same, `OMP_WAIT_POLICY=passive` (`dar/scalar-t16-passive.md`) | 74 | 0.998 | 13 / 3 |
| before → v3, d100 plain, tuned glibc allocator | 8 | 0.976 | 4 / 0 |

1 thread (v2, gain cheap plain d50/d100): 0.976–0.992; c1us cases at 16 threads lose about the same
absolute time (0.3–1 ms at d100) as cheap ones → serial per-call cost, not per-point work.

## Instruction counts (callgrind, `dar/gain/osc/cheap/plain/d100`, 1 thread, 1 call)

| part | before | v2 | v3 |
|---|---|---|---|
| `SparseGrid::refine` (inclusive) | 172.04 M | 174.48 M | 174.12 M |
| indicator `computeBatch` | 108.78 M | 109.55 M | 110.11 M |
| engine `refineOne` | 29.22 M | 30.14 M | 29.22 M |
| `SGNodeHandler::update` | 9.14 M | 9.86 M | 9.86 M |

- v3's own extra work: indicator +1.33 M (+0.8 % of refine): dispatch per TG, strided walk
  (+0.22 M), record inserts via span, the serial ranking-norm loop (0.08 M).
- v2: LTO stopped inlining `MIDownwardsClosure::find` into the engine's `isAdmissible`
  (`objdump`: a call appears) → `refineOne` +0.9 M; v1 / v3 keep it inlined → v2 dropped.
- `SGNodeHandler::update` +0.72 M: `keyIdx` in an `unordered_map` keyed by `NodeLineKey`, whose
  hash includes the node family's singleton address → probe counts depend on the library layout,
  not on this change (code untouched).

## Engine micro (`micro/dim_adapt_ref/refine_adds_nothing/d100`, 1 thread, `perf stat -r 3`)

before vs. v3: instructions 8 618.6 M vs. 8 616.0 M (−0.03 %), cycles 2 363.9 M vs. 2 447.6 M
(+3.5 %), op-cache misses, i-cache misses, branch misses, L1d misses within ±5 %. Sampled cycles
(`perf record`, v3 − before): +2 319 of 78 225 samples in the micro binary's own unchanged
`SyntheticProfitIndicator::computeBatch` (std::pow loop), engine functions ±1 %. Untouched control
cases of the same A/B (`micro.md`): `closure_insert` 0.974–0.980, `closure_neighbours` 1.022–1.023,
`assign_*` 1.020–1.025 → code-placement band (README Pitfalls).

## 16 threads: spin-wait interaction

`perf record` at 16 threads (gain osc cheap plain d100): libgomp spin loops dominate (≈ 75 % of
cycles); the master's serial `MIDownwardsClosure::insert` (identical 183 instructions in both
libraries) takes +50 % cycles in v3 — its SMT sibling spins (`OMP_PLACES=threads`, close binding).
With passive waiting the A/B is 0.998. WP-105's note (serial code right after an OpenMP region runs
1.05–1.2× slower) is the same mechanism; small timing shifts of the serial parts change how much of
them overlaps the spinning.
