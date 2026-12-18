# WP-109 Python checks: refine on DeltasSparseGrid (and SparseGrid, now a forwarder to the virtual
# SparseGridBase::refine).
#
# Usage (repo root, pysgpp built with SG_PYTHON=1):
#   .venv/bin/python combigrid/perf/results/WP-109/python_checks.py
import gc
import math
import os
import sys

import pysgpp

sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "WP-107"))
import python_checks as wp107  # noqa: E402  (helpers: gauss, cc_instr, equi_instr, criteria)


class FunctionFailure(Exception):
    pass


def instr(kind, n_dim):
    return wp107.cc_instr(n_dim) if kind == "cc" else wp107.equi_instr(n_dim)


def values(vec):
    return [vec[i] for i in range(len(vec))]


def closure_set(grid):
    mis = grid.getTensorGridMIs(pysgpp.TGSelection_All)
    return sorted(tuple(mis[i]) for i in range(len(mis)))


def check_same_as_sparse_grid():
    for kind in ("cc", "equi"):
        for indicator_kind in ("gain", "product"):
            indicators = []
            for _ in range(2):
                gain = pysgpp.DimAdaptRefQuadGainIndicator(pysgpp.SourceFunc(wp107.gauss))
                if indicator_kind == "gain":
                    indicators.append((gain, gain))
                else:
                    indicators.append((pysgpp.DimAdaptRefCompositeProductIndicator(
                        gain, pysgpp.DimAdaptRefNewPointsIndicator()), gain))
            sg = pysgpp.SparseGrid(instr(kind, 5))
            dsg = pysgpp.DeltasSparseGrid(instr(kind, 5))
            for budget in (2000, 20000):
                c = wp107.criteria(maxEvaluations=budget, maxBulk=8)
                s1 = sg.refine(indicators[0][0], c)
                s2 = dsg.refine(indicators[1][0], c)
                for field in ("addedTensorGrids", "requestedPoints", "rounds", "nMI", "nActive",
                              "maxRankingValue"):
                    assert getattr(s1, field) == getattr(s2, field), field
                assert s1.stopReason == s2.stopReason
                assert closure_set(sg) == closure_set(dsg)
                assert sg.getCTCoeffMIClosure().sameSet(dsg.getCTCoeffMIClosure())
                assert values(indicators[0][1].getIntegral()) == values(indicators[1][1].getIntegral())
                q = pysgpp.quadrature(pysgpp.SourceFunc(wp107.gauss), dsg)
                assert abs(q - indicators[1][1].getIntegral()[0]) <= 1e-13 * max(1.0, abs(q))
                fresh = pysgpp.DeltasSparseGrid(pysgpp.MIVecSGGenInstr(dsg.getCTCoeffMIClosure()))
                assert closure_set(fresh) == closure_set(dsg)
            # default criteria argument: no bounding criterion -> RuntimeError (invalid_argument)
            try:
                dsg.refine(indicators[1][0])
                raise AssertionError("no exception")
            except RuntimeError:
                pass
    print("  DeltasSparseGrid.refine grows the same set with the same statistics and integrals as"
          " SparseGrid.refine (cc / equi, gain / product, two calls); default criteria rejected")


def check_fresh_grid_and_cache():
    f = pysgpp.SourceFunc(wp107.gauss)
    dsg = pysgpp.DeltasSparseGrid(wp107.cc_instr(4))
    pysgpp.quadrature(f, dsg)
    assert len(dsg.getCrossCallOperatorDataCacheEntries()) == 1
    stats = dsg.refine(pysgpp.DimAdaptRefTGPointCountIndicator(),
                       wp107.criteria(maxTensorGrids=40))
    assert stats.addedTensorGrids == 40
    assert len(dsg.getCrossCallOperatorDataCacheEntries()) == 0
    mis = pysgpp.MIVecSGGenInstr(dsg.getCTCoeffMIClosure())
    mis.setDomain((0.0, 1.0))
    mis.setNodeFamily(pysgpp.getClenshawCurtisNodes())
    mis.setLvl2GPCntFunc(pysgpp.doublingLvl2GPCntFunction)
    mis.setBoundaryLevelOffset(1)
    fresh = pysgpp.DeltasSparseGrid(mis)
    assert dsg == fresh
    assert pysgpp.quadrature(f, dsg) == pysgpp.quadrature(f, fresh)
    x = pysgpp.DataVector([0.3, 0.6, 0.2, 0.8])
    assert pysgpp.interpolate(f, x, dsg) == pysgpp.interpolate(f, x, fresh)
    print("  refined DeltasSparseGrid == fresh one (operators bitwise), cache cleared by refine")


def check_exception_propagation():
    state = {"armed": False}

    def failing(x):
        if state["armed"] and x[0] > 0.9:
            raise FunctionFailure("boom")
        return wp107.gauss(x)

    c = wp107.criteria(maxEvaluations=4000, maxBulk=4)
    reference = pysgpp.DeltasSparseGrid(wp107.cc_instr(4))
    ref_gain = pysgpp.DimAdaptRefQuadGainIndicator(pysgpp.SourceFunc(wp107.gauss))
    reference.refine(pysgpp.DimAdaptRefCompositeProductIndicator(
        ref_gain, pysgpp.DimAdaptRefTGPointCountIndicator()), c)
    for composite in (False, True):
        gain = pysgpp.DimAdaptRefQuadGainIndicator(pysgpp.SourceFunc(failing))
        indicator = pysgpp.DimAdaptRefCompositeProductIndicator(
            gain, pysgpp.DimAdaptRefTGPointCountIndicator()) if composite else gain
        state["armed"] = True
        doomed = pysgpp.DeltasSparseGrid(wp107.cc_instr(4))
        try:
            doomed.refine(indicator, c)
            raise AssertionError("no exception")
        except FunctionFailure as e:
            assert str(e) == "boom"
        del doomed
        gc.collect()
        state["armed"] = False
        if composite:  # the indicator stays usable
            grid = pysgpp.DeltasSparseGrid(wp107.cc_instr(4))
            grid.refine(indicator, c)
            assert grid == reference and values(gain.getIntegral()) == values(ref_gain.getIntegral())
    print("  exceptions: a Python exception propagates through DeltasSparseGrid.refine (gain,"
          " composite), the indicator stays usable")


if __name__ == "__main__":
    print(f"WP-109 python checks (OMP_NUM_THREADS={os.environ.get('OMP_NUM_THREADS')})")
    check_same_as_sparse_grid()
    check_fresh_grid_and_cache()
    check_exception_propagation()
    print("WP-109 python checks passed")
