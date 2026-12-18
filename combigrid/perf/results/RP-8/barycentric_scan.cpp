// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file
 * @brief RP-8 probe (WP-07 sizing): cost of the generic barycentric formula per call vs. n.
 *
 * For the node counts of the doubling growth (with boundary: n = 2^(l+1) + 1, without:
 * n = 2^(l+1) - 1) on equidistant and Chebyshev-1 nodes, times per call (1 thread, median of 9
 * repetitions of a timed loop of >= ~20 ms):
 * - weights:  tools::barycentricFormulaWeights (the O(n^2) log-space weights);
 * - basis:    BarycentricFormula::basisValues (generic: weights + O(n) pass);
 * - interp:   BarycentricFormula::interpolate (scalar);
 * - sol_basis / sol_interp: the same with precomputed weights (speed of light of a weights cache).
 * Internal helper (tools::barycentricFormulaWeights) included directly.
 */

#include <sgpp_combigrid.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/getters/barycentric_formula_getter.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/interpolation_methods/default_methods/barycentric_formula.hpp>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <span>
#include <string>
#include <vector>

#include "perf_problems.hpp"

namespace cg = sgpp::combigrid;
namespace perf = sgpp::combigrid::perf;

namespace {

volatile double sink = 0.0;

template <class F>
double nsPerCall(F&& f) {
  using Clock = std::chrono::steady_clock;
  size_t reps = 1;
  for (;;) {  // calibrate to >= 20 ms
    const auto t0 = Clock::now();
    for (size_t r = 0; r < reps; r++) f();
    const double s = std::chrono::duration<double>(Clock::now() - t0).count();
    if (s > 0.02) break;
    reps *= 2;
  }
  std::vector<double> samples;
  for (int k = 0; k < 9; k++) {
    const auto t0 = Clock::now();
    for (size_t r = 0; r < reps; r++) f();
    samples.push_back(std::chrono::duration<double>(Clock::now() - t0).count() * 1e9 /
                      static_cast<double>(reps));
  }
  std::sort(samples.begin(), samples.end());
  return samples[samples.size() / 2];
}

void scan(const std::string& family, const bool boundary) {
  cg::NodeFamily* const nodeFamily = perf::nodeFamilyByName(family);
  cg::InterpolationMethod* const method = cg::getBarycentricFormula();
  for (int lvl = 1; lvl <= 9; lvl++) {
    const size_t n = boundary ? (size_t{1} << (lvl + 1)) + 1 : (size_t{1} << (lvl + 1)) - 1;
    const sgpp::base::DataVector nv = nodeFamily->genNodes(n, boundary);
    const std::vector<double> x(nv.begin(), nv.end());
    std::vector<double> values(n), out(n);
    for (size_t i = 0; i < n; i++) values[i] = std::cos(3.0 * x[i]);
    const double pos = 0.3141;
    const std::vector<double> w = cg::tools::barycentricFormulaWeights(x);

    const double tW = nsPerCall([&] { sink = cg::tools::barycentricFormulaWeights(x)[0]; });
    const double tB = nsPerCall([&] {
      method->basisValues(pos, x, out);
      sink = out[0];
    });
    const double tI = nsPerCall([&] { sink = method->interpolate(pos, x, values); });
    const double tSB = nsPerCall([&] {
      double den = 0.0;
      for (size_t i = 0; i < n; i++) {
        out[i] = w[i] / (pos - x[i]);
        den += out[i];
      }
      const double inv = 1.0 / den;
      for (size_t i = 0; i < n; i++) out[i] *= inv;
      sink = out[0];
    });
    const double tSI = nsPerCall([&] {
      double num = 0.0, den = 0.0;
      for (size_t i = 0; i < n; i++) {
        const double f = w[i] / (pos - x[i]);
        num += f * values[i];
        den += f;
      }
      sink = num / den;
    });
    std::printf("| %s | %s | %d | %zu | %.0f | %.0f | %.0f | %.2f | %.0f | %.0f | %.1fx |\n",
                family.c_str(), boundary ? "yes" : "no", lvl, n, tW, tB, tI, tW / double(n * n), tSB, tSI,
                tB / tSB);
  }
}

}  // namespace

int main() {
  std::printf(
      "| family | boundary nodes | level | n | weights ns | basisValues ns | interpolate ns | weights ns / n^2 "
      "| cached basis ns | cached interp ns | basis / cached |\n");
  std::printf("|---|---|---|---|---|---|---|---|---|---|---|\n");
  scan("equi", true);
  scan("equi", false);
  scan("cheb1", false);
  return 0;
}
