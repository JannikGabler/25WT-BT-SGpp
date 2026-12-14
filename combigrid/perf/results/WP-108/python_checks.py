# WP-108 Python checks: dimension-adaptive refinement with vector-valued source functions.
#
# Usage (repo root, pysgpp built with SG_PYTHON=1, cpp_reference built against the same lib/):
#   OMP_NUM_THREADS=1 .venv/bin/python combigrid/perf/results/WP-108/python_checks.py <cpp_reference>
# Without the argument the comparison with C++ is skipped. With several threads the evaluation
# counts of the cached scenario are not compared (concurrent misses of the same point).
import gc
import json
import math
import os
import subprocess
import sys

import pysgpp

ONE_THREAD = os.environ.get("OMP_NUM_THREADS") == "1"
counter = {"n": 0}


class FunctionFailure(Exception):
    pass


def gauss_outputs(x, m):
    """Output k: a Gauss function centred at 0.3 + 0.1 k, scaled by 10^-k (as cpp_reference)."""
    counter["n"] += 1
    out = []
    for k in range(m):
        s = 0.0
        centre = 0.3 + 0.1 * float(k)
        for j in range(len(x)):
            a = 4.0 / float((j + 1) * (j + 1))
            t = a * (x[j] - centre)
            s += t * t
        out.append(math.exp(-s) * math.pow(10.0, -float(k)))
    return out


def vector_func(m):
    return pysgpp.VectorSourceFunc(lambda x: gauss_outputs(x, m), m)


def cached_or_plain(m):
    try:
        return pysgpp.CachedVectorSourceFunc(lambda x: gauss_outputs(x, m), m)
    except RuntimeError:
        return vector_func(m)


def instr(n_dim, equi):
    genInstr = pysgpp.CompleteSGGenInstr(0, n_dim)
    genInstr.setDomain((-1.0, 2.0) if equi else (0.0, 1.0))
    genInstr.setNodeFamily(pysgpp.getEquidistantNodes() if equi
                           else pysgpp.getClenshawCurtisNodes())
    genInstr.setLvl2GPCntFunc(pysgpp.doublingLvl2GPCntFunction)
    genInstr.setBoundaryLevelOffset(0 if equi else 1)
    return genInstr


def criteria(**fields):
    c = pysgpp.DimAdaptRefCriteria()
    for name, value in fields.items():
        assert hasattr(c, name), name
        setattr(c, name, value)
    return c


def as_list(data_vector):
    return [data_vector[i] for i in range(len(data_vector))]


def record(scenario, call, grid, s, integral):
    closure = grid.getCTCoeffMIClosure()
    return {
        "scenario": scenario, "call": call,
        "mis": [list(closure.getMI(i)) for i in range(len(closure))],
        "coefficients": list(closure.getCoefficients()),
        "integral": as_list(integral), "stopReason": s.stopReason, "rounds": s.rounds,
        "addedTensorGrids": s.addedTensorGrids, "requestedPoints": s.requestedPoints,
        "initialBatchSize": s.initialBatchSize, "nMI": s.nMI, "nActive": s.nActive,
        "errorEstimate": list(s.errorEstimate),
        "rootErrorContributions": list(s.rootErrorContributions),
        "errorEstimateNorm": s.errorEstimateNorm, "rootErrorNorm": s.rootErrorNorm,
        "maxRankingValue": s.maxRankingValue, "indicatorReset": int(s.indicatorReset),
        "indicatorMemoryBytes": s.indicatorMemoryBytes, "evaluations": counter["n"],
    }


# --------------------------------------------------------------------------------------------
# The scenarios of cpp_reference.cpp
# --------------------------------------------------------------------------------------------

def run_scenarios():
    records = []
    # vector gain alone (default max norms), tolerance + budget
    counter["n"] = 0
    f = vector_func(3)
    gain = pysgpp.DimAdaptRefQuadGainIndicator(f)
    grid = pysgpp.SparseGrid(instr(4, False))
    s = grid.refine(gain, criteria(relTolerance=1e-4, maxEvaluations=20000, maxBulk=4))
    records.append(record("vec-gain", 1, grid, s, gain.getIntegral()))
    # composite with a cached vector function, weighted ranking, sum tolerance, repeated calls
    counter["n"] = 0
    f = cached_or_plain(3)
    gain = pysgpp.DimAdaptRefQuadGainIndicator(f)
    gain.setOutputNorm(pysgpp.weightedMaxNorm([1.0, 10.0, 100.0]))
    profit = pysgpp.DimAdaptRefCompositeProductIndicator(gain,
                                                         pysgpp.DimAdaptRefNewPointsIndicator())
    grid = pysgpp.SparseGrid(instr(5, False))
    c = criteria(relTolerance=1e-10, maxEvaluations=1500, maxBulk=4)
    c.outputNorm = pysgpp.sumNorm()
    for call in (1, 2, 3):
        s = grid.refine(profit, c)
        records.append(record("vec-composite", call, grid, s, gain.getIntegral()))
    before = counter["n"]
    q = pysgpp.quadrature(f, grid)
    records.append({"scenario": "vec-composite-quadrature", "quadrature": as_list(q),
                    "newEvaluations": counter["n"] - before})
    # equidistant shifted domain, euclidean ranking, absolute tolerance, maxLevel
    counter["n"] = 0
    f = vector_func(2)
    gain = pysgpp.DimAdaptRefQuadGainIndicator(f)
    gain.setOutputNorm(pysgpp.euclideanNorm())
    profit = pysgpp.DimAdaptRefCompositeProductIndicator(
        gain, pysgpp.DimAdaptRefTGPointCountIndicator())
    grid = pysgpp.SparseGrid(instr(3, True))
    s = grid.refine(profit, criteria(absTolerance=1e-3, maxEvaluations=20000, maxLevel=[5, 4, 3],
                                     maxBulk=3))
    records.append(record("vec-equi", 1, grid, s, gain.getIntegral()))
    # scalar function: the integral is a vector of one value
    counter["n"] = 0
    f = pysgpp.SourceFunc(lambda x: gauss_outputs(x, 1)[0])
    gain = pysgpp.DimAdaptRefQuadGainIndicator(f)
    grid = pysgpp.SparseGrid(instr(3, False))
    s = grid.refine(gain, criteria(maxEvaluations=2000, maxBulk=4))
    records.append(record("scalar-gain", 1, grid, s, gain.getIntegral()))
    return records


def same(a, b):
    if isinstance(a, float) or isinstance(b, float):
        return (math.isnan(a) and math.isnan(b)) or a == b
    if isinstance(a, list):
        return len(a) == len(b) and all(same(x, y) for x, y in zip(a, b))
    return a == b


def check_against_cpp(reference_binary):
    python = run_scenarios()
    lines = subprocess.run([reference_binary], check=True, capture_output=True,
                           text=True).stdout.splitlines()
    cpp = [json.loads(line.replace("nan", "NaN")) for line in lines]
    assert len(cpp) == len(python), (len(cpp), len(python))
    for p, c in zip(python, cpp):
        for key in c:
            if key == "evaluations" and not ONE_THREAD and p["scenario"] == "vec-composite":
                continue
            assert same(p[key], c[key]), (p["scenario"], p.get("call"), key, p[key], c[key])
    by_name = {(p["scenario"], p.get("call")): p for p in python}
    assert by_name[("vec-gain", 1)]["stopReason"] == pysgpp.DimAdaptRefStopReason_Tolerance
    assert len(by_name[("vec-gain", 1)]["integral"]) == 3
    assert by_name[("vec-composite", 2)]["nMI"] > by_name[("vec-composite", 1)]["nMI"]
    assert by_name[("vec-composite-quadrature", None)]["newEvaluations"] == 0 or \
        not isinstance(cached_or_plain(1), pysgpp.CachedVectorSourceFunc)
    assert by_name[("vec-equi", 1)]["stopReason"] == pysgpp.DimAdaptRefStopReason_Tolerance
    assert len(by_name[("scalar-gain", 1)]["integral"]) == 1
    print(f"  C++ == Python: {len(python)} records (MI sets, coefficients, integrals, statistics"
          " incl. norms); cached quadrature after refine: 0 new evaluations")


# --------------------------------------------------------------------------------------------
# API, exceptions, keep-alive
# --------------------------------------------------------------------------------------------

def expect(exc, fn):
    try:
        fn()
    except exc:
        return
    raise AssertionError(f"expected {exc.__name__}")


def check_api():
    norms = {"max": pysgpp.maxNorm(), "sum": pysgpp.sumNorm(),
             "euclidean": pysgpp.euclideanNorm(),
             "weighted": pysgpp.weightedMaxNorm((1.0, 0.0, 10.0))}
    e = [3.0, 4.0, 0.5]
    assert norms["max"](e) == 4.0 and norms["sum"](e) == 7.5 and norms["weighted"](e) == 5.0
    assert abs(norms["euclidean"](e) - math.sqrt(25.25)) < 1e-15
    for norm in norms.values():
        assert isinstance(norm, pysgpp.VectorNorm)
    expect(RuntimeError, lambda: pysgpp.weightedMaxNorm([]))
    expect(RuntimeError, lambda: pysgpp.weightedMaxNorm([1.0, -2.0]))
    expect(RuntimeError, lambda: norms["weighted"]([1.0]))  # one weight per output
    expect(AttributeError, lambda: pysgpp.VectorNorm())  # made by the factories only
    # criteria: default max, assignable from the factories, read as a copy
    c = pysgpp.DimAdaptRefCriteria()
    assert c.outputNorm([1.0, 5.0, 2.0]) == 5.0
    c.outputNorm = norms["sum"]
    assert c.outputNorm([1.0, 5.0, 2.0]) == 8.0
    expect(TypeError, lambda: setattr(c, "outputNorm", lambda v: max(v)))
    # the overloaded constructor: scalar, vector, cached variants
    for f, m in ((pysgpp.SourceFunc(lambda x: x[0]), 1), (vector_func(4), 4),
                 (cached_or_plain(2), 2)):
        gain = pysgpp.DimAdaptRefQuadGainIndicator(f)
        assert gain.nErrorContributions() == m
        integral = gain.getIntegral()
        assert isinstance(integral, pysgpp.DataVector) and len(integral) == m
        assert all(math.isnan(v) for v in as_list(integral))
    expect(TypeError, lambda: pysgpp.DimAdaptRefQuadGainIndicator(lambda x: x[0]))
    # setOutputNorm checks the norm against m
    gain = pysgpp.DimAdaptRefQuadGainIndicator(vector_func(2))
    gain.setOutputNorm(norms["max"])
    expect(RuntimeError, lambda: gain.setOutputNorm(norms["weighted"]))  # 3 weights, 2 outputs
    # criteria norm for another m: rejected before any change
    grid = pysgpp.SparseGrid(instr(2, False))
    before = grid.getCTCoeffMIClosure()
    bad = criteria(maxEvaluations=500)
    bad.outputNorm = norms["weighted"]
    expect(RuntimeError, lambda: grid.refine(gain, bad))
    assert grid.getCTCoeffMIClosure() == before
    # statistics: the norms the tolerance compares
    s = grid.refine(gain, criteria(relTolerance=1e-5, maxEvaluations=100000))
    assert s.stopReason == pysgpp.DimAdaptRefStopReason_Tolerance
    assert s.errorEstimateNorm == max(s.errorEstimate)
    assert s.rootErrorNorm == max(s.rootErrorContributions)
    assert s.errorEstimateNorm <= 1e-5 * s.rootErrorNorm
    print("  API: norms (factories, call, invalid ones), criteria.outputNorm, setOutputNorm,"
          " constructor overloads, getIntegral DataVector, statistics norms")


def check_exception_propagation():
    state = {"armed": False}

    def failing(x):
        if state["armed"] and x[0] > 0.9:
            raise FunctionFailure("boom")
        return gauss_outputs(x, 2)

    def make(kind, f):
        gain = pysgpp.DimAdaptRefQuadGainIndicator(f)
        if kind == "gain":
            return gain, gain
        return pysgpp.DimAdaptRefCompositeProductIndicator(
            gain, pysgpp.DimAdaptRefTGPointCountIndicator()), gain

    c = criteria(maxEvaluations=4000, maxBulk=4)
    references = {}
    for kind in ("gain", "composite"):
        indicator, gain = make(kind, vector_func(2))
        grid = pysgpp.SparseGrid(instr(4, False))
        grid.refine(indicator, c)
        references[kind] = (grid.getCTCoeffMIClosure(), as_list(gain.getIntegral()))

    for cached in (False, True):
        try:
            f = (pysgpp.CachedVectorSourceFunc(failing, 2) if cached
                 else pysgpp.VectorSourceFunc(failing, 2))
        except RuntimeError:
            continue
        for kind in ("gain", "composite"):
            indicator, gain = make(kind, f)
            state["armed"] = True
            doomed = pysgpp.SparseGrid(instr(4, False))
            try:
                doomed.refine(indicator, c)
                raise AssertionError("no exception")
            except FunctionFailure as e:
                assert str(e) == "boom"
            del doomed  # destroy-only after an exception
            state["armed"] = False
            grid = pysgpp.SparseGrid(instr(4, False))
            grid.refine(indicator, c)
            closure, integral = references[kind]
            assert grid.getCTCoeffMIClosure() == closure, kind
            assert as_list(gain.getIntegral()) == integral, kind
    # a callable returning the wrong number of values raises through refine
    bad = pysgpp.DimAdaptRefQuadGainIndicator(pysgpp.VectorSourceFunc(lambda x: [1.0], 2))
    expect(Exception,
           lambda: pysgpp.SparseGrid(instr(2, False)).refine(bad, criteria(maxTensorGrids=3)))
    print("  exceptions: Python exceptions of vector functions propagate through refine (gain,"
          " composite, cached), indicator reusable")


def check_keep_alive():
    def outputs(x):
        return gauss_outputs(x, 3)

    callable_refs = sys.getrefcount(outputs)
    profit = pysgpp.DimAdaptRefCompositeProductIndicator(
        pysgpp.DimAdaptRefQuadGainIndicator(pysgpp.VectorSourceFunc(outputs, 3)),
        pysgpp.DimAdaptRefNewPointsIndicator())
    gc.collect()
    grid = pysgpp.SparseGrid(instr(4, False))
    grid.refine(profit, criteria(maxEvaluations=1500, maxBulk=4))
    integral = as_list(profit._first.getIntegral())
    f = pysgpp.VectorSourceFunc(outputs, 3)
    gain = pysgpp.DimAdaptRefQuadGainIndicator(f)
    del f
    gc.collect()
    grid2 = pysgpp.SparseGrid(instr(4, False))
    grid2.refine(pysgpp.DimAdaptRefCompositeProductIndicator(
        gain, pysgpp.DimAdaptRefNewPointsIndicator()), criteria(maxEvaluations=1500, maxBulk=4))
    assert as_list(gain.getIntegral()) == integral
    del profit, gain, grid, grid2
    gc.collect()
    assert sys.getrefcount(outputs) == callable_refs, (sys.getrefcount(outputs), callable_refs)
    print("  keep-alive: temporary and deleted vector functions stay alive in the indicator;"
          " callable reference count restored")


if __name__ == "__main__":
    print(f"WP-108 python checks (OMP_NUM_THREADS={os.environ.get('OMP_NUM_THREADS')})")
    if len(sys.argv) > 1:
        check_against_cpp(sys.argv[1])
    else:
        run_scenarios()
        print("  (no C++ reference binary given: scenarios run, comparison skipped)")
    check_api()
    check_exception_propagation()
    check_keep_alive()
    print("WP-108 python checks passed")
