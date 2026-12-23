"""WP-139b2: Python checks of node families as values: construction, implicit conversion, equality, lifetimes, lists, keys of the
node cache, operators, refinement; the per-call rule / method options are hidden."""
import gc
import math
import pysgpp as sg


def values(vector):  # DataVector -> list (iterating it directly has no end check)
    return [vector[i] for i in range(len(vector))]


cc, equi, cheb1 = sg.ClenshawCurtisNodes(), sg.EquidistantNodes(), sg.FirstTypeChebyshevNodes()
assert sg.ClenshawCurtisNodes is sg.SecondTypeChebyshevNodes
assert sg.NodeFamily(cc) == sg.NodeFamily(sg.SecondTypeChebyshevNodes())
assert sg.NodeFamily(cc) != sg.NodeFamily(equi) and sg.NodeFamily(equi) != sg.NodeFamily(cheb1)
assert not hasattr(sg, "getClenshawCurtisNodes")

# methods on the family object and on the value
assert values(equi.genNodes(3, False)) == [0.25, 0.5, 0.75] == values(sg.NodeFamily(equi).genNodes(3, False))
assert values(sg.NodeFamily(equi).genDeltaNodesWithoutBoundary(3, 1)) == [0.25, 0.75]
assert sg.NodeFamily(cc).isNested(sg.doublingLvl2GPCntFunction) and not cheb1.isNested(sg.doublingLvl2GPCntFunction)

# generation instructions: implicit conversion, per dimension, lists need NodeFamily
instr = sg.CompleteSGGenInstr(4, 3)
assert instr.getNodeFamilyForDim(0) == sg.NodeFamily(equi)
instr.setNodeFamily(sg.ClenshawCurtisNodes())
instr.setNodeFamilyForDim(sg.EquidistantNodes(), 1)
assert [f == sg.NodeFamily(cc) for f in instr.getNodeFamilies()] == [True, False, True]
instr.setNodeFamilies([sg.NodeFamily(equi), sg.NodeFamily(cc), sg.NodeFamily(cc)])
assert instr.getNodeFamilyForDim(0) == sg.NodeFamily(equi) and len(instr.getUniqueNodeFamilies()) == 2
for bad in (lambda: instr.setNodeFamilies([sg.ClenshawCurtisNodes()] * 3), lambda: instr.setNodeFamily(None),
            lambda: sg.NodeFamily(None), lambda: sg.NodeFamily(), lambda: instr.setNodeFamily(3)):
    try:
        bad()
    except (TypeError, ValueError, RuntimeError, AttributeError) as e:
        print("rejected:", type(e).__name__, str(e).splitlines()[0][:90])
    else:
        raise AssertionError("accepted")
try:
    instr.getNodeFamilyForDim(3)
except (RuntimeError, IndexError) as e:
    print("rejected:", type(e).__name__, e)
assert instr.includesBoundary(0, 0) and instr.nNodes(0, 2) == 9
instr.setBoundaryLevelOffset(1)
assert not instr.includesBoundary(0, 0) and instr.nNodes(0, 0) == 1

# values do not depend on the objects they came from
family = sg.CompleteSGGenInstr(2, 1).getNodeFamilyForDim(0)
gc.collect()
assert values(family.genNodes(1, True)) == [0.5]

# node cache keys
cache = sg.NodeCache()
key = sg.NodeLineKey(sg.ClenshawCurtisNodes(), 7)
assert key == sg.NodeLineKey(sg.NodeFamily(cc), nInnerNodes=7) and hash(key) == hash(sg.NodeLineKey(cc, 7))
assert key != sg.NodeLineKey(equi, 7) and key.nodeFamily == sg.NodeFamily(cc)
line = cache.getLine(key)
lines = cache.getLines([key, sg.NodeLineKey(equi, 3, 1)])
assert values(lines[0].nodes(True)) == values(line.nodes(True)) and values(lines[1].nodes(False)) == [0.25, 0.75]
del key, cache
gc.collect()
assert line.key().nodeFamily == sg.NodeFamily(cc)

# operators on both grids, options, refinement
for options, name in ((sg.QuadratureOptions, "rule"), (sg.DeltasSparseGridQuadratureOptions, "rule"),
                      (sg.GlobalInterpolationOptions, "method")):
    assert hasattr(options(), "useCrossCallOperatorDataCache") and not hasattr(options(), name)
f = sg.SourceFunc(lambda x: math.exp(0.3 * sum(x)))
exact = ((math.exp(0.3) - 1) / 0.3) ** 3
for families, tol in (((cc, cc, cc), 1e-6), ((equi, cc, equi), 1e-6)):
    g = sg.CompleteSGGenInstr(5, 3)
    g.setNodeFamilies([sg.NodeFamily(n) for n in families])
    for grid in (sg.SparseGrid(g), sg.DeltasSparseGrid(g)):
        assert abs(sg.quadrature(f, grid) - exact) < tol
        assert abs(sg.interpolate(f, sg.DataVector([0.2, 0.6, 0.9]), grid) - math.exp(0.3 * 1.7)) < 1e-6
        assert grid.getCoreAttributes().getNodeFamilyForDim(1) == sg.NodeFamily(cc)
start = sg.CompleteSGGenInstr(1, 3)
start.setNodeFamily(sg.ClenshawCurtisNodes())
grid = sg.SparseGrid(start)
gain = sg.DimAdaptRefQuadGainIndicator(f)
criteria = sg.DimAdaptRefCriteria()
criteria.maxEvaluations = 5000
stats = grid.refine(gain, criteria)
assert stats.addedTensorGrids > 0 and abs(gain.getIntegral()[0] - exact) < 1e-10
print("OK")
