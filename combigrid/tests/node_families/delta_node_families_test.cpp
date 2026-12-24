// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file delta_node_families_test.cpp
 * @brief Boost.Test cases for nested node sets of the node families: the delta nodes
 * @c NodeFamilyBase::genDeltaNodes* (the nodes a set of n inner nodes adds to a coarser set of m
 * inner nodes; level l adds the nodes of the pair (n(l), n(l - 1))) and the positions of the
 * coarser nodes @c NodeFamilyBase::positionsInFinerSet.
 *
 * Expected delta nodes and positions are computed only from @c NodeFamilyBase::genInnerNodes,
 * independently of the code of the nested sets.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <optional>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/growth_functions/doubling_growth.hpp>
#include <sgpp/combigrid/functions/growth_functions/growth_function.hpp>
#include <sgpp/combigrid/functions/growth_functions/linear_growth.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/first_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace sgpp::combigrid;
using DataVector = sgpp::base::DataVector;

static const NodeFamily equidistantNodes = EquidistantNodes();
static const NodeFamily clenshawCurtisNodes = ClenshawCurtisNodes();
static const NodeFamily firstTypeChebyshevNodes = FirstTypeChebyshevNodes();

namespace {

constexpr double EPS = 1e-12;

/// Highest level tested with the doubling growth function (2^(MAX_LVL + 1) - 1 inner nodes).
constexpr LvlType MAX_LVL = 8;

/// Inner nodes of level @p lvl (the node set of the delta nodes of level @p lvl).
GPCntType nInner(const GrowthFunction& growthFunction, const LvlType lvl) {
  return growthFunction->nInnerNodes(lvl);
}

/// Inner nodes of level @p lvl - 1 (the coarser node set; empty at level 0).
GPCntType nInnerOfCoarserSet(const GrowthFunction& growthFunction, const LvlType lvl) {
  return lvl > 0 ? growthFunction->nInnerNodes(lvl - 1) : 0;
}

/// The node families whose nodes are nested w.r.t. the doubling growth function.
const std::vector<NodeFamily>& nestedNodeFamilies() {
  static const std::vector<NodeFamily> funcs{equidistantNodes, clenshawCurtisNodes};
  return funcs;
}

std::string nameOf(const NodeFamily& nodeFamily) {
  if (nodeFamily == equidistantNodes) return "equidistant";
  if (nodeFamily == clenshawCurtisNodes) return "Clenshaw-Curtis";
  if (nodeFamily == firstTypeChebyshevNodes) return "first type Chebyshev";
  return "unknown";
}

/// Inner nodes of level @p lvl, i.e. the nodes of a regular tensor grid without boundary.
DataVector innerNodes(const NodeFamily& nodeFamily, const GrowthFunction& growthFunction,
                      const LvlType lvl) {
  return nodeFamily->genInnerNodes(growthFunction->nInnerNodes(lvl));
}

bool containsNode(const DataVector& nodes, const double node) {
  for (const double other : nodes) {
    if (std::abs(other - node) <= EPS) return true;
  }
  return false;
}

/// The inner nodes of level @p lvl that are no inner nodes of level @p lvl - 1 (in order).
DataVector expectedInnerDeltaNodes(const NodeFamily& nodeFamily,
                                   const GrowthFunction& growthFunction, const LvlType lvl) {
  const DataVector nodes = innerNodes(nodeFamily, growthFunction, lvl);

  if (lvl == 0) return nodes;

  const DataVector coarserNodes = innerNodes(nodeFamily, growthFunction, lvl - 1);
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

/**********
Delta nodes
**********/

BOOST_AUTO_TEST_SUITE(NodeFamily_delta_nodes)

BOOST_AUTO_TEST_CASE(Equidistant_Handwritten) {
  const NodeFamily ngf = equidistantNodes;
  const GrowthFunction f = DoublingGrowth();

  checkNodes(ngf->genDeltaNodes(nInner(f, 0), nInnerOfCoarserSet(f, 0)), DataVector{0.5});
  checkNodes(ngf->genDeltaNodes(nInner(f, 1), nInnerOfCoarserSet(f, 1)), DataVector{0.25, 0.75});
  checkNodes(ngf->genDeltaNodes(nInner(f, 2), nInnerOfCoarserSet(f, 2)),
             DataVector{0.125, 0.375, 0.625, 0.875});

  checkNodes(ngf->genDeltaNodesWithBoundary(nInner(f, 0), nInnerOfCoarserSet(f, 0)),
             DataVector{0.0, 0.5, 1.0});
  checkNodes(ngf->genDeltaNodesWithBoundary(nInner(f, 1), nInnerOfCoarserSet(f, 1)),
             DataVector{0.0, 0.25, 0.75, 1.0});
}

BOOST_AUTO_TEST_CASE(Clenshaw_Curtis_Handwritten) {
  // Level 1: the inner nodes are (1 - cos(k pi / 4)) / 2 for k = 1, 2, 3; k = 2 is the midpoint
  const NodeFamily ngf = clenshawCurtisNodes;
  const GrowthFunction f = DoublingGrowth();
  const double sqrt2 = std::sqrt(2.0);

  checkNodes(ngf->genDeltaNodes(nInner(f, 0), nInnerOfCoarserSet(f, 0)), DataVector{0.5});
  checkNodes(ngf->genDeltaNodes(nInner(f, 1), nInnerOfCoarserSet(f, 1)),
             DataVector{(2.0 - sqrt2) / 4.0, (2.0 + sqrt2) / 4.0});
  checkNodes(ngf->genDeltaNodesWithBoundary(nInner(f, 1), nInnerOfCoarserSet(f, 1)),
             DataVector{0.0, (2.0 - sqrt2) / 4.0, (2.0 + sqrt2) / 4.0, 1.0});
}

BOOST_AUTO_TEST_CASE(Without_Boundary_Are_The_New_Inner_Nodes) {
  for (const NodeFamily& nodeFamily : nestedNodeFamilies()) {
    for (LvlType lvl = 0; lvl <= MAX_LVL; lvl++) {
      BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes, level " << lvl) {
        checkNodes(nodeFamily->genDeltaNodes(nInner(DoublingGrowth(), lvl),
                                             nInnerOfCoarserSet(DoublingGrowth(), lvl)),
                   expectedInnerDeltaNodes(nodeFamily, DoublingGrowth(), lvl));
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(With_Boundary_Are_Framed_By_Zero_And_One) {
  for (const NodeFamily& nodeFamily : nestedNodeFamilies()) {
    for (LvlType lvl = 0; lvl <= MAX_LVL; lvl++) {
      BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes, level " << lvl) {
        checkNodes(nodeFamily->genDeltaNodesWithBoundary(nInner(DoublingGrowth(), lvl),
                                                         nInnerOfCoarserSet(DoublingGrowth(), lvl)),
                   withBoundary(expectedInnerDeltaNodes(nodeFamily, DoublingGrowth(), lvl)));
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Bitwise_The_Regular_Nodes_At_The_Even_Positions) {
  // With the doubling growth, the inner nodes of level l at the even 0-based positions are the
  // nodes level l adds to level l - 1 (all nodes at level 0). Both generators compute them with
  // the same operations, so they agree bitwise (within one build), also with the boundary nodes.
  for (const NodeFamily& nodeFamily : nestedNodeFamilies()) {
    for (LvlType lvl = 0; lvl <= 20; lvl++) {
      BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes, level " << lvl) {
        const GrowthFunction f = DoublingGrowth();
        const DataVector regular = nodeFamily->genInnerNodes(f->nInnerNodes(lvl));
        const DataVector delta =
            nodeFamily->genDeltaNodes(nInner(f, lvl), nInnerOfCoarserSet(f, lvl));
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
  for (const NodeFamily& nodeFamily : nestedNodeFamilies()) {
    for (LvlType lvl = 0; lvl <= MAX_LVL; lvl++) {
      BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes, level " << lvl) {
        const GrowthFunction f = DoublingGrowth();

        checkNodes(nodeFamily->genDeltaNodes(nInner(f, lvl), nInnerOfCoarserSet(f, lvl), false),
                   nodeFamily->genDeltaNodes(nInner(f, lvl), nInnerOfCoarserSet(f, lvl)));
        checkNodes(
            nodeFamily->genDeltaNodes(nInner(f, lvl), nInnerOfCoarserSet(f, lvl), true),
            nodeFamily->genDeltaNodesWithBoundary(nInner(f, lvl), nInnerOfCoarserSet(f, lvl)));
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(In_Place_Variant_Writes_Only_Into_The_Span) {
  constexpr double SENTINEL = -1.0;

  for (const NodeFamily& nodeFamily : nestedNodeFamilies()) {
    for (LvlType lvl = 0; lvl <= MAX_LVL; lvl++) {
      for (const bool includeBoundary : {false, true}) {
        BOOST_TEST_CONTEXT(nameOf(nodeFamily)
                           << " nodes, level " << lvl << ", boundary: " << includeBoundary) {
          const GrowthFunction f = DoublingGrowth();
          const size_t nNodes =
              nInner(f, lvl) - nInnerOfCoarserSet(f, lvl) + (includeBoundary ? 2 : 0);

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
  for (const NodeFamily& nodeFamily : nestedNodeFamilies()) {
    for (LvlType maxLvl = 0; maxLvl <= MAX_LVL; maxLvl++) {
      for (LvlType boundaryLvlOffset = 0; boundaryLvlOffset <= maxLvl + 1; boundaryLvlOffset++) {
        BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes, max. level " << maxLvl
                                              << ", boundary level offset " << boundaryLvlOffset) {
          const GrowthFunction f = DoublingGrowth();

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
  // Level 0 is the pair (n(0), 0) (empty coarser set): it is nested for every family, see
  // Empty_Coarser_Set_Gives_The_Regular_Nodes
  const std::vector<std::pair<NodeFamily, GrowthFunction>> nonNestedSettings{
      {equidistantNodes, LinearGrowth()},
      {clenshawCurtisNodes, LinearGrowth()},
      {firstTypeChebyshevNodes, LinearGrowth()},
      {firstTypeChebyshevNodes, DoublingGrowth()}};

  for (const auto& [nodeFamily, f] : nonNestedSettings) {
    // First-type Chebyshev nodes: the pair (3, 1) of level 1 of the doubling growth is nested
    for (LvlType lvl = (f == DoublingGrowth() ? 2 : 1); lvl <= 3; lvl++) {
      BOOST_TEST_CONTEXT(nameOf(nodeFamily)
                         << " nodes, " << (f == LinearGrowth() ? "linear" : "doubling")
                         << " growth, level " << lvl) {
        const GPCntType n = nInner(f, lvl);
        const GPCntType m = nInnerOfCoarserSet(f, lvl);
        BOOST_CHECK_THROW(nodeFamily->genDeltaNodes(n, m), std::invalid_argument);
        BOOST_CHECK_THROW(nodeFamily->genDeltaNodesWithBoundary(n, m), std::invalid_argument);
        BOOST_CHECK_THROW(nodeFamily->genDeltaNodes(n, m, false), std::invalid_argument);
        BOOST_CHECK_THROW(nodeFamily->genDeltaNodes(n, m, true), std::invalid_argument);
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Coarser_Set_Larger_Than_The_Set_Throws) {
  for (const NodeFamily& nodeFamily :
       {equidistantNodes, clenshawCurtisNodes, firstTypeChebyshevNodes}) {
    BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes") {
      BOOST_CHECK_THROW(nodeFamily->genDeltaNodes(3, 7), std::invalid_argument);
      BOOST_CHECK_THROW(nodeFamily->genDeltaNodesWithBoundary(3, 7), std::invalid_argument);
      BOOST_CHECK_THROW(nodeFamily->genDeltaNodes(3, 7, true), std::invalid_argument);
    }
  }
}

BOOST_AUTO_TEST_CASE(First_Type_Chebyshev_Nodes_With_Odd_Ratio) {
  // The set of m nodes is a subset of the set of n iff n / m is odd
  for (const auto& [n, m] : {std::pair<GPCntType, GPCntType>{3, 1}, {9, 3}, {27, 9}, {15, 3}}) {
    BOOST_TEST_CONTEXT("n = " << n << ", m = " << m) {
      BOOST_CHECK_EQUAL(firstTypeChebyshevNodes->genDeltaNodes(n, m).size(), size_t{n - m});
    }
  }
}

BOOST_AUTO_TEST_CASE(Empty_Coarser_Set_Gives_The_Regular_Nodes) {
  for (const NodeFamily& nodeFamily :
       {equidistantNodes, clenshawCurtisNodes, firstTypeChebyshevNodes}) {
    for (const GPCntType n :
         {GPCntType{0}, GPCntType{1}, GPCntType{2}, GPCntType{7}, GPCntType{12}}) {
      BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes, n = " << n) {
        const DataVector regular = nodeFamily->genInnerNodes(n);
        const DataVector delta = nodeFamily->genDeltaNodes(n, 0);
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
  for (const NodeFamily& nodeFamily :
       {equidistantNodes, clenshawCurtisNodes, firstTypeChebyshevNodes}) {
    BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes") {
      BOOST_CHECK_EQUAL(nodeFamily->genDeltaNodes(7, 7).size(), size_t{0});
      checkNodes(nodeFamily->genDeltaNodesWithBoundary(7, 7), DataVector{0.0, 1.0});
    }
  }
}

BOOST_AUTO_TEST_CASE(All_Count_Pairs) {
  // Every pair (n, m), m <= n <= 40: nested iff the inner nodes of m are inner nodes of n (by
  // brute force); then the delta nodes are the set difference, in order, and bitwise the regular
  // nodes of n at their positions; otherwise the generator throws.
  for (const NodeFamily& nodeFamily :
       {equidistantNodes, clenshawCurtisNodes, firstTypeChebyshevNodes}) {
    for (GPCntType n = 0; n <= 40; n++) {
      const DataVector nodes = nodeFamily->genInnerNodes(n);
      for (GPCntType m = 0; m <= n; m++) {
        BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes, n = " << n << ", m = " << m) {
          const DataVector coarserNodes = nodeFamily->genInnerNodes(m);
          bool nested = true;
          for (const double node : coarserNodes) nested = nested && containsNode(nodes, node);
          if (!nested) {
            BOOST_CHECK_THROW(nodeFamily->genDeltaNodes(n, m), std::invalid_argument);
            continue;
          }
          DataVector expected;
          size_t nMismatches = 0;
          const DataVector delta = nodeFamily->genDeltaNodes(n, m);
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

/**************************
Positions in the finer set
**************************/

BOOST_AUTO_TEST_SUITE(NodeFamily_positions_in_finer_set)

BOOST_AUTO_TEST_CASE(Handwritten_Values) {
  const std::vector<GPCntType> none, midpoint{1}, third{1, 3, 5};
  for (const NodeFamily& nodeFamily : nestedNodeFamilies()) {
    BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes") {
      BOOST_CHECK(nodeFamily->positionsInFinerSet(1, 3) == midpoint);
      BOOST_CHECK(nodeFamily->positionsInFinerSet(3, 7) == third);
      BOOST_CHECK(nodeFamily->positionsInFinerSet(0, 5) == none);
      BOOST_CHECK(!nodeFamily->positionsInFinerSet(1, 2));
      BOOST_CHECK(!nodeFamily->positionsInFinerSet(3, 1));
      BOOST_CHECK(!nodeFamily->positionsInFinerSet(1, 0));
    }
  }
  BOOST_CHECK(firstTypeChebyshevNodes->positionsInFinerSet(1, 3) == midpoint);
  BOOST_CHECK(firstTypeChebyshevNodes->positionsInFinerSet(3, 9) ==
              std::vector<GPCntType>({1, 4, 7}));
  BOOST_CHECK(!firstTypeChebyshevNodes->positionsInFinerSet(3, 7));
}

BOOST_AUTO_TEST_CASE(All_Count_Pairs_Agree_With_Brute_Force) {
  for (const NodeFamily& nodeFamily :
       {equidistantNodes, clenshawCurtisNodes, firstTypeChebyshevNodes}) {
    for (GPCntType n = 0; n <= 40; n++) {
      const DataVector finerNodes = nodeFamily->genInnerNodes(n);
      for (GPCntType m = 0; m <= 41; m++) {
        const DataVector nodes = nodeFamily->genInnerNodes(m);
        std::vector<GPCntType> expected;
        for (const double node : nodes) {
          for (GPCntType i = 0; i < n; i++) {
            if (std::abs(finerNodes[i] - node) <= EPS) expected.push_back(i);
          }
        }
        BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes, n = " << n << ", m = " << m) {
          const std::optional<std::vector<GPCntType>> positions =
              nodeFamily->positionsInFinerSet(m, n);
          BOOST_CHECK_EQUAL(positions.has_value(), expected.size() == m);
          if (positions) {
            BOOST_CHECK_EQUAL_COLLECTIONS(positions->begin(), positions->end(), expected.begin(),
                                          expected.end());
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Overrides_Agree_With_The_Default) {
  // Equidistant and Clenshaw-Curtis nodes decide by the counts, the default compares the nodes:
  // the same positions, also for long node sets (small gaps of the Clenshaw-Curtis nodes at 0, 1)
  std::vector<std::pair<GPCntType, GPCntType>> pairs;
  for (GPCntType n = 0; n <= 100; n++) {
    for (GPCntType m = 0; m <= n; m++) pairs.push_back({m, n});
  }
  for (LvlType lvl = 6; lvl < 18; lvl++) {
    const GPCntType n = (GPCntType{2} << lvl) - 1;
    pairs.insert(pairs.end(), {{n, 2 * n + 1}, {n, 3 * n + 2}, {n, 2 * n}, {n, n + 1}, {n, n}});
  }
  for (const NodeFamily& nodeFamily : nestedNodeFamilies()) {
    for (const auto& [m, n] : pairs) {
      BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes, m = " << m << ", n = " << n) {
        BOOST_CHECK(nodeFamily->positionsInFinerSet(m, n) ==
                    nodeFamily->NodeFamilyBase::positionsInFinerSet(m, n));
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Direct_Delta_Generators_Agree_With_The_Default) {
  for (const NodeFamily& nodeFamily : nestedNodeFamilies()) {
    for (const auto& [n, m] :
         {std::pair<GPCntType, GPCntType>{7, 3}, {26, 8}, {11, 0}, {5, 5}, {1023, 511}}) {
      BOOST_TEST_CONTEXT(nameOf(nodeFamily) << " nodes, n = " << n << ", m = " << m) {
        const DataVector direct = nodeFamily->genDeltaNodes(n, m);
        DataVector byPositions(n - m);
        nodeFamily->NodeFamilyBase::genDeltaNodes(n, m, std::span<double>(byPositions));
        BOOST_REQUIRE_EQUAL(direct.size(), byPositions.size());
        size_t nMismatches = 0;
        for (size_t i = 0; i < direct.size(); i++) {
          nMismatches +=
              std::bit_cast<uint64_t>(direct[i]) != std::bit_cast<uint64_t>(byPositions[i]);
        }
        BOOST_CHECK_EQUAL(nMismatches, size_t{0});
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()
