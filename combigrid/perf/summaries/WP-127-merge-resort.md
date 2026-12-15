# WP-127 — Refinement steps: merge the new MIs into the canonical order instead of a full re-sort

Status: PROPOSED · Type: optimization · Date: 2026-12-15 · Base commit: 7277f0da4
Recommendation: accept — the grid update after a refinement step is 1.6–1.9x faster (e2e `update`), `refine/` −74…−90 ms per pass (1.07–1.09x), `refine_steps10` 1.24–1.31x at d50 / d100; order and all results bitwise; small, explained costs on two generation micro cases (owner to weigh, see Gain vs. cost).
Machine: `perf.py calibrate` e2e 1.007 / 1.000, micro 0.997 / 1.007 before the A/Bs (start: 1.002 / 0.999 / 0.997 / 1.000)

## Change
- `CTCoeffMIClosure` remembers the index ranges of both parts' sum-lex tails from its last `sortLargestFirst` (`sumLexRanges_`, owner's name: kept through insertions, which append; reset by `permute`; copied with the closure). `sortLargestFirst(span<const size_t> nGP)`: (1) check whether the closure is in order already (c ≠ 0 prefix + per part `headCountIfLargestFirst`: heads in front and sorted, tail sum-lex by the parallel 64-chunk check) → nothing to do; (2) else one order of the whole set: stable c ≠ 0 / c = 0 partition **as indices** (no separate partition permute), each part ordered in place by `largestFirstOrder`, one `permute`.
- `tools::sparse_grid::largestFirstOrder(mis, nGP, sums, sumLexRanges, part)` (per part, on an index list): members of the remembered ranges keep their relative order (filtering a sorted sequence keeps it sorted, so coefficient changes c ≠ 0 ↔ c = 0 and floor crossings need nothing special), the others (former heads, inserted MIs; all for a fresh closure) are checked and else LSD-radix-sorted (unchanged radix, keys per position of the index list), then `std::inplace_merge`d; then heads to the front and stable-sorted by size (as before over sum-lex input, so ties need no comparison sort). The old `partitionByCoefficient`, `sumLexOrder` over all rows, `placeHeadsFirst(seq)` / `sortHeads` are gone; `isTailSumLex` → generic `isSumLex(…, tgOf)` (also used for the loose list).
- Files: `tools/sparse_grid/tensor_grid_order.{hpp,cpp}`, `multiindices/ct_coeff_mi_closure.{hpp,cpp}`; tests (below); `benchmarks/perf/perf_dim_adapt_ref_micro.hpp` (new `assign_grown`); docs `claude/module-reference.md` (TG order paragraph). CLAUDE.md §6 "Tensor-grid order" stays true (not changed). Python: no binding change needed (`sortLargestFirst` is `%ignore`d); `SG_PYTHON=1` rebuild, 14/14 examples, `results/WP-127/python_checks.py` (step-wise refine == fresh grid) ✓.

## Gain vs. cost
- Gain (e2e 16 t, full suite run): `refine/` sum 1.094 → 1.020 s (−74 ms, 1.072x; 8-round repeat −90 ms 1.088x; `OMP_WAIT_POLICY=passive` −76 ms 1.079x). Step-wise cases: `update` 1.58–1.83x, `refine`/`total` 1.04–1.14x (d100 10 calls 195 → 172 ms, d100 no boundary 300 → 261 ms, d50 osc 95 → 85 ms). `refine/ expensive` −16 ms (1.010x). Suite 36.431 → 36.384 s (1.001x, neutral), `expensive/` 1.000x. MI-vector generation e2e 1.06–1.18x (`mivec/sg/cc-exp/b1/d5` 1.59 → 1.36 ms, `expensive/mivec/*` d15 / d20).
- Costs (micro, 1 t, both allocators): complete SG grids whose heads are not in front (sum-lex generator output) `gen/sg/equi/b1/d10/L7` 0.96x (+60 µs), `b0/d5/L10` 0.97–0.98x (+5 µs), `gen/dsg/equi/b0/d3/L16` 0.98x (+3 µs): two extra O(n) passes (failed check + partition indices). Shuffled DSG assignment `dsg_assign_shuffled` d15 / d20 0.91–0.96x (+2–3 ms of 29–54 ms): the radix sort now reads the levels through the index list (+5 % instructions in `radixKeys`) and gathers the result; before, the (here: trivial) partition left a contiguous part. In e2e these generation effects are within noise (`interp/dsg/cc/b0/d7/L4/p16` generation 0.969x = +3 µs flagged).
- Memory: full suite geomean B/A 0.999, 0 MEM+, 1 MEM− (`refine/sg/cc-gauss/bnone/d100/…/s10/n1M/cheap` 55.8 → 46.5 MiB; presumably the radix key matrix (passes × n) and the second order vector no longer allocated per step).
- API / functionality: none (order contract unchanged, results bitwise). `sortLargestFirst` takes `span<const size_t>` (not modified any more; source-compatible, not bound in Python).
- Maintainability: src +134 lines net (`tensor_grid_order.cpp` 252 → 346, `.hpp` 57 → 84, closure +13 / +15; ≈ half docs): run separation, merge and the generic chunk check are new; the closure has one more member (two index ranges) and two private helpers instead of `partitionByCoefficient`. Complexity S–M as planned.

## Tests
- Pinning (passed 3/3 debug on the unchanged code): `mi_closure_order`, `ct_coeff_mi_closure`, `SparseGridBase_tensor_grid_order`, `SparseGridBase_updateClosureDependentData`, `dim_adapt_ref_sparse_grid_refine` (fresh-grid equality after each call), plus the new ones below.
- New: `mi_closure_order/sort_after_insertions_equals_full_sort` (d 1 / 2 / 5 / 12, steps 0 / 1 / few / 600, point counts 2^|ℓ| or hashed heavy-tailed counts that change per step; counts > 100 part changes and > 100 floor crossings; copy keeps the ranges; permuted closure), `…_large` (24 000 MIs d6, above the parallel thresholds), `dim_adapt_ref_sparse_grid_refine/step_wise_calls_equal_fresh_grids` (SG d2 / d7 up to 11 737 MIs, incl. calls that add nothing), `SparseGridBase_tensor_grid_order/Grown_Closures_Equal_Fresh_Grids` (SG and DSG: closure grown by insertions and assigned back == fresh grid, contract, operator results bitwise on small grids).
- Results: debug `test --repeat 3` ✓ · normal `--repeat 3` ✓ · ASan ✓ · `SG_PYTHON=1` + examples ✓.

## Reference check
- `perf.py refcheck`: WARN (1 and 16 t) — the same 3 pre-existing lines as `WP-127-before` (`interp/{sg,dsg}/equi/b0/d2/L5/cos-shifted`, `interp/dsg/equi/b0/d1/L6/cos-shifted`, since WP-120). `perf_reference` diff before / after: **0 lines** at 1 and 16 t (incl. the 9 `refine/` cases with refined closures).

## Benchmarks (A = WP-127-before, B = WP-127-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread, one case per process; default allocator, tuned in parentheses; all in `micro-summary*.txt`):

| case | A | B | speedup (tuned) | 95% CI |
|---|---|---|---|---|
| dim_adapt_ref/refine_steps10 d10 | 15.68 ms | 15.05 ms | 1.056 (1.061) | [1.034, 1.078] |
| dim_adapt_ref/refine_steps10 d50 | 86.64 ms | 66.39 ms | 1.302 (1.240) | [1.292, 1.311] |
| dim_adapt_ref/refine_steps10 d100 | 158.76 ms | 121.95 ms | 1.300 (1.299) | [1.288, 1.312] |
| dim_adapt_ref/assign_grown d10 / d50 / d100 (new: update after a step) | 0.64 / 9.05 / 15.78 ms | 0.46 / 5.82 / 8.17 ms | 1.38 / 1.55 / 1.93 (1.39 / 1.93 / 1.94) | all faster |
| dim_adapt_ref/assign_unsorted d10 / d50 / d100 | 0.70 / 6.68 / 15.95 ms | 0.54 / 5.90 / 15.26 ms | 1.30 / 1.13 / 1.04 | faster |
| dim_adapt_ref/refine (1 call) d10 / d50 / d100 | 7.98 / 37.03 / 79.50 ms | 8.01 / 36.14 / 78.75 ms | 1.01 / 1.03 / 1.01 | ~ / faster / faster |
| dim_adapt_ref/engine, refine_adds_nothing (all d) | | | 0.99–1.00 | noise |
| gen/mivec_sg, mivec_dsg d10 S12 n1000 | 10.44 ms | 9.71–9.76 ms | 1.07 (1.08) | faster |
| gen/mivec_dsg d20 S10 n300 | 4.19 ms | 3.94 ms | 1.060 (1.058) | faster |
| gen/sg/equi/b1/d10/L7 | 1.40 ms | 1.46 ms | 0.960 (0.962) | SLOWER |
| gen/sg/equi/b0/d5/L10 | 190.7 µs | 195.5 µs | 0.979 (0.969) | SLOWER |
| gen/dsg_assign_shuffled d15 / d20 | 29.26 / 53.99 ms | 31.50 / 54.93 ms | 0.913 / 0.959 (0.934 / 0.941) | SLOWER |
| gen/complete_closure, sg/cc d20 L5, sg/cc b0 d2 L20, dsg d15 / d20, dsg_assign_generated | | | 0.99–1.00 | noise |

L2/L3 e2e (16 threads; full suite 5 rounds `e2e.md`; `refine/` 8 rounds `e2e-refine-r8.md`, passive `e2e-refine-passive.md`):

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total / update | 195.41 / 52.15 ms | 172.34 / 28.47 ms | 1.136 / 1.830 | [1.130, 1.141] / [1.820, 1.840] |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total / update | 299.92 / 74.23 ms | 260.71 / 43.13 ms | 1.142 / 1.719 | [1.108, 1.176] / [1.712, 1.726] |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total / update | 95.38 / 25.79 ms | 85.14 / 15.39 ms | 1.122 / 1.675 | [1.110, 1.133] / [1.669, 1.681] |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total / update | 187.67 / 20.18 ms | 181.38 / 12.24 ms | 1.043 / 1.659 | [1.019, 1.069] / [1.635, 1.682] |
| refine/sg/cc-gauss-m4/b1/d50/…/s10/n1M/c1us-cached | total / update | 200.81 / 18.43 ms | 191.93 / 11.55 ms | 1.044 / 1.580 | [1.005, 1.083] / [1.532, 1.629] |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 5.70 ms | 4.66 ms | 1.222 | [1.216, 1.228] |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 436.9 µs | 464.4 µs | 0.946 | [0.905, 0.990] |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.59 ms | 1.36 ms | 1.176 | [1.157, 1.195] |
| expensive/mivec/{sg,dsg}/cc-exp/b1/d20/S10/n300/c1us | generation | 2.16 ms | 1.92 ms | 1.13 / 1.14 | faster |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 121.6 µs | 125.0 µs | 0.969 | [0.956, 0.982] |

Sum of medians: suite A = 36.431 s, B = 36.384 s (1.001x) · `expensive/` 15.696 → 15.697 s · `refine/` 1.094 → 1.020 s (−73.8 ms, 1.072x) · `refine/ expensive` 1.660 → 1.643 s (1.010x). No foreign-load WARN in any e2e report. Full reports: `combigrid/perf/results/WP-127/`.

Peak memory (full suite): geomean B/A = 0.999, 0 MEM+, 1 MEM− (`refine/…/bnone/d100/…` 55.8 → 46.5 MiB, 0.833); largest B/A `quad/sg/cc-uq/b0/d2/L20` 172.3 → 185.2 MiB (1.075, unflagged: inside its spread). Process floor A = 10.8 MiB, B = 10.7 MiB.

## Attempts not kept
- v1: heads sorted by a full comparison sort (size, then sum-lex) from storage order + separate member and order vectors: complete SG generation 0.47–0.51x (`sg/equi/b1/d10/L7`, `b0/d5/L10`; many equal sizes → lexicographic comparisons; extra n-sized allocations → page faults) → v2: sum-lex first, then stable sort by size (as before), order computed in place on the index list.
- Radix gather fused into the last counting pass (needs a copy of the input instead): 1.00x vs v2 → kept the simple gather. Remaining shuffled-DSG cost (index-list radix): not removed; a contiguous special path would be a dispatch.
- Micro A/B reports with single-round foreign load 2.1–2.5 % (midnight logrotate) were repeated; the numbers above are from clean or repeated runs (consistent within ±2 %).

## Profile shift / follow-ups
- `refine_steps10` d100 after (1 t): sort ≈ 8 % (was ≈ 24 %: `largestFirstOrder` 3.8, `radixKeys` 2.1, merge 1.2, head sort 1.0), meta pass 10.9 % now the largest grid-side item (`computeMetaValues`: nGP of all MIs per step; WP-122 v6 "grid keeps point counts" was dropped for first-touch effects), engine items next (`pointCount`, `storeBatchValues`, `isAdmissible`, candidate `memcmp`). → WP-111 (engine), possibly an incremental meta pass.
- **Owner decision (12-15): option (b) kept, option (a) skipped.** WP-121 option (b): the merge needs one order of the whole set (MIs change parts), so the partition is now part of the index order (one permute) — this *is* a composed permutation, but without option (b)'s gathered n·d copies (the cause of WP-121's default-allocator 0.86–0.92x), so no scratch owner is needed; default and tuned allocator measure alike. If the owner wants the separate partition permute back, the remembered ranges would have to be remapped through it (per-MI range ids, + n bytes permuted along) — not recommended.
- WP-121 option (a) (instruction keeps its closure sorted; owner: skip): after WP-127 the grid-side sort of an MI-vector closure is ≈ 9 % of `gen/mivec_sg` d10 (radix + order) and the permutes ≈ 7 % (`profile-mivec-after.txt`); option (a) would move the radix into the instruction (once per instruction), the grid would still check, place heads and permute → at most ≈ 0.8 ms per grid at d10, worth it only when one instruction builds several grids.
- Owner question (12-15) `largestFirstOrder` on sub-views instead of an index list: needs contiguous parts, i.e. a partition permute first (what option (b) removes; the ranges would need remapping) or gathered copies (WP-121's n·d regression) → index list kept; sub-views are used where parts are contiguous (`headCountIfLargestFirst`). Rename `sumLexRuns_` → `sumLexRanges_` (owner), helpers `separateRanges` / `inRange`.
- Shuffled DSG assignment 0.91–0.96x could be recovered by radix-sorting contiguous rows when a part is contiguous (special case) — not done (dispatch); realistic inputs (complete, MI-vector, refinement) do not hit it.
- Documentation backlog: "the closure remembers its sum-lex ranges: a copy of a grid's closure grown by insertions and assigned back re-sorts incrementally; any `permute` drops that knowledge" (header docs done; manual / AI docs: module-reference updated).
- Tooling: micro A/Bs of 1-s rounds trip the 2 % foreign-load WARN on single blips (one round at 2.5 %); consider requiring two rounds or a longer window for micro.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
