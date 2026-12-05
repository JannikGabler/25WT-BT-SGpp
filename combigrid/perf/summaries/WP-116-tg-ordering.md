# WP-116 — Tensor-grid ordering: exploration + decisions with the owner

Status: PROPOSED · Date: 2026-12-05 · Base commit: f4f749d20 (WP-104; measured on f71df85b4 + the staged WP-104 = the same tree; + the master's uncommitted perf-doc edits)
Recommendation: accept — the owner decided all questions (2026-12-05): canonical largest-first storage order sorted by the grid on every assignment (head ≥ total/4096 points by exact count, sum-lex tail), no processing index, no size classes, cleanups in one new WP-117 before WP-105; DSG `interpolate` compensation → WP-09.
Machine: `perf.py calibrate` ratios e2e 1.002 / 1.000 (burst / sustained), micro 0.997 / 0.997; `verify` OK at start and end

## Change
- Exploration, **no library change**. New in `results/WP-116/`: `inventory.md` (every use of the order, verified in the code), `options.md` (evidence, options), `decisions.md` (owner's answers), `plan.md` (WP-117 scope, changes to WP-105 / 109 / 09 / 111, PLAN.md entry); measurements `bits.txt`, `order-ab{,2,3}.md` (+ logs), `refcheck-dsg-interp.txt`, `sort-cost.txt`; prototype `proto/order_proto.cpp` (grids with permuted storage via test subclasses of the protected `assignTensorGrids`; modes `bits`, `time`, `ref`, `sortcost`; `fastCanonicalOrder` = reference implementation of the decided order) + `proto/order_ab.py` (interleaved per-process A/B, 5 rounds × (1 warm-up + 3 samples), 16 t).
- Skipped perf-work steps (no library code changed): pinning tests, before / after snapshots, `perf.py refcheck` / `ab`. One snapshot `WP-116-base` (= judged build of the base tree, after a `perf.py build normal` without code change) to link the prototype; the refcheck criterion was applied by the prototype to the 12 `interp/dsg` reference configurations (the only order-dependent operator).

## Gain vs. cost
- Findings (inventory): two orders today (storage = source order; WP-77 index). The sources differ: complete = sum-lex; MIVec = colex closure, and DSG additionally puts c = 0 first (`partitionForExtensiveSG`, a leftover; it also copies all MIs for `SparseGrid` for nothing). DSG `interpolate` keeps its own unfloored largest-first sort (`tgsBySize_`, 8 B/TG in the cache) and sums its TGs plainly in storage order. No code needs indices that stay stable across refinements (WP-103: data keyed by MI content).
- Results: every compensated combination (SG quad / interp / interplin, DSG quad) and DSG interplin (trie order) are bitwise identical under 5 storage permutations (1700+ results, 0 differ). DSG `interpolate`: 941 / 1020 differ (CC median 2.4e-15, max 4.7e-12 rel.; equi high levels up to 100 %, round-off-dominated).
- Performance (22 e2e-like cases, 16 t): the largest TGs stored first instead of indexed: neutral. What matters is the order of the many tiny delta TGs at the end. A colex tail costs DSG b1 d20 L6 +3.5 %, d15 L7 +1.4 %. Without the WP-77 floor: +1.8 % / +1.0 %. A sum-lex tail is neutral. The decided order `exfs` (exact counts above total/4096, sum-lex tail) gives 0.993–1.003 on all 22 cases. Size classes are not needed (`lfs` = `exfs`).
- Cost of the decided order (serial prototype, not optimized): DSG d20 L6 11.6 ms if the input is already sum-lex (complete grids), 90 ms shuffled (worst case); MIVec 0.2–1.4 ms; vs. today's index ≈ 2 ms (WP-77, 1 t). Optimization targets are in `plan.md` (parallel O(n·d) passes, ≤ 4096 TGs sorted exactly, in-place permutation).
- Reference: under any other order, `interp/dsg/equi/b0` d1 L6 (×1.41) and d2 L5 (×1.27) WARN (error ≈ 0.6 either way); all other cases are order-independent.
- Memory: decided design −8 B/TG (1.8 MB at DSG d20 L6) + DSG interp cache −8 B/TG.
- API: the visible TG order (`getLevels`, `getDomainTensorGrid(i)`, Python) becomes the canonical largest-first order, and `MIVecSGGenInstr` outputs lose the c = 0-first partition (owner-agreed; implemented in WP-117).

## Decisions (owner, 2026-12-05; details `decisions.md`)
- O1 storage: largest first, the grid sorts on every assignment; drop `getTGProcessingOrder` and the size classes (session first recommended keeping (a); after the owner's question "does anyone depend on another order?": no hard dependency, soft ones handled by floor + sum-lex tail → go).
- O1b tail / ties: **canonical sum-lex** (same set → same grid from any source; refined == fresh bitwise). Follow-ups: a complete sort by size (no floor) costs +1.8 % per call on DSG b1 d20 for ≤ 8 ms saved per build → floor stays; pure lex is 0.2–0.4 % faster on DSG b1 d15 / d20 but needs a full radix sort of complete grids (+83 ms serial at d20 L6) → owner: keep sum-lex (`options.md` §3–§4).
- O2 DSG `interpolate` compensated combination → folded into **WP-09**.
- O3 refinement: engine passes any order; the grid sorts (no WP-105 order rules, no processing-order maintenance).
- O4 cleanups: DSG interp uses the grid's order, drop `partitionForExtensiveSG`, document the order contract. O5: one WP (WP-117) before WP-105.

## Tests
- None for library code (no change). Prototype checks: `fastCanonicalOrder` == comparator sort on 9 grids for the given and for shuffled inputs (`sort-cost.txt`); every permuted grid reproduced the compensated operators bitwise (`bits.txt`).

## Reference check
- Not run (library unchanged). The prototype applied the refcheck criterion to the 12 `interp/dsg/*/cos-shifted` configurations under 5 orders: 51 OK, 9 WARN (above).

## Benchmarks (prototype A/B, A = today's order, B = stored order; ratio = B/A, > 1 = slower)

| case (operator, 16 t) | A | colex | sumlex | exfs (decided) | exs (no floor) |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b1/d20/L6 | 1.108 s | 1.033–1.037 | 1.000 | 1.001 [0.992, 1.010] | 1.018 |
| quad/dsg/equi-exp/b1/d15/L7 | 1.145 s | 1.014–1.016 | 0.999 | 1.000 [0.999, 1.001] | 1.010 |
| quad/sg/equi-exp/b1/d20/L5 | 205.5 ms | 1.003–1.004 | 1.005 ~ | 1.000 | 1.009 ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 99–101 ms | 1.006 ~ | ~ (noisy run) | 1.003 ~ | 1.011 |
| interplin/sg/equi/b1/d10/L5/p32 | 1.79 s | 1.008 ~ | – | 1.003 | 1.005 |
| mivec/{sg,dsg} (5 cases) | 12–319 ms | 0.995–1.006 ~ | 0.998–1.001 | 0.996–1.004 | 1.000–1.007 |
| other 12 cases | | neutral | – | neutral | neutral |

Full tables: `results/WP-116/order-ab.md` (lf, lfc, colex, rand), `order-ab2.md` (sumlex, sumcolex, colex, lf), `order-ab3.md` (lfs, exfs, exs), `order-ab4.md` (exfs, exfl, lex); sort costs `sort-cost.txt`, `sort-full.txt`, `sort-lex.txt`. No `ab e2e` (no library change) → no peak-memory report.

## Attempts not kept
- (b) largest first with the provided order as tie-break (`lf`): neutral but history-dependent; SG interplin d2 L16 1.026 in one run. Replaced by the canonical `exfs`.
- Canonical colex / sumcolex tails: DSG b1 d20 +3.3–4.1 %. Unfloored exact sort (`exs`): +1.8 %. WP-77's floor reason still applies.
- Naive comparator sort for the canonical order: 79 ms at DSG d20 L6 → replaced by sortedness check + radix + head sort (11.6 ms on a sorted input, serial).

## Profile shift / follow-ups
- WP-117 (new, `plan.md` §1/§3), and the changes to WP-105 / WP-109 / WP-09 / WP-111 (`plan.md` §2).
- Feedback: the WP-103 plan's refined-grid order rule ("old, then c ≠ 0, then new") is now obsolete (owner O3). The `SMALL_TG_POINT_SHARE_DIVISOR` doc and the module reference describe the index; WP-117 updates them.
- Feedback: DSG `interpolate` on equidistant nodes at high levels is round-off-dominated (results move by up to 100 % under a reordering). WP-09's compensation fixes the combination's cancellation, not the per-TG conditioning. Worth a note in the docs (Lebesgue constant of equidistant global interpolation).
- Optional in WP-117: `operator==` as a sequence comparison (O(nTG·d)) thanks to the canonical order.
- Documentation backlog: the order contract (`decisions.md`, "Resulting order contract"): indices = positions in a canonical largest-first order, not the generator's order, not stable across refinement; results order-independent (DSG `interpolate` from WP-09).

## Revert
Nothing to revert in the library. `python3 combigrid/perf/scripts/perf.py reject --apply` keeps `summaries/` and `results/`; snapshot `WP-116-base` can be deleted.
