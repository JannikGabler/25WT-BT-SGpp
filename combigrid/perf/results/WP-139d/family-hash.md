# Optional `virtual size_t hash() const` of `NodeFamilyBase` — analysis (WP-139d)

**Recommendation: do not add it now.** It helps only grids or sweeps with many *different* custom families, and its main risk is silent.

**Today**: the node-cache hash covers counts and interval, not the family. Keys that differ only in the family collide, so a lookup is linear in the number of
cached families with the same counts. Built-in families: at most 3, no measurable effect.

**Measured** (1 thread, HEAD, `proto/distinct_families.txt`; custom family with one parameter and own `==`):

| Case | 1 | 5–20 | 100 | 1,000 | 10,000 families |
|---|---|---|---|---|---|
| a new family per grid (sweep), d5 L4 generation | 27 µs | 31 µs (10) | 37 µs | 163 µs | 1.7 ms |
| the same, `clearGlobalCaches()` before each grid | 25 µs | 25 µs | 25 µs | 25 µs | 25 µs |
| different families *inside one* d100 L1 grid: generation | 58 µs | 74 / 130 µs (5 / 20) | 403 µs | – | – |
| … first `quadrature` (new weight table) | 78 µs | 85 / 115 µs | 239 µs | – | – |

- **Realistic numbers**: one family per input distribution, i.e. up to d ≈ 100 in one grid (new here: this case was not measured before): +0.35 ms per grid. Sweeps over
  ≥ 1,000 parameters: +0.14 ms per grid and more. Both are small next to any operator call on such a grid.
- **Other users**: *growth functions*: not part of a cache key → none. *Weight cache keyed by `NodeSet`* (not planned): would need it for the same reason. *Rows of
  `NodeWeightTable`*: found by a linear search over the rows, a hash alone changes nothing (would need a map, which hardly pays for the usual few rows). *WP-137* (faster lookup): independent.
- **Cost**: ≈ 25 lines (virtual with default 0, one line in `NodeLineKeyHash`, documentation, `%ignore`, test) and one more thing every author of a family has to know.
- **Pitfall**: a hash that is inconsistent with `==` (a parameter left out of `==`, −0.0 vs. 0.0, a derived class that changes only one of them) gives no error: equal families stop sharing lines.
  Results stay correct, time and memory do not. The default 0 is always consistent.
- **Alternatives**: `clearGlobalCaches()` between sweeps (documented, removes the effect completely). Mixing in the class (`typeid`) needs no new function, but does not separate parameters.

**When to look again**: a second cache keyed by node sets, or a user with hundreds of different families in one grid.
