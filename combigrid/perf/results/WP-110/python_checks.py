# WP-110 Python checks: DimAdaptRefInterpGainIndicator in Python (results == C++ bitwise, points, keep-alive, exceptions).
# Usage (repo root, pysgpp built with SG_PYTHON=1): .venv/bin/python combigrid/perf/results/WP-110/python_checks.py <cpp_reference>
import gc
import math
import subprocess
import sys

import pysgpp


def func(x):
    return math.exp(x[0]) * (1.0 + x[1] * x[1]) + 0.5 * x[2]


def grid(cls, family, n_dim=3):
    instr = pysgpp.CompleteSGGenInstr(0, n_dim)
    instr.setDomain((-1.0, 2.0))
    instr.setNodeFamily(family)
    instr.setGrowthFunction(pysgpp.DoublingGrowth())
    instr.setBoundaryLevelOffset(1)
    return cls(instr)


def criteria():
    c = pysgpp.DimAdaptRefCriteria()
    c.maxBulk = 8
    c.maxEvaluations = 3000
    return c


def run(name, gain, cls, family):
    g = grid(cls, family)
    for _ in range(2):
        s = g.refine(gain, criteria())
    return name, [s.nMI, s.requestedPoints] + list(s.errorEstimate)


f = pysgpp.SourceFunc(func)
v = pysgpp.VectorSourceFunc(lambda x: [func(x), 1e-3 * x[2] * x[2]], 2)
points = [pysgpp.DataVector([0.1, 0.2, 0.3]), pysgpp.DataVector([1.5, -0.7, 0.9])]
vector_gain = pysgpp.DimAdaptRefInterpGainIndicator(v)
vector_gain.setOutputNorm(pysgpp.weightedMaxNorm([1.0, 1e3]))
CC, Equi, Cheb1 = pysgpp.ClenshawCurtisNodes(), pysgpp.EquidistantNodes(), pysgpp.FirstTypeChebyshevNodes()
results = dict([
    run("scalar", pysgpp.DimAdaptRefInterpGainIndicator(f), pysgpp.SparseGrid, CC),
    run("points", pysgpp.DimAdaptRefInterpGainIndicator(f, points), pysgpp.SparseGrid, CC),
    run("vector", vector_gain, pysgpp.SparseGrid, CC),
    run("dsg", pysgpp.DimAdaptRefInterpGainIndicator(f), pysgpp.DeltasSparseGrid, Equi),
    run("cheb1", pysgpp.DimAdaptRefInterpGainIndicator(f), pysgpp.SparseGrid, Cheb1),
])
lines = subprocess.run([sys.argv[1]], capture_output=True, text=True, check=True).stdout.splitlines()
assert len(lines) == len(results)
for line in lines:
    name, n_mi, requested, *estimate = line.split()
    assert results[name] == [int(n_mi), int(requested)] + [float.fromhex(e) for e in estimate], (line, results[name])
    print("== C++ bitwise:", name, results[name])

# The interpolant on the refined grid; a vector-valued error estimate has two entries
g = grid(pysgpp.SparseGrid, CC)
gain = pysgpp.DimAdaptRefInterpGainIndicator(f)
s = g.refine(gain, criteria())
x = pysgpp.DataVector([0.4, 1.1, -0.3])
assert abs(pysgpp.interpolate(f, x, g) - func([0.4, 1.1, -0.3])) < 1e-3
assert len(results["vector"]) == 4 and gain.memoryBytes() > 0 and gain.nErrorContributions() == 1
gain.clear()

# Keep-alive: temporaries (function, points, parts of a composite)
profit = pysgpp.DimAdaptRefCompositeProductIndicator(
    pysgpp.DimAdaptRefInterpGainIndicator(pysgpp.SourceFunc(func), [pysgpp.DataVector([0.1, 0.2, 0.3])]),
    pysgpp.DimAdaptRefNewPointsIndicator())
gc.collect()
assert grid(pysgpp.SparseGrid, CC).refine(profit, criteria()).addedTensorGrids > 0

# Errors: invalid points, points of another dimensionality, a raising callable (also in a composite)
for bad in ([pysgpp.DataVector([0.1]), pysgpp.DataVector([0.1, 0.2])], [pysgpp.DataVector([math.nan, 0.0])]):
    try:
        pysgpp.DimAdaptRefInterpGainIndicator(f, bad)
        raise AssertionError("no exception")
    except RuntimeError as e:
        print("RuntimeError:", e)
try:
    grid(pysgpp.SparseGrid, CC).refine(pysgpp.DimAdaptRefInterpGainIndicator(f, [pysgpp.DataVector([0.1])]), criteria())
    raise AssertionError("no exception")
except RuntimeError as e:
    print("RuntimeError:", e)

fail = True


def raising(x):
    if fail and x[0] > 1.9:
        raise ZeroDivisionError("from the callable")
    return func(x)


r = pysgpp.SourceFunc(raising)
gain = pysgpp.DimAdaptRefInterpGainIndicator(r)
for indicator in (gain, pysgpp.DimAdaptRefCompositeProductIndicator(gain, pysgpp.DimAdaptRefNewPointsIndicator())):
    try:
        grid(pysgpp.SparseGrid, CC).refine(indicator, criteria())
        raise AssertionError("no exception")
    except ZeroDivisionError as e:
        print("ZeroDivisionError:", e)
fail = False
assert run("again", gain, pysgpp.SparseGrid, CC)[1] == results["scalar"]
print("all checks passed")
