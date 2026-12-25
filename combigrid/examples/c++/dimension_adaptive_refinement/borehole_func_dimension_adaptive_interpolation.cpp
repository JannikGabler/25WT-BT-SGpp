// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file borehole_func_dimension_adaptive_interpolation.cpp
 * @brief Dimension-adaptive interpolation of the borehole function (8 parameters, water flow
 * through a borehole): a surrogate that is refined until its estimated maximum error meets a
 * tolerance, compared with a grid refined for quadrature and with a complete sparse grid.
 *
 * The recommended setup: @c DimAdaptRefInterpGainIndicator with a @c CachedSourceFunc (every grid
 * point is evaluated once, across refinement calls and the interpolation afterwards). The
 * function depends almost linearly on some parameters. Such effects do not change the integral
 * over the domain, so @c DimAdaptRefQuadGainIndicator does not refine them: right for the integral,
 * not for the interpolant. Without the cache libraries, the example uses a plain @c SourceFunc.
 */

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <functional>
#include <memory>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/base/exception/dependency_exception.hpp>
#include <sgpp_combigrid.hpp>
#include <vector>

using sgpp::base::DataVector;
using namespace sgpp::combigrid;  // NOLINT(build/namespaces)

namespace {

/// Parameter ranges: borehole radius and radius of influence, transmissivity and head of the upper
/// aquifer, transmissivity and head of the lower one, borehole length, hydraulic conductivity.
const HyperCubeArea DOMAIN{{0.05, 0.15},  {100.0, 50000.0}, {63070.0, 115600.0}, {990.0, 1110.0},
                           {63.1, 116.0}, {700.0, 820.0},   {1120.0, 1680.0},    {9855.0, 12045.0}};

/// Water flow rate in m^3 / year (between about 10 and 300 on the domain).
double borehole(const DataVector& x) {
  const double logRadii = std::log(x[1] / x[0]);
  const double leakage = 2.0 * x[6] * x[2] / (logRadii * x[0] * x[0] * x[7]);
  return 2.0 * M_PI * x[2] * (x[3] - x[5]) / (logRadii * (1.0 + leakage + x[2] / x[4]));
}

/// The grid configuration (Clenshaw-Curtis nodes, doubling growth, boundary from level 1).
CompleteSGGenInstr genInstr(const LvlType maxLvl) {
  CompleteSGGenInstr instr(maxLvl, DOMAIN.size());
  instr.setDomain(DOMAIN);
  instr.setNodeFamily(ClenshawCurtisNodes());
  instr.setGrowthFunction(DoublingGrowth());
  instr.setBoundaryLevelOffset(1);
  return instr;
}

/// A cached source function if SG++ has the cache libraries, else a plain one.
std::unique_ptr<SourceFunc> makeSourceFunc(const std::function<double(const DataVector&)>& f) {
  try {
    return std::make_unique<CachedSourceFunc>(f);
  } catch (const sgpp::base::dependency_exception&) {
    std::printf("(no source-function cache in this build: plain function)\n");
    return std::make_unique<SourceFunc>(f);
  }
}

/// Points spread over the domain (additive recurrence with square roots of primes).
std::vector<DataVector> validationPoints(const size_t nPoints) {
  constexpr double PRIMES[] = {2, 3, 5, 7, 11, 13, 17, 19};
  std::vector<DataVector> points(nPoints, DataVector(DOMAIN.size()));
  for (size_t p = 0; p < nPoints; p++) {
    for (size_t k = 0; k < DOMAIN.size(); k++) {
      const double unit = std::fmod(static_cast<double>(p + 1) * std::sqrt(PRIMES[k]), 1.0);
      points[p][k] = DOMAIN[k].first + unit * (DOMAIN[k].second - DOMAIN[k].first);
    }
  }
  return points;
}

/// The largest error of the interpolant on @p grid at the validation points.
double maxError(const SourceFunc& f, const SparseGrid& grid) {
  double error = 0.0;
  for (const DataVector& point : validationPoints(200)) {
    error = std::max(error, std::abs(interpolate(f, point, grid) - borehole(point)));
  }
  return error;
}

}  // namespace

int main() {
  // Count the real evaluations (the refinement evaluates in parallel)
  std::atomic<size_t> evaluations{0};
  const auto countedFunc = [&evaluations](const DataVector& x) {
    evaluations++;
    return borehole(x);
  };

  // The indicator: the change of the interpolant at 64 fixed points. relTolerance refers to the
  // value at the center of the domain (about 70): stop at an estimated maximum error of about 0.07
  const std::unique_ptr<SourceFunc> f = makeSourceFunc(countedFunc);
  DimAdaptRefInterpGainIndicator interpGain(*f);
  DimAdaptRefCriteria criteria;
  criteria.relTolerance = 1e-3;
  criteria.maxEvaluations = 5000;  // per call

  SparseGrid grid(genInstr(0));
  std::printf("call  tensor grids  evaluations  error estimate  max. error\n");
  for (size_t call = 1; call <= 30; call++) {
    const DimAdaptRefStatistics stats = grid.refine(interpGain, criteria);
    const size_t used = evaluations.load();
    std::printf("%4zu  %12zu  %11zu  %14.3e  %10.3e\n", call, stats.nMI, used,
                stats.errorEstimate[0], maxError(*f, grid));
    if (stats.stopReason != DimAdaptRefStopReason::MaxEvaluations) break;
  }
  const size_t used = evaluations.load();

  // The same tolerance with the indicator for quadrature: satisfied at once, but not for the
  // interpolant (the grid is good for the integral only)
  const SourceFunc plain(borehole);
  DimAdaptRefQuadGainIndicator quadGain(plain);
  SparseGrid quadGrid(genInstr(0));
  criteria.maxEvaluations = 100000;
  const DimAdaptRefStatistics quadStats = quadGrid.refine(quadGain, criteria);
  std::printf(
      "refined for quadrature: %zu tensor grids, relative error estimate %.1e, max. error %.3e\n",
      quadStats.nMI, quadStats.errorEstimate[0] / quadStats.rootErrorContributions[0],
      maxError(plain, quadGrid));

  // A complete sparse grid with at least as many evaluations, for comparison
  for (LvlType lvl = 1; lvl <= 6; lvl++) {
    evaluations = 0;
    const std::unique_ptr<SourceFunc> g = makeSourceFunc(countedFunc);
    const SparseGrid complete(genInstr(lvl));
    interpolate(*g, validationPoints(1)[0], complete);
    if (evaluations.load() < used && lvl < 6) continue;
    std::printf("complete grid level %u: %zu evaluations, max. error %.3e\n", lvl,
                evaluations.load(), maxError(*g, complete));
    break;
  }
  return 0;
}
