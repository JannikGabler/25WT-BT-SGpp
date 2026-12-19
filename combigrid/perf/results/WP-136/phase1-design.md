# WP-136 phase 1: design review of `SharedCache` (owner checkpoint)

Measured 2026-12-19, snapshot WP-136-before (b8fb70ef8 + new micro cases), Ryzen 7 5825U, 2.0 GHz. Prototype (not library
code): `proto/`; raw output: `proto-bench.txt`, `use-cases.txt`. Two runs of the prototype agree within ≈ 10 % on the serial
columns; its "16 t, 100 us" column is noise (differences of two long runs, also negative) and is not used.

## 1. Where the time of a lookup goes

ns per batch, all lines exist. `serial` = outside a parallel region; `16 t` = 16 threads that do nothing but look up.

| variant (cumulative) | d20L6 (14 keys) serial | d2L20 (21 keys) serial | 1 key serial | d20L6 16 t | 1 key 16 t | allocations d20L6 |
|---|---|---|---|---|---|---|
| library today | 4392 | 2264 | 1369 | 48005 | 8095 | 18 |
| template, same algorithm | 3777 | 2350 | 1315 | 57313 | 8641 | 18 |
| + no OpenMP region without parallel work | 1264 | 1024 | 255 | 52482 | 8233 | 18 |
| + hit path (one pass, no unit query of domain keys) | 570 | 877 | 127 | 28342 | 6696 | 2 |
| + retained handle copied instead of `weak_ptr::lock` | 552 | 842 | 105 | 26176 | 6213 | 2 |
| hit path + `shared_mutex` | 573 | 855 | 122 | 8402 | 3203 | 2 |
| hit path, caller's result buffer | 483 | 701 | 82 | 24611 | 5256 | 0 |
| lower bound: copying the handles only (no lock, no map) | 127 | 179 | 31 | 8077 | 1077 | 1 |

- More than half of a lookup is one OpenMP region per pass: `#pragma omp parallel for if (false)` still creates a team of one
  (≈ 1.2 us per pass; d20L6 has two passes), also when there is nothing to generate.
- 16 t: `shared_mutex` reaches the cost of the bare reference counts (8.4 vs. 8.1 us). Shards could not be faster: the
  counts of the shared handles are then the limit. Only handles without counts would be (another lifetime model).
- With 10 us of private work between the batches a 1-key batch costs ≈ 2 us, a 14-key batch is still lock-bound. Today one
  batch runs per grid construction / DSG index, so no library path contends.
- One large line in parallel chunks (WP-98 model, CC formula): cold cc d2L20 at 16 t 44 → 8.7 ms, bitwise equal.

## 2. Interface (proposal)

```cpp
namespace misc {
template <class Key, class Value> struct SharedCacheItem { Key key; Value value; std::atomic<uint8_t> state; };

template <class Key, class Value, class Hash, class Policy>
class SharedCache {
 public:
  using Handle    = std::shared_ptr<const SharedCacheItem<Key, Value>>;
  using Generator = std::function<Value(const Key& key, size_t idx)>;  // idx: position in the batch

  explicit SharedCache(Policy policy);
  std::vector<Handle> getOrGenerate(std::span<const Key> keys, const Generator& generate);
  void clear();
  size_t nItems() const;  size_t nRetainedItems() const;  size_t memoryBytes() const;
  Policy getPolicy() const;
  void setPolicy(const Policy& policy);  // re-classifies the existing items
};
}
```

`Policy` (small copyable struct of the instance): `cost(key)` (order, parallel gate), `minCostForConcurrency()`,
`isRetained(key)`, `valueBytes(key)`. It decides from the key only (the value may still be under generation).

- (Changed in the owner's review: the definitions are in `shared_cache.hpp`, see `decisions.md`.)
- `std::function` instead of a template parameter: the class can be instantiated in one `.cpp`. Definitions go into a
  second header that only the instances' `.cpp` files include, so `node_storage.hpp` stays light.
- `idx` gives the generator per-key inputs the caller holds (unit lines of domain keys, nodes of the barycentric weights):
  generation never queries its own cache.
- `NodeLineData` keeps only the nodes and their count; key and state move to the item (still one allocation, same loads).

| use case | key | cost | fits (compiled in `proto/`) |
|---|---|---|---|
| node lines | `NodeLineKey` | nodes | yes; unit → domain step stays in the node storage |
| barycentric weights (WP-07) | family, inner count, boundary | n² | yes, bitwise |
| 1D quadrature weights | family, inner count, boundary | n | yes |
| density weights | + density | n | same form |
| refinement | growing key sets | – | handles are kept across steps; a batch may mix hits and misses |

## 3. What later optimizations would need

| optimization | changes the interface? |
|---|---|
| no region without parallel work | no (one branch) |
| hit path `find(keys, out)` (also the caller's buffer) | additive method |
| copy of the retained handle, `shared_mutex`, shards | no |
| large values in chunks (WP-98) | no: large items are generated one by one outside the parallel loop (`cost`), their generator opens its own region; additionally WP-98's `NodeFamily` question |
| handles without reference counts | yes, not recommended (≤ 8 us per batch, only if all threads do nothing but look up) |

## 4. Families are identified by their address: confirmed bug

`proto/use_cases.cpp`: a function builds a `SparseGrid` with a local family "x^p" and is called with p = 1, 2, 3. The family has the
same stack address each time; the global storage retained the first lines. Middle node: 0.5 / **0.5** / **0.5** instead of
0.5 / 0.25 / 0.125, no error. Built-in families are singletons and not affected; Python has no custom families.

- (a) Document it: a family must outlive its lines, or call `clear()`; lines still in use stay findable even then.
- (b) Unique id per `NodeFamily` object (counter in the base class, a copy gets a new id), part of the cache's internal key.
  Covers every cache including WP-07's. ≈ 30 lines, 8 bytes per family, one new public getter. A family that is mutated after
  its first use stays uncovered → document.

Second defect with the same cause (found after the checkpoint message; `proto/dangling_family.cpp`, AddressSanitizer:
heap-use-after-free in `NodeStorage::isRetained` ← `reclassify` ← `setKeepThreshold`): `setKeepThreshold` /
`setReleaseThreshold` ask the family of every live line for its suggested threshold, also if that family was destroyed.

Ways that keep the pointer as the identification (asked by the owner):
- (b1) = (b): `NodeLineKey` unchanged (pointer); only the cache's internal key adds the family's id, and the suggested threshold
  is read once at the query. Retained lines of destroyed families stay in memory until `clear()`.
- (b2) No id: `~NodeFamily()` removes the entries of its address from all caches. Frees the memory too, but needs a registry of
  all caches (global and custom) and makes the node-family layer depend on them.
