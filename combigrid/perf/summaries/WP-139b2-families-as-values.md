# WP-139b2 — Re-design part 2: reference cases, node families as values, per-call rule / method, indicator on the weight table

Status: PROPOSED · Type: refactoring / clean-up (agreed breaking changes, WP-138 plan §4 steps 3–6) · Date: 2026-12-23 · Base commit: 65490c4ab (part A, committed by the owner; before it 54811e015)
Recommendation: accept — all steps implemented, both custom-family cache bugs gone by construction, results bitwise unchanged, e2e 1.000x; small known costs on weight tables built per call and on d = 100 generation.
Machine: `perf.py calibrate` ratios e2e 1.003 / 1.001, micro 1.001 / 1.005 (start); e2e 1.003 / 1.000, micro 0.997 / 0.996 (before the first A/B); e2e 1.005 / 1.003, micro 1.009 / 1.024 (before the A/B of the review round)

## Change
- **Part A** (committed): `perf_reference` 178 → 188 cases: 4 equi interpolation cases d1 L6 / d2 L5 → L3; new `interplin/{sg,dsg}/{equi,cc}/{b2,b3}/d2/L3` (8), `interp/sg/cheb1/{b1,b3}/d2/L4` (2). Multilinear at d2, not d3: d3 L3 misses one modelled outer-cell error. Details: `results/WP-139b2/reference/README.md`.
- **Families as values** (step 3): `NodeFamily = SharedObject<NodeFamilyBase>`; core attributes, `NodeLineKey`, `NodeSet`, weight tables own their family. `==` = same object or `NodeFamilyBase::operator==`, pure virtual (built-ins: both exactly of the built-in class; an object of a class derived from one equals only itself unless overridden). Key hash: counts + interval. `SGCoreAttributes::includesBoundary(dim, lvl)` / `nNodes(dim, lvl)` (`size_t`), asked everywhere. Removed: node getters, namespace `node_families`; `ClenshawCurtisNodes` = alias (own header).
- **Per call** (step 4): `QuadratureOptions` / `DeltasSparseGridQuadratureOptions::rule`, `GlobalInterpolationOptions::method` = `DimOverrides<…>` (C++ only): none, one for all dimensions (`= MyRule()`) or a list per dimension (`= {MyRule(), std::nullopt}`; wrong length throws). Tables / indices with them are built for the call, never kept; dimensions with the same nodes but different rules have their own rows (`misc::NodeWeightFuncs`).
- **Indicator** (step 5): `NodeWeightTable::extend` takes over computed rows (not moved; new rows in a new block); `QuadWeightsPerLevel` removed. `DimAdaptRefQuadGainIndicator` stays copyable (a copied table starts empty). For WP-110: same table, other weight function.
- **Python, examples, docs** (step 6): `pysgpp.ClenshawCurtisNodes()`, lists need `NodeFamily(...)`; CLAUDE.md, module-reference.md, python-bindings.md, Doxygen.
- **Owner's TODO** (grid in the interpolation context): done; `GlobalInterpContext` holds the grid (grids are not copyable), one parameter less.
- **Owner decision 2026-12-23**: the per-family keep suggestion `getSuggestedNodeCacheKeepThreshold` and the rule min{max{K, S_f}, R} **stay** (against plan §2). The plan removed them as part of the bug fix; with owning keys they are safe.
- **Owner's review 2026-12-23** (second round, unstaged on top of the reviewed state): (1) pure virtual `operator==` instead of `equals` with a default, so that every custom family has to define it (alternatives discussed: `= default` with a check in the handle, CRTP helper; owner: simplicity, second-level families are unlikely); (2) rule / method per dimension, as one rule for all is silently wrong on grids with mixed families; (3) files `node_family_base`, `quadrature_rule_base`, `interpolation_method_base` split off (`git mv`), the old headers hold the handles, so no include changes; (4) the family stays out of the cache's hash: irrelevant for the built-ins (d5 L4 grid 17.8 / 18.0 µs with one / all three cached), but lookups are linear in the number of custom families (29 → 147 µs → 1.7 ms per grid after 1 / 1,000 / 10,000): documented; (5) third round: `DimOverrides::valuesOr(defaults)` replaces the tool `methodsOfDims` (`methodsOfFamilies` collects the defaults), `NodeWeightFuncs` holds one vector, `SharedObject::operator==` has a `static_assert` that the base class is complete (with a forward declaration only it silently compared objects; so the handle aliases stay next to their base classes, not in `type_defs.hpp`).
- **Deviation**: wrapping a built-in family allocates one small object per wrap (none per dimension), instead of copying one static handle.
- Protected patch `results/WP-139b2/api/` (6 files, renames only): applied and rehashed by the owner, not committed; belongs to this change.
- Files (`git diff -M`): src 74 files +780 / −762, tests 64 files +1464 / −708, examples 25, bindings 2, benchmarks 11.

## Gain vs. cost
- Gain: no lifetime rules for custom families (before: x^p family got middle node 0.5 / 0.5 / 0.5 instead of 0.5 / 0.25 / 0.125, `proto/bug1_before.txt`); shorter user code; one weight table class instead of two.
- Performance: e2e neutral in all groups. Costs, micro only:
  - weight table built per call (option off, first call): +2 allocations (`proto/count_allocations.txt`), +0.3–0.5 µs at 1 t on tiny grids (0.89–0.94x); kept weights (default) unchanged: 11 allocations per call. SG `quadrature` (default off) pays them too: no effect visible in its cases.
  - generation d100: L0 12.9 → 14.4 µs, L1 / L2 ≤ 2 %, L2 shifted at 16 t 692 → 730 µs; `lookup_hit/d20L6` +0.1 µs per batch.
  - 16 threads building d100 L1 grids from *one shared* instruction: 0.72x (≈ +37 µs thread time per grid; reference counts of the copied attributes). d5: 0.97x.
- Memory: geomean B/A 1.003 (first round 0.999), 0 MEM+, 1 MEM− (`refine/…/d100/…/s1/n1M/c1us` 31.3 → 29.7 MiB).
- API: the breaking changes of plan §3 for 139b; new `includesBoundary` / `nNodes`; `mapDeltaNodeIdxToRegular` (internal) takes boundary choices.

## Tests
- Pinning (unchanged code, debug ×3): whole suite; `pin/` (WP-139b1's program + refinement: 12,860 lines, offsets 0–3 / none, mixed families, 1 / 16 t).
- New: `custom_family_lifetime` (both bug reproducers, a line outliving the caller's family, families with equal counts), `NodeFamily_handle` (equality of handles, attributes, grids), `per_call_rule_and_method` (all operators that take one: results, nothing kept, kept data untouched, exceptions at 1 / 16 t), `quad_gain_weights_lifetime` (caches of earlier calls gone, failing rule, copies), 5 cases in `node_weight_table`, core attributes; review round: lists per dimension (mixed families, same nodes with different rules, wrong length, no entries), `dimension_overrides` (5 cases), comparison through base references, a family without `operator==` stays abstract; test families no longer need static lifetime.
- Results (on the final code, except TSan and the C++ examples: second round, cache code unchanged since): debug ×3 ✓ · normal ×3 ✓ (177 runs each) · ASan ✓ (177 runs, no reports) · TSan of the caches ✓ (`tsan.sh`, without OpenMP) · Python ✓ (`SG_PYTHON=1`, `python_check.py`, 14 / 14 examples) · C++ examples ✓ (`forward_uq_electron_beam` stopped after 60 s, no result).
- The suites ran split over parallel processes (same binary as `perf.py test`).

## Reference check
- `perf.py refcheck`: OK, 188 OK / 0 WARN / 0 FAIL (1 and 16 threads), before and after. All 188 records and all pin lines bitwise equal before / after.

## Benchmarks (A = WP-139b2-before, B = WP-139b2-after, the state before the review round; speedup = A/B, > 1 is faster)
L1 micro, 213 cases `quad/ interp/ quadrule/ node_storage/ gen/` (sum 1.000x at 1 t and at 16 t):

| case | t | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| interp/sg/cc/b0/d2/L1 | 1 / 16 | 3.33 / 6.36 µs | 3.39 / 6.36 µs | 0.983 / 1.003 | [0.966, 1.000] / noise |
| interp/sg_fresh_table/equi/b0/d2/L1 (option off) | 1 / 16 | 5.11 / 31.3 µs | 5.59 / 32.5 µs | 0.914 / 0.976 | [0.901, 0.926] / noise |
| gen/sg/cc/b1/d100/L0 (new) | 1 / 16 | 12.90 / 12.98 µs | 14.36 / 14.42 µs | 0.893 / 0.904 | [0.875, 0.912] / [0.889, 0.918] |
| gen/sg/cc/b1/d20/L5 | 1 | 3.64 ms | 3.66 ms | 0.994 | [0.988, 0.999] |
| gen/sg_concurrent/cc/b1/d100/L1 (new) | 16 | 2.95 ms | 4.14 ms | 0.720 | [0.706, 0.734] |
| quad/process_tg_scalar_x_m/equi/b0/d2/L16/m32 | 1 | 202.1 ms | 207.3 ms | 0.971 | [0.960, 0.982] |

The last one is code placement: the kernels `sumOverRows` have identical instructions and 64-byte alignment (`placement.txt`). The same holds for all integrands in `perf_e2e`, so the protected patch did not disturb the e2e comparison.

L2/L3 e2e, full suite (16 t, 5 rounds, `e2e.md`):

| case | metric | A | B | speedup | 95% CI |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d10/L4 | total | 909.9 ms | 910.2 ms | 0.999 | [0.993, 1.005] |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.384 s | 1.386 s | 0.998 | [0.994, 1.002] |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.609 s | 1.613 s | 1.001 | [0.992, 1.009] |
| quad/sg/cc-uq/b0/d2/L20 | total | 435.9 ms | 424.7 ms | 1.018 | [0.930, 1.115] |
| refine/sg/cc-gauss/b1/d100/…/s10/n2M/cheap | total | 164.6 ms | 165.1 ms | 0.997 | [0.975, 1.019] |
| interplin/dsg/equi/b1/d5/L8/p1024 (only `total` SLOWER) | total | 119.3 ms | 120.3 ms | 0.994 | [0.989, 0.998] |

Sums: suite 35.239 → 35.250 s (1.000x) · `expensive/` 1.001x · cached 1.001x · `refine/` 1.001x · `refine/ expensive` 1.002x · process floor 10.6 / 10.8 MiB

**After the review round** (B = WP-139b2-after2, reports `review-*.md`): e2e full suite 35.264 → 35.276 s (1.000x) · `expensive/` 1.000x · cached 1.000x · `refine/` 1.000x · `refine/ expensive` 0.998x; only `total` SLOWER: `quad/dsg/equi-exp/b0/d7/L10` 0.996x. Micro (cases that run the changed code): 1 t sum 0.999x; costs as above, `sg_fresh_table/equi/b0/d2/L1` 5.12 → 5.60 µs, `gen/sg/cc/b1/d100/L0` 12.9 → 14.3 µs, `sg_concurrent/d100/L1` 0.714x at 16 t, `lookup_hit/d20L6` +0.1 µs. The 16 t sum (0.951x) is dominated by noisy generations of L20 lines; repeated with 14 rounds: 0.96–0.98x, all CIs include 1 (`review-micro-t16-long-lines.md`).

**Final code** (third round, B = WP-139b2-after3, reports `review2-*.md`; only cases that build or read weight tables): e2e `quad/` + `interp/` 30.000 → 29.997 s (1.000x), memory 1.002, 0 MEM+; micro at 1 t: sum 0.995x (`quad/operator/cc/{b0,b2}/d2/L16` 0.990x, others 0.99–1.01x), `sg_fresh_table/equi/b0/d2/L1` 5.13 → 5.59 µs as before. Generation and refinement were not measured again (code unchanged since the second round).

## Attempts not kept
- Weights of new levels computed lazily by the indicator's parallel loop: `refine/sg/cc-cont/b0/d2` 0.965x and +30 % memory (38.5 → 50.2 MiB; presumably buffers of long rules in the thread arenas) → serially before the loop, as before: 0.996x, 38.5 MiB.
- One key object with its own handle per (dimension, level): shared-instruction case 0.26x → one key reused (0.72x). Copy-on-write attributes would remove the rest; not worth the complexity.

## Profile shift / follow-ups
- WP-141: the two extra allocations of a per-call table (slot offsets, list of blocks) belong to its scope; the per-thread scratch is unchanged.
- **Idea (owner's question 2026-12-23): `boost::container::small_vector<T, N>`** (up to N elements inside the object, heap only beyond; header-only; `std` has only C++26 `inplace_vector` with a fixed capacity, not in GCC 15). Candidate for WP-141's per-thread scratch and the small vectors of a per-call table. Tried for the function list of `NodeWeightFuncs` (bare construct + destroy, under load, only the ratio counts): 20 ns, vs. 43 ns `std::vector`, 17 ns one direct member + vector. Not used there: Boost is only an optional dependency (a fallback would be needed) and ≈ 11 ns (idle) per call do not matter; `NodeWeightFuncs` has a plain `std::vector`.
- 139c: rename `genNodesWithoutBoundary(n, out)` → plan's `genInnerNodes(out)`, `genDeltaNodes*`: left, since 139c rewrites these functions. `SGCoreAttributes::resize` fills new dimensions with equidistant nodes (handles are never empty); unused → 139d.
- 139d candidates: `tools::dim_adapt_ref::tensorGridQuadrature` ≈ `tools::quadrature::processTensorGrid` now that both read a `NodeWeightTable`.
- Correction to the prompt: a family wrapped twice gives *equal* grids (they compare nodes), but unequal core attributes, no shared lines, and an indicator drops its data.
- Distinct custom families leave their lines (≤ keep threshold) in the global cache until `clearGlobalCaches()`: documented. For sweeps over hundreds of parameters, an optional `virtual size_t hash() const { return 0; }` would make the lookups constant (10,000 parameters: 79 µs → 66 ns per lookup in a bare hash map, `results/WP-139b2/family-hash/`).
- Documentation backlog: the `operator==` rules above (139c: `GrowthFunctionBase` the same way instead of the plan's `equals`); deriving from a built-in family inherits its delta nodes, rule and method; `cond ? ClenshawCurtisNodes() : EquidistantNodes()` needs `NodeFamily(...)` on one side; a per-call `method` pays for its weights in every call.
- Tooling: the protection hook resolves relative paths against the session's directory (false positive for a scratch copy): use absolute destination paths. TSan reports false races on operators, as it does not see libgomp's barriers.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`; also restores the 6 protected files and `protected.sha256`; part A is committed and stays)
