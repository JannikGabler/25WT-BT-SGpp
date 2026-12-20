# WP-138: re-design proposal (draft 2, 2026-12-20; agreed with changes, `plan.md` is authoritative)

Draft 2 replaces draft 1's recommendation after the owner's requirements "extensible" and "modular" (P8, P9). Draft 1 is kept below.

## Draft 2

**Three small, independent concepts of the same shape**, instead of one family that does everything. All are stateless: what they need
(nodes, weights) comes as an argument, so none of them knows a cache.

| concept | does | built-in classes |
|---|---|---|
| `NodeFamily` | generates nodes, answers nestedness by counts, names its default rule and method | equidistant, Chebyshev 1 / 2 |
| `QuadRule` | `genWeights(nodes, includeBoundary, out)` | one per family; parity / boundary distinction inside |
| `InterpolationMethod` | `genWeights(nodes, includeBoundary, out)`, `basisValues(x, nodes, weights, out)` | `BarycentricFormula` (generic weights); the Chebyshev variants override `genWeights` only |

`family->getQuadRule()` and `family->getInterpolationMethod()` take no arguments and return an object valid for all node sets of the family
(owner's P4 / P6). One generic value handle (a template, about 15 lines) makes all three usable as plain objects.

**Why not draft 1 (weights as functions of the family):**
- Every new kind of 1D data (weights for a density, derivatives, ...) would add functions to the family: the node layer would know the
  formulas of every operator. The owner rejected the same coupling for `NodeLine` in WP-07.
- "Other rule for the same nodes" would need a subclass per combination, and each would count as another family, so node lines would not be
  shared between them.
- Draft 1's main argument against separate classes (an ownership solution for each hierarchy) does not hold: one handle template serves all.

**Unchanged from draft 1:** plain objects, weights as an argument, one table per grid, no global weight cache, one kernel, owning
cache keys (removes the custom-family bug), boundary rule and counts in one place.

**Custom additions** (`proto/composition_sketch.cpp`, compiles and runs, 1D only): a family that defines only its nodes, a rule and a
method for any nodes, all without a change to the library part. A custom rule or method gets its weights stored in the table without
knowing about it; the WP-07 cache serves the barycentric formula only.

**New compared with draft 1:**
- Nestedness by counts (step 4) is required, not optional: today the `DeltasSparseGrid` throws for every custom growth function.
- Choosing a rule / method independent of the family: proposed as an optional field of the operator options (default: the family's). Open.
- A generic interpolatory rule could be the default rule, so that a custom family needs its nodes only (also useful for Leja). Optional.

**Price:** more classes than draft 1; rough estimate -1000 instead of -1500 lines. A rule can be combined with nodes it does not fit (e.g.
Simpson with Chebyshev nodes): to be documented per rule.

**Limits that stay:** no custom classes written in Python (owner). Growth functions with parameters, weight caches, nestedness: see
`code-overview.md`.

---

# Draft 1 (superseded in: one polymorphic concept, interface table, alternatives A / B)

## Idea in one sentence

The **node family is the only polymorphic concept**: it describes its 1D building blocks (nodes, quadrature weights, interpolation
weights) as plain functions, users pass it as a plain object, and one table per grid holds the resulting numbers.

## For users

```cpp
genInstr.setNodeFamily(ClenshawCurtisNodes());                           // built-in
genInstr.setNodeFamilies({ClenshawCurtisNodes(), EquidistantNodes()});   // per dimension
genInstr.setNodeFamily(PowerNodes(2.0));                                 // custom; no lifetime rules
```
Python: `genInstr.setNodeFamily(pysgpp.ClenshawCurtisNodes())`.

Custom family: one class, no rule / method classes, no getters, no caching calls.

```cpp
class PowerNodes : public NodeFamilyBase {
 public:
  explicit PowerNodes(double p) : p_(p) {}
  void genInnerNodes(std::span<double> out) const override;
  void genQuadWeights(bool includeBoundary, std::span<double> out) const override;
  // optional: genInterpWeights, basisValues, nestedness, equals
 private:
  double p_;
};
```

## Interface (names open)

| member of `NodeFamilyBase` | default | built-in overrides |
|---|---|---|
| `genInnerNodes(out)` | - | all |
| `genQuadWeights(includeBoundary, out)` | - | equi: Simpson / trapezoidal by parity; cheb2: CC / Fejer 2; cheb1: Fejer 1 |
| `genInterpWeights(nodes, includeBoundary, out)` | generic O(n^2) barycentric weights | cheb2 (closed form, fixes the bug), cheb1 (closed form, optional); equi: none |
| `basisValues(x, nodes, weights, out)` | barycentric kernel | none; the extension point for other bases (e.g. splines) |
| nestedness by counts | not nested | equi, cheb2 |
| `equals(other)` | same object | built-ins: same type |

The node count always comes from the span. The quadrature formulas stay as documented free functions in `quadrature_rules`.

`NodeFamily` becomes a small value class (about 20 lines of code): a shared pointer to an immutable `NodeFamilyBase`, implicitly constructed
from any family object, with `->` and `==`. Cache keys hold it, so a cached line keeps its family alive: both halves of the known bug
disappear by construction.

## For the operators

One table class: (dimension, level) -> weights, one row per distinct node set, filled in parallel without barrier (today's
`QuadWeightTable` mechanism). Two uses: quadrature weights, interpolation weights.

```cpp
family->basisValues(x[dim], nodes, weights.row(dim, lvl), out);   // in the tensor-grid loop: one virtual call, as today
```
Both are per-grid operator data, kept through the existing cross-call cache: interpolation on by default (small), quadrature as today.
**No global weight cache**: the WP-07 cache goes. `SGCoreAttributes` answers "boundary at (dim, level)?" and "how many nodes?" in one place.

## What disappears, what is new

- Gone: `QuadRule`, `InterpolationMethod`, their 7 subclasses and getters, the 4 node getters, `BarycentricWeightCache` + key / hash / policy /
  getter, `InterpMethodTable`, the keep-threshold hook, the function-pointer index maps. Goal: also `QuadWeightsPerLevel` (the table must
  then be able to grow; to be prototyped).
- New: the `NodeFamily` value class, one kernel, one table. Rough estimate: -30 to -40 files, -1500 lines.

## Alternatives

| | option | pro | contra |
|---|---|---|---|
| A | **recommended**: weights are functions of the family | fewest concepts; one ownership question; symmetric | a rule is no object any more: "same nodes, other rule" = a subclass of the family |
| B | owner's idea P4 / P6: `getQuadRule()` / `getInterpolationMethod()` without count, distinction inside the rule / method | keeps the thesis' concepts as classes; smaller change | 3 hierarchies, each needing ownership + getters; the method still needs its weights from outside |
| C | today + global cache for quadrature weights | weights shared across grids; small calls a few us faster | adds machinery instead of removing it |

Passing objects: value class (recommended) or `std::shared_ptr<const NodeFamily>` + a templated setter (like `setCTCoeffStrategy`; no new
class, but lists, keys and getters show the pointer).

## Consequences

- **Results**: cc bitwise (offsets 0 - 2), all quadrature bitwise. Interpolation with equi / cheb1: last bits change (shared kernel; cheb1 also
  through the closed form). cc without boundary from level 2: corrected.
- **Performance**: expected neutral; hot loops keep one virtual call and no lock. Slower: a new grid recomputes generic weights (equi,
  custom families), e.g. 151 us at n = 129; large custom sets pay O(n^2) per grid on one thread. To be measured in WP-139.
- **Breaking**: custom families / rules / methods, every `NodeFamily*` in C++ and Python. `perf_problems.hpp` (protected) returns a `NodeFamily*` ->
  a small owner-approved patch.
- **WP-110**: the indicator keeps its own table across refinement steps and evaluates many points per row.
- **Leja**: needs nodes, quadrature weights and nestedness; interpolation works with the defaults. **Dimension-wise offsets**: one function to change.

## Related plan entries

WP-63 absorb (step 4) - WP-60 absorb as far as the shared table gives it - WP-137 drop (the node cache is the only `SharedCache` user left) -
WP-98, WP-112 keep, independent - WP-09, WP-110 enabled - hygiene N, AE done; R mostly.

## Steps (each testable; suggestion: three WPs)

1. WP-139a: fix the cc interpolation without boundary nodes (functional, small, tests against the textbook operator).
2. WP-139b: weights as functions of the family, one kernel, one table; remove rules, methods, weight cache.
3. WP-139b or c: `NodeFamily` as value class, objects instead of getters, owning cache keys, Python.
4. WP-139c: nestedness by counts (custom growth functions for the DSG).
