#!/usr/bin/python
# Copyright (C) 2008-today The SG++ project
# This file is part of the SG++ project. For conditions of distribution and
# use, please see the copyright notice provided with SG++ or at
# sgpp.sparsegrids.org

## \page example_combigrid_vector_func_dimension_adaptive_quadrature_py Dimension-adaptive quadrature of a vector-valued function (Python)
##
## Dimension-adaptive quadrature of a vector-valued function: three 6-dimensional Gaussians of very
## different magnitudes with different important dimensions (one evaluation gives all three). The
## default maximum norm over the outputs vs. the maximum relative to the magnitude of every output.
## Port of the C++ example
## examples/c++/dimension_adaptive_refinement/vector_func_dimension_adaptive_quadrature.cpp.
##
## With a VectorSourceFunc / CachedVectorSourceFunc, DimAdaptRefQuadGainIndicator reports one
## error contribution per output and ranks a multi-index by a norm of them (setOutputNorm); the
## tolerance compares the norm of the error estimate with the norm of the root's contributions
## (DimAdaptRefCriteria.outputNorm). The norms are the built-in ones (maxNorm,
## sumNorm, euclideanNorm, weightedMaxNorm, relativeMaxNorm). The default maximum judges every
## output at the scale of the largest one, so a small output only gets an absolute accuracy;
## relativeMaxNorm asks for the same relative accuracy of all, here with magnitudes estimated by
## estimateOutputMagnitudes (64 further evaluations).

import math

import pysgpp

N_DIM = 6
N_OUTPUTS = 3


def coefficient(k, j):
    """Coefficient of dimension k for output j (output j depends mostly on dimensions 2 j, ...)."""
    rank = (k + N_DIM - 2 * j) % N_DIM
    return 4.0 / float((rank + 1) * (rank + 1))


def centre(j):
    return 0.2 + 0.25 * j


def magnitude(j):
    return 10.0 ** (-2.0 * j)


def func(x):
    out = []
    for j in range(N_OUTPUTS):
        s = 0.0
        for k in range(len(x)):
            t = coefficient(k, j) * (x[k] - centre(j))
            s += t * t
        out.append(magnitude(j) * math.exp(-s))
    return out


def exact_integral(j):
    product = magnitude(j)
    for k in range(N_DIM):
        a, c = coefficient(k, j), centre(j)
        product *= math.sqrt(math.pi) / (2.0 * a) * (math.erf(a * (1.0 - c)) + math.erf(a * c))
    return product


def root_instr():
    instr = pysgpp.CompleteSGGenInstr(0, N_DIM)
    instr.setDomain((0.0, 1.0))
    instr.setNodeFamily(pysgpp.ClenshawCurtisNodes())
    instr.setGrowthFunction(pysgpp.DoublingGrowth())
    instr.setBoundaryLevelOffset(1)
    return instr


def make_func(counter):
    def counted(x):
        counter[0] += 1
        return func(x)
    try:
        return pysgpp.CachedVectorSourceFunc(counted, N_OUTPUTS)
    except RuntimeError:
        print("(no source-function cache in this build: plain function)")
        return pysgpp.VectorSourceFunc(counted, N_OUTPUTS)


def run(name, norm):
    counter = [0]
    gain = pysgpp.DimAdaptRefQuadGainIndicator(make_func(counter))
    gain.setOutputNorm(norm)
    profit = pysgpp.DimAdaptRefCompositeProductIndicator(gain,
                                                         pysgpp.DimAdaptRefNewPointsIndicator())
    grid = pysgpp.SparseGrid(root_instr())
    criteria = pysgpp.DimAdaptRefCriteria()
    criteria.relTolerance = 1e-6
    criteria.maxEvaluations = 200000
    criteria.maxBulk = 16  # the same result with any number of threads
    criteria.outputNorm = norm
    stats = grid.refine(profit, criteria)

    integral = gain.getIntegral()
    stop = "tolerance" if stats.stopReason == pysgpp.DimAdaptRefStopReason_Tolerance else "budget"
    print(f"{name:<10}  {counter[0]:7d} evaluations, {stats.nMI:4d} tensor grids, stop {stop}")
    for j in range(N_OUTPUTS):
        exact = exact_integral(j)
        print(f"  output {j}: integral {integral[j]:.10e}, relative error "
              f"{abs(integral[j] - exact) / exact:.2e}, error estimate {stats.errorEstimate[j]:.2e}")


run("max", pysgpp.maxNorm())
magnitudes = pysgpp.estimateOutputMagnitudes(pysgpp.VectorSourceFunc(func, N_OUTPUTS),
                                             root_instr().getDomain())
run("relative", pysgpp.relativeMaxNorm(magnitudes))
