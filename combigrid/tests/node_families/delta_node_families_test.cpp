// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file delta_node_families_test.cpp
 * @brief Boost.Test cases for the delta-node functionality of the node families:
 * @c tools::getDeltaNodeCnt, @c NodeFamily::genDeltaNodes* (the nodes a set of n inner nodes
 * adds to a coarser set of m inner nodes; level l adds the nodes of the pair (f(l), f(l - 1))),
 * @c NodeFamily::isNested (and @c SGCoreAttributes::areNodesOfAllDimsNested) and the node index
 * maps @c getNodeIdxMapBetweenLvls / @c getNodeIdxMapFromDeltaTGLvlToRegularLvl.
 *
 * Expected delta nodes are computed only from @c NodeFamily::genNodesWithoutBoundary as the set
 * difference of two consecutive levels, independently of the delta node generation code.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/base/exception/not_implemented_exception.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/first_type_chebyshev_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/node_families/equidistant_nodes_utilities.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/deltas_sparse_grid_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace sgpp::combigrid;
using DataVector = sgpp::base::DataVector;

static NodeFamily* const equidistantNodes = getEquidistantNodes();
static NodeFamily* const clenshawCurtisNodes = getClenshawCurtisNodes();
static NodeFamily* const firstTypeChebyshevNodes = getFirstTypeChebyshevNodes();

namespace {

constexpr double EPS = 1e-12;

/// Highest level tested with the doubling growth function (2^(MAX_LVL + 1) - 1 inner nodes).
constexpr LvlType MAX_LVL = 8;

/// Growth function that is unknown to every node family.
GPCntType triplingLvl2GPCntFunction(const LvlType lvl) {
  GPCntType result = 1;
  for (LvlType i = 0; i < lvl; i++) result *= 3;
  return result;
}

/// Inner nodes of level @p lvl (the node set of the delta nodes of level @p lvl).
GPCntType nInner(const Lvl2GPCntFunc lvl2GPCntFunc, const LvlType lvl) {
  return lvl2GPCntFunc(lvl);
}

/// Inner nodes of level @p lvl - 1 (the coarser node set; empty at level 0).
GPCntType nInnerOfCoarserSet(const Lvl2GPCntFunc lvl2GPCntFunc, const LvlType lvl) {
  return lvl > 0 ? lvl2GPCntFunc(lvl - 1) : 0;
}

/// The node families whose nodes are nested w.r.t. the doubling growth function.
const std::vector<NodeFamily*>& nestedNodeFamilies() {
  static const std::vector<NodeFamily*> funcs{equidistantNodes, clenshawCurtisNodes};
  return funcs;
}

std::string nameOf(const NodeFamily* nodeFamily) {
  if (nodeFamily == equidistantNodes) return "equidistant";
  if (nodeFamily == clenshawCurtisNodes) return "Clenshaw-Curtis";
  if (nodeFamily == firstTypeChebyshevNodes) return "first type Chebyshev";
  return "unknown";
}

/// Inner nodes of level @p lvl, i.e. the nodes of a regular tensor grid without boundary.
DataVector innerNodes(const NodeFamily* nodeFamily, const Lvl2GPCntFunc lvl2GPCntFunc,
                      const LvlType lvl) {
  return nodeFamily->genNodesWithoutBoundary(lvl2GPCntFunc(lvl));
}

bool containsNode(const DataVector& nodes, const double node) {
  for (const double other : nodes) {
    if (std::abs(other - node) <= EPS) return true;
  }
  return false;
}

/// The inner nodes of level @p lvl that are no inner nodes of level @p lvl - 1 (in order).
DataVector expectedInnerDeltaNodes(const NodeFamily* nodeFamily, const Lvl2GPCntFunc lvl2GPCntFunc,
                                   const LvlType lvl) {
  const DataVector nodes = innerNodes(nodeFamily, lvl2GPCntFunc, lvl);

  if (lvl == 0) return nodes;

  const DataVector coarserNodes = innerNodes(nodeFamily, lvl2GPCntFunc, lvl - 1);
  DataVector result;

  for (const double node : nodes) {
    if (!containsNode(coarserNodes, node)) result.push_back(node);
  }

  return result;
}

/// @p nodes framed by the boundary nodes 0 and 1.
DataVector withBoundary(const DataVector& nodes) {
  DataVector result(nodes.size() + 2);
  result[0] = 0.0;
  for (size_t i = 0; i < nodes.size(); i++) result[i + 1] = nodes[i];
  result[nodes.size() + 1] = 1.0;
  return result;
}

/// Checks that @p result has the size of @p expected and the same entries (up to EPS).
void checkNodes(const DataVector& result, const DataVector& expected) {
  BOOST_CHECK_EQUAL(result.size(), expected.size());

  for (size_t i = 0; i < std::min(result.size(), expected.size()); i++) {
    BOOST_TEST_CONTEXT("Node " << i) { BOOST_CHECK_SMALL(result[i] - expected[i], EPS); }
  }
}

}  // namespace

/*********************
Number of delta nodes
*********************/

BOOST_AUTO_TEST_SUITE(NodeFamily_delta_node_count)

BOOST_AUTO_TEST_CASE(Doubling_Growth) {
  // Level l has 2^(l+1) - 1 inner nodes, so it adds 2^l new nodes to level l - 1
  for (LvlType lvl = 0; lvl <= 15; lvl++) {
    BOOST_TEST_CONTEXT("Level " << lvl) {
      const GPCntType expected = GPCntType{1} << lvl;

      BOOST_CHECK_EQUAL(tools::getDeltaNodeCnt(lvl, doublingLvl2GPCntFunction, false), expected);
      BOOST_CHECK_EQUAL(tools::getDeltaNodeCnt(lvl, doublingLvl2GPCntFunction, true), expected + 2);
    }
  }
}

BOOST_AUTO_TEST_CASE(Difference_Of_Consecutive_Node_Counts) {
  for (LvlType lvl = 0; lvl <= 15; lvl++) {
    BOOST_TEST_CONTEXT("Level " << lvl) {
      const GPCntType nNodesOnLvl = doublingLvl2GPCntFunction(lvl);
      const GPCntType nNodesOnPrevLvl = lvl == 0 ? 0 : doublingLvl2GPCntFunction(lvl - 1);

      BOOST_CHECK_EQUAL(tools::getDeltaNodeCnt(lvl, doublingLvl2GPCntFunction, false),
                        nNodesOnLvl - nNodesOnPrevLvl);
    }
  }
}

BOOST_AUTO_TEST_CASE(Number_Of_New_Nodes) {
  for (const NodeFamily* const nodeFamily : nestedNodeFamilies()) {
    for (LvlType lvl = 0; lvl <= MAX_LVL; lvl++) {
      BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes, level " << lvl) {
        const size_t nNewNodes =
            expectedInnerDeltaNodes(nodeFamily, doublingLvl2GPCntFunction, lvl).size();

        BOOST_CHECK_EQUAL(tools::getDeltaNodeCnt(lvl, doublingLvl2GPCntFunction, false), nNewNodes);
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()

/**********
Delta nodes
**********/

BOOST_AUTO_TEST_SUITE(NodeFamily_delta_nodes)

BOOST_AUTO_TEST_CASE(Equidistant_Handwritten) {
  const NodeFamily* const ngf = equidistantNodes;
  const Lvl2GPCntFunc f = doublingLvl2GPCntFunction;

  checkNodes(ngf->genDeltaNodesWithoutBoundary(nInner(f, 0), nInnerOfCoarserSet(f, 0)),
             DataVector{0.5});
  checkNodes(ngf->genDeltaNodesWithoutBoundary(nInner(f, 1), nInnerOfCoarserSet(f, 1)),
             DataVector{0.25, 0.75});
  checkNodes(ngf->genDeltaNodesWithoutBoundary(nInner(f, 2), nInnerOfCoarserSet(f, 2)),
             DataVector{0.125, 0.375, 0.625, 0.875});

  checkNodes(ngf->genDeltaNodesWithBoundary(nInner(f, 0), nInnerOfCoarserSet(f, 0)),
             DataVector{0.0, 0.5, 1.0});
  checkNodes(ngf->genDeltaNodesWithBoundary(nInner(f, 1), nInnerOfCoarserSet(f, 1)),
             DataVector{0.0, 0.25, 0.75, 1.0});
}

BOOST_AUTO_TEST_CASE(Clenshaw_Curtis_Handwritten) {
  // Level 1: the inner nodes are (1 - cos(k pi / 4)) / 2 for k = 1, 2, 3; k = 2 is the midpoint
  const NodeFamily* const ngf = clenshawCurtisNodes;
  const Lvl2GPCntFunc f = doublingLvl2GPCntFunction;
  const double sqrt2 = std::sqrt(2.0);

  checkNodes(ngf->genDeltaNodesWithoutBoundary(nInner(f, 0), nInnerOfCoarserSet(f, 0)),
             DataVector{0.5});
  checkNodes(ngf->genDeltaNodesWithoutBoundary(nInner(f, 1), nInnerOfCoarserSet(f, 1)),
             DataVector{(2.0 - sqrt2) / 4.0, (2.0 + sqrt2) / 4.0});
  checkNodes(ngf->genDeltaNodesWithBoundary(nInner(f, 1), nInnerOfCoarserSet(f, 1)),
             DataVector{0.0, (2.0 - sqrt2) / 4.0, (2.0 + sqrt2) / 4.0, 1.0});
}

BOOST_AUTO_TEST_CASE(Without_Boundary_Are_The_New_Inner_Nodes) {
  for (const NodeFamily* const nodeFamily : nestedNodeFamilies()) {
    for (LvlType lvl = 0; lvl <= MAX_LVL; lvl++) {
      BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes, level " << lvl) {
        checkNodes(nodeFamily->genDeltaNodesWithoutBoundary(
                       nInner(doublingLvl2GPCntFunction, lvl),
                       nInnerOfCoarserSet(doublingLvl2GPCntFunction, lvl)),
                   expectedInnerDeltaNodes(nodeFamily, doublingLvl2GPCntFunction, lvl));
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(With_Boundary_Are_Framed_By_Zero_And_One) {
  for (const NodeFamily* const nodeFamily : nestedNodeFamilies()) {
    for (LvlType lvl = 0; lvl <= MAX_LVL; lvl++) {
      BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes, level " << lvl) {
        checkNodes(
            nodeFamily->genDeltaNodesWithBoundary(
                nInner(doublingLvl2GPCntFunction, lvl),
                nInnerOfCoarserSet(doublingLvl2GPCntFunction, lvl)),
            withBoundary(expectedInnerDeltaNodes(nodeFamily, doublingLvl2GPCntFunction, lvl)));
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Bitwise_The_Regular_Nodes_At_The_Even_Positions) {
  // With the doubling growth, the inner nodes of level l at the even 0-based positions are the
  // nodes level l adds to level l - 1 (all nodes at level 0). Both generators compute them with
  // the same operations, so they agree bitwise (within one build), also with the boundary nodes.
  for (const NodeFamily* const nodeFamily : nestedNodeFamilies()) {
    for (LvlType lvl = 0; lvl <= 20; lvl++) {
      BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes, level " << lvl) {
        const Lvl2GPCntFunc f = doublingLvl2GPCntFunction;
        const DataVector regular = nodeFamily->genNodesWithoutBoundary(f(lvl));
        const DataVector delta =
            nodeFamily->genDeltaNodesWithoutBoundary(nInner(f, lvl), nInnerOfCoarserSet(f, lvl));
        const DataVector deltaWithBoundary =
            nodeFamily->genDeltaNodesWithBoundary(nInner(f, lvl), nInnerOfCoarserSet(f, lvl));

        BOOST_REQUIRE_EQUAL(delta.size(), (regular.size() + 1) / 2);
        BOOST_REQUIRE_EQUAL(deltaWithBoundary.size(), delta.size() + 2);
        size_t nMismatches = 0;
        for (size_t i = 0; i < delta.size(); i++) {
          nMismatches +=
              std::bit_cast<uint64_t>(delta[i]) != std::bit_cast<uint64_t>(regular[2 * i]);
          nMismatches += std::bit_cast<uint64_t>(deltaWithBoundary[i + 1]) !=
                         std::bit_cast<uint64_t>(delta[i]);
        }
        BOOST_CHECK_EQUAL(nMismatches, size_t{0});
        BOOST_CHECK_EQUAL(deltaWithBoundary.front(), 0.0);
        BOOST_CHECK_EQUAL(deltaWithBoundary.back(), 1.0);
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Boundary_Flag_Selects_Variant) {
  for (const NodeFamily* const nodeFamily : nestedNodeFamilies()) {
    for (LvlType lvl = 0; lvl <= MAX_LVL; lvl++) {
      BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes, level " << lvl) {
        const Lvl2GPCntFunc f = doublingLvl2GPCntFunction;

        checkNodes(
            nodeFamily->genDeltaNodes(nInner(f, lvl), nInnerOfCoarserSet(f, lvl), false),
            nodeFamily->genDeltaNodesWithoutBoundary(nInner(f, lvl), nInnerOfCoarserSet(f, lvl)));
        checkNodes(
            nodeFamily->genDeltaNodes(nInner(f, lvl), nInnerOfCoarserSet(f, lvl), true),
            nodeFamily->genDeltaNodesWithBoundary(nInner(f, lvl), nInnerOfCoarserSet(f, lvl)));
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(In_Place_Variant_Writes_Only_Into_The_Span) {
  constexpr double SENTINEL = -1.0;

  for (const NodeFamily* const nodeFamily : nestedNodeFamilies()) {
    for (LvlType lvl = 0; lvl <= MAX_LVL; lvl++) {
      for (const bool includeBoundary : {false, true}) {
        BOOST_TEST_CONTEXT(nameOf(nodeFamily)
                           << " nodes, level " << lvl << ", boundary: " << includeBoundary) {
          const Lvl2GPCntFunc f = doublingLvl2GPCntFunction;
          const size_t nNodes = tools::getDeltaNodeCnt(lvl, f, includeBoundary);

          // The span is surrounded by one sentinel on each side
          std::vector<double> buffer(nNodes + 2, SENTINEL);
          nodeFamily->genDeltaNodes(nInner(f, lvl), nInnerOfCoarserSet(f, lvl),
                                    std::span(buffer).subspan(1, nNodes), includeBoundary);

          BOOST_CHECK_EQUAL(buffer.front(), SENTINEL);
          BOOST_CHECK_EQUAL(buffer.back(), SENTINEL);
          checkNodes(DataVector(std::vector<double>(buffer.begin() + 1, buffer.end() - 1)),
                     nodeFamily->genDeltaNodes(nInner(f, lvl), nInnerOfCoarserSet(f, lvl),
                                               includeBoundary));
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Delta_Nodes_Of_All_Levels_Partition_The_Finest_Level) {
  // 1D analogue of the grid point partition of a deltas sparse grid: The delta nodes of the
  // levels 0, ..., L (with the boundary on the boundary level offset) contain every node of the
  // regular level-L nodes exactly once and nothing else.
  for (const NodeFamily* const nodeFamily : nestedNodeFamilies()) {
    for (LvlType maxLvl = 0; maxLvl <= MAX_LVL; maxLvl++) {
      for (LvlType boundaryLvlOffset = 0; boundaryLvlOffset <= maxLvl + 1; boundaryLvlOffset++) {
        BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes, max. level " << maxLvl
                                              << ", boundary level offset " << boundaryLvlOffset) {
          const Lvl2GPCntFunc f = doublingLvl2GPCntFunction;

          DataVector finestNodes = innerNodes(nodeFamily, f, maxLvl);
          if (maxLvl >= boundaryLvlOffset) finestNodes = withBoundary(finestNodes);

          std::vector<size_t> occurrences(finestNodes.size(), 0);
          size_t nForeignNodes = 0;

          for (LvlType lvl = 0; lvl <= maxLvl; lvl++) {
            for (const double node : nodeFamily->genDeltaNodes(
                     nInner(f, lvl), nInnerOfCoarserSet(f, lvl), lvl == boundaryLvlOffset)) {
              bool found = false;

              for (size_t i = 0; i < finestNodes.size(); i++) {
                if (std::abs(finestNodes[i] - node) <= EPS) {
                  occurrences[i]++;
                  found = true;
                }
              }

              if (!found) nForeignNodes++;
            }
          }

          BOOST_CHECK_EQUAL(nForeignNodes, size_t{0});

          for (size_t i = 0; i < finestNodes.size(); i++) {
            BOOST_TEST_CONTEXT("Node " << finestNodes[i]) {
              BOOST_CHECK_EQUAL(occurrences[i], size_t{1});
            }
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Non_Nested_Nodes_Throw) {
  // Level 0 is the pair (f(0), 0) (empty coarser set): it is nested for every family, see
  // Empty_Coarser_Set_Gives_The_Regular_Nodes
  const std::vector<std::pair<NodeFamily*, Lvl2GPCntFunc>> nonNestedSettings{
      {equidistantNodes, linearLvl2GPCntFunction},
      {clenshawCurtisNodes, linearLvl2GPCntFunction},
      {firstTypeChebyshevNodes, linearLvl2GPCntFunction},
      {firstTypeChebyshevNodes, doublingLvl2GPCntFunction}};

  for (const auto& [nodeFamily, f] : nonNestedSettings) {
    for (LvlType lvl = 1; lvl <= 3; lvl++) {
      BOOST_TEST_CONTEXT(nameOf(nodeFamily)
                         << " nodes, " << (f == linearLvl2GPCntFunction ? "linear" : "doubling")
                         << " growth, level " << lvl) {
        const GPCntType n = nInner(f, lvl);
        const GPCntType m = nInnerOfCoarserSet(f, lvl);
        BOOST_CHECK_THROW(nodeFamily->genDeltaNodesWithoutBoundary(n, m), std::invalid_argument);
        BOOST_CHECK_THROW(nodeFamily->genDeltaNodesWithBoundary(n, m), std::invalid_argument);
        BOOST_CHECK_THROW(nodeFamily->genDeltaNodes(n, m, false), std::invalid_argument);
        BOOST_CHECK_THROW(nodeFamily->genDeltaNodes(n, m, true), std::invalid_argument);
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Coarser_Set_Larger_Than_The_Set_Throws) {
  for (const NodeFamily* const nodeFamily :
       {equidistantNodes, clenshawCurtisNodes, firstTypeChebyshevNodes}) {
    BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes") {
      BOOST_CHECK_THROW(nodeFamily->genDeltaNodesWithoutBoundary(3, 7), std::invalid_argument);
      BOOST_CHECK_THROW(nodeFamily->genDeltaNodesWithBoundary(3, 7), std::invalid_argument);
      BOOST_CHECK_THROW(nodeFamily->genDeltaNodes(3, 7, true), std::invalid_argument);
    }
  }
}

BOOST_AUTO_TEST_CASE(Tripling_Growth_Is_Not_Nested) {
  // 1, 3, 9, ... inner nodes: neither the equidistant nor the Chebyshev sets are nested
  for (const NodeFamily* const nodeFamily :
       {equidistantNodes, clenshawCurtisNodes, firstTypeChebyshevNodes}) {
    BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes") {
      const Lvl2GPCntFunc f = triplingLvl2GPCntFunction;
      BOOST_CHECK_THROW(
          nodeFamily->genDeltaNodesWithoutBoundary(nInner(f, 2), nInnerOfCoarserSet(f, 2)),
          std::invalid_argument);
    }
  }
}

BOOST_AUTO_TEST_CASE(Empty_Coarser_Set_Gives_The_Regular_Nodes) {
  for (const NodeFamily* const nodeFamily :
       {equidistantNodes, clenshawCurtisNodes, firstTypeChebyshevNodes}) {
    for (const GPCntType n :
         {GPCntType{0}, GPCntType{1}, GPCntType{2}, GPCntType{7}, GPCntType{12}}) {
      BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes, n = " << n) {
        const DataVector regular = nodeFamily->genNodesWithoutBoundary(n);
        const DataVector delta = nodeFamily->genDeltaNodesWithoutBoundary(n, 0);
        BOOST_REQUIRE_EQUAL(delta.size(), regular.size());
        for (size_t i = 0; i < delta.size(); i++) {
          BOOST_CHECK_EQUAL(std::bit_cast<uint64_t>(delta[i]), std::bit_cast<uint64_t>(regular[i]));
        }
        BOOST_CHECK_EQUAL(nodeFamily->genDeltaNodesWithBoundary(n, 0).size(),
                          static_cast<size_t>(n) + 2);
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Equal_Counts_Give_No_Delta_Node) {
  for (const NodeFamily* const nodeFamily :
       {equidistantNodes, clenshawCurtisNodes, firstTypeChebyshevNodes}) {
    BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes") {
      BOOST_CHECK_EQUAL(nodeFamily->genDeltaNodesWithoutBoundary(7, 7).size(), size_t{0});
      checkNodes(nodeFamily->genDeltaNodesWithBoundary(7, 7), DataVector{0.0, 1.0});
    }
  }
}

BOOST_AUTO_TEST_CASE(All_Count_Pairs) {
  // Every pair (n, m), m <= n <= 40: nested iff the inner nodes of m are inner nodes of n (by
  // brute force); then the delta nodes are the set difference, in order, and bitwise the regular
  // nodes of n at their positions; otherwise the generator throws.
  for (const NodeFamily* const nodeFamily : nestedNodeFamilies()) {
    for (GPCntType n = 0; n <= 40; n++) {
      const DataVector nodes = nodeFamily->genNodesWithoutBoundary(n);
      for (GPCntType m = 0; m <= n; m++) {
        BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes, n = " << n << ", m = " << m) {
          const DataVector coarserNodes = nodeFamily->genNodesWithoutBoundary(m);
          bool nested = true;
          for (const double node : coarserNodes) nested = nested && containsNode(nodes, node);
          if (!nested) {
            BOOST_CHECK_THROW(nodeFamily->genDeltaNodesWithoutBoundary(n, m),
                              std::invalid_argument);
            continue;
          }
          DataVector expected;
          size_t nMismatches = 0;
          const DataVector delta = nodeFamily->genDeltaNodesWithoutBoundary(n, m);
          for (const double node : nodes) {
            if (containsNode(coarserNodes, node)) continue;
            if (expected.size() < delta.size()) {
              nMismatches +=
                  std::bit_cast<uint64_t>(delta[expected.size()]) != std::bit_cast<uint64_t>(node);
            }
            expected.push_back(node);
          }
          BOOST_CHECK_EQUAL(delta.size(), expected.size());
          BOOST_CHECK_EQUAL(nMismatches, size_t{0});
        }
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()

/*********
Nestedness
*********/

BOOST_AUTO_TEST_SUITE(NodeFamily_nestedness)

BOOST_AUTO_TEST_CASE(Known_Settings) {
  BOOST_CHECK(equidistantNodes->isNested(doublingLvl2GPCntFunction));
  BOOST_CHECK(!equidistantNodes->isNested(linearLvl2GPCntFunction));

  BOOST_CHECK(clenshawCurtisNodes->isNested(doublingLvl2GPCntFunction));
  BOOST_CHECK(!clenshawCurtisNodes->isNested(linearLvl2GPCntFunction));

  BOOST_CHECK(!firstTypeChebyshevNodes->isNested(doublingLvl2GPCntFunction));
  BOOST_CHECK(!firstTypeChebyshevNodes->isNested(linearLvl2GPCntFunction));
}

BOOST_AUTO_TEST_CASE(Agrees_With_Brute_Force) {
  // Nested: every node of every level is also a node of the next level
  for (NodeFamily* const nodeFamily :
       {equidistantNodes, clenshawCurtisNodes, firstTypeChebyshevNodes}) {
    for (const Lvl2GPCntFunc f : {linearLvl2GPCntFunction, doublingLvl2GPCntFunction}) {
      BOOST_TEST_CONTEXT(nameOf(nodeFamily)
                         << " nodes, " << (f == linearLvl2GPCntFunction ? "linear" : "doubling")
                         << " growth") {
        bool nested = true;

        for (LvlType lvl = 0; lvl < 6; lvl++) {
          const DataVector finerNodes = innerNodes(nodeFamily, f, lvl + 1);

          for (const double node : innerNodes(nodeFamily, f, lvl)) {
            nested = nested && containsNode(finerNodes, node);
          }
        }

        BOOST_CHECK_EQUAL(nodeFamily->isNested(f), nested);
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Unknown_Growth_Function_Throws) {
  for (const NodeFamily* const nodeFamily :
       {equidistantNodes, clenshawCurtisNodes, firstTypeChebyshevNodes}) {
    BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes") {
      BOOST_CHECK_THROW(nodeFamily->isNested(triplingLvl2GPCntFunction),
                        sgpp::base::not_implemented_exception);
    }
  }
}

BOOST_AUTO_TEST_CASE(SGGenInstr_All_Dims) {
  // Nested iff the nodes of every dimension are nested w.r.t. the growth function of that dim
  CompleteSGGenInstr genInstr(2, 3);
  genInstr.setNodeFamilies({equidistantNodes, clenshawCurtisNodes, equidistantNodes});
  genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  BOOST_CHECK(genInstr.areNodesOfAllDimsNested());

  genInstr.setLvl2GPCntFuncForDim(linearLvl2GPCntFunction, 2);
  BOOST_CHECK(!genInstr.areNodesOfAllDimsNested());

  genInstr.setLvl2GPCntFuncForDim(doublingLvl2GPCntFunction, 2);
  genInstr.setNodeFamilyForDim(firstTypeChebyshevNodes, 0);
  BOOST_CHECK(!genInstr.areNodesOfAllDimsNested());

  genInstr.setNodeFamilyForDim(equidistantNodes, 0);
  genInstr.setLvl2GPCntFuncForDim(triplingLvl2GPCntFunction, 1);
  BOOST_CHECK_THROW(genInstr.areNodesOfAllDimsNested(), sgpp::base::not_implemented_exception);

  // Without dimensions, there is nothing that could be non-nested
  BOOST_CHECK(CompleteSGGenInstr(2, 0).areNodesOfAllDimsNested());
}

BOOST_AUTO_TEST_SUITE_END()

/****************
Node index maps
****************/

BOOST_AUTO_TEST_SUITE(NodeFamily_node_index_maps)

BOOST_AUTO_TEST_CASE(Handwritten_Values) {
  const NodeIdxLvlMapFunc mapBetweenLvls =
      tools::equidistant_nodes::mapNodeIdxBetweenLvlsForDoublingLvl2GPCntFunction;
  const NodeIdxLvlMapFunc mapFromDeltaLvl =
      tools::equidistant_nodes::mapNodeIdxFromDeltaTGLvlToRegularLvlForDoublingLvl2GPCntFunction;

  // Level 0: {1/2}, level 1: {1/4, 2/4, 3/4}, level 3: {1/16, ..., 15/16} (inner indices)
  BOOST_CHECK_EQUAL(mapBetweenLvls(0, 0, 0), 0u);
  BOOST_CHECK_EQUAL(mapBetweenLvls(0, 0, 1), 1u);
  BOOST_CHECK_EQUAL(mapBetweenLvls(0, 0, 3), 7u);
  BOOST_CHECK_EQUAL(mapBetweenLvls(2, 1, 1), 2u);
  BOOST_CHECK_EQUAL(mapBetweenLvls(2, 1, 3), 11u);

  // Delta level 1: {1/4, 3/4}, delta level 2: {1/8, 3/8, 5/8, 7/8}
  BOOST_CHECK_EQUAL(mapFromDeltaLvl(0, 0, 0), 0u);
  BOOST_CHECK_EQUAL(mapFromDeltaLvl(1, 1, 1), 2u);
  BOOST_CHECK_EQUAL(mapFromDeltaLvl(1, 1, 3), 11u);
  BOOST_CHECK_EQUAL(mapFromDeltaLvl(3, 2, 2), 6u);
  BOOST_CHECK_EQUAL(mapFromDeltaLvl(3, 2, 4), 27u);

  // Both nested node families share the index maps
  for (const NodeFamily* const nodeFamily : nestedNodeFamilies()) {
    BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes") {
      BOOST_CHECK(nodeFamily->getNodeIdxMapBetweenLvls(doublingLvl2GPCntFunction) ==
                  mapBetweenLvls);
      BOOST_CHECK(nodeFamily->getNodeIdxMapFromDeltaTGLvlToRegularLvl(doublingLvl2GPCntFunction) ==
                  mapFromDeltaLvl);
    }
  }
}

BOOST_AUTO_TEST_CASE(Map_Between_Levels_Preserves_The_Node) {
  for (const NodeFamily* const nodeFamily : nestedNodeFamilies()) {
    const Lvl2GPCntFunc f = doublingLvl2GPCntFunction;
    const NodeIdxLvlMapFunc map = nodeFamily->getNodeIdxMapBetweenLvls(f);

    for (LvlType originLvl = 0; originLvl <= 6; originLvl++) {
      const DataVector originNodes = innerNodes(nodeFamily, f, originLvl);

      for (LvlType targetLvl = originLvl; targetLvl <= MAX_LVL; targetLvl++) {
        BOOST_TEST_CONTEXT(nameOf(nodeFamily)
                           << " nodes, level " << originLvl << " -> " << targetLvl) {
          const DataVector targetNodes = innerNodes(nodeFamily, f, targetLvl);

          for (GPCntType i = 0; i < originNodes.size(); i++) {
            const GPCntType mappedIdx = map(i, originLvl, targetLvl);

            BOOST_TEST_CONTEXT("Node index " << i << " -> " << mappedIdx) {
              BOOST_REQUIRE_LT(mappedIdx, targetNodes.size());
              BOOST_CHECK_SMALL(targetNodes[mappedIdx] - originNodes[i], EPS);
            }
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Map_Between_Levels_Is_Identity_On_The_Same_Level_And_Transitive) {
  for (const NodeFamily* const nodeFamily : nestedNodeFamilies()) {
    const Lvl2GPCntFunc f = doublingLvl2GPCntFunction;
    const NodeIdxLvlMapFunc map = nodeFamily->getNodeIdxMapBetweenLvls(f);

    for (LvlType lvl1 = 0; lvl1 <= 5; lvl1++) {
      for (GPCntType i = 0; i < f(lvl1); i++) {
        BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes, level " << lvl1 << ", node " << i) {
          BOOST_CHECK_EQUAL(map(i, lvl1, lvl1), i);

          for (LvlType lvl2 = lvl1; lvl2 <= 6; lvl2++) {
            for (LvlType lvl3 = lvl2; lvl3 <= 7; lvl3++) {
              BOOST_CHECK_EQUAL(map(map(i, lvl1, lvl2), lvl2, lvl3), map(i, lvl1, lvl3));
            }
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Map_From_Delta_Level_Preserves_The_Node) {
  for (const NodeFamily* const nodeFamily : nestedNodeFamilies()) {
    const Lvl2GPCntFunc f = doublingLvl2GPCntFunction;
    const NodeIdxLvlMapFunc map = nodeFamily->getNodeIdxMapFromDeltaTGLvlToRegularLvl(f);

    for (LvlType deltaLvl = 0; deltaLvl <= 6; deltaLvl++) {
      const DataVector deltaNodes = expectedInnerDeltaNodes(nodeFamily, f, deltaLvl);

      for (LvlType targetLvl = deltaLvl; targetLvl <= MAX_LVL; targetLvl++) {
        BOOST_TEST_CONTEXT(nameOf(nodeFamily)
                           << " nodes, delta level " << deltaLvl << " -> level " << targetLvl) {
          const DataVector targetNodes = innerNodes(nodeFamily, f, targetLvl);

          for (GPCntType i = 0; i < deltaNodes.size(); i++) {
            const GPCntType mappedIdx = map(i, deltaLvl, targetLvl);

            BOOST_TEST_CONTEXT("Delta node index " << i << " -> " << mappedIdx) {
              BOOST_REQUIRE_LT(mappedIdx, targetNodes.size());
              BOOST_CHECK_SMALL(targetNodes[mappedIdx] - deltaNodes[i], EPS);
            }
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Non_Nested_Nodes_Throw) {
  const std::vector<std::pair<NodeFamily*, Lvl2GPCntFunc>> nonNestedSettings{
      {equidistantNodes, linearLvl2GPCntFunction},
      {clenshawCurtisNodes, linearLvl2GPCntFunction},
      {firstTypeChebyshevNodes, linearLvl2GPCntFunction},
      {firstTypeChebyshevNodes, doublingLvl2GPCntFunction}};

  for (const auto& [nodeFamily, f] : nonNestedSettings) {
    BOOST_TEST_CONTEXT(nameOf(nodeFamily)
                       << " nodes, " << (f == linearLvl2GPCntFunction ? "linear" : "doubling")
                       << " growth") {
      BOOST_CHECK_THROW(nodeFamily->getNodeIdxMapBetweenLvls(f), std::invalid_argument);
      BOOST_CHECK_THROW(nodeFamily->getNodeIdxMapFromDeltaTGLvlToRegularLvl(f),
                        std::invalid_argument);
    }
  }
}

BOOST_AUTO_TEST_CASE(Unknown_Growth_Function_Throws) {
  for (const NodeFamily* const nodeFamily :
       {equidistantNodes, clenshawCurtisNodes, firstTypeChebyshevNodes}) {
    BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes") {
      BOOST_CHECK_THROW(nodeFamily->getNodeIdxMapBetweenLvls(triplingLvl2GPCntFunction),
                        sgpp::base::not_implemented_exception);
      BOOST_CHECK_THROW(
          nodeFamily->getNodeIdxMapFromDeltaTGLvlToRegularLvl(triplingLvl2GPCntFunction),
          sgpp::base::not_implemented_exception);
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()
