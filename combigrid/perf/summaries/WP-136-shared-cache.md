# WP-136 — `SharedCache`: general cache template extracted from `NodeStorage`, rename to `NodeCache`

Status: PROPOSED · Type: refactoring / clean-up · Date: 2026-12-19 · Base commit: b8fb70ef8
Recommendation: accept — one reusable cache implementation, nodes and all reference outputs bitwise unchanged, judged suite neutral, lookups 3–4x faster as a by-product.
Machine: `perf.py calibrate` ratios e2e 1.002 / 0.999, micro 1.002 / 1.000 (burst / sustained)

## Change
- **Extraction**: new internal template `misc::SharedCache<Key, Value, Hash, Policy>` (`miscellaneous/shared_cache/`): once-per-key generation, batches, shared handles, waiting, errors, retention, sweep, `clear()`, counts, `memoryBytes()`. The node storage is a thin class around one instance (node generation, unit → domain step, forwarding); its policy `misc::NodeLineCachePolicy` holds cost, retention rule and thresholds. `NodeLineData` = nodes only; key and state moved to `SharedCacheItem`.
- **Simplifications**: own items are finished before the batch waits, so batch counter, `creatorBatch`, the list of foreign items and the parallel `errors` array are gone; allocations only for misses; no OpenMP region unless a batch is generated in parallel (owner decision 2); `getLines` queries the unit lines of all keys (no index mapping).
- **`clearGlobalCaches()`** (`global_caches/`, umbrella header, Python): clears the process-wide data caches (today the node cache), not custom node caches, cross-call data of grids or source-function caches.
- **Rename** (name-only, `results/WP-136/rename-map.md`): `NodeStorage` → `NodeCache`, `getGlobalNodeCache`, `getNodeCache`, `getSuggestedNodeCacheKeepThreshold`, `constants::node_cache`, files and directories. Micro case names `micro/node_storage/*` stay.
- **Harness**: the owner applied `perf_e2e-clear-global-caches.patch` and rehashed (reset hook calls `clearGlobalCaches()`, covers WP-07's cache).
- Files: new `miscellaneous/shared_cache/*` (5), `miscellaneous/node_cache/node_line_cache_policy.*`, `global_caches/*`, 2 test files; moved `node_storage/` → `node_cache/` (src, `miscellaneous/`, tests); removed `node_storage_entry.hpp`; names in ≈ 45 further files incl. `combigrid.i`, `perf_micro.cpp`; docs CLAUDE.md, `claude/module-reference.md`, `claude/python-bindings.md`, `perf/README.md`.

## Gain vs. cost
- Gain: goal reached; `node_storage.cpp` 356 → 115 lines, header 193 → 148. Performance neutral in the judged suite (35.320 → 35.318 s).
- Memory: geomean B/A 1.006; 4 `MEM+` on `refine/sg` d100 are allocator states, not the code (below).
- API / functionality: the agreed rename (breaks C++ and Python users) and `clearGlobalCaches()`. `NodeLine`'s constructor for the cache takes another internal type.
- Maintainability: ≈ 570 lines for the generic part incl. Doxygen, node-free; a new cache needs key + hash, value, policy, generator, getter. Template definitions stand below the class in `shared_cache.hpp` (owner, review 2026-12-19; first version: a separate `shared_cache_impl.hpp`; compile time the same), so the public headers now include `<omp.h>`.

## Tests
- Pinning (unchanged code, debug ×3): `node_storage_test`, grid storage / pinning tests, whole suite.
- New: `shared_cache_test` (strings as values; once per key under concurrency, key index, order, parallel gate, retention, policy change, sweep, memory, throwing generator, roll-back of a failing lock pass, waiting caller regenerates, stress), `clear_global_caches_test`. `node_cache_test`: fixed a latent `erase` on an empty vector in the stress test and a guarded `<omp.h>` (broke the old TSan script).
- Results on the final sources: debug `--repeat 3` ✓ · normal ×3 ✓ · ASan ✓ · TSan ✓ (`results/WP-136/tsan.sh`, 3 runs, 21 cases) · Python ✓ (`SG_PYTHON=1`; own checks at 1 / 16 t, WP-92 / 93 / 109 / 127 checks, 14 / 14 examples).

## Reference check
- `perf.py refcheck`: WARN (1 and 16 threads), the same 3 `cos-shifted` cases with the same values as WP-136-before. `perf_reference` before vs. after bitwise identical at 1 and 16 threads (`reference-diff.txt`).

## Benchmarks (A = WP-136-before, B = WP-136-extract, i.e. before rename and harness change; speedup = A/B)
L1 micro (1 thread, `micro.md`; all other `micro/gen/*` within ±1 %):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| micro/node_storage/lookup_hit/d20L6 | 3.62 µs | 0.98 µs | 3.709 | [3.637, 3.783] |
| micro/node_storage/lookup_hit/d2L20 | 2.03 µs | 0.68 µs | 3.066 | [2.837, 3.314] |
| micro/gen/sg/equi/b1/d10/L7 | 1.42 ms | 1.44 ms | 0.994 | [0.988, 0.999] SLOWER |
| lookup_hit_concurrent/n1 (new case, 16 t) | 2.19 ms | 1.52 ms | 1.403 | [1.358, 1.450] |
| lookup_hit_concurrent/d20L6 (new case, 16 t) | 11.26 ms | 12.22 ms | 0.917 | [0.885, 0.950] SLOWER |

The last one is real: all threads only look up, and `getLines` now queries 28 instead of 21 keys under the lock. No library path does that; the hit path (WP-137) would remove it.

L2/L3 e2e (16 threads, full suite, `e2e-extract.md`):

| group | metric | A | B | speedup |
|---|---|---|---|---|
| suite | total | 35.320 s | 35.318 s | 1.000 |
| expensive/ | total | 15.674 s | 15.676 s | 1.000 |
| refine/ | total | 1.229 s | 1.246 s | 0.986 |
| refine/ expensive | total | 1.217 s | 1.217 s | 1.000 |
| all 88 cases | generation | – | – | median 1.027 |

- `refine/sg/cc-gauss/*/d100/root/*` (4 cases): 0.960–0.982 and peak +5–21 % (10 rounds, `refine-d100-default.md`). Cause: allocator state. The *before* binary itself switches between 47 and 56 MiB when only the length of its command line changes, rp-7 shows the higher level too (`refine-d100-heap-states.txt`); instructions equal within 0.5 %; with a fixed glibc mmap threshold the peaks agree and the times are within noise except one case 0.992 [0.986, 0.998] (`refine-d100-mmap128k.md`).
- Generation outliers at 16 t (e.g. `mivec/sg/cc-exp/b1/d20` 0.40 → 69 ms) are the OpenBLAS pool window: gone with `OPENBLAS_NUM_THREADS=1` (`e2e-generation-openblas1.md`).
- Sanity check after rename and harness change (WP-136-after, `^quad/(sg|dsg)/`, `e2e-after.md`): 22 cases, total 25.127 → 25.111 s (1.001x), nothing slower, 0 MEM flags; lookups WP-136-extract vs. -after within noise (`micro-rename.md`).

## Attempts not kept
- `NodeLineData` as `std::vector<double>` (owner's question in the review): its zero fill costs up to +100 % for cold large equi lines (levels 0–20, 16 t: 3.6 → 6.5 ms unit, 7.5 → 14.4 ms unit + domain), cc 44.2 → 47.0 / 49.3 → 54.9 ms; small lines equal or faster (stand-alone build of the cache, 5 processes each). Kept: uninitialized array + count.
- One-thread OpenMP region kept for serial batches (snapshot WP-136-v-region): same `refine` d100 state, so not its cause; dropped.

## Profile shift / follow-ups
- **New WP: custom node families can get wrong nodes** (existing bug, owner: later WP; built-in families unaffected). (1) Lines are keyed by the family's address and retained: a family created at the address of a destroyed one silently gets the old nodes. Shown with a local "x^p" family, p = 1, 2, 3: middle node 0.5 every time instead of 0.5 / 0.25 / 0.125 (`proto/use_cases.cpp`). (2) `setKeepThreshold` / `setReleaseThreshold` call the family of every live line, also destroyed ones: ASan heap-use-after-free (`proto/dangling_family.cpp`). Options: (A, recommended) unique id per `NodeFamily` object in the cache's internal key only, suggested threshold read at the query, ≈ 30 lines, pointer stays in `NodeLineKey`; (B) `~NodeFamily` removes its entries from all caches (registry of caches); (C) document. Best before or with WP-07, whose key has the same weakness.
- **WP-137 candidates** (prototype, ns per batch of 14 keys, serial / 16 t only looking up; today's library 4392 / 48005, "no region" 1264 / 52482): hit path `find(keys, out)` 570 / 28342; + `shared_mutex` 573 / 8402 (the reference counts alone cost 127 / 8077, so shards cannot beat it); retained handle copied instead of `weak_ptr::lock` ≈ −3 %; caller's result buffer 483 serial. All fit without changing existing methods. No library path contends today → low priority.
- **WP-98**: possible without an interface change of the template (generate items above a cost outside the parallel loop, their generator opens its own region): cold cc d2 L20 44 → 8.7 ms at 16 t, bitwise (model for CC); the `NodeFamily` question remains.
- **WP-07, using the template**: key {family, inner count, boundary}, value `std::vector<double>`, cost n², policy as in `NodeLineCachePolicy` (static `cost`, `valueBytes`, `MIN_COST_FOR_CONCURRENCY`; `isRetained`). Pass the nodes the caller holds through the generator's key index; never query the same cache in a generator. Compiled and bitwise in `proto/use_cases.cpp`. Add the cache to `clearGlobalCaches()` and its test; `perf_e2e` needs no change. A hit costs ≈ 0.25 µs for 1 key: fetch per call, not per tensor grid.
- 1D quadrature weights (`misc::QuadWeightTable`) also fit (same key).
- Refinement: helpful: handles keep lines across steps, a batch may mix hits and misses, hits no longer allocate. Nothing blocks it.
- Measurement: judge `refine/sg` d100 differences below ≈ 5 % with `GLIBC_TUNABLES=glibc.malloc.mmap_threshold=131072` as well.
- Documentation backlog: `#pragma omp parallel if (false)` still costs ≈ 1.2 µs (≈ 2 µs inside a region); a custom family must outlive every use of its lines (until the bug is fixed).

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`; add `--keep combigrid/perf/PLAN.md combigrid/perf/STATUS.md` for the master session's staged edits). It also reverts the owner's change of `perf_e2e.cpp` and its checksum, which need `clearGlobalCaches()`.
