#!/usr/bin/python
# Copyright (C) 2008-today The SG++ project
# This file is part of the SG++ project. For conditions of distribution and
# use, please see the copyright notice provided with SG++ or at
# sgpp.sparsegrids.org

## \page example_combigrid_borehole_func_dimension_adaptive_interpolation_py Dimension-adaptive interpolation (Python)
##
## Dimension-adaptive interpolation of the borehole function (8 parameters, water flow through a
## borehole): a surrogate that is refined until its estimated maximum error meets a tolerance,
## compared with a grid refined for quadrature. Port of the C++ example
## examples/c++/dimension_adaptive_refinement/borehole_func_dimension_adaptive_interpolation.cpp.
##
## The recommended setup: DimAdaptRefInterpGainIndicator with a CachedSourceFunc (every grid point is
## evaluated once, across refinement calls and the interpolation afterwards). The function depends
## almost linearly on some parameters. Such effects do not change the integral over the domain, so
## DimAdaptRefQuadGainIndicator does not refine them: right for the integral, not for the
## interpolant. Without the cache libraries, the example uses a plain SourceFunc.

import math

import pysgpp

## Parameter ranges: borehole radius and radius of influence, transmissivity and head of the upper
## aquifer, transmissivity and head of the lower one, borehole length, hydraulic conductivity.
DOMAIN = [(0.05, 0.15), (100.0, 50000.0), (63070.0, 115600.0), (990.0, 1110.0), (63.1, 116.0),
          (700.0, 820.0), (1120.0, 1680.0), (9855.0, 12045.0)]

evaluations = 0


## Water flow rate in m^3 / year (between about 10 and 300 on the domain).
def borehole(x):
  log_radii = math.log(x[1] / x[0])
  leakage = 2.0 * x[6] * x[2] / (log_radii * x[0] * x[0] * x[7])
  return 2.0 * math.pi * x[2] * (x[3] - x[5]) / (log_radii * (1.0 + leakage + x[2] / x[4]))


def counted_func(x):
  global evaluations
  evaluations += 1
  return borehole(x)


## The grid configuration (Clenshaw-Curtis nodes, doubling growth, boundary from level 1).
def gen_instr(max_lvl):
  instr = pysgpp.CompleteSGGenInstr(max_lvl, len(DOMAIN))
  instr.setDomain(DOMAIN)
  instr.setNodeFamily(pysgpp.ClenshawCurtisNodes())
  instr.setGrowthFunction(pysgpp.DoublingGrowth())
  instr.setBoundaryLevelOffset(1)
  return instr


## Points spread over the domain (additive recurrence with square roots of primes).
def validation_points(n_points):
  steps = [math.sqrt(prime) for prime in (2, 3, 5, 7, 11, 13, 17, 19)]
  return [[a + math.fmod((p + 1) * step, 1.0) * (b - a) for (a, b), step in zip(DOMAIN, steps)]
          for p in range(n_points)]


## The largest error of the interpolant at the validation points.
def max_error(f, grid):
  return max(abs(pysgpp.interpolate(f, pysgpp.DataVector(point), grid) - borehole(point))
             for point in validation_points(50))


# A cached source function if SG++ has the cache libraries, else a plain one
try:
  f = pysgpp.CachedSourceFunc(counted_func)
except RuntimeError:
  print("(no source-function cache in this build: plain function)")
  f = pysgpp.SourceFunc(counted_func)

# The indicator: the change of the interpolant at 64 fixed points (or at own points, a list of
# DataVector as second argument). relTolerance refers to the value at the center of the domain
# (about 70): stop at an estimated maximum error of about 0.07
interp_gain = pysgpp.DimAdaptRefInterpGainIndicator(f)
criteria = pysgpp.DimAdaptRefCriteria()
criteria.relTolerance = 1e-3
criteria.maxEvaluations = 5000  # per call

grid = pysgpp.SparseGrid(gen_instr(0))
print("call  tensor grids  evaluations  error estimate  max. error")
for call in range(1, 31):
  stats = grid.refine(interp_gain, criteria)
  print(f"{call:4d}  {stats.nMI:12d}  {evaluations:11d}  {stats.errorEstimate[0]:14.3e}  "
        f"{max_error(f, grid):10.3e}")
  if stats.stopReason != pysgpp.DimAdaptRefStopReason_MaxEvaluations:
    break

# The same tolerance with the indicator for quadrature: satisfied at once, but not for the
# interpolant (the grid is good for the integral only)
quad_grid = pysgpp.SparseGrid(gen_instr(0))
criteria.maxEvaluations = 100000
quad_stats = quad_grid.refine(pysgpp.DimAdaptRefQuadGainIndicator(f), criteria)
relative_estimate = quad_stats.errorEstimate[0] / quad_stats.rootErrorContributions[0]
print(f"refined for quadrature: {quad_stats.nMI} tensor grids, relative error estimate "
      f"{relative_estimate:.1e}, max. error {max_error(f, quad_grid):.3e}")
