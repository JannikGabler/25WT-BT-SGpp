"""WP-139d (from WP-139c / WP-139b2, + size checks, linear index, removed functions at the end): Python checks of node families as values: construction, implicit conversion, equality, lifetimes, lists, keys of the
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
assert values(sg.NodeFamily(equi).genDeltaNodes(3, 1)) == [0.25, 0.75]
assert len(cheb1.genDeltaNodes(3, 1)) == 2 and values(equi.genInnerNodes(1)) == [0.5]
assert values(equi.genNodes(3, True)) == [0.0, 0.5, 1.0] and values(equi.genNodes(2, True)) == [0.0, 1.0]
assert sg.NodeFamily(cc).positionsInFinerSet(3, 7) == (1, 3, 5) and cheb1.positionsInFinerSet(3, 9) == (1, 4, 7)
assert cheb1.positionsInFinerSet(3, 7) is None and equi.positionsInFinerSet(0, 3) == ()

# growth functions: values, implicit conversion, equality, parameters, lists
doubling, linear = sg.DoublingGrowth(), sg.LinearGrowth(2, 3)
assert not any(hasattr(sg, n) for n in ("doublingLvl2GPCntFunction", "linearLvl2GPCntFunction"))
assert [doubling.nInnerNodes(l) for l in range(4)] == [1, 3, 7, 15]
assert [sg.GrowthFunction(linear).nInnerNodes(l) for l in range(3)] == [2, 5, 8] and sg.LinearGrowth().nInnerNodes(4) == 5
assert sg.GrowthFunction(linear) == sg.GrowthFunction(sg.LinearGrowth(first=2, step=3))
assert sg.GrowthFunction(linear) != sg.GrowthFunction(sg.LinearGrowth(2)) and sg.GrowthFunction(doubling) != sg.GrowthFunction(linear)
g = sg.CompleteSGGenInstr(2, 3)
assert g.getGrowthFunctionForDim(0) == sg.GrowthFunction(doubling)
g.setGrowthFunction(sg.LinearGrowth(2, 3))
g.setGrowthFunctionForDim(sg.DoublingGrowth(), 1)
assert [f == sg.GrowthFunction(linear) for f in g.getGrowthFunctions()] == [True, False, True]
assert g.nNodes(0, 1) == 7 and g.nNodes(1, 1) == 5
g.setGrowthFunctions([sg.GrowthFunction(doubling), sg.GrowthFunction(sg.LinearGrowth()), sg.GrowthFunction(doubling)])
for bad in (lambda: g.setGrowthFunctions([doubling] * 3), lambda: g.setGrowthFunction(None), lambda: sg.GrowthFunction(),
            lambda: g.setGrowthFunction(lambda lvl: lvl + 1), lambda: g.setGrowthFunction(sg.EquidistantNodes()),
            lambda: g.getGrowthFunctionForDim(3), lambda: sg.DeltasSparseGrid(g)):
    try:
        bad()
    except (TypeError, ValueError, RuntimeError, IndexError, AttributeError) as e:
        print("rejected:", type(e).__name__, str(e).splitlines()[0][:220])
    else:
        raise AssertionError("accepted")
constant = sg.CompleteSGGenInstr(3, 2)  # no level adds nodes: nested
constant.setGrowthFunction(sg.LinearGrowth(3, 0))
one = sg.SourceFunc(lambda x: 1.0)
assert abs(sg.quadrature(one, sg.DeltasSparseGrid(constant)) - sg.quadrature(one, sg.SparseGrid(constant))) < 1e-14
growth = sg.CompleteSGGenInstr(2, 1).getGrowthFunctionForDim(0)
gc.collect()
assert growth.nInnerNodes(2) == 7

# generation instructions: implicit conversion, per dimension, lists need NodeFamily
instr = sg.CompleteSGGenInstr(4, 3)
assert instr.getNodeFamilyForDim(0) == sg.NodeFamily(equi)
instr.setNodeFamily(sg.ClenshawCurtisNodes())
instr.setNodeFamilyForDim(sg.EquidistantNodes(), 1)
assert [f == sg.NodeFamily(cc) for f in instr.getNodeFamilies()] == [True, False, True]
instr.setNodeFamilies([sg.NodeFamily(equi), sg.NodeFamily(cc), sg.NodeFamily(cc)])
assert instr.getNodeFamilyForDim(0) == sg.NodeFamily(equi)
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

# WP-139d, group 1: linear index of a grid-point multi-index, size checks, removed functions
g = sg.CompleteSGGenInstr(3, 2)
g.setGrowthFunctions([sg.GrowthFunction(sg.DoublingGrowth()), sg.GrowthFunction(sg.LinearGrowth())])
tg = sg.SparseGrid(g).getDomainTensorGrid(0).tensorGrid
extents = tg.getGPCntPerDim()
assert extents[0] != extents[1]
for idx in range(tg.nGP()):
    point, mi = tg.getGridPointAndMI(idx)
    assert mi.toLinearIndex(extents) == idx and values(point) == values(tg.getGridPoint(mi.toLinearIndex(extents)))


def rejected(call):
    try:
        call()
    except (RuntimeError, IndexError, ValueError) as e:
        print("rejected:", type(e).__name__, str(e).splitlines()[0][:120])
    else:
        raise AssertionError("accepted")


rejected(lambda: sg.LvlMI([1, 2]).toLinearIndex(sg.LvlMI([3])))
g = sg.CompleteSGGenInstr(2, 3)
g.setDomain([(0.0, 1.0), (-1.0, 1.0), (0.0, 2.0)])
rejected(lambda: g.setDomain([(0.0, 1.0), (-1.0, 1.0)]))
rejected(lambda: g.setNodeFamilies([sg.NodeFamily(cc)] * 4))
rejected(lambda: g.setGrowthFunctions([sg.GrowthFunction(doubling)]))
rejected(lambda: g.setDomainForDim((0.0, 1.0), 3))
rejected(lambda: g.setNodeFamilyForDim(cc, 3))
assert abs(g.getVolumeOfDomain() - 4.0) < 1e-15
fVec = sg.VectorSourceFunc(lambda x: [1.0, 2.0], 2)
for grid in (sg.SparseGrid(g), sg.DeltasSparseGrid(g)):
    for operator in (sg.interpolate, sg.interpolateLinear):
        for func in (f, fVec):
            for point in ([0.5, 0.5], [0.5] * 4):
                rejected(lambda: operator(func, sg.DataVector(point), grid))
        assert abs(operator(sg.SourceFunc(lambda x: 1.0), sg.DataVector([0.5, 0.2, 0.5]), grid) - 1.0) < 1e-10
assert not any(hasattr(sg.SourceFunc, n) for n in ("evaluateNormalizedInPlace", "evaluateNormalizedOutOfPlace"))
assert not any(hasattr(sg.CompleteSGGenInstr, n) for n in ("resize", "getUniqueNodeFamilies"))
assert not hasattr(sg.TensorGrid, "getNeighborsForLinInterpolation")

# WP-139d, group 2: the coefficient strategy is a value, functions removed from the node families
regular = sg.CTCoeffStrategy(sg.RegularCTCoeffStrategy())
g = sg.CompleteSGGenInstr(3, 2)
assert g.getCTCoeffStrategy() == regular and isinstance(g.getCTCoeffStrategy(), sg.CTCoeffStrategy)
g.setCTCoeffStrategy(sg.RegularCTCoeffStrategy())  # implicit conversion
g.setCTCoeffStrategy(regular)
strategy = sg.CompleteSGGenInstr(1, 2).getCTCoeffStrategy()
gc.collect()
assert strategy == regular and sg.SparseGrid(g).getCoreAttributes().getCTCoeffStrategy() == strategy
mis = sg.LvlMIVec(((2, 0), (1, 1)))
expected = sg.CTCoeffMIClosure(mis)
for argument in (sg.RegularCTCoeffStrategy(), regular):
    assert sg.CTCoeffMIClosure(mis, argument) == expected
    assert sg.CTCoeffMIClosure(sg.MIDownwardsClosure(mis), argument) == expected
    growing = sg.CTCoeffMIClosure(2, argument)
    for mi in ((0, 0), (1, 0), (0, 1), (1, 1), (2, 0)):
        growing.insert(mi)
    assert growing.getCoefficients() == (0, -1, 0, 1, 1)
for bad in (lambda: g.setCTCoeffStrategy(None), lambda: g.setCTCoeffStrategy(cc), lambda: sg.CTCoeffStrategy(),
            lambda: sg.CTCoeffMIClosure(2, None)):
    try:
        bad()
    except (TypeError, ValueError, RuntimeError, AttributeError) as e:
        print("rejected:", type(e).__name__, str(e).splitlines()[0][:120])
    else:
        raise AssertionError("accepted")
assert not any(hasattr(sg.CompleteSGGenInstr, n) for n in ("getNewCTCoeffStrategyInstance", "getCTCoeffStrategyCopy"))
assert not any(hasattr(c, n) for c in (sg.NodeFamily, sg.EquidistantNodes) for n in ("genNodesWithBoundary", "genDeltaNodesWithBoundary"))

# WP-139d, group 3: TensorGrid.getGPCntPerDim returns a copy, source functions have one constructor
g = sg.CompleteSGGenInstr(2, 2)
counts = sg.SparseGrid(g).getDomainTensorGrid(0).tensorGrid.getGPCntPerDim()
gc.collect()
assert isinstance(counts, sg.LvlMI) and [counts[i] for i in range(2)] in ([3, 9], [9, 3], [5, 5])
assert abs(sg.SourceFunc(lambda x: x[0] + x[1]).evaluate(sg.DataVector([0.25, 0.5])) - 0.75) < 1e-15
assert values(sg.VectorSourceFunc(lambda x: (x[0], 2.0), 2).evaluate(sg.DataVector([0.25]))) == [0.25, 2.0]
print("OK")
