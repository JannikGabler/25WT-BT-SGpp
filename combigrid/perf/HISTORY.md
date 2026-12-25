# History — combigrid development phase (formerly optimization phase)

Finished work packages (accepted / rejected / dropped) with their results, and the archive of the
master's log. Maintained by the master session; current state: [STATUS.md](STATUS.md). Commits:
`git log --oneline --grep 'Accept\|Reject'` (owner's messages "Accept/Reject WP-NN: …").

## Finished work packages

| Rank | ID | Title | Status | Result | Summary |
|---|---|---|---|---|---|
| – | WP-00, 11, 13–16, 20 | Setup; toolchain; flags; memory harness; benchmark move; `FlatNestedVector` | accepted | nosi 1.023x; strict aliasing 0.988x; quad/dsg 1.037x | [summaries/](summaries/) |
| – | WP-01, 02, 03 | SG quad per point; DSG trie at high d; MI-set closure | accepted | quad/sg 2.4x; quad/dsg 1.46x (b1 d20 5.34x); mivec 5.08x (d20 531x) | [01](summaries/WP-01-sg-quad-per-point.md) [02](summaries/WP-02-dsg-trie-work.md) [03](summaries/WP-03-downwards-closure.md) |
| – | RP-1–6 | Re-profilings | accepted | **rp-6 2.014x** (d ≥ 7 1.99x): quad/sg 2.74x, quad/dsg 1.51x (48.7 % of the suite), interp/sg 1.56x, interplin/sg 1.41x, mivec 8.49x; memory 0.716; RP-6 lever: largest-first TG order (→ WP-77) | [RP-5](summaries/RP-5-reprofiling.md) [RP-6](summaries/RP-6-reprofiling.md) |
| – | RP-7 | Re-profiling after WP-77 / WP-127 (+ first cumulative view of the `refine/` groups) | accepted (12-15, be42203ff; re-profiling) | **rp-7 2.005x** (d ≥ 7 1.97x; 38 cases 69.76 → 34.79 s); suite 36.38 s (0.999x vs. rp-6: WP-77 −0.38 s cancelled by a DSG row-loop placement flip +0.42 s → WP-44 + WP-100 pin); quad/dsg 49.8 % of the suite; `expensive/` 1.131x, cached 1.031x, `refine/` 1.077x, `refine/ expensive` 1.015x; memory 0.720; levers: WP-128 batch gate ≈ −0.75 s, WP-111 low-d gain kernel ≈ −0.28 s, WP-115 65 ms (→ WP-109) | [RP-7](summaries/RP-7-reprofiling.md) |
| – | RP-8 | Re-profiling after WP-44 / WP-128 (+ first profile of `refine/dsg`, WP-07 sizing, allocator / page-fault effects, complete-SG generation at high d) | accepted (12-18, 8a08a72da; re-profiling) | **rp-8 2.069x** (d ≥ 7 2.04x; 38 cases 69.84 → 33.75 s); suite 35.35 s (1.029x vs. rp-7: WP-44 −1.09 s, OpenBLAS spike +0.08 s); quad/dsg 48.2 % of the suite; `expensive/` 1.001x, cached 1.009 s, `refine/` 1.031x, `refine/ expensive` **2.035x** (WP-128); memory 0.699 (vs. rp-7 0.978); DSG `refine` = SG `refine`, refined-DSG quadrature 55 % projected sub-tries (WP-21, stays on hold); page faults 8–16 % of warm refinement (folded into WP-130 / 134 / 111); WP-07 ≈ 0.01 s judged (value: WP-110); levers: WP-111 low-d gain kernel ≈ −0.27 s | [RP-8](summaries/RP-8-reprofiling.md) |
| – | WP-24, 29a–d | Vector-valued (design T): exploration + SG, DSG, interpolation, Python | accepted | scalar 0.995–1.002x; m = 32: SG 1.29–2.68x, DSG 1.96–2.96x, interp 1.25–2.12x | [summaries/](summaries/) |
| – | WP-25, 26, 28, 40, 27 | Caching (design W): in memory, LMDB disk tier, library-free headers, adaptive policy | accepted | judged 0.998–1.001x; 1 µs fn warm 6.6–14.8x; Python warm 1309–2505x; Adaptive cost-0 fn 0.57–0.86x of plain | [26](summaries/WP-26-caching-in-memory.md) [28](summaries/WP-28-caching-disk-tier.md) [40](summaries/WP-40-caching-headers-micro-compaction.md) [27](summaries/WP-27-caching-adaptive-policy.md) |
| – | WP-04, 17, 23 | DSG row loop; batched evaluation; base cross-library calls | rejected | WP-04 quad/dsg 1.047x (complexity); WP-17 0.960x; WP-23 0.999x (→ WP-32 / 33) | [04](summaries/WP-04-dsg-row-loop.md) [17](summaries/WP-17-batched-evaluation.md) [23](summaries/WP-23-cross-library-calls.md) |
| – | WP-10, 12, 19, 38, 53, 58, 59, 75 | Armadillo linking; toolchain re-measure; SG load balancing (→ WP-56); hygiene (→ backlog); integrand placement; domain rows = unit rows on [0, 1] (→ WP-92, WP-90 plan, 11-28); interp guided → dynamic (→ WP-77, RP-6); byte-type stores (RP-6: no candidates) | dropped | | |
| – | WP-36, 08, 06, 52 | Interpolation: exploration; corner loop; SG global kernel; shared weighted-sum kernels | accepted | interplin/sg 1.29x (−1.02 s); interp/sg 1.35x (−1.47 s); WP-52 refactoring 0.999x | [36](summaries/WP-36-interpolation-exploration.md) [08](summaries/WP-08-corner-loop.md) [06](summaries/WP-06-global-interp-kernel.md) [52](summaries/WP-52-weighted-sum-kernels.md) |
| – | WP-47, 45, 50 | `DeltasSparseGrid` linear / global interpolation + Python bindings (+ judged `interp(lin)/dsg` cases) | accepted | DSG vs. SG 16 t: interplin d10 4.56x (d2 0.60x), interp cc d7 8.48x, d2 3.40x; Python 2.2–7.0x | [47](summaries/WP-47-dsg-linear-interpolation.md) [45](summaries/WP-45-dsg-global-interpolation.md) [50](summaries/WP-50-dsg-python-bindings.md) |
| – | WP-18 | Tensor-grid storage: unit + domain `NodeTable`s, SoA, views, explicit domain / unit accessors | accepted (11-15) | e2e 1.005x; **memory 0.810** (sg equi d2 L20 620 → 346 MiB, dsg b1 d20 218 → 83) | [WP-18](summaries/WP-18-tensor-grid-storage.md) |
| – | WP-05 | SG quadrature at low d: shared lazy weight table (`misc::QuadWeightTable`), CC rule in place | accepted (11-15) | cc d2 L20 1.555x (−460 ms); e2e 1.010x; **memory 0.938** (sg cc d2 862 → 310 MiB) | [WP-05](summaries/WP-05-cc-weight-table.md) |
| – | WP-56 | SG quadrature: real FFT of length m (re-pinned hashes), eager weight table (dynamic, largest row first), TG loop guided → dynamic | accepted (11-15) | cc d2 L20 792 → 438 ms (1.84x), equi b1 d10 L7 1.22x, mivec cc d10 1.32x; −551 ms; **memory 0.981** (cc d2 L20 323 → 195 MiB); weights \|Δ\| ≤ 4.2e-22 | [WP-56](summaries/WP-56-cc-weights-critical-path.md) |
| – | WP-62 | Dimension-adaptive refinement: exploration + implementation plan (owner's request) | accepted (11-17) | GG + profit 8.5–42x fewer evaluations than the complete CT (d10); d100 L2 CT 4.0e-3 vs. adaptive 7.5e-8 (2e5 evals); bookkeeping 10.5–47.5 ns/eval; judged suite unchanged | [WP-62](summaries/WP-62-dimension-adaptive-exploration.md) |
| – | WP-49 | DSG lin. interp.: slot weights by sum factorization over closure fibers, thread-count independent; gate 640 visits | accepted (11-17, 59f2899e4; DSG pinning hashes re-pinned) | interplin/dsg d10 1.58x, d8 1.54x, d5 1.50x, d2 1.13x; −0.363 s; memory 0.995 (d10 MEM+ 15.3 → 15.9 MiB, d8 MEM−) | [WP-49](summaries/WP-49-dsg-interplin-slot-weights.md) |
| – | WP-76 | Judged suite: cases with expensive source functions (group `expensive/`, owner's D1–D6; protected files by patch) | accepted (11-17, 76a83f06b) | 21 judged cases 17.77 s + 4 cached 1.05 s per pass (suite ≈ 55.5 s); A/A within noise; refcheck OK (146 refs); old cases 1.008x (placement), memory 1.011; efficiency mivec SG 0.42 / DSG 0.62, interplin/dsg d5 0.48 | [WP-76](summaries/WP-76-expensive-source-function-cases.md) |
| – | WP-73 | Cross-call operator data cache: clear / entries / bytes on `SparseGridBase`, options per operator (`useCrossCallOperatorDataCache`), concurrency (a); DSG `interplin` parallel-region bug fix (owner's request) | accepted (11-18, b9bf8bb65) | judged 0.999x, `expensive/` 1.001x, memory 1.005; repeated calls flag on 16 t: SG quad cc d2 L20 1.19x, DSG quad 1.03–1.15x | [WP-73](summaries/WP-73-operator-data-cache-control.md) |
| – | WP-82 | DSG quadrature: cross-call cache on by default via the new `DeltasSparseGridQuadratureOptions` (`QuadratureOptions` = `SparseGrid` only; API change agreed) | accepted (11-18, 37a84e1af) | judged 1.000x, `expensive/` 0.999x, memory 1.004; repeated DSG quad calls 16 t 1.04–1.31x; retained index 0.9–17.8 MiB (e2e), cc d2 L20 64 MiB (owner: keep, documented) | [WP-82](summaries/WP-82-dsg-quad-cache-default.md) |
| – | WP-79 | Textbook operators `textbookQuadrature` / `textbookInterpolate` / `textbookInterpolateLinear` (naive serial per-TG CT on `SparseGrid`, one vector core per operator, C++ + Python; owner's request; incl. the owner's rework) | accepted (11-21, d3b7f00ba) | feature: judged 1.002x, `expensive/` 0.999x, memory 1.008 (0 flags); refcheck = known WARN; textbook / optimized 1 t: quad 1.40–1.41x, interp 1.37–1.47x, interplin 1.13–1.17x | [WP-79](summaries/WP-79-textbook-operators.md) |
| – | WP-83 | SG quadrature with cheb1 nodes: rules obtained serially before the OpenMP regions (`std::terminate` → catchable exception), new `FejerFirstQuadRule(includeBoundary)` (Fejér-1 / interpolatory with boundary nodes, Bluestein FFT), additive virtual `NodeGenFunc::getQuadRule(n, includeBoundary)` (owner 11-22); bug fix + feature, incl. the owner's rework | accepted (11-22, c43b8f21b) | feature: judged 0.996x (noise), `expensive/` 0.999x, memory 1.003 (0 flags); refcheck = known WARN; existing results bitwise; cheb1 rule ≈ 4.8x CC at equal n (n = 131073: 29.9 vs. 6.25 ms) | [WP-83](summaries/WP-83-cheb1-quadrature.md) |
| – | WP-61 | SG quadrature: bitwise thread-count-independent results — per-TG results in a TG-indexed buffer, serial compensated combination in TG order (`tools::numerics::CompensatedSum` / `compensatedDotProduct(s)`, Neumaier + exact product errors; owner 11-23); incl. the owner's rework (concepts → `miscellaneous/cpp_concepts/`, sums → `tools/numerics/`, `FlatNestedVec(n1, …, nD)`) | accepted (11-24, 1b8e1495f) | functional: SG quad / mivec bitwise 1 = 2 = 3 = 16 t, combination round-off ≈ 1 ulp (b1 d15 L6 16 t error 3.5–5.0e-9 → 2.0e-10); judged 0.998x (rework 1.000x), `expensive/` 0.998x, memory 0.999 / 1.007 (0 flags); refcheck = known WARN; 116 / 432 pinned 1 t values ≤ 15 ulp, `grid_storage_pinning` SG hashes re-pinned | [WP-61](summaries/WP-61-sg-quad-ordered-sums.md) [rework](summaries/WP-61-owner-rework-check.md) |
| – | WP-48 | Ordered compensated CT combination in the remaining drivers (WP-61 pattern: TG-indexed per-TG values + serial compensated pass) in DSG quadrature, SG `interpolate`, SG `interpolateLinear` (scalar + vector; owner 11-24: extended, functional agreed); small-call gate refuted | accepted (11-24, 4523e028b) | functional: all operators bitwise 1 = 2 = 3 = 16 t (0 of 146 reference cases vary, before 53); judged 1.000x (interplin/sg d2 L16 1.117x), `expensive/` 1.000x, memory 1.003 (0 flags); refcheck = known WARN; `grid_storage_pinning` DSG hashes re-pinned | [WP-48](summaries/WP-48-ordered-ct-combination.md) |
| – | WP-77 | TG-loop load balance: per-grid largest-first TG order (`SparseGridBase::getTGProcessingOrder()`, O(nTG) counting sort by size class, TGs < total/4096 points keep index order) in SG quad / mivec, DSG quad, SG interp (`schedule(dynamic)`); SG interplin static → dynamic (owner in-session); split variant dropped (owner 11-25) | accepted (11-25, c997a57e1) | suite 36.326 → 35.935 s (1.011x), `expensive/` 17.751 → 15.894 s (1.117x; mivec/sg d15 c100us 1.38x, mivec/dsg 1.60x); interp/sg cc d2 L12 1.49x, mivec d15 S10 1.33x; bitwise unchanged 1/2/3/16 t; refcheck = known WARN; memory geomean 1.005 (3 MEM+ quad/dsg b1 d15 / d20, b0 d3 L16 ≤ +3.5 MiB; 2 MEM− d10 L7); costs: generation DSG d20 L6 +2.9 ms, cached SG quad c100us 0.927 (concurrent misses → WP-87), interplin/sg d2 L16 0.959 | [WP-77](summaries/WP-77-tg-load-balance.md) |
| – | WP-35 | Fragile tests + audit (test-only): magnitude-scaled checks for cancelling SG quadrature integrals (12 cases → 6 helpers, 14 pinned seeds), count-based cache spill, adaptive 1-thread cold start + probes, `negligibleFunc`; owner's follow-up rounds: no-FFT CC fallback (exactly reduced cosine table + compensated sums), `grid_storage_pinning` golden values with tolerance 1e-12 (1 + \|g\|) instead of bit hashes, `CC_PIN_HASH_DEBUG` removed | accepted (11-26, 765738082) | tests: 0 of 10 000 seeds fail (before 1.0 %), 50/50 normal suites, pinning passes in Eigen-only / Armadillo-only / no-FFT / portable builds; no-FFT CC weights 1.4e4 → ≤ 2.61 eps / m; e2e 1.000x (LTO placement), memory 1.005 (0 flags); refcheck = known WARN | [WP-35](summaries/WP-35-fragile-tests.md) |
| – | WP-88 | Preparation for dimension-adaptive refinement (refactoring, agreed API change): `NodeGenFunc` → `NodeFamily` (`node_families::EquidistantNodes` / `FirstTypeChebyshevNodes` / `SecondTypeChebyshevNodes`, `get*Nodes()`, `setNodeFamily*`, Python `NodeFamilyVector`; files → `node_families/`), `*sg_gen_instruction` files → `*sparse_grid_generation_instruction` (class names kept), ids of node families / interpolation methods / quadrature rules + FNV-1a hashing removed, `getBarycentricFormula()` one static instance (no map / mutex); protected patch applied by the owner | accepted (11-28, 4e1aecfcd) | refactoring: bitwise unchanged (146 reference cases, 1 / 16 t); suite 1.000x, `expensive/` 1.000x, memory 1.004 (0 flags); by-product interp/sg equi d3 L5 1.116x, cheb1 d3 L6 1.030x (mutex off the per-point path, ≈ 2 ms); refcheck = known WARN | [WP-88](summaries/WP-88-renames-and-id-removal.md) |
| – | WP-89 | Grids store only the grid-defining attributes (refactoring, agreed API change): new public `SGCoreAttributes` (base of `SGGenInstr`; domain, node families, count functions, boundary offset), grids hold a copy (`getCoreAttributes()`, Python copy) instead of a cloned instruction; `clone()` / `getGenInstr()` removed; grids independent of the instruction and its `LvlMIVec`; owner's in-session additions: `==` on `SGCoreAttributes`, pure-virtual `SGGenInstr::operator==` (closure-based for `MIVecSGGenInstr`), `MIVec::operator==` | accepted (11-28, 624acb583) | refactoring: bitwise unchanged (146 reference cases, 1 / 16 t); reduced e2e (6 cases) 1.002x (noise), `expensive/` 0.999x, memory 1.000 (0 flags); refcheck = known WARN | [WP-89](summaries/WP-89-grid-defining-attributes.md) |
| – | WP-90 | `NodeStorage` design (owner-placed design exploration, interactive): inventory, architecture approved in-session (level-free line keys `(NodeFamily*, nInner, nInnerCoarser, interval)`, one line incl. boundary + inner sub-span, [0, 1] domain key = unit line, `shared_ptr` handles, retention `min{max{K, S_f}, R}` for unit lines, domain lines never retained, global + optional custom storage), prototypes, implementation plan WP-91 → 92 → 93 | accepted (11-28, fd9163a3b) | design: no library change; prototype bitwise node facts 12.6 M nodes / 0 mismatches, stress 50 / 50 × 16 t + 3 / 3 TSan clean; estimates: sg d2 L20 −32 MiB, dsg d3 L16 −1 MiB, generation −4 … −7 ms, operators neutral | [WP-90](summaries/WP-90-node-storage-design.md) |
| – | WP-91 | `NodeStorage` core (owner-placed, agreed API change): public `NodeLineKey` (+ hash), `NodeLine`, `NodeStorage` (lazy batches, one lock pass, own lines largest first in parallel, per-line `exception_ptr`, retention `min{max{K, S_f}, R}` for unit lines, K = 4096, R = 2^20), `getGlobalNodeStorage()`; `NodeFamily` delta generators by counts (any (m + 1) \| (n + 1) for equi / CC), `getSuggestedNodeStorageKeepThreshold()`, span generator overloads; `MIN_NODES_FOR_CONCURRENCY` → `constants::node_storage`; Python bindings; grids keep `NodeTable`s (WP-92) | accepted (11-29, c311814d5) | architecture: nodes bitwise (146 reference cases, 1 / 16 t); `^quad/dsg/` e2e 0.999x (noise), memory 1.009 (0 flags), floor ≈ +0.25 MiB; micro gen/dsg/equi/b0/d3/L16 0.980 (−36 µs), gen/sg/equi/b0/d5/L10 0.991; lookup 247 ns / key; TSan / ASan / Python clean; refcheck = known WARN | [WP-91](summaries/WP-91-node-storage-core.md) |
| – | WP-92 | Grids + consumers on `NodeStorage` (owner-placed, agreed API change): `misc::SGNodes` (per (dim, level) unit / domain `NodeSlot`s into storage lines, one `getLines` batch, [0, 1] domain = unit lines), constructors with optional `NodeStorage&`, `getUnitNodes` / `getDomainNodes` / `nNodes` / `maxLvl` / `getNodeStorage`; `NodeTable`, dead `extensive_sparse_grid` / `fast_quadrature`, `NodeFamily` `DataVector&` overloads removed; `QuadWeightTable` per (unit line, count); merges WP-58, hygiene D2 / D5; owner in-session: no `setStorage()`, names `SGNodes` | accepted (11-29, 45640c71f) | architecture: nodes bitwise (146 reference cases, 1 / 16 t); suite 1.002x, `expensive/` 1.002x; **`MEM−`** sg equi d2 L20 131 → 102 MiB, cc-uq d2 L20 199 → 179 MiB; `MEM+` interplin/dsg b1 d2 L16 +0.9 MiB; generation sg equi d2 L20 2.4x; costs: cc-uq d2 L20 operator 0.933 (→ WP-96), small shifted grids generation +10 … 95 µs (→ WP-97); refcheck = known WARN | [WP-92](summaries/WP-92-grids-on-node-storage.md) |
| – | WP-99 | Clean-up after WP-92 (owner-placed, owner's 7 points, plan agreed in-session `results/WP-99/plan.md`): `misc::SGNodes` → `SGNodesHandler` (`nodeHandler_`, `getSGNodesHandler()`); `NodeSlot` → `std::span<const double>` + per-slot line indices (`unitLineIdx` / `domainLineIdx`); slot accessors return spans; one span `TensorGridView::nodesInDim`; DSG lin / global interp indices read the grid's slots (no node copy / sort, `collectDeltaNodes` gone); view's raw pointers kept (point 3); scratch spans measured and dropped | accepted (11-29, 45d6bd91b) | refactoring: bitwise unchanged (1 / 16 t), hot-path instructions identical; e2e (44 cases) 0.988x = LTO placement (all `quad/dsg/` 0.964–0.977: row loop `endbr64` / 16 B, op-cache misses ×1.7 → WP-100), interplin/dsg b1 d2 L16 1.031x; **`MEM−`** interplin/dsg b1 d2 L16 22.9 → 18.5 MiB, geomean 0.998; src −51 lines; refcheck = known WARN | [WP-99](summaries/WP-99-sg-nodes-cleanup.md) |
| – | WP-93 | `TensorGrid` on line handles (owner-placed, agreed API change, WP-90 design Q3): per dimension a `NodeLine` handle + boundary choice (cached pointer / count); constructors `TensorGrid()` / `TensorGrid(lines, includeBoundary)`, raw-node constructors removed; node API = the view's (`getNodesPerDim()` by value, `getLines()`, `includesBoundaryInDim`); `TensorGridView` + cold `const SGNodesHandler*` (32 → 40 B), `toTensorGrid()` shares the lines (no node copy, outlives grid and storage); grid-point iterators on a per-dimension pointer array; SWIG follows; fallback (32 B view) not needed | accepted (11-30, 875f5cb81) | architecture: bitwise unchanged (1 / 16 t); e2e (30 cases) 18.888 → 18.867 s (1.001x, all noise); memory geomean 1.005 (0 flags); `TensorGrid` copy d × 28 B instead of 8 Σ nᵢ B (sg d2 L20 largest TG ≈ 16 MiB → 56 B); micro `tg/iterate_mutable` 1.042x; `micro/dsg/row_loop` b0 0.85–0.96 = LTO placement (body byte-identical, +0x3c0; → WP-100); refcheck = known WARN | [WP-93](summaries/WP-93-tensor-grid-line-handles.md) |
| – | WP-101 | Refresh of the WP-62 plan (owner-placed; notes only, no deletions): 20 dated notes + header block in `results/WP-62/plan.md` against 875f5cb81; prototypes no longer build (WP-88 names, `getQuadRule(n)`) | accepted (11-30, 0470d14ce) | documentation: +417 / −0 lines; no recommendation flips; D4 (`NodeTable` argument gone) / D7 (A1 simpler; CC growth offset semantics) rationale changed, D3 / D8 sub-points; WP-63 … 72 table + prerequisites (WP-85 → 65, WP-94 → 67, WP-84 offsets ≥ 2, hygiene O, WP-100) | [WP-101](summaries/WP-101-wp62-plan-refresh.md) |
| – | WP-102 | Dimension-adaptive refinement: decisions with the owner + consolidated plan (owner-placed; interactive): D1–D9, WP-101 sub-decisions, naming, scope, prerequisites, order | accepted (12-01, e18157919) | design: decision record `results/WP-102/decisions.md` + plan `results/WP-102/plan.md` (engine + indicator, no value store, start from any grid, `DimAdaptRef`); R0–R8 → WP-103 … 111; WP-84 / 85 prerequisites | [WP-102](summaries/WP-102-refinement-decisions.md) |
| – | WP-64 … 68, 71 | Dimension-adaptive CT A2–A6 (core, quad driver, non-nested / vector, interp, Python) and C1 (operators on stored values) from WP-62's split | dropped (12-01, WP-102): A2–A6 superseded by WP-105 … 110; C1 obsolete (no value store); non-nested part of A4 obsolete. WP-69 / 70 / 72 (lazy, buffering, resume): future, unplanned (PLAN.md) | – | [WP-102](summaries/WP-102-refinement-decisions.md) |
| – | WP-96 | Investigation: `quad/sg/cc-uq/b0/d2/L20` operator +3–4 % since WP-92 + interplin/dsg b1 d2 +0.9 MiB | dropped (12-01): merged into WP-100 (owner; same placement mechanism likely) | – | – |
| – | WP-100 | Stable code placement of hot loops under LTO (DSG row loop `endbr64` / 16 B; options: `[[gnu::used]]`, `nocf_check`, asm `.p2align`, `-flto-partition=one` / `1to1`, `lto-partitions=8`, `-falign-loops=32`, `-fcf-protection=none`) + merged WP-96 | rejected (12-02, owner: findings kept, code unchanged) | measured, not adopted: `[[gnu::used]]` pin `quad/dsg/` 1.012–1.037x (cross-section 1.013x, −447 ms), bitwise, robust vs. the WP-99 flip, micro `row_loop` b0 d10 0.729 (bimodal); memory geomean 1.006 (0 flags); WP-96: cc-uq d2 L20 = 16-t idle time, +0.9 MiB = malloc arenas | [WP-100](summaries/WP-100-lto-code-placement.md) |
| – | WP-84 | Quadrature rules for inner-only nodes (levels below an offset ≥ 2): equi → composite Simpson (odd n) / trapezoidal (even n) with end panels extended to the boundary (owner 12-02: composite counterpart, open Newton–Cotes unstable), CC → Fejér's second rule (`FejerSecondQuadRule`, from CC of n + 2 nodes); owner review: CC / Fejér weights → `tools::quadrature`, FFT → `tools::fourier` | accepted (12-04, fda7bfde9; functional, agreed 11-22) | functional: judged 1.000x, `expensive/` 1.000x, memory 1.000 (0 flags); b0 / b1 bitwise (no judged case has b ≥ 2); cold CC inner rows 7–14x (n = 262143 150.6 s → 18.3 ms; O(p²) kissfft for Mersenne-prime lengths); closed `cc_weights/n33` 0.978 (+20 ns, placement); 48 golden lines re-pinned | [WP-84](summaries/WP-84-inner-only-quad-rules.md) |
| – | WP-85 | Exceptions inside the operators' OpenMP regions: generic capture-and-rethrow (internal `tools::parallel::ParallelExceptionCapture`: `run` per TG / row / chunk, `construct` for per-thread scratch, `rethrowIfFailed` after the region) in all six operators (scalar + vector) and `QuadWeightTable::computeAllRows`; nothing partial cached; CLAUDE.md §6 gotcha (owner) | accepted (12-04, 862b364e9; robustness, agreed 11-22) | robustness: `std::terminate` → the first exception rethrown (user `evaluate`, user node families, `bad_alloc`); bitwise unchanged (1 / 16 t); judged 1.010x (DSG row-loop placement), `interp/sg/cc` 0.980–0.987 (`sumOverRows` placement), `expensive/` 1.001x; memory geomean 1.005 (1 `MEM+` interplin/dsg b1 d2 L16 1.039, 1 `MEM−` quad/dsg cc-uq d7 L10 0.959; arena noise); helper 16.3 ns / item, tiny SG calls +30–40 ns | [WP-85](summaries/WP-85-omp-exception-rethrow.md) |
| – | WP-113 | Bug (from WP-85): complete-SG generation (`populateMIVec`) inside a caller's OpenMP parallel region mapped partitions to thread IDs → silently wrong MI set; worksharing loop over the partitions + audit of all `#pragma omp` (no other live site); stale `multiindex_vector_component_wise_max.tpp` removed; CLAUDE.md §6 gotcha | accepted (12-04, 6390d5ca9; bug fix, owner-placed) | correctness: `CompleteSGGenInstr(12, 6)` in a region now bitwise = outside (before wrong); `perf_reference` bitwise (1 / 16 t); judged 1.002x, `expensive/` 1.000x, memory geomean 1.004 (0 flags); new team-size test suite (2 / 4 cases failed on the old code) | [WP-113](summaries/WP-113-nested-parallel-generation.md) |
| – | WP-103 | Refinement R0: architecture study (owner-placed; design, prototypes in `results/WP-103/proto/`): in-place vs. new grid per call, first grid type, API form, engine-state placement, engine / indicator interface | accepted (12-05, f71df85b4; design, owner's checkpoint 12-05) | design: 1b member `SparseGrid::refine(DimAdaptRefIndicator&, criteria)` + protected `assignTensorGrids` (per-call replacement, strong guarantee); `SparseGrid` first; state reconstructed per call; name `DimAdaptRefIndicator`; grid from (MIs, incremental coefficients) 0.18 / 1.7 / 4.4 ms vs. rebuild 6.2 / 195 / 727 ms at d = 10 / 50 / 100 (1 t); memory n/a | [WP-103](summaries/WP-103-refinement-architecture.md) |
| – | WP-104 | Refinement R1: grid-type structure — protected virtual `assignTensorGrids(mis)` per grid type (owner re-scoped in-session, replaces WP-103 §4.1), protected `(SGCoreAttributes, NodeStorage&)` constructors, base `setTensorGrids` (clears the cross-call cache) + unchanged `computeMetaValues`; simple code over exception guarantees (owner); CLAUDE.md §6 rule + double-assignment pitfall | accepted (12-05, f4f749d20; preparatory, owner-placed) | neutral: judged 1.001x (26 cases), micro `gen/` 1.003x, memory geomean 1.001 (0 flags; +8 B vptr per grid); 145 / 146 reference cases bitwise, `quad/dsg/cc/b0/d2/L10/uq-unit` 1 ulp (LTO codegen in the untouched CC-weight FFT); 9 new test cases | [WP-104](summaries/WP-104-assign-tensor-grids.md) |
| – | WP-116 | Tensor-grid ordering: exploration + decisions with the owner (inventory of every use of the order, permuted-storage prototype, A/B of tail orders) | accepted (12-05, cba829ef4; design, owner-placed) | design: canonical largest-first storage order sorted by the grid on every assignment (≥ total/4096 points first by count, sum-lex tail; prototype `exfs` 0.993–1.003 on 22 cases, −8 B/TG) → **WP-117**; compensated operators bitwise under 5 permutations (1700+ results); DSG `interpolate` compensation → WP-09 | [WP-116](summaries/WP-116-tg-ordering.md) |
| – | WP-117 | Canonical largest-first TG storage order (from WP-116): sorted in `setTensorGrids` on every assignment (≥ total/4096 points by count, sum-lex tail; parallel sortedness check, LSD radix + in-place cycle walk); processing index / size classes / `tgsBySize_` / `partitionForExtensiveSG` dropped; `operator==` as sequence comparison (O(nTG·d)); order-contract docs | accepted (12-08, a1b4b3138; owner-placed; agreed visible order change) | operators neutral: suite 0.999x, `expensive/` 0.999x, DSG b1 d20 / d15 1.003x; memory −8 B/TG (DSG d20 L6 −1.8 MB heap), 1 MEM− (`quad/dsg/equi-exp/b1/d15/L7` 0.955), geomean 1.008, 0 MEM+; generation micro DSG d20 L6 0.80x (1 t) / 0.91x (16 t), MIVec DSG d20 e2e gen 3.24 → 3.80 ms, small grids +10…120 µs, shuffled assignment DSG d20 L6 5.6 → 38.4 ms; refcheck WARN as predicted (`interp/dsg/equi/b0/d1/L6` ×1.45, `d2/L5` ×1.27); net +24 library lines, 5 files removed | [WP-117](summaries/WP-117-canonical-tg-order.md) |
| – | WP-105 | Refinement R2: engine core `tools::dim_adapt_ref::refine` (state rebuilt per call: closure + "maximal = active" in one hash pass; Gerstner–Griebel + bulk marking, admissibility, all-or-nothing candidate insertion, own node slots with headroom, O(nnz) point counts) on `misc::dim_adapt_ref` sparse keys + Zobrist hash (`MIKeyIndex`, `MISet` incremental coefficients, `MIRecordMap<T>`); public `SparseGrid::refine(DimAdaptRefIndicator&, criteria)` → `DimAdaptRefStatistics`, `DimAdaptRefIndicator` / `Context` / `Batch` / `StopReason`, batch helper + gate 2048 points; owner 12-08: budgets win over `minTensorGrids`, `maxTensorGrids` per call, tolerance (i) only | accepted (12-09, 381e0c597; feature, owner-placed; **owner: internals need simplification → WP-118 / 119**) | feature: judged code bitwise (0 / 146 reference lines differ), e2e quad/sg + mivec 1.001x, micro `gen/` 1.001x, memory geomean 0.993 (0 flags); bookkeeping 1.57 / 2.01 / 2.09 µs per MI at d = 10 / 50 / 100 (WP-103 prototype 1.30 / 2.13 / 3.68); reconstruction 1.3 / 3.9 / 6.2 ms (1.5 / 5.5 / 7.7x faster than WP-103); canonical sort 3 / 10 / 12–16 % of a refine call; ≈ 2 600 library + 1 200 test lines | [WP-105](summaries/WP-105-refinement-engine-core.md) |
| – | WP-118 | Downwards-closure type + simplification review of the refinement internals: exploration + owner checkpoint (inventory of 14 closure / lookup / coefficient structures, dense-key prototype engine, simplification list S1–S10, Opticom requirements, migration order) | accepted (12-09, 38f4bbb0d; design, owner-placed) | design: `MIDownwardsClosure` + coefficient subclass with strategies (virtual insert), grids store it (V1), destroy-only grid on exceptions in an in-place refine (D4) → WP-119 … 122; prototype engine 1.02–1.26x (d = 2 … 100, tuned allocator), refine adding nothing d100 32 → 10 ms (default), batch CT coefficients 1.7–4.7x vs. `computeCTCoeffs` (1 t); WP-119 ≈ −600 net lines | [WP-118](summaries/WP-118-closure-type-exploration.md) |
| – | WP-119 | Closure types + refinement engine on them (from WP-118): `MIDownwardsClosure` (dense levels, hash index, neighbours, per-dim max, maximal meta-value, one virtual insert primitive), `CTCoeffMIClosure` + `CTCoeffStrategy` / `RegularCTCoeffStrategy` in `multiindices/`, `misc::MIHashIndex`, `tools::numerics::saturating*`; engine S1–S9 on dense keys (sparse keys / `MISet` / `MIKeyIndex` / state reconstruction / point counter removed) | accepted (12-09, ac20f488b; refactoring, owner-placed) | engine 1.098 / 1.084 / 1.108x tuned (d10 / 50 / 100; default 1.18 / 1.17 / 1.63x), refine 1.06–1.07x tuned; refine adding nothing 0.91 / 0.75 / 0.70x tuned (per-call closure build → WP-120); insert 469 / 557 / 820 ns per MI (was 315 / 229 / 271); refine results bitwise; e2e 0.999x, memory 0.999 (0 flags); code lines 1 423 → 1 449 (−600 expected) | [WP-119](summaries/WP-119-closure-types-engine.md) |
| – | WP-120 | Grids store the closure (from WP-118): `SparseGridBase` stores a `CTCoeffMIClosure` (layout A: c ≠ 0 first, then c = 0, each part canonical; both grid types), `TGSelection {NonZeroCoeff, All}` on the accessors (default per grid type), `getLevels()` → `getTensorGridMIs()` (`LvlMIVecView`; Python copy), lazy thread-safe closure index + `permute`, generation through the strategy (`SGGenInstr::genCTCoeffMIClosure()`; MIVec: parallel batch d-sweep replaces `computeCTCoeffs`), in-place `SparseGrid::refine` (`RefinementResult` removed; D4 destroy-only on indicator / node exceptions) | accepted (12-10, b460559e9; refactoring / API, owner-placed) | realistic refine calls (`refine_steps10`) 1.30 / 1.45 / 1.57x default (1.30 / 1.32 / 1.38x tuned, d10 / 50 / 100), refine adding nothing 1.86–2.89x; MIVec generation 1.42–2.50x; suite 36.328 → 35.941 s (**1.011x**, DSG quad +1.2–4 %), `expensive/` 1.000x; memory 1.002 (3 MEM+ ≤ +5.5 %, 4 MEM− ≤ −12.3 %); complete-grid generation 0.92–0.95x (micro → WP-121); mivec/sg b1 d15 / d20 0.19 / 0.09x = OpenBLAS busy-wait window (neutral with `OPENBLAS_NUM_THREADS=1` → WP-123); SG results bitwise, DSG with c = 0 MIs round-off (agreed order) | [WP-120](summaries/WP-120-grids-store-closure.md) |
| – | WP-31 | MI-set: O(n·d) `isMIVecDownwardsClosed` (from WP-03) | dropped (12-09, master): merged into WP-121 (MI-utility cleanup around the closure type covers it) | – | – |
| – | WP-124 | Pre-cleanup (owner point 1): generation builds the closure — one virtual `SGGenInstr::genCTCoeffMIClosure()` (`genFull / ReducedMIVec[WithCoeffs]`, `internalGenMIVecWithCoeffs`, pair typemap removed), complete closed forms (`genCompleteSGMIs` / `genCompleteSGCoeffs`) taken over only for the exact `RegularCTCoeffStrategy`, coefficient strategy in `SGCoreAttributes` (+ `CTCoeffStrategy::cloneWithoutState()`; C++ only), closure ctors `(nDim)` / `(LvlMIVec, bool assumeDownwardsClosed = false)` (`CTCoeffMIClosure` 5 → 3 ctors, `tensorGrids(nonZeroOnly)` removed), instruction headers banner / `#pragma once` / docs, Python `getCoefficients([selection])` forwarder (owner: kept, note for R4) | accepted (12-11, 7b8be9c95; refactoring, owner-placed) | results bitwise (1 / 16 t); suite 35.943 → 35.928 s (1.000x), `expensive/` 1.000x; memory 1.002 (0 flags); generation micro ±1.5 %; `ct_coeffs_batch` d50 / d100 0.98x (lvalue closing ctor copies; no judged user); src +291 −398 lines | [WP-124](summaries/WP-124-pre-cleanup.md) |
| – | WP-125 | Pre-cleanup 2 (owner point 2): one protected virtual `SparseGridBase::updateClosureDependentData()` replaces `assignTensorGrids` / `setTensorGrids` / `tensorGridsUpdated`; `SGNodesHandler` → `SGNodeHandler` with `update(attributes, maxLvls)`; `CTCoeffMIClosure` owns the coefficients (once flag for lazy strategies, `nNonZeroPrefix()`, `operator[]` → pair, `mi(idx)`; strategy = `compute` / `inserted` / `memoryBytes` / `clone`); `DimAdaptRefEngine` finished (wrapper removed, ctor validation bug fixed); owner's `addTensorGrids` per batch rejected after the cost estimate | accepted (12-11, 6ad876c88; refactoring, owner-placed) | results bitwise (1 / 16 t); suite 35.859 → 35.860 s (1.000x), `expensive/` 1.000x; memory 1.003 (0 flags); `refine_steps10` tuned 0.998 / 1.009 / 1.016x (d10 / 50 / 100); single `refine` / `engine` tuned 0.97–0.98x (+≈ 100 instructions per insert → WP-122); empty refine 1.03–1.09x | [WP-125](summaries/WP-125-pre-cleanup-2.md) |
| – | WP-121 | Code-base cleanup around the closure (from WP-118): `computeCTCoeffs` / `Naive` / `Single` + `tools/combitech_coefficients/` deleted (regular strategy only; brute-force test oracle), `MIVecLookup` + functors / `MIVec::lookup()` → header-only `misc::MIVecNeighbourIndex` (closedness d backward lookups per MI, absorbs WP-31; Pareto maxima d forward lookups), `canonicalOrder` → per-part `largestFirstOrder` + stable c ≠ 0 / c = 0 partition, `genCompleteSGMIs` emits c ≠ 0 first (complete grids need no sort), `MIVecSGGenInstr` owns an `MIDownwardsClosure` (`explicit` ctors, set-equality `==`, Python keep-alive removed), renames `getMI` / `getCoefficients` / `getCoefficient`, `permuteRows(span)`, shared trie depth grouping, dead code (node-lookup builder, `PairHash`, stale files); test suite debug 264.7 → 176.5 s, normal 83.3 → 47.6 s | accepted (12-12, 94aae41d2; refactoring, owner-placed; MI-vector cost: owner option (c), accept for now) | src −1 719 lines net; results bitwise (1 / 16 t); suite 35.906 → 36.308 s (0.989x; untouched DSG quadrature operator 0.96–0.98x = placement, equal instruction count), `expensive/` 1.000x; memory 0.997 (0 MEM+, 7 MEM− ≤ −9 %); complete-grid generation micro 1.04–1.12x, e2e 1.12–1.66x; MI-vector setup + generation +0.1–2.2 ms (`mivec/sg/cc-exp/b1/d20/S7` 0.924x); `refine_steps10` 0.937 / 0.966 / 0.992x (d10 / 50 / 100; sort after every step → WP-122) | [WP-121](summaries/WP-121-closure-codebase-cleanup.md) |
| – | WP-126 | Pre-cleanup 3 (owner point 3): `MIVec` / `MIVecView` = lists (only read-only `isDownwardsClosed`; `downwardsClosure`, `componentWiseMax`, `paretoMaxima`, `moveMI`, cache machinery removed; Python option (i)), `MIDownwardsClosure` = the set type (`sameSet`, level sums `getLvlSum(s)`, `levels()` → `getMIs()`, maxima + level sums in one pass), one neighbour lookup `misc::findNeighbourRow` (`MIVecNeighbourIndex` deleted), multi-array `tools::permuteRows`, `sortTensorGrids` → `sortLargestFirst`, dead files (closedness / colex generator, `paretoMaxima.hpp`, component-wise max, bounding box, domination, `multiindex_hash.hpp`) deleted; protected-file patches applied by the owner | accepted (12-12, d5c75b9a5; refactoring, owner-placed) | src −991 lines net; results bitwise (1 / 16 t, `perf_reference` diff 0 lines); suite 36.407 → 36.393 s (1.000x), `expensive/` 1.000x, OpenBLAS = 1 subset 1.000x; memory 1.007 (2 MEM+ ≈ +0.6 MiB: `mivec/sg/cc-exp/b1/d5`, `quad/sg/equi-exp/b1/d15/L6`; level sums 4 B / MI); complete-grid generation micro 1.15–1.22x (d15 / d20, 1 t), 1.09–1.13x (16 t); `dsg_assign_shuffled` 0.95–0.96x tuned; `complete_closure/d6/L12` 0.94x (+21 µs); refinement 0.975–1.015x tuned | [WP-126](summaries/WP-126-pre-cleanup-3.md) |
| – | WP-122 | Final refinement cleanup before R3 / R4 (from WP-118): `DimAdaptRefContext` = plain struct (fields `coreAttributes`, `closure`, `nodes`, `active` / `nGP` spans; tensor-grid getters; forwarders + `.cpp` removed), `reconstructionSeconds` → `preparationSeconds`, engine `(coreAttributes, closure, nodeHandler, indicator, criteria)` without `SparseGridBase` dependency (SG refine hands its node handler over → nodes once per call), active = `getMaximalFlags()`, doc / TODO fixes, micro `reconstruct` → `refine_adds_nothing`, CLAUDE.md draft for R4; v6 (grid keeps point counts) dropped by the owner (v8) | accepted (12-13, 5ed9fbc80; refactoring, owner-placed) | src −78 lines net; results bitwise (1 / 16 t, `perf_reference` 0 of 146 differ, refinement digest identical); e2e `^(quad/sg\|mivec)/` 9.127 → 9.057 s (1.008x, noise), memory 1.006 (0 flags); refinement micro 0.98–1.04x; generation micro neutral; v6 would give refine 1.07–1.10x for DSG generation 16 t 0.76–0.81x + 4 MEM+ | [WP-122](summaries/WP-122-refinement-final-cleanup.md) |
| – | WP-106 | Refinement R3 (from WP-102): built-in indicators `DimAdaptRefQuadGainIndicator` (error contribution |Δ_ℓ Q|·|Ω|, Q per MI kept across calls, compensated Gray-code walk over the backward box, SG `weighted_sum` kernel with own weights, `getIntegral()`), `DimAdaptRefTGPointCountIndicator` (1/nGP), `DimAdaptRefNewPointsIndicator` (1/new points, generic bitwise count = cache misses for every family / growth / offset), `DimAdaptRefCompositeProductIndicator` (product of ranking values, forwards the first's error contributions); owner in-session: every indicator ranks the better MI higher (option A), names with suffix `Indicator` (provisional), generic exact new-point count; example `gauss_func_dimension_adaptive_quadrature.cpp`, benchmark `perf_dimension_adaptive_refinement.cpp`, 10 new tests | accepted (12-13, 2e09b7c97; feature, owner-placed) | judged code bitwise (`perf_reference` 0 of 146 differ, 1 / 16 t); e2e `^quad/sg/` 8.036 → 8.035 s (1.000x), memory 1.006 (0 flags); refinement micro ±3.5 % (placement); feature: cached 33–57 % of plain evaluations, 0 cache duplicates from a root start, gauss d100 ε 1e-3 2 865 evaluations / 6 ms vs. 20.8 M / 0.34 s (complete CT); batch gate 2048 vs. 1: 1.1–1.33x (cheap / 1 µs), 3.3–5.5x (100 µs) → WP-128 | [WP-106](summaries/WP-106-quadrature-indicators.md) |
| – | WP-107 | Refinement R4 = first usable release (from WP-102): Python bindings (`MIClosure.i`: `MIDownwardsClosure` / `CTCoeffMIClosure` with copies instead of views, checked indices, `RegularCTCoeffStrategy` (`%shared_ptr`, concrete-class `out` typemap), `genCTCoeffMIClosure`, `MIVecSGGenInstr(closure)`, grids `getCTCoeffMIClosure()` copy; `DimensionAdaptiveRefinement.i`: criteria, stop reason, statistics, the four built-ins with keep-alive, indicator registry so `refine` re-raises the Python exception); owner in-session D1 context / batch out of the umbrella header, D2 bind the strategy, D3 `MIView` stays (rule in module reference), D4 a raising Python callable throws (operators stop at the failure), D5 CLAUDE.md §2 / §6 / §7 updated; `DimAdaptRefContext::nodes` → `nodeHandler` (owner approved in-session); `getCoefficients` → `std::vector<int>` (GIL helper removed); Python example `gauss_func_dimension_adaptive_quadrature.py`; `python-bindings.md`, module reference | accepted (12-13, da2a4a678; feature, owner-placed) | judged C++ bitwise (`perf_reference` 0 of 146 differ, 1 / 16 t); e2e `^(quad/sg\|mivec)/` 9.118 → 9.124 s (0.999x), memory 1.010 (1 MEM+ = library floor 10.2 → 10.4 MiB); refinement micro within noise; Python == C++ bitwise (9 refinement records, 1 / 16 t), valgrind 0 errors; Python refine d8 plain 1.9 vs. 18.3 µs / call (1 vs. 16 t, 9.6x), cached 4.1x | [WP-107](summaries/WP-107-python-and-docs.md) |
| – | WP-108 | Refinement R5 (from WP-102): vector-valued f in `DimAdaptRefQuadGainIndicator(const VectorSourceFunc&)` (m error contributions = abs(Δ_ℓ Q_k) · vol(Ω), one Gray-code walk for m compensated sums), `setOutputNorm` (ranking; default max), `getIntegral()` → `DataVector` (also scalar; owner D2), `VectorNorm` (`type_defs.hpp`) + built-ins `maxNorm` / `sumNorm` / `euclideanNorm` / `weightedMaxNorm` in `functions/norms/` (owner D9: general concept; D10: absolute values), `DimAdaptRefCriteria::outputNorm` (tolerance on ‖η‖, was per output), statistics `errorEstimateNorm` / `rootErrorNorm`, `MIRecordMap` record width; Python: overloaded gain constructor, opaque `VectorNorm` proxy (`Norms.i`); examples `vector_func_dimension_adaptive_quadrature.{cpp,py}`; +48 vector cases in `perf_dimension_adaptive_refinement`; CLAUDE.md §2 / §6 / §7 (owner request) | accepted (12-14, 0b21dfceb; feature, owner-placed; owner D8: scalar loss acceptable) | scalar results bitwise (`perf_reference` 0 of 146, refinement digest 260 lines, 1 / 16 t); scalar dar pipelines 16 t 0.991x (0.998x passive wait; refine d100 +1.2 % instructions); e2e `^(quad/sg\|mivec)/` 9.149 → 9.133 s (1.002x), memory 0.999 (0 flags); feature: one vector run vs. m scalar runs 2.3–3.7x (m = 4), 3.5–11x (m = 16) | [WP-108](summaries/WP-108-vector-refinement.md) |
| – | WP-95 | Benchmarks after the refinement (owner-placed; in-session D1–D9, `results/WP-95/decisions.md`): 12 judged cases in `refine/` (cheap: gauss d100 steps / one call / bnone, osc d50, cont d2 / d5 deep levels) and `refine/ expensive` (c1us / c100us, cached, vector m4); 9 reference cases (146 → 155); per-run `NodeStorage` reset via `Suite::setBeforePipelineRun` (outside the timed region); `PipelineRun::record` (metrics `refine` + `indicator` / `engine` / `update`); Genz `gauss` / `osc` / `cont` + vector gauss in `perf_problems.hpp`; `perf.py` groups, `ab` defaults, `OMP_WAIT_POLICY` line; noise entries 63 → 75; protected patches applied by the owner | accepted (12-14, 7277f0da4; exploration + implementation, benchmark) | coverage: new groups `refine/` 1.09 s + `refine/ expensive` 1.65 s per pass, 8-round A/A all within noise, 1 / 16 t bitwise; library byte-identical; old cases A/A 0.998x (`cc-uq` 0.988–0.991 = binary placement, hybrid: reset alone 1.000–1.003), `expensive/` 0.999x, memory 1.006 (0 flags); generation +10 µs median (reset); full e2e A/B 19.5 min | [WP-95](summaries/WP-95-refinement-benchmarks.md) |
| – | WP-127 | Refinement steps: incremental re-sort — `CTCoeffMIClosure` remembers its sum-lex ranges (`sumLexRanges_`; kept through insertions, reset by `permute`, copied); `sortLargestFirst(span<const size_t>)`: in-order check, else one index order of the whole set (stable c ≠ 0 / c = 0 partition as indices; per part `tools::sparse_grid::largestFirstOrder`: kept ranges keep their order, the rest checked / LSD-radix-sorted, `std::inplace_merge`, heads stable-sorted by size), one `permute`; `partitionByCoefficient` / `sumLexOrder` / `placeHeadsFirst` / `sortHeads` gone, `isTailSumLex` → generic `isSumLex`; new micro `assign_grown`; owner 12-15: WP-121 option (b) kept (as the index order), (a) skipped, index list instead of sub-views | accepted (12-15, 55b52accf; optimization, owner-placed) | `refine/` 1.094 → 1.020 s (1.072x; 8 rounds 1.088x, passive 1.079x), grid `update` 1.58–1.83x, step-wise d100 195 → 172 ms, bnone d100 300 → 261 ms; micro `refine_steps10` d10 / d50 / d100 1.06 / 1.30 / 1.30x, `assign_grown` 1.38–1.93x; MI-vector generation 1.06–1.18x; suite 1.001x, `expensive/` 1.000x, `refine/ expensive` 1.010x; memory 0.999 (1 MEM−: `refine/…/bnone/d100` 55.8 → 46.5 MiB); costs: generation micro `sg/equi/b1/d10/L7` 0.96x (+60 µs), `b0/d5/L10` 0.97–0.98x, `dsg_assign_shuffled` d15 / d20 0.91–0.96x; order and results bitwise (`perf_reference` 0 lines, 1 / 16 t); src +134 (≈ half docs) | [WP-127](summaries/WP-127-merge-resort.md) |
| – | WP-44 | DSG row loop: placement pin (`[[gnu::used]]` on `forEachGPWithGlobalWeight`, WP-100's finding; `@note`) + single-pass `compRowWeights` defined `inline` in the header (empty projected sub-trie → `std::fill_n`) (from WP-04 / WP-100 / RP-7; revived 12-15) | accepted (12-16, 5159411b1; optimization) | **`quad/dsg` 18.136 → 17.008 s (1.066x, 9 / 9 faster: b0 d5 / d7 1.10x, d10 1.058–1.077x, b1 d15 / d20 1.054 / 1.037x)**; pin −0.49 s, row weights −0.70 s; suite −1.14 s attributable (36.52 → 35.22 s incl. `mivec` spikes, 1.037x); `interp/dsg` cc d2 / d3 1.03x; `expensive/` 1.000x, `refine/` 0.999x; micro `row_loop` b0 1.25–1.40x; instructions −2.9 %, store-forwarding failures 827 → 102 M; bitwise (`perf_reference` 0 lines); memory 0.999 (0 flags); +39 / −16 lines | [WP-44](summaries/WP-44-dsg-row-loop-pin.md) |
| – | WP-131 | Application example for the paper on the module rework: candidate search (exploration, concurrent to WP-128; literature / web only, feasibility by reasoning): 16 candidates in classes A (parametric / UQ) / B (classical CT of PDE solutions: not expressible with the pointwise `SourceFunc`) / C, shortlist S1 cookies problem (UM-Bridge FEniCS, d 8, published CC table), S2 KL random-diffusion PDE, S3 H₂–O₂ ignition (Cantera), S4 Feynman–Kac path integral (GG 2003, d 32), S5 preCICE elastic tube; + L2-Sea d 16 viable with the server budget; owner answers in `results/WP-131/decisions.md` | accepted (2026-12-17; b9e1a3dd0) | proposal S1 + S4; choice deferred until the practical tests (WP-132 / 133) | [131](summaries/WP-131-application-example-candidates.md) |
| – | WP-128 | Review of all parallelism thresholds (exploration + implementation, in-session decisions D1–D7; absorbs WP-114): refinement batch gate and DSG `interpolate` gate dropped, `MIN_TG` / `MIN_MIS` / `DWC` / `MIN_NODES` gates 10000 / 1000 / 10000 / 16384 → 1000 / 256 / 256 / 4096, `populateMIVec` team-shrink fix (full team + capture), DSG `interpolateLinear` gate kept; WP-86 / WP-97 closed | accepted (2026-12-17; 828bfe357) | `refine/ expensive` 2.03x (1.635 → 0.803 s), `refine/` 1.026x, suite / `expensive/` 1.001x, bitwise; memory 0.989 (16 MEM−, 2 MEM+ ≤ +0.7 MiB); src −79 lines | [128](summaries/WP-128-parallelism-thresholds.md) |
| – | WP-114 | Complete-SG generation: parallel MI population threshold (from WP-113) | dropped (2026-12-13: merged into WP-128; done there, D2) | – | – |
| – | WP-86, 97 | SG interpolations: per-call overhead of tiny grids (from WP-48); small-grid generation: node gate + domain lines (from WP-92) | dropped (owner 2026-12-16, WP-128 D7: closed; WP-97's gate part done by WP-128 D4b) | – | – |
| – | WP-109 | Refinement R6 (from WP-102): `DeltasSparseGrid::refine` (engine on a call-local regular `SGNodeHandler`; DSG semantics = SG: same set, bitwise statistics; cache cleared), `SparseGridBase::refine` pure virtual with SG / DSG overrides (owner D1–D4, `results/WP-109/decisions.md`), Python on both; + merged WP-115: `CTCoeffTrie` from the lexicographic order (LSD radix, mixed-radix digits) + first differences, one allocation; 3 protected `refine/dsg` e2e + reference cases | accepted (2026-12-18; 7f51fd3eb; feature + merged optimization part) | DSG index build refined d10 / d50 / d100 2.97 / 5.59 / 5.13x (d100 96.8 → 18.8 ms), complete b1 d20 L6 2.97x; `quad/dsg/equi-exp/b1` d15 / d20 1.022 / 1.036x; suite part 1.004x, `refine/` 1.005x, `refine/ expensive` 1.006x; bitwise; memory 0.973 (6 MEM−: b1 d20 81.2 → 52.5 MiB, d15 50.7 → 34.3; 0 MEM+); src +253 / −143 | [109](summaries/WP-109-dsg-refine.md) |
| – | WP-94 | `InterpolationMethod` on spans (from WP-90; owner option (a) + in-session extension): every vector / pointer parameter of `interpolate` (both), `basisValues`, `hasTrivialResult` / `hasTrivialBasisValues` is a `std::span`; SG `fillBasisValues` passes the storage line (scratch `nodes1D` gone); `DSGGlobalInterpIndex` holds `NodeLine` handles + spans (hygiene D5 done); unused `ScalarValues` / `VectorValues::interpolate` removed; banners of `tools/.../barycentric_formula` | accepted (2026-12-18; 14519d76d; refactoring / clean-up) | suite (`^(expensive/)?interp/`) 1.010x (`interp/sg/cc/b0/d5/L6` 1.014x), `expensive/` 1.000x; bitwise; SG basis-value fill cc 1.09–1.47x, DSG index build 1.06–1.13x; copy share of `interp/sg` 0.005–0.1 % (d2 L4 0.9 %); memory 1.000 (1 MEM−: sg cc d2 L12 15.0 → 14.4 MiB), kept DSG index −3.5 … −19 %; micro `opt_cc/n9` scalar `interpolate` 0.984 (no operator path) | [94](summaries/WP-94-basis-values-spans.md) |
| – | WP-115 | Parallel construction of `misc::DSGQuadIndex` (from WP-103) | dropped (owner 2026-12-15: merged into WP-109; done there serially, 5.1x at d100) | see WP-109 | – |
| – | WP-136 | `SharedCache`: general once-per-key cache template extracted from `NodeStorage` + `clearGlobalCaches()` + rename `NodeStorage` → `NodeCache` | accepted (12-19, 008322cbf; refactoring) | bitwise at 1 / 16 t; suite 35.320 → 35.318 s (1.000x), `expensive/` 1.000x, `refine/` 0.986x (d100 allocator state, not the code), `refine/ expensive` 1.000x, generation median 1.027x; `lookup_hit` 3.1–3.7x, `lookup_hit_concurrent/d20L6` 0.917x (no library path); memory 1.006 (4 `MEM+` `refine/sg` d100 +5–21 %, allocator state); breaks the C++ / Python names (agreed) | [WP-136](summaries/WP-136-shared-cache.md) |
| – | WP-07 | Generic barycentric formula: global weight cache (`BarycentricWeightCache`, a `SharedCache` instance; `getGlobalBarycentricWeightCache()`, C++ only), hidden in `BarycentricFormula`; `NodeFamily::getInterpolationMethod(n, includeBoundary)` → `shared_ptr` replaces the one-argument version (owner; breaking for custom families); `misc::InterpMethodTable` fetched once per call / DSG index | accepted (12-20, 43671da60; optimization; polishing → WP-138) | basis-value fill equi 47.9x / cheb1 15.2x; calls equi d2 L7 SG 8.0x (1 t) / 22x (16 t), DSG 12.5x / 30x; e2e `interp/dsg/equi` d3 2.39x, `interp/sg/cheb1` d3 1.78x, `interp/sg/equi` d3 1.36x, sum −17.6 ms; suite 35.233 → 35.315 s (0.998x, +78 ms = one OpenBLAS-noisy mivec case), `expensive/` 1.000x, `refine/` 1.011x; bitwise; memory 0.998 (0 `MEM+`, 2 `MEM-`); costs: tiny grids +0.06–0.5 µs per call, cc d1 L0 at 16 t 4.3 → 7.2 µs (cause open); src ≈ +500 lines | [WP-07](summaries/WP-07-barycentric-weight-cache.md) |
| – | WP-138 | Node families, interpolation methods, quadrature rules + caches: re-design exploration → plan agreed with the owner | accepted (12-20, ce44ad9d9; exploration) | no library change; `results/WP-138/plan.md`: three stateless concepts + growth functions as plain objects, weights as argument, one weight table per grid, rough estimate −1000 lines, performance expected neutral (not shown yet); found: cc `interpolate` wrong on levels ≥ 2 without boundary nodes (up to 4.8e-4 on a cubic) → WP-139a |
| – | WP-139a | Bug fix: global interpolation with cc nodes on node sets without boundary nodes (generic cached weights instead of the closed form for sets with boundary) | accepted (12-20, 2cc8d103c; bug fix) | d1 error 2.2e-6 → 3e-15 (L4); `^interp/` 0.999x (14 / 14 noise), micro 1.000x / 0.998x, references bitwise, memory 1.001; interim cost for many inner nodes without boundary until 139b1: first call O(n²) (L12 85 ms, L14 1.35 s at 16 t), error L12 2.4e-10, L14 2.0e-8 | [WP-139a](summaries/WP-139a-cc-interpolation-without-boundary.md) |
| – | WP-63 | Count-based `isNested(n, m)` + index maps | dropped (12-20; absorbed by WP-139c) | – |
| – | WP-139b1 | Re-design part 1: `SharedObject` handle, `NodeSet`, stateless rules / methods with `genWeights(NodeSet, out)`, one `basisValues` kernel, closed-form weights for both Chebyshev families, `misc::NodeWeightTable` (SG / DSG quadrature + interpolation; new SG `interpolate` option, on); removed `InterpMethodTable`, `BarycentricWeightCache`, `InterpolationMethod::interpolate`, 7 getters | accepted (12-21, f5bde0f8b; refactoring) | src −856 / tests −417 lines; suite 35.247 → 35.340 s (0.997x), `expensive/` 1.000x, `refine/` 0.986x, `refine/ expensive` 0.993x; quadrature / multilinear / cc with boundary bitwise, equi / cheb1 interpolation last bits; cc bnone L14 first call 1.35 s → 1.0 ms, error 2.0e-8 → 1.6e-14; memory 1.002 (3 `MEM+`: refine d100 ×2 arena layout, dsg equi d3 L16 +1.4 MiB); accepted costs: tiny SG `interpolate` ≥ 2 t +1.4–2.5 µs (→ WP-141), option off on equi O(n²) per call | [WP-139b1](summaries/WP-139b1-shared-rules-methods-weight-table.md) |
| – | WP-60 | DSG quadrature: share 1D weight rows | dropped (12-21; absorbed by WP-139b1, rest < 0.02 s) | – |
| – | WP-140 | Protected reference cases: cc `interpolate` without boundary nodes, cheb1 quadrature, offsets b2 / b3 (equi + cc, SG + DSG) | accepted (12-22, 54811e015; refactoring / test coverage) | no library change; 158 → 178 cases, old records bitwise, tolerances unchanged; 4 new cases FAIL on ce44ad9d9 (bug of WP-139a), none of the old ones; checked against the textbook operators and an independent 60-digit CT (≤ 0.22 round-off units, equi interpolation ≤ 4.9); refcheck 175 OK / 3 known WARN | [WP-140](summaries/WP-140-reference-cases-offsets.md) |
| – | WP-139b2 | Re-design part 2: reference-case patch (part A), node families as owning values (`NodeFamily` = `SharedObject<NodeFamilyBase>`, pure virtual `operator==`), `rule` / `method` per call (`DimOverrides`, C++ only), refinement indicator on `misc::NodeWeightTable` (`extend`; `QuadWeightsPerLevel` removed), Python / examples / docs; incl. three owner review rounds | accepted (12-23, part A 65490c4ab, rest 6843b55a4; refactoring, agreed breaking API) | both custom-family cache bugs gone by construction; suite 35.264 → 35.276 s (1.000x), all groups 0.998–1.002x, memory 1.003 (0 `MEM+`; first round 1 `MEM-`: `refine/…/d100/…/s1/n1M/c1us` 31.3 → 29.7 MiB); reference 178 → 188 cases, all bitwise, 0 WARN; costs (micro): per-call weight table +2 allocations (+0.3–0.5 µs), d100 L0 generation 12.9 → 14.4 µs, 16 t on one shared d100 instruction 0.72x | [WP-139b2](summaries/WP-139b2-families-as-values.md) |
| – | WP-141 | SG `interpolate`: fewer allocations per call on tiny grids: `misc::WeightedSumScratch` keeps one list of `misc::IteratedDim` instead of five parallel lists | accepted (12-23, 748f6cb2e; optimization) | 4 allocations fewer per thread and call (2 t: 20 → 12); tiny default calls 1.05–1.22x at 2 / 16 t (cc d2 L1 16 t 6.39 → 5.33 µs), 1 t 1.02–1.07x; suite 13.226 → 13.196 s (1.002x; affected cases only), memory 0.998, 188 reference cases bitwise; accepted cost: tiny SG `quadrature` / option-off calls at 2–4 t partly slower (mutex sleeps → WP-142) | [WP-141](summaries/WP-141-interpolation-allocations.md) |
| – | WP-139c | Re-design part 3: reference-case patch (part A: even node counts), nestedness by node positions (`NodeFamilyBase::positionsInFinerSet`, default `genDeltaNodes`), `misc::DeltaNodeOrders`, growth functions as values (`GrowthFunction`, `DoublingGrowth`, `LinearGrowth`) instead of `Lvl2GPCntFunc`, Python / examples / docs (absorbs WP-63) | accepted (12-24, part A 2064fe69c, rest 4aebad9b6; feature + clean-up, agreed breaking API) | DSG works for every nested family × growth, errors name the levels; suite 35.305 → 35.253 s (1.001x), `expensive/` 1.000x, cached 1.000x, `refine/` 0.999x, `refine/ expensive` 1.004x (first version; final version re-measured on 8 DSG cases, 1.013x); `quad/dsg/equi-exp/b0/d3/L16` 1.12–1.14x; reference 188 → 195 cases, all bitwise; memory 1.000 (`MEM-`: that case 46.7 → 39.9 MiB; `MEM+`: `refine/sg/…/bnone/d100` 46.1 → 55.3, `refine/dsg/…/b1/d100` 46.6 → 48.8 MiB, glibc mmap threshold); costs (micro): 16 t on one shared d100 instruction 0.68x SG / 0.71x DSG, DSG generation equi d2 L20 1.36 → 1.80 ms, ≈ +1.5 µs per d100 grid | [WP-139c](summaries/WP-139c-nestedness-growth-functions.md) |
| – | WP-139d | Re-design part 4: simplification review of the complete module (list for the owner, then 13 items + 2 fixes in three groups): dead code, `SharedObject` without reference count for classes without data members, `CTCoeffStrategy` as a value (`ct_coeff_strategies/`), complete-grid generator rewritten, one backward-box walk, 5 instead of 12 generating functions in `NodeFamilyBase`, one SG quadrature kernel, `tools::parallel::forEachWithScratch`; `MI::toLinearIndex` fixed; wrong sizes throw | accepted (12-24, group 1 0dfaa77f3, group 2 e21a9896e, group 3 20d2bf33d; refactoring / clean-up, agreed breaking API) | `src` 35,401 → 32,419 lines (−2,982), tests +168; suite 35.210 → 35.285 s (0.998x), `expensive/` 1.000x, cached 1.001x, `refine/` 1.001x, `refine/ expensive` 1.004x; 195 reference cases bitwise; d100 generation 1.1–1.2x, 16 t on one shared d100 instruction 2.20x SG / 2.05x DSG (costs of 139b2 / 139c gone); memory 0.989 (3 `MEM-`: `refine/sg/cc-gauss/b1/d100/…/s1/n1M/c1us` 31.3 → 28.1, `refine/dsg/…/d100/…/then-quad-osc` 48.8 → 46.4, `interp/dsg/cc/b0/d2/L12/p64` 16.0 → 15.2 MiB; 0 `MEM+`); costs (micro, 16 t): `quad/operator/equi/b0/d2/L16` 0.982x, `quad/operator/cc/b2/d2/L16` 0.989x, `interp/dsg_fresh_index/equi/b0/d2/L1` 0.941x (+3 µs) | [WP-139d](summaries/WP-139d-simplification-review.md) |
| – | WP-110 | Refinement R7: `DimAdaptRefInterpGainIndicator(f[, points])` for `interpolate`: largest \|Δ_ℓ f\| over 64 built-in or the user's points, one weighted sum over tensor grid ℓ with 1D difference weights (no backward box); scalar / vector, SG / DSG, every node family, Python, 2 examples; 2 e2e + 2 reference cases (owner applied) | accepted (12-25, 33b250c00; feature) | max interpolation error (geomean, relative to quadrature gain × 1/new points; Genz d2–100): quadrature gain 0.74, interp gain 0.47; borehole d8 27 → 1.3e-3; estimate / true error median 3–5 (conservative); refine time vs. quadrature gain at 16 t: cheap d10 1.40x, d50 1.15x, d100 0.67x, 1 µs 0.87–1.22x; existing cases: `refine/` 1.237 → 1.230 s (1.006x), `refine/ expensive` 1.000x, 195 reference cases byte-identical (now 197), memory 1.003 (no `MEM±`; process floor 10.5 → 11.0 MiB); ≈ +1000 lines in `src` (half docs) | [WP-110](summaries/WP-110-interpolation-indicators.md) |
| – | WP-129 | Vector refinement, outputs of very different magnitudes (owner's option A): opt-in `relativeMaxNorm(magnitudes)` (max_k \|e_k\| / \|s_k\|; magnitude 0 → scale of the largest output) + `estimateOutputMagnitudes(f, domain[, nPoints = 64])` (`operators/output_magnitudes/`), set in both places (`setOutputNorm`, `criteria.outputNorm`); Python, C++ / Python example, docs; engine, indicators and default results unchanged | accepted (12-25, 9ed6a19fa; exploration + feature, agreed API addition) | evaluations / worst relative error, default → new: example quadrature d6 10.8k / 3.4e-6 → 13.5k / 2.5e-7, 9 decades d6 9.1k / 9e-5 → 13.7k / 2e-7, interpolation d6 4.5k / 8e-2 → 6.7k / 2e-4, d30 20.0k / 7e-2 → 30.5k / 2e-4; weak spot (documented as `@warning`): an output of pure round-off uses up the budget, the others get worse (interpolation d6 4e-3 → 3e-1); `refine/` 1.397 → 1.396 s (1.001x), `refine/ expensive` 1.003x, vector pipelines 0.995x (noise), 197 reference cases byte-identical, memory 1.001 (no `MEM±`); ≈ 60 lines of code | [WP-129](summaries/WP-129-output-magnitudes.md) |
| – | WP-144 | Refinement, f = 0 or round-off at the root (owner's rule): `relTolerance` checked only once the root is refined; reference = the root's contribution or, if ≤ 1e-14 of it, the norm of the summed contributions of the root's forward neighbours; `absTolerance` unchanged (always checked); new statistics field `relToleranceReference` (C++ / Python); docs with robust settings | accepted (12-26, commit pending; feature, agreed API addition) | `relTolerance`, f = 0 at the root, evaluations / relative error: quadrature d6 1 / 100 % → 4,009 / 2e-8, d30 → 54,001 / 3e-8, interpolation d6 → 969 / 1e-4, d30 → 3,213 / 7e-5; 29,085 typical call sequences: 0 changes with a usable root or without a relative tolerance, silent failures (`relTolerance` 1e-4) 999 → 270 of 1,602; costs: integral 0 by symmetry uses up the budget, 453 calls report the tolerance with a large error instead of the budget (147 were better before), robust settings 235 → 296 of 1,602 (→ WP-145); `refine/` 1.403 → 1.400 s (1.002x), `refine/ expensive` 1.000x, 197 reference cases byte-identical, memory 1.001 (no `MEM±`); ≈ 45 lines of code | [WP-144](summaries/WP-144-root-zero-tolerance.md) |

Re-profiling snapshots: `rp-1` f48d2bbc1, `rp-2` 5215417ea (1.604x), `rp-3` 0c6ecfc4b (1.818x),
`rp-4` 6ac45a05d (1.933x), `rp-5` 3261399ec (1.973x; 38 cases 69.93 → 35.45 s; memory geomean 0.724;
suite of 48 cases 37.44 s), `rp-6` 37a84e1af (2.014x; 38 cases 69.89 → 34.70 s; memory 0.716; suite
36.33 s, `expensive/` 17.77 s), `rp-7` 55b52accf (2.005x; 38 cases 69.76 → 34.79 s; memory 0.720; suite 36.38 s,
`expensive/` 15.69 s, cached 1.01 s, `refine/` 1.04 s, `refine/ expensive` 1.65 s), `rp-8` 14519d76d (2.069x; 38 cases
69.84 → 33.75 s; memory 0.699; suite 35.35 s, `expensive/` 15.68 s, cached 1.01 s, `refine/` 0.99 s (1.23 s with
`refine/dsg`), `refine/ expensive` 0.81 s (1.21 s)). Dates: RP-1 10-28, RP-2 10-29,
RP-3 10-30, RP-4 11-13, RP-5 11-15, RP-6 11-18, RP-7 12-15, RP-8 12-18.

## Owner decisions (archive; moved from STATUS.md 2026-12-17)

Dated owner decisions whose designs are implemented or whose placements are done, verbatim as they stood in STATUS.md.

- **Accepted order** (moved from STATUS.md "Next action" 2026-12-21): Owner order (WP-102, + 12-09): ~~WP-100~~ (rejected 12-02) → ~~WP-84~~ → ~~WP-85~~ → ~~WP-113~~ → ~~WP-103~~ → ~~WP-104~~ → ~~WP-116~~ → ~~WP-117~~ → ~~105 (R2)~~ → ~~WP-118~~ → ~~WP-119~~ → ~~WP-120~~ → ~~WP-124~~ → ~~WP-125~~ → ~~WP-121~~ → ~~WP-126~~ → ~~WP-122~~ (accepted 12-13) → ~~106 (R3)~~ (accepted 12-13) →
~~107 (R4)~~ (accepted 12-13) → ~~108 (R5)~~ (accepted 12-14) → ~~WP-95~~ (accepted 12-14) → ~~WP-127~~ (accepted 12-15) → ~~RP-7~~ (accepted 12-15) → ~~WP-44~~ (accepted 12-16) → ~~WP-128~~ (accepted 12-17) → ~~109~~ (R6 + WP-115, accepted 12-18) → ~~WP-94~~ (accepted 12-18) → ~~RP-8~~ (accepted 12-18) → ~~WP-136~~ (accepted 12-19) → ~~WP-07~~ (accepted 12-20) → ~~WP-138~~ (accepted 12-20) → ~~WP-139a~~ (accepted 12-20) → ~~WP-139b1~~ (accepted 12-21) → ~~WP-140~~ (accepted 12-22) → ~~WP-139b2~~ (accepted 12-23) → ~~WP-141~~ (accepted 12-23) → ~~139c~~ (accepted 12-24) → ~~139d~~ (accepted 12-24) → ~~110 (R7)~~ (accepted 12-25) → ~~WP-129~~ (accepted 12-25) → ~~WP-144~~ (accepted 12-26) → WP-145 (owner 12-26) → RP-9 → 111 (R8).
Still-binding constraints are summarized in STATUS.md ("Owner's rules") and in the affected PLAN.md entries.

- Vector-valued (10-30): design T; component k == scalar k within round-off. Doc updates by the sessions.
- Dimension-adaptive refinement (11-17 → **11-30, WP-102**; architecture **12-05, WP-103**): plans `results/WP-102/plan.md`
  (decisions `results/WP-102/decisions.md`; WP-62's plan = evidence) + `results/WP-103/plan.md` (interface §4): engine +
  exchangeable `DimAdaptRefIndicator` (owns f + per-MI data), no value store (cached f only), start from any grid,
  in-place member `SparseGrid::refine` with per-call replacement (protected `assignTensorGrids`), `SparseGrid` first,
  state reconstructed per call, names `dimension_adaptive_refinement` / `DimAdaptRef` / `dim_adapt_ref`,
  reproducibility nice-to-have only; WP-104 … 111 (R1–R8) in the owner's order (Next action); R1 separate (12-05).
  **R2 (owner 12-08, WP-105)**: budgets win over `minTensorGrids`; `maxTensorGrids` per call; tolerance (i) only (error
  contributions; (ii) dropped, addable later). **WP-105 accepted 12-09 with polishing**: internals to be simplified →
  WP-118 (closure type + simplification review) → WP-119 (implementation), before R3.
  **WP-118 checkpoint (owner 12-09; `results/WP-118/plan.md` §7)**: coefficient-independent `MIDownwardsClosure` +
  coefficient subclass with exchangeable strategies (regular; Opticom later, lazy), **virtual** insertion primitive;
  grids store it (V1: canonical order, c ≠ 0 TGs as prefix, storage unified in `SparseGridBase`; refine stays on
  `SparseGrid` until WP-109); in-place refine may leave the grid destroy-only on exceptions (D4); active = maximal per
  call; split WP-119 (types + engine) → 120 (grid storage, judged) → 121 (code-base cleanup) → 122 (final refinement
  cleanup) → 106; reasonable generation time / memory increases accepted. **WP-119 accepted 12-09**: types in
  `multiindices/` (`sgpp::combigrid`, umbrella header, Python with R4), `levels()` → `operator[]`, deep copies, helpers
  `misc::MIHashIndex` / `tools::numerics::saturating*`; context `getCTCoeffMIClosure()` / `getMI(idx)`.
  **WP-120 accepted 12-10**: `getLevels()` → `getTensorGridMIs()` (`LvlMIVecView`, Python copy); `TGSelection
  {NonZeroCoeff, All}` on the accessors (defaults SG `NonZeroCoeff`, DSG `All`); layout A for both types (c ≠ 0 first,
  then c = 0); `operator==` = closure + coefficients + nodes; `SGGenInstr::genCTCoeffMIClosure()`; in-place refine (D4).
  **WP-125 accepted 12-11**: one protected virtual `updateClosureDependentData()` (replaces `assignTensorGrids` /
  `setTensorGrids`; every closure change via `getClosure()` + update), `SGNodeHandler::update`, coefficients owned by
  `CTCoeffMIClosure` (stateless strategies, lazy thread-safe), engine `DimAdaptRefEngine`; `addTensorGrids` per batch
  rejected (cost). **WP-126 accepted 12-12**: `MIVec` / `MIVecView` = lists (only read-only `isDownwardsClosed`),
  `MIDownwardsClosure` = *the* set type (`sameSet`, level sums, `getMIs()`, maxima / Pareto maxima); `sortLargestFirst`;
  Python option (i) (set methods removed from `LvlMIVec`; closure bindings with WP-107). **R1 interface (owner 12-05, WP-104; replaces WP-103 §4.1; protected update: WP-125)**: protected **virtual** `assignTensorGrids(mis)` per grid
  type, protected `(SGCoreAttributes, NodeStorage&)` constructors, base free of grid-type details; **simple code over
  exception guarantees** (unchanged if checks / node generation throw, otherwise destroy / reassign only).
  **WP-108 accepted 12-14** (R5): vector f through the gain indicator's `VectorSourceFunc` overload, `VectorNorm` as a
  general concept (`functions/norms/`, absolute values), ranking / tolerance on the norm of the m contributions,
  `getIntegral()` → `DataVector` also for scalar f; scalar refinement 0.991x at 16 t accepted (D8). Follow-ups **not
  planned** (owner 12-14): hard / soft criteria split + pluggable termination checker (D7), Python-callable norms.
- **TG order (owner 12-05, WP-116 → WP-117, implemented, accepted 12-08)**: storage = processing order = canonical largest first, sorted by the grid on
  every assignment (≥ total/4096 points by count, rest + ties sum-lex); no processing index / size classes; refinement passes
  any order; visible order change of grids + `MIVecSGGenInstr` outputs agreed; DSG `interpolate` compensation → WP-09.
  Generation follow-ups (owner 12-08): adaptive "canonical + new" merge / parallel radix / small-grid head move =
  potential later optimizations, **not planned** (PLAN.md WP-117 entry); the merge revived as **WP-127** (owner 12-13). **WP-127 accepted 12-15**: incremental re-sort (the closure remembers
  its sum-lex ranges, `sortLargestFirst` merges new MIs instead of a full radix sort); WP-121 option (b) as one index
  order incl. the partition (one permute, no n·d gather), option (a) skipped (owner 12-15).
- **Refinement groups (owner 12-14, WP-95; `results/WP-95/decisions.md` D1–D9)**: `refine/` (cheap, 6 cases) and
  `refine/ expensive` (c1us / c100us, 6; cached ranked) with own sum lines, not in the suite's sum; SG only (DSG
  variants with WP-109); metrics `refine` + recorded `indicator` / `engine` / `update` (`ab` defaults); per-run
  `NodeStorage` reset outside the timed region (generation +10 µs median, history break); 9 reference cases (155
  lines); no baseline values; `OMP_WAIT_POLICY` in the report, passive cross-check for refinement differences < ≈ 2 %.
- Expensive group (WP-76, 11-17): `expensive/` (c1us / c100us FMA-chain integrands, `-ramp`,
  `-cached` unranked) has its own sum line; **ranking unchanged** (cheap-suite savings), its effects
  are reported separately; no baseline values (history in `results/WP-76/history/`).
- TG split (11-18 → 11-25): WP-77 implemented the largest-first order (accepted); the split
  variant was dropped (owner 11-25); SG interplin `dynamic` (owner in-session 11-25: `-ramp` 1.18x
  is worth d2 L16 −4 %).
- **Ranking (11-18)**: judgement-based, no weighting formula (skill `perf-master` step 4; inputs
  table + principles in PLAN.md): gains on every case type (cheap, `expensive/`, cached) count, no
  type is prioritized in general; confidence, effort, lasting complexity, dependencies /
  interactions, memory, sessions' recommendations; high d = mild preference; owner overrides.
  Ranks change only with new evidence (logged reason). Replaces "cheap-suite seconds, d ≥ 7 first,
  operator weights" and the ranking part of the expensive-group decision (11-17).
- **Feedback (11-18, generalized 11-24)**: sessions are encouraged to report anything that looks
  wrong, unrealistic or obsolete (unrealistic gains, untracked realistic cases, plan entries, rules,
  decisions, code, docs, tooling) in the summary or directly (note in every prompt).
- **Small optimizations (12-01)**: WP-74 / WP-21, then all small ones (WP-51, 57, 60, 44, 07, 32, 86, 97) only if
  they simplify code or achieve significant gains; expected gains are too low to justify more complex code → on hold.
  **WP-44 revived 12-15** (below).
- **After RP-7 (owner 12-15)**: RP-7 accepted; the WP-100 placement pin (`[[gnu::used]]`, −0.447 s; HEAD at the slow
  offset, quad/dsg +0.42 s) is **folded into WP-44**, which is revived (one DSG row-loop session: pin first, then the
  single-pass row weights); **WP-128 before WP-109** (was "for later"; takes the refinement batch gate, ≈ −0.75 s on
  `refine/ expensive`); **WP-115 merged into WP-109**. WP-44 first, before WP-128 (master recommendation, confirmed);
  **WP-44 accepted 12-16** (pin adopted; other flipping hot local functions: backlog note only, no WP).
  **WP-128 accepted 12-17** (D1–D7, `results/WP-128/decisions.md`): refinement batch gate + DSG `interpolate` gate
  dropped, `MIN_TG` / `MIN_MIS` / `DWC` / `MIN_NODES` → 1000 / 256 / 256 / 4096, `populateMIVec` full team (never shrink
  a team), DSG `interpolateLinear` gate kept; WP-86 / WP-97 closed (D7).
  WP-31 qualified (simpler code); merged into WP-121 (12-09). WP-33 on hold too (depends on WP-32).
- Caching (10-30 … 11-02): design W, bitwise user-domain keys, sharded table, stop inserting at
  the limit; API / disk / adaptive details decided in-session; default `storageSpaceLimit` 32 GiB;
  public headers free of Boost / xxHash / LMDB; `USE_LMDB` as `USE_GSL` / `USE_ZLIB`.

Moved from STATUS.md 2026-12-23 (settled parts, verbatim; the complete former STATUS.md: `git show 6843b55a4:combigrid/perf/STATUS.md`):

- Refinement open points (decided in their WPs, plan §7; R0 settled in WP-103, R2 in WP-105): R7 / WP-110 D9; R8 / WP-111
  needs a 256-core machine (owner). WP-121's API items decided in-session (`results/WP-121/decisions.md`); MI-vector
  pipeline cost (+0.1–2.2 ms setup + generation): owner 12-12 **(c) accept for now**; owner 12-15 (WP-127): (b) taken in
  as one index order incl. the partition, (a) skipped (≤ 0.8 ms per grid at d10; pays only when one instruction builds
  several grids). **Opticom** (WP-118 §5): lazy strategy + `double`
  coefficients in grids (operators multiply by `int`; WP-124: `SGCoreAttributes::operator==` compares strategies by type
  → a parameterised strategy needs a virtual equality) → own design WP; placement?
- Owner files outdated (backlog E): CLAUDE.md fixed (§6 `getQuadRule` in WP-85; §6 `tools::cross_operator_call`, §6
  TG-order gotcha replacing the O(nTG²) `operator==` line, §2 order remark: owner request 12-08, edited by the master;
  §5 no longer has the banner-build claim). WP-105's CLAUDE.md §6 items
  ("not implemented: refinement", `refine` gotcha): done by WP-107 (owner D5). Still open: ANALYSIS.md WP-29c symbol names; SG++ install docs (optional
  Boost / xxHash, LMDB, CI `liblmdb-dev`).
- Re-profiling counter history: RP-7 → RP-8:
WP-44 + WP-128 counted (WP-109 feature, WP-94 refactoring did not). RP-6 → RP-7:
WP-77 + WP-127 counted (refactoring / feature / test WPs WP-79 … WP-108, WP-95 ≈ 1.000x did not; their numbers in HISTORY.md).

## Log (older entries, newest first)
- 2026-12-25 **WP-144** prompt issued, status in progress (WP-129's commit still pending at that time). Entry corrected: `minTensorGrids` already delays the tolerance, so the
  open core is the default and the reference of `relTolerance`. Owner: the server for WP-111 is available, with somewhat fewer cores than 256; details when WP-111 is due.
- 2026-12-25 WP-129 **accepted** (owner; 9ed6a19fa; exploration + feature, option A): opt-in `relativeMaxNorm(magnitudes)` +
  `estimateOutputMagnitudes(f, domain[, nPoints])`; default behavior unchanged; worst relative error 3.4e-6 → 2.5e-7 (example), interpolation d30 7e-2 → 2e-4;
  `refine/` 1.001x, `refine/ expensive` 1.003x, 197 cases byte-identical, no `MEM±`. Known weak spot (documented): a pure round-off output uses up the budget.
  PLAN: new **WP-144** (owner: before RP-9), "From WP-129" in RP-9, 111; hygiene AH, Docs AO; LESSONS: 5 dropped lines + 2 notes. Rule-7 counter stays 2.
  Next: WP-144, prompt waits for the owner's go.
- 2026-12-25 WP-110 committed 33b250c00 (hash recorded). **WP-129** prompt issued, status in progress.
- 2026-12-25 WP-110 **accepted** (owner; 33b250c00; feature; the owner applied the case / noise / reference patches): `DimAdaptRefInterpGainIndicator` (largest
  |Δ_ℓ f| over 64 fixed points; every node family, SG + DSG, C++ + Python); interpolation error vs. quadrature gain 1.6x smaller (Genz), 27 → 1.3e-3 (borehole);
  `refine/` 1.006x, `refine/ expensive` 1.000x, 195 old cases byte-identical, no `MEM±`. PLAN: 129 → ready, "From WP-110" in 111, 129, 137, RP-9; hygiene AG,
  Docs AN; LESSONS: 5 dropped lines + 1 note. Rule-7 counter stays 2. Next: WP-129, prompt waits for the owner's go.
- 2026-12-24 WP-139d committed 20d2bf33d (hash recorded); CLAUDE.md §6 example fixed (owner's request). **WP-110** prompt issued, status in progress.
- 2026-12-24 WP-139d **accepted** (owner; groups 1 / 2 0dfaa77f3, e21a9896e, group 3 20d2bf33d; refactoring / clean-up): `src` −2,982 lines (8 %), suite
  0.998x, other groups 1.000–1.004x, 195 cases bitwise, memory 0.989 (3 `MEM-`); d100 generation 1.1–1.2x, shared instruction at 16 t 2.0–2.2x (costs of 139b2 /
  139c gone). Costs: three d2 micro cases at 16 t 0.94–0.99x. PLAN: 110 → ready, new WP-143, "From WP-139d" in 55, 98, 110, 123, 135, 137, 142; hygiene and Docs AM;
  LESSONS: 3 dropped lines + 4 notes. Rule-7 counter stays 2. Next: WP-110, prompt waits for the owner's go.
- 2026-12-24 WP-139c committed 4aebad9b6 (hash recorded). **WP-139d** prompt issued, status in progress.
- 2026-12-24 WP-139c **accepted** (owner; 4aebad9b6; feature + clean-up; part A 2064fe69c): DSG for every nested family × growth (positions of the nodes),
  `GrowthFunction` (`DoublingGrowth`, `LinearGrowth`) instead of `Lvl2GPCntFunc`, one shared delta order; suite 1.001x, memory 1.000 (2 `MEM+`: d100
  refinement, glibc mmap threshold; 1 `MEM-`), 195 cases bitwise. Costs accepted: one shared d100 instruction at 16 t 0.68x / 0.71x, DSG generation equi d2 L20
  1.36 → 1.80 ms, ≈ +1.5 µs per d100 grid. PLAN: 139d → ready, "From WP-139c" in 139d, 110; hygiene O, Docs AL; LESSONS: 2 dropped lines + 3 notes.
  Rule-7 counter stays 2. Next: WP-139d, prompt waits for the owner's go.
- 2026-12-24 WP-141 committed 748f6cb2e (hash recorded). **WP-139c** prompt issued, status in progress.
- 2026-12-23 WP-141 **accepted** (owner; 748f6cb2e; optimization): one list of `misc::IteratedDim` instead of five lists in the row-loop scratch; tiny
  SG `interpolate` 1.05–1.22x at 2 / 16 t, affected suite cases 1.002x, memory 0.998, 188 cases bitwise. Accepted costs: the small struct, tiny SG `quadrature` at 2–4 t
  partly slower (mutex sleeps). PLAN: 139c → ready, new WP-142 (low) and RP-9, "From WP-141" in 33 / 139d, Docs AK; LESSONS: 2 dropped lines, tcache
  note corrected, 1 new note. Rule-7 counter 2. Next: WP-139c, prompt waits for the owner's go.
- 2026-12-23 WP-139b2 committed 6843b55a4 (hash recorded). Owner's request: CLAUDE.md (§2, §6, §7) and STATUS.md shortened by the master; facts that were
  only in CLAUDE.md → module-reference.md; settled decisions → HISTORY.md archive. **WP-141** prompt issued, status in progress.
- 2026-12-23 WP-139b2 **accepted** (owner; 6843b55a4; refactoring): node families are owning values (both custom-family cache bugs gone by
  construction), per-call `rule` / `method` (`DimOverrides`), refinement indicator on `NodeWeightTable`, Python / examples / docs; suite 1.000x, memory 1.003,
  188 reference cases bitwise, 0 WARN. Costs accepted: per-call weight tables +2 allocations (+0.3–0.5 µs, tiny grids), d100 L0 generation 12.9 →
  14.4 µs, one shared instruction at 16 t 0.72x. Owner: no `small_vector` (Boost stays optional); WP-141 only if not more complex, else accept the
  cost; optional `hash()` for families: analyze, probably not worth the code → WP-139d. PLAN: 141 → ready, "From WP-139b2" in 98, 110, 137, 139c, 139d,
  141; Docs AJ; LESSONS: 3 dropped lines + 3 notes. Rule-7 counter stays 1. Next: WP-141, prompt waits for the owner's go.
- 2026-12-22 WP-140 committed 54811e015 (hash recorded). **WP-139b2** prompt issued, status in progress.
- 2026-12-22 WP-140 **accepted** (owner; 54811e015; test coverage): 20 new reference cases (158 → 178; patches applied + rehashed by the owner),
  4 of them FAIL before WP-139a's fix; refcheck 175 OK / 3 known WARN / 0 FAIL; no library change. Owner: (1) replace the equi L5 / L6
  interpolation cases by L3 versions, (2) add multilinear b ≥ 2 and cheb1 interpolation b ≥ 1 cases → one patch at the start of WP-139b2, before any
  library change. PLAN: 139b2 → ready, "From WP-140" in 139b2 / c, Numerics D, Docs AI; LESSONS: 2 dropped lines + 3 notes. Rule-7
  counter stays 1. Next: WP-139b2, prompt waits for the owner's go.
- 2026-12-21 WP-139b1 committed f5bde0f8b (hash recorded). Owner: WP-140 includes the extra reference cases (`quad/sg/cheb1-*`, offsets b2 / b3,
  equi + CC, SG + DSG). **WP-140** prompt issued, status in progress.
- 2026-12-21 WP-139b1 **accepted** (owner; f5bde0f8b; refactoring): shared handle, `NodeSet`, stateless rules / methods, one kernel,
  closed-form Chebyshev weights, `NodeWeightTable`; src −856 / tests −417 lines; suite 0.997x, `refine/` 0.986x, memory 1.002 (3 `MEM+`, arena
  layout); quadrature bitwise; cc bnone L14 1.0 ms / 1.6e-14 (was 1.35 s / 2.0e-8). Owner accepted the costs: tiny SG `interpolate` at ≥ 2 t
  +1.4–2.5 µs (tcache overflow of base's aligned `operator new`) and O(n²) equi weights per call with the option off. New **WP-141**
  (allocation-free SG interpolation scratch; owner: after 139b2, before 139c, master's recommendation). WP-60 dropped (absorbed). PLAN: "From
  WP-139b1" in WP-140 / 139b2 / 33 / 137, Numerics A / C, Docs AH; LESSONS: 2 dropped lines + 3 measurement notes. Rule-7 counter stays 1.
  STATUS log moved to HISTORY.md. Next: WP-140, prompt waits for the owner's go.
- 2026-12-20 WP-139a committed 2cc8d103c (hash recorded). **WP-139b1** prompt issued, status in progress.
- 2026-12-20 WP-139a **accepted** (owner; 2cc8d103c; bug fix): cc `interpolate` without boundary nodes correct (SG + DSG), judged cases
  neutral, references bitwise; interim cost at high levels (first call O(n²), error 2.0e-8 at L14) until 139b1, owner's choice in the session.
  New **WP-140** (protected reference case, owner: after 139b1). PLAN: "From WP-139a" in 139b1, Numerics C, Docs AG; LESSONS: 1 dropped
  line. Rule-7 counter stays 1. Next: WP-139b1, prompt waits for the owner's go.
- 2026-12-20 WP-138 committed ce44ad9d9 (hash recorded). **WP-139a** prompt issued, status in progress (note added: first-call cost of
  generic O(n²) weights for cc without boundary at high levels until 139b1).
- 2026-12-20 WP-138 **accepted** (owner; ce44ad9d9; exploration): agreed re-design plan (`results/WP-138/plan.md`). WP-139 split
  into 139a (bug fix: cc `interpolate` without boundary nodes) → 139b1 → 139b2 (owner: 139b split) → 139c → 139d → WP-110; WP-07's
  weight cache goes in 139b1 (owner). WP-63 dropped (absorbed by 139c), WP-60 mostly absorbed by 139b1. PLAN: five entries, "From WP-138"
  in WP-09 / 60 / 98 / 110 / 112 / 137, hygiene N / R / AE, Docs AF; LESSONS: 3 dropped lines, 1 measurement note. Rule-7 counter stays 1
  (exploration). WP-07 committed 43671da60 (hash recorded). Next: WP-139a, prompt waits for the owner's go.
- 2026-12-20 WP-07 **accepted** (owner; 43671da60; optimization): generic basis values 15–48x, calls up to 12.5x (1 t) / 30x
  (16 t), bitwise, suite 0.998x; "needs polishing" → part of **WP-138**, which the owner re-scoped from the bug fix to the re-design
  exploration of node families / interpolation methods / quadrature rules (waits for the owner's points; ends with an agreed
  plan) and placed next; new **WP-139** (implementation). PLAN: "From WP-07" in WP-60 / 110 / 137, Docs AE; LESSONS: 4 dropped lines,
  3 measurement notes (tiny grids at 16 t: note, no WP). Rule-7 counter 1. WP-138 prompt issued.
- 2026-12-19 WP-136 committed 008322cbf (hash recorded). **WP-07** prompt issued, status in progress.
- 2026-12-19 WP-136 **accepted** (owner; 008322cbf; refactoring): bitwise, suite 1.000x, lookups 3.1–3.7x. WP-07 → ready,
  next. New **WP-138** (custom node families, existing bug): unranked, fix decided in-session. PLAN: "From WP-136" in WP-07 / 98 / 110 / 137, Docs AD; LESSONS: 2 dropped
  lines, 1 measurement note. Rule-7 counter stays 0 (refactoring, no group ≥ 1.3x).
- 2026-12-19 WP-07 session committed b8fb70ef8 (hash recorded). **WP-136** prompt issued, status in progress.
- 2026-12-19 WP-07 session **BLOCKED** (no code change; b8fb70ef8): a method cannot identify its node line from a span;
  owner decided in-session: general cache template extracted from `NodeStorage` first (new **WP-136**, incl. the rename to
  `NodeCache`, `clearGlobalCaches()` and the approved `perf_e2e.cpp` hook), then WP-07 (re-scoped), then WP-110; new WP-137
  (optimize the template, only if justified). Notes in WP-60 / 98 / 110, Docs AC, LESSONS (5 dropped, 1 note). Owner
  approved the order (measure → extract → rename → WP-07 → optimize) and that WP-136 updates the renamed names in CLAUDE.md +
  `combigrid/claude/*.md`; wait before the next prompt.
- 2026-12-18 RP-8 committed 8a08a72da (hash recorded). Owner: go for **WP-07** (optimization; generic weights cached
  per node line, cache place decided in-session); prompt issued, status in progress.
- 2026-12-18 RP-8 **accepted** (owner; commit pending; re-profiling): rp-8 = 14519d76d, baseline → rp-8 **2.069x** (38
  cases 69.84 → 33.75 s), memory 0.699; suite 35.35 s (1.029x: WP-44), `refine/ expensive` 2.035x (WP-128); WP-07 ≈ 0.01 s
  judged (value = WP-110). Owner: WP-21 **stays on hold** (revive when it simplifies code / enables simplifications /
  gains significantly); page-fault findings **fold into WP-130 / WP-134 / WP-111**, weighing code complexity. PLAN:
  rp-8 totals, "From RP-8" in 12 entries, WP-134 re-scoped, hygiene AD, Docs AB; LESSONS: 4 measurement notes;
  HISTORY: RP-8 row + snapshot, 3 log lines moved. Rule 7 counter 0. Next: **WP-07** (prompt waits for the owner).
- 2026-12-18 WP-94 committed 14519d76d. Owner: **WP-07 option (a)** — revived, generic weights cache (keyed by node
  line) before WP-110, type optimization. Rule 7 → **RP-8 first** (new PLAN entry; also sizes WP-07, first `refine/dsg`
  profile); prompt issued, RP-8 in progress. PLAN: WP-07 decision + ranking row, RP-8 entry; open decision removed.
- 2026-12-18 WP-94 **accepted** (owner; commit pending; refactoring / clean-up, extended in-session to all
  `InterpolationMethod` parameters): spans everywhere, SG node scratch + DSG index node copies gone (hygiene D5 done),
  suite 1.010x, `expensive/` 1.000x, bitwise, memory 1.000 (1 MEM−), kept DSG index −3.5 … −19 %. PLAN: WP-94 result,
  "From WP-94" in WP-07 / WP-110, hygiene B2 part + D5 done, new hygiene AE, Docs AA; LESSONS: 2 dropped lines +
  placement note; HISTORY: WP-94 row, 2 log lines moved. New open decision: WP-07 before / with WP-110. Next: WP-110
  (prompt waits for the owner).
- 2026-12-18 WP-109 committed 7f51fd3eb (hash recorded). Owner: **WP-94 option (a)** — span signature of the public
  `basisValues`, type refactoring / clean-up (neutral or better, bitwise), RP-8 later before the next optimization;
  prompt issued, status in progress.
- 2026-12-18 WP-109 **accepted** (owner; commit pending; feature + merged WP-115): DSG refine, pure virtual
  `SparseGridBase::refine`, index build 3–5.6x, `quad/dsg` b1 1.02–1.04x, rest neutral, bitwise, memory 0.973 (6 MEM−).
  PLAN: WP-109 result, WP-115 done, "From WP-109" in WP-111 (allocation order, DSG tuning), new **WP-135** (`ClosureTrie`
  build; unranked), hygiene AB note, Docs Z; LESSONS: 4 dropped lines + allocation-order note; HISTORY: WP-109 / WP-115
  rows, 2 log lines moved. Next: WP-94 needs the owner's decision (interface + type → RP-8 order); owner: wait before the
  next prompt.
- 2026-12-17 Owner: go for **WP-109** (type feature + merged WP-115 index rebuild, bitwise; open API details decided
  in-session); prompt issued, status in progress.
- 2026-12-17 Owner: implemented / done dated decisions archived (STATUS "Owner's rules" 103 → 43 lines; verbatim in
  HISTORY.md "Owner decisions (archive)"); still-binding parts summarized (suite groups, small optimizations, refinement
  design); pointers in PLAN WP-103 … 111, 129 (refinement), WP-39 / 41 / 42 / 78 / 87 / 130 (caching), WP-30 (vector).
  WP-128 828bfe357 recorded.
- 2026-12-17 WP-128 **accepted** (owner; 828bfe357; exploration + implementation, D1–D7): `refine/ expensive` 1.635 →
  0.803 s (2.03x), `refine/` 1.026x, suite / `expensive/` 1.001x, bitwise, memory 0.989 (16 MEM−, 2 MEM+ ≤ +0.7 MiB),
  src −79 lines; passive wait policy −3 % on one `refine/` case. WP-86 / WP-97 dropped (D7), WP-114 done (D2). PLAN:
  WP-128 result, ranking row removed, "From WP-128" in WP-111 / WP-123, hygiene T part done, new **WP-134**
  (unranked), Docs Y; LESSONS: 2 dropped lines + team-size / wait-policy note; HISTORY: 3 rows, 3 log lines moved.
  Rule 7 counter 2 → RP-8 before the next optimization WP. Next: WP-109 (prompt waits for the owner).
- 2026-12-17 WP-131 **accepted** (owner; b9e1a3dd0; exploration): 16 candidates (classes A / B / C; class B = classical
  CT of PDE solutions not expressible with the pointwise `SourceFunc`), shortlist S1 cookies (UM-Bridge, d 8, published CC
  table) + S4 Feynman–Kac (d 32) proposed, S2 / S3 / S5 + L2-Sea open; owner defers the choice until practical tests.
  Owner: follow-up split into **WP-132** (S1 + S4 + S2) and **WP-133** (S3 + L2-Sea + S5), both planned · unranked
  (placement later); densities / weighted quadrature = backlog note only (PLAN Docs X). PLAN: WP-131 accepted, WP-132 /
  133 entries, Docs X; HISTORY: WP-131 row. WP-128 summary present but unfinished (placeholders) → not processed.
- 2026-12-17 Owner: new **WP-131** (exploration, concurrent to WP-128): candidate application examples for a small paper
  on the module rework (more complex / expensive per evaluation than the thesis examples; ideas: PDE with quadrature,
  dimension-adaptive refinement, preCICE); no builds / measurements / installs, writes only `results/WP-131/` + summary;
  findings presented to the owner. Prompt issued, status in progress. Next free WP number 132.
- 2026-12-16 WP-44 committed 5159411b1 (hash recorded). Owner: WP-128 = exploration → owner interview → suggested
  changes → implementation of the agreed ones (in-session decisions, `results/WP-128/decisions.md`). **WP-128** prompt
  issued, status in progress.
- 2026-12-16 Restart after WP-44. RP-7 committed be42203ff (hash recorded). WP-44 **accepted** (owner; commit pending;
  optimization): `[[gnu::used]]` pin + single-pass header-inline `compRowWeights` → `quad/dsg` 18.136 → 17.008 s (1.066x,
  9 / 9 faster; pin −0.49 s, row weights −0.70 s; ≈ 2x the plan), suite −1.14 s attributable, `expensive/` / `refine/`
  neutral, bitwise, memory 0.999 (0 flags), +39 / −16 lines. Follow-up (other hot local functions flip `endbr64`): owner
  **backlog note only** → PLAN Docs W, LESSONS placement note. PLAN: WP-44 accepted + result, ranking-inputs row
  removed, "From WP-44" in WP-51; HISTORY: WP-44 row, RP-7 hash, 2 log lines. Rule 7 counter 1. Next: WP-128 (prompt
  waits for the owner).
- 2026-12-15 Owner confirmed WP-44 first (before WP-128); **WP-44** prompt issued (optimization: WP-100 pin, then
  single-pass row weights), status in progress.
- 2026-12-15 RP-7 **accepted** (owner; commit pending; re-profiling): rp-7 = 55b52accf, baseline → rp-7 2.005x (38
  cases 69.76 → 34.79 s), memory 0.720; suite 36.38 s (0.999x vs. rp-6: WP-77 −0.38 s cancelled by the DSG row-loop
  placement flip +0.42 s, WP-100 mechanism), `expensive/` 1.131x, cached 1.031x, `refine/` 1.077x, `refine/ expensive`
  1.015x; no operator hot-spot shift. Owner: WP-100 pin folded into **WP-44** (revived), **WP-128 before WP-109**,
  **WP-115 merged into WP-109**; WP-44's slot → master recommends first (owner to confirm). PLAN: ranking inputs at
  rp-7, "From RP-7" in WP-44 / 78 / 87 / 109 / 111 / 115 / 123 / 128 / 130, hygiene AD, docs V; LESSONS: 2 measurement
  notes + RP-7 placement note, WP-100 line marked revived; HISTORY: RP-7 row, rp-7 snapshot, WP-127 log line.
  Re-profiling counter reset (0). Next prompt waits for the owner.
- 2026-12-15 Restart after the WP-127 commit (55b52accf; hash recorded in STATUS / HISTORY). Foreign load on request: 60 s
  idle sampling 0.68 % busy (max 5-s window 0.73 %), far below the 2 % WARN; `envcheck` first FAILED on boost = 1 (reboot
  14 min earlier), owner disabled boost → envcheck OK (busy 0.8 %). **RP-7** prompt issued (owner's go), status in progress.
- 2026-12-15 WP-127 **accepted** (owner; 55b52accf; optimization, owner-placed): the closure remembers its sum-lex
  ranges from the last `sortLargestFirst`; a grown closure is checked, else ordered as one index order (partition as
  indices, per part kept ranges + radix-sorted rest, `inplace_merge`, heads stable-sorted by size), one permute. Grid
  `update` after a step 1.58–1.83x, `refine/` 1.094 → 1.020 s (1.072x; 8 rounds 1.088x, passive 1.079x), micro
  `refine_steps10` d50 / d100 1.30x, MI-vector generation 1.06–1.18x; suite 1.001x, `expensive/` 1.000x; memory 0.999
  (1 MEM−: d100 bnone 55.8 → 46.5 MiB); costs: generation micro 0.96–0.98x (complete SG without heads in front),
  shuffled DSG assignment 0.91–0.96x (unrealistic input); results and order bitwise (`perf_reference` 0 lines); src +134
  (≈ half docs). Owner 12-15: WP-121 (b) kept, (a) skipped; index list kept (sub-views need a partition permute).
  PLAN: "From WP-127" in WP-111 (meta pass 10.9 % now the largest grid-side item) / 109, new **RP-7** entry, Docs U;
  LESSONS: 4 dropped lines + micro foreign-load note; tooling question → open decisions. WP-95 log line → HISTORY.
  Rule 7: **RP-7** next (prompt waits for the owner's go).
- 2026-12-14 WP-95 **accepted** (owner; 7277f0da4; exploration + implementation, benchmark; owner-placed):
  in-session D1–D9 → 12 judged cases in `refine/` (cheap) and `refine/ expensive` (c1us / c100us, cached, vector m4),
  incl. low d deep levels (`cc-cont` d2 / d5, D8) and no boundary nodes (d100, D9); 9 reference cases (146 → 155 lines);
  per-run `NodeStorage` reset (retention solved; generation +10 µs median); metrics `refine` + `indicator` / `engine` /
  `update`; noise entries 63 → 75 from an 8-round A/A (all within noise); `OMP_WAIT_POLICY` in reports. Library
  byte-identical; old cases A/A 0.998x (3 SLOWER `cc-uq` = placement of the new `perf_e2e`, hybrid-checked), memory 1.006
  (0 flags); refcheck old lines bitwise. PLAN: "From WP-95" in WP-127 / 128 / 111 / 109 / 123, new **WP-130** (caching
  at high d; unranked), hygiene AC, Docs T; LESSONS: 1 dropped line, 2 measurement notes. WP-108 log line → HISTORY.
  **WP-127** prompt issued 12-14 (owner's go).
- 2026-12-14 WP-108 **accepted** (owner; 0b21dfceb; feature, owner-placed; R5): vector f in the gain indicator
  (m contributions, one walk), `VectorNorm` + built-ins (`functions/norms/`), `setOutputNorm`, criteria `outputNorm`,
  `getIntegral()` → `DataVector`, Python overload + `Norms.i`, examples, CLAUDE.md §2 / §6 / §7. Scalar bitwise; scalar
  refinement 16 t 0.991x (0.998x passive wait); e2e 1.002x, memory 0.999 (0 flags); vector run vs. m scalar runs 2.3–11x.
  Owner: hard / soft criteria + Python-callable norms not planned; asked about refinement cases in the judged suite and
  per-output scaling (answered). PLAN: "From WP-108" in WP-95 / 111, Docs S; LESSONS: 2 dropped lines + wait-policy
  note. WP-107 log line → HISTORY. Owner 12-14: WP-95 = propose a refinement suite extension (cheap + expensive f),
  decide together, then implement; new **WP-129** (outputs of very different magnitudes; owner-placed after WP-110 (R7), before
  WP-111 (R8): one fix for quadrature + interpolation indicators, settled before tuning). **WP-95** prompt issued 12-14.
- 2026-12-13 WP-107 **accepted** (owner; da2a4a678; feature, owner-placed; R4 = first usable release): Python bindings
  of the closure types (copies, checked indices), `RegularCTCoeffStrategy`, criteria, statistics, the four built-ins
  (keep-alive; indicator registry → `refine` re-raises Python exceptions); owner in-session D1–D5 (context / batch out of
  the umbrella header, strategy bound, `MIView` unchanged, raising callable throws, CLAUDE.md §2 / §6 / §7 applied) +
  `nodes` → `nodeHandler`; Python example. Python == C++ bitwise (1 / 16 t); judged C++ bitwise, e2e 0.999x, memory 1.010
  (library floor). Python refine d8: 16 t ≈ 10x slower than 1 t (GIL). PLAN: "From WP-107" in WP-108 / 109 / 34,
  hygiene AA / AB / E, Docs R; LESSONS: 1 dropped line; WP-107 follow-ups → open decisions. WP-106 log line → HISTORY.
  WP-107 committed da2a4a678; owner request: CLAUDE.md compacted by the master (360 → 313 lines, rules kept).
  **WP-108** prompt issued 12-13 (owner's go).
- 2026-12-13 WP-106 **accepted** (owner; 2e09b7c97; feature, owner-placed; R3): 4 built-in indicators
  (`DimAdaptRefQuadGainIndicator` (|Δ_ℓ Q|·|Ω|, Q per MI kept, `getIntegral()`), `…TGPointCountIndicator` (1/nGP),
  `…NewPointsIndicator` (1/new points, generic bitwise count), `…CompositeProductIndicator`; owner in-session: ranking
  convention option A = better MI ranks higher, names provisional), example, feature benchmarks; judged code bitwise, e2e
  `^quad/sg/` 1.000x, memory 1.006 (0 flags), refinement micro ±3.5 % placement. Cached 33–57 % of plain evaluations;
  0 cache duplicates from a root start; gauss d100 ε 1e-3: 2 865 evaluations vs. 20.8 M (complete). Owner 12-13: new
  **WP-128** (review of all parallelism thresholds: drop or retune; for later, unranked; absorbs WP-114). PLAN: "From
  WP-106" in WP-107 / 111 / 127 / 87, hygiene AA, Docs N; LESSONS: 2 dropped lines. WP-122 log line → HISTORY. Owner
  12-13: indicator names and the `nodes` → `nodeHandler` rename stay in hygiene AA (not in WP-107). WP-106 committed
  2e09b7c97; **WP-107** prompt issued 12-13 (owner's go).
- 2026-12-13 WP-122 **accepted** (owner; 5ed9fbc80; refactoring, owner-placed): context = plain struct, `preparationSeconds`,
  engine without `SparseGridBase` dependency (grid's node handler handed over → nodes once per call), active = `getMaximalFlags()`;
  v6 (grid keeps point counts: refine 1.07–1.10x, DSG generation 16 t 0.76–0.81x, 4 MEM+) dropped by the owner (v8). src −78
  lines; results bitwise; e2e 1.008x (noise), memory 1.006 (0 flags); refinement micro 0.98–1.04x. PLAN: "From WP-122" in
  WP-106 / 107 / 95 / 109, hygiene Z, Docs N; merge re-sort → new **WP-127** (owner 12-13; placed after WP-95, before WP-109); LESSONS: 4 dropped lines + first-touch note.
  WP-126 log line → HISTORY. WP-122 committed 5ed9fbc80; **WP-106** prompt issued 12-13 (owner's go).

- 2026-12-12 WP-126 **accepted** (owner; d5c75b9a5; refactoring, owner-placed; owner point 3): `MIVec` = plain
  container (only `isDownwardsClosed`, also on `MIVecView`; `downwardsClosure` / `componentWiseMax` / `paretoMaxima` /
  `moveMI` / caches removed), `MIDownwardsClosure` answers every set question (`sameSet`, `getLvlSum(s)`, `getMIs()`), one
  neighbour lookup `misc::findNeighbourRow`, multi-array `permuteRows`, `sortTensorGrids` → `sortLargestFirst`, 10 files
  deleted; src −991 lines. Results bitwise; suite 1.000x, `expensive/` 1.000x, OpenBLAS = 1 subset 1.000x; memory 1.007
  (2 MEM+ ≈ +0.6 MiB small cases: level sums 4 B / MI); complete-grid generation micro 1.15–1.22x (d15 / d20);
  shuffled DSG assignment 0.96x tuned. PLAN: WP-126 result, "From WP-126" in WP-122 (→ ready), hygiene C / T / Y done
  (parts), Z new, Docs O; LESSONS: 2 dropped lines + note. CLAUDE.md §6 (2 lines) by the session (owner-agreed).
  WP-121 log line → HISTORY. WP-126 committed d5c75b9a5; WP-122 prompt issued (owner's go).
- 2026-12-12 WP-121 **accepted** (owner; 94aae41d2; refactoring, owner-placed; MI-vector cost option **(c)**):
  `computeCTCoeffs` family deleted (regular strategy only), `MIVecLookup` / `MIVec::lookup()` → `misc::MIVecNeighbourIndex`
  (closedness d lookups / MI), per-part `largestFirstOrder`, complete generation emits c ≠ 0 first, `MIVecSGGenInstr` owns a
  closure, renames, shared trie grouping, dead code; src −1 719 lines; tests debug 265 → 177 s, normal 83 → 48 s. Results
  bitwise; suite 0.989x (DSG quad 0.96–0.98x = placement, equal instructions), `expensive/` 1.000x, memory 0.997 (7 MEM−);
  complete-grid generation 1.04–1.66x; MIVec setup + generation +0.1–2.2 ms; `refine_steps10` 0.94–0.99x (→ WP-122).
  PLAN: WP-121 result, "From WP-121" in WP-122, hygiene Y, Docs O; LESSONS: 4 dropped lines + note. Owner 12-12: new
  **WP-126** (pre-cleanup 3, owner's points in-session) before WP-122. Owner 12-12: helper-placement guideline → CLAUDE.md
  §5 "Internal helpers" (replaces "Operator internals"; style guideline, not a hard rule; edited by the master on
  request); hygiene A4 points to it. WP-125 log line → HISTORY. WP-121 committed 94aae41d2; **WP-126** prompt issued.
- 2026-12-11 WP-125 **accepted** (owner; 6ad876c88; refactoring, owner-placed; owner point 2): one protected
  `updateClosureDependentData()` replaces `assignTensorGrids` / `setTensorGrids` / `tensorGridsUpdated`; `SGNodeHandler`
  (renamed, hygiene U) with `update`; coefficients in `CTCoeffMIClosure` (once flag, `nNonZeroPrefix`, `operator[]` →
  pair); `DimAdaptRefEngine` finished + ctor validation bug fixed. Results bitwise; suite 1.000x, `expensive/` 1.000x,
  memory 1.003 (0 flags); single refine / engine calls tuned 0.97–0.98x (insert +≈ 100 instructions → WP-122),
  `refine_steps10` neutral. PLAN: "From WP-125" in WP-121 / 122, hygiene U done, Numerics B + Docs K / O updated; LESSONS:
  3 dropped lines + note. CC-weight LTO sensitivity seen again → open decision extended. Next: **WP-121** (ready; prompt
  on hold, owner: wait). WP-124 log line → HISTORY. WP-125 committed 6ad876c88; **WP-121** prompt issued (owner's go). Owner 12-11: `git mv` for
  renames / moves → CLAUDE.md §5 (edited by the master on request; also in the WP-121 prompt).
- 2026-12-11 WP-124 **accepted** (owner; 7b8be9c95; refactoring, owner-placed; owner point 1 only): generation builds
  the closure — one virtual `genCTCoeffMIClosure()` (`genFull / ReducedMIVec[WithCoeffs]` + pair typemap removed), complete
  closed forms taken over only for the exact `RegularCTCoeffStrategy` (`typeid`), coefficient strategy in `SGCoreAttributes`
  (`cloneWithoutState()`, C++ only), closure ctors `(LvlMIVec, bool assumeDownwardsClosed = false)` (5 → 3 in
  `CTCoeffMIClosure`), src +291 −398. Results bitwise; suite 1.000x, `expensive/` 1.000x, memory 1.002 (0 flags);
  `ct_coeffs_batch` d50 / d100 0.98x (lvalue closing ctor copies; no judged user). Owner: keep the unagreed Python
  `getCoefficients([selection])` forwarder, note for R4. Owner: **more pre-cleanup points → new WP-125** before WP-121;
  WP-123 **unranked**. PLAN: "From WP-124" in WP-121 / 122 / 107, hygiene O partly done, Documentation backlog O + Q.
  LESSONS: 2 dropped lines. WP-120 log line → HISTORY. Owner: wait before the next prompt.
  WP-124 committed 7b8be9c95; **WP-125** prompt issued (owner's go).
- 2026-12-10 WP-120 **accepted** (owner; b460559e9; refactoring / API, owner-placed): grids store the
  `CTCoeffMIClosure` (layout A), `TGSelection`, `getTensorGridMIs()`, lazy index, generation through the strategy, in-place
  refine. Realistic refine calls 1.30–1.57x (default; tuned 1.30–1.38x), MIVec generation 1.42–2.50x, suite 1.011x
  (−387 ms), `expensive/` 1.000x, memory 1.002 (3 MEM+ ≤ +5.5 %, 4 MEM− ≤ −12.3 %); complete-grid generation 0.92–0.95x
  (→ WP-121); mivec/sg b1 d15 / d20 0.19 / 0.09x = OpenBLAS window (neutral with `OPENBLAS_NUM_THREADS=1`). No rule-7
  count. Owner: new exploration **WP-123** (OpenBLAS pool; placement open). PLAN: "From WP-120" in WP-121 / 122, WP-10
  note, Documentation backlog O + P. LESSONS: 1 note, 3 dropped lines. WP-119 committed ac20f488b, log line → HISTORY.
  Owner: wait before the next prompt. Owner 12-10: new **WP-124** (pre-cleanup of the owner's points) before WP-121 → prompt issued.
  Owner 12-10: WP-123 ranking open; **phase renamed "development phase"** + WP types with success criteria (owner's
  scope wording) in both skills, CLAUDE.md §8, README, summary TEMPLATE, the four master files; WP-124 already running → type as addendum. WP-120 committed b460559e9.
- 2026-12-09 WP-119 **accepted** (owner; ac20f488b; refactoring, owner-placed): `MIDownwardsClosure` +
  `CTCoeffMIClosure` + `RegularCTCoeffStrategy` (`multiindices/`), engine on dense keys (S1–S9). Engine 1.08–1.11x tuned
  (1.17–1.63x default allocator), refine bitwise (80 digest lines), refine adding nothing 0.70–0.91x (per-call closure
  build; owner: nice to have only, realistic refine calls matter much more), insert 1.5–3x slower per MI (→ WP-122 options); e2e 0.999x, memory 0.999 (0 flags);
  −600 lines missed (code 1 423 → 1 449). No rule-7 count. PLAN: "From WP-119" in WP-120 / 121 / 122 / 106 / 107,
  **test runtime (346 s, owner) → WP-121**, Documentation backlog O extended. LESSONS: 2 dropped lines + 1 note.
  WP-118 log line → HISTORY. Owner: empty refine calls nice to have only. **WP-120** prompt issued (owner's go).
- 2026-12-09 WP-118 **accepted** (owner; 38f4bbb0d; design, owner-placed): checkpoint D1–D8 (closure type +
  coefficient subclass with strategies, virtual insert, grids store the closure V1, destroy-only grid on exceptions in an
  in-place refine). Prototype: engine 1.02–1.26x (d = 2 … 100, tuned allocator), refine adding nothing d100 32 → 10 ms
  (default), batch CT coefficients 1.7–4.7x (1 t); WP-119 ≈ −600 net lines. No rule-7 count (RP counter 1). PLAN: WP-119
  rewritten (ready), new WP-120 / 121 / 122 (numbers as proposed), **WP-31 dropped → merged into WP-121** (rank 2 vacated),
  "From WP-118" in WP-106 / 107 / 109, Documentation backlog O. LESSONS: allocator first-touch note, 2 dropped lines.
  WP-105 log line → HISTORY. Owner committed 38f4bbb0d; **WP-119** prompt issued.
- 2026-12-09 WP-105 **accepted** (owner; 381e0c597; R2 feature, owner-placed) **with polishing**: the internals need
  simplification → new **WP-118** (exploration: `MIDownwardsClosure` closure type with coefficient policy by composition,
  inventory of ≈ 7 closure / lookup / coefficient structures, simplification review of R2's ≈ 2 600 lines, eager vs. lazy
  closure in grids, Opticom requirements, migration order) and **WP-119** (implementation), both before WP-106 (owner).
  Engine + `SparseGrid::refine`; owner 12-08: budgets win over `minTensorGrids`, `maxTensorGrids` per call, tolerance (i)
  only. Judged code bitwise, e2e 1.001x, memory 0.993 (0 flags); 1.6–2.1 µs per MI, reconstruction 1.3 / 3.9 / 6.2 ms
  (d = 10 / 50 / 100); canonical sort 3 / 10 / 12–16 % of a refine call (evidence for WP-117 follow-up 1, noted). No
  rule-7 count (RP counter 1). No rank change. WP-117 committed a1b4b3138. LESSONS: tolerance (ii) + spin-wait /
  allocator measurement note. PLAN: WP-118 / 119 entries, "From WP-105" in WP-106 / 107 / 111 / 117, Documentation backlog
  N. Owner 12-09: committed 381e0c597; CLAUDE.md §6 refinement items → with R4 (WP-107). WP-118 prompt issued.
- 2026-12-08 WP-117 **accepted** (owner; a1b4b3138; owner-placed, functional order change agreed in WP-116):
  canonical largest-first order sorted in `setTensorGrids`; processing index / size classes / `tgsBySize_` /
  `partitionForExtensiveSG` dropped; `operator==` O(nTG·d). Suite 0.999x, `expensive/` 0.999x, −8 B/TG (1 MEM−: dsg d15 L7
  0.955; geomean 1.008, 0 MEM+); generation micro DSG d20 L6 0.80x (1 t) / 0.91x (16 t), small grids +10…120 µs,
  shuffled assignment DSG d20 L6 5.6 → 38.4 ms. Refcheck WARN as predicted (interp/dsg d1 / d2). Owner: generation
  follow-ups not planned (potential later optimizations; no effect on the refinement plan — WP-105 only reports the sort's
  share of a refine call). No rule-7 count (RP counter 1). No rank change. WP-116 committed cba829ef4. **WP-105** prompt issued (owner's go,
  12-08). Owner request: outdated CLAUDE.md entries updated by the master (§2 order, §6
  order gotcha / `operator==`, §6 `tools::cross_operator_call`).
- 2026-12-05 WP-116 **accepted** (owner; cba829ef4; design, no library change): owner decisions O1–O5 → canonical
  largest-first storage order (≥ total/4096 by count, sum-lex tail; prototype 0.993–1.003 on 22 cases, −8 B/TG), no
  processing index; DSG `interpolate` compensation → WP-09. New **WP-117** (owner-placed before WP-105; owner: incl.
  `operator==` sequence comparison). "From WP-116" in WP-09 / 77 / 105 / 109 / 111; Documentation backlog L / M; 4 LESSONS
  lines. No rule-7 count (RP counter 1). No rank change. WP-104 committed f4f749d20. **WP-117** prompt issued.
- 2026-12-05 WP-104 **accepted** (owner; f4f749d20; preparatory structure, owner-placed): owner re-scoped R1 in-session
  → virtual protected `assignTensorGrids(mis)` per grid type + protected empty constructors, simple code over exception
  guarantees; judged 1.001x, micro `gen/` 1.003x, memory 1.001 (0 flags); 1 reference case 1 ulp (CC-FFT LTO codegen).
  No rule-7 count (RP counter 1). LESSONS: design v1 / v2 / v3 + 3 alternatives; CC-FFT LTO note. PLAN: "From WP-104" in
  WP-105 / 109 / 116, Documentation backlog K, Numerics backlog B, hygiene V. No rank change. **WP-116** prompt issued.
- 2026-12-05 Owner note during WP-104: documentation concept (wiki / PDF manual / header docs / `.cpp` comments /
  AI-agent docs) recorded (STATUS decisions, PLAN.md header, WP-107, WP-43, hygiene A3). No rank change.
  New **Documentation backlog** (PLAN.md end, items A–K seeded from known findings); sessions report doc findings.
  New **WP-116** (TG ordering exploration with the owner) → owner placed it after WP-104, before WP-105. Hygiene U
  (`SGNodesHandler` → `SGNodeHandler`).
- 2026-12-05 WP-103 committed (f71df85b4). Owner released the hold → **WP-104** (R1) prompt issued (judged-code
  refactoring; no rule-7 count expected, RP counter 1). Housekeeping: `src/…/refinement/` dirs gone, stale `tests/refinement/` artifacts remain.
- 2026-12-05 WP-103 **accepted** (owner; commit pending; design, owner-placed): owner's checkpoint → 1b in-place
  `SparseGrid::refine(DimAdaptRefIndicator&, criteria)` with per-call replacement (protected
  `SparseGridBase::assignTensorGrids`, strong guarantee, cross-call cache cleared), `SparseGrid` first (DSG in R6), state
  reconstructed per call, name `DimAdaptRefIndicator`; grid from (MIs, incremental coefficients) 0.18 / 1.7 / 4.4 ms vs.
  rebuild 6.2 / 195 / 727 ms (d = 10 / 50 / 100, 1 t). R1 stays separate (owner). WP-104 … 111 updated (plan §7), WP-104
  ready; new **WP-115** (parallel `DSGQuadIndex`; unranked); open decision `addTensorGrids`; hygiene E (CLAUDE.md §6
  namespace); 1 LESSONS line. No rule-7 count (RP counter 1). Next: WP-104 (R1; prompt on hold, owner: wait).
- 2026-12-04 WP-113 committed (6390d5ca9). **WP-103** (R0, architecture study) prompt issued (design study; no rule-7 count).
- 2026-12-04 WP-113 **accepted** (owner; 6390d5ca9; bug fix, owner-placed): `populateMIVec` = worksharing loop over
  the partitions → complete-SG generation correct for any team size (inside a caller's region d6 L12 was wrong, now
  bitwise = outside); audit of all `#pragma omp`: no other live thread-ID mapping; stale `.tpp` removed; new team-size
  test suite; CLAUDE.md §6 gotcha. `perf_reference` bitwise (1 / 16 t); judged 1.002x, `expensive/` 1.000x, memory 1.004
  (0 flags). No rule-7 count (RP counter 1). New **WP-114** (population threshold; on hold, small); hygiene T (dead
  thread-ID code, unwrapped region, 61 files without banner). No LESSONS lines. Next: WP-103 (prompt on hold; owner: wait).
- 2026-12-04 WP-85 committed (862b364e9). Owner: **WP-113** next (before WP-103). Prompt issued (bug fix; no rule-7 count expected).
- 2026-12-04 WP-85 **accepted** (owner; 862b364e9; robustness, agreed 11-22): internal `tools::parallel::
  ParallelExceptionCapture` (`run` per TG / row / chunk, `construct`, `rethrowIfFailed`) in all six operators (scalar +
  vector) + `QuadWeightTable::computeAllRows` → user `evaluate` / node-family / `bad_alloc` exceptions rethrown instead of
  `std::terminate`; nothing partial cached. Bitwise unchanged (1 / 16 t); judged 1.010x (DSG row-loop placement),
  `interp/sg/cc` 0.980–0.987 (placement of `sumOverRows`), `expensive/` 1.001x, memory 1.005 (1 MEM+ / 1 MEM−, arena
  noise); tiny SG calls +30–40 ns. CLAUDE.md §6 updated in-session (owner). Owner: failed calls keep skipping
  `finishOperatorCall`. v1 / v3 → LESSONS; hygiene S (audit: nothing to wrap); WP-86 / WP-105 notes. Summary re-read (12-04): new
  **WP-113** (bug: complete-SG generation inside a caller's parallel region → wrong grid; owner places it).
  No rule-7 count (RP counter 1). Next: WP-103 (prompt on hold; owner: wait).
- 2026-12-04 WP-84 committed (fda7bfde9). **WP-85** prompt issued (robustness, agreed 11-22; no rule-7 count expected).
- 2026-12-04 WP-84 **accepted** (owner; fda7bfde9; functional, agreed 11-22 / 12-02): equi inner-only → composite
  Simpson / trapezoidal counterpart, CC → Fejér-2 (`FejerSecondQuadRule`), CC / Fejér weights → `tools::quadrature`,
  FFT → `tools::fourier`. Judged 1.000x, `expensive/` 1.000x, memory 1.000 (0 flags); b0 / b1 bitwise; cold CC inner
  rows 7–14x (n = 262143 150 s → 18 ms); closed `cc_weights/n33` 0.978 (+20 ns, placement). v1 accumulation → LESSONS.
  No rule-7 count (RP counter 1). Owner: new **WP-112** (CC Bluestein + FFT simplification review; unranked). WP-106
  note (equi quadrature ≠ ∫ `interpolate`), hygiene P / E. Next: WP-85 (prompt on hold; owner: wait).
- 2026-12-02 WP-100 committed (a5c84aeb4). **WP-84** prompt issued (functional, agreed 11-22; no rule-7 count, RP counter 1).
- 2026-12-02 WP-100 **rejected** (owner: save the findings, keep the code unchanged; incl. merged WP-96). Measured: pin
  `[[gnu::used]]` `quad/dsg/` 1.012–1.037x (−447 ms), bitwise, robust vs. the WP-99 flip; `nocf_check` freezes today's
  code; LTO / align flags worse or costly; WP-96 part = 16-t idle time + malloc arenas (nothing to fix). → LESSONS (dropped +
  placement notes), PLAN header / entry; WP-104 no longer waits for it. No rule-7 count. Revert: `perf.py reject --apply`.
  Next: WP-84 (prompt on hold; owner: wait).
- 2026-12-01 Owner: **WP-33 on hold** (depends on WP-32); ranks from WP-54 on −1. **WP-100** prompt issued (incl. merged WP-96).
- 2026-12-01 Owner: **WP-31 off hold** (simpler code: d predecessors instead of 2^d offsets) → rank 2 behind WP-09;
  ranks from WP-33 on +1.
- 2026-12-01 Owner: **all small optimization WPs on hold** (WP-74, 21, then 51, 57, 60, 44, 07, 31, 32, 86, 97: only if
  simpler code or significant gain) → no interleaving with the refinement sequence. Remaining ranks renumbered: WP-09 1,
  WP-33 2, WP-54 3, WP-55 4, … WP-78 11.
- 2026-12-01 Owner: **WP-96 merged into WP-100** (WP-96 dropped; WP-100 entry + prompt to be rewritten).
- 2026-12-01 WP-102 **accepted** (owner; commit pending; design: D1–D9 + sub-decisions decided, plan
  `results/WP-102/plan.md`). R0–R8 → new WP-103 … 111 (PLAN.md); WP-64 … 68 superseded, WP-71 dropped, WP-69 / 70 / 72
  future, WP-63 optional; WP-84 / 85 owner-placed before WP-103 (WP-85 leaves rank 10 → ranks 11–22 −1); WP-87 after
  WP-106; WP-94 before WP-110; WP-95 after WP-108. No attempts dropped. RP counter stays 1. WP-101 committed (0470d14ce).
  Owner: wait; next WP-100.
- 2026-11-30 Owner: WP-100 delayed until after D1–D9; new **WP-102** (refinement decision session with the owner +
  updated implementation plan), owner-placed next; prompt issued.
- 2026-11-30 WP-101 **accepted** (owner; committed 0470d14ce; plan +417 / −0 notes; no recommendation flips). Proposals →
  PLAN.md WP-63 … 72 "From WP-101" (dependency cells: 65 + WP-85, 67 + WP-94, 71 + WP-74; WP-63 files), hygiene R,
  owner docs E, new sub-decisions D4 / D7 / D8 + naming (open decisions). WP-93 committed (875f5cb81). Owner: wait.
- 2026-11-30 Owner: new **WP-101** (WP-62 plan refresh, notes only), owner-placed next; prompt issued. WP-100 on hold.
- 2026-11-30 WP-93 **accepted** (owner; committed 875f5cb81; bitwise, e2e 1.001x, memory 1.005, 0 flags; `TensorGrid`
  copies share the lines). Row-loop micro 0.85–0.96 with byte-identical body → WP-100 "From WP-93" + LESSONS note;
  hygiene → backlog Q. No attempts dropped. RP counter stays 1. Ranks unchanged (WP-100 next, WP-96, WP-74 1).
  WP-100 prompt written, on hold (owner: wait).
- 2026-11-29 WP-99 **accepted** (owner; committed 45d6bd91b; results in HISTORY.md; bitwise, `quad/dsg/` 0.964–0.977 =
  LTO placement, `MEM−` interplin/dsg b1 d2 L16 −4.4 MiB). Scratch spans → LESSONS. New **WP-100** (placement
  options; owner: measure all, decide after) ranked next+1 — reason: ±3 % placement noise on `quad/dsg/` muddles
  every later DSG WP; WP-96 moved behind it (same mechanism likely). RP counter stays 1. WP-93 prompt issued.
- 2026-11-29 WP-92 **accepted** + committed (45640c71f; results in HISTORY.md). New WP-96 (cc-uq d2 L20 operator
  0.933 + interplin/dsg +0.9 MiB), WP-97 (small-grid generation; low), WP-98 (needs decision). RP counter stays 1.
  New owner-placed **WP-99** (clean-up of WP-92's code, owner's 7 points; plan in-session) before WP-93. Prompt issued.
- 2026-11-29 WP-91 **accepted** (owner; c311814d5): `NodeStorage` core (nodes bitwise, `^quad/dsg/` 0.999x,
  memory 1.009, 0 flags; micro gen dsg d3 L16 0.980). Owner: drop the `NodeFamily` `DataVector&` generator
  overloads **in WP-92, no rename** of the virtuals (`using` lines stay). WP-92 scope + candidates
  (parallel chunks for the largest line) added; WP-63 (A1) note: count-based `isNested(n, m)`; hygiene P.
  RP counter stays 1 (architecture). WP-92 prompt issued.
- 2026-11-28 Owner committed WP-90 (fd9163a3b). WP-91 prompt issued.
- 2026-11-28 WP-90 **accepted** (owner; fd9163a3b): `NodeStorage` design + plan. New WP-91 / 92 / 93
  (owner: next, before WP-74), WP-94 (needs decision); WP-58 dropped (merged into WP-92; ranks 7 … 23 →
  6 … 22, no reordering); WP-74 after WP-93, WP-60 / WP-80 after WP-92. RP counter stays 1. WP-91 prompt
  on hold. Owner: the e2e retention issue (warm `NodeStorage` samples) is solved together with new
  refinement cases in **WP-95**, after WP-63 … 72 (open decision closed).
- 2026-11-28 Owner committed WP-89 (624acb583). New owner-placed **WP-90** (`NodeStorage`: lazy central node
  storage, per-line retention by `min{max{(1), (3)}, (2)}`, boundary / inner views of one line, grids as
  owning users, `NodeTable` likely removed): analysis + design with the owner, then implementation plan;
  before WP-74; does not count for rule 7. WP-90 prompt issued.
- 2026-11-28 WP-89 processed: **accepted** by the owner (624acb583). `SGCoreAttributes` (base of
  `SGGenInstr`) stored by the grids, `clone()` / `getGenInstr()` removed, grids independent of the
  instruction / `LvlMIVec`; in-session `==` on attributes, instructions (pure virtual) and `MIVec`.
  Bitwise unchanged, reduced e2e 1.002x (noise), memory 1.000 (0 flags), refcheck = known WARN. Does not
  count for rule 7 (RP counter stays 1). PLAN: WP-89 result, WP-63 … 72 note, hygiene backlog O. No rank
  change. WP-74 next, prompt on hold.
- 2026-11-28 Owner committed WP-88 (4e1aecfcd). New owner-placed **WP-89** (grids store only the grid-defining
  attributes in a new base class of `SGGenInstr`; `clone()` removed; reduced benchmarking) before WP-74; does
  not count for rule 7. WP-89 prompt issued.
- 2026-11-28 WP-88 processed: **accepted** by the owner (commit pending). Renames as agreed (`NodeGenFunc` →
  `NodeFamily`, `get*Nodes()`, `node_families/`, `…sparse_grid_generation_instruction` files; class names
  `SGGenInstr` etc. kept), ids + FNV hashing removed, one static `BarycentricFormula` (no map / mutex).
  Bitwise unchanged (146 reference cases), suite 1.000x, `expensive/` 1.000x, memory 1.004 (0 flags),
  refcheck = known WARN; by-product interp/sg equi d3 1.116x, cheb1 d3 1.030x (≈ 2 ms). Does not count for
  rule 7 (RP counter stays 1). PLAN: rename note in the header; follow-ups to WP-07, WP-63 … 72, WP-37,
  hygiene backlog N; LESSONS: no hybrid snapshot across renames. No rank change.
- 2026-11-28 Owner committed WP-35 (765738082). New owner-placed **WP-88** (refactoring / agreed API change:
  file + `NodeGenFunc` → `NodeFamily` renames, unused ids / hashing removed, barycentric machinery
  simplified; further rename candidates reported + asked in-session) scheduled **before WP-74**; does not
  count for rule 7 (RP counter stays 1). WP-88 prompt issued.
- 2026-11-26 WP-35 processed: **accepted** by the owner (commit pending). Fragile tests fixed (0 of 10 000
  seeds, 50/50 suites; before 1.0 % of seeds) + owner's follow-up rounds: no-FFT CC fallback accurate
  (1.4e4 → ≤ 2.61 eps / m; library change, only without Eigen / Armadillo), no stored bit patterns in tests
  (golden values, 1e-12 (1 + |g|)); e2e 1.000x, memory 1.005, refcheck = known WARN. Does not count for
  rule 7 (RP counter stays 1). LESSONS "Recurring test failures" → "Test reliability", 2 "Dropped
  earlier" lines; PLAN backlog H done, new backlog M (test hygiene); perf-work skill "Known flaky" line
  updated (owner permitted). Ranks −1 (WP-74 → 1). WP-74 prompt **on hold** (owner: wait).
- 2026-11-25 Owner committed WP-77 (c997a57e1); WP-35 prompt issued.
- 2026-11-25 WP-77 processed: **accepted** by the owner (commit pending). Largest-first TG order
  (per grid, counting sort, small TGs keep index order); SG interplin dynamic (owner). Suite 36.326 → 35.935 s
  (1.011x), `expensive/` 17.751 → 15.894 s (1.117x; mivec/sg d15 c100us 1.38x, mivec/dsg 1.60x), cached
  −46 ms (SG quad c100us-cached 0.927: concurrent misses); bitwise unchanged at 1/2/3/16 t; refcheck =
  known WARN; memory geomean 1.005 (MEM+ quad/dsg b1 d15 / d20, b0 d3 L16 ≤ +3.5 MiB; MEM− b0 / cc-uq
  d10 L7); generation DSG d20 L6 +2.9 ms. Owner: split variant **dropped**; follow-up "wait on in-flight
  cache keys" → new **WP-87** (optional, later); uint32 order → WP-58 note, interplin static for cheap
  calls → WP-86 note. 2 "Dropped earlier" lines, load-balance note updated. Ranks −1 (WP-35 → 1). RP
  counter 1. WP-35 prompt **on hold** (owner: wait).
- 2026-11-24 WP-77 prompt issued (owner: go; "Accept WP-48" commit before the session starts).
- 2026-11-24 Owner: new **Numerics backlog** (PLAN.md end) for a later numerics-optimization phase;
  item A: DSG interpolations combine with plain ordered sums (not compensated; WP-48 scope, unmeasured).
- 2026-11-24 Owner: "Do not retry" → **"Dropped earlier"** (context, not prohibitions; sessions read the
  summary first; lines carry their context); prompt note "Case realism" → general **feedback** note.
  Skill `perf-master` (template, steps 2 / 5), LESSONS.md, PLAN.md header, README.md updated.
- 2026-11-24 WP-48 processed: **accepted** by the owner (commit pending). All operators bitwise
  thread-count independent (0 of 146 reference cases vary at 1/2/3/16 t, before 53); judged 1.000x,
  `expensive/` 1.000x, interplin/sg d2 L16 1.117x; memory 1.003 (0 flags); refcheck = known WARN;
  `grid_storage_pinning` DSG hashes re-pinned. Small-call gate refuted, thread-local TG buffer dropped
  (2 "Dropped earlier" lines); measurement note on thread-count independence updated (+ micro at 16 t).
  Ranks −1 (WP-77 → 1, WP-35 → 2); WP-77 entry gets WP-48's interplin locality finding; new WP-86
  (tiny-grid overhead, rank 25, low). No RP due. WP-77 prompt **on hold** (owner: pause).
- 2026-11-24 WP-61 processed: **accepted** by the owner incl. the staged rework + R1–R9 follow-ups
  (verification: bitwise == checkpoint 809b8cfe1, 1.000x, memory 1.007, 0 flags; commit pending). SG
  quad / mivec bitwise thread-count independent, round-off ≈ 1 ulp, judged 0.998x. Owner: **WP-48
  extended** (ordered compensated combination in DSG quad / SG interp / interplin, functional agreed) and
  moved 13 → 1 **before WP-77** (WP-77 bitwise neutral everywhere); **WP-35 15 → 3** (+ new flaky
  `concurrent_operator_calls_on_one_function`, + `grid_storage_pinning` without Eigen / Armadillo);
  ranks 3–12 +1, 16–26 −1; `%extend` 509 → backlog L; concepts header kept. WP-77 entry corrected
  (DSG quad was not thread-count independent). No RP due (0 optimizations since RP-6). 2 "Do not
  retry" lines, 1 measurement note updated, 2 recurring-failure lines. WP-48 prompt issued.
- 2026-11-23 WP-61 summary read (PROPOSED: bitwise 1/2/3/16 t, round-off ≈ 1 ulp, judged 0.998x,
  memory 0.999, 0 flags; refcheck = known WARN). Owner staged a rework → verification-only session
  (rework vs. checkpoint 809b8cfe1: bits, tests, Python, runtime, conventions); decision after it.
- 2026-11-22 WP-83 summary processed: **accepted** by the owner incl. the owner's staged rework
  (checkpoint 18346c71d; commit pending): cheb1 SG quadrature (`FejerFirstQuadRule`, interpolatory with
  boundary nodes; owner in-session: additive virtual `getQuadRule(n, includeBoundary)`), rules obtained
  serially (`std::terminate` → exception). Judged 0.996x (noise), `expensive/` 0.999x, memory 1.003
  (0 flags), refcheck = known WARN, existing results bitwise. Owner: follow-ups → new **WP-84** (equi /
  CC rules below an offset ≥ 2, functional agreed; owner places it) and **WP-85** (generic
  capture-and-rethrow in the operators' OpenMP regions; rank 14, after WP-77; ranks ≥ 14 +1). Rule cost
  at levels ≥ 15: not planned. 1 "Do not retry" line, 1 measurement note. WP-61 prompt issued.
- 2026-11-21 WP-79 summary processed: **accepted** by the owner incl. the owner's staged rework
  (d3b7f00ba): `textbookQuadrature` / `textbookInterpolate` / `textbookInterpolateLinear` (C++ +
  Python), judged 1.002x, `expensive/` 0.999x, memory 1.008 (0 flags), refcheck = known WARN.
  Follow-ups (owner): new **WP-83** (cheb1 SG quadrature `std::terminate` + cheb1 quadrature rule;
  owner: before WP-61); `interpolateLinear` boundary-cell doc sentence → backlog K. Not planned
  (owner): per-TG values variant for adaptive indicators, `CPPLINT.cfg` filter (backlog A1 stays).
  2 "Do not retry" lines. Ranks unchanged (no new optimization evidence). WP-83 prompt issued.
- 2026-11-18 Owner: **new ranking rule** (judgement-based over all inputs, no formula; all case
  types count; complexity, interactions, confidence; owner overrides) + **case-realism note** in
  every prompt; skill `perf-master` step 4 + prompt template updated (owner's permission), PLAN.md
  header + "Ranking inputs" table. Re-ranking: WP-61 8 → 1 (before WP-77: bitwise-neutral
  reordering, one re-pinning), WP-77 1 → 2, WP-21 2 → 4 (one group, < 1 % of quad/dsg), WP-74 3
  (6–10 % of interplin/dsg + expensive d5), WP-60 7 ↔ WP-58 8 (session with WP-57). Master's
  recommendations for owner-placed WPs: WP-44 ≈ rank 5, WP-78 size soon.
- 2026-11-18 RP-6 summary processed: **accepted** by the owner (commit pending). baseline → rp-6
  2.014x (38 cases 69.89 → 34.70 s), memory 0.716; suite 36.33 s (rp-5 → rp-6 1.031x), `expensive/`
  17.77 s. Re-rank: WP-77 extended (largest-first TG order in all TG loops; owner: TG split as an
  optional measured variant) → rank 1; WP-59 merged into WP-77 (guided → dynamic predicted to lose);
  WP-74 extended (evaluation chunks) → rank 3; WP-75 dropped (no candidates); WP-51 = row split
  only; interp/sg basis-value table: no WP. WP-82 committed (37a84e1af). WP-79 prompt issued.
  Owner asked whether `expensive/` counts like the cheap cases: no (D3, own sum line, unranked).
- 2026-11-18 WP-82 summary processed: **accepted** by the owner (37a84e1af): new
  `DeltasSparseGridQuadratureOptions` (default on), `QuadratureOptions` = SG only (off). Judged 1.000x,
  `expensive/` 0.999x, memory 1.004 (0 flags); repeated DSG quad calls 16 t 1.04–1.31x. Large retained
  indices (cc d2 L20 64 MiB): owner option (a), keep as documented. Serial index build → WP-60;
  stale WP-73 scripts → backlog J. RP-6 prompt issued.
- 2026-11-17 Owner: new **WP-81** (explanation / visualization foundations: exploration, requirements
  formulated with the owner in-session, then implementation WPs) → unranked. WP-80's one-core rule
  and `tools/` placement confirmed (the WP-79-specific rules apply to WP-79 only).
- 2026-11-17 Owner: new **WP-80** (grid-evaluation operator: each distinct grid point once; cache
  warm-up + testing; any source function; name / result / dedup in-session) → unranked.
- 2026-11-17 Owner: new **WP-79** (textbook operator variants: naive per-TG CT with standard
  solvers, understandability first, naming + scalar / vector decided in-session; no DSG variants; one
  core per operator; helpers in the operator's `.cpp`, not `tools/`) → after RP-6.
- 2026-11-17 WP-76 summary processed: **accepted** by the owner (commit pending; owner applied the
  patch, rehashed, added `noise-expensive.json` to `baseline/noise_e2e.json`). Group `expensive/`
  (D1–D6; ranking unchanged). Owner: SG operators keep the standard CT (no dedup WP). New WP-77
  (SG / mivec load balance, rank 3), WP-78 (cache overhead, owner places it); WP-59 + SG interplin;
  RP-6 profiles `expensive/`. WP-73 prompt reissued.
- 2026-11-17 WP-49 summary processed: **accepted** by the owner incl. the re-pinned DSG
  `grid_storage_pinning` hashes (commit pending). interplin/dsg d10 1.58x … d2 1.13x, −0.363 s, memory
  0.995 (d10 MEM+ +0.6 MiB). New WP-74 (fused evaluation / vectorized transform), WP-75 (byte-type
  stores); RP-6 entry; ranks −1. Counter 2 → RP-6 due; WP-73 prompt issued (owner: before RP-6).
- 2026-11-17 Owner: new **WP-76** (judged suite + expensive source functions; plan with open decisions,
  owner decides in-session, then implementation) before the next regular WP → prompt issued; WP-73
  back to ready (its prompt is superseded, reissue after WP-76).

## Archive (commits by date)

- 10-24 setup fed2cdb4e, baseline boost off 931158248. 10-25 WP-01 5281e0b7d. 10-26 WP-11
  9ab8f642d, WP-13 a16733d65. 10-28 WP-14 3dc286c3d, WP-15 a485cec02, WP-16 f48d2bbc1, RP-1
  b0b7faac7, WP-20 29ade3a58. 10-29 WP-02 5215417ea, RP-2 50a8737e0, WP-03 8adcb9536, WP-23
  rejected 2221501b2. 10-30 WP-24 8118ea9a2, WP-25 5ced35885, RP-3 e1257538d, WP-29a 6dad1b375.
  10-31 WP-29b a14f723a0, WP-29c fac9c5787, WP-29d 51a6207bf. 11-01 WP-26 ce575ac0d. 11-02 WP-28
  ef1e4aaf4, WP-40 08df92b69. 11-03 WP-27 5a1229aab, WP-04 rejected e5bd574ce. 11-04 WP-17
  rejected 326cef0f0. 11-08 owner's mid-term quad benchmark (b1d062e75 / 9b3088335; low-d slope =
  pre-phase CC weights). 11-11 WP-36 c3cc48360, WP-08 6df60cb50. 11-12 WP-47 7d04b5dbc (cases
  6138b8b9e), WP-45 8665bba7b (cases 007cf530f), WP-50 266193bc6. 11-13 WP-06 85106468a, WP-52
  6ac45a05d, RP-4 cf698f31d. 11-15 WP-18 14cf31e23, WP-05 3261399ec, RP-5 d426bddcf, WP-56 14c1e3d16.
  11-17 WP-62 0c5071770 (owner's question on weight tables → WP-60 / WP-07 / RP-6), WP-73 defined
  (owner: cross-call data only with significant gain; transparency + consistency), WP-49 59f2899e4,
  WP-76 76a83f06b (D1–D6; owner: SG operators keep the standard CT; WP-77 / 78 new; WP-73 prompt
  reissued), WP-79 / 80 / 81 defined (owner; WP-80 one-core rule + `tools/` placement confirmed).
  11-18 WP-73 b9bf8bb65 (WP-82 from the owner's default decision), WP-82 37a84e1af (large index:
  option (a)), RP-6 accepted (WP-77 extended + optional TG split; WP-59 / WP-75 dropped).
  11-21 WP-79 d3b7f00ba (WP-83 defined; owner: before WP-61). 11-22 WP-83 accepted (checkpoint
  18346c71d + owner's rework; WP-84 / WP-85 defined from its follow-ups; commit c43b8f21b).
  11-23 WP-61 checkpoint 809b8cfe1, rework check c2f5e90f1. 11-24 WP-61 accepted (owner's rework +
  R1–R9 follow-ups; 1b8e1495f; WP-48 extended → rank 1 before WP-77, WP-35 → rank 3). 11-24 WP-48
  accepted (all operators bitwise thread-count independent; commit pending; WP-86 defined). 12-09 WP-119 ac20f488b. 12-10 WP-120 b460559e9.
