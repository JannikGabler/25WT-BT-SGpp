# WP-106 Python checks: the built-in refinement indicators are C++ only until WP-107 (not wrapped);
# the module still loads and the operators work as before.
import pysgpp

for name in ("DimAdaptRefQuadGainIndicator", "DimAdaptRefNewPointsIndicator", "DimAdaptRefTGPointCountIndicator",
             "DimAdaptRefCompositeProductIndicator"):
    assert not hasattr(pysgpp, name), name

instr = pysgpp.CompleteSGGenInstr(3, 2)
grid = pysgpp.SparseGrid(instr)
assert hasattr(grid, "refine")
q = pysgpp.quadrature(pysgpp.SourceFunc(lambda x: x[0] * x[1]), grid)
assert abs(q - 0.25) < 1e-12, q
print("WP-106 python checks passed")
