# WP-107 Python checks: dimension-adaptive refinement and the closure types in Python.
#
# Usage (repo root, pysgpp built with SG_PYTHON=1, cpp_reference built against the same lib/):
#   OMP_NUM_THREADS=1 .venv/bin/python combigrid/perf/results/WP-107/python_checks.py <cpp_reference>
# Without the argument the comparison with C++ is skipped. With several threads the evaluation
# counts of the cached scenarios are not compared (concurrent misses of the same point).
import gc
import json
import math
import os
import subprocess
import sys

import pysgpp

ONE_THREAD = os.environ.get("OMP_NUM_THREADS") == "1"
counter = {"n": 0}


def gauss(x):
    counter["n"] += 1
    s = 0.0
    for k in range(len(x)):
        a = 4.0 / float((k + 1) * (k + 1))
        t = a * (x[k] - 0.3)
        s += t * t
    return math.exp(-s)


def cc_instr(n_dim):
    instr = pysgpp.CompleteSGGenInstr(0, n_dim)
    instr.setDomain((0.0, 1.0))
    instr.setNodeFamily(pysgpp.getClenshawCurtisNodes())
    instr.setLvl2GPCntFunc(pysgpp.doublingLvl2GPCntFunction)
    instr.setBoundaryLevelOffset(1)
    return instr


def equi_instr(n_dim):
    instr = pysgpp.CompleteSGGenInstr(0, n_dim)
    instr.setDomain((-1.0, 2.0))
    instr.setNodeFamily(pysgpp.getEquidistantNodes())
    instr.setLvl2GPCntFunc(pysgpp.doublingLvl2GPCntFunction)
    instr.setBoundaryLevelOffset(0)
    return instr


def criteria(**fields):
    c = pysgpp.DimAdaptRefCriteria()
    for name, value in fields.items():
        assert hasattr(c, name), name
        setattr(c, name, value)
    return c


def cached_or_plain(f):
    try:
        return pysgpp.CachedSourceFunc(f), True
    except RuntimeError:
        return pysgpp.SourceFunc(f), False


def record(scenario, call, grid, s, integral):
    closure = grid.getCTCoeffMIClosure()
    return {
        "scenario": scenario, "call": call,
        "mis": [list(closure.getMI(i)) for i in range(len(closure))],
        "coefficients": list(closure.getCoefficients()),
        "integral": integral, "stopReason": s.stopReason, "rounds": s.rounds,
        "addedTensorGrids": s.addedTensorGrids, "requestedPoints": s.requestedPoints,
        "initialBatchSize": s.initialBatchSize, "nMI": s.nMI, "nActive": s.nActive,
        "errorEstimate": list(s.errorEstimate),
        "rootErrorContributions": list(s.rootErrorContributions),
        "maxRankingValue": s.maxRankingValue, "indicatorReset": int(s.indicatorReset),
        "indicatorMemoryBytes": s.indicatorMemoryBytes, "evaluations": counter["n"],
    }


# --------------------------------------------------------------------------------------------
# The scenarios of cpp_reference.cpp
# --------------------------------------------------------------------------------------------

def run_scenarios():
    nan = float("nan")
    out = []
    counter["n"] = 0
    f = pysgpp.SourceFunc(gauss)
    gain = pysgpp.DimAdaptRefQuadGainIndicator(f)
    grid = pysgpp.SparseGrid(cc_instr(4))
    out.append(record("gain", 1, grid, grid.refine(
        gain, criteria(relTolerance=1e-6, maxEvaluations=3000, maxBulk=4)), gain.getIntegral()))

    counter["n"] = 0
    count = pysgpp.DimAdaptRefTGPointCountIndicator()
    grid = pysgpp.SparseGrid(cc_instr(4))
    out.append(record("tgPointCount", 1, grid,
                      grid.refine(count, criteria(maxTensorGrids=30, maxBulk=3)), nan))

    counter["n"] = 0
    new_points = pysgpp.DimAdaptRefNewPointsIndicator()
    grid = pysgpp.SparseGrid(cc_instr(4))
    out.append(record("newPoints", 1, grid, grid.refine(
        new_points, criteria(maxEvaluations=2000, maxBulk=2, bulkThreshold=0.0)), nan))

    counter["n"] = 0
    f, _ = cached_or_plain(gauss)
    gain = pysgpp.DimAdaptRefQuadGainIndicator(f)
    profit = pysgpp.DimAdaptRefCompositeProductIndicator(
        gain, pysgpp.DimAdaptRefNewPointsIndicator())
    grid = pysgpp.SparseGrid(cc_instr(6))
    c = criteria(relTolerance=1e-10, maxEvaluations=1500, maxBulk=4)
    for call in (1, 2, 3):
        out.append(record("composite", call, grid, grid.refine(profit, c), gain.getIntegral()))
    before = counter["n"]
    q = pysgpp.quadrature(f, grid)
    out.append({"scenario": "composite-quadrature", "quadrature": q,
                "newEvaluations": counter["n"] - before})

    counter["n"] = 0
    f = pysgpp.SourceFunc(gauss)
    count = pysgpp.DimAdaptRefTGPointCountIndicator()
    gain = pysgpp.DimAdaptRefQuadGainIndicator(f)
    profit = pysgpp.DimAdaptRefCompositeProductIndicator(gain, count)
    grid = pysgpp.SparseGrid(equi_instr(3))
    out.append(record("change", 1, grid, grid.refine(count, criteria(maxTensorGrids=10, maxBulk=2)),
                      nan))
    out.append(record("change", 2, grid, grid.refine(
        profit, criteria(maxEvaluations=2500, maxLevel=[4, 3, 2], maxBulk=3)), gain.getIntegral()))
    return out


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
            if key == "evaluations" and not ONE_THREAD and p["scenario"] == "composite":
                continue
            assert same(p[key], c[key]), (p["scenario"], p.get("call"), key, p[key], c[key])
    composite = [p for p in python if p["scenario"] == "composite"]
    assert composite[0]["stopReason"] == pysgpp.DimAdaptRefStopReason_MaxEvaluations
    assert composite[1]["nMI"] > composite[0]["nMI"]  # repeated calls grow the grid
    assert python[-1]["indicatorReset"] == 0
    print(f"  C++ == Python: {len(python)} records (MI sets, coefficients, integrals, statistics)")
    return python


# --------------------------------------------------------------------------------------------
# API, exceptions, keep-alive
# --------------------------------------------------------------------------------------------

def check_api():
    c = pysgpp.DimAdaptRefCriteria()
    assert c.relTolerance == 0.0 and c.absTolerance == 0.0 and c.minTensorGrids == 0
    assert c.maxTensorGrids == 2**64 - 1 and c.maxEvaluations == 2**64 - 1
    assert math.isinf(c.maxSeconds) and tuple(c.maxLevel) == ()
    assert c.bulkThreshold == 0.5 and c.maxBulk == 0
    c.maxLevel = (3, 4)
    assert tuple(c.maxLevel) == (3, 4)
    reasons = [pysgpp.DimAdaptRefStopReason_Tolerance, pysgpp.DimAdaptRefStopReason_NoCandidates,
               pysgpp.DimAdaptRefStopReason_MaxTensorGrids,
               pysgpp.DimAdaptRefStopReason_MaxEvaluations, pysgpp.DimAdaptRefStopReason_MaxSeconds]
    assert len(set(reasons)) == 5
    s = pysgpp.DimAdaptRefStatistics()
    assert s.stopReason == pysgpp.DimAdaptRefStopReason_NoCandidates and tuple(s.errorEstimate) == ()

    f = pysgpp.SourceFunc(gauss)
    gain = pysgpp.DimAdaptRefQuadGainIndicator(f)
    assert gain.nErrorContributions() == 1 and math.isnan(gain.getIntegral())
    assert pysgpp.DimAdaptRefNewPointsIndicator().nErrorContributions() == 0
    assert isinstance(gain, pysgpp.DimAdaptRefIndicator)
    for hidden in ("computeBatch", "beginRefinement", "markedOld", "endRefinement",
                   "adoptCoreAttributes"):
        assert not hasattr(gain, hidden), hidden
    for internal in ("DimAdaptRefContext", "DimAdaptRefBatch"):
        assert not hasattr(pysgpp, internal), internal
    try:
        pysgpp.DimAdaptRefIndicator()
        raise AssertionError("abstract base constructible")
    except (TypeError, AttributeError):
        pass
    try:
        pysgpp.DimAdaptRefCompositeProductIndicator(gain, gain)
        raise AssertionError("same object accepted")
    except RuntimeError as e:
        assert "different" in str(e)
    try:
        pysgpp.DimAdaptRefQuadGainIndicator(gauss)  # a plain callable is not a SourceFunc
        raise AssertionError("callable accepted")
    except TypeError:
        pass

    grid = pysgpp.SparseGrid(cc_instr(3))
    stats = grid.refine(gain, criteria(maxTensorGrids=5, maxBulk=1))
    assert 0 < stats.addedTensorGrids <= 5 and len(stats.errorEstimate) == 1  # never exceeded
    assert stats.seconds >= stats.indicatorSeconds >= 0.0 and stats.indicatorMemoryBytes > 0
    assert gain.memoryBytes() == stats.indicatorMemoryBytes
    q = pysgpp.quadrature(f, grid)
    assert abs(q - gain.getIntegral()) <= 1e-14 * abs(q), (q, gain.getIntegral())
    # getCoefficients (WP-124 forwarder): the non-zero prefix of the closure's coefficients
    coeffs = grid.getCoefficients()
    assert isinstance(coeffs, tuple) and all(isinstance(x, int) and x != 0 for x in coeffs)
    closure = grid.getCTCoeffMIClosure()
    assert tuple(closure.getCoefficients()[:len(coeffs)]) == coeffs
    assert tuple(grid.getCoefficients(pysgpp.TGSelection_All)) == tuple(closure.getCoefficients())
    assert grid.getTensorGridMIs(pysgpp.TGSelection_All) == closure.getMIs()
    gain.clear()
    assert gain.memoryBytes() == 0 or gain.memoryBytes() < stats.indicatorMemoryBytes
    print("  API: criteria defaults, stop reasons, statistics, indicators, getCoefficients review")


def check_criteria_validation():
    grid = pysgpp.SparseGrid(cc_instr(3))
    grid.refine(pysgpp.DimAdaptRefTGPointCountIndicator(), criteria(maxTensorGrids=4, maxBulk=1))
    before = grid.getCTCoeffMIClosure()
    gain = pysgpp.DimAdaptRefQuadGainIndicator(pysgpp.SourceFunc(gauss))
    count = pysgpp.DimAdaptRefTGPointCountIndicator()
    bad = [
        (count, pysgpp.DimAdaptRefCriteria()),                  # no bounding criterion
        (count, criteria(maxTensorGrids=5, maxLevel=[1, 2])),   # maxLevel of wrong length
        (count, criteria(maxTensorGrids=5, bulkThreshold=2.0)),
        (count, criteria(relTolerance=1e-3)),                   # tolerance without contributions
        (gain, criteria(relTolerance=-1.0, maxTensorGrids=3)),
    ]
    for indicator, c in bad:
        try:
            grid.refine(indicator, c)
            raise AssertionError("invalid criteria accepted")
        except RuntimeError:
            pass
        assert grid.getCTCoeffMIClosure() == before  # unchanged
    try:
        grid.refine(count)  # default criteria: unbounded
        raise AssertionError("unbounded call accepted")
    except RuntimeError:
        pass
    print(f"  criteria validation: {len(bad) + 1} invalid calls raise RuntimeError, grid unchanged")


class FunctionFailure(Exception):
    pass


def check_exception_propagation():
    state = {"armed": False}

    def failing(x):
        if state["armed"] and x[0] > 0.9:
            raise FunctionFailure("boom")
        return gauss(x)

    def make(kind, f):
        gain = pysgpp.DimAdaptRefQuadGainIndicator(f)
        if kind == "gain":
            return gain, gain
        return pysgpp.DimAdaptRefCompositeProductIndicator(
            gain, pysgpp.DimAdaptRefTGPointCountIndicator()), gain

    c = criteria(maxEvaluations=4000, maxBulk=4)
    references = {}
    for kind in ("gain", "composite"):
        indicator, gain = make(kind, pysgpp.SourceFunc(gauss))
        grid = pysgpp.SparseGrid(cc_instr(4))
        grid.refine(indicator, c)
        references[kind] = (grid.getCTCoeffMIClosure(), gain.getIntegral())

    for wrap_cached in (False, True):
        f, cached = cached_or_plain(failing) if wrap_cached else (pysgpp.SourceFunc(failing), False)
        if wrap_cached and not cached:
            continue
        for kind in ("gain", "composite"):
            indicator, gain = make(kind, f)
            state["armed"] = True
            doomed = pysgpp.SparseGrid(cc_instr(4))
            try:
                doomed.refine(indicator, c)
                raise AssertionError("no exception")
            except FunctionFailure as e:
                assert str(e) == "boom"
            del doomed  # destroy-only after an exception
            state["armed"] = False
            # the indicator is usable: the result of a fresh one
            grid = pysgpp.SparseGrid(cc_instr(4))
            grid.refine(indicator, c)
            closure, integral = references[kind]
            assert grid.getCTCoeffMIClosure() == closure, kind
            assert gain.getIntegral() == integral, (kind, gain.getIntegral(), integral)
    # the operators re-raise the exception of the callable as well and stay usable
    f = pysgpp.SourceFunc(failing)
    grid = pysgpp.SparseGrid(cc_instr(4))
    grid.refine(pysgpp.DimAdaptRefTGPointCountIndicator(), criteria(maxTensorGrids=20))
    state["armed"] = True
    expect(FunctionFailure, lambda: pysgpp.quadrature(f, grid))
    state["armed"] = False
    assert pysgpp.quadrature(f, grid) == pysgpp.quadrature(pysgpp.SourceFunc(gauss), grid)
    # an evaluation returning a non-number raises TypeError through refine
    bad = pysgpp.DimAdaptRefQuadGainIndicator(pysgpp.SourceFunc(lambda x: "x"))
    expect(TypeError,
           lambda: pysgpp.SparseGrid(cc_instr(2)).refine(bad, criteria(maxTensorGrids=3)))
    print("  exceptions: Python exceptions propagate through refine (gain, composite, cached),"
          " indicator reusable, operators re-raise")


def check_keep_alive():
    callable_refs = sys.getrefcount(gauss)
    # Temporaries everywhere: the indicator keeps its function, the composite its parts
    profit = pysgpp.DimAdaptRefCompositeProductIndicator(
        pysgpp.DimAdaptRefQuadGainIndicator(pysgpp.SourceFunc(gauss)),
        pysgpp.DimAdaptRefNewPointsIndicator())
    grid = pysgpp.SparseGrid(cc_instr(4))
    gc.collect()
    grid.refine(profit, criteria(maxEvaluations=1500, maxBulk=4))
    integral = profit._first.getIntegral()
    # Parts deleted on the Python side while the composite still uses them
    f = pysgpp.SourceFunc(gauss)
    gain = pysgpp.DimAdaptRefQuadGainIndicator(f)
    cost = pysgpp.DimAdaptRefNewPointsIndicator()
    profit2 = pysgpp.DimAdaptRefCompositeProductIndicator(gain, cost)
    del f, cost
    gc.collect()
    grid2 = pysgpp.SparseGrid(cc_instr(4))
    grid2.refine(profit2, criteria(maxEvaluations=1500, maxBulk=4))
    assert gain.getIntegral() == integral
    del gain
    gc.collect()
    grid2.refine(profit2, criteria(maxEvaluations=500, maxBulk=4))  # still alive through profit2
    # The grid outlives the indicator, its function and the instruction
    del profit, profit2
    gc.collect()
    assert pysgpp.quadrature(pysgpp.SourceFunc(gauss), grid) == pysgpp.quadrature(
        pysgpp.SourceFunc(gauss), grid)
    assert grid2.nTG() > 1
    del grid, grid2
    gc.collect()
    assert sys.getrefcount(gauss) == callable_refs, (sys.getrefcount(gauss), callable_refs)
    print("  keep-alive: temporaries, parts deleted while in use, grids outlive indicators;"
          " callable reference count restored")


def check_cached_quadrature_adds_nothing():
    f, cached = cached_or_plain(gauss)
    if not cached:
        print("  cached quadrature: no source-function cache in this build (skipped)")
        return
    gain = pysgpp.DimAdaptRefQuadGainIndicator(f)
    profit = pysgpp.DimAdaptRefCompositeProductIndicator(gain,
                                                         pysgpp.DimAdaptRefNewPointsIndicator())
    grid = pysgpp.SparseGrid(cc_instr(5))
    for _ in range(3):
        grid.refine(profit, criteria(maxEvaluations=1000, maxBulk=4))
    before = counter["n"]
    q = pysgpp.quadrature(f, grid)
    assert counter["n"] == before, counter["n"] - before
    assert abs(q - gain.getIntegral()) <= 1e-14 * abs(q)
    print(f"  cached quadrature after refine: 0 new evaluations ({f.statistics().inserts} cached points, {f.statistics().hits} hits)")


# --------------------------------------------------------------------------------------------
# Closure types and strategies
# --------------------------------------------------------------------------------------------

def expect(exc, fn):
    try:
        fn()
    except exc:
        return
    raise AssertionError(f"{exc.__name__} expected")


def check_closures():
    mis = pysgpp.LvlMIVec([[2, 0], [0, 1]])
    closure = pysgpp.MIDownwardsClosure(mis)
    assert closure.nDim() == 2 and len(closure) == 4 and closure.size() == 4
    assert [list(closure[i]) for i in range(4)] == [[2, 0], [0, 1], [1, 0], [0, 0]]
    assert isinstance(closure.getMI(0), pysgpp.LvlMI)
    assert closure.getMIs() == pysgpp.LvlMIVec([[2, 0], [0, 1], [1, 0], [0, 0]])
    assert closure.getMIs().isDownwardsClosed()
    assert tuple(closure.maxLvls()) == (2, 1) and closure.maxLvl(0) == 2
    assert tuple(closure.getLvlSums()) == (2, 1, 1, 0) and closure.getLvlSum(0) == 2
    assert tuple(closure.getMaximalFlags()) == (True, True, False, False)
    assert closure.isMaximal(closure.find([2, 0])) and not closure.isMaximal(closure.find((0, 0)))
    assert closure.find(pysgpp.LvlMI([1, 0])) == 2
    assert closure.find([1, 1]) == pysgpp.MIDownwardsClosure.NOT_FOUND
    assert closure.forwardNeighbour(closure.find([1, 0]), 0) == 0
    assert closure.backwardNeighbour(3, 0) == pysgpp.MIDownwardsClosure.NOT_FOUND
    assert closure.findNeighbour(0, 0, 1) == 2
    assert closure.hash(0) != closure.hash(1)
    assert closure.memoryBytes() > 0
    expect(IndexError, lambda: closure.getMI(4))
    expect(IndexError, lambda: closure[4])
    expect(IndexError, lambda: closure.forwardNeighbour(0, 2))
    expect(IndexError, lambda: closure.maxLvl(2))
    expect(RuntimeError, lambda: closure.find([1, 0, 0]))
    expect(RuntimeError, lambda: closure.insert([2, 0]))   # present
    expect(RuntimeError, lambda: closure.insert([2, 1]))   # (1, 1) missing
    expect(RuntimeError, lambda: closure.insert([1]))      # dimensionality
    assert closure.insert([1, 1]) == 4 and not closure.isMaximal(2)
    assert closure.insertNeighbour(4, 0, 2) == 5 and list(closure.getMI(5)) == [2, 1]
    expect(RuntimeError, lambda: closure.insertNeighbour(0, 1, 2))  # (2, 2) needs (1, 2)
    # Set equality vs. sequence equality
    other = pysgpp.MIDownwardsClosure(pysgpp.LvlMIVec([[2, 1], [0, 1]]))
    assert other.sameSet(closure) and closure.sameSet(other)
    assert (other == closure) == (other.getMIs() == closure.getMIs())
    copy = pysgpp.MIDownwardsClosure(closure)
    assert copy == closure and copy.sameSet(closure)
    copy.insert([0, 2])
    assert not copy.sameSet(closure) and len(closure) == 6
    empty = pysgpp.MIDownwardsClosure(3)
    assert len(empty) == 0 and empty.insert([0, 0, 0]) == 0

    # CTCoeffMIClosure: the regular coefficients, kept in sync on insertion
    ct = pysgpp.CTCoeffMIClosure(pysgpp.LvlMIVec([[2, 0], [0, 1]]))
    mi, coeff = ct[0]
    assert list(mi) == [2, 0] and coeff == 1 and isinstance(ct, pysgpp.MIDownwardsClosure)
    assert tuple(ct.getCoefficients()) == (1, 1, 0, -1)  # (2,0) (0,1) (1,0) (0,0)
    ct.insert([1, 1])
    assert dict((tuple(ct.getMI(i)), ct.getCoefficient(i)) for i in range(len(ct))) == {
        (2, 0): 1, (0, 1): 0, (1, 0): -1, (0, 0): 0, (1, 1): 1}
    expect(IndexError, lambda: ct.getCoefficient(5))
    assert pysgpp.CTCoeffMIClosure(closure).sameSet(closure)
    for n_dim, level in ((1, 4), (3, 4), (5, 3)):
        grid = pysgpp.SparseGrid(pysgpp.CompleteSGGenInstr(level, n_dim))
        gc_closure = grid.getCTCoeffMIClosure()
        rebuilt = pysgpp.CTCoeffMIClosure(grid.getTensorGridMIs(pysgpp.TGSelection_All))
        assert rebuilt.sameSet(gc_closure)
        lookup = {tuple(gc_closure.getMI(i)): gc_closure.getCoefficient(i)
                  for i in range(len(gc_closure))}
        for i in range(len(rebuilt)):
            mi = rebuilt.getMI(i)
            q = level - mi.sumOfElems()
            expected = (-1) ** q * math.comb(n_dim - 1, q) if 0 <= q <= n_dim - 1 else 0
            assert rebuilt.getCoefficient(i) == expected == lookup[tuple(mi)]
        instr = pysgpp.CompleteSGGenInstr(level, n_dim)
        assert instr.genCTCoeffMIClosure().sameSet(gc_closure)
    # Instructions from a closure
    a = pysgpp.MIVecSGGenInstr(pysgpp.MIDownwardsClosure(pysgpp.LvlMIVec([[2, 0], [0, 1]])))
    b = pysgpp.MIVecSGGenInstr(pysgpp.LvlMIVec([[0, 1], [2, 0]]))
    assert a == b and pysgpp.SparseGrid(a) == pysgpp.SparseGrid(b)
    assert a.genCTCoeffMIClosure().sameSet(b.genCTCoeffMIClosure())
    print("  closures: construction, lookups, insertion checks, coefficients, set equality,"
          " instructions")


def check_strategies():
    strategy = pysgpp.RegularCTCoeffStrategy()
    assert isinstance(strategy, pysgpp.CTCoeffStrategy) and strategy.memoryBytes() >= 0
    instr = pysgpp.CompleteSGGenInstr(4, 3)
    got = instr.getCTCoeffStrategy()
    assert isinstance(got, pysgpp.RegularCTCoeffStrategy), type(got)
    instr.setCTCoeffStrategy(strategy)
    del strategy
    gc.collect()
    assert isinstance(instr.getCTCoeffStrategy(), pysgpp.RegularCTCoeffStrategy)
    grid = pysgpp.SparseGrid(instr)
    assert grid == pysgpp.SparseGrid(pysgpp.CompleteSGGenInstr(4, 3))
    assert isinstance(grid.getCoreAttributes().getCTCoeffStrategy(), pysgpp.RegularCTCoeffStrategy)
    mis = pysgpp.LvlMIVec([[3, 0, 0], [1, 1, 1], [0, 0, 2]])
    with_strategy = pysgpp.CTCoeffMIClosure(mis, pysgpp.RegularCTCoeffStrategy())
    assert with_strategy == pysgpp.CTCoeffMIClosure(mis)
    assert pysgpp.CTCoeffMIClosure(3, pysgpp.RegularCTCoeffStrategy()).size() == 0
    assert pysgpp.CTCoeffMIClosure(pysgpp.MIDownwardsClosure(mis),
                                   pysgpp.RegularCTCoeffStrategy()) == with_strategy
    expect(TypeError, lambda: pysgpp.CTCoeffMIClosure(mis, "regular"))
    print("  strategies: RegularCTCoeffStrategy, get/setCTCoeffStrategy, closure constructors")


if __name__ == "__main__":
    print(f"WP-107 python checks (OMP_NUM_THREADS={os.environ.get('OMP_NUM_THREADS')})")
    if len(sys.argv) > 1:
        check_against_cpp(sys.argv[1])
    else:
        run_scenarios()
        print("  (no C++ reference binary given: scenarios run, comparison skipped)")
    check_api()
    check_criteria_validation()
    check_exception_propagation()
    check_keep_alive()
    check_cached_quadrature_adds_nothing()
    check_closures()
    check_strategies()
    print("WP-107 python checks passed")
