# WP-120 — Grids store the closure

Status: PROPOSED · Date: 2026-12-10 · Base commit: ac20f488b (+ new micro case `refine_steps10`, before-tree 720ca3194)
Recommendation: owner decision needed — accept: realistic refine calls are 1.3–1.6x faster and the suite sum is 1.011x. Two small `mivec/sg` cases look 5–11x slower, but that is the OpenBLAS pool (code-level neutral with `OPENBLAS_NUM_THREADS=1`; see Gain vs. cost).
Machine: `perf.py calibrate` ratios e2e 0.999 / 0.999 → 1.001 / 0.998, micro 1.008 / 1.005 → 1.001 / 0.996

## Change
- Owner decisions at the start (12-09/10): (1) `getLevels()` → **`getTensorGridMIs()`** (`LvlMIVecView`; Python: `LvlMIVec` copy). (1c) `operator==` = closure + coefficients as sequences (delegates to the new `CTCoeffMIClosure::operator==`) + nodes. (2) Instead of one fixed scope per getter: **`enum class TGSelection { NonZeroCoeff, All }`** on `nTG`, ranges, `getTensorGridMIs`, `getCoefficients` and the by-MI lookup. The no-arg overloads use the grid type's default (`getDefaultTGSelection()`: SG `NonZeroCoeff`, DSG `All`); by-index access takes any i < `nTG(All)`. Owner chose layout A: both types store **c ≠ 0 first, then c = 0, each part canonical** (owner: come back before adopting per-type order B; not needed). Meta values cover the default selection, nodes the whole closure. By-MI lookup = closure hash, index lazy + thread-safe.
- `SparseGridBase` stores a `CTCoeffMIClosure` (+ cached coefficient span, c ≠ 0 count). `assignTensorGrids(CTCoeffMIClosure)`. In-place updates go through `getClosure()` + `tensorGridsUpdated(nodes)`. Sorting: `CTCoeffMIClosure::sortTensorGrids(nGP, lvlSums)` = split by coefficient + `tools::sparse_grid::canonicalOrder` per part + one virtual `permute` (levels, built hashes / table remap via `MIHashIndex::permute`, maximal flags, strategy coefficients).
- `MIDownwardsClosure`: levels as `LvlMIVec`; `ofDownwardsClosedSet` (no lookups); **lazy index** (hashes + table + maximal flags; `misc::CopyableOnceFlag`, double-checked); public `ensureIndexed()`; `permute`, `maxLvls()`, `operator==`.
- Generation through the strategy: new virtual `SGGenInstr::genCTCoeffMIClosure()`. Default = `genFullMIVecWithCoeffs` taken over as closed (complete grids). MIVec = `downwardsClosure()` + batch d sweeps (now parallel above `MIN_MIS_FOR_CONCURRENCY` like `computeCTCoeffs`), which replace `computeCTCoeffs` (also in `genFull/ReducedMIVecWithCoeffs`).
- `SparseGrid::refine` in place: engine on the grid's closure, no reconstruction; nodes + sort once at the end, nothing at all if no MI was added. `RefinementResult` removed. `genSGNodesHandler` takes the per-dim maxima. D4: indicator / node exceptions leave a destroy-only grid; criteria still throw before any change.
- Small public additions needed by (a): `MIVecView::operator==`, `explicit MIVec(MIVecView)`. Python: `getTensorGridMIs`, `TGSelection_*` overloads, `getDefaultTGSelection`; `genCTCoeffMIClosure` `%ignore`d.
- Files: grids/{sparse_grid_base,sparse_grid,deltas_sparse_grid}.{hpp,cpp}, new grids/tensor_grid_selection.hpp; multiindices/{mi_downwards_closure,ct_coeff_mi_closure,regular_ct_coeff_strategy}.{hpp,cpp}, ct_coeff_strategy.hpp, multiindex_vector{,_view}.hpp; miscellaneous/hashing/mi_hash_index.*, new miscellaneous/concurrency/copyable_once_flag.hpp, new tools/permutation/permute_rows.hpp; tools/sparse_grid/tensor_grid_order.*, tools/sparse_grid_generation/sparse_grid_node_generation.*, tools/dimension_adaptive_refinement/refinement_engine.* (− refinement_result.hpp); generation instructions (base, MIVec); DSG index data contexts (getter rename); dim_adapt_ref_statistics.hpp (doc); sgpp_combigrid.hpp; build/pysgpp/{combigrid,MultiIndex}.i; perf_micro.cpp, perf_dim_adapt_ref_micro.hpp; docs CLAUDE.md §2/§6, claude/module-reference.md, claude/python-bindings.md. src +831 / −525 (+171 new).

## Gain vs. cost
- Gain (L1, 1 t, default / tuned allocator): **repeated refine calls that add MIs** (`refine_steps10`, 10 calls of n/10): d10 20.1→15.5 ms (1.30x / 1.30x), d50 118.7→81.9 (1.45x / 1.32x), d100 255.0→162.3 (1.57x / 1.38x). A call that adds nothing (side number): 2.89x / 1.86x / 1.96x. MIVec generation: SG d10 S12 1.42x, DSG d10 1.56x, DSG d20 S10 2.50x. **e2e suite sum 36.328 → 35.941 s (1.011x, −387 ms)**: DSG quadrature operators 1.2–4.0 % faster (also b1 d15/d20, whose order is unchanged: not attributed), SG neutral, `expensive/` 1.000x.
- **Regressions**:
  - **(1) `mivec/sg/cc-exp/b1/d15/S10/n300` total 19.8 → 102.1 ms and `d20/S7/n300` 2.2 → 17.4 ms, in generation.** The batch sweep's OpenMP regions run inside OpenBLAS's busy-wait window after the warm-up's operator (RP-3: barrier wake-ups complete once per 4 ms tick). This happens intermittently, in 5 of 8 processes; `OMP_WAIT_POLICY=active` doesn't help. With `OPENBLAS_NUM_THREADS=1` all mivec cases are neutral (d15 0.982x, d20 1.025x, generation 2.46 → 2.55 ms; `e2e-mivec-openblas1.md`). `before`'s `computeCTCoeffs` regions are not hit; why is open (follow-up).
  - **(2) Complete-grid generation +7–9 %** (micro: DSG d20 L6 19.7 → 21.3 ms, d15 L7 0.92x, SG equi b1 d10 L7 0.95x default / 0.78x tuned): the split, order vectors, cycle-walk permute, and a serial maxima pass in place of the parallel `computeComponentWiseMax`. 16-t generation timings are dominated by the same OpenBLAS effect in both directions (SG 3–15x faster, DSG 0.25–0.8x; ≤ 1.1 ms absolute).
  - **(3) `refine` / `engine` d100 with the default allocator** 0.76x / 0.66x: glibc mmap-threshold bimodality. The length of the `--filter` string alone flips which snapshot is slow (`d100-allocator-bimodality.txt`); tuned 1.03x / 0.96x. Single-call `refine` d10 / d50 within noise.
- Memory: geomean B/A 1.002, 3 MEM+ (sg b1 d10 L7 +4.1 %, dsg b0 d5 L12 +4.7 %, interplin dsg d8 +5.5 %), 4 MEM− (sg d15 L6 −8.8 %, d20 L5 −12.3 %, mivec d10 −5.0 %, d15 −3.9 %). Largest: sg equi b0 d2 L20 90.8 → 106.9 MiB (spread 23 %, unflagged).
- API / functionality: as decided by the owner (above) + D4. DSG order changes where c = 0 MIs exist (agreed layout A), so their results change at round-off level.
- Maintainability: one storage for both grid types, no per-call reconstruction, no `RefinementResult` copy. The closure gains a lazy, synchronized index and a permute primitive.

## Tests
- Pinning (passed on the unchanged code, debug ×3): all grid / generation / operator tests, `dim_adapt_ref_sparse_grid_refine{,_exceptions}`, `tests/multiindices/`.
- New: `multiindices/mi_closure_order_test.cpp` (lazy index == eager, concurrent first lookups, permute keeps everything together with a built / unbuilt index, sort puts c ≠ 0 first independent of input order, equality). `grids/sparse_grid_closure_storage_test.cpp` (both grid types store the whole closure, all selections / accessors / by-MI lookups consistent, concurrent first lookups, generation through the strategy == `computeCTCoeffs`, meta values). Adapted: order contract per part, exceptions test (D4: propagate, destroy-only), assign / order test subclasses (closure input), getter rename everywhere.
- Results (final code): debug `test --repeat 3` ✓ · normal `--repeat 3` ✓ (code identical to `WP-120-after`) · ASan ✓ (serial-sweep variant; the final change is one `omp parallel for`). Python: `SG_PYTHON=1` build ✓, 12 examples ✓, `results/WP-120/python_check.txt` ✓.

## Reference check
- `perf.py refcheck`: WARN (1 and 16 t). The same 3 WARNs as `WP-120-before` (pre-existing). One value moved: `interp/dsg/equi/b0/d2/L5/cos-shifted` value 5 ×1.27 → ×1.46 (agreed DSG order change, round-off). `perf_reference` diff: all SG cases bitwise identical; the 15 changed lines are DSG cases with c = 0 MIs (d2/d3, one MIVec DSG). Refine digest (`result_check`, 40 configurations × 2 calls) identical before / after.

## Benchmarks (A = WP-120-before, B = WP-120-after; speedup = A/B, > 1 is faster)
L1 micro (1 thread, one case per process; default allocator, tuned in parentheses; all 128 rows in `micro-summary.txt`):

| case | A | B | speedup | verdict |
|---|---|---|---|---|
| dim_adapt_ref/refine_steps10 d10 / d50 / d100 | 20.06 / 118.7 / 255.0 ms | 15.51 / 81.9 / 162.3 ms | 1.30 / 1.45 / 1.57 (1.30 / 1.32 / 1.38) | faster |
| dim_adapt_ref/refine d10 / d50 / d100 | 7.66 / 38.4 / 58.9 ms | 7.79 / 38.5 / 77.5 ms | 0.98 / 1.00 / 0.76 (0.98 / 1.01 / 1.03) | ~ / ~ / bimodal |
| dim_adapt_ref/engine d10 / d50 / d100 | 7.07 / 32.5 / 43.3 ms | 7.32 / 33.2 / 65.5 ms | 0.97 / 0.98 / 0.66 (0.97 / 0.99 / 0.96) | SLOWER |
| dim_adapt_ref/reconstruct (adds nothing) d10 / d50 / d100 | 2.36 / 10.56 / 19.49 ms | 0.82 / 5.67 / 9.96 ms | 2.89 / 1.86 / 1.96 | faster |
| gen/mivec_sg d10 S12 · mivec_dsg d10 S12 · mivec_dsg d20 S10 | 16.3 / 17.9 / 11.6 ms | 11.5 / 11.5 / 4.6 ms | 1.42 / 1.56 / 2.50 | faster |
| gen/dsg/equi/b1 d20 L6 · d15 L7 · dsg b0 d3 L16 | 19.7 / 11.7 / 0.139 ms | 21.3 / 12.7 / 0.149 ms | 0.92 / 0.92 / 0.94 | SLOWER |
| gen/sg/equi/b1/d10/L7 · sg/cc/b1/d20/L5 | 2.51 / 12.1 ms | 2.64 / 4.62 ms | 0.95 (0.78) / 2.62 (0.98) | mixed |
| dim_adapt_ref/ct_coeffs_batch d10 / d50 / d100 | 2.25 / 27.6 / 72.5 ms | 2.38 / 31.0 / 80.6 ms | 0.94 / 0.89 / 0.90 | SLOWER |

L2/L3 e2e (16 threads; full suite `.*`, `e2e.md`):

| case | metric | A | B | speedup | verdict |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.535 s | 5.374 s | 1.030 | faster |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.982 s | 6.826 s | 1.023 | faster |
| quad/dsg/equi-exp/b1/d20/L6 | total / generation | 1.153 s / 13.9 ms | 1.139 s / 17.5 ms | 1.012 / 0.79 | faster / SLOWER |
| quad/sg/equi-exp/b1/d20/L5 | total | 213.0 ms | 209.5 ms | 1.018 | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 322.6 ms | 322.8 ms | 1.001 | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total (OPENBLAS=1) | 19.75 (19.79) ms | 102.1 (19.95) ms | 0.19 (0.98) | SLOWER (~) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total (OPENBLAS=1) | 2.17 (2.22) ms | 17.38 (2.16) ms | 0.09 (1.03) | SLOWER (~) |

Sum of medians (suite): A = 36.328 s, B = 35.941 s, saved = 387 ms (1.011x) · expensive/ 1.000x · Full reports: `combigrid/perf/results/WP-120/`

Peak memory: geomean B/A = 1.002 · 3 MEM+ / 4 MEM− (above) · process floor A = 10.5 MiB, B = 10.5 MiB

## Attempts not kept
- Serial batch sweep (first `WP-120-after`, `e2e-v1.md`, `micro-v1/`): MIVec generation at 16 t +0.4 … +6 ms, and the OpenBLAS window then hit the operator (d15 17 → 35 ms). The parallel sweep was kept.
- `permuteRows` with element-wise row copies instead of `copy_n`: no change (gen 0.98–1.01). Gather with run detection into a temporary + copy back: SG d10 L7 1.17x tuned, DSG unchanged, SG d5 L10 0.77x default, plus an n·d temporary. Dropped.
- Sweep structured exactly like `computeCTCoeffs` (`parallel` + inner `omp for`): same OpenBLAS stalls.

## Profile shift / follow-ups
- **OpenBLAS pool vs. first OpenMP regions** (RP-3, D-3): the judged numbers of the short mivec cases depend on whether a phase's OpenMP regions fall into OpenBLAS's busy-wait window. combigrid's operators use Eigen for the CC FFT, so the pool may be pure overhead. Options: `openblas_set_num_threads(1)`, or not linking Armadillo/OpenBLAS (build decision, owner). Also: why `computeCTCoeffs`' regions escape it.
- WP-121 (observed, not measured unless noted):
  - Public API, owner decision:
    - `SGGenInstr`: the grids use only `genCTCoeffMIClosure()`. `genFull/ReducedMIVec[WithCoeffs]` could become non-virtual helpers on the closure (one virtual per instruction; Python-bound).
    - `computeCTCoeffs` / `MIVecLookup` / `MIVec::lookup()`: no production user left (tests, micro, `isMIVecDownwardsClosed`). Retire, or forward to the closure (`isDownwardsClosed`: 2^d → d lookups per MI).
    - Read-only utilities (`CTCoeffMIClosure` ctors, `genMIVecDownwardsClosure`, `isDownwardsClosed`) could take `LvlMIVecView`, removing the `LvlMIVec(grid.getTensorGridMIs())` copies in the tests.
  - Internal:
    - Drop `CTCoeffMIClosure(const LvlMIVec&, span)` (only tests / micro since the reconstruction is gone); `tensorGrids(nonZeroOnly)` after the generation item above.
    - Complete-grid generation +7–9 %: skip the split and the order vectors when all c ≠ 0 (every complete grid with d > L); parallel maxima pass in the closure ctor.
    - Closure levels as `LvlMIVec` carry `MIVec`'s caches and an aliasing check per append (`ct_coeffs_batch` 0.89–0.94x). A plain vector + `LvlMIVecView` needs a buffer hand-over from `MIVec` for `ofDownwardsClosedSet`.
    - DSG `CTCoeffTrie` could take the `NonZeroCoeff` prefix and drop its zero check.
    - DSG operators +1–4 % unexplained (also cases with unchanged order): check for a layout effect.
- WP-122:
  - Nodes twice per refine: the engine builds its own regular-node handler and the grid regenerates its handler afterwards. For SG, start from the grid's handler and hand the engine's back (not for DSG / WP-109: delta nodes).
  - Point counts twice: per call for all closure MIs in the engine (≈ 12 % of the state preparation at d100) and in `computeMetaValues` (discarded). Keep them in the grid.
  - The engine needs `const SparseGridBase&` only for the core attributes and the node storage: pass those directly; merge the one-line `refine()` wrapper into the class (S9 leftover).
  - Active = maximal at the start: copy the closure's flag array instead of the per-MI `isMaximal` loop.
  - d100 allocator bimodality: reserve the closure from `maxTensorGrids`.
  - `reconstructionSeconds` now means "state preparation": rename or drop. Context → struct.
  - Open TODOs in `ct_coeff_strategy.hpp` (`coefficients()` docs, lazy-strategy concurrency) and `ct_coeff_mi_closure.hpp` (`operator[]` → (MI, coefficient), rename `tensorGrids()`).
  - Micro cases whose meaning is gone: retire / rename `reconstruct_state`, `assign_input_copy`, `ct_coeffs_compute`; `engine` now runs on a copied closure.
- Docs backlog: `TGSelection` semantics + prefix layout; lazy index (thread-safe; copying concurrently with a first lookup is not supported); refine is destroy-only on indicator / node exceptions; a refine that adds nothing leaves the grid unchanged; Python `getTensorGridMIs` returns a copy (no keep-alive).

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
