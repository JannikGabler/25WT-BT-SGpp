#!/usr/bin/env python3
"""WP-07: Python checks after the change of NodeFamily::getInterpolationMethod.

Usage (repo root, SG_PYTHON=1 build): LD_LIBRARY_PATH=$PWD/lib PYTHONPATH=$PWD/lib:$PWD/lib/pysgpp \
    .venv/bin/python combigrid/perf/results/WP-07/python_checks.py
- The weight cache and the interpolation methods are not bound.
- interpolate with equi / cheb1 nodes on both grid types: the same bits with warm caches and after
  clearGlobalCaches(), close to the function.
"""
import math
import sys

import pysgpp

failures = []


def check(cond, msg):
    if not cond:
        failures.append(msg)
        print("FAIL:", msg)


for name in ("BarycentricWeightCache", "BarycentricWeightKey", "getGlobalBarycentricWeightCache",
             "getBarycentricFormula", "InterpolationMethod"):
    check(not hasattr(pysgpp, name), f"{name} is bound")
check(not hasattr(pysgpp.NodeFamily, "getInterpolationMethod"), "getInterpolationMethod is bound")

func = pysgpp.SourceFunc(lambda x: math.exp(-x[0]) * math.cos(x[1]))
point = pysgpp.DataVector([0.3141, 0.7172])
exact = math.exp(-0.3141) * math.cos(0.7172)
for nodes in ("Equidistant", "FirstTypeChebyshev"):
    for offset in (0, 1):
        instr = pysgpp.CompleteSGGenInstr(5, 2)
        instr.setNodeFamily(getattr(pysgpp, f"get{nodes}Nodes")())
        instr.setLvl2GPCntFunc(pysgpp.doublingLvl2GPCntFunction)
        instr.setBoundaryLevelOffset(offset)
        grids = [pysgpp.SparseGrid(instr)]
        if nodes == "Equidistant":
            grids.append(pysgpp.DeltasSparseGrid(instr))
        for grid in grids:
            warm = pysgpp.interpolate(func, point, grid)
            check(pysgpp.interpolate(func, point, grid) == warm, "warm call differs")
            pysgpp.clearGlobalCaches()
            check(pysgpp.interpolate(func, point, grid) == warm, "cold call differs")
            check(abs(warm - exact) < 1e-5, f"{nodes} b{offset}: error {warm - exact}")

print("WP-07 python checks:", "FAILED" if failures else "OK", f"({len(failures)} failures)")
sys.exit(bool(failures))
