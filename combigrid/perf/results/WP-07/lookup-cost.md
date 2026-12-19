# WP-07: lookup cost of cached barycentric weights

## Per basis-value call (`lookup_cost.cpp`, stand-alone model, -O3 -march=native)

ns per call incl. the O(n) evaluation; 16 t: all threads call in a tight loop on the same entry (worst case for a lock).

| threads | n | weights at hand | `call_once` | atomic pointer | map, `shared_mutex` | map, `mutex` |
|---|---|---|---|---|---|---|
| 1 | 3 | 15.9 | 19.6 | 15.4 | 37.6 | 35.5 |
| 1 | 7 | 24.6 | 30.1 | 24.9 | 48.9 | 45.6 |
| 1 | 15 | 41.7 | 42.3 | 41.6 | 68.3 | 65.7 |
| 1 | 31 | 76.0 | 90.7 | 76.3 | 109.6 | 106.5 |
| 1 | 63 | 163.2 | 167.9 | 163.3 | 191.6 | 186.0 |
| 1 | 255 | 630.4 | 635.2 | 630.4 | 690.7 | 677.9 |
| 16 | 3 | 26.9 | 39.0 | 27.4 | 3074.4 | 4197.6 |
| 16 | 7 | 48.0 | 55.8 | 48.2 | 3310.6 | 4670.1 |
| 16 | 15 | 66.9 | 80.8 | 67.8 | 2680.2 | 4873.9 |
| 16 | 31 | 108.9 | 120.2 | 109.7 | 3857.5 | 6239.0 |
| 16 | 63 | 222.5 | 232.3 | 224.2 | 2466.7 | 6012.7 |
| 16 | 255 | 874.1 | 883.1 | 879.7 | 3534.4 | 7898.2 |

The map variants use an address key and compare the nodes (an address can be reused after a line was freed): at 1 t
+20 to +60 ns. Conclusion: a locked lookup must not sit in the tensor-grid loop; fetch handles once per call / index.

## Today's `NodeStorage` lookups and the generic weights (snapshot rp-8, 1 t, `perf.py run micro`, 2026-12-19)

One run, no A/B.

| case | per call | per item |
|---|---|---|
| `micro/node_storage/lookup_hit/d20L6` (14 keys: 7 unit + 7 shifted) | 3.53 µs | 252 ns / key |
| `micro/node_storage/lookup_hit/d2L20` (21 unit keys) | 2.05 µs | 98 ns / key |
| `micro/interp/barycentric_1d/generic/n9` / `n65` | 840 ns / 37.6 µs | 93 / 579 ns per node |
| `micro/sol/barycentric_1d/generic_cached_weights/n9` / `n65` | 11.0 / 84.5 ns | 1.23 / 1.30 ns per node |
| `micro/interp/basis_values_sg/equi/b0/d3/L5` | 293.8 µs | 217 ns |
| `micro/interp/basis_values_sg/cheb1/b0/d5/L4` | 306.5 µs | 96 ns |
| `micro/interp/global_tg/cheb1/b0/d5/L4` | 243.5 µs | 91 ns |
