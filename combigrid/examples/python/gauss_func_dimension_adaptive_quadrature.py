#!/usr/bin/python
# Copyright (C) 2008-today The SG++ project
# This file is part of the SG++ project. For conditions of distribution and
# use, please see the copyright notice provided with SG++ or at
# sgpp.sparsegrids.org

## \page example_combigrid_gauss_func_dimension_adaptive_quadrature_py Dimension-adaptive quadrature (Python)
##
## Dimension-adaptive quadrature of an anisotropic 8-dimensional Gaussian
## \f[
##   f\colon [0, 1]^8 \to \mathbb{R},\quad
##   f(x) := \exp\Big(-\sum_{k=1}^{8} a_k^2 (x_k - 0.3)^2\Big),\quad a_k := \frac{4}{k^2}:
## \f]
## a refinement loop with a cached source function and stopping criteria, the result compared with
## the quadrature operator and a complete sparse grid. Port of the C++ example
## examples/c++/dimension_adaptive_refinement/gauss_func_dimension_adaptive_quadrature.cpp.
##
## The recommended setup: a CachedSourceFunc (every grid point is evaluated once, across refinement
## calls and later operator calls) with the indicator DimAdaptRefCompositeProductIndicator of
## DimAdaptRefQuadGainIndicator and DimAdaptRefNewPointsIndicator (quadrature increment times
## 1 / new grid points). Without the cache libraries, the example falls back to a plain SourceFunc
## and DimAdaptRefTGPointCountIndicator (every tensor grid evaluates all its points).
##
## The indicators hold the source function and their parts by reference in C++; their Python
## objects keep them alive, so temporaries may be passed.

import math

import pysgpp

N_DIM = 8
CENTER = 0.3


## Coefficient of dimension k: the first dimensions matter most.
def coefficient(k):
  return 4.0 / ((k + 1) * (k + 1))


evaluations = 0


## The callable receives the coordinates of a point as a tuple of floats. The refinement evaluates
## it from several threads; Python serializes the calls (GIL).
def func(x):
  global evaluations
  evaluations += 1
  s = 0.0
  for k in range(len(x)):
    t = coefficient(k) * (x[k] - CENTER)
    s += t * t
  return math.exp(-s)


def exact_integral():
  product = 1.0
  for k in range(N_DIM):
    a = coefficient(k)
    product *= math.sqrt(math.pi) / (2.0 * a) * (math.erf(a * (1.0 - CENTER)) +
                                                 math.erf(a * CENTER))
  return product


## The grid configuration (Clenshaw-Curtis nodes, doubling growth, boundary from level 1).
def gen_instr(max_lvl):
  instr = pysgpp.CompleteSGGenInstr(max_lvl, N_DIM)
  instr.setDomain((0.0, 1.0))
  instr.setNodeFamily(pysgpp.getClenshawCurtisNodes())
  instr.setLvl2GPCntFunc(pysgpp.doublingLvl2GPCntFunction)
  instr.setBoundaryLevelOffset(1)
  return instr


## Evaluations of the quadrature on a grid with a plain function: the points of its tensor grids.
def quadrature_evaluations(grid):
  return sum(tg.tensorGrid.nGP() for tg in grid.getDomainTensorGrids())


# A cached source function if SG++ has the cache libraries, else a plain one
try:
  f = pysgpp.CachedSourceFunc(func)
  cached = True
except RuntimeError:
  print("(no source-function cache in this build: plain function)")
  f = pysgpp.SourceFunc(func)
  cached = False

# Gain per cost: gain times 1 / cost (the cost indicators rank the cheapest tensor grid first); the
# gain keeps its tensor-grid quadratures across calls
gain = pysgpp.DimAdaptRefQuadGainIndicator(f)
cost = (pysgpp.DimAdaptRefNewPointsIndicator() if cached else
        pysgpp.DimAdaptRefTGPointCountIndicator())
profit = pysgpp.DimAdaptRefCompositeProductIndicator(gain, cost)

# Start from the root grid; each call adds at most 20000 requested points and stops early when the
# error estimate is below 1e-8 times the first increment
grid = pysgpp.SparseGrid(gen_instr(0))
criteria = pysgpp.DimAdaptRefCriteria()
criteria.relTolerance = 1e-8
criteria.maxEvaluations = 20000

exact = exact_integral()
print("call  tensor grids  evaluations  error estimate  |integral - exact|")
for call in range(1, 31):
  stats = grid.refine(profit, criteria)
  print(f"{call:4d}  {stats.nMI:12d}  {evaluations:11d}  {stats.errorEstimate[0]:14.3e}  "
        f"{abs(gain.getIntegral()[0] - exact):17.3e}")
  if stats.stopReason != pysgpp.DimAdaptRefStopReason_MaxEvaluations:
    break

# The operators work on the refined grid as on any other (with the cache: no new evaluation)
before = evaluations
q = pysgpp.quadrature(f, grid)
print(f"quadrature(f, grid) - indicator: {q - gain.getIntegral()[0]:.3e}, "
      f"new evaluations: {evaluations - before}")

# A complete sparse grid with at least as many evaluations, for comparison
for lvl in range(1, 11):
  complete = pysgpp.SparseGrid(gen_instr(lvl))
  if quadrature_evaluations(complete) < before and lvl < 10:
    continue
  plain = pysgpp.SourceFunc(func)
  print(f"complete grid level {lvl}: {quadrature_evaluations(complete)} evaluations, "
        f"|integral - exact| = {abs(pysgpp.quadrature(plain, complete) - exact):.3e}")
  break
