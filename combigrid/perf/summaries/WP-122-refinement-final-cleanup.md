# WP-122 — Final cleanup of the dimension-adaptive refinement code (before R3 / R4)

Status: PROPOSED · Type: refactoring / clean-up · Date: 2026-12-13 · Base commit: d5c75b9a5
Recommendation: accept: the owner-agreed API items (context = plain struct, `preparationSeconds`) are done; the engine no longer depends on `SparseGridBase` and works on the grid's node handler (nodes once per call); src −78 lines net; results bitwise; performance neutral (refinement 0.98–1.04x, generation and e2e neutral, memory 0 flags). The point-count hand-over was measured and dropped by the owner (v8, see decisions).
Machine: `perf.py calibrate` e2e 1.002 / 0.999, micro 1.011 / 1.001 (start of session 1.002 / 0.999, 1.001 / 1.004)

## Change
Owner decisions (in-session, `results/WP-122/decisions.md`):
- `DimAdaptRefContext` is a **plain struct** (C++ only: Python gets built-in indicators, owner D2 11-30). It has the public fields `coreAttributes`, `closure` (the indicator's lookups, coefficients and hashes), `nodes`, `active` (span) and `nGP` (span, O(1); was O(d) per call). Members: `getDomainTensorGrid` / `getUnitTensorGrid` / `getNodeStorage`. The 8 forwarders and `NOT_FOUND` are removed, as is `dim_adapt_ref_context.cpp`. The engine builds the struct per hook.
- `DimAdaptRefStatistics::reconstructionSeconds` → `preparationSeconds`; `initialBatchSize` kept; `MIView` unchanged (decide module-wide with WP-107).

Internal changes:
- **Engine inputs**: `DimAdaptRefEngine(coreAttributes, closure, nodeHandler, indicator, criteria)` instead of `(const SparseGridBase&, closure, …)`. It takes a handler of regular nodes (asserted), with no grid dependency. `SparseGrid::refine` passes its own handler through the new protected `SparseGridBase::getNodeHandler()`. The engine extends that handler per round, so the grid's update afterwards finds the nodes current (`SGNodeHandler::update` no-op): nodes are built once per call instead of twice. A DSG (WP-109) passes a fresh regular handler (DSG test, `engine` micro). The owner asked why the grid is no longer passed; the answer is in decisions.md: the grid's handler must be writable, the engine stays grid-type independent, and tests/micro run it on copied closures. The owner renamed `nodes` → `nodeHandler` in-session.
- **Active = maximal**: a copy of the new `MIDownwardsClosure::getMaximalFlags()` instead of a per-MI `isMaximal` loop.
- **Smaller fixes**:
  - `ActiveQueue` tie-break via `getMI`;
  - obsolete TODO in `sparse_grid_base.cpp` removed;
  - Doxygen of the closure's lazy-coefficient bullets corrected;
  - `sortLargestFirst`'s `nGP` documented as scratch (it was "reordered with the set", which only held for the partition);
  - `SparseGrid::refine` docs restructured (brief, usage notes, `@warning`, description).
- **Micro**: `reconstruct` → `refine_adds_nothing` (counter `preparation_ms`; renamed in both snapshots). `engine` / `assign_*` keep their names and work. `assign_input_copy` is kept: it is still the copy share of `assign_*`.
- **Docs**: `claude/module-reference.md` (refinement paragraph, layout). The CLAUDE.md text for R4 is drafted in `results/WP-122/claude-md-draft.md` (§2 paragraph; §6 "Not implemented" replaced plus 3 gotchas: refine invalidates / adds-nothing, destroy-only after an exception, indicator contract; grid-type note; §7 after WP-107).
- **Files**: src 15 (+156 −234; one file deleted), tests 4 (+126 −22), `perf_dim_adapt_ref_micro.hpp`, module reference.

## Gain vs. cost
- Gain: the goal is met for the internal items. There is less code and one consistent hand-over: the engine has no grid dependency, the context has no forwarders, and nodes are built once per call. Performance is neutral (below); the expected "few %" from removing duplicated work came only from the dropped point-count hand-over.
- Memory: e2e `^(quad/sg|mivec)/` geomean 1.006, 0 MEM flags (v8; the dropped v6 had 4 MEM+).
- API / functionality (owner-agreed): context struct; `preparationSeconds`; new `MIDownwardsClosure::getMaximalFlags()`; protected `SparseGridBase::getNodeHandler()`. Results unchanged.
- Maintainability: engine −`SparseGridBase` include and −1 member; the context drops from 153 to 75 lines with no `.cpp`. +2 small accessors.

## Tests
- Pinning (3/3 debug on the unchanged tree): `dim_adapt_ref_*` (naive reference, budgets, maxLevel, tolerance, repeat, thread independence, node spans, DSG engine), `MIDownwardsClosure*`, `mi_closure_order`, `CTCoeff*`, `SparseGridBase_updateClosureDependentData`, record map.
- New / extended:
  - `grid_hands_its_nodes_to_the_engine`: handler levels = closure maxima, == fresh grid after each of 4 calls, all point counts and active flags checked per call;
  - `huge_tensor_grids_get_saturated_point_counts`: 3^50 → `SIZE_MAX`, budget stop;
  - `point_counts_just_below_the_overflow_are_exact`: d39 b0, 9·3^38;
  - the test indicator checks counts and active flags of every MI in `beginRefinement`;
  - `getMaximalFlags` in the closure meta checks.
- Results: debug `--repeat 3` ✓ · normal `--repeat 3` ✓ · ASan ✓ · `SG_PYTHON=1` build ✓, 12/12 Python examples ✓, `results/WP-126/python_checks.py` ✓.

## Reference check
- `perf.py refcheck`: WARN at 1 and 16 threads, the same 3 `cos-shifted` interpolation lines as the before snapshot (pre-existing since WP-120). `perf_reference` before / after: 0 of 146 records differ (1 and 16 threads). Refinement digest (`tools/result_check.cpp`, 40 configurations d1–d100 × 2 calls, ties, MI-vector starts): identical.

## Benchmarks (A = WP-122-before, B = WP-122-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread, one case per process; default allocator, tuned in parentheses; `micro-summary.txt`; v8 = same code, `variants/v8/`):

| case | A | B | speedup | 95% CI |
|---|---|---|---|---|
| dim_adapt_ref/refine_steps10 d10 / d50 / d100 | 16.34 / 82.14 / 157.87 ms | 15.92 / 82.15 / 157.71 ms | 1.025 / 1.000 / 1.001 (1.017 / 1.004 / 1.006) | [1.013, 1.037] / noise / noise |
| dim_adapt_ref/refine d10 / d50 / d100 | 8.03 / 34.85 / 79.11 ms | 8.21 / 37.70 / 79.57 ms | 0.995 / 0.927 / 0.995 (0.990 / 1.001 / 0.998) | d50 default only (bimodal allocator) |
| dim_adapt_ref/engine d10 / d50 / d100 | 7.14 / 33.06 / 65.86 ms | 7.19 / 33.20 / 65.70 ms | 0.998 / 0.994 / 1.003 (0.995 / 0.994 / 1.000) | noise |
| dim_adapt_ref/refine_adds_nothing d10 / d50 / d100 | 786 µs / 4.83 / 7.62 ms | 755 µs / 4.83 / 7.74 ms | 1.035 / 1.001 / 0.985 (1.036 / 0.998 / 0.983) | d100 [0.980, 0.990] |
| dim_adapt_ref/closure_insert d100, assign_unsorted d100 | 39.77 / 15.79 ms | 39.58 / 15.84 ms | 1.005 / 0.998 (1.015 / 0.995) | noise |
| gen/sg/cc/b1/d20/L5, gen/mivec_sg d10, gen/dsg d20, gen/sg equi d10, dsg_assign_shuffled d15 | — | — | 0.999 / 1.000 / 0.995 / 0.994 / 1.000 | noise |

L2/L3 e2e (16 threads, `^(quad/sg|mivec)/`, 5 rounds, no load WARN; `e2e.md`): no operator or generation change except `mivec/sg/…/d15` 3.5x and `/d20` 0.45x (opposite directions, generation only). That is the OpenBLAS window: with `OPENBLAS_NUM_THREADS=1` and 10 rounds they are 0.993x / 1.022x `total` (`e2e-mivec-openblas1.md`). DSG / SG d15 / d20 generation (v8, 8 rounds): 0.998–1.008x (`e2e-gen-v8.md`).

Sum of medians (total, common cases): A = 9.127 s, B = 9.057 s (1.008x, within noise) · Peak memory geomean B/A 1.006, 0 MEM+, 0 MEM−; process floor 10.5 / 10.3 MiB.

## Attempts not kept
- **v6: point counts kept in the grid** (meta pass keeps them, the sort moves them in the coefficients' walk, the engine copies them).
  - Refinement gain: `refine_steps10` d10 / d100 1.10 / 1.07–1.10x tuned, `refine_adds_nothing` d100 1.51x.
  - Cost: e2e DSG generation at 16 threads 0.76 / 0.81x (+2.1 / +2.9 ms; diagnostic v7, which frees the array after the sort, is back to 1.00x: the kept array makes later allocations touch fresh pages), micro generation 0.95x on small SG, 4 MEM+ (+1–3 MiB).
  - A zeroed `std::vector` instead of `make_unique_for_overwrite` was 0.65 / 0.77x.
  - Owner: v8 (`e2e-gen-v6.md`, `e2e-v5-full.md`).
- **Overflow handling of kept counts** (owner question: "overkill?"):
  - saturating multiply in the meta pass: SG d20 0.90x, DSG d15 / d20 0.885x, `dsg_assign_generated` 0.86x, e2e suite 0.995x (`sat-study-micro-*.txt`, `e2e-sat.md`; "after" there = v5);
  - overflow flag per factor 0.79x (blocks vectorization);
  - per-slot log-bound gather 0.955x DSG d20;
  - bound from level sums, outside the pass (v5): neutral;
  - engine-side check against a product of maxima: far too conservative, recomputed every call (`refine_adds_nothing` 0.46x).
  - Moot with v8: only the engine counts, saturating as before.
- **Engine counts in O(d) per MI** (dropping the level-0 product): `refine_steps10` d100 0.80x, `refine_adds_nothing` 0.46x (as WP-119's lesson) → the O(nnz) path is kept.

## Profile shift / follow-ups
- Unchanged hot spots of `refine_steps10` d100: the grid's per-step sort ≈ 24 % (`largestFirstOrder` + `radixKeys` + `isTailSumLex`), meta pass 10 %, engine counts 5.7 %, closure inserts ≈ 8 %. A merge-based re-sort (old order + sorted new MIs) would target the 24 % → optimization WP; options (a) / (b) of the prompt not pursued (no sort change here).
- Not implemented, for the record:
  - insert-path options (strategy reusing the primitive's backward neighbours: saves nnz of 2^nnz − 1 lookups; non-virtual fast path ≈ 1.4 % of an insert);
  - `permuteRows` width-1 path (≤ 2 %);
  - closure reserve from `maxTensorGrids` (needs a cap heuristic; tuned allocator shows no algorithmic gain);
  - `RegularCTCoeffStrategy` `final` (removes the `clone` `@warning` for it; API restriction → owner).
- Owner TODO in `sgpp_combigrid.hpp:81` ("all exposed, e.g. context?"): context and batch reach C++ users through `dim_adapt_ref_indicator.hpp`, so they could leave the umbrella header (= Python API) → WP-107.
- v6 as an option if refinement becomes a judged hot path (WP-95): a `SparseGrid`-only count hand-over would avoid the DSG cost but needs a per-type switch in the base.
- Test runtime: the refinement suites take ≈ 4.5 s debug (`matches_reference…` 2.8 s); `complete_grids_are_exact_on_the_spaces_of_their_rules` untouched (outside scope).
- Docs backlog: refine with a node handler of the grid; the context is a plain struct, valid per hook; `getMaximalFlags`.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
