// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file deltas_sparse_grid_global_interpolation_test.cpp
 * @brief Boost.Test cases for the global interpolation operator on a deltas sparse grid
 * (@c interpolate on a @c DeltasSparseGrid) and its index (@c misc::DSGGlobalInterpIndex).
 *
 * The operator computes the same combination-technique interpolant as @c interpolate on the
 * @c SparseGrid of the same generation instruction, but evaluates every grid point once and
 * weights it with its global weight. The tests compare both operators (up to round-off, scaled
 * with the Lebesgue constants of the 1D rules) over node families, boundary level offsets,
 * domains, grids, dimensions and query points, count the evaluations (each point the SparseGrid
 * operator evaluates exactly once, no other point) and compare the vector-valued overloads with
 * the scalar one.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <omp.h>

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <numeric>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/growth_functions/doubling_growth.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/deltas_sparse_grid_global_interpolation_index.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/deltas_sparse_grid_global_interpolation_tools.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/deltas_sparse_grid_quadrature_tools.hpp>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>

#include "weight_test_tools.hpp"

using namespace sgpp::combigrid;
using DataVector = sgpp::base::DataVector;

namespace {

/// Non-polynomial, not separable test function.
double testFunc(const DataVector& x) {
  double sqDist = 0.0;
  for (size_t i = 0; i < x.size(); i++) {
    const double c = 0.3 + 0.1 * static_cast<double>(i);
    sqDist += (x[i] - c) * (x[i] - c);
  }
  return std::exp(-sqDist) * (1.0 + 0.5 * x[0]) + 0.25 * x[x.size() - 1];
}

/// Three outputs: testFunc, a product of cosines, a constant.
void testFuncVec(const DataVector& x, const std::span<double> out) {
  out[0] = testFunc(x);
  double prod = 1.0;
  for (size_t i = 0; i < x.size(); i++) prod *= std::cos(x[i] + 0.1 * static_cast<double>(i));
  out[1] = prod;
  out[2] = 2.5;
}

/// Dimension i: [-0.5 + 0.1 i, 1.0 + 0.2 i].
HyperCubeArea shiftedDomain(const size_t nDim) {
  HyperCubeArea domain(nDim);
  for (size_t i = 0; i < nDim; i++) {
    domain[i] = {-0.5 + 0.1 * static_cast<double>(i), 1.0 + 0.2 * static_cast<double>(i)};
  }
  return domain;
}

/// One test configuration (complete grid of level maxLvl, or anisotropic MIs).
struct Config {
  std::string nodes;
  LvlType boundary;
  bool unitDomain;
  size_t nDim;
  bool mivec;
  LvlType maxLvl = 3;
};

/// Anisotropic MIs (closure computed by MIVecSGGenInstr): 3 e_0, (1, ..., 1), 2 e_{d-1}, and
/// (2, 1, 0, ...) for d >= 2.
LvlMIVec anisotropicMIs(const size_t nDim) {
  LvlMI first(nDim, 0), ones(nDim, 1), last(nDim, 0), mixed(nDim, 0);
  first[0] = 3;
  last[nDim - 1] = 2;
  std::vector<LvlMI> mis{first, ones, last};
  if (nDim >= 2) {
    mixed[0] = 2;
    mixed[1] = 1;
    mis.push_back(mixed);
  }
  return LvlMIVec(mis);
}

/// The generation instruction of @p config (@p miVec: storage of the MIs, must outlive it).
std::unique_ptr<SGGenInstr> makeGenInstr(const Config& config, LvlMIVec& miVec) {
  std::unique_ptr<SGGenInstr> genInstr;
  if (config.mivec) {
    miVec = anisotropicMIs(config.nDim);
    genInstr = std::make_unique<MIVecSGGenInstr>(miVec);
  } else {
    genInstr = std::make_unique<CompleteSGGenInstr>(config.maxLvl, config.nDim);
  }
  genInstr->setNodeFamily(config.nodes == "cc" ? NodeFamily(ClenshawCurtisNodes())
                                               : EquidistantNodes());
  genInstr->setGrowthFunction(DoublingGrowth());
  genInstr->setBoundaryLevelOffset(config.boundary);
  genInstr->setDomain(config.unitDomain ? HyperCubeArea(config.nDim, {0.0, 1.0})
                                        : shiftedDomain(config.nDim));
  return genInstr;
}

/// Query points: two interior ones, one on nodes of every level (the domain's midpoint in every
/// coordinate), one on the domain's boundary (lower and upper bounds alternating), one mixing a
/// node, the boundary and interior coordinates.
std::vector<DataVector> testPoints(const HyperCubeArea& domain) {
  const size_t nDim = domain.size();
  std::vector<DataVector> points(5, DataVector(nDim));
  for (size_t i = 0; i < nDim; i++) {
    const double lo = domain[i].first, width = domain[i].second - domain[i].first;
    const double di = static_cast<double>(i);
    points[0][i] = lo + width * std::fmod(0.137 + 0.311 * di, 1.0);
    points[1][i] = lo + width * std::fmod(0.871 + 0.577 * di, 1.0);
    points[2][i] = lo + 0.5 * width;
    points[3][i] = (i % 2 == 0) ? lo : domain[i].second;
    points[4][i] = (i % 3 == 0)   ? lo + 0.25 * width
                   : (i % 3 == 1) ? domain[i].second
                                  : lo + width * 0.6180339887;
  }
  return points;
}

/// Combinations of nodes, boundary offsets, domains, dimensions 1-4 and grids.
std::vector<Config> lowDimConfigs() {
  std::vector<Config> result;
  for (const std::string nodes : {"equi", "cc"}) {
    for (const LvlType boundary : {0u, 1u, 2u}) {
      for (const bool unitDomain : {true, false}) {
        for (size_t nDim = 1; nDim <= 4; nDim++) {
          for (const bool mivec : {false, true}) {
            result.push_back({nodes, boundary, unitDomain, nDim, mivec});
          }
        }
      }
    }
  }
  return result;
}

/// Larger grids: parallel path (d5 L5, d11, d12), deep levels (cc; equidistant interpolation of
/// high degree is dominated by round-off).
std::vector<Config> largeConfigs() {
  return {{"equi", 1, false, 5, false, 5},  {"cc", 0, true, 5, false, 4},
          {"equi", 1, false, 11, false, 2}, {"cc", 2, false, 12, false, 2},
          {"cc", 0, false, 2, false, 9},    {"cc", 1, true, 1, false, 7},
          {"equi", 0, false, 2, false, 5}};
}

std::string describe(const Config& c, const size_t pointIdx) {
  return c.nodes + " b" + std::to_string(c.boundary) + (c.unitDomain ? " unit" : " shifted") +
         " d" + std::to_string(c.nDim) + (c.mivec ? " mivec" : " L" + std::to_string(c.maxLvl)) +
         " point " + std::to_string(pointIdx);
}

/**
 * Scale of the round-off of both operators at @p point: sum over the tensor grids of |c_l| times
 * the product of the 1D Lebesgue sums sum_i |L_i(x_j)| (bounds the sum of |W_p| over the grid
 * points), times max |f| (bounded by 2 for testFunc on the test domains).
 */
double roundOffScale(const SparseGrid& sg, const DataVector& point) {
  const SGCoreAttributes& coreAttributes = sg.getCoreAttributes();
  const DataVector normPoint = tools::normalizeDataVector(point, coreAttributes.getDomain());
  double scale = 0.0;
  for (const auto& tgData : sg.domainTensorGrids()) {
    double product = 1.0;
    for (size_t j = 0; j < sg.nDim(); j++) {
      const GPCntType nNodes = tgData.tensorGrid.getGPCntPerDim()[j];
      const NodeFamily nodeFamily = coreAttributes.getNodeFamilyForDim(j);
      const bool includeBoundary = tgData.mi[j] >= coreAttributes.getBoundaryLevelOffset();
      const DataVector nodesVec = nodeFamily->genNodes(nNodes, includeBoundary);
      const std::vector<double> nodes(nodesVec.begin(), nodesVec.end());
      const std::vector<double> weights =
          weight_test_tools::basisValues(nodeFamily, includeBoundary, normPoint[j], nodes);
      double lebesgue = 0.0;
      for (const double w : weights) lebesgue += std::abs(w);
      product *= lebesgue;
    }
    scale += std::abs(tgData.coefficient) * product;
  }
  return 2.0 * scale;
}

/// Tolerance of a comparison with the SparseGrid operator.
double tolerance(const SparseGrid& sg, const DataVector& point) {
  return 64.0 * 0x1p-52 * (1.0 + roundOffScale(sg, point));
}

void checkEqualsSparseGridOperator(const std::vector<Config>& configs) {
  for (const Config& config : configs) {
    LvlMIVec miVec(config.nDim, 0);
    const std::unique_ptr<SGGenInstr> genInstr = makeGenInstr(config, miVec);
    const SparseGrid sg(*genInstr);
    const DeltasSparseGrid dsg(*genInstr);
    const std::vector<DataVector> points = testPoints(genInstr->getDomain());

    for (size_t p = 0; p < points.size(); p++) {
      const double expected = interpolate(SourceFunc(testFunc), points[p], sg);
      const double result = interpolate(SourceFunc(testFunc), points[p], dsg);
      BOOST_TEST_CONTEXT(describe(config, p)) {
        BOOST_CHECK_SMALL(result - expected, tolerance(sg, points[p]));
      }
    }
  }
}

/// Bit pattern of a point (key of the evaluation counts).
std::vector<uint64_t> keyOf(const DataVector& x) {
  std::vector<uint64_t> key(x.size());
  for (size_t i = 0; i < x.size(); i++) key[i] = std::bit_cast<uint64_t>(x[i]);
  return key;
}

/// Source function recording its evaluation points (per OpenMP thread, no locking); counts()
/// returns the number of evaluations per point.
struct CountingFunc {
  std::vector<std::vector<std::vector<uint64_t>>> keysPerThread =
      std::vector<std::vector<std::vector<uint64_t>>>(omp_get_max_threads());

  SourceFunc sourceFunc() {
    return SourceFunc([this](const DataVector& x) {
      keysPerThread[omp_get_thread_num()].push_back(keyOf(x));
      return testFunc(x);
    });
  }

  std::map<std::vector<uint64_t>, size_t> counts() const {
    std::map<std::vector<uint64_t>, size_t> result;
    for (const auto& keys : keysPerThread) {
      for (const auto& key : keys) result[key]++;
    }
    return result;
  }
};

}  // namespace

BOOST_AUTO_TEST_SUITE(dsg_global_interpolation)

BOOST_AUTO_TEST_CASE(Equals_SparseGrid_Operator_Low_Dimensions) {
  checkEqualsSparseGridOperator(lowDimConfigs());
}

BOOST_AUTO_TEST_CASE(Equals_SparseGrid_Operator_Large_Grids) {
  checkEqualsSparseGridOperator(largeConfigs());
}

BOOST_AUTO_TEST_CASE(Each_Grid_Point_Evaluated_Once) {
  std::vector<Config> configs = lowDimConfigs();
  for (const Config& config : largeConfigs()) {
    if (config.nDim < 12) configs.push_back(config);
  }

  for (const Config& config : configs) {
    LvlMIVec miVec(config.nDim, 0);
    const std::unique_ptr<SGGenInstr> genInstr = makeGenInstr(config, miVec);
    const SparseGrid sg(*genInstr);
    const DeltasSparseGrid dsg(*genInstr);
    const std::vector<DataVector> points = testPoints(genInstr->getDomain());

    for (const size_t p : {size_t{0}, size_t{2}}) {
      CountingFunc sgCounts, dsgCounts;
      interpolate(sgCounts.sourceFunc(), points[p], sg);
      interpolate(dsgCounts.sourceFunc(), points[p], dsg);

      const std::map<std::vector<uint64_t>, size_t> sgPoints = sgCounts.counts();
      const std::map<std::vector<uint64_t>, size_t> dsgPoints = dsgCounts.counts();

      BOOST_TEST_CONTEXT(describe(config, p)) {
        BOOST_CHECK_EQUAL(dsgPoints.size(), sgPoints.size());
        size_t nRepeated = 0, nForeign = 0;
        for (const auto& [key, count] : dsgPoints) {
          nRepeated += (count != 1);
          nForeign += (sgPoints.count(key) == 0);
        }
        BOOST_CHECK_EQUAL(nRepeated, 0u);
        BOOST_CHECK_EQUAL(nForeign, 0u);
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Vector_Outputs_Equal_Scalar_Interpolation) {
  const std::vector<Config> configs = {{"equi", 1, false, 3, false},
                                       {"cc", 0, true, 2, true},
                                       {"equi", 2, false, 4, true},
                                       {"equi", 1, false, 5, false, 5},
                                       {"cc", 1, false, 11, false, 2}};
  const VectorSourceFunc vecFunc(testFuncVec, 3);

  for (const Config& config : configs) {
    LvlMIVec miVec(config.nDim, 0);
    const std::unique_ptr<SGGenInstr> genInstr = makeGenInstr(config, miVec);
    const SparseGrid sg(*genInstr);
    const DeltasSparseGrid dsg(*genInstr);

    for (const DataVector& point : testPoints(genInstr->getDomain())) {
      const double tol = tolerance(sg, point) * 1.25;  // max |f| of the outputs <= 2.5
      const DataVector result = interpolate(vecFunc, point, dsg);
      const DataVector sgResult = interpolate(vecFunc, point, sg);
      for (size_t k = 0; k < 3; k++) {
        const SourceFunc component([&vecFunc, k](const DataVector& x) {
          std::vector<double> out(3);
          vecFunc.evaluate(x, out);
          return out[k];
        });
        const double scalar = interpolate(component, point, dsg);
        BOOST_TEST_CONTEXT(describe(config, 0) << " output " << k) {
          BOOST_CHECK_SMALL(result[k] - scalar, tol);
          BOOST_CHECK_SMALL(result[k] - sgResult[k], tol);
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Small_Grids_Are_Thread_Count_Independent) {
  // Every call runs in one parallel region (no work gate), also on grids of a few points; bitwise
  // equal at every thread count and inside a caller's parallel region (team of one thread): the
  // sums of the delta tensor grids are added in the grid's order
  const int defaultThreads = omp_get_max_threads();
  for (const Config& config :
       {Config{"cc", 0, false, 1, false, 1}, Config{"cc", 0, true, 2, false, 1},
        Config{"equi", 1, true, 2, true}, Config{"cc", 0, false, 3, false, 4}}) {
    LvlMIVec miVec(config.nDim, 0);
    const std::unique_ptr<SGGenInstr> genInstr = makeGenInstr(config, miVec);
    const DeltasSparseGrid dsg(*genInstr);
    const SourceFunc f(testFunc);
    const VectorSourceFunc vecFunc(testFuncVec, 3);

    for (const DataVector& point : testPoints(genInstr->getDomain())) {
      BOOST_TEST_CONTEXT(describe(config, 0)) {
        omp_set_num_threads(1);
        const double reference = interpolate(f, point, dsg);
        const DataVector referenceVec = interpolate(vecFunc, point, dsg);
        BOOST_CHECK_SMALL(referenceVec[0] - reference, 1e-13 * (1.0 + std::abs(reference)));
        for (const int nThreads : {3, 16}) {
          omp_set_num_threads(nThreads);
          BOOST_CHECK_EQUAL(interpolate(f, point, dsg), reference);
          const DataVector vec = interpolate(vecFunc, point, dsg);
          for (size_t k = 0; k < 3; k++) BOOST_CHECK_EQUAL(vec[k], referenceVec[k]);
        }
        omp_set_num_threads(defaultThreads);

        std::vector<double> inRegion(4);
#pragma omp parallel for num_threads(4)
        for (size_t i = 0; i < inRegion.size(); i++) inRegion[i] = interpolate(f, point, dsg);
        for (const double value : inRegion) BOOST_CHECK_EQUAL(value, reference);
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Wrong_Result_Size_Is_Rejected) {
  CompleteSGGenInstr genInstr(2, 2);
  genInstr.setNodeFamily(EquidistantNodes());
  genInstr.setGrowthFunction(DoublingGrowth());
  const DeltasSparseGrid dsg(genInstr);
  const VectorSourceFunc vecFunc(testFuncVec, 3);
  const DataVector point(2, 0.3);
  std::vector<double> tooSmall(2), tooLarge(4);
  BOOST_CHECK_THROW(interpolate(vecFunc, point, dsg, std::span<double>(tooSmall)),
                    std::invalid_argument);
  BOOST_CHECK_THROW(interpolate(vecFunc, point, dsg, std::span<double>(tooLarge)),
                    std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(Concurrent_First_Calls_Share_One_Index) {
  Config config{"cc", 1, false, 4, false, 4};
  LvlMIVec miVec(config.nDim, 0);
  const std::unique_ptr<SGGenInstr> genInstr = makeGenInstr(config, miVec);
  const SparseGrid sg(*genInstr);
  const DeltasSparseGrid dsg(*genInstr);
  const std::vector<DataVector> points = testPoints(genInstr->getDomain());
  std::vector<double> results(4 * points.size());

#pragma omp parallel for num_threads(4) schedule(static, 1)
  for (size_t i = 0; i < results.size(); i++) {
    results[i] = interpolate(SourceFunc(testFunc), points[i % points.size()], dsg);
  }

  for (size_t i = 0; i < results.size(); i++) {
    const DataVector& point = points[i % points.size()];
    const double expected = interpolate(SourceFunc(testFunc), point, sg);
    BOOST_CHECK_SMALL(results[i] - expected, tolerance(sg, point));
  }
  BOOST_CHECK_EQUAL(tools::dsg_global_interpolation::getIndex(dsg, {}).get(),
                    tools::dsg_global_interpolation::getIndex(dsg, {}).get());
}

BOOST_AUTO_TEST_CASE(Index_Rows_Match_Quadrature_Layout) {
  // The delta order of every row is a permutation of the regular nodes; the layout of the basis
  // values is the one of the quadrature weights; the basis values of a row sum to 1
  for (const LvlType boundary : {0u, 1u, 2u}) {
    for (const std::string nodes : {"equi", "cc"}) {
      Config config{nodes, boundary, false, 3, true};
      LvlMIVec miVec(config.nDim, 0);
      const std::unique_ptr<SGGenInstr> genInstr = makeGenInstr(config, miVec);
      const DeltasSparseGrid dsg(*genInstr);
      const misc::DSGGlobalInterpIndex& index = *tools::dsg_global_interpolation::getIndex(dsg, {});
      const misc::FlatNestedVec<double, 3> weights = tools::dsg_quadrature::comp1DWeights(dsg);
      misc::FlatNestedVec<double, 3> basisValues = index.weightLayout();
      std::vector<double> regular(index.maxRowSize());
      for (size_t row = 0; row < index.nRows(); row++) {
        tools::dsg_global_interpolation::fillBasisValuesOfRow(index, DataVector(3, 0.37), row,
                                                              regular, basisValues);
      }

      BOOST_TEST_CONTEXT(nodes << " b" << boundary) {
        BOOST_CHECK_EQUAL(basisValues.size(), weights.size());
        for (size_t dim = 0; dim < 3; dim++) {
          BOOST_REQUIRE_EQUAL(weights[dim].size(), size_t{index.maxLvl(dim)} + 1);
          for (LvlType lvl = 0; lvl <= index.maxLvl(dim); lvl++) {
            const size_t r = index.row(dim, lvl);
            BOOST_CHECK_EQUAL(weights[dim][lvl].size(), index.nodes(r).size());
            std::vector<GPCntType> order(index.deltaOrder(r).begin(), index.deltaOrder(r).end());
            std::ranges::sort(order);
            std::vector<GPCntType> identity(order.size());
            std::iota(identity.begin(), identity.end(), GPCntType{0});
            BOOST_CHECK(order == identity);
            const std::span<const double> row = basisValues[dim][lvl];
            BOOST_CHECK_CLOSE(std::accumulate(row.begin(), row.end(), 0.0), 1.0, 1e-10);
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Index_Rows_Are_The_Grid_Slots) {
  // The rows of the index are the slots of the grid's nodes (dimension-major), for anisotropic
  // maximum levels
  const LvlMIVec mis{{3, 0, 1}, {0, 5, 0}, {1, 1, 2}};
  for (const LvlType boundary : {0u, 1u, 2u}) {
    MIVecSGGenInstr genInstr(mis);
    genInstr.setNodeFamily(ClenshawCurtisNodes());
    genInstr.setGrowthFunction(DoublingGrowth());
    genInstr.setBoundaryLevelOffset(boundary);
    const DeltasSparseGrid dsg(genInstr);
    const misc::DSGGlobalInterpIndex& index = *tools::dsg_global_interpolation::getIndex(dsg, {});
    const misc::SGNodeHandler& nodes = dsg.getSGNodeHandler();

    BOOST_TEST_CONTEXT("b" << boundary) {
      BOOST_CHECK_EQUAL(index.nDim(), 3u);
      BOOST_CHECK_EQUAL(index.nRows(), nodes.nSlots());
      for (size_t dim = 0; dim < 3; dim++) {
        BOOST_CHECK_EQUAL(index.maxLvl(dim), dsg.maxLvl(dim));
        for (LvlType lvl = 0; lvl <= dsg.maxLvl(dim); lvl++) {
          const size_t r = index.row(dim, lvl);
          BOOST_CHECK_EQUAL(r, nodes.slotIdx(dim, lvl));
          BOOST_CHECK_EQUAL(index.rowDim(r), dim);
          // The regular nodes of the level: as many as the sparse grid of the level has
          BOOST_CHECK_EQUAL(index.nodes(r).size(),
                            DoublingGrowth().nInnerNodes(lvl) + (lvl >= boundary ? 2u : 0u));
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Kept_Index_Survives_Clearing_The_Node_Cache) {
  // The index kept on the grid uses the regular unit lines of the grid's node cache; clearing
  // the cache (which drops its own references) must leave them valid for later calls
  for (const LvlType boundary : {0u, 1u}) {
    NodeCache cache;
    CompleteSGGenInstr genInstr(5, 2);
    genInstr.setNodeFamily(ClenshawCurtisNodes());
    genInstr.setGrowthFunction(DoublingGrowth());
    genInstr.setBoundaryLevelOffset(boundary);
    genInstr.setDomain({-1.0, 2.5});
    const DeltasSparseGrid dsg(genInstr, cache);
    const SparseGrid sg(genInstr);
    const std::vector<DataVector> points = testPoints(genInstr.getDomain());
    std::vector<double> before;
    for (const DataVector& point : points)
      before.push_back(interpolate(SourceFunc(testFunc), point, dsg));
    cache.clear();
    BOOST_TEST_CONTEXT("b" << boundary) {
      for (size_t i = 0; i < points.size(); i++) {
        BOOST_CHECK_EQUAL(interpolate(SourceFunc(testFunc), points[i], dsg), before[i]);
        BOOST_CHECK_SMALL(before[i] - interpolate(SourceFunc(testFunc), points[i], sg),
                          tolerance(sg, points[i]));
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Index_Memory_Holds_No_Node_Copies) {
  // The rows view the node lines of the cache: per node, the index holds its delta-order entry,
  // its slot of the weight layout and the weight of the interpolation method, but no copy of the
  // node (d = 1, deep levels: the nodes
  // dominate the memory)
  for (const LvlType boundary : {0u, 1u}) {
    CompleteSGGenInstr genInstr(12, 1);
    genInstr.setNodeFamily(ClenshawCurtisNodes());
    genInstr.setGrowthFunction(DoublingGrowth());
    genInstr.setBoundaryLevelOffset(boundary);
    const DeltasSparseGrid dsg(genInstr);
    const misc::DSGGlobalInterpIndex index(dsg);
    size_t nRowNodes = 0;
    for (size_t r = 0; r < index.nRows(); r++) nRowNodes += index.nodes(r).size();
    const size_t perNode = sizeof(GPCntType) + 2 * sizeof(double);
    BOOST_TEST_CONTEXT("b" << boundary) {
      BOOST_CHECK_GE(index.memoryBytes(), perNode * nRowNodes);
      BOOST_CHECK_LT(index.memoryBytes(), (perNode + sizeof(double)) * nRowNodes);
    }
  }
}

BOOST_AUTO_TEST_CASE(Single_Point_Grid) {
  // Level 0, boundary level offset 1: one grid point; the interpolant is constant
  CompleteSGGenInstr genInstr(0, 2);
  genInstr.setNodeFamily(ClenshawCurtisNodes());
  genInstr.setGrowthFunction(DoublingGrowth());
  genInstr.setBoundaryLevelOffset(1);
  const DeltasSparseGrid dsg(genInstr);
  const DataVector point(2, 0.9);
  BOOST_CHECK_CLOSE(interpolate(SourceFunc(testFunc), point, dsg), testFunc(DataVector(2, 0.5)),
                    1e-12);
}

BOOST_AUTO_TEST_SUITE_END()
