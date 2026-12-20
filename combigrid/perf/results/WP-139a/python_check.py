"""WP-139a: interpolate with Clenshaw-Curtis nodes without boundary nodes from Python (SG, DSG vs. textbook)."""
import math
import pysgpp as sg

f = sg.SourceFunc(lambda x: x[0] ** 3 - 0.3 * x[0] * x[1] ** 2)
point = sg.DataVector([0.3217, 0.81])
exact = 0.3217 ** 3 - 0.3 * 0.3217 * 0.81 ** 2
for offset in (0, 3, 2 ** 32 - 1):
    instr = sg.CompleteSGGenInstr(5, 2)
    instr.setNodeFamily(sg.getClenshawCurtisNodes())
    instr.setLvl2GPCntFunc(sg.doublingLvl2GPCntFunction)
    instr.setBoundaryLevelOffset(offset)
    grid, deltas = sg.SparseGrid(instr), sg.DeltasSparseGrid(instr)
    errors = [abs(v - exact) for v in (sg.interpolate(f, point, grid), sg.interpolate(f, point, deltas),
                                       sg.textbookInterpolate(f, point, grid))]
    print("offset", offset, "errors SG / DSG / textbook:", *("%.1e" % e for e in errors))
    assert max(errors) < 1e-13
