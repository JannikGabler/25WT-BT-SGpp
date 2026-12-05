# WP-116 — Options for the tensor-grid order (evidence)

Inputs: `inventory.md` (all uses), `bits.txt`, `order-ab.md` / `order-ab2.md` / `order-ab3.md`,
`refcheck-dsg-interp.txt`, `sort-cost.txt`; prototype `proto/order_proto.cpp` (grids with permuted storage through
test subclasses calling the protected `assignTensorGrids`; snapshot `WP-116-base` = f71df85b4 + WP-104, judged
build) and `proto/order_ab.py` (interleaved processes, 5 rounds × (1 warm-up + 3 samples), 16 t, ratio = geometric
mean of per-round ratios with 95 % t-interval). Earlier evidence: WP-77 (floor, unfloored variant), WP-61 / WP-48
(compensated combination), WP-103 plan §4–§5.

## 1. Measurements

### 1.1 Result bits vs. storage order (`bits.txt`)
102 SG + 68 DSG grids (complete d1–d10, MIVec d3–d8; equi / cc / cheb1; b0 / b1; unit / shifted), quadrature +
3 interpolation + 3 multilinear points, 5 permutations (lf, lfc, colex, rev, rand) vs. the given order:

| operator | results × 5 orders | differ |
|---|---|---|
| SG quadrature / interpolate / interpolateLinear (compensated) | 714 × 5 | 0 |
| DSG quadrature (compensated) | 68 × 5 | 0 |
| DSG interpolateLinear (trie order) | 204 × 5 | 0 |
| DSG interpolate (plain sum in storage order) | 204 × 5 | 941 of 1020 (CC: median 2.4e-15, max 4.7e-12 relative; equi high levels up to 100 %, round-off-dominated) |

Compensated (Neumaier) sums are not provably order-independent, but they were in every case here.

### 1.2 Operator time vs. storage order (16 t; ratio to today, > 1 slower)

| order | DSG b1 d20 L6 | DSG b1 d15 L7 | SG b1 d10–d20 | SG interplin d2 L16 | other 15–17 cases |
|---|---|---|---|---|---|
| `lf` (today's processing order as storage) | 1.001–1.003 | 0.999–1.001 | 1.000 | 1.026 [1.012, 1.039] (run 1) | neutral |
| `colex` | 1.033–1.037 | 1.014–1.016 | 1.001–1.004 | ~ | neutral |
| `sumcolex` | 1.041 | 1.018 | 1.001–1.004 | ~ | neutral |
| `sumlex` (= complete population order) | 1.000 | 0.999 | 1.001–1.005 ~ | ~ | neutral (incl. MIVec) |
| `rand` | 1.050 | 1.020 | 1.002–1.004 | 1.013 | neutral |
| `lfs` canonical: size classes + floor, sum-lex ties/tail | 0.999 | 1.001 | 0.993–1.000 | 1.016 ~ | neutral |
| **`exfs` canonical: exact counts + floor, sum-lex tail** | **1.001** | **1.000** | **0.993–1.000** | **1.003 ~** | **neutral** |
| `exs` canonical: exact counts, no floor | 1.018 | 1.010 | 0.994–1.009 | 1.011 | neutral |

Reading: what matters is the order of the many tiny delta TGs at the end. Sum-lex (lexicographic, dimension 0 most
significant, like the stored DSG coefficient trie) is the good order. Colex or a size-sorted tail scatters it.
Whether the large TGs are found through an index or stored first makes no difference.

### 1.3 Reference check of the new order (`refcheck-dsg-interp.txt`)
The 12 `interp/dsg/*/cos-shifted` reference configurations under lf / lfs / exfs / exs / colex: 51 OK, 9 WARN, all
on `equi/b0` d1 L6 (×1.41) and d2 L5 (×1.27), which are round-off-dominated (|error| ≈ 0.6 either way). Every other
reference case is order-independent (§1.1).

### 1.4 Sort cost (`sort-cost.txt`, serial prototype `fastCanonicalOrder`, = `exfs` in every case)

| grid | nTG | input already sum-lex | shuffled input |
|---|---|---|---|
| DSG b1 d20 L6 | 230 230 | 11.6 ms | 90.3 ms |
| DSG b1 d15 L7 | 170 544 | 8.5 ms | 37.4 ms |
| SG b1 d15 L6 / d20 L5 | 54 k | 1.5 ms | 7.5–9.6 ms |
| MIVec DSG d10 S12 / d20 S10 (colex input) | 14 k / 5 k | 1.0 / 0.6 ms | 1.4 / 0.8 ms |

Today's index: ≈ 2 ms at DSG d20 L6 (WP-77, 1 t). The prototype is not optimized. Its sortedness check, |ℓ|₁ sums,
partition and radix passes are O(n·d) and can be parallelized. The sums can be computed in the existing parallel
meta pass. Only the ≤ 4096 TGs above the floor are sorted exactly. Applying the permutation (levels + coefficients)
costs O(n·d); an in-place cycle walk avoids a second copy of the levels (18 MB at d20 L6).

## 2. Options (as presented)

| | (a) today | (b) largest first, no index | (c) canonical + index | (d) overhaul |
|---|---|---|---|---|
| Lasting complexity | two orders; size classes + counting sort; DSG interp own sort | one order; sort on assignment | two orders + canonical sort | policies / per-operator orders / handles: no use found |
| Performance | baseline | neutral with floor + sum-lex tail | neutral with sum-lex | — |
| Generation | +2 ms (d20 L6) | check / radix O(n·d), see §1.4 | same as (b) + index | — |
| Reproducibility | order history-dependent (DSG interp bits) | canonical variant: history-free | history-free | — |
| API | none | visible order changes | visible order changes | — |
| Memory | +8 B/TG | −8 B/TG vs. (a) | +8 B/TG | — |

(d) rejected: stable MI handles are not needed (WP-103 keys indicator data by MI content). The only per-operator
order (DSG interp `tgsBySize_`) is a duplicate. An order policy has no use case.

Owner: (b) with a canonical sum-lex tail (`exfs`), see `decisions.md`.

## 3. Follow-up (owner's question): cost of a complete sort by size

`sort-full.txt` (`proto/order_proto sortfull`, 1 thread, median of 7; every `exs` result == the comparator sort):

| grid (nTG) | input | exfs (decided: head sort) | exs (complete sort, sum-lex ties) | plain (complete `stable_sort` by size, input-order ties) |
|---|---|---|---|---|
| DSG b1 d20 L6 (230 k) | sum-lex (complete) | 13.2 ms | 17.1 ms | 6.4 ms |
| | shuffled | 90.8 ms | 98.6 ms | 11.3 ms |
| DSG b1 d15 L7 (171 k) | sum-lex / shuffled | 9.4 / 35.5 ms | 12.4 / 40.5 ms | 4.5 / 8.8 ms |
| SG b1 d15 L6 / d20 L5 (54 k) | sum-lex / shuffled | 1.6 / 7.7–9.7 ms | 2.8–2.9 / 9.5–11.3 ms | 1.2–1.4 / 2.5–3.1 ms |
| MIVec DSG d10 S12 (14 k) | colex / shuffled | 1.0 / 1.4 ms | 1.4 / 1.8 ms | 0.6 / 0.7 ms |

- Sorting: the complete canonical sort costs +0.1 … +8 ms more than the head sort, once per grid build. The plain
  complete sort is the cheapest, because it has no sum-lex pass. On sum-lex inputs (complete grids) it gives exactly
  the `exs` order. On other inputs its tail order is input order within equal sizes, i.e. not canonical.
- Operators (per call, `order-ab3.md`, `exs` vs. today): DSG b1 d20 L6 +1.8 % (≈ +20 ms per quadrature call),
  d15 L7 +1.0 % (+11 ms), SG interplin d10 +0.5 % (+9 ms), d2 L16 +1.1 %, MIVec DSG d20 +0.7 %, the rest neutral.
  The loss comes from the order of the tiny tail TGs: sorting by size scatters their sum-lex order.
- So a complete sort trades a one-time saving of at most a few ms (plain) for a recurring +1–2 % per operator
  call on large DSGs. The floor costs one constant and one `stable_partition`.

## 4. Follow-up (owner's question): sum-lex vs. pure lex tail

Operators (`order-ab4.md`, 16 t, 5 rounds; ratio to today's order; `exfs` = decided (sum-lex tail), `exfl` = the same
head with a pure lex tail, `lex` = everything in lex order):

| case | exfs | exfl | lex |
|---|---|---|---|
| quad/dsg/equi-exp/b1/d20/L6 (1.10 s) | 0.998 [0.997, 1.000] | **0.994** [0.991, 0.997] | 0.994 [0.991, 0.997] |
| quad/dsg/equi-exp/b1/d15/L7 (1.14 s) | 1.000 | **0.998** [0.996, 0.999] | 0.998 |
| mivec/dsg d20 S10 | 1.000 | 0.996 [0.993, 0.999] | 0.997 ~ |
| other 12 cases (DSG b0, SG b1, mivec, interp/interplin) | neutral | neutral | neutral |

Pure lex is marginally better: −0.4 % (≈ −4.5 ms per call) on DSG b1 d20 L6, −0.2 % on d15 L7.

Sort cost (`sort-lex.txt`, serial prototype, 1 t): the complete-grid generator emits sum-lex, so a lex tail needs a
full radix sort for complete grids instead of the sortedness check:

| grid | exfs (sum-lex, input already sorted) | exfl (lex, from the sum-lex input) | exfl, shuffled input |
|---|---|---|---|
| DSG b1 d20 L6 | 13.4 ms | 96.7 ms | 118 ms |
| DSG b1 d15 L7 | 9.4 ms | 36.7 ms | 45.8 ms |
| SG b1 d15 L6 / d20 L5 | 1.6 ms | 8.6 / 11.2 ms | 9.5 / 12.0 ms |
| MIVec DSG d10 S12 (colex input) | 1.2 ms | 1.1 ms | 1.6 ms |

→ With today's generators, lex costs ≈ +83 ms (serial) once per DSG d20 L6 build to save ≈ 4.5 ms per call
(break-even ≈ 20 calls; with a parallel radix fewer). Lex is free only if the generators emit it: the complete
generator (parallel stars-and-bars population per |ℓ|₁ → would need a lex rank / unrank for the band
L−d+1 ≤ |ℓ|₁ ≤ L) and the closure (colex today). Refinement / assignment inputs pay the radix either way.
