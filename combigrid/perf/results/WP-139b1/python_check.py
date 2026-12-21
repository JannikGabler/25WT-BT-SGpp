"""WP-139b1: Python checks: SG interpolate with the new option (on / off equal, kept weights in the grid's cache),
quadrature and interpolation tables on one grid, cc without boundary nodes at a high level (accuracy, first call)."""
import math
import time
import pysgpp as sg

f = sg.SourceFunc(lambda x: math.exp(0.7 * sum(x)))
point = sg.DataVector([0.3217, 0.81])
instr = sg.CompleteSGGenInstr(5, 2)
instr.setNodeFamily(sg.getClenshawCurtisNodes())
instr.setLvl2GPCntFunc(sg.doublingLvl2GPCntFunction)
grid = sg.SparseGrid(instr)
on, off = sg.GlobalInterpolationOptions(), sg.GlobalInterpolationOptions()
off.useCrossCallOperatorDataCache = False
assert on.useCrossCallOperatorDataCache
a = sg.interpolate(f, point, grid)
b = sg.interpolate(f, point, grid, off)
assert a == b, (a, b)
names = [e.operatorName for e in grid.getCrossCallOperatorDataCacheEntries()]
assert names == ["interpolate (SparseGrid)"], names
q = sg.QuadratureOptions()
q.useCrossCallOperatorDataCache = True
quad = sg.quadrature(f, grid, q)
assert sg.interpolate(f, point, grid) == a and sg.quadrature(f, grid, q) == quad
print("SG interpolate: kept entries", [e.operatorName for e in grid.getCrossCallOperatorDataCacheEntries()],
      "bytes", grid.getCrossCallOperatorDataCacheBytes())
vf = sg.VectorSourceFunc(lambda x: [math.exp(0.7 * sum(x)), x[0]], 2)
v = sg.interpolate(vf, point, grid)
assert abs(v[0] - a) < 1e-14 and abs(v[1] - 0.3217) < 1e-14

hi = sg.CompleteSGGenInstr(14, 1)
hi.setNodeFamily(sg.getClenshawCurtisNodes())
hi.setLvl2GPCntFunc(sg.doublingLvl2GPCntFunction)
hi.setBoundaryLevelOffset(2 ** 32 - 1)
g1 = sg.SparseGrid(hi)
f1 = sg.SourceFunc(lambda x: math.exp(0.7 * x[0]))
start = time.perf_counter()
err = max(abs(sg.interpolate(f1, sg.DataVector([x]), g1) - math.exp(0.7 * x)) for x in (0.0, 1.0, 0.3217))
print("cc without boundary, level 14: max error %.1e, three calls %.1f ms" % (err, 1e3 * (time.perf_counter() - start)))
assert err < 1e-12
print("OK")
