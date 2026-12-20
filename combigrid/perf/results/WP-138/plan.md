# Re-design of node families, quadrature rules and interpolation methods: plan

Status: **agreed with the owner** (2026-12-20). Names not used in the owner's decisions may still be adjusted.
Reasons and numbers: `analysis.md`, `proposal.md` (draft 2), `code-overview.md`; decisions: `decisions.md`; prototypes: `proto/`.
Paths relative to `combigrid/src/sgpp/combigrid/` unless they start with `combigrid/`. Code state: commit 43671da60.

## 1. Goals

Lighter code for users, callers and the concepts themselves; extensible (custom families, rules, methods, growths in C++); modular.
Performance neutral. Not a goal: custom classes in Python.

## 2. Target design

### Concepts (no caches, no grids)

```cpp
template <typename Base> class SharedObject;        // immutable polymorphic object used as a value:
                                                    // implicit from any class derived from Base; ->, ==
using NodeFamily = SharedObject<NodeFamilyBase>;    // likewise QuadRule, InterpolationMethod

class QuadRuleBase {
  virtual void genWeights(const NodeSet& set, std::span<double> out) const = 0;
};
class InterpolationMethodBase {
  virtual void genWeights(const NodeSet& set, std::span<double> out) const = 0;
  virtual void basisValues(double x, std::span<const double> nodes, std::span<const double> weights,
                           std::span<double> out) const = 0;
};
class NodeFamilyBase {
  virtual void genInnerNodes(std::span<double> out) const = 0;             // count = out.size()
  virtual QuadRule getQuadRule() const = 0;                                // valid for all node sets of the family
  virtual InterpolationMethod getInterpolationMethod() const;              // default: BarycentricFormula
  virtual std::optional<std::vector<GPCntType>> positionsInFinerSet(GPCntType nInner, GPCntType nInnerFiner) const;
  virtual void genDeltaNodes(GPCntType nInner, GPCntType nInnerOfCoarserSet, std::span<double> out) const;
  virtual bool equals(const NodeFamilyBase& other) const;                  // default: same object
};
```

- All objects are stateless or immutable and may be called concurrently.
- `NodeSet`: family (handle), inner count, boundary choice, `size()`, `nodes()`, `==`. `nodes()` takes the line from the `NodeCache` on the
  first call only, so a rule that needs counts only never causes nodes to be generated.
- Built-in families: `EquidistantNodes`, `FirstTypeChebyshevNodes`, `SecondTypeChebyshevNodes`, alias `ClenshawCurtisNodes`. `equals` = same
  type. Their getters return copies of one static handle (no allocation per dimension).
- Built-in rules, one class per family, distinction inside: equidistant (Simpson / trapezoidal by parity), second type (Clenshaw-Curtis /
  Fejer 2 by boundary), first type (Fejer 1). The formulas and their documentation stay, as functions.
- Built-in methods: `BarycentricFormula` (generic O(n^2) weights; used for equidistant nodes) and subclasses for both Chebyshev families that
  override `genWeights` only. Second type: with boundary (-1)^i, halved at the ends; without (-1)^i sin^2(theta_i). First type: without
  boundary (-1)^i sin(theta_i); with boundary (-1)^i / (m sin(theta_i)) for the m inner nodes, 1/2 at the ends (signs alternating).
  **Equidistant nodes keep the generic weights**: closed-form ones are better up to level 4 but make the (already useless) results from
  level 5 on up to about 370x worse (`proto/closed_form_end_to_end.txt`).
- One kernel for `basisValues`: trivial cases as today, w_i / (x - x_i), times the inverse of their sum (`proto/unified_kernel.cpp`).

### Grid and operators

- `SGCoreAttributes` stores `NodeFamily` values and answers `includesBoundary(dim, lvl)` and `nNodes(dim, lvl)`; every other place asks it.
- `NodeLineKey` holds a `NodeFamily`: a cached line keeps its family alive. Hash: counts and interval only. The per-family keep threshold
  (`getSuggestedNodeCacheKeepThreshold`) is removed. Together this removes both halves of the known custom-family bug.
- `misc::NodeWeightTable` (from `QuadWeightTable`): one row per distinct (unit line, boundary choice); the weight function is passed in;
  largest row first, `omp for nowait`, waiting only for a row under computation. Users: SG quadrature, SG / DSG interpolation, DSG quadrature.
- An operator fetches its table once at the start of a call. The table is kept in the grid for later calls through the existing cross-call
  cache (until tensor grids are added by `refine`, the cache is cleared or the grid is destroyed): interpolation on by default (new option for SG `interpolate`),
  SG quadrature off by default as today (the call then builds and drops it), DSG operators on as today.
- Storage: no new grid attribute; the table is an entry of the existing `SparseGridBase::crossCallOperatorDataCache_`, obtained through
  `tools::cross_operator_call::getOperatorData`. **Pitfall**: entries are identified by (type, descriptor key) and every key is "" today; with one
  table type for both operators, quadrature and interpolation need different keys, else one silently gets the other's weights.
- Per call: optional `rule` / `method` field in the operator options (default: the family's; hidden in Python). Such a table is built for
  the call and never kept in the grid.
- `BarycentricWeightCache` and everything around it is removed.

### Weight caches later (prepared, not built)

A cache is a rule or method that wraps another one, like `CachedSourceFunc` (`proto/extension_points.cpp`). Therefore: weights are computed only
through `genWeights(NodeSet, out)`, `NodeSet` can be a cache key, `misc::SharedCache` stays.

### Nestedness

- `positionsInFinerSet(n, nFiner)`: where the n nodes are in the finer set, or "not nested". Default: compare the nodes (absolute tolerance
  4e-15). Equidistant and second type override it: nested iff (n + 1) divides (nFiner + 1), position (i + 1) * ratio - 1.
- `genDeltaNodes`: nodes of the finer set without a match. Default from the positions; equidistant and second type keep their direct
  generators (no second generation; WP-90).
- The `DeltasSparseGrid` checks, per dimension, every pair of consecutive levels 0 ... maximum level of that dimension when it builds its nodes (construction and `refine`); the message names
  dimension, level and counts. Consecutive pairs are enough (subset is transitive). Decreasing counts are an error.
- One shared helper builds the delta order per level: the order of the previous level mapped by the positions, then the new nodes. It replaces
  the loops in `comp1DWeights` and `DSGGlobalInterpIndex::addRowsOfDim`.
- Removed: `isNested(growth)`, `getNodeIdxMapBetweenLvls`, `getNodeIdxMapFromDeltaTGLvlToRegularLvl`, `NodeIdxLvlMapFunc`,
  `areNodesOfAllDimsNested`.
- Limits (owner: accepted): one node set per family object and count; the set with boundary = inner set plus 0 and 1.

### Growth functions

Fourth concept of the same shape (owner; replaces the function pointer `Lvl2GPCntFunc`; renamed because the old name is long):

```cpp
class GrowthFunctionBase {
  virtual GPCntType nInnerNodes(LvlType lvl) const = 0;         // inner nodes, without 0 and 1
  virtual bool equals(const GrowthFunctionBase& other) const;   // default: same object
};
using GrowthFunction = SharedObject<GrowthFunctionBase>;
```

- Built-in: `DoublingGrowth` (2^(l+1) - 1) and `LinearGrowth(first = 1, step = 1)` (first + step * l; the defaults are today's linear
  function); `equals` = same type and parameters. Parameters are fixed when the object is created; a grid knows no parameters.
- Core attributes: `setGrowthFunction`, `setGrowthFunctionForDim`, `setGrowthFunctions` and the matching getters replace the
  `...Lvl2GPCntFunc...` ones; `doublingLvl2GPCntFunction` / `linearLvl2GPCntFunction` are removed.
- No lambdas (accepted price); a wrapper class for callables could be added later without breaking anything.
- Python: bound like the node families; the function-pointer typemaps and `%callback` in `Functions.i` go.
- The documentation says "inner nodes" (today's formulas in the header are wrong, hygiene R).
- The earlier idea of a value class for callables (`proto/growth_value_class.cpp`, `proto/swig_growth/`) is superseded.

## 3. What changes for results and users

- Bitwise unchanged: quadrature of all built-in families; interpolation with cc nodes with boundary.
- Changed on purpose: cc interpolation on levels without boundary nodes (bug fix, 139a). Last bits: equidistant and first-type interpolation.
- Breaking (C++): custom families / rules / methods; `NodeFamily*` -> `NodeFamily`; getters -> objects; `InterpolationMethod::interpolate` removed
  (no operator uses it). Python: `pysgpp.ClenshawCurtisNodes()` instead of the getter; lists need explicit `NodeFamily(...)`.
- 139c: `setLvl2GPCntFunc(doublingLvl2GPCntFunction)` -> `setGrowthFunction(DoublingGrowth())` (C++ and Python); protected files with the growth
  function (second patch): `perf_problems.hpp`, `multiindex_vector_benchmark.cpp`.
- Protected files with a family getter (owner applies patches and rehashes): `combigrid/benchmarks/perf/perf_problems.hpp` (returns a pointer) and,
  one line each, `bachelor_thesis/comparison/{sin_example,uq_electron_beam}_template.cpp`, `dsg_quadrature/template_complete_dsg_quadrature.hpp`,
  `quadrature/template_complete_sg_quadrature.hpp`, `multiindex_vector/multiindex_vector_benchmark.cpp` (all under `combigrid/benchmarks/`).

## 4. Work packages

### WP-139a: cc interpolation without boundary nodes (bug fix, functional)

- Today `SecondTypeChebyshevNodes::getInterpolationMethod` ignores `includeBoundary`; wrong from level 2 on at offsets >= 3 or without boundary.
- Fix in today's architecture: `getBarycentricFormula(*this, nNodes, false)` for sets without boundary. At offset 2 last bits may change.
- Tests: extend the oracle comparison (`tests/operators/textbook_operators_test.cpp`) to offset 3 and "no boundary", SG and DSG, scalar and
  vector; polynomial exactness per level (`proto/inner_cc_interpolation.cpp`).
- Judge: refcheck unchanged (no reference case has offset >= 2); `ab e2e '^interp/'` neutral.

### WP-139b: concepts, handle, weight table (refactoring)

1. `SharedObject`, `NodeSet`; rules and methods with the new interface; one kernel; closed-form Chebyshev weights.
2. `NodeWeightTable`; SG / DSG interpolation and quadrature on it; remove `InterpMethodTable` and the barycentric weight cache.
3. Family as value: core attributes, cache keys, node handler; remove getters and keep-threshold hook; protected patches.
4. Options with rule / method. 5. Refinement indicator on the table (below). 6. Python, examples, docs.
- A natural session break is after step 2.
- To prototype first: the refinement indicator keeps its weights while levels are added, so the table must take over rows. If that gets
  complicated, keep `QuadWeightsPerLevel` and report it.
- Tests: pin before the change: all operators, offsets 0 - 3 and none, mixed families, 1 / 16 threads. New: each extension point (custom family with
  nodes + rule only, custom rule, custom method, per-call override), both bug reproducers of WP-136 (`results/WP-136/proto/`; the second under
  ASan), exceptions from `genWeights` inside the parallel region, `NodeSet` generates no nodes for built-in rules, `quadrature` and
  `interpolate` in both orders on one `SparseGrid` with both tables kept (different cache keys).
- Judge: full e2e; micro `quad/`, `interp/`, `quadrule/`, `node_storage/`, `gen/` at 1 and 16 threads (`OPENBLAS_NUM_THREADS=1`). Watch: tiny grids,
  `quad/sg/cc*/b0/d2/L20` (no barrier before the tensor-grid loop), first-type cases, generation at d = 100 (shared pointers in keys).

### WP-139c: nestedness and growth functions (feature + clean-up)

1. `positionsInFinerSet`, default and overrides; delta nodes; DSG check; shared delta order. 2. `GrowthFunction` instead of `Lvl2GPCntFunc`,
   incl. the rename (about 400 mechanical places, most in tests), Python, examples, docs, protected patches.
- Tests: the 43 combinations of `proto/unusual_growths.cpp` (all equal to the SG within round-off with today's operators), among them levels
  without new nodes and with new boundary nodes only; non-nested growths throw; DSG `refine` with a custom growth; changed `delta_node_families_test`.
- Judge: refcheck bitwise; `ab e2e '^(expensive/)?(quad|interp|interplin)/dsg/'`, `'^refine/dsg'`; micro `gen/`.

### WP-139d: simplification review of the complete module (owner)

After a - c: go through the whole module for code that became unnecessary or simpler. First a list for the owner, then the agreed changes. Known candidates:
`CTCoeffStrategy` on `SharedObject` (today `shared_ptr` + `clone` + comparison by `typeid`); `DSGQuadIndex` and `DSGGlobalInterpIndex`
(both = weights or methods in delta order + trie); `SharedCache` with one user; unused `SGCoreAttributes::resize` and
`getUniqueNodeFamilies`; contexts and scratches that only pass data on; stale comments and docs.

Order: a, b, c, d, then WP-110. Each WP is acceptable on its own.

## 5. Related entries of PLAN.md

WP-63: absorbed by 139c (its extra growth 1, 3, 5, 9 = a small class now). WP-60: mostly absorbed by 139b (shared rows for the DSG). WP-137: keep, low.
WP-98, WP-112: keep, independent. WP-09, WP-110: enabled (weights per (dim, level) once, many points). Leja: a family with nodes and a rule.
Dimension-wise boundary offsets: one function to change. Hygiene: N and AE done by 139b, R by 139b / c.

## 6. Risks

| risk | handling |
|---|---|
| Scope of 139b | session break after step 2; every step keeps the tests green |
| Hidden cost of handles and tables on tiny grids | micro cases first; static handles; kept table |
| Generic weights once per grid instead of global; no parallel computation within one set | affects custom families with > 1000 nodes; wrapper cache later |
| A rule combined with unsuitable nodes | documented per rule |
| DSG `refine` reaching a level that is not nested | exception; the grid may then only be destroyed (as for other errors) |
