// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file generic_formula_operators_test.cpp
 * @brief Boost.Test cases for the global interpolation operators with the generic barycentric
 * formula (equidistant and first-type Chebyshev nodes): the results do not depend on what earlier
 * calls left in the process-wide caches, on the node cache of the grid, on the caller's thread or
 * on whether the method can keep data between calls.
 *
 * Reference: node families with the same nodes whose method computes the weights of the built-in
 * method in every call (@c RecomputingMethod).
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <memory>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/global_caches/clear_global_caches.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/first_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/first_type_chebyshev_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation_options.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <string>
#include <thread>
#include <vector>

using namespace sgpp::combigrid;
using DataVector = sgpp::base::DataVector;

namespace {

/// Computes the weights of the method of @p family in every call of basisValues, from the nodes it
/// is given (a method that keeps nothing between calls).
class RecomputingMethod : public InterpolationMethodBase {
 public:
  explicit RecomputingMethod(const NodeFamily& family) : family_(&family) {}

  void genWeights(const NodeSet&, const std::span<double> out) const override {
    std::ranges::fill(out, std::numeric_limits<double>::quiet_NaN());  // not used
  }

  void basisValues(const double x, const std::span<const double> nodes, std::span<const double>,
                   const std::span<double> out) const override {
    // The node set of the nodes: with boundary nodes iff the first one is 0
    const bool includeBoundary = nodes.size() >= 2 && nodes.front() == 0.0;
    const auto nInner = static_cast<GPCntType>(nodes.size() - (includeBoundary ? 2 : 0));
    const NodeSet set(*family_, nInner, includeBoundary);
    std::vector<double> weights(nodes.size());
    family_->getInterpolationMethod()->genWeights(set, weights);
    family_->getInterpolationMethod()->basisValues(x, nodes, weights, out);
  }

 private:
  const NodeFamily* family_;
};

/// The nodes of @p Base with a @c RecomputingMethod for the method of @p Base.
template <typename Base>
class RecomputingFamily : public Base {
 public:
  InterpolationMethod getInterpolationMethod() const override {
    return RecomputingMethod(builtIn_);
  }

 private:
  Base builtIn_;
};

/// A built-in family and its recomputing counterpart (never destroyed: node lines are kept by the
/// address of their family).
struct FamilyPair {
  std::string name;
  NodeFamily* builtIn;
  NodeFamily* forwarding;
};

std::vector<FamilyPair> familyPairs() {
  static RecomputingFamily<node_families::EquidistantNodes> equi;
  static RecomputingFamily<node_families::FirstTypeChebyshevNodes> cheb1;
  return {{"equi", getEquidistantNodes(), &equi}, {"cheb1", getFirstTypeChebyshevNodes(), &cheb1}};
}

double testFunc(const DataVector& x) {
  double result = 0.25;
  for (size_t i = 0; i < x.size(); i++) result += std::exp(-x[i]) * std::sin(2.0 * x[i] + 0.3 * i);
  return result;
}

void testFuncVec(const DataVector& x, const std::span<double> out) {
  out[0] = testFunc(x);
  out[1] = std::cos(x[0] + x[x.size() - 1]);
}

CompleteSGGenInstr makeGenInstr(NodeFamily* const nodeFamily, const LvlType maxLvl,
                                const size_t nDim, const LvlType boundary) {
  CompleteSGGenInstr genInstr(maxLvl, nDim);
  genInstr.setNodeFamily(nodeFamily);
  genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  genInstr.setBoundaryLevelOffset(boundary);
  genInstr.setDomain({-1.0, 2.5});
  return genInstr;
}

/// Query points inside the domain [-1, 2.5]^d, one with coordinates on nodes.
std::vector<DataVector> queryPoints(const size_t nDim) {
  std::vector<DataVector> points;
  for (const double t : {0.137, 0.5, 0.811}) {
    DataVector point(nDim);
    for (size_t i = 0; i < nDim; i++) point[i] = -1.0 + 3.5 * std::fmod(t + 0.25 * i, 1.0);
    points.push_back(point);
  }
  return points;
}

/// The scalar and the 2 vector-valued results of the operator on @p grid at all query points.
template <typename Grid, typename... Options>
std::vector<double> results(const Grid& grid, const Options&... options) {
  std::vector<double> out;
  for (const DataVector& point : queryPoints(grid.nDim())) {
    std::vector<double> values(3);
    values[0] = interpolate(SourceFunc(testFunc), point, grid, options...);
    interpolate(VectorSourceFunc(testFuncVec, 2), point, grid, std::span<double>(values).subspan(1),
                options...);
    out.insert(out.end(), values.begin(), values.end());
  }
  return out;
}

void checkBitwise(const std::vector<double>& actual, const std::vector<double>& expected,
                  const std::string& what) {
  BOOST_TEST_CONTEXT(what) {
    BOOST_REQUIRE_EQUAL(actual.size(), expected.size());
    for (size_t i = 0; i < actual.size(); i++) BOOST_CHECK_EQUAL(actual[i], expected[i]);
  }
}

/// Growth function whose level 0 has the inner nodes of level 1 of the doubling growth.
GPCntType shiftedDoubling(const LvlType lvl) { return doublingLvl2GPCntFunction(lvl + 1); }

constexpr GlobalInterpolationOptions FRESH_INDEX{.useCrossCallOperatorDataCache = false};

}  // namespace

BOOST_AUTO_TEST_SUITE(generic_formula_operators)

BOOST_AUTO_TEST_CASE(Cold_And_Warm_Caches_Give_The_Uncached_Results) {
  for (const FamilyPair& family : familyPairs()) {
    for (const size_t nDim : {1u, 2u, 3u}) {
      for (const LvlType boundary : {0u, 1u, 2u, 9u}) {
        for (const LvlType maxLvl : {0u, 1u, 4u}) {
          BOOST_TEST_CONTEXT(family.name << " d" << nDim << " b" << boundary << " L" << maxLvl) {
            const CompleteSGGenInstr genInstr =
                makeGenInstr(family.builtIn, maxLvl, nDim, boundary);
            const CompleteSGGenInstr reference =
                makeGenInstr(family.forwarding, maxLvl, nDim, boundary);
            const SparseGrid sg(genInstr);
            const std::vector<double> expectedSG = results(SparseGrid(reference));
            clearGlobalCaches();
            checkBitwise(results(sg), expectedSG, "SG cold");
            checkBitwise(results(sg), expectedSG, "SG warm");
            checkBitwise(results(sg, FRESH_INDEX), expectedSG, "SG without kept weights");

            if (family.name == "cheb1") continue;  // not nested
            const DeltasSparseGrid dsg(genInstr);
            const std::vector<double> expectedDSG = results(DeltasSparseGrid(reference));
            clearGlobalCaches();
            checkBitwise(results(dsg, FRESH_INDEX), expectedDSG, "DSG cold");
            checkBitwise(results(dsg), expectedDSG, "DSG warm");
            clearGlobalCaches();  // the index on the grid stays valid
            checkBitwise(results(dsg), expectedDSG, "DSG with a kept index after the clear");
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Custom_Node_Cache_Gives_The_Same_Results) {
  for (const FamilyPair& family : familyPairs()) {
    const CompleteSGGenInstr genInstr = makeGenInstr(family.builtIn, 4, 2, 1);
    const std::vector<double> expected = results(SparseGrid(genInstr));
    for (int repetition = 0; repetition < 2; repetition++) {  // new lines, other addresses
      NodeCache nodeCache;
      checkBitwise(results(SparseGrid(genInstr, nodeCache)), expected, "SG " + family.name);
    }
  }
  const CompleteSGGenInstr genInstr = makeGenInstr(getEquidistantNodes(), 4, 2, 1);
  const std::vector<double> expected = results(DeltasSparseGrid(genInstr));
  NodeCache nodeCache;
  checkBitwise(results(DeltasSparseGrid(genInstr, nodeCache)), expected, "DSG");
}

BOOST_AUTO_TEST_CASE(Families_And_Counts_Mixed_Over_The_Dimensions) {
  // Dimensions 0 and 1 use the same node lines at different levels, so with offset 1 once with
  // and once without the boundary nodes; dimension 2 has another family, dimension 3 a method of
  // its own
  const std::vector<FamilyPair> pairs = familyPairs();
  for (const LvlType boundary : {0u, 1u, 2u}) {
    CompleteSGGenInstr genInstr = makeGenInstr(pairs[0].builtIn, 3, 4, boundary);
    CompleteSGGenInstr reference = makeGenInstr(pairs[0].forwarding, 3, 4, boundary);
    for (CompleteSGGenInstr* const instr : {&genInstr, &reference}) {
      instr->setLvl2GPCntFuncForDim(shiftedDoubling, 1);
      instr->setNodeFamilyForDim(getClenshawCurtisNodes(), 3);
    }
    genInstr.setNodeFamilyForDim(pairs[1].builtIn, 2);
    reference.setNodeFamilyForDim(pairs[1].forwarding, 2);
    checkBitwise(results(SparseGrid(genInstr)), results(SparseGrid(reference)),
                 "b" + std::to_string(boundary));
  }
}

BOOST_AUTO_TEST_CASE(Concurrent_Calls_Of_User_Threads) {
  // Threads of the caller interpolate on their own and on shared grids while the global caches
  // are cleared
  const CompleteSGGenInstr equi = makeGenInstr(getEquidistantNodes(), 4, 2, 0);
  const CompleteSGGenInstr cheb1 = makeGenInstr(getFirstTypeChebyshevNodes(), 4, 2, 1);
  const SparseGrid sharedSG(equi);
  const DeltasSparseGrid sharedDSG(equi);
  const std::vector<double> expectedEqui = results(sharedSG);
  const std::vector<double> expectedCheb1 = results(SparseGrid(cheb1));
  const std::vector<double> expectedDSG = results(DeltasSparseGrid(equi));
  constexpr size_t N_THREADS = 4, N_ROUNDS = 5;
  std::vector<size_t> nErrors(N_THREADS, 0);
  clearGlobalCaches();
  {
    std::vector<std::jthread> threads;
    for (size_t t = 0; t < N_THREADS; t++) {
      threads.emplace_back([&, t]() {
        for (size_t round = 0; round < N_ROUNDS; round++) {
          if ((round + t) % 3 == 0) clearGlobalCaches();
          nErrors[t] += results(sharedSG) != expectedEqui;
          nErrors[t] += results(SparseGrid(cheb1)) != expectedCheb1;
          nErrors[t] += results(sharedDSG) != expectedDSG;
          nErrors[t] += results(sharedDSG, FRESH_INDEX) != expectedDSG;
        }
      });
    }
  }
  for (size_t t = 0; t < N_THREADS; t++) BOOST_CHECK_EQUAL(nErrors[t], 0u);
}

BOOST_AUTO_TEST_SUITE_END()
