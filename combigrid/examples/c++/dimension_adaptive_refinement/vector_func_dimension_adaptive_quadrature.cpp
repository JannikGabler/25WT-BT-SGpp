// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file vector_func_dimension_adaptive_quadrature.cpp
 * @brief Dimension-adaptive quadrature of a vector-valued function (three 6-dimensional Gaussians
 * of very different magnitudes with different important dimensions, one evaluation gives all
 * three): the default maximum norm over the outputs vs. the maximum relative to the magnitude of
 * every output.
 *
 * With @c VectorSourceFunc / @c CachedVectorSourceFunc, @c DimAdaptRefQuadGainIndicator reports
 * one error contribution per output and ranks a multi-index by a norm of them
 * (@c setOutputNorm); the tolerance compares the norm of the error estimate with the norm of the
 * root's contributions (@c DimAdaptRefCriteria::outputNorm). The default maximum judges every
 * output at the scale of the largest one, so a small output only gets an absolute accuracy;
 * @c relativeMaxNorm asks for the same relative accuracy of all, here with magnitudes estimated by
 * @c estimateOutputMagnitudes (64 further evaluations).
 */

#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <memory>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/base/exception/dependency_exception.hpp>
#include <sgpp_combigrid.hpp>
#include <span>
#include <vector>

using sgpp::base::DataVector;
using namespace sgpp::combigrid;  // NOLINT(build/namespaces)

namespace {

constexpr size_t N_DIM = 6;
constexpr size_t N_OUTPUTS = 3;

/// Coefficient of dimension k for output j: output j depends mostly on dimensions 2 j, 2 j + 1, ...
double coefficient(const size_t k, const size_t j) {
  const size_t rank = (k + N_DIM - 2 * j) % N_DIM;
  return 4.0 / static_cast<double>((rank + 1) * (rank + 1));
}
/// Output j: centre 0.2 + 0.25 j, magnitude 10^(-2 j).
double centre(const size_t j) { return 0.2 + 0.25 * static_cast<double>(j); }
double magnitude(const size_t j) { return std::pow(10.0, -2.0 * static_cast<double>(j)); }

void func(const DataVector& x, std::span<double> out) {
  for (size_t j = 0; j < out.size(); j++) {
    double sum = 0.0;
    for (size_t k = 0; k < x.size(); k++) {
      const double t = coefficient(k, j) * (x[k] - centre(j));
      sum += t * t;
    }
    out[j] = magnitude(j) * std::exp(-sum);
  }
}

double exactIntegral(const size_t j) {
  double product = magnitude(j);
  for (size_t k = 0; k < N_DIM; k++) {
    const double a = coefficient(k, j), c = centre(j);
    product *= std::sqrt(M_PI) / (2.0 * a) * (std::erf(a * (1.0 - c)) + std::erf(a * c));
  }
  return product;
}

CompleteSGGenInstr rootInstr() {
  CompleteSGGenInstr instr(0, N_DIM);
  instr.setDomain({0.0, 1.0});
  instr.setNodeFamily(ClenshawCurtisNodes());
  instr.setGrowthFunction(DoublingGrowth());
  instr.setBoundaryLevelOffset(1);
  return instr;
}

/// A cached vector-valued function if SG++ has the cache libraries, else a plain one.
std::unique_ptr<VectorSourceFunc> makeFunc(std::atomic<size_t>& evaluations) {
  auto counted = [&evaluations](const DataVector& x, std::span<double> out) {
    evaluations++;
    func(x, out);
  };
  try {
    return std::make_unique<CachedVectorSourceFunc>(counted, N_OUTPUTS);
  } catch (const sgpp::base::dependency_exception&) {
    std::printf("(no source-function cache in this build: plain function)\n");
    return std::make_unique<VectorSourceFunc>(counted, N_OUTPUTS);
  }
}

/// Refines from the root with @p norm for the ranking and the tolerance; prints the result.
void run(const char* name, const VectorNorm& norm) {
  std::atomic<size_t> evaluations{0};
  const std::unique_ptr<VectorSourceFunc> f = makeFunc(evaluations);
  DimAdaptRefQuadGainIndicator gain(*f);
  gain.setOutputNorm(norm);
  DimAdaptRefNewPointsIndicator newPoints;
  DimAdaptRefCompositeProductIndicator profit(gain, newPoints);

  SparseGrid grid(rootInstr());
  DimAdaptRefCriteria criteria;
  criteria.relTolerance = 1e-6;
  criteria.maxEvaluations = 200000;
  criteria.maxBulk = 16;  // the same result with any number of threads
  criteria.outputNorm = norm;
  const DimAdaptRefStatistics stats = grid.refine(profit, criteria);

  const DataVector integral = gain.getIntegral();
  std::printf("%-10s  %7zu evaluations, %4zu tensor grids, stop %s\n", name, evaluations.load(),
              stats.nMI,
              stats.stopReason == DimAdaptRefStopReason::Tolerance ? "tolerance" : "budget");
  for (size_t j = 0; j < N_OUTPUTS; j++) {
    const double exact = exactIntegral(j);
    std::printf("  output %zu: integral %.10e, relative error %.2e, error estimate %.2e\n", j,
                integral[j], std::abs(integral[j] - exact) / exact, stats.errorEstimate[j]);
  }
}

}  // namespace

int main() {
  run("max", maxNorm());

  const std::vector<double> magnitudes =
      estimateOutputMagnitudes(VectorSourceFunc(func, N_OUTPUTS), rootInstr().getDomain());
  run("relative", relativeMaxNorm(magnitudes));
  return 0;
}
