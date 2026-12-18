# WP-109 — Refinement R6: `DeltasSparseGrid` refinement (+ ex WP-115: DSG quadrature index rebuild)

Status: PROPOSED · Type: feature (+ merged optimization part) · Date: 2026-12-18 · Base commit: 828bfe357
Recommendation: accept (protected patches applied by the owner) — DSG refine works, `SparseGridBase::refine` pure
virtual with SG / DSG overrides (owner D1–D4), bitwise unchanged results, SG refinement / operators neutral, index
build 3–5.6x.
Machine: `perf.py calibrate` ratios e2e 1.003 / 1.000 (burst / sustained), micro 0.998 / 1.003

## Change
- `SparseGridBase::refine` **pure virtual** (owner D1, revised 12-18): each grid type decides whether and how it
  refines; no promise that every type is refinable (another type may use another refinement system or throw).
  `SparseGrid::refine` = HEAD's code (engine on its own handler); new `DeltasSparseGrid::refine` = the same ~10 lines
  with a call-local regular `SGNodeHandler` of the grid's storage (12 / 18 / 28 µs at d10 / 50 / 100); both end
  with the virtual `updateClosureDependentData()`; no shared helper (owner). DSG semantics = SG (D2): indicators
  see regular TGs, budgets count regular points, SG and DSG grow the same set with bitwise equal statistics /
  integrals; the cache is cleared (D3). Docs: `SparseGridBase::refine` states the general contract only; the
  algorithm, example and built-in indicators are on `SparseGrid::refine`, the DSG specifics on
  `DeltasSparseGrid::refine`.
- Ex WP-115 (D4): `CTCoeffTrie` built from the lexicographic order (LSD radix sort with mixed-radix digits of
  consecutive dimensions ≤ 4096 buckets, keys from the rows) + first difference of neighbours: node counts per depth,
  **one allocation**, nodes row by row — no per-parent counting sorts, no column copy. Same trie (tests vs. a naive
  reference; `perf_reference` bitwise). Phase probe on HEAD: trie ≈ 100 % of `DSGQuadIndex`, d100 = 56 ms of
  re-allocation + per-parent passes for 1.2 M nodes.
- Python: both classes' own `refine` wrapped as declared; its `%exception` (indicator registry) is part of
  `COMBIGRID_SPARSE_GRID_BASE_METHODS`, so both grids get it.
- Files: `grids/sparse_grid_base.hpp` (doc + pure virtual), `grids/{sparse_grid,deltas_sparse_grid}.{hpp,cpp}`, `miscellaneous/ct_coefficient_trie/
  ct_coefficient_trie.cpp`, doc refs in `dimension_adaptive_refinement/*.hpp`, `tries/trie_depth_grouping.hpp` (doc);
  `build/pysgpp/{combigrid,DimensionAdaptiveRefinement,Norms,SourceFunc}.i`; tests (below); `benchmarks/perf/
  perf_dim_adapt_ref_micro.hpp`; docs CLAUDE.md §2/§6/§7, `claude/module-reference.md`, `claude/python-bindings.md`,
  `perf/README.md`. src +253 / −143 (≈ half docs; refine doc moved).

## Gain vs. cost
- Gain: feature done (C++, Python, tests, judged cases as patch). Index build (1 t micro): refined d10 / d50 / d100
  2.97 / 5.59 / 5.13x (1.37 → 0.46, 31.1 → 5.6, 96.8 → 18.8 ms), complete equi b1 d20 L6 (`dsg/prepare`) 2.97x
  (95 → 32 ms). e2e: `quad/dsg/equi-exp/b1/d15/L7` 1.022x, `d20/L6` 1.036x operator (−23 / −26 ms); rest within noise.
- SG refinement neutral: `refine/` 1.005x, `refine/ expensive` 1.006x (all cases within noise or faster), micro SG
  `refine*` / `engine` 0.99–1.03x; DSG operators 0.99–1.04x; suite part 1.004x.
- Memory: geomean 0.973, 6 MEM−, 0 MEM+: `quad/dsg/equi-exp/b1/d15/L7` 50.7 → 34.3 MiB, `d20/L6` 81.2 → 52.5 MiB,
  `expensive/quad/dsg/.../d15/L5/c1us` 16.1 → 14.4 MiB (old trie's column copy + reallocations).
- API / functionality (agreed in session, `results/WP-109/decisions.md`): pure virtual `SparseGridBase::refine`,
  `SparseGrid::refine` unchanged (now `override`), new `DeltasSparseGrid::refine` (C++ and Python);
  `SparseGridBase` is abstract (it already had only protected constructors).
- Maintainability: the base has no refinement code (no node-kind branch); ~10 duplicated lines in the two overrides
  (accepted by the owner); trie build simpler data flow (two passes, three small helpers).

## Tests
- Pinning (passed on the unchanged code): all `dim_adapt_ref_*` suites, `SparseGridBase_tensor_grid_order/*`, DSG
  grid / operator / cross-call tests, `quadratureDelta_internals` (trie), new `ct_coefficient_trie` (trie == naive
  reference on sparse d ≤ 100, complete, single / empty inputs, shuffled input).
- New: `dim_adapt_ref_deltas_sparse_grid_refine` (13 cases: reference algorithm with all criteria variants, d10–50,
  equi / CC × offsets 0/1/2 × domains, built-ins (gain, gain × new points, gain × points; vector f) == SG run bitwise,
  budgets, step-wise == fresh DSG, 1 vs 16 threads, cache cleared + index == fresh index + quadrature bitwise, invalid
  criteria unchanged, indicator exception, node spans, base-reference dispatch); SG helpers templated
  (`grid_refine_test_tools.hpp`, SG test refactored, + multilinear interpolation up to d10). Python:
  `results/WP-109/python_checks.py` (DSG == SG refine, cache, exceptions) + WP-107 checks + both examples ✓.
- Results (final code): debug `test --repeat 3` ✓ · normal ✓ (×3) · `SG_PYTHON=1` build + Python checks ✓ (same
  output) · ASan ✓ on v3 (not rerun: the revision only moved the engine call into the overrides, same lifetimes).

## Reference check
- `perf.py refcheck`: WARN (16 threads), the 3 pre-existing `cos-shifted` interpolation WARNs of WP-128 /
  WP-109-before (unchanged values); the 3 new `refine/dsg` references OK. `perf_reference` before vs. after: the 155
  common records 0 diff lines (1 and 16 t); the 3 DSG records equal v3's (staged) output bitwise.

## Benchmarks (A = WP-109-before, B = WP-109-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread; `micro.md`):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| dsg/index_build/refined/cc/b1/d100/n22033 | 96.78 ms | 18.80 ms | 5.129 | [4.989, 5.272] |
| dsg/index_build/refined/cc/b1/d50/n17794 | 31.06 ms | 5.55 ms | 5.594 | [5.571, 5.617] |
| dsg/prepare/equi/b1/d20/L6 | 95.16 ms | 31.84 ms | 2.969 | [2.900, 3.039] |
| dim_adapt_ref/refine/cc/b1/d100/n22033 | 78.53 ms | 77.20 ms | 1.018 | [1.013, 1.023] |
| dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | 121.31 ms | 119.46 ms | 1.018 | [1.012, 1.023] |
| dim_adapt_ref/dsg_refine/cc/b1/d100/n22033 | 70.36 ms | 77.59 ms | 0.902 | [0.898, 0.907] |
| dim_adapt_ref/dsg_refine_steps10/cc/b1/d50/n17794 | 76.31 ms | 66.40 ms | 1.150 | [1.142, 1.158] |

`dsg_refine*`: A = the same steps via a subclass (DSG had no refine) with the engine destroyed *before* the update;
B keeps the engine alive through it (as HEAD's SG refine). Allocation order alone moves these cases ±10–15 %: with
A's lifetime (variant v2) every DSG case was 0.99–1.03x but SG `refine` d50 0.765x. Absolute: DSG refine d100
77.6 ms = SG 77.2 ms. Pure virtual vs. the previous base implementation (v3, `micro-pure-virtual-vs-v3.md`): all 21
refine / engine cases 0.98–1.01x, within noise except `dsg_refine` d10 0.984x [0.972, 0.996].

L2/L3 e2e (16 t, 40 cases `^(refine/|(expensive/)?(quad|interp|interplin|mivec)/dsg/)`, 5 rounds; `e2e.md`):

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.083 s | 1.057 s | 1.036 | [1.010, 1.063] |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.122 s | 1.099 s | 1.022 | [1.009, 1.036] |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 160.3 ms | 158.4 ms | 0.978 | [0.888, 1.077] |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 122.8 ms | 121.2 ms | 1.012 | [1.008, 1.016] |

Sums (total): suite part 18.641 → 18.573 s (1.004x), `expensive/` 1.004x, `refine/` 999 → 994 ms, `refine/
expensive` 813 → 808 ms. Peak memory: see Gain; process floor A = B = 10.7 MiB. (Run with v3; operators untouched
since.) Pure virtual vs. v3 on all 15 `refine/` cases incl. the new DSG ones (`e2e-refine-pure-virtual-vs-v3.md`):
all within noise, sums 0.997x / 0.995x, memory geomean 1.001, 0 MEM±.

## Attempts not kept
- First trie version (LSD per dimension on a column copy, one `appendSubVec` per depth): d50 2.7x but d100 only
  1.06x — 56 ms of reallocations; fixed by one `reserve`. Sparse (dim, level) comparator sort: d100 4.5 vs 10.5 ms but
  complete d20 L6 127 vs 33 ms → mixed-radix digits instead (7.2 / 18 ms). Depth-major node writing: no clear gain.
- v3: public virtual `SparseGridBase::refine` with a default implementation branching on the node kind (no
  overrides) — the first D1 decision; replaced by the pure virtual on the owner's request (base independent of the
  structure; no refinability promise); offered helper for the shared engine call declined. Performance equal (above).
- v2: engine and call-local nodes released before the grid's update: DSG ±2 %, SG `refine` d50 0.765x,
  `refine_steps10` d100 0.860x (glibc mmap-threshold / allocation order) → reverted (`micro-v2.md`).

## Profile shift / follow-ups
- Protected patches `results/WP-109/dsg-refine-cases.patch` (3 e2e `refine/dsg/.../then-quad-osc/*` + 3 reference
  cases, 155 → 158) and `noise-dsg-refine.patch` (75 → 78): applied and rehashed by the owner.
- `ClosureTrie` (DSG linear-interpolation index) still uses `groupByDepth`: same construction applies (follow-up).
- Refinement timings react ±10–25 % to allocation order of the update's large buffers (closure permute: 8.8 MB at
  d100) — candidate: reuse the permute buffers / avoid fresh mmaps (needs care: SG/DSG both).
- WP-107's `python_checks.py` predates WP-108 (`getIntegral()` → DataVector): fails at `math.isnan`; ran an adapted
  copy (all ✓). `perf_dimension_adaptive_refinement.cpp` (`dar/`) stays SG-only (DSG variant = follow-up if wanted).
- Docs backlog: refining a DSG = refining the set (indicators on regular TGs, SG quadrature kernel); the DSG pays
  after refinement (further quantities without a cache); a cached f during refinement evaluates exactly the DSG's
  distinct points (reference: `cacheInserts` = DSG `sumGP`). `refine` overrides must repeat the default argument.
- Process: the in-tree build was briefly exposed to a `git stash` round trip during a debug build (aborted, rebuilt;
  the owner's staged HISTORY / PLAN / STATUS restored to the index unchanged).

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
