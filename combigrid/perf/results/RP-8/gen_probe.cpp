// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file
 * @brief RP-8 probe (WP-134 re-check): complete-SG generation at high d.
 *
 * Times, for CompleteSGGenInstr(4, 50) and (3, 100) (CC nodes, b1, unit cube): the closure
 * generation (genCTCoeffMIClosure) and the SparseGrid / DeltasSparseGrid construction (closure +
 * nodes + order + meta values). Medians of 7 repetitions after one warm-up; the global node storage
 * is cleared before each repetition (cold, as perf_e2e). Public API only. Thread count from
 * OMP_NUM_THREADS.
 */

#include <sgpp_combigrid.hpp>

#include <omp.h>

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <vector>

#include "perf_problems.hpp"

namespace cg = sgpp::combigrid;
namespace perf = sgpp::combigrid::perf;

namespace {

template <class F>
double medianMs(F&& f) {
  using Clock = std::chrono::steady_clock;
  f();
  std::vector<double> s;
  for (int r = 0; r < 7; r++) {
    cg::getGlobalNodeStorage().clear();
    const auto t0 = Clock::now();
    f();
    s.push_back(std::chrono::duration<double, std::milli>(Clock::now() - t0).count());
  }
  std::sort(s.begin(), s.end());
  return s[s.size() / 2];
}

void probe(const cg::LvlType maxLvl, const size_t nDim) {
  cg::CompleteSGGenInstr genInstr(maxLvl, nDim);
  perf::configure(genInstr, "cc", 1, perf::unitDomain(nDim));
  size_t nMI = 0;
  const double tClosure = medianMs([&] { nMI = genInstr.genCTCoeffMIClosure().size(); });
  const double tSG = medianMs([&] { const cg::SparseGrid sg(genInstr); });
  const double tDSG = medianMs([&] { const cg::DeltasSparseGrid dsg(genInstr); });
  std::printf("| CompleteSGGenInstr(%u, %zu) | %d | %zu | %.2f | %.2f | %.2f |\n",
              static_cast<unsigned>(maxLvl), nDim, omp_get_max_threads(), nMI, tClosure, tSG, tDSG);
}

}  // namespace

int main() {
  probe(4, 50);
  probe(3, 100);
  return 0;
}
