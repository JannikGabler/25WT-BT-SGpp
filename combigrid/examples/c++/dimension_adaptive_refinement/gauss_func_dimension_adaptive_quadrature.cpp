// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file gauss_func_dimension_adaptive_quadrature.cpp
 * @brief Dimension-adaptive quadrature of an anisotropic 8-dimensional Gaussian: a refinement
 * loop with a cached source function, stopping criteria, and the result compared with the
 * quadrature operator and a complete sparse grid.
 *
 * The recommended setup: a @c CachedSourceFunc (every grid point is evaluated once, across
 * refinement calls and later operator calls) with the indicator
 * @c DimAdaptRefCompositeProductIndicator of @c DimAdaptRefQuadGainIndicator and
 * @c DimAdaptRefNewPointsIndicator (quadrature increment times 1 / new grid points). Without the
 * cache libraries, the example falls back to a plain @c SourceFunc and
 * @c DimAdaptRefTGPointCountIndicator (every tensor grid evaluates all its points).
 */

#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <functional>
#include <memory>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/base/exception/dependency_exception.hpp>
#include <sgpp_combigrid.hpp>

using sgpp::base::DataVector;
using namespace sgpp::combigrid;  // NOLINT(build/namespaces)

namespace {

constexpr size_t N_DIM = 8;

/// Coefficient of dimension k: the first dimensions matter most.
double coefficient(const size_t k) { return 4.0 / static_cast<double>((k + 1) * (k + 1)); }

/// Center of the Gaussian.
constexpr double CENTER = 0.3;

/// f(x) = exp(-sum_k a_k^2 (x_k - 0.3)^2) on [0, 1]^8.
double func(const DataVector& x) {
  double sum = 0.0;
  for (size_t k = 0; k < x.size(); k++) {
    const double t = coefficient(k) * (x[k] - CENTER);
    sum += t * t;
  }
  return std::exp(-sum);
}

/// prod_k sqrt(pi) / (2 a_k) (erf(a_k (1 - c)) + erf(a_k c)).
double exactIntegral() {
  double product = 1.0;
  for (size_t k = 0; k < N_DIM; k++) {
    const double a = coefficient(k);
    product *= std::sqrt(M_PI) / (2.0 * a) * (std::erf(a * (1.0 - CENTER)) + std::erf(a * CENTER));
  }
  return product;
}

/// The grid configuration (Clenshaw-Curtis nodes, doubling growth, boundary from level 1).
CompleteSGGenInstr genInstr(const LvlType maxLvl) {
  CompleteSGGenInstr instr(maxLvl, N_DIM);
  instr.setDomain({0.0, 1.0});
  instr.setNodeFamily(getClenshawCurtisNodes());
  instr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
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

/// Evaluations of the quadrature on @p grid with a plain function: the points of its tensor grids.
size_t quadratureEvaluations(const SparseGrid& grid) {
  size_t points = 0;
  for (const auto& tg : grid.domainTensorGrids()) points += tg.tensorGrid.nGP();
  return points;
}

}  // namespace

int main() {
  // Count the real evaluations (the refinement evaluates in parallel)
  std::atomic<size_t> evaluations{0};
  const std::unique_ptr<SourceFunc> f = makeSourceFunc([&evaluations](const DataVector& x) {
    evaluations++;
    return func(x);
  });
  const bool cached = dynamic_cast<const CachedSourceFunc*>(f.get()) != nullptr;

  // Gain per cost: gain times 1 / cost (the cost indicators rank the cheapest tensor grid first);
  // the gain keeps its tensor-grid quadratures across calls
  DimAdaptRefQuadGainIndicator gain(*f);
  DimAdaptRefNewPointsIndicator newPoints;
  DimAdaptRefTGPointCountIndicator allPoints;
  DimAdaptRefCompositeProductIndicator profit(
      gain, cached ? static_cast<DimAdaptRefIndicator&>(newPoints) : allPoints);

  // Start from the root grid; each call adds at most 20000 requested points and stops early when
  // the error estimate is below 1e-8 times the first increment
  SparseGrid grid(genInstr(0));
  DimAdaptRefCriteria criteria;
  criteria.relTolerance = 1e-8;
  criteria.maxEvaluations = 20000;

  const double exact = exactIntegral();
  std::printf("call  tensor grids  evaluations  error estimate  |integral - exact|\n");
  for (size_t call = 1; call <= 30; call++) {
    const DimAdaptRefStatistics stats = grid.refine(profit, criteria);
    std::printf("%4zu  %12zu  %11zu  %14.3e  %17.3e\n", call, stats.nMI, evaluations.load(),
                stats.errorEstimate[0], std::abs(gain.getIntegral()[0] - exact));
    if (stats.stopReason != DimAdaptRefStopReason::MaxEvaluations) break;
  }

  // The operators work on the refined grid as on any other (with the cache: no new evaluation)
  const size_t before = evaluations.load();
  const double q = quadrature(*f, grid);
  std::printf("quadrature(f, grid) - indicator: %.3e, new evaluations: %zu\n",
              q - gain.getIntegral()[0], evaluations.load() - before);

  // A complete sparse grid with at least as many evaluations, for comparison
  for (LvlType lvl = 1; lvl <= 10; lvl++) {
    const SparseGrid complete(genInstr(lvl));
    if (quadratureEvaluations(complete) < before && lvl < 10) continue;
    const SourceFunc plain(func);
    std::printf("complete grid level %u: %zu evaluations, |integral - exact| = %.3e\n", lvl,
                quadratureEvaluations(complete), std::abs(quadrature(plain, complete) - exact));
    break;
  }
  return 0;
}
