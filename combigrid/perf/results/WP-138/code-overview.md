# WP-138: planned internals (2026-12-20; agreed; `plan.md` is authoritative)

## Layers (each knows only the ones above it)

1. Concepts: `NodeFamily`, `QuadRule`, `InterpolationMethod`; argument type `NodeSet`; handle template `SharedObject`. No caches, no grids.
2. Node storage: `NodeCache` (as today; keys hold a `NodeFamily`).
3. Grid: `SGCoreAttributes` (+ `includesBoundary(dim, lvl)`, `nNodes(dim, lvl)`), node handler.
4. `misc::NodeWeightTable`: (dim, level) -> weights; knows slots and a generator function, no concept.
5. Operators: choose rule / method (options, else the family's default), build or reuse the table, run the kernel.

`NodeSet` depends on the node cache only through its implementation (fetching nodes on demand).

## Types

- `SharedObject<Base>`: immutable polymorphic object used as a value; implicit construction from any object of a class derived from `Base`;
  `->`, `==` (calls `Base::equals`; only instantiated where used). `using NodeFamily = SharedObject<NodeFamilyBase>;` etc.
- `NodeSet`: size, `includesBoundary()`, `nodes()` (fetched on the first call). Why not a plain span: the DSG quadrature holds no regular
  nodes; fetching them always costs up to 11 % of the first call on cc d2 (0.24 of 2.07 ms at L12, 13 of 137 ms at L18; 0.1 - 0.7 % on
  the d3 / d5 cases; `proto/dsg_regular_lines.txt`). No built-in rule needs them.
- `NodeWeightTable` = `QuadWeightTable` with the generator as a parameter: one row per distinct (unit line, boundary choice), largest first,
  `omp for nowait`, waiting only for a row under computation.

## Per-call rule / method

Field in the operator options (`std::optional<QuadRule>` / `std::optional<InterpolationMethod>`; hidden in Python). The table of an override is
built for the call and not kept in the grid; the kept table always belongs to the defaults. Repeated calls with an expensive override: use a
family with that default.

## Checked

SWIG 4.4 with the handle as template alias: objects, `==`, lists of explicit handles, hidden option field
(`proto/swig_template_handle.txt`). A trailing `requires` on a member does not parse in SWIG; `%ignore`
only the C++ template constructor (`Shared(T)`), otherwise the implicit conversion is lost.

## To be prototyped in the implementing WP

- The refinement indicator keeps weights while levels are added: the table must take over rows (replaces `QuadWeightsPerLevel`).
- `getQuadRule()` / `getInterpolationMethod()` return values: built-ins return copies of one static handle (no allocation per dimension).

## Weight caches later (owner's condition for decision 2)

Not built now, but prepared: a cache is a **rule (or method) that wraps another one**, as `CachedSourceFunc` wraps a function:
`quadrature(f, grid, {.rule = CachedQuadRule(ExpensiveRule())})`, or a family returns it as its default. No change to tables or operators
(`proto/extension_points.cpp`: 8 concurrent grids x 3 node sets -> 3 instead of 24 computations, about 20 lines on `misc::SharedCache`).
Needed from the start:
- weights are computed only through `genWeights(const NodeSet&, out)`;
- `NodeSet` is identifiable: family handle (keeps the family alive), inner count, boundary choice, `==`; so it can be a cache key;
- `misc::SharedCache` stays (one user for now); WP-137 stays open.
One cache per wrapper object: its key needs no rule identity, and it dies with its last user.

## Nestedness (replaces "default: not nested"; owner's note)

One virtual of the family: positions of the nodes of a coarser set in a finer set, or "not nested". **Default: compare the nodes themselves**
(absolute tolerance, a few units of round-off), so it holds for every family and growth without help. Equidistant and cheb2 override it with
the arithmetic rule (no second node generation). Delta nodes = the finer set's nodes without a match. The DSG asks for the pairs of
consecutive levels it really uses, when it builds its nodes.
Checked (`proto/nestedness_by_nodes.txt`): 7 growths x 4 families, e.g. tripling, changing ratios, repeated counts (1 3 3 7 7 7 15),
and a sequence family that is nested for every growth. cheb1 is nested for 1 3 9 27, which the arithmetic default would have missed (today: exception).
Matched nodes differ by at most 2.2e-16; cc gaps at level 20: 1.7e-12. To be tested on whole grids: levels without new nodes, levels where
only the boundary nodes are new.
Limits that stay: one node set per family object and count (other sequences = a parameter of the family); the set with boundary = inner set
plus 0 and 1 (no Gauss-Lobatto, WP-90).

## Growth functions with parameters

**Superseded**: the owner chose a class hierarchy with the same handle (`plan.md`). Earlier idea:

Value class instead of the function pointer, constructible from a plain function, a lambda or a functor, called like a function (about
20 lines). Existing code (`setLvl2GPCntFunc(doublingLvl2GPCntFunction)`, `f(lvl)`) stays as it is. Equal: the same plain function or a copy of
the same object; two equal lambdas count as different (grids compare unequal, nothing else). Call 5.7 instead of 4.1 ns, a few calls per (dim, level).
Not checked: the Python binding of the two built-in functions (today hand-written function-pointer typemaps).

## Reasons for dropping the global barycentric weight cache (decision 2)

- Its purpose was O(n^2) weights recomputed per tensor grid, dimension and call. The kept per-grid table removes that as well: once per grid.
- A cache key would now need node set **and** method; identity and lifetime of both (the custom-family bug) come back. The table is indexed
  by (dim, level): no key, no lock, no lifetime rule.
- It serves one formula; the table serves every rule and method, custom ones included.
- Built-in families barely need it: cheb2 closed form; cheb1 closed form possible; equi is usable up to about level 4 (33 nodes: 11 us).
- Lost: sharing between grids and across refinement steps (a step clears the grid's data). Matters for custom families with many nodes and
  no closed form: about 9 ms per new grid at n = 1025, 0.14 s at 4097 (8.6 ns * n^2, one thread). Such a method can keep its own data.
- SG `interpolate` then keeps a table in the grid (new): one double per node of every distinct row.
- Also lost: parallel computation within one large set (WP-07: first calls up to 1.35x slower at 16 threads without it).
