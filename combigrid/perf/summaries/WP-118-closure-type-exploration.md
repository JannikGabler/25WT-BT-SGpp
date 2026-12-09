# WP-118 — Downwards-closure type + simplification of the refinement internals (exploration)

Status: PROPOSED (design study; no production change) · Date: 2026-12-09 · Base commit: 381e0c597
Recommendation: accept the plan — owner's design decided at the checkpoint (`MIDownwardsClosure` + coefficient
subclass with strategies, grids store it); implementation split into WP-119 (types + engine, no judged code) and
WP-120 (grid storage, judged A/B), WP-121 (code-base cleanup around the closure type) and WP-122 (final
cleanup of the whole refinement code, before R3); **WP-120 … 122 are new numbers, master to assign**.
Machine: `perf.py calibrate` 1.003 / 0.999 (e2e burst / sustained), 0.997 / 0.997 (micro), foreign load 0.2 %.

## Change
- No production / test / benchmark change. Prototypes in `results/WP-118/proto/`: dense-key hash set with incremental
  CT coefficients (`dense_closure.hpp`), refinement engine on it (`proto_engine.hpp`), checks + measurements
  (`bench.cpp`, `run_all.sh`, `build.sh`); raw outputs `raw/`; plan `results/WP-118/plan.md` (inventory of 14
  closure / lookup / coefficient structures, measurements, target design, simplification list, scopes, decisions).
- Snapshot `WP-118-before` (judged build of 381e0c597) for the prototypes; no `-after` snapshot (nothing changed).

## Gain vs. cost
- Gain (prototype vs. production, 1 t, whole synthetic refine from the root; tuned allocator): engine 1.02 / 1.04 /
  1.26 / 1.26 / 1.22 / 1.18 / 1.16x at d = 2 / 3 / 5 / 10 / 20 / 50 / 100. Kept closure (WP-120): a refine call adding
  nothing 1.6 / 7.1 / 11.7 → 0.6 / 4.6 / 9.7 ms (d = 10 / 50 / 100; default allocator 2.5 / 16 / 32 ms in production).
- Memory: V1 stores zero-coefficient MIs in a `SparseGrid` (MIVec SG d10 S12: 2 724 → 14 384 MIs; complete SG d ≥ 10
  unchanged); no second level copy.
- API / functionality: none now. Planned (owner-decided): an exception during an in-place refine may leave the grid
  unusable (WP-120; as every non-const grid operation); internal context accessor changes (WP-119); `getLevels()`
  return type and the per-operation choice non-zero vs. all tensor grids (proposal table, plan §6) at WP-120's start;
  fate of WP-105's `MISet` machinery: plan §3.5.
- Maintainability: WP-119 ≈ −600 net lines (2 583 → ≈ 2 000 incl. the general types), 30 → ≈ 24 files; one
  coefficient owner instead of grids + generation + engine.

## Tests
- Pinning tests: skipped (no production change). Prototype checks (`raw/check.txt`, 70 / 70, debug build of the
  prototype with asserts): final set + coefficients == production engine == `computeCTCoeffs` (root / complete L3 /
  MIVec starts, d = 1 … 50, budgets, maxLevel, θ = 1 / maxBulk = 1, with and without forward lookups); dense closure
  construction == `reconstructState` (set, coefficients, maximal) d = 2 … 100; "active MI has no forward neighbour"
  asserted in every run; `computeCTCoeffs` on the hash set == production (5 MIVec sets).
- Results: debug / normal / ASan test runs n.a. (no change).

## Reference check
- n.a. (no production change; `perf.py refcheck` and `ab` skipped for that reason).

## Benchmarks (prototype study; 1 thread, CPU 4, one case per process, median of 11; A = production, B = prototype)
| case | production | prototype | ratio | note |
|---|---|---|---|---|
| engine d10 (4 892 MIs) | 6.45 ms | 5.14 ms | 1.26 | default allocator 7.56 / 6.02 |
| engine d50 (17 794) | 23.19 | 19.64 | 1.18 | default 35.89 / 19.69 |
| engine d100 (22 033) | 46.13 | 39.77 | 1.16 | default 46.11 / 60.5 (bimodal, min 43.2: page faults) |
| refine adding nothing d100 | 11.68 | 9.74 (kept closure) | 1.20 | default 32.46 / 10.04 |
| refine adding nothing d2 (levels to 16) | 2.18 | 0.016 (kept) | — | 82 % `cos`: headroom node lines regenerated per call |
| computeCTCoeffs d20 S10 n300 (4 778 MIs) | 9.07 | 2.33 | 3.9 | same d-sweeps on the hash set; production is parallel above a threshold |
| eager dense index, DSG d20 L6 (230 230) | construction 20.6 | +15.6 | — | +76 % → lazy index; SG closure +300–390 % |
Full tables (all d, set operations, generation, per call): plan §2; raw: `raw/bench_default.txt`, `raw/bench_tuned.txt`.

## Attempts not kept
- Draft designs superseded at the checkpoint: refinement state kept in the grid beside its own `LvlMIVec`; a single
  hash set with free coefficient functions; non-virtual insert + post-insert hook (owner chose virtual insert).

## Profile shift / follow-ups
- WP-105's "d = 100 bookkeeping dominated by forward lookups" does not hold with dense keys: 10–15 % at d ≥ 10, and
  the lookups are **redundant** (an active MI never has a forward neighbour) → dropped in WP-119 (S3).
- Allocator first-touch dominates single-process numbers of large vectors (production d50 engine 35.9 vs. 23.2 ms,
  reconstruction d100 26.3 vs. 6.4 ms with `GLIBC_TUNABLES` mmap/trim thresholds raised) → LESSONS measurement note;
  also a real per-call cost that WP-120's in-place refine removes.
- Low d: engine regenerates its one-level headroom node lines every call (2.2 ms at d = 2 / L16) → S5 in WP-119.
- `isMIVecDownwardsClosed` checks 2^d unit-box neighbours per MI; d backward lookups suffice (small later WP).
- `computeCTCoeffs` 1.7–4.7x at 1 t on the hash set → part of WP-120 (MIVec generation through the regular strategy).
- `MIVecLookup` (`std::unordered_map`) afterwards only behind `MIVec::lookup()` → retire / keep (owner).
- Opticom needs `double` coefficients in the grid (operators multiply by `int`) and a data provider → own design WP.
- Documentation backlog: active-MI invariant; maximal MIs as closure meta-value, active = maximal per call (old
  maximal MIs re-activated each call: harmless, costs one indicator value); refine may leave the grid unusable on
  an exception (WP-120); a `SparseGrid`'s tensor grids = its c ≠ 0 MIs, the closure (incl. c = 0) via one accessor; dense keys at d = 100 = 400 B per MI (`LvlType` is 4 bytes); index rebuilt / remapped after sorts.
- Observation: STATUS.md / PLAN.md / HISTORY.md were staged by the master before the session; left untouched.

## Revert
`python3 combigrid/perf/scripts/perf.py reject --apply` (keeps `summaries/` and `results/`;
add `--keep <path>` to keep e.g. new tests)
