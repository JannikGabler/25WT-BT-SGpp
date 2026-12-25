"""WP-129: the bindings of estimateOutputMagnitudes and relativeMaxNorm. Usage: python_checks.py <output of cpp_reference>."""
import sys

import pysgpp as sg


def func(x):
    a, b = 1.0 + x[0] * x[0], 1.0 + 0.5 * x[1]
    return [a * a * a * b, -1e-6 * (b * b * b * b + x[2]), 0.0]


def raises(exception, call):
    try:
        call()
    except exception as e:
        return str(e) or True
    raise AssertionError(f"{exception.__name__} expected")


reference = {line.split()[0]: line.split()[1:] for line in open(sys.argv[1])}
values = lambda name: [float.fromhex(v) if "0x" in v else float(v) for v in reference[name]]
f = sg.VectorSourceFunc(func, 3)
domain = [(-1.0, 2.0)] * 3

magnitudes = sg.estimateOutputMagnitudes(f, domain)
assert isinstance(magnitudes, tuple) and list(magnitudes) == values("magnitudes"), magnitudes
assert list(sg.estimateOutputMagnitudes(f, domain, 10)) == values("magnitudes10")
norm = sg.relativeMaxNorm(magnitudes)
assert [norm([1.0, 1e-6, 0.5]), norm([0.0, 0.0, 0.5])] == values("norm")


def run(name, grid_type, gain):
    instr = sg.CompleteSGGenInstr(0, 3)
    instr.setDomain((-1.0, 2.0))
    instr.setNodeFamily(sg.ClenshawCurtisNodes())
    instr.setGrowthFunction(sg.DoublingGrowth())
    instr.setBoundaryLevelOffset(1)
    grid = grid_type(instr)
    gain.setOutputNorm(norm)
    c = sg.DimAdaptRefCriteria()
    c.maxBulk, c.maxEvaluations, c.absTolerance, c.outputNorm = 8, 3000, 1e-9, norm
    s = grid.refine(gain, c)
    got = [s.nMI, s.requestedPoints, *s.errorEstimate, s.errorEstimateNorm, s.maxRankingValue]
    assert got == values(name), (name, got, values(name))


quad = sg.DimAdaptRefQuadGainIndicator(f)
run("quad", sg.SparseGrid, quad)
run("interp", sg.SparseGrid, sg.DimAdaptRefInterpGainIndicator(f))
run("dsg", sg.DeltasSparseGrid, sg.DimAdaptRefInterpGainIndicator(f))

# Magnitudes from a pilot call (signs do not matter); a DataVector is not iterable from Python
integral = quad.getIntegral()
sg.relativeMaxNorm([integral[k] for k in range(3)])

# Cached functions, exceptions of the callable, invalid arguments
try:
    cached = sg.CachedVectorSourceFunc(func, 3)
    assert sg.estimateOutputMagnitudes(cached, domain) == magnitudes
    assert cached.statistics().entries == 64
except RuntimeError as e:
    print("no cache in this build:", e)


def failing(x):
    raise KeyError("raised by the callable")


raises(KeyError, lambda: sg.estimateOutputMagnitudes(sg.VectorSourceFunc(failing, 1), domain))
raises(ValueError, lambda: sg.estimateOutputMagnitudes(sg.VectorSourceFunc(func, 2), domain))
raises(RuntimeError, lambda: sg.estimateOutputMagnitudes(f, []))
raises(RuntimeError, lambda: sg.estimateOutputMagnitudes(f, domain, 0))
raises(RuntimeError, lambda: sg.relativeMaxNorm([]))
raises(RuntimeError, lambda: sg.relativeMaxNorm([1.0, float("nan")]))
raises(RuntimeError, lambda: norm([1.0]))
raises(TypeError, lambda: sg.estimateOutputMagnitudes(func, domain))
print("all checks passed")
