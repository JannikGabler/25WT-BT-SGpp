// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file perf_reference.cpp
 * @brief Reference outputs of the combigrid performance suite, used to verify optimized code.
 *
 * PROTECTED FILE (see combigrid/perf/README.md). Uses the public API of the module only.
 *
 * Prints one JSON object per case (JSON lines). Every case contains
 * - @c values / @c exact:  numerical results (quadrature value, interpolated values) and their
 *                          exact values; the reference check compares the @em errors,
 * - @c magnitude, @c sumAbsCoeffs, @c sumGP: quantities for the round-off floor of the check,
 * - @c ints:   integer data that must not change (number of tensor grids, number of grid points,
 *              order-independent hash of all (level multi-index, coefficient) pairs),
 * - @c floats: checksum of all node positions (relative tolerance),
 * - @c info:   informative data whose change is reported but allowed (number of evaluations).
 *
 * Group refine/ (dimension-adaptive refinement): the configurations of the e2e group refine/ at
 * smaller budgets with the cheap integrands; values = the gain indicator's integrals, ints also the
 * refined closure with its coefficients and the requested points (a different refined set is a
 * functional change). DeltasSparseGrid cases (refine/dsg/...): the same refinement on a deltas
 * sparse grid (the same set as the SparseGrid case of the same configuration), plus the value of
 * the quadrature of Genz osc on the refined grid.
 *
 * Boundary offsets b2 / b3 and bnone (no boundary nodes on any level): the coarse levels (bnone:
 * all levels) have several inner nodes and no boundary nodes, which selects other quadrature rules
 * and interpolation weights than b0 / b1. Multilinear interpolation takes 0 and 1 as the outer cell
 * ends of these levels (the same interpolant as with b0, computed on other nodes). The sizes are
 * small on purpose: at high levels the combination hides an error of a coarse level.
 *
 * Usage: perf_reference [--list] [--filter REGEX] [--threads N]
 * The check is performed by combigrid/perf/scripts/perf.py refcheck.
 */

#include <omp.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <limits>
#include <memory>
#include <optional>
#include <regex>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_composite_product_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_interp_gain_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_new_points_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_quad_gain_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_tg_point_count_indicator.hpp>
#include <sgpp/combigrid/functions/source_functions/caching/cached_source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/caching/cached_vector_source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/linear_interpolation.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include "perf_harness.hpp"
#include "perf_problems.hpp"

using sgpp::combigrid::CachedSourceFunc;
using sgpp::combigrid::CachedVectorSourceFunc;
using sgpp::combigrid::CompleteSGGenInstr;
using sgpp::combigrid::CTCoeffType;
using sgpp::combigrid::DeltasSparseGrid;
using sgpp::combigrid::DimAdaptRefCompositeProductIndicator;
using sgpp::combigrid::DimAdaptRefCriteria;
using sgpp::combigrid::DimAdaptRefIndicator;
using sgpp::combigrid::DimAdaptRefInterpGainIndicator;
using sgpp::combigrid::DimAdaptRefNewPointsIndicator;
using sgpp::combigrid::DimAdaptRefQuadGainIndicator;
using sgpp::combigrid::DimAdaptRefTGPointCountIndicator;
using sgpp::combigrid::HyperCubeArea;
using sgpp::combigrid::LvlMIVec;
using sgpp::combigrid::LvlType;
using sgpp::combigrid::MIVecSGGenInstr;
using sgpp::combigrid::SGGenInstr;
using sgpp::combigrid::SourceFunc;
using sgpp::combigrid::SparseGrid;
using sgpp::combigrid::VectorSourceFunc;
using sgpp::combigrid::perf::DataVector;
using sgpp::combigrid::perf::fmtDouble;
using sgpp::combigrid::perf::jsonString;

namespace perf = sgpp::combigrid::perf;

namespace {

uint64_t mix(uint64_t z) {
  z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
  z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
  return z ^ (z >> 31);
}

std::string hex(const uint64_t value) {
  static const char* const digits = "0123456789abcdef";
  std::string out(16, '0');
  for (int i = 15; i >= 0; i--) out[static_cast<size_t>(15 - i)] = digits[(value >> (4 * i)) & 0xF];
  return out;
}

/// Data of one reference case.
struct Record {
  std::string name;
  std::string op;
  std::vector<double> values;
  std::vector<double> exact;
  double magnitude = 1.0;
  double sumAbsCoeffs = 0.0;
  double sumGP = 0.0;
  std::vector<std::pair<std::string, std::string>> ints;  // values as strings
  std::vector<std::pair<std::string, double>> floats;
  std::vector<std::pair<std::string, double>> info;

  std::string json() const {
    auto array = [](const std::vector<double>& v) {
      std::string s = "[";
      for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + fmtDouble(v[i]);
      return s + "]";
    };
    std::string s = "{\"case\":" + jsonString(name) + ",\"op\":" + jsonString(op) +
                    ",\"values\":" + array(values) + ",\"exact\":" + array(exact) +
                    ",\"magnitude\":" + fmtDouble(magnitude) +
                    ",\"sumAbsCoeffs\":" + fmtDouble(sumAbsCoeffs) +
                    ",\"sumGP\":" + fmtDouble(sumGP) + ",\"ints\":{";
    for (size_t i = 0; i < ints.size(); i++) {
      s += (i ? "," : "") + jsonString(ints[i].first) + ":" + jsonString(ints[i].second);
    }
    s += "},\"floats\":{";
    for (size_t i = 0; i < floats.size(); i++) {
      s += (i ? "," : "") + jsonString(floats[i].first) + ":" + fmtDouble(floats[i].second);
    }
    s += "},\"info\":{";
    for (size_t i = 0; i < info.size(); i++) {
      s += (i ? "," : "") + jsonString(info[i].first) + ":" + fmtDouble(info[i].second);
    }
    return s + "}}";
  }
};

/// Structure data of a (deltas) sparse grid: independent of the order of the tensor grids.
template <typename Grid>
void addStructure(Record& record, const Grid& grid) {
  uint64_t tgHash = 0;
  size_t sumGP = 0;
  double sumAbsCoeffs = 0.0;
  double nodeChecksum = 0.0;

  // The node checksum of the reference is taken on the unit nodes
  for (const auto& tgData : grid.unitTensorGrids()) {
    uint64_t h = 0x243f6a8885a308d3ULL;
    for (const LvlType lvl : tgData.mi) h = mix(h ^ (static_cast<uint64_t>(lvl) + 1));
    h = mix(h ^ static_cast<uint64_t>(static_cast<int64_t>(tgData.coefficient) + (1LL << 32)));
    tgHash += h;

    sumGP += tgData.tensorGrid.nGP();
    sumAbsCoeffs += std::abs(static_cast<double>(tgData.coefficient));

    const auto& nPerDim = tgData.tensorGrid.getGPCntPerDim();
    const DataVector& nodes = tgData.tensorGrid.getNodesPerDim();
    size_t offset = 0;
    for (size_t k = 0; k < nPerDim.size(); k++) {
      for (size_t i = 0; i < nPerDim[k]; i++) {
        nodeChecksum += nodes[offset + i] * static_cast<double>((k + 1) * (i % 7 + 1));
      }
      offset += nPerDim[k];
    }
  }

  record.sumGP = static_cast<double>(sumGP);
  record.sumAbsCoeffs = sumAbsCoeffs;
  record.ints.emplace_back("nTG", std::to_string(grid.nTG()));
  record.ints.emplace_back("sumGP", std::to_string(sumGP));
  record.ints.emplace_back("tgHash", hex(tgHash));
  record.floats.emplace_back("nodeChecksum", nodeChecksum);
}

/// Source function that counts its evaluations.
struct CountingFunc {
  double (*func)(const DataVector&);
  std::shared_ptr<std::atomic<size_t>> count = std::make_shared<std::atomic<size_t>>(0);

  SourceFunc sourceFunc() const {
    auto f = func;
    auto c = count;
    return SourceFunc([f, c](const DataVector& x) {
      c->fetch_add(1, std::memory_order_relaxed);
      return f(x);
    });
  }
};

using CaseFunc = std::function<Record()>;

constexpr LvlType NO_BOUNDARY = std::numeric_limits<LvlType>::max();

/// Boundary offset in a case name: "b<offset>" or "bnone" (no boundary nodes).
std::string boundaryName(const LvlType boundary) {
  return boundary == NO_BOUNDARY ? "bnone" : "b" + std::to_string(boundary);
}

std::string cfg(const std::string& nodes, const LvlType boundary, const size_t nDim,
                const LvlType maxLvl) {
  return nodes + "/" + boundaryName(boundary) + "/d" + std::to_string(nDim) + "/L" +
         std::to_string(maxLvl);
}

struct Integrand {
  std::string name;
  double (*func)(const DataVector&);
  double (*exact)(const HyperCubeArea&);
  bool shifted;  // shifted domain (else unit cube)
};

double uqExact(const HyperCubeArea& domain) { return perf::uqIntegral(domain.size()); }

const Integrand EXP_SHIFTED{"exp-shifted", perf::expSum, perf::expSumIntegral, true};
const Integrand SIN_UNIT{"sin-unit", perf::sinProd, perf::sinProdIntegral, false};
const Integrand UQ_UNIT{"uq-unit", perf::uqIntegrand, uqExact, false};

template <typename Grid>
CaseFunc quadCase(const std::string& name, const std::string& nodes, const LvlType boundary,
                  const size_t nDim, const LvlType maxLvl, const Integrand& integrand,
                  const bool linearGrowth = false) {
  return [=]() {
    const HyperCubeArea domain =
        integrand.shifted ? perf::shiftedDomain(nDim) : perf::unitDomain(nDim);
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, nodes, boundary, domain);
    if (linearGrowth) perf::setLinearGrowth(genInstr);
    const Grid grid(genInstr);
    const CountingFunc counting{integrand.func};

    Record record;
    record.name = name;
    record.op = "quad";
    record.values.push_back(quadrature(counting.sourceFunc(), grid));
    record.exact.push_back(integrand.exact(domain));
    record.magnitude = std::abs(record.exact[0]);
    addStructure(record, grid);
    record.info.emplace_back("nEvals", static_cast<double>(counting.count->load()));
    return record;
  };
}

CaseFunc mivecCase(const std::string& name, const std::string& nodes, const LvlType boundary,
                   const size_t nDim, const LvlType maxSum, const size_t nMI) {
  return [=]() {
    const HyperCubeArea domain = perf::shiftedDomain(nDim);
    const LvlMIVec mis = perf::anisotropicMIs(nDim, nMI, maxSum, 3000 + nDim);
    MIVecSGGenInstr genInstr(mis);
    perf::configure(genInstr, nodes, boundary, domain);
    const SparseGrid grid(genInstr);
    const CountingFunc counting{perf::expSum};

    Record record;
    record.name = name;
    record.op = "quad";
    record.values.push_back(quadrature(counting.sourceFunc(), grid));
    record.exact.push_back(perf::expSumIntegral(domain));
    record.magnitude = std::abs(record.exact[0]);
    addStructure(record, grid);
    record.info.emplace_back("nEvals", static_cast<double>(counting.count->load()));

    // Coefficients of the full downwards closure (including zero coefficients)
    // (the hash below is a sum over the multi-indices: independent of the closure's order)
    const sgpp::combigrid::CTCoeffMIClosure withCoeffs{LvlMIVec(mis)};
    const auto coeffs = withCoeffs.getCoefficients();
    const sgpp::combigrid::LvlMIVecView closure = withCoeffs.getMIs();
    uint64_t closureHash = 0;
    for (size_t i = 0; i < closure.nMI(); i++) {
      uint64_t h = 0x13198a2e03707344ULL;
      for (size_t k = 0; k < nDim; k++) h = mix(h ^ (static_cast<uint64_t>(closure[i][k]) + 1));
      closureHash += mix(h ^ static_cast<uint64_t>(static_cast<int64_t>(coeffs[i]) + (1LL << 32)));
    }
    record.ints.emplace_back("closureSize", std::to_string(closure.nMI()));
    record.ints.emplace_back("closureCoeffHash", hex(closureHash));
    return record;
  };
}

template <typename Grid = SparseGrid>
CaseFunc interpCase(const std::string& name, const bool linear, const std::string& nodes,
                    const LvlType boundary, const size_t nDim, const LvlType maxLvl) {
  return [=]() {
    const HyperCubeArea domain = perf::shiftedDomain(nDim);
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, nodes, boundary, domain);
    const Grid grid(genInstr);
    const CountingFunc counting{perf::cosProd};
    const SourceFunc sourceFunc = counting.sourceFunc();

    Record record;
    record.name = name;
    record.op = linear ? "interplin" : "interp";
    for (const DataVector& point : perf::randomPoints(domain, 8, 4000 + nDim)) {
      record.values.push_back(linear ? interpolateLinear(sourceFunc, point, grid)
                                     : interpolate(sourceFunc, point, grid));
      record.exact.push_back(perf::cosProd(point));
    }
    record.magnitude = 1.0;  // max |cosProd|
    addStructure(record, grid);
    record.info.emplace_back("nEvals", static_cast<double>(counting.count->load()));
    return record;
  };
}

/// MIVecSGGenInstr from the MI set of the expensive/mivec e2e cases (unit cube), quadrature of
/// an expensive perf::expSum on a (deltas) sparse grid.
template <typename Grid>
CaseFunc expensiveMivecCase(const std::string& name, const LvlType maxSum, const size_t nDim,
                            const size_t nMI, const Integrand& integrand) {
  return [=]() {
    const HyperCubeArea domain = perf::unitDomain(nDim);
    const LvlMIVec mis = perf::anisotropicMIs(nDim, nMI, maxSum, 2000 + nDim);
    MIVecSGGenInstr genInstr(mis);
    perf::configure(genInstr, "cc", 1, domain);
    const Grid grid(genInstr);
    const CountingFunc counting{integrand.func};

    Record record;
    record.name = name;
    record.op = "quad";
    record.values.push_back(quadrature(counting.sourceFunc(), grid));
    record.exact.push_back(integrand.exact(domain));
    record.magnitude = std::abs(record.exact[0]);
    addStructure(record, grid);
    record.info.emplace_back("nEvals", static_cast<double>(counting.count->load()));
    return record;
  };
}

/// Quadrature with a CachedSourceFunc (default configuration): info cacheInserts = number of
/// distinct points (concurrent misses of one point may evaluate it twice, so the evaluation count
/// would depend on the timing).
CaseFunc cachedQuadCase(const std::string& name, const size_t nDim, const LvlType maxLvl,
                        const Integrand& integrand) {
  return [=]() {
    const HyperCubeArea domain = perf::unitDomain(nDim);
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, "cc", 1, domain);
    const SparseGrid grid(genInstr);
    const CachedSourceFunc cachedFunc(integrand.func);

    Record record;
    record.name = name;
    record.op = "quad";
    record.values.push_back(quadrature(cachedFunc, grid));
    record.exact.push_back(integrand.exact(domain));
    record.magnitude = std::abs(record.exact[0]);
    addStructure(record, grid);
    record.info.emplace_back("cacheInserts", static_cast<double>(cachedFunc.statistics().inserts));
    return record;
  };
}

/// Interpolation of an expensive perf::expSum on [0, 1]^d (boundary offset 1) at 8 fixed points.
template <typename Grid>
CaseFunc expensiveInterpCase(const std::string& name, const bool linear, const std::string& nodes,
                             const size_t nDim, const LvlType maxLvl,
                             double (*func)(const DataVector&)) {
  return [=]() {
    const HyperCubeArea domain = perf::unitDomain(nDim);
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, nodes, 1, domain);
    const Grid grid(genInstr);
    const CountingFunc counting{func};
    const SourceFunc sourceFunc = counting.sourceFunc();

    Record record;
    record.name = name;
    record.op = linear ? "interplin" : "interp";
    for (const DataVector& point : perf::randomPoints(domain, 8, 4000 + nDim)) {
      record.values.push_back(linear ? interpolateLinear(sourceFunc, point, grid)
                                     : interpolate(sourceFunc, point, grid));
      record.exact.push_back(perf::expSum(point));
    }
    record.magnitude = std::exp(0.5 * static_cast<double>(nDim));  // max of expSum
    addStructure(record, grid);
    record.info.emplace_back("nEvals", static_cast<double>(counting.count->load()));
    return record;
  };
}

using perf::CostShape;
const Integrand EXP_UNIT_1US{
    "exp-unit-c1us", perf::expensive<perf::expSum, perf::COST_1US_ITERATIONS, CostShape::uniform>,
    perf::expSumIntegral, false};
const Integrand EXP_UNIT_1US_RAMP{
    "exp-unit-c1us-ramp", perf::expensive<perf::expSum, perf::COST_1US_ITERATIONS, CostShape::ramp>,
    perf::expSumIntegral, false};

/// Group expensive/ (the configurations of the expensive e2e cases at reduced sizes, with the
/// 1 us integrands; values equal the cheap functions' values bitwise), quadrature and MI vectors.
void addExpensiveQuadCases(std::vector<std::pair<std::string, CaseFunc>>& cases) {
  auto add = [&](const std::string& name, CaseFunc func) { cases.emplace_back(name, func); };
  for (const auto& [nDim, maxLvl] : std::vector<std::pair<size_t, LvlType>>{{10, 3}, {20, 2}}) {
    const std::string cfgName = cfg("cc", 1, nDim, maxLvl) + "/" + EXP_UNIT_1US.name;
    add("expensive/quad/sg/" + cfgName,
        quadCase<SparseGrid>("expensive/quad/sg/" + cfgName, "cc", 1, nDim, maxLvl, EXP_UNIT_1US));
    add("expensive/quad/dsg/" + cfgName,
        quadCase<DeltasSparseGrid>("expensive/quad/dsg/" + cfgName, "cc", 1, nDim, maxLvl,
                                   EXP_UNIT_1US));
  }
  const std::string cachedName =
      "expensive/quad/sg/" + cfg("cc", 1, 10, 3) + "/exp-unit-c1us-cached";
  add(cachedName, cachedQuadCase(cachedName, 10, 3, EXP_UNIT_1US));
  const std::string mivec = "cc/b1/d15/S5/n300/";
  add("expensive/mivec/sg/" + mivec + EXP_UNIT_1US.name,
      expensiveMivecCase<SparseGrid>("expensive/mivec/sg/" + mivec + EXP_UNIT_1US.name, 5, 15, 300,
                                     EXP_UNIT_1US));
  add("expensive/mivec/dsg/" + mivec + EXP_UNIT_1US.name,
      expensiveMivecCase<DeltasSparseGrid>("expensive/mivec/dsg/" + mivec + EXP_UNIT_1US.name, 5,
                                           15, 300, EXP_UNIT_1US));
  add("expensive/mivec/sg/" + mivec + EXP_UNIT_1US_RAMP.name,
      expensiveMivecCase<SparseGrid>("expensive/mivec/sg/" + mivec + EXP_UNIT_1US_RAMP.name, 5, 15,
                                     300, EXP_UNIT_1US_RAMP));
}

/// Group expensive/, interpolation: global (cc) and multilinear (equi) at d5 L4.
void addExpensiveInterpCases(std::vector<std::pair<std::string, CaseFunc>>& cases) {
  auto add = [&](const std::string& name, CaseFunc func) { cases.emplace_back(name, func); };
  auto exp1us = perf::expensive<perf::expSum, perf::COST_1US_ITERATIONS, CostShape::uniform>;
  auto exp1usRamp = perf::expensive<perf::expSum, perf::COST_1US_ITERATIONS, CostShape::ramp>;
  for (const bool linear : {false, true}) {
    const std::string nodes = linear ? "equi" : "cc";
    const std::string prefix = std::string("expensive/") + (linear ? "interplin" : "interp");
    const std::string config = cfg(nodes, 1, 5, 4) + "/exp-unit-c1us";
    add(prefix + "/sg/" + config,
        expensiveInterpCase<SparseGrid>(prefix + "/sg/" + config, linear, nodes, 5, 4, exp1us));
    add(prefix + "/dsg/" + config, expensiveInterpCase<DeltasSparseGrid>(
                                       prefix + "/dsg/" + config, linear, nodes, 5, 4, exp1us));
    add(prefix + "/sg/" + config + "-ramp",
        expensiveInterpCase<SparseGrid>(prefix + "/sg/" + config + "-ramp", linear, nodes, 5, 4,
                                        exp1usRamp));
  }
}

/// Order-independent hash of a closure with its coefficients (zero coefficients included).
uint64_t closureCoeffHash(const sgpp::combigrid::CTCoeffMIClosure& closure) {
  uint64_t hash = 0;
  for (size_t i = 0; i < closure.size(); i++) {
    const auto entry = closure[i];  // (multi-index, coefficient)
    uint64_t h = 0x13198a2e03707344ULL;
    for (const LvlType lvl : entry.first) h = mix(h ^ (static_cast<uint64_t>(lvl) + 1));
    hash += mix(h ^ static_cast<uint64_t>(static_cast<int64_t>(entry.second) + (1LL << 32)));
  }
  return hash;
}

/// A refinement of the group refine/ (configuration as in perf_e2e, smaller budgets).
struct RefineRef {
  std::string genz;  // "gauss", "osc" or "cont"
  size_t nDim;
  LvlType boundary;  // NO_BOUNDARY: no boundary nodes
  LvlType startLvl;
  std::string indicator;  // "gain", "product" or "interp" (interpolation gain, scalar functions)
  size_t calls;
  size_t budget;
  bool cached;
  size_t nOutputs;  // > 1: perf::genzGaussVector
  bool dsg = false;  // DeltasSparseGrid (then also the quadrature of Genz osc on the refined grid)
};

double genzExact(const RefineRef& r, const size_t output) {
  if (r.genz == "osc") return perf::genzOscIntegral(r.nDim);
  if (r.genz == "cont") return perf::genzContIntegral(r.nDim);
  return perf::genzGaussIntegral(r.nDim, perf::GENZ_GAUSS_OUTPUTS[output]);
}

/// The source function of a refinement case (scalar or vector-valued, counted or cached) and its
/// indicators (gain; product = gain x 1 / new points if cached, x 1 / tensor grid points else).
struct RefineFunc {
  explicit RefineFunc(const RefineRef& r) {
    auto counter = count;
    if (r.nOutputs > 1) {
      auto func = [counter](const DataVector& x, std::span<double> out) {
        counter->fetch_add(1, std::memory_order_relaxed);
        perf::genzGaussVector(x, out);
      };
      if (r.cached) {
        cachedVector = std::make_unique<CachedVectorSourceFunc>(func, r.nOutputs);
        gain = std::make_unique<DimAdaptRefQuadGainIndicator>(*cachedVector);
      } else {
        vectorFunc = std::make_unique<VectorSourceFunc>(func, r.nOutputs);
        gain = std::make_unique<DimAdaptRefQuadGainIndicator>(*vectorFunc);
      }
    } else {
      double (*f)(const DataVector&) = r.genz == "osc"    ? perf::genzOsc
                                       : r.genz == "cont" ? perf::genzCont
                                                          : perf::genzGauss;
      auto func = [counter, f](const DataVector& x) {
        counter->fetch_add(1, std::memory_order_relaxed);
        return f(x);
      };
      if (r.cached) {
        cachedScalar = std::make_unique<CachedSourceFunc>(func);
        gain = std::make_unique<DimAdaptRefQuadGainIndicator>(*cachedScalar);
      } else {
        scalarFunc = std::make_unique<SourceFunc>(func);
        gain = std::make_unique<DimAdaptRefQuadGainIndicator>(*scalarFunc);
      }
    }
    if (r.indicator == "interp") {
      const SourceFunc& f = r.cached ? *cachedScalar : *scalarFunc;
      interp = std::make_unique<DimAdaptRefInterpGainIndicator>(f);
    }
    if (r.indicator == "product") {
      if (r.cached) {
        cost = std::make_unique<DimAdaptRefNewPointsIndicator>();
      } else {
        cost = std::make_unique<DimAdaptRefTGPointCountIndicator>();
      }
      product = std::make_unique<DimAdaptRefCompositeProductIndicator>(*gain, *cost);
    }
  }

  DimAdaptRefIndicator& indicator() {
    if (interp) return *interp;
    return product ? static_cast<DimAdaptRefIndicator&>(*product) : *gain;
  }

  /// Distinct points evaluated through a cache (cached functions only).
  size_t cacheInserts() const {
    return cachedScalar ? cachedScalar->statistics().inserts : cachedVector->statistics().inserts;
  }

  std::shared_ptr<std::atomic<size_t>> count = std::make_shared<std::atomic<size_t>>(0);
  std::unique_ptr<SourceFunc> scalarFunc;
  std::unique_ptr<CachedSourceFunc> cachedScalar;
  std::unique_ptr<VectorSourceFunc> vectorFunc;
  std::unique_ptr<CachedVectorSourceFunc> cachedVector;
  std::unique_ptr<DimAdaptRefQuadGainIndicator> gain;
  std::unique_ptr<DimAdaptRefInterpGainIndicator> interp;
  std::unique_ptr<DimAdaptRefIndicator> cost;
  std::unique_ptr<DimAdaptRefCompositeProductIndicator> product;
};

/// The results of a refinement: the integrals of the quadrature gain; for the interpolation gain
/// the interpolant on the refined grid at two points.
void addRefineValues(Record& record, const RefineRef& r, const RefineFunc& func,
                     const sgpp::combigrid::SparseGridBase& grid) {
  if (func.interp) {
    double (*f)(const DataVector&) = r.genz == "cont" ? perf::genzCont : perf::genzGauss;
    for (const double coordinate : {0.4, 0.85}) {
      const DataVector point(r.nDim, coordinate);
      const auto& sg = dynamic_cast<const SparseGrid&>(grid);
      record.values.push_back(sgpp::combigrid::interpolate(SourceFunc(f), point, sg));
      record.exact.push_back(f(point));
      record.magnitude = std::max(record.magnitude, std::abs(record.exact.back()));
    }
    return;
  }
  const DataVector integral = func.gain->getIntegral();
  for (size_t j = 0; j < integral.size(); j++) {
    record.values.push_back(integral[j]);
    record.exact.push_back(genzExact(r, j));
    record.magnitude = std::max(record.magnitude, std::abs(record.exact.back()));
  }
}

/// Refinement from a complete start grid (cc, unit cube) in r.calls calls with a fixed bulk size
/// (thread-count-independent sets): @ref addRefineValues and the structure of the refined grid
/// (closure with coefficients).
template <typename Grid>
CaseFunc refineCase(const std::string& name, const RefineRef& r) {
  return [=]() {
    CompleteSGGenInstr genInstr(r.startLvl, r.nDim);
    perf::configure(genInstr, "cc", r.boundary, perf::unitDomain(r.nDim));
    Grid grid(genInstr);
    RefineFunc func(r);
    DimAdaptRefCriteria criteria;
    criteria.maxBulk = 64;
    criteria.maxEvaluations = r.budget / r.calls;
    size_t requested = 0;
    for (size_t call = 0; call < r.calls; call++) {
      requested += grid.refine(func.indicator(), criteria).requestedPoints;
    }

    Record record;
    record.name = name;
    record.op = "refine";
    addRefineValues(record, r, func, grid);
    if (r.dsg) {
      record.values.push_back(sgpp::combigrid::quadrature(SourceFunc(perf::genzOsc), grid));
      record.exact.push_back(perf::genzOscIntegral(r.nDim));
      record.magnitude = std::max(record.magnitude, std::abs(record.exact.back()));
    }
    addStructure(record, grid);
    const sgpp::combigrid::CTCoeffMIClosure& closure = grid.getCTCoeffMIClosure();
    record.ints.emplace_back("closureSize", std::to_string(closure.size()));
    record.ints.emplace_back("closureCoeffHash", hex(closureCoeffHash(closure)));
    record.ints.emplace_back("requestedPoints", std::to_string(requested));
    if (r.cached) {
      record.info.emplace_back("cacheInserts", static_cast<double>(func.cacheInserts()));
    } else {
      record.info.emplace_back("nEvals", static_cast<double>(func.count->load()));
    }
    return record;
  };
}

std::string refineRefName(const RefineRef& r) {
  const std::string start = r.startLvl > 0 ? "L" + std::to_string(r.startLvl) : "root";
  return std::string("refine/") + (r.dsg ? "dsg" : "sg") + "/cc/" + boundaryName(r.boundary) +
         "/d" + std::to_string(r.nDim) + "/" + start + "/" + r.indicator + "/s" +
         std::to_string(r.calls) + "/n" + std::to_string(r.budget) + "/" + r.genz +
         (r.nOutputs > 1 ? "-m" + std::to_string(r.nOutputs) : "") + (r.cached ? "-cached" : "");
}

/// Group refine/: the e2e configurations at budgets of 50 000 requested points (low d: 200 000).
void addRefineCases(std::vector<std::pair<std::string, CaseFunc>>& cases) {
  const std::vector<RefineRef> refs{
      {"gauss", 100, 1, 0, "product", 10, 50000, false, 1},
      {"gauss", 100, 1, 0, "product", 1, 50000, false, 1},
      {"osc", 50, 1, 0, "gain", 10, 50000, false, 1},
      {"gauss", 10, 1, 0, "product", 10, 50000, false, 1},
      {"gauss", 100, NO_BOUNDARY, 0, "product", 10, 50000, false, 1},
      {"cont", 2, 0, 0, "product", 10, 200000, false, 1},
      {"gauss", 50, 1, 0, "product", 10, 50000, true, 1},
      {"gauss", 10, 1, 3, "product", 1, 50000, true, 1},
      {"gauss", 50, 1, 0, "product", 10, 50000, true, 16},
      // Interpolation gain
      {"gauss", 50, 1, 0, "interp", 10, 50000, true, 1},
      {"cont", 5, 1, 0, "interp", 5, 50000, false, 1},
      // DeltasSparseGrid counterparts (the same sets as the SparseGrid cases above)
      {"gauss", 100, 1, 0, "product", 10, 50000, false, 1, true},
      {"gauss", 50, 1, 0, "product", 10, 50000, true, 1, true},
      {"cont", 2, 0, 0, "product", 10, 200000, false, 1, true},
  };
  for (const RefineRef& r : refs) {
    cases.emplace_back(refineRefName(r), r.dsg ? refineCase<DeltasSparseGrid>(refineRefName(r), r)
                                               : refineCase<SparseGrid>(refineRefName(r), r));
  }
}

template <typename Grid>
void addQuadCase(std::vector<std::pair<std::string, CaseFunc>>& cases, const std::string& grid,
                 const std::string& nodes, const LvlType boundary, const size_t nDim,
                 const LvlType maxLvl) {
  const std::string name =
      "quad/" + grid + "/" + cfg(nodes, boundary, nDim, maxLvl) + "/" + EXP_SHIFTED.name;
  cases.emplace_back(name, quadCase<Grid>(name, nodes, boundary, nDim, maxLvl, EXP_SHIFTED));
}

template <typename Grid>
void addInterpCase(std::vector<std::pair<std::string, CaseFunc>>& cases, const std::string& grid,
                   const std::string& nodes, const LvlType boundary, const size_t nDim,
                   const LvlType maxLvl, const bool linear = false) {
  const std::string name = (linear ? "interplin/" : "interp/") + grid + "/" +
                           cfg(nodes, boundary, nDim, maxLvl) + "/cos-shifted";
  cases.emplace_back(name, interpCase<Grid>(name, linear, nodes, boundary, nDim, maxLvl));
}

/// Node sets with several inner nodes and no boundary nodes: boundary offsets 2 and 3 (quadrature
/// and global interpolation x nested family x grid type), global interpolation without boundary
/// nodes on any level, and quadrature with first-type Chebyshev nodes (b0: all sets with boundary
/// nodes; b3: levels 0 to 2 without, 3 and 4 with them).
/// Interpolation stops at level 3: from level 4 on (31 inner nodes) equidistant nodes amplify the
/// round-off visibly.
void addBoundaryOffsetCases(std::vector<std::pair<std::string, CaseFunc>>& cases) {
  for (const std::string nodes : {"equi", "cc"}) {
    for (const LvlType boundary : {2u, 3u}) {
      addQuadCase<SparseGrid>(cases, "sg", nodes, boundary, 3, 4);
      addQuadCase<DeltasSparseGrid>(cases, "dsg", nodes, boundary, 3, 4);
      addInterpCase<SparseGrid>(cases, "sg", nodes, boundary, 3, 3);
      addInterpCase<DeltasSparseGrid>(cases, "dsg", nodes, boundary, 3, 3);
    }
  }
  addInterpCase<SparseGrid>(cases, "sg", "cc", NO_BOUNDARY, 2, 5);
  addInterpCase<DeltasSparseGrid>(cases, "dsg", "cc", NO_BOUNDARY, 2, 5);
  for (const LvlType boundary : {0u, 3u}) {  // first-type nodes are not nested: no DSG
    addQuadCase<SparseGrid>(cases, "sg", "cheb1", boundary, 3, 4);
  }
}

/// Multilinear interpolation with boundary offsets 2 and 3 (nested family x grid type), and global
/// interpolation with first-type Chebyshev nodes and offsets 1 and 3 (b1: one inner node on level
/// 0, boundary nodes above; b3: 1, 3 and 7 inner nodes on levels 0 to 2, boundary nodes above).
/// d = 2, as in d = 3 the larger combination error hides more errors of the outer cells.
void addInterpBoundaryOffsetCases(std::vector<std::pair<std::string, CaseFunc>>& cases) {
  for (const std::string nodes : {"equi", "cc"}) {
    for (const LvlType boundary : {2u, 3u}) {
      addInterpCase<SparseGrid>(cases, "sg", nodes, boundary, 2, 3, true);
      addInterpCase<DeltasSparseGrid>(cases, "dsg", nodes, boundary, 2, 3, true);
    }
  }
  for (const LvlType boundary : {1u, 3u}) {  // first-type nodes are not nested: no DSG
    addInterpCase<SparseGrid>(cases, "sg", "cheb1", boundary, 2, 4);
  }
}

/// Quadrature with linear growth (l + 1 inner nodes on level l; "-linear" after the node family):
/// node sets with even counts, which the doubling growth never has. They select the trapezoidal
/// rule of the equidistant nodes (with boundary nodes, and without them: other end weights) and
/// the other parity in the weight formulas of the Chebyshev nodes. Small levels: at higher ones
/// the combination hides the error of the coarse rules.
void addLinearGrowthCases(std::vector<std::pair<std::string, CaseFunc>>& cases) {
  auto add = [&](const std::string& nodes, const LvlType boundary, const LvlType maxLvl) {
    const std::string name =
        "quad/sg/" + cfg(nodes + "-linear", boundary, 2, maxLvl) + "/" + EXP_SHIFTED.name;
    cases.emplace_back(name, quadCase<SparseGrid>(name, nodes, boundary, 2, maxLvl, EXP_SHIFTED,
                                                  /*linearGrowth=*/true));
  };
  add("equi", 0, 4);
  add("equi", 3, 4);
  add("equi", NO_BOUNDARY, 3);
  for (const std::string nodes : {"cc", "cheb1"}) {
    add(nodes, 0, 4);
    add(nodes, NO_BOUNDARY, 4);
  }
}

std::vector<std::pair<std::string, CaseFunc>> allCases() {
  std::vector<std::pair<std::string, CaseFunc>> cases;
  auto add = [&](const std::string& name, CaseFunc func) { cases.emplace_back(name, func); };

  const std::vector<std::pair<size_t, LvlType>> quadSizes{{1, 9}, {2, 8}, {3, 7}, {5, 5}, {8, 3}};
  for (const std::string nodes : {"equi", "cc"}) {
    for (const LvlType boundary : {0u, 1u}) {
      for (const auto& [nDim, maxLvl] : quadSizes) {
        for (const Integrand* integrand : {&EXP_SHIFTED, &SIN_UNIT}) {
          const std::string name =
              "quad/sg/" + cfg(nodes, boundary, nDim, maxLvl) + "/" + integrand->name;
          add(name, quadCase<SparseGrid>(name, nodes, boundary, nDim, maxLvl, *integrand));
        }
        const std::string name =
            "quad/dsg/" + cfg(nodes, boundary, nDim, maxLvl) + "/" + EXP_SHIFTED.name;
        add(name, quadCase<DeltasSparseGrid>(name, nodes, boundary, nDim, maxLvl, EXP_SHIFTED));
      }
    }
  }
  for (const auto& [nDim, maxLvl] : std::vector<std::pair<size_t, LvlType>>{{2, 10}, {5, 6},
                                                                            {10, 3}}) {
    const std::string sgName = "quad/sg/" + cfg("cc", 0, nDim, maxLvl) + "/" + UQ_UNIT.name;
    add(sgName, quadCase<SparseGrid>(sgName, "cc", 0, nDim, maxLvl, UQ_UNIT));
    const std::string dsgName = "quad/dsg/" + cfg("cc", 0, nDim, maxLvl) + "/" + UQ_UNIT.name;
    add(dsgName, quadCase<DeltasSparseGrid>(dsgName, "cc", 0, nDim, maxLvl, UQ_UNIT));
  }

  for (const std::string nodes : {"equi", "cc"}) {
    for (const auto& [nDim, maxSum, nMI] :
         std::vector<std::tuple<size_t, LvlType, size_t>>{{3, 8, 40}, {6, 7, 80}, {10, 6, 60}}) {
      const std::string name = "mivec/sg/" + nodes + "/b1/d" + std::to_string(nDim) + "/S" +
                               std::to_string(maxSum) + "/n" + std::to_string(nMI) +
                               "/exp-shifted";
      add(name, mivecCase(name, nodes, 1, nDim, maxSum, nMI));
    }
  }

  const std::vector<std::pair<size_t, LvlType>> interpSizes{{1, 6}, {2, 5}, {3, 4}, {5, 3}};
  // Equidistant nodes: small levels, as the values of high ones consist of amplified round-off
  const std::vector<std::pair<size_t, LvlType>> equiInterpSizes{{1, 3}, {2, 3}, {3, 4}, {5, 3}};
  for (const auto& [nodes, boundary] : std::vector<std::pair<std::string, LvlType>>{
           {"cc", 0}, {"cc", 1}, {"cheb1", 0}, {"equi", 0}}) {
    for (const auto& [nDim, maxLvl] : nodes == "equi" ? equiInterpSizes : interpSizes) {
      const std::string name = "interp/sg/" + cfg(nodes, boundary, nDim, maxLvl) + "/cos-shifted";
      add(name, interpCase(name, false, nodes, boundary, nDim, maxLvl));
      if (nodes != "cheb1") {  // Deltas sparse grids need nested nodes
        const std::string dsgName =
            "interp/dsg/" + cfg(nodes, boundary, nDim, maxLvl) + "/cos-shifted";
        add(dsgName, interpCase<DeltasSparseGrid>(dsgName, false, nodes, boundary, nDim, maxLvl));
      }
    }
  }
  const std::vector<std::pair<size_t, LvlType>> linearSizes{{1, 6}, {2, 6}, {3, 5}, {5, 4}};
  for (const std::string nodes : {"equi", "cc"}) {
    for (const LvlType boundary : {0u, 1u}) {
      for (const auto& [nDim, maxLvl] : linearSizes) {
        const std::string name =
            "interplin/sg/" + cfg(nodes, boundary, nDim, maxLvl) + "/cos-shifted";
        add(name, interpCase(name, true, nodes, boundary, nDim, maxLvl));
        const std::string dsgName =
            "interplin/dsg/" + cfg(nodes, boundary, nDim, maxLvl) + "/cos-shifted";
        add(dsgName, interpCase<DeltasSparseGrid>(dsgName, true, nodes, boundary, nDim, maxLvl));
      }
    }
  }
  addExpensiveQuadCases(cases);
  addExpensiveInterpCases(cases);
  addRefineCases(cases);
  addBoundaryOffsetCases(cases);
  addInterpBoundaryOffsetCases(cases);
  addLinearGrowthCases(cases);
  return cases;
}

}  // namespace

int main(int argc, char** argv) {
  bool list = false;
  std::optional<std::regex> filter;

  for (int i = 1; i < argc; i++) {
    const std::string arg = argv[i];
    if (arg == "--list") {
      list = true;
    } else if (arg == "--filter" && i + 1 < argc) {
      filter.emplace(argv[++i]);
    } else if (arg == "--threads" && i + 1 < argc) {
      omp_set_num_threads(std::stoi(argv[++i]));
    } else if (arg == "--build-info") {
      std::printf("%s\n", perf::buildInfoJson().c_str());
      return 0;
    } else {
      std::fprintf(stderr, "Usage: perf_reference [--list] [--filter REGEX] [--threads N]\n");
      return 2;
    }
  }

  for (const auto& [name, func] : allCases()) {
    if (filter && !std::regex_search(name, *filter)) continue;
    if (list) {
      std::printf("%s\n", name.c_str());
    } else {
      std::printf("%s\n", func().json().c_str());
      std::fflush(stdout);
    }
  }
  return 0;
}
