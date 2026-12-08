# WP-117 — Canonical largest-first tensor-grid storage order (+ cleanups)

Status: PROPOSED · Date: 2026-12-06 · Base commit: cba829ef4
Recommendation: accept — the owner-decided design (WP-116) is in place with runtime neutral e2e (suite 0.999x, `expensive/` 0.999x, judged DSG cases 1.003x), −8 B/TG, one order instead of two (library code size ≈ unchanged); generation at the judged DSG cases is neutral, MIVec / small grids pay +0.1–0.7 ms / +10–120 µs (acceptance point, see below)
Machine: `perf.py calibrate` ratios e2e 1.004 / 1.000, micro 0.998 / 1.001

## Change
- `SparseGridBase::setTensorGrids` → `computeMetaValues` sorts every assignment into the canonical order (contract in the class docs): ≥ total/4096 points first by decreasing nGP, rest sum-lex, ties sum-lex. New `tools/sparse_grid/tensor_grid_order.{hpp,cpp}` (`sortTensorGrids`): nGP and |ℓ|₁ from the existing parallel pass; parallel check (64 fixed partitions) whether the tail (below the floor) is sum-lex — complete grids and already canonical inputs pass; else LSD radix sort (digits = dims d−1…0, then |ℓ|₁, grouped up to 4096 buckets per pass; keys precomputed in one parallel sweep) applied in place by a cycle walk; then the head is ordered (stable by nGP, sum-lex fix-up of tie runs only where needed) and moved to the front (tail shifted back segment-wise; no second copy of the levels).
- Dropped: `getTGProcessingOrder` / `tgProcessingOrder_`, `tensor_grid_processing_order.*` + test, `DSGGlobalInterpIndex::tgsBySize_`, `extensive_sparse_grid_generation.*` (partition helpers, dead `populateExtensiveSG`); MIVec output = colex closure. Operator loops (SG quad scalar/vector, DSG quad scalar/vector, SG + DSG `interpolate`): `schedule(dynamic)` over 0…nTG−1.
- `operator==`: sequence comparison (levels, coefficients) + domain nodes per (dim, level) slot (pointer fast path); O(nTG·d) instead of O(nTG²); TODO resolved.
- Docs: `SparseGridBase` class docs (order contract, accessors, `assignTensorGrids` / `setTensorGrids`, `operator==`), `MIVecSGGenInstr` class doc, `constants.hpp` (floor doc; new `ORDER_CHECK_PARTITIONS`, `RADIX_MAX_BUCKETS`), `combigrid.i` comment, `claude/module-reference.md`. CLAUDE.md (owner's file) is now outdated in §6 "`SparseGrid::operator==` is O(nTG²) — avoid in loops"; §2 has no order statement.
- Files: `grids/sparse_grid_base.{hpp,cpp}`, `tools/sparse_grid/tensor_grid_order.{hpp,cpp}` (new), `constants.hpp`, `tools/operators/{quadrature/quadrature_tools,quadrature/deltas_sparse_grid_quadrature_tools,global_interpolation/global_interpolation_tools,global_interpolation/deltas_sparse_grid_global_interpolation_tools}.cpp`, `miscellaneous/data_contexts/deltas_sparse_grid_global_interpolation_index.{hpp,cpp}`, `sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.{hpp,cpp}`, `build/pysgpp/combigrid.i`, `benchmarks/perf/perf_micro.cpp`, tests (below); removed 5 files (see above).

## Gain vs. cost
- Gain: operators neutral as predicted. e2e `total`: suite 35.779 → 35.829 s (0.999x, within noise), `expensive/` 15.677 → 15.686 s (0.999x); DSG b1 d20 L6 1.003x, d15 L7 1.003x (both ~). Two SLOWER: `quad/sg/{equi-exp,cc-uq}/b0/d10/L4` 0.988 / 0.986 = code placement (`sg_sumOverRows` loop identical code, alignment %32 8 → 24 per `results/WP-100/placement.py`; the order-independent 1-TG micro `quad/process_tg/*` moved −1…−1.5 % likewise).
- Generation (acceptance point; 16 t): e2e `generation` DSG b1 d20 L6 13.41 → 13.43 ms, d15 L7 6.04 → 6.34 ms (both ~ noise); MIVec SG ~ noise (+0.1–0.2 ms), `expensive/mivec/dsg` d20 3.24 → 3.80 ms, d15 1.12 → 1.21 ms; small grids +10…+120 µs (e.g. `interplin/sg/equi/b1/d5/L8` 119 → 240 µs) out of pipelines of ≥ 40 ms. Micro at 16 t: gen DSG d20 L6 3.90 → 4.28 ms, d15 L7 2.17 → 2.34, MIVec DSG d10 7.27 → 7.96, d20 3.55 → 4.02. Worst case (not in any judged pipeline): a shuffled assignment of DSG d15 L7 / d20 L6 2.6 → 24.6 ms / 5.6 → 38.4 ms (serial radix passes + cycle walk).
- Memory: −8 B/TG: grid heap DSG d20 L6 21.20 → 19.35 MB (−1.84 MB), d15 L7 −1.36 MB, SG d10 L7 −154 KB; DSG interp index −8 B/TG (d7 L4 39.5 → 35.3 KB). Peak RSS: geomean 1.008, 1 MEM− (`quad/dsg/equi-exp/b1/d15/L7` 54.4 → 51.9 MiB, 0.955), 0 MEM+; largest B/A `quad/sg/equi-exp/b0/d2/L20` 1.080 (bimodal, spread 18–23 %, unflagged). Transient during the sort: 16 B/TG (nGP, |ℓ|₁) + 28 B/TG for the radix.
- API / functionality (owner-agreed WP-116 O1/O1b/O4/O5): visible TG order of every grid (C++ + Python `getLevels`, indices, ranges); MIVec outputs lose the c = 0-first partition; `getTGProcessingOrder` removed; `operator==` sequence-based (now also requires equal nodes per (dim, level) of the grid's levels instead of per TG — equivalent). Nothing else.
- Maintainability: library sources +448 / −424 lines (net +24: the 333-line sort file replaces the index, size classes, partition helpers and dead code; 5 files removed); tests +459 / −306. One order instead of two; the sort is self-contained in one file.

## Tests
- Pinning tests (passed on the unchanged code, `--repeat 3`, debug): all except the new order test; its set / `operator==` / compensated-operator checks passed, the contract checks failed as expected (and showed DSG `interpolate` as the only order-dependent operator: 169 differing results).
- New: `grids/sparse_grid_tensor_grid_order_test.cpp` (contract vs. a comparator oracle; complete / MIVec; reversed + 2 shuffled assignments == fresh grid: levels, coefficients, `operator==`, quad / interp / interplin bitwise incl. DSG; d = 1, one TG, equal sizes, b0/b1/b2, equi/cc/cheb1, non-unit domain; head + tail present, DSG d10 L7 above the parallel threshold). Re-pinned: `sparse_grid_storage_test` (set + contract), `complete_sparse_grid_generation_team_size_test` (+ grid/generator set check), `multiindex_vector_..._instruction_test`, `complete_multiindex_vector_generation_test` (partition tests removed), `sparse_grid_assign_tensor_grids_test` (processing-order checks removed; levels order already compared). Removed: `tensor_grid_processing_order_test`.
- Results: debug `test --repeat 3` ✓ · normal `--repeat 3` ✓ · ASan ✓ · Python (`SG_PYTHON=1` build, 12 examples in `combigrid/examples/python/`) ✓

## Reference check
- `perf.py refcheck`: WARN (1 and 16 t), as predicted by WP-116: `interp/dsg/equi/b0/d1/L6` ×1.45 (pred. 1.41), `interp/dsg/equi/b0/d2/L5` ×1.27 (pred. 1.27) — round-off-dominated, any order change triggers them; plus the pre-existing `interp/sg/equi/b0/d2/L5` ×2.34 (also in WP-117-before).
- `perf_reference` diff before/after (1 and 16 t): values change only in the 13 `interp/dsg/*` cases (+ `expensive/interp/dsg`), `floats.nodeChecksum` in 76 cases by ≤ 5e-15 rel. (the checksum sums nodes in TG order); structure (`ints`) unchanged. Observation: an intermediate build moved `quad/dsg/cc/b0/d2/L10/uq-unit` by 1 ulp (closer to exact); the final build has its old bits again with the same TG order → code generation, not the order.

## Benchmarks (A = WP-117-before, B = WP-117-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread; `micro.md`; 16 t generation: `micro-gen-t16.md`):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| gen/dsg/equi/b1/d20/L6 (1 t / 16 t) | 15.74 / 3.90 ms | 19.61 / 4.28 ms | 0.802 / 0.908 | [0.799, 0.805] / [0.879, 0.938] |
| gen/dsg/equi/b1/d15/L7 (1 t / 16 t) | 9.26 / 2.17 ms | 11.48 / 2.34 ms | 0.808 / 0.926 | [0.802, 0.814] / [0.890, 0.963] |
| gen/mivec_dsg/cc/b1/d10/S12 (1 t / 16 t) | 16.91 / 7.27 ms | 17.82 / 7.96 ms | 0.946 / 0.916 | [0.940, 0.951] / [0.903, 0.930] |
| gen/mivec_sg/cc/b1/d10/S12 (1 t / 16 t) | 16.62 / 6.97 ms | 16.23 / 7.17 ms | 1.023 / 0.972 | [1.018, 1.028] / [0.966, 0.977] |
| gen/sg/equi/b0/d5/L10 (1 t) | 102 µs | 266 µs | 0.383 | [0.377, 0.388] |
| gen/dsg_assign_shuffled/equi/b1/d20/L6 (16 t) | 5.62 ms | 38.37 ms | 0.147 | [0.143, 0.150] |

L2/L3 e2e (16 threads; full suite incl. `expensive/`; `e2e.md`):

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.141 s | 1.137 s | 1.003 | [0.999, 1.007] |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.166 s | 1.163 s | 1.003 | [1.000, 1.007] |
| quad/sg/equi-exp/b1/d15/L6 | total | 489.2 ms | 489.6 ms | 1.000 | [0.987, 1.013] |
| quad/sg/equi-exp/b0/d10/L4 | total | 892.4 ms | 900.9 ms | 0.988 | [0.978, 0.998] |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.297 s | 1.308 s | 0.986 | [0.975, 0.998] |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 321.3 ms | 322.4 ms | 0.997 | [0.981, 1.013] |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.24 ms | 3.80 ms | 0.842 | [0.816, 0.868] |

Sum of medians (total): suite A = 35.779 s, B = 35.829 s (0.999x); `expensive/` 15.677 → 15.686 s (0.999x); cached 1.004 → 1.014 s · Full reports: `combigrid/perf/results/WP-117/`

Peak memory (max RSS per process, same report):

| case | A | B | B/A | flag |
|---|---|---|---|---|
| quad/dsg/equi-exp/b1/d15/L7 | 54.4 MiB | 51.9 MiB | 0.955 | MEM- |
| quad/dsg/equi-exp/b1/d20/L6 | 86.3 MiB | 84.7 MiB | 0.981 | ~ |
| quad/sg/equi-exp/b0/d2/L20 | 98.8 MiB | 106.7 MiB | 1.080 | ~ (bimodal) |

Geomean B/A = 1.008 · process floor A = 10.5 MiB, B = 10.5 MiB

## Attempts not kept
- First variant (head: `std::sort` with a comparator recomputing |ℓ|₁ per comparison, then a second sort of the positions; radix passes gathering level rows): 1 t `gen/sg/equi/b0/d5/L10` 610 µs (final 266, before 102), `gen/dsg_assign_shuffled/d20/L6` 86.7 ms (final 48.1): replaced by sums carried through the permutation, a stable size sort + tie fix-up, precomputed radix keys.

## Profile shift / follow-ups
- Micro cases `dsg/sub_tries`, `dsg/process_delta_tgs`, `dsg/row_loop` pick every k-th TG by index: they now process other TGs (their A/B shifts −15…+10 % are meaningless); rename or select TGs by MI. `crosscall/interp_dsg/build/cc/b0/d2/L12` +0.2 ms: `CTCoeffTrie` build depends on the insertion order (largest first instead of sum-lex).
- WP-105: shuffled / refinement inputs pay the serial radix + cycle walk (DSG d20 L6 +33 ms at 16 t). Options: an adaptive path (keep the sorted run, sort the few inserted MIs, merge) for "old canonical + new" inputs; parallel radix passes (per-partition histograms) above ~1e5 TGs; both generic.
- Small grids (< 10 000 TGs, all serial, most TGs above the floor): +10…+120 µs per build (head size sort + head move). Possible: skip the move when the head is already in front; counting sort over distinct sizes.
- WP-09 (planned): compensated DSG `interpolate` makes all results order-independent. Note: Neumaier sums are not strictly order-independent (1-ulp flip observed above with code changes); documentation backlog.
- `combigrid/examples/python/cached_func_full_sg_quadrature_interpolation.py` comment "with several threads, the operators sum the tensor grids in a varying order" is outdated since WP-48/61 (thread-count independent).
- Documentation backlog: the order contract (indices are positions in a canonical largest-first order, not the generator's; not stable across refinement; `operator==` cheap now).

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
