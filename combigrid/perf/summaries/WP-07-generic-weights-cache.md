# WP-07 — Generic barycentric formula: cache the weights per node line

Status: BLOCKED · Type: optimization · Date: 2026-12-19 · Base commit: 8a08a72da
Recommendation: owner decided in-session — schedule a refactoring WP (general cache template extracted from `NodeStorage`) first, then resume WP-07 as a small WP on top of it, then WP-110.
Machine: `perf.py calibrate` ratios e2e 1.003 / 0.999, micro 0.997 / 0.999 (burst / sustained)

## Change
- None. No source, test or benchmark change; only this summary and `results/WP-07/` (lookup measurements + probe).
- Why blocked: an `InterpolationMethod` gets only a span, so it cannot identify its node line. Every design without a lookup by address needs a public interface change, and the cache the owner chose needs infrastructure that does not exist yet (beyond this WP's scope).

## Design decisions (owner, in-session 2026-12-18 / 19)
- **Agreed**: (1) caches stay separate; `NodeLine` gets no operator data. (2) An internal class template for shared, immutable, lazily generated objects, extracted from `NodeStorage`; every cache is its own instance (no single storage holding all caches). (3) Not for the source-function cache (millions of tiny entries, sharding, disk tier); at most small internal parts are unified, only if that simplifies code. (4) A **global cache for the barycentric weights**, analogous to `getGlobalNodeStorage()`. (5) A convenience function that clears all global caches. (6) **Approved: change the protected `perf_e2e.cpp` so that the weight cache is cleared too**. (7) Generic parts lose their node-specific names. (8) The refactoring WP (or an exploration before it) also looks for optimizations of the current design (lookup, concurrency, …) with the use cases in mind.
- **Why instances**: typed keys / values without type erasure; own retention, `clear()` and memory count; own lock; weights are generated from nodes, so separate instances keep the deadlock rule "generation never queries its own storage".
- **Names**: (9) public `NodeStorage` → `NodeCache` too (owner 2026-12-19), as a name-only last step of WP A. It breaks the public and Python API (incl. `getGlobalNodeStorage`, `getNodeStorage`, `getSuggestedNodeStorageKeepThreshold`); size: src 22 files, tests 10, benchmarks 3 (one protected), `.i` 1, docs. Template name: owner proposed `SharedCache`, session agrees.
- **Order** (owner asked; session recommendation, not yet confirmed): measure → extract without behavior change → rename → WP-07 → optimize `SharedCache` as its own WP if the measurements justify it.

## Proposed WP A (before WP-07): `SharedCache` extracted from `NodeStorage` — refactoring
- **Phase 1, owner checkpoint** (measurements / prototypes only): review the design with the use cases node lines, barycentric weights, 1D quadrature weights (today `misc::QuadWeightTable` per grid), later density weights. Goal: find optimizations that would change the template's interface (batches, handles, retention hooks), so that the extraction does not block them; the optimizations themselves come later. Measured starting point: a hit costs **98 ns (unit) – 252 ns (mixed unit / shifted) per key** in `getLines` (`micro/node_storage/lookup_hit`), a plain locked map ≈ 20–30 ns (probe, small n; a model, not the same work). Candidates: allocations per batch, `weak_ptr::lock`, the extra unit-line query of domain keys, a path for batches with hits only, `shared_mutex` / shards, concurrent user calls (no benchmark yet → add one).
- **Phase 2**: template `misc::SharedCache<Key, Value, Hash>` with once-per-key generation, batches, shared handles, waiting, error handling, retention, sweep, `clear()`, counts, `memoryBytes()`. The generator is passed per call (the unit → domain step stays in the node cache); retention rule and cost estimate come from the instance. Composition: `NodeStorage` holds the template, its API is unchanged. Estimate: ≈ 200 of the 356 lines of `node_storage.cpp` are generic.
- **Names**: `misc::NodeLineData` (state machine) and `misc::NodeStorageEntry` become generic; `constants::node_storage` thresholds stay with the node cache; `NodeLine` / `NodeLineKey` stay.
- **`clearGlobalCaches()`** (name open) already here: clears only the global node storage at first (today the only process-wide cache of data), not per-grid cross-call data, custom storages or source-function caches. Change the hook at `perf_e2e.cpp:723` to call it here, too: then WP-07's cache is covered without another harness change, and both snapshots of WP-07 contain the function. Owner approval: decision (6); afterwards `perf.py protect --authorized-by-owner`. Without it the weights stay warm between runs and the generic cases look faster than a cold start.
- **Success**: nodes bitwise, `micro/node_storage/*`, `micro/gen/*` and the e2e `generation` metric without regression, `node_storage_test` + TSan (`results/WP-91/tsan.sh`) + ASan + Python checks pass.
- **Check there**: keys identify a family by its pointer. A custom family that is destroyed while its lines are retained could hand its address to another family, which would then get stale nodes (existing behavior, not tested here; the weight cache would inherit it) → document or fix.

## Proposed WP-07 afterwards (small)
- Global instance, e.g. `getGlobalBarycentricWeightCache()`. Key: (node family, inner node count, boundary choice), not an address, so it also serves grids on a custom `NodeStorage`. Value: the n weights of `tools::barycentricFormulaWeights` (bitwise). Generated from the nodes the caller holds (no query of the node cache). n ≤ 2 is trivial: no entry. Own retention threshold (weights cost O(n²), nodes O(n)).
- Interface (owner approval needed there): one virtual with which a method fetches its prepared data for a node set + evaluation overloads that take it (`basisValues`, both `interpolate`); defaults = no data, so custom methods and the CC formula do no lookup. Calls with a bare span keep computing the weights.
- Handles outside the hot loops: SG `interpolate` one batch per call over the distinct (line, boundary choice) pairs used; `misc::DSGGlobalInterpIndex` keeps them per row; WP-110 fetches per (dimension, level) and evaluates many points.
- Tests, micro cases and e2e filters as in the WP-07 prompt; add concurrent `interpolate` calls from user threads (one lock per call).

## Gain vs. cost
- Gain: none yet. Expected, unchanged from RP-8: judged suite ≈ 0.01 s; 1D generic call n = 65 37.6 µs → ≈ 0.1 µs; basis-value fill 4.5–7x; main value WP-110.
- Memory: n/a · API / functionality: none · Maintainability / readability: n/a.

## Tests
- None run (no code change).

## Reference check
- Not run (no code change).

## Benchmarks
- No A/B. Lookup measurements: `results/WP-07/lookup-cost.md`. n = 63: evaluation with weights at hand 163 ns (1 t) / 223 ns (16 t); with a locked map 186–192 ns / **2.5–6.0 µs** → no locked lookup inside the tensor-grid loop.

## Attempts not kept (designs discussed, not implemented)
- `NodeLine::barycentricWeights(includeBoundary)`: lookup ≈ 0–2 ns, but the node layer would know an operator's formula, one member per future operator. Owner: no.
- `NodeLine::derivedData<T>(includeBoundary)` (type-keyed data on the line): neutral, but the owner prefers separate caches and an unchanged `NodeLine`.
- Per-grid cross-call entry: recomputed per grid and after every `refine` step (cleared) → weakest fit for WP-110.
- Map inside the method keyed by address: no API change, but must compare nodes per lookup, needs own eviction, contended lock.
- One storage for all caches: type erasure, shared lock and retention, weakens the deadlock rule.

## Profile shift / follow-ups
- 1D quadrature weights as a later instance: `misc::QuadWeightTable` rows depend only on (unit line, boundary choice) and could be shared across grids (SG `quadrature` recomputes them per call by default).
- What fits which place (Documentation backlog): data of (family, count, boundary) → shared cache; DSG weights in delta order (need all coarser levels) → cross-call data of the grid; basis values at a point (WP-110) → plain (dimension, level, point) table per call / indicator.
- Not evaluated: closed-form weights for equi (binomials) and cheb1 (sines) would avoid the O(n²) step, but are per-family special cases and change result bits.
- PLAN order proposal: WP A → WP-07 → WP-110; the optimization WP on `SharedCache` after WP-07, when two real users can be measured. `STATUS.md` / `PLAN.md` / `HISTORY.md` were already modified and staged by the master session; left untouched (owner's OK).

## Revert
Nothing to revert (only `summaries/` and `results/WP-07/`).
