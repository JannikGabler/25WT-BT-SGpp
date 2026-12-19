# WP-136 phase 3: rename map `NodeStorage` → `NodeCache` (name-only)

## Public C++ and Python API (breaking, decided)

| old | new |
|---|---|
| `NodeStorage` | `NodeCache` |
| `getGlobalNodeStorage()` | `getGlobalNodeCache()` |
| `SparseGridBase::getNodeStorage()` (both grids; `DimAdaptRefContext` too) | `getNodeCache()` |
| `NodeFamily::getSuggestedNodeStorageKeepThreshold()` | `getSuggestedNodeCacheKeepThreshold()` |
| `constants::node_storage` | `constants::node_cache` |
| constructor parameter `nodeStorage` of the grids | `nodeCache` |

Unchanged: `NodeLine`, `NodeLineKey`, `NodeLineKeyHash`, `getLine(s)`, `nLines`, `nRetainedLines`, the threshold getters / setters,
`clearGlobalCaches`.

## Files and directories (`git mv`)

| old | new |
|---|---|
| `src/sgpp/combigrid/node_storage/` | `node_cache/` (incl. `node_line*`, which keep their file names) |
| `node_storage/node_storage.{hpp,cpp}`, `node_storage_getter.{hpp,cpp}` | `node_cache.{hpp,cpp}`, `node_cache_getter.{hpp,cpp}` |
| `miscellaneous/node_storage/` | `miscellaneous/node_cache/` |
| `tests/node_storage/node_storage_test.cpp` | `tests/node_cache/node_cache_test.cpp` |

## Internal names, tests, texts

- Members, parameters and locals that hold the object: `nodeStorage`, `storage_`, `storage` → `nodeCache`, `nodeCache_`, `cache`.
- Test suites `NodeStorage_*` → `NodeCache_*`, cases `..._Node_Storage` → `..._Node_Cache`; environment variable
  `SGPP_NODE_STORAGE_STRESS_ITERATIONS` → `SGPP_NODE_CACHE_STRESS_ITERATIONS`.
- Python keep-alive attribute `_nodeStorage` → `_nodeCache`.
- Comments / docs: "node storage" → "node cache" (sources, tests, `.i`, CLAUDE.md, `combigrid/claude/*.md`, `perf/README.md`).

## Kept on purpose

- Micro case names `micro/node_storage/*` (existing names keep their meaning; comparable with old reports).
- `perf/PLAN.md`, `STATUS.md`, `HISTORY.md`, `LESSONS.md`, summaries, `results/` (master session / history).
- `SGNodeHandler`, storage policies of the source-function cache, `base::GridStorage`: not related.

## Protected file

Only `benchmarks/perf/perf_e2e.cpp` uses the names (2 includes, the reset hook, 2 comments) → patch in phase 4.
`perf_reference.cpp`, `perf_harness.hpp`, `perf_problems.hpp`, `perf.py` and the other protected benchmarks do not.
The patch (`perf_e2e-clear-global-caches.patch`) removes every use of the names: the patched file compiles before and after the
rename, so apply it before the rename (the unpatched file does not compile after it).
