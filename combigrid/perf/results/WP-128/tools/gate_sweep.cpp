// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file gate_sweep.cpp
 * @brief WP-128 crossover sweeps of the parallelism gates (needs the temporary sweep build whose
 * gates read the environment variables SGPP_GATE_<NAME> on every use; see build_sweep.sh).
 *
 * Usage: gate_sweep <kind> <d> <L|S> [n] [cost] -- GATEVAR v1,v2,... threads t1,t2,... reps R
 *   kinds: csg (CompleteSGGenInstr closure), sg / dsg (grid construction from a complete
 *   instruction, node storage cleared before each run), mivec (MIVecSGGenInstr from n
 *   anisotropic MIs with 1-norm <= S + SparseGrid), dwc (isDownwardsClosed of a complete set),
 *   interp / interplin (DSG operator call, index cached; cost cheap|c1us|c100us).
 *   Optional "prime": a small cc quadrature before every timed run (OpenBLAS / spin window).
 * Output: one line per (gate value, threads): median and min over R interleaved runs in us.
 */

#include <omp.h>

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <optional>
#include <sgpp_combigrid.hpp>
#include <string>
#include <vector>

#include "../../../../benchmarks/perf/perf_problems.hpp"

using namespace sgpp::combigrid;
using sgpp::base::DataVector;
namespace P = sgpp::combigrid::perf;

namespace {

std::vector<std::string> split(const std::string& s) {
  std::vector<std::string> out;
  size_t start = 0;
  while (start <= s.size()) {
    const size_t end = s.find(',', start);
    out.push_back(s.substr(start, end == std::string::npos ? std::string::npos : end - start));
    if (end == std::string::npos) break;
    start = end + 1;
  }
  return out;
}

double costFunc(const DataVector& x, const std::string& cost) {
  if (cost == "c1us") return P::expensive<P::expSum, P::COST_1US_ITERATIONS, P::CostShape::uniform>(x);
  if (cost == "c100us")
    return P::expensive<P::expSum, P::COST_100US_ITERATIONS, P::CostShape::uniform>(x);
  return P::expSum(x);
}

void prime() {
  static CompleteSGGenInstr gi(5, 5);
  static bool init = false;
  if (!init) {
    P::configure(gi, "cc", 1, P::unitDomain(5));
    init = true;
  }
  static const SparseGrid sg(gi);
  volatile double v = quadrature(SourceFunc(P::expSum), sg);
  (void)v;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 4) {
    std::fprintf(stderr, "see file header\n");
    return 1;
  }
  const std::string kind = argv[1];
  const size_t d = std::stoul(argv[2]);
  const LvlType L = static_cast<LvlType>(std::stoul(argv[3]));
  size_t n = 0;
  std::string cost = "cheap", nodes = "cc", gateVar;
  std::vector<std::string> gateVals{""};
  std::vector<int> threads{16};
  size_t reps = 15;
  bool doPrime = false;
  LvlType boundary = 1;
  for (int i = 4; i < argc; i++) {
    const std::string a = argv[i];
    if (a == "gate") {
      gateVar = argv[++i];
      gateVals = split(argv[++i]);
    } else if (a == "threads") {
      threads.clear();
      for (const auto& t : split(argv[++i])) threads.push_back(std::stoi(t));
    } else if (a == "reps") {
      reps = std::stoul(argv[++i]);
    } else if (a == "n") {
      n = std::stoul(argv[++i]);
    } else if (a == "cost") {
      cost = argv[++i];
    } else if (a == "nodes") {
      nodes = argv[++i];
    } else if (a == "b") {
      boundary = static_cast<LvlType>(std::stoul(argv[++i]));
    } else if (a == "prime") {
      doPrime = true;
    }
  }

  // Fixed inputs (built once, outside the timing)
  const SourceFunc func([cost](const DataVector& x) { return costFunc(x, cost); });
  DataVector point(d);
  for (size_t k = 0; k < d; k++) point[k] = 0.3 + 0.4 * static_cast<double>(k % 7) / 7.0;
  CompleteSGGenInstr genInstr(L, d);
  P::configure(genInstr, nodes, boundary, P::unitDomain(d));
  LvlMIVec aniso = (kind == "mivec") ? P::anisotropicMIs(d, n, L, 42) : LvlMIVec(d, 0);
  std::optional<DeltasSparseGrid> dsg;
  std::optional<LvlMIVec> complete;
  if (kind == "interp" || kind == "interplin") dsg.emplace(genInstr);
  if (kind == "dwc") complete.emplace(LvlMIVec(genInstr.genCTCoeffMIClosure().getMIs()));

  size_t sizeInfo = 0;
  std::function<void()> op;
  if (kind == "csg") {
    op = [&]() { sizeInfo = genInstr.genCTCoeffMIClosure().size(); };
  } else if (kind == "sg") {
    op = [&]() {
      getGlobalNodeStorage().clear();
      const SparseGrid g(genInstr);
      sizeInfo = g.nTG(TGSelection::All);
    };
  } else if (kind == "dsg") {
    op = [&]() {
      getGlobalNodeStorage().clear();
      const DeltasSparseGrid g(genInstr);
      sizeInfo = g.nTG(TGSelection::All);
    };
  } else if (kind == "mivec") {
    op = [&]() {
      MIVecSGGenInstr mi(aniso);
      P::configure(mi, nodes, boundary, P::unitDomain(d));
      const SparseGrid g(mi);
      sizeInfo = g.nTG(TGSelection::All);
    };
  } else if (kind == "dwc") {
    op = [&]() { sizeInfo = complete->isDownwardsClosed() ? complete->nMI() : 0; };
  } else if (kind == "interp") {
    op = [&]() {
      volatile double v = interpolate(func, point, *dsg);
      (void)v;
      sizeInfo = dsg->nTG();
    };
  } else if (kind == "interplin") {
    op = [&]() {
      volatile double v = interpolateLinear(func, point, *dsg);
      (void)v;
      sizeInfo = dsg->nTG();
    };
  } else {
    std::fprintf(stderr, "unknown kind\n");
    return 1;
  }

  // times[config][rep]
  const size_t nConfigs = gateVals.size() * threads.size();
  std::vector<std::vector<double>> times(nConfigs);
  // One block per thread count (switching the team size between runs distorts the timings);
  // inside a block the gate values alternate run by run.
  const size_t nGates = gateVals.size();
  for (size_t ti = 0; ti < threads.size(); ti++) {
    omp_set_num_threads(threads[ti]);
    for (size_t r = 0; r < reps + 2; r++) {
      for (size_t g0 = 0; g0 < nGates; g0++) {
        const size_t g = (r % 2 == 0) ? g0 : nGates - 1 - g0;
        if (!gateVar.empty()) setenv(gateVar.c_str(), gateVals[g].c_str(), 1);
        if (doPrime) prime();
        const auto t0 = std::chrono::steady_clock::now();
        op();
        const auto t1 = std::chrono::steady_clock::now();
        if (r >= 2) {  // two warm-up rounds
          times[g * threads.size() + ti].push_back(
              std::chrono::duration<double, std::micro>(t1 - t0).count());
        }
      }
    }
  }
  for (size_t c = 0; c < nConfigs; c++) {
    std::vector<double>& v = times[c];
    std::sort(v.begin(), v.end());
    std::printf("%s d%zu L%u n%zu %s %s gate=%s t=%d size=%zu median_us=%.1f min_us=%.1f\n",
                kind.c_str(), d, unsigned(L), n, cost.c_str(), gateVar.c_str(),
                gateVals[c / threads.size()].c_str(), threads[c % threads.size()], sizeInfo,
                v[v.size() / 2], v[0]);
  }
  return 0;
}
