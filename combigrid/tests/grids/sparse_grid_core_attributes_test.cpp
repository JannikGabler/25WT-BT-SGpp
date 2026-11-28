// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sparse_grid_core_attributes_test.cpp
 * @brief Boost.Test cases for @c SGCoreAttributes: default state, getters / setters, helper
 * operations, the core attributes of generation instructions (base class part) and the copy
 * that @c SparseGrid / @c DeltasSparseGrid store (@c getCoreAttributes).
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <cstddef>
#include <functional>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/first_type_chebyshev_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/second_type_chebyshev_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <type_traits>
#include <utility>
#include <vector>

using namespace sgpp::combigrid;

namespace {

NodeFamily* const equidistantNodes = getEquidistantNodes();
NodeFamily* const clenshawCurtisNodes = getClenshawCurtisNodes();
NodeFamily* const firstTypeChebyshevNodes = getFirstTypeChebyshevNodes();

void checkEqual(const SGCoreAttributes& result, const SGCoreAttributes& expected) {
  BOOST_CHECK_EQUAL(result.nDim(), expected.nDim());
  BOOST_CHECK_EQUAL(result.getBoundaryLevelOffset(), expected.getBoundaryLevelOffset());
  BOOST_CHECK(result.getDomain() == expected.getDomain());
  BOOST_CHECK(result.getNodeFamilies() == expected.getNodeFamilies());
  BOOST_CHECK(result.getLvl2GPCntFuncs() == expected.getLvl2GPCntFuncs());
}

/// Non-default attributes in 3 dimensions (nested nodes in every dimension).
SGCoreAttributes customAttributes() {
  SGCoreAttributes attributes(3);
  attributes.setNodeFamilies({clenshawCurtisNodes, equidistantNodes, clenshawCurtisNodes});
  attributes.setLvl2GPCntFuncs(
      {doublingLvl2GPCntFunction, doublingLvl2GPCntFunction, doublingLvl2GPCntFunction});
  attributes.setBoundaryLevelOffset(1);
  attributes.setDomain(HyperCubeArea{{0.0, 1.0}, {-1.0, 1.0}, {2.0, 5.0}});
  return attributes;
}

/// Copies the attributes into the base-class part of @p genInstr.
void assignTo(SGCoreAttributes& genInstr, const SGCoreAttributes& attributes) {
  genInstr = attributes;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(SGCoreAttributes_tests)

BOOST_AUTO_TEST_CASE(Default_State) {
  for (const size_t nDim : {0u, 1u, 4u}) {
    BOOST_TEST_CONTEXT("nDim " << nDim) {
      const SGCoreAttributes attributes(nDim);
      BOOST_CHECK_EQUAL(attributes.nDim(), nDim);
      BOOST_CHECK_EQUAL(attributes.getBoundaryLevelOffset(), 0u);
      BOOST_CHECK(attributes.getDomain() == HyperCubeArea(nDim, {0.0, 1.0}));
      BOOST_CHECK(attributes.getNodeFamilies() == std::vector<NodeFamily*>(nDim, equidistantNodes));
      BOOST_CHECK(attributes.getLvl2GPCntFuncs() ==
                  std::vector<Lvl2GPCntFunc>(nDim, doublingLvl2GPCntFunction));
    }
  }
}

BOOST_AUTO_TEST_CASE(Per_Dimension_And_Uniform_Setters) {
  SGCoreAttributes attributes(3);
  attributes.setDomain({-2.0, 3.0});
  attributes.setDomainForDim({4.0, 6.0}, 1);
  attributes.setNodeFamily(clenshawCurtisNodes);
  attributes.setNodeFamilyForDim(firstTypeChebyshevNodes, 2);
  attributes.setLvl2GPCntFunc(linearLvl2GPCntFunction);
  attributes.setLvl2GPCntFuncForDim(doublingLvl2GPCntFunction, 0);
  attributes.setBoundaryLevelOffset(7);

  BOOST_CHECK(attributes.getDomain() == HyperCubeArea({{-2.0, 3.0}, {4.0, 6.0}, {-2.0, 3.0}}));
  BOOST_CHECK(attributes.getDomainForDim(1) == std::make_pair(4.0, 6.0));
  BOOST_CHECK(attributes.getNodeFamilyForDim(0) == clenshawCurtisNodes);
  BOOST_CHECK(attributes.getNodeFamilyForDim(2) == firstTypeChebyshevNodes);
  BOOST_CHECK(attributes.getLvl2GPCntFuncForDim(0) == doublingLvl2GPCntFunction);
  BOOST_CHECK(attributes.getLvl2GPCntFuncForDim(1) == linearLvl2GPCntFunction);
  BOOST_CHECK_EQUAL(attributes.getBoundaryLevelOffset(), 7u);
  BOOST_CHECK_CLOSE_FRACTION(attributes.getVolumeOfDomain(), 5.0 * 2.0 * 5.0, 1e-15);
}

// The vector setters copy the leading min(nDim, size) entries and keep the others.
BOOST_AUTO_TEST_CASE(Vector_Setters_Copy_Leading_Entries) {
  SGCoreAttributes attributes(3);
  attributes.setDomain(HyperCubeArea{{1.0, 2.0}});
  attributes.setNodeFamilies(
      {clenshawCurtisNodes, firstTypeChebyshevNodes, equidistantNodes, clenshawCurtisNodes});
  attributes.setLvl2GPCntFuncs({linearLvl2GPCntFunction});

  BOOST_CHECK(attributes.getDomain() == HyperCubeArea({{1.0, 2.0}, {0.0, 1.0}, {0.0, 1.0}}));
  BOOST_CHECK(
      attributes.getNodeFamilies() ==
      std::vector<NodeFamily*>({clenshawCurtisNodes, firstTypeChebyshevNodes, equidistantNodes}));
  BOOST_CHECK(attributes.getLvl2GPCntFuncs() ==
              std::vector<Lvl2GPCntFunc>(
                  {linearLvl2GPCntFunction, doublingLvl2GPCntFunction, doublingLvl2GPCntFunction}));
}

BOOST_AUTO_TEST_CASE(Helper_Operations) {
  BOOST_CHECK_EQUAL(SGCoreAttributes(0).getVolumeOfDomain(), 0.0);

  SGCoreAttributes attributes(4);
  // Clenshaw-Curtis and second-type Chebyshev nodes are the same singleton
  attributes.setNodeFamilies(
      {clenshawCurtisNodes, equidistantNodes, getSecondTypeChebyshevNodes(), equidistantNodes});
  BOOST_CHECK(attributes.getUniqueNodeFamilies() ==
              std::vector<NodeFamily*>({clenshawCurtisNodes, equidistantNodes}));
  BOOST_CHECK(attributes.areNodesOfAllDimsNested());

  attributes.setNodeFamilyForDim(firstTypeChebyshevNodes, 3);
  BOOST_CHECK(!attributes.areNodesOfAllDimsNested());

  attributes.resize(2);
  BOOST_CHECK_EQUAL(attributes.nDim(), 2u);
  BOOST_CHECK(attributes.getNodeFamilies() ==
              std::vector<NodeFamily*>({clenshawCurtisNodes, equidistantNodes}));
  attributes.resize(3);
  BOOST_CHECK(attributes.getDomainForDim(2) == std::make_pair(0.0, 0.0));
  BOOST_CHECK(attributes.getNodeFamilyForDim(2) == nullptr);
  BOOST_CHECK(attributes.getLvl2GPCntFuncForDim(2) == nullptr);
}

BOOST_AUTO_TEST_CASE(Generation_Instructions_Are_Core_Attributes) {
  static_assert(std::is_base_of_v<SGCoreAttributes, SGGenInstr>);

  CompleteSGGenInstr complete(3, 3);
  assignTo(complete, customAttributes());
  checkEqual(complete, customAttributes());
  // A copy of the base-class part has the instruction's attributes and is independent of it
  const SGCoreAttributes copy = complete;
  complete.setNodeFamily(firstTypeChebyshevNodes);
  checkEqual(copy, customAttributes());

  const LvlMIVec mis{{2, 0, 1}, {0, 1, 0}};
  MIVecSGGenInstr miVec(mis);
  checkEqual(miVec, SGCoreAttributes(3));
  assignTo(miVec, customAttributes());
  checkEqual(miVec, customAttributes());
  BOOST_CHECK_EQUAL(miVec.genReducedMIVec().nMI(), MIVecSGGenInstr(mis).genReducedMIVec().nMI());
}

// The grids expose the core attributes of their instruction (d = 1, boundary level offsets 0 / 1,
// non-unit domains, both grid classes).
BOOST_AUTO_TEST_CASE(Grids_Expose_Core_Attributes_Of_Instruction) {
  for (const size_t nDim : {1u, 3u}) {
    for (const LvlType boundaryLvlOffset : {0u, 1u}) {
      BOOST_TEST_CONTEXT("nDim " << nDim << ", boundary level offset " << boundaryLvlOffset) {
        CompleteSGGenInstr genInstr(3, nDim);
        genInstr.setNodeFamily(clenshawCurtisNodes);
        genInstr.setNodeFamilyForDim(equidistantNodes, 0);
        genInstr.setBoundaryLevelOffset(boundaryLvlOffset);
        genInstr.setDomain({-0.5, 1.5});
        genInstr.setDomainForDim({2.0, 3.0}, nDim - 1);

        const SparseGrid sg(genInstr);
        const DeltasSparseGrid deltasSG(genInstr);
        checkEqual(sg.getCoreAttributes(), genInstr);
        checkEqual(deltasSG.getCoreAttributes(), genInstr);
        BOOST_CHECK_EQUAL(sg.getCoreAttributes().nDim(), sg.nDim());
        BOOST_CHECK_EQUAL(deltasSG.getCoreAttributes().nDim(), deltasSG.nDim());
      }
    }
  }
}

// Equality: every attribute matters; node families compare by identity of their singletons.
BOOST_AUTO_TEST_CASE(Equality) {
  const SGCoreAttributes reference = customAttributes();
  BOOST_CHECK(reference == customAttributes());
  BOOST_CHECK(SGCoreAttributes(0) == SGCoreAttributes(0));
  BOOST_CHECK(SGCoreAttributes(2) != SGCoreAttributes(3));

  const std::vector<std::function<void(SGCoreAttributes&)>> changes{
      [](SGCoreAttributes& a) { a.setBoundaryLevelOffset(0); },
      [](SGCoreAttributes& a) { a.setDomainForDim({0.0, 1.0 + 1e-15}, 0); },
      [](SGCoreAttributes& a) { a.setNodeFamilyForDim(firstTypeChebyshevNodes, 1); },
      [](SGCoreAttributes& a) { a.setLvl2GPCntFuncForDim(linearLvl2GPCntFunction, 2); },
      [](SGCoreAttributes& a) { a.resize(2); }};
  for (size_t i = 0; i < changes.size(); i++) {
    BOOST_TEST_CONTEXT("change " << i) {
      SGCoreAttributes changed = customAttributes();
      changes[i](changed);
      BOOST_CHECK(changed != reference);
      BOOST_CHECK(reference != changed);
    }
  }

  // Clenshaw-Curtis and second-type Chebyshev nodes are the same singleton
  SGCoreAttributes cheb2 = customAttributes();
  cheb2.setNodeFamily(getSecondTypeChebyshevNodes());
  cheb2.setNodeFamilyForDim(equidistantNodes, 1);
  BOOST_CHECK(cheb2 == reference);

  // Grids compare their stored attributes with those of an instruction
  CompleteSGGenInstr genInstr(3, 3);
  assignTo(genInstr, reference);
  const SparseGrid sg(genInstr);
  BOOST_CHECK(sg.getCoreAttributes() == genInstr);
  BOOST_CHECK(genInstr == sg.getCoreAttributes());
  BOOST_CHECK(sg.getCoreAttributes() == DeltasSparseGrid(genInstr).getCoreAttributes());
}

BOOST_AUTO_TEST_SUITE_END()
