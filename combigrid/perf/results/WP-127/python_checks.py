# WP-127 Python checks (run with the repo .venv, LD_LIBRARY_PATH=lib, PYTHONPATH=lib:lib/pysgpp):
# step-wise refinement equals a fresh grid of the refined set (the incremental re-sort is
# invisible from Python), and the closure type still works.
import pysgpp

gen = pysgpp.CompleteSGGenInstr(0, 4)
gen.setNodeFamily(pysgpp.getClenshawCurtisNodes())
gen.setBoundaryLevelOffset(1)
grid = pysgpp.SparseGrid(gen)
f = pysgpp.SourceFunc(lambda x: sum(v * v for v in x))
indicator = pysgpp.DimAdaptRefQuadGainIndicator(f)
for step in range(6):
    criteria = pysgpp.DimAdaptRefCriteria()
    criteria.maxBulk = 8
    criteria.maxTensorGrids = 25
    criteria.maxEvaluations = 4000  # bounds the Python evaluations
    grid.refine(indicator, criteria)
    closure = grid.getCTCoeffMIClosure()
    mis = pysgpp.LvlMIVec([list(closure.getMI(i)) for i in range(closure.size())])
    fresh_gen = pysgpp.MIVecSGGenInstr(mis)
    fresh_gen.setNodeFamily(pysgpp.getClenshawCurtisNodes())
    fresh_gen.setBoundaryLevelOffset(1)
    fresh = pysgpp.SparseGrid(fresh_gen)
    assert grid == fresh, step
    assert pysgpp.quadrature(f, grid) == pysgpp.quadrature(f, fresh)
print("WP-127 python checks OK,", grid.getCTCoeffMIClosure().size(), "multi-indices")
