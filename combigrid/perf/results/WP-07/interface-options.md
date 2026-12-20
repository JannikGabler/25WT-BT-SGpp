# WP-07 checkpoint: interface options (2026-12-20)

Prototype `proto/interface_proto.cpp` on snapshot WP-07-before (run: `proto/run.sh`), raw output `interface-proto.txt`.
Exploratory medians of one run, no A/B. All prototype results are bitwise equal to the library's.

## Measurements

1 thread, ns per 1D call:

| n | generic today | weights at hand (P) | weights at hand (O) | cache hit, 1 key | computing the weights |
|---|---|---|---|---|---|
| 3 | 186 | 23 | 21 | 74 | 161 |
| 5 | 332 | 28 | 25 | 78 | 300 |
| 9 | 843 | 36 | 34 | 74 | 798 |
| 65 | 37740 | 185 | 183 | 74 | 37590 |

Whole `SparseGrid` `interpolate`, 1 point, warm cache, us per call ("today" = the same code compiled in the prototype):

| grid (tensor grids) | 1 t today | 1 t cached | 16 t today | 16 t cached |
|---|---|---|---|---|
| equi d1 L0 (1) | 1.85 | 1.89 | 4.33 | 4.67 |
| equi d2 L1 (3) | 4.73 | 3.83 | 5.52 | 5.33 |
| equi d2 L3 (7) | 23.3 | 13.3 | 11.2 | 7.7 |
| equi d3 L5 (46) | 1117 | 826 | 115 | 82 |
| equi d2 L7 (15) | 2222 | 275 | 985 | 46 |
| cheb1 d3 L6 (64) | 3163 | 2089 | 346 | 193 |
| cc d1 L0 (1), control | 1.62 | 1.72 | 4.28 | 4.45 |
| cc d2 L1 (3), control | 3.46 | 3.57 | 4.69 | 4.95 |

- A hit costs 74 ns (not 0.25 us as assumed), less than the weights of 3 nodes: no lower bound above n = 2 is needed.
  Computing small weights per call instead (n <= 3 / 5 / 9) is never faster.
- One query per node line is as fast as one batch per call (3.83 vs. 3.96 us at d2 L1): the virtual needs no batch form.
- The table of methods per (dimension, level) costs a fixed 0.1 - 0.25 us per call, also for cc: +3 - 6 % on grids with 1 - 3
  tensor grids, not measurable on larger ones.
- Key = node line's key + boundary choice: 77 instead of 74 ns.

## Options for `InterpolationMethod`

- **P, prepared method**: one new virtual, `std::shared_ptr<const InterpolationMethod> prepareFor(const NodeLine& line, bool
  includeBoundary) const`, default `nullptr`. The generic formula returns the cached object, itself an `InterpolationMethod`
  that holds the weights; `basisValues` and both `interpolate` keep their signatures. `NodeLine` already carries family,
  count and nodes. Con: a prepared method is valid only for the nodes it was prepared for (documented; size assert).
- **O, opaque data**: one virtual that returns a data object + overloads of `basisValues` and both `interpolate` taking it.
  Pro: the method object stays stateless. Con: 4 virtuals, a public data type with a downcast in the formula, a subclass
  overriding one overload hides the others, wrappers must forward all of them. Same speed as P.
- **W, weights vector**: `nodeWeights(nodes)` + `basisValues(pos, nodes, weights, out)` (+ both `interpolate`); the operators
  own the cache. Pro: custom methods get caching for free. Con: key needs the method's identity (address, one more lifetime
  restriction), prepared data fixed to a vector of doubles.

## Retention

n weights need 8 n bytes and 8.6 ns * n^2: n = 4097 32 KiB / 0.14 s, n = 65537 0.5 MiB / 37 s. All levels 0 - 12 of one
family: about 0.13 MiB. All n up to 1000 (linear growth): 4 MB after 2.9 s of computing.

## Second round: caching hidden inside `BarycentricFormula` (owner's question)

Owner: caching should be no general concept of interpolation methods; whether weights are computed or cached should be
invisible to the user; the API may change for that.

Cost per 1D call, all threads on the same 6 node sets (`proto/hidden_lookup.cpp`, `hidden-lookup.txt`; mean over n = 3 ... 63):

| threads | weights held by the object | lookup per call, thread-local table in front | lookup per call, locked cache |
|---|---|---|---|
| 1 | 46 ns | 54 ns | 118 ns |
| 16 | 73 ns | 101 ns | 6536 ns |

- **F, the family hands out the method for its node set**: `NodeFamily::getInterpolationMethod(nNodes, includeBoundary)` (as
  `getQuadRule(nNodes, includeBoundary)`) returns `std::shared_ptr<const InterpolationMethod>`. `InterpolationMethod` does not
  change. equi / cheb1 return a `BarycentricFormula` that got its weights from the cache; CC its shared instance (no lookup).
  `getBarycentricFormula()` stays and computes the weights for any nodes. Weights are generated from the family's own
  nodes (bitwise those of the node line; O(n) extra on a miss only). A method is valid for that node set only.
- **T, lookup in every call**: the methods take a node-set object (nodes + family, count, boundary) instead of a span. Needs a
  thread-local table in front of the cache (+8 ns / +28 ns per call), which keeps weights alive after `clear()` until the
  thread's next call; all custom methods must change their signatures.
