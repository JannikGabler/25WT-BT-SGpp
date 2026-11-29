# WP-91 — `NodeStorage` core: lazy shared node lines + count-based `NodeFamily` delta API

Status: PROPOSED · Date: 2026-11-29 · Base commit: fd9163a3b
Recommendation: accept — the approved WP-90 storage design is implemented and tested (TSan, ASan, Python), node values stay bitwise, judged e2e neutral; the only costs are two small single-thread generation micro shifts (−36 µs, −1.4 µs).
Machine: `perf.py calibrate` ratios e2e 1.004 / 1.000, micro 0.997 / 0.998 (burst / sustained; session start 1.003 / 1.000, 0.999 / 1.005)

## Change
- New public `NodeLineKey` (+ `NodeLineKeyHash`), `NodeLine` (shared handle; `nodes(includeBoundary)` = whole line or inner sub-span), `NodeStorage`, `getGlobalNodeStorage()` (never destroyed). Start: the WP-90 prototype, with these changes: one lock pass per batch (a batch id in the entry marks duplicate keys of the own batch, no per-batch set), generation straight into an uninitialized buffer of the final size (`make_unique_for_overwrite`, span overloads of the generators), own lines generated largest first (OpenMP `schedule(dynamic)`, `MIN_NODES_FOR_CONCURRENCY`, moved from `constants::sparse_grid_storage` to `constants::node_storage` on the owner's request, also used by the `NodeTable` generation until WP-92; serial inside a parallel region), per-line `exception_ptr`, failed lines removed before `FAILED` is published, allocation failures in the lock pass roll back. Deadlock rule kept (generation never queries or waits; domain lines are mapped from the phase-1 handles). Retention `n ≤ min{max{K, S_f}, R}` for unit lines only (`constants::node_storage`: K = 4096, R = 2^20); a line found again after `clear()` is retained again if it qualifies.
- `NodeFamily`: delta generators by counts `genDeltaNodes*(nInnerNodes, nInnerNodesOfCoarserSet, …)` replace the level-based ones; `getSuggestedNodeStorageKeepThreshold()` (virtual, default 0; named `getSuggestedKeepThreshold` in the design, renamed on the owner's request); in-place `std::span` overloads of the regular generators, the pure virtual is now `genNodesWithoutBoundary(n, std::span<double>)` (DataVector overloads forward; subclasses get `using` declarations). Equi / CC: nested iff (m + 1) | (n + 1), any ratio (not only doubling), delta nodes bitwise the regular nodes of n; cheb1: only (n, 0) and (n, n); (n, 0) = regular nodes for every family (cheb1 threw at level 0 before; no library caller). One library caller adapted (`node_table_generation.cpp: genRow`). Grids keep their `NodeTable`s (WP-92).
- Python: `NodeLineKey(nodeFamily, nInnerNodes, nInnerNodesOfCoarserSet=0, interval=(0, 1))` (kwargs, `==`, `hash`), `NodeLine` (`nodes()` → `DataVector` copy, `key()` keep-alive), `NodeStorage(keepThreshold=, releaseThreshold=)` with `getLine`, `getLines(sequence)` (also bound: needed to obtain lines), `clear`, counts, `memoryBytes`, threshold getters / setters, `getGlobalNodeStorage()`; `NodeFamily` span overloads now `%ignore`d. SWIG copies default arguments verbatim into the global-scope wrapper under `kwargs`: `combigrid.i` defines a wrapper-local alias `namespace constants = sgpp::combigrid::constants` (first version: fully qualified defaults in the header, which an edit made during the session reverted).
- Edits made outside this session during it (kept as the current state, measured and tested): `node_storage.cpp` includes `<omp.h>` unconditionally (my `#ifdef _OPENMP` guards removed; the TSan script now links `-lgomp` with the pragmas still off), shorter exception messages, member order in `node_line_key.*`, the unqualified `NodeStorage` defaults (see Python).
- Small deviations (internal / hygiene): extra internal header `miscellaneous/node_storage/node_storage_entry.hpp` (one type per file); banners added to all `node_families/` files incl. `getter/`; the keep default retains 8221 nodes = 64 KiB per family (design text: ≈ 50 KiB).
- Files: new `node_storage/{node_line_key,node_line_key_hash,node_line,node_storage,node_storage_getter}.{hpp,cpp}`, `miscellaneous/node_storage/{node_line_data,node_storage_entry}.hpp`, `tests/node_storage/node_storage_test.cpp`; changed `node_families/*` (+ `getter/*` banners), `tools/sparse_grid_generation/node_table_generation.cpp`, `constants.hpp`, `sgpp_combigrid.hpp`, `build/pysgpp/{combigrid,Functions}.i`, `tests/node_families/delta_node_families_test.cpp`, `tests/grids/sparse_grid_storage_test.cpp`, `benchmarks/perf/perf_micro.cpp`; docs `CLAUDE.md` §2, `claude/module-reference.md`, `claude/python-bindings.md`.

## Gain vs. cost
- Gain: none intended (architecture). Judged `^quad/dsg/` e2e: 9 / 9 `total` within noise, sum 17.611 → 17.626 s (0.999x, noise). Lookup of existing lines 3.46 µs per 14-key d20 L6 batch (247 ns / key; prototype 5.0 µs).
- Memory: e2e peak RSS geomean B/A 1.009, 0 MEM flags. Library `.text` +28 KB (debug info +0.7 MB, not loaded); process floor ≈ +0.25 MiB (median 10.59 → 10.85 MiB over 5 runs).
- API / functionality: as agreed in WP-90 (+ the small items above). Implementers of `NodeFamily` override the span `genNodesWithoutBoundary` and the count-based delta generator.
- Maintainability: new storage ≈ 1000 lines incl. Doxygen (logic in `node_storage.cpp`, 355 lines), new test 522 lines, +190 / −160 in existing files; every method ≤ 30 lines; node families simpler (no growth-function dispatch in the delta generators).

## Tests
- Pinning (passed on the unchanged code, debug ×3): new `NodeFamily_delta_nodes/Bitwise_The_Regular_Nodes_At_The_Even_Positions` (levels 0–20, bitwise), `delta_node_families_test`, `node_families_test`, `grid_storage_pinning`, `sparse_grid_storage_test`, whole suite.
- New: `node_storage_test` (21 cases: keys / hash; lazy; bitwise == generators for 3 families, levels 0–20, regular / delta, boundary / inner views, unit and shifted; level-0 delta == regular (same object); [0, 1] key = unit object, [−0, 1] a copy; duplicates share; batch inside a parallel region; retention boundaries T / T + 1, K vs. S_f vs. R via a subclass with S_f > 0; domain never retained; `clear()`; setters; handles outlive a destroyed storage; global; errors incl. the parallel path; 16-thread stress with concurrent `clear()` / setters / failing keys, iterations via `SGPP_NODE_STORAGE_STRESS_ITERATIONS`). Delta tests: all count pairs m ≤ n ≤ 40 vs. brute force (bitwise), m > n, tripling, (n, 0), (n, n).
- Results: debug `--repeat 3` ✓ · normal `--repeat 3` ✓ · ASan ✓ (LeakSanitizer quiet with the global instance) · TSan (`results/WP-91/tsan.sh`, 3 × 168 k acquisitions) ✓ after one fix: `memoryBytes()` read the node count of a line under generation (now counted from the key) · Python ✓ (`results/WP-91/python_checks.py` at 1 / 16 t, WP-88 / WP-89 checks, 12 / 12 examples on the `SG_PYTHON=1` build; checks + examples repeated against the final library and `.i` with a scratch wrapper). All runs (debug, normal, ASan, TSan, Python) on the final sources. After the owner-requested renames (`getSuggestedNodeStorageKeepThreshold`, `constants::node_storage::MIN_NODES_FOR_CONCURRENCY`; names only, so the benchmarks of WP-91-after stay valid) re-checked: debug ×3, normal ×3, refcheck, `perf_reference` bitwise (snapshot WP-91-final), TSan, Python checks + 12 / 12 examples; ASan not repeated (no code change).

## Reference check
- `perf.py refcheck`: WARN, only the known owner-accepted `interp/sg/equi/b0/d2/L5/cos-shifted` (same values before / after). `perf_reference` output of WP-91-before vs. -after bitwise identical at 1 and 16 threads (146 cases, `reference-diff.txt`).

## Benchmarks (A = WP-91-before, B = WP-91-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread, `micro.md`; other `micro/gen/*` cases within noise):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| micro/gen/dsg/equi/b0/d3/L16 | 1.79 ms | 1.83 ms | 0.980 | [0.974, 0.986] SLOWER |
| micro/gen/sg/equi/b0/d5/L10 | 116.5 µs | 117.9 µs | 0.991 | [0.986, 0.995] SLOWER |
| micro/gen/sg/cc/b0/d2/L20 | 137.6 ms | 138.2 ms | 0.997 | [0.993, 1.000] ~ |
| micro/gen/dsg/equi/b1/d20/L6 | 18.82 ms | 18.83 ms | 0.999 | ~ |

New cases (B only, `micro-node-storage.md`): `lookup_hit/d20L6` 3.46 µs, `lookup_hit/d2L20` 2.13 µs (1 t); 16 t: `cold/cc/d2L20` 43.4 ms, `cold/equi/d2L20` 3.8 ms vs. `gen/sg/cc/b0/d2/L20` 63.0 / 63.1 ms (A / B; unit table + domain copy + MIs).

L2/L3 e2e (16 threads, `e2e.md`): all 27 rows (`total`, `operator`, `generation`) of the 9 `^quad/dsg/` cases within noise, e.g.

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.828 s | 6.847 s | 0.999 | [0.993, 1.005] |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.376 s | 5.376 s | 0.999 | [0.995, 1.002] |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.143 s | 1.141 s | 1.003 | [0.999, 1.006] |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 1.06 ms | 1.10 ms | 0.868 | [0.622, 1.211] |

Sum of medians (total): A = 17.611 s, B = 17.626 s (0.999x, noise) · Peak memory: geomean B/A = 1.009, largest `quad/dsg/cc-uq/b0/d10/L7` 28.5 → 29.4 MiB (spread 9 %, no flag) · floor A 10.1, B 10.6 MiB.

## Attempts not kept
- Block-major delta loop (blocks outer, r − 1 positions inner): `gen/dsg/equi/b0/d3/L16` 0.855 (inner trip count 1 for doubling, not vectorized) → offset-major loop.
- `size_t` counters for the node values: `gen/sg/cc/b0/d2/L20` 0.989 → 0.999 (the first span loops paid a zero extension per store with 32-bit indices), but the equi loops lost vectorization (AVX2 has no packed 64-bit integer → double) → 32-bit node numbers, 64-bit output index. Remaining −2.0 % on dsg d3 L16: the offset-major loop vectorizes with strided stores (stride unknown at compile time); standalone, contiguous it equals the old loop. A stride-1 version would recover the 36 µs but is a separate fast path (owner's preference: one generic path) → not done; owner may decide.

## Profile shift / follow-ups
- Later clean-up, decided by the owner (2026-11-29, not part of WP-91): remove the in-place `base::DataVector& out` overloads of the `NodeFamily` generators (`genNodes*(n, DataVector&, …, startIdx)`), keeping the span and out-of-place variants. One library caller (`node_table_generation.cpp: genRow`, removed by WP-92 anyway) compiles unchanged through the span overload; tests / benchmarks / examples use the out-of-place variants; Python loses the in-place `DataVector` variants (document it).
- Open decision (owner), for the same clean-up: give the virtuals their own names (e.g. a protected `fillNodesWithoutBoundary(n, span)` / `fillDeltaNodesWithoutBoundary(n, m, span)` behind the public non-virtual `gen*` overloads). Today every family overrides `genNodesWithoutBoundary(n, span)` / `genDeltaNodesWithoutBoundary(n, m, span)`, which hides the base overloads of the same name for calls through the concrete type; the `using NodeFamily::gen…` lines in the three families restore them (nothing in the library calls through a concrete type). Removing the `DataVector&` overloads removes the silent misbinding (`concrete.genNodesWithoutBoundary(n, dv)` picks the span overload), but the out-of-place `genNodesWithoutBoundary(n)` / `genDeltaNodesWithoutBoundary(n, m)` stay hidden (compile error) unless the `using` lines stay or the virtuals are renamed. Cost of renaming: one more interface change for family implementers (3 overrides in the built-in families, none for callers).
- Cold d2 L20 generation (today's `NodeTable` too) is bounded by the single largest line (2^21 + 1 nodes, one thread: 43 ms of 63 ms at 16 t): generating one line in parallel chunks would cut it to a few ms → candidate for WP-92.
- Refinement: keys are counts, lines never move, batches are incremental (helpful for WP-63). Still level-based / doubling-only: `NodeFamily::isNested(Lvl2GPCntFunc)` (throws for unknown growths although the count generators handle e.g. any (m + 1) | (n + 1)) and `getNodeIdxMap*`; a count-based `isNested(n, m)` would make them consistent (WP-63 / A1).
- Python check scripts of WP-50 / 79 / 82 / 83 use pre-WP-88 names (stale; WP-88 / 89 scripts pass).
- Pre-existing cpplint warnings in `equidistant_nodes.cpp` (`TODO`, `else [[unlikely]]`) reappear whenever the file is re-linted.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep combigrid/tests/node_storage` etc. to keep the new tests)
