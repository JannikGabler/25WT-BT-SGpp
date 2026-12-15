// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file
 * @brief RP-7 probe (WP-115 sizing): cost of the DSG quadrature index on refined MI sets.
 *
 * Refines a SparseGrid like the e2e group refine/ (CC nodes, b1, unit cube, gauss, gain x 1/TG
 * points, maxBulk 64, one call with the given budget), then builds a DeltasSparseGrid and a
 * SparseGrid from its closure (MIVecSGGenInstr) and times, with a near-free integrand (the
 * operator's own work dominates):
 * - the DSG / SG generation from the closure;
 * - DSG quadrature with the cross-call cache off (index built in the call), on (first call: built
 *   and stored; second call: reused).
 * The index cost is (cache off) - (cache on, second call). Medians of 5 repetitions, 1 and 16
 * threads. Public API only.
 */

#include <sgpp_combigrid.hpp>

#include <omp.h>

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <vector>

#include "perf_problems.hpp"

using sgpp::base::DataVector;
namespace perf = sgpp::combigrid::perf;
using sgpp::combigrid::CompleteSGGenInstr;
using sgpp::combigrid::DeltasSparseGrid;
using sgpp::combigrid::DeltasSparseGridQuadratureOptions;
using sgpp::combigrid::DimAdaptRefCompositeProductIndicator;
using sgpp::combigrid::DimAdaptRefCriteria;
using sgpp::combigrid::DimAdaptRefQuadGainIndicator;
using sgpp::combigrid::DimAdaptRefTGPointCountIndicator;
using sgpp::combigrid::MIVecSGGenInstr;
using sgpp::combigrid::SourceFunc;
using sgpp::combigrid::SparseGrid;

namespace {

using Clock = std::chrono::steady_clock;

double ms(Clock::time_point start) {
  return std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}

double median(std::vector<double> v) {
  std::sort(v.begin(), v.end());
  return v[v.size() / 2];
}

double nearlyFree(const DataVector& x) { return x[0]; }

void probe(size_t nDim, size_t budget) {
  CompleteSGGenInstr start(0, nDim);
  perf::configure(start, "cc", 1, perf::unitDomain(nDim));
  SparseGrid sg(start);
  SourceFunc gauss(perf::genzGauss);
  DimAdaptRefQuadGainIndicator gain(gauss);
  DimAdaptRefTGPointCountIndicator cost;
  DimAdaptRefCompositeProductIndicator product(gain, cost);
  DimAdaptRefCriteria criteria;
  criteria.maxBulk = 64;
  criteria.maxEvaluations = budget;
  sg.refine(product, criteria);

  MIVecSGGenInstr instr(sg.getCTCoeffMIClosure());
  perf::configure(instr, "cc", 1, perf::unitDomain(nDim));
  const SourceFunc f(nearlyFree);
  DeltasSparseGridQuadratureOptions on, off;
  off.useCrossCallOperatorDataCache = false;

  for (int threads : {1, 16}) {
    omp_set_num_threads(threads);
    std::vector<double> genDSG, genSG, qOff, qFirst, qSecond;
    for (int rep = 0; rep < 5; rep++) {
      auto t = Clock::now();
      DeltasSparseGrid dsg(instr);
      genDSG.push_back(ms(t));
      t = Clock::now();
      SparseGrid sg2(instr);
      genSG.push_back(ms(t));
      t = Clock::now();
      volatile double r = quadrature(f, dsg, off);
      qOff.push_back(ms(t));
      t = Clock::now();
      r = quadrature(f, dsg, on);
      qFirst.push_back(ms(t));
      t = Clock::now();
      r = quadrature(f, dsg, on);
      qSecond.push_back(ms(t));
      (void)r;
    }
    std::printf("| d%zu n%zu | %zu | %zu | %d | %.2f | %.2f | %.2f | %.2f | %.2f | %.2f |\n", nDim,
                budget, sg.getCTCoeffMIClosure().size(), DeltasSparseGrid(instr).nTG(), threads,
                median(genDSG), median(genSG), median(qOff), median(qFirst), median(qSecond),
                median(qOff) - median(qSecond));
  }
}

}  // namespace

int main() {
  std::printf(
      "| refined set | MIs | DSG TGs | threads | DSG gen ms | SG gen ms | quad cache off ms | "
      "quad 1st (build+store) ms | quad 2nd (reuse) ms | index ≈ off − 2nd ms |\n"
      "|---|---|---|---|---|---|---|---|---|---|\n");
  probe(10, 1000000);
  probe(50, 2000000);
  probe(100, 2000000);
  return 0;
}
