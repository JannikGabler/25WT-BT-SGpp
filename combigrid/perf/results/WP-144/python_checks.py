"""WP-144: the tolerance rule and relToleranceReference through the bindings. Usage: python_checks.py <output of cpp_reference>."""
import sys

import pysgpp as sg


def func(x):
    return (x[0] + 0.5 * x[1] + 0.25 * x[2]) * (1.0 + x[0]) * (2.0 + x[1] * x[1])


reference = {line.split()[0]: [float.fromhex(v) if "0x" in v else float(v) for v in line.split()[1:]] for line in open(sys.argv[1])}
f = sg.SourceFunc(func)
quad, interp = sg.DimAdaptRefQuadGainIndicator(f), sg.DimAdaptRefInterpGainIndicator(f)


def run(name, grid_type, gain, rel, absolute, minimum):
    instr = sg.CompleteSGGenInstr(0, 3)
    instr.setDomain((-1.0, 1.0))
    instr.setNodeFamily(sg.ClenshawCurtisNodes())
    instr.setBoundaryLevelOffset(1)
    grid = grid_type(instr)
    c = sg.DimAdaptRefCriteria()
    c.relTolerance, c.absTolerance, c.minTensorGrids, c.maxBulk, c.maxEvaluations = rel, absolute, minimum, 4, 20000
    s = grid.refine(gain, c)
    got = [s.stopReason, s.nMI, s.requestedPoints, s.errorEstimateNorm, s.rootErrorNorm, s.relToleranceReference]
    assert got == reference[name], (name, got, reference[name])
    return s


for name, grid_type, gain in (("quad", sg.SparseGrid, quad), ("interp", sg.SparseGrid, interp), ("dsg", sg.DeltasSparseGrid, interp)):
    s = run(name, grid_type, gain, 1e-6, 0.0, 0)
    assert s.stopReason == sg.DimAdaptRefStopReason_Tolerance and s.addedTensorGrids > 3 and s.rootErrorNorm == 0.0
    assert 0.0 < s.relToleranceReference and s.errorEstimateNorm <= 1e-6 * s.relToleranceReference
assert run("absolute", sg.SparseGrid, quad, 1e-6, 1e-9, 0).addedTensorGrids == 0
assert run("min", sg.SparseGrid, quad, 1e-6, 1e-9, 1).addedTensorGrids > 3
print("all checks passed")
