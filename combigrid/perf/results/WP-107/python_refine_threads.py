# WP-107: refinement with a Python callable at 1 vs. 16 threads (GIL contention; report only).
#
# Usage: OMP_NUM_THREADS=<n> .venv/bin/python python_refine_threads.py
# Prints one line per setup: evaluations of the callable, wall time of the refinement, time per
# evaluation (median of 3 runs; maxBulk fixed, so every run refines the same MI set).
import math
import statistics
import time

import pysgpp

N_DIM = 8
calls = 0


def func(x):
    global calls
    calls += 1
    s = 0.0
    for k in range(len(x)):
        t = 4.0 / ((k + 1) * (k + 1)) * (x[k] - 0.3)
        s += t * t
    return math.exp(-s)


def instr():
    i = pysgpp.CompleteSGGenInstr(0, N_DIM)
    i.setNodeFamily(pysgpp.getClenshawCurtisNodes())
    i.setLvl2GPCntFunc(pysgpp.doublingLvl2GPCntFunction)
    i.setBoundaryLevelOffset(1)
    return i


def run(cached):
    global calls
    calls = 0
    f = pysgpp.CachedSourceFunc(func) if cached else pysgpp.SourceFunc(func)
    gain = pysgpp.DimAdaptRefQuadGainIndicator(f)
    cost = (pysgpp.DimAdaptRefNewPointsIndicator() if cached else
            pysgpp.DimAdaptRefTGPointCountIndicator())
    profit = pysgpp.DimAdaptRefCompositeProductIndicator(gain, cost)
    grid = pysgpp.SparseGrid(instr())
    c = pysgpp.DimAdaptRefCriteria()
    c.maxEvaluations = 40000
    c.maxBulk = 16
    start = time.perf_counter()
    stats = grid.refine(profit, c)
    seconds = time.perf_counter() - start
    return calls, seconds, stats.requestedPoints, stats.nMI


for cached in (False, True):
    results = [run(cached) for _ in range(3)]
    n, _, requested, n_mi = results[0]
    assert all(r[0] == n for r in results) or cached
    sec = statistics.median(r[1] for r in results)
    print(f"{'cached' if cached else 'plain '}: {n_mi} MIs, {requested} requested points, "
          f"{n} Python calls, {sec:.3f} s, {1e6 * sec / n:.2f} us per call")
