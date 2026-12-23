// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file custom_rule_and_family_test.cpp
 * @brief Boost.Test cases for the extension points of the node families: a custom family that
 * defines only its nodes and a custom quadrature rule (the interpolation method is the default
 * one), a custom rule that needs the nodes, and @c NodeSet (built-in rules never cause nodes to
 * be generated).
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <atomic>
#include <cmath>
#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/base/exception/not_implemented_exception.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/first_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/barycentric_formula.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <vector>

using namespace sgpp::combigrid;
using DataVector = sgpp::base::DataVector;

namespace {

/// Interpolatory quadrature on any nodes: the integrals of the Lagrange basis polynomials, by the
/// 5-point Gauss-Legendre rule on each of 8 cells (exact for degree 9, i.e. up to 10 nodes).
class InterpolatoryRule : public QuadRuleBase {
 public:
  void genWeights(const NodeSet& set, const std::span<double> out) const override {
    nCalls++;
    const std::span<const double> nodes = set.nodes();
    const global_interpolation::BarycentricFormula formula;
    std::vector<double> weights(nodes.size()), basis(nodes.size());
    formula.genWeights(set, weights);
    std::ranges::fill(out, 0.0);
    constexpr double GAUSS_X[] = {-0.9061798459386640, -0.5384693101056831, 0.0, 0.5384693101056831,
                                  0.9061798459386640};
    constexpr double GAUSS_W[] = {0.2369268850561891, 0.4786286704993665, 0.5688888888888889,
                                  0.4786286704993665, 0.2369268850561891};
    constexpr size_t N_CELLS = 8;
    for (size_t cell = 0; cell < N_CELLS; cell++) {
      for (size_t g = 0; g < 5; g++) {
        const double x = (static_cast<double>(cell) + 0.5 * (GAUSS_X[g] + 1.0)) / N_CELLS;
        formula.basisValues(x, nodes, weights, basis);
        for (size_t i = 0; i < nodes.size(); i++) out[i] += 0.5 * GAUSS_W[g] / N_CELLS * basis[i];
      }
    }
  }
  static inline std::atomic<size_t> nCalls{0};
};

/// Squared equidistant inner nodes (denser near 0), with nothing but the nodes and a rule; not
/// nested.
class SquaredNodes : public NodeFamilyBase {
 public:
  bool operator==(const NodeFamilyBase& other) const override {
    return dynamic_cast<const SquaredNodes*>(&other) != nullptr;
  }
  void genNodesWithoutBoundary(const GPCntType nNodes, const std::span<double> out) const override {
    for (GPCntType i = 0; i < nNodes; i++) {
      const double t = static_cast<double>(i + 1) / static_cast<double>(nNodes + 1);
      out[i] = t * t;
    }
  }
  using NodeFamilyBase::genNodesWithoutBoundary;
  void genDeltaNodesWithoutBoundary(GPCntType, GPCntType, std::span<double>) const override {
    throw std::invalid_argument("not nested");
  }
  using NodeFamilyBase::genDeltaNodesWithoutBoundary;
  QuadRule getQuadRule() const override { return InterpolatoryRule(); }
  bool isNested(Lvl2GPCntFunc) const override { return false; }
  NodeIdxLvlMapFunc getNodeIdxMapBetweenLvls(Lvl2GPCntFunc) const override {
    throw sgpp::base::not_implemented_exception("not nested");
  }
  NodeIdxLvlMapFunc getNodeIdxMapFromDeltaTGLvlToRegularLvl(Lvl2GPCntFunc) const override {
    throw sgpp::base::not_implemented_exception("not nested");
  }
};

/// Equidistant nodes that count the generations of their nodes.
class CountingNodes : public EquidistantNodes {
 public:
  using EquidistantNodes::genNodesWithoutBoundary;
  void genNodesWithoutBoundary(const GPCntType nNodes, const std::span<double> out) const override {
    nGenerations++;
    EquidistantNodes::genNodesWithoutBoundary(nNodes, out);
  }
  static inline std::atomic<size_t> nGenerations{0};
};

/// A polynomial of degree 3 in each coordinate (in the span of every level with 4 nodes or more).
double cubic(const DataVector& x) {
  double value = 1.0;
  for (size_t k = 0; k < x.size(); k++) value *= 1.0 + x[k] - 2.0 * x[k] * x[k] * x[k];
  return value;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(custom_rule_and_family)

BOOST_AUTO_TEST_CASE(Family_With_Nodes_And_Rule_Only) {
  // Linear growth from 4 inner nodes on (custom growth): every level reproduces cubics, so the
  // quadrature and the interpolation (default method) of a cubic are exact
  for (const size_t nDim : {1u, 2u}) {
    for (const LvlType offset : {0u, 1u}) {
      CompleteSGGenInstr genInstr(2, nDim);
      genInstr.setNodeFamily(SquaredNodes());
      genInstr.setLvl2GPCntFunc([](const LvlType lvl) { return GPCntType{4} + lvl; });
      genInstr.setBoundaryLevelOffset(offset);
      const SparseGrid sg(genInstr);
      const SourceFunc f(cubic);
      const double exact = std::pow(1.0 + 0.5 - 0.5, static_cast<double>(nDim));  // int = 1 / dim
      BOOST_TEST_CONTEXT("d" << nDim << " b" << offset) {
        InterpolatoryRule::nCalls = 0;
        BOOST_CHECK_SMALL(quadrature(f, sg) - exact, 1e-13);
        BOOST_CHECK_GT(InterpolatoryRule::nCalls.load(), 0u);
        for (const double t : {0.0, 0.31, 0.8, 1.0}) {
          const DataVector point(nDim, t);
          BOOST_CHECK_SMALL(interpolate(f, point, sg) - cubic(point), 1e-12);
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Node_Set_Generates_Its_Nodes_On_Request_Only) {
  // The built-in rules need the counts only: no nodes are generated; the nodes are generated by
  // the first call of nodes() and shared by later ones
  const NodeFamily family = CountingNodes();
  CountingNodes::nGenerations = 0;
  NodeCache cache;
  const std::vector<NodeFamily> builtIn{EquidistantNodes(), ClenshawCurtisNodes(),
                                        FirstTypeChebyshevNodes()};
  for (const NodeFamily& rulesOf : builtIn) {
    for (const bool boundary : {false, true}) {
      const NodeSet set(family, 7, boundary, cache);
      std::vector<double> weights(set.size());
      rulesOf->getQuadRule()->genWeights(set, weights);
    }
  }
  BOOST_CHECK_EQUAL(CountingNodes::nGenerations.load(), 0u);

  const NodeSet set(family, 7, true, cache);
  const DataVector expected = family->genNodes(9, true);
  CountingNodes::nGenerations = 0;
  BOOST_REQUIRE_EQUAL(set.nodes().size(), 9u);
  for (size_t i = 0; i < 9; i++) BOOST_CHECK_EQUAL(set.nodes()[i], expected[i]);
  BOOST_CHECK_EQUAL(CountingNodes::nGenerations.load(), 1u);
  const NodeSet copy = set;
  BOOST_CHECK_EQUAL(copy.nodes().data(), set.nodes().data());
  BOOST_CHECK_EQUAL(CountingNodes::nGenerations.load(), 1u);
}

BOOST_AUTO_TEST_CASE(Node_Sets_Compare_Family_Count_And_Boundary) {
  const NodeFamily equi = EquidistantNodes();
  BOOST_CHECK(NodeSet(equi, 7, true) == NodeSet(EquidistantNodes(), 7, true));  // equal families
  const NodeSet set(equi, 7, true);
  BOOST_CHECK(set == NodeSet(equi, 7, true));
  BOOST_CHECK(!(set == NodeSet(equi, 9, false)));  // as many nodes, but other ones
  BOOST_CHECK(!(set == NodeSet(equi, 7, false)));
  BOOST_CHECK(!(set == NodeSet(ClenshawCurtisNodes(), 7, true)));
  BOOST_CHECK_EQUAL(set.size(), 9u);
  BOOST_CHECK_EQUAL(NodeSet(equi, 7, false).size(), 7u);
}

BOOST_AUTO_TEST_SUITE_END()
