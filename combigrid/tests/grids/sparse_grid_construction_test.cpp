// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sparse_grid_construction_test.cpp
 * @brief Boost.Test cases verifying the construction of @c SparseGrid objects from
 * @c CompleteSGGenInstr and @c MIVecSGGenInstr instructions (level multi-indices, combination
 * coefficients, node positions, boundary handling, cached meta values) and the
 * core attributes stored in the grid.
 *
 * The expected grids are assembled by hand in @c ExpectedSG, a list of owning
 * @c TensorGridCTData. Their multi-indices and coefficients are computed by closed formulas or
 * brute force, and their node lists only from @c NodeFamily::genNodesWithoutBoundary (mapped
 * onto the domain with @c tools::mapToDomain), independently of the library's sparse grid
 * generation code.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <bit>
#include <cstdint>
#include <functional>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/base/tools/RandomNumberGenerator.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/grids/tensor_grid.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/tensor_grid/tensor_grid_combination_technique_data.hpp>
#include <sgpp/combigrid/miscellaneous/tensor_grid/tensor_grid_combination_technique_data_view.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/multiindices/multiindex.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/first_type_chebyshev_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/comparison/nearly_equal.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>
#include <sgpp/combigrid/tools/math/binomial.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <string>
#include <type_traits>
#include <vector>

using namespace sgpp::combigrid;

static sgpp::base::RandomNumberGenerator& randGen =
    sgpp::base::RandomNumberGenerator::getInstance();
static NodeFamily* const equidistantNodes = getEquidistantNodes();
static NodeFamily* const clenshawCurtisNodes = getClenshawCurtisNodes();
static NodeFamily* const firstTypeChebyshevNodes = getFirstTypeChebyshevNodes();

namespace {

/// Expected tensor grid assembled by hand: its node list per dimension.
using ExpectedTG = std::vector<sgpp::base::DataVector>;

/// Expected summand of a sparse grid (owning; the counterpart of TensorGridCTData).
struct ExpectedTGData {
  LvlMI mi;
  CTCoeffType coefficient;
  ExpectedTG tensorGrid;
};

/// Whether @p tg has the node lists @p expected (approximately, as TensorGridView::operator==).
bool sameTG(const TensorGridView tg, const ExpectedTG& expected) {
  if (tg.nDim() != expected.size()) return false;
  for (size_t dim = 0; dim < tg.nDim(); dim++) {
    if (tg.nGPInDim(dim) != expected[dim].size()) return false;
    for (size_t i = 0; i < expected[dim].size(); i++) {
      if (!tools::nearlyEqual(tg.nodesInDim(dim)[i], expected[dim][i])) return false;
    }
  }
  return true;
}
bool sameTG(const TensorGridView tg, const TensorGridView other) { return tg == other; }

/// Expected sparse grid assembled by hand: owning copies of its tensor grids.
class ExpectedSG {
 public:
  explicit ExpectedSG(const size_t nDim) : nDim_(nDim) {}

  void addTensorGrid(ExpectedTGData&& tg) { tgs.push_back(std::move(tg)); }
  size_t nDim() const { return nDim_; }
  size_t nTG() const { return tgs.size(); }
  std::vector<ExpectedTGData>::const_iterator begin() const { return tgs.begin(); }
  std::vector<ExpectedTGData>::const_iterator end() const { return tgs.end(); }

 private:
  size_t nDim_;
  std::vector<ExpectedTGData> tgs;
};

/// String representation of @p mi for test messages, e.g. "(1, 0, 2)".
std::string toString(const LvlMI& mi) {
  std::string result = "(";

  for (size_t dim = 0; dim < mi.size(); dim++) {
    result += (dim == 0 ? "" : ", ") + std::to_string(mi[dim]);
  }

  return result + ")";
}

/// The @p nInnerNodes inner nodes of @p nodeFamily, framed by 0 and 1 if @p withBoundary.
sgpp::base::DataVector expectedNodes(const NodeFamily* nodeFamily, const GPCntType nInnerNodes,
                                     const bool withBoundary) {
  const sgpp::base::DataVector innerNodes = nodeFamily->genNodesWithoutBoundary(nInnerNodes);

  if (!withBoundary) {
    return innerNodes;
  }

  sgpp::base::DataVector nodes(nInnerNodes + 2);
  nodes[0] = 0.0;
  std::copy(innerNodes.begin(), innerNodes.end(), nodes.begin() + 1);
  nodes[nInnerNodes + 1] = 1.0;

  return nodes;
}

/// Tensor grid with the given per-dimension node lists.
ExpectedTG makeTG(const std::vector<sgpp::base::DataVector>& nodesPerDim) { return nodesPerDim; }

/**
 * Tensor grid of level @p mi as it should be generated from @p genInstr: in dimension k,
 * Lvl2GPCntFunc_k(l_k) inner nodes of NodeFamily_k, plus the boundary nodes 0 and 1 iff
 * l_k >= boundary level offset, mapped onto the domain with tools::mapToDomain.
 */
ExpectedTG expectedTG(const LvlMI& mi, const SGGenInstr& genInstr) {
  std::vector<sgpp::base::DataVector> nodesPerDim;

  for (size_t dim = 0; dim < genInstr.nDim(); dim++) {
    nodesPerDim.push_back(expectedNodes(genInstr.getNodeFamilyForDim(dim),
                                        genInstr.getLvl2GPCntFuncForDim(dim)(mi[dim]),
                                        mi[dim] >= genInstr.getBoundaryLevelOffset()));
    const auto [lower, upper] = genInstr.getDomainForDim(dim);
    for (double& node : nodesPerDim.back()) node = tools::mapToDomain(node, lower, upper - lower);
  }

  return makeTG(nodesPerDim);
}

/// Calls @p func for every multi-index l with 0 <= l <= @p upper (component-wise).
void forEachMIInBox(const LvlMI& upper, const std::function<void(const LvlMI&)>& func) {
  LvlMI mi(upper.size(), LvlType{0});

  const std::function<void(size_t)> recurse = [&](const size_t dim) {
    if (dim == upper.size()) {
      func(mi);
      return;
    }

    for (LvlType lvl = 0; lvl <= upper[dim]; lvl++) {
      mi[dim] = lvl;
      recurse(dim + 1);
    }
  };

  recurse(0);
}

/**
 * Expected complete sparse grid of level @p maxLvl (with at least one dimension): every l with
 * |l|_1 <= maxLvl whose closed-form coefficient (-1)^q * binom(d - 1, q), q = maxLvl - |l|_1,
 * is non-zero.
 */
ExpectedSG genExpectedCompleteSG(const SGGenInstr& genInstr, const LvlType maxLvl) {
  const size_t nDim = genInstr.nDim();
  ExpectedSG expected(nDim);

  forEachMIInBox(LvlMI(nDim, maxLvl), [&](const LvlMI& mi) {
    const LvlType lvlSum = mi.sumOfElems();
    if (lvlSum > maxLvl) return;

    const CTCoeffType q = static_cast<CTCoeffType>(maxLvl - lvlSum);
    const CTCoeffType coeff =
        (q % 2 == 0 ? 1 : -1) * tools::binomial(static_cast<CTCoeffType>(nDim) - 1, q);

    if (coeff != 0) {
      expected.addTensorGrid(ExpectedTGData{mi, coeff, expectedTG(mi, genInstr)});
    }
  });

  return expected;
}

/**
 * Expected sparse grid of an @c MIVecSGGenInstr with input @p inputMIs, by brute force: the
 * downwards closure I of the input is enumerated in its bounding box and every coefficient is
 * computed by the inclusion-exclusion formula c_l = sum over z in {0,1}^d with l + z in I of
 * (-1)^|z|_1. Tensor grids with coefficient 0 are omitted.
 */
ExpectedSG genExpectedMIVecSG(const std::vector<LvlMI>& inputMIs, const SGGenInstr& genInstr) {
  const size_t nDim = genInstr.nDim();

  const auto isInClosure = [&inputMIs, nDim](const LvlMI& mi) {
    return std::any_of(inputMIs.begin(), inputMIs.end(), [&mi, nDim](const LvlMI& inputMI) {
      for (size_t dim = 0; dim < nDim; dim++) {
        if (mi[dim] > inputMI[dim]) return false;
      }
      return true;
    });
  };

  LvlMI upper(nDim, LvlType{0});
  for (const LvlMI& inputMI : inputMIs) {
    for (size_t dim = 0; dim < nDim; dim++) {
      upper[dim] = std::max(upper[dim], inputMI[dim]);
    }
  }

  ExpectedSG expected(nDim);

  forEachMIInBox(upper, [&](const LvlMI& mi) {
    if (!isInClosure(mi)) return;

    CTCoeffType coeff = 0;
    forEachMIInBox(LvlMI(nDim, LvlType{1}), [&](const LvlMI& z) {
      if (isInClosure(mi + z)) {
        coeff += z.sumOfElems() % 2 == 0 ? 1 : -1;
      }
    });

    if (coeff != 0) {
      expected.addTensorGrid(ExpectedTGData{mi, coeff, expectedTG(mi, genInstr)});
    }
  });

  return expected;
}

/// The tensor grids of @p expected: itself (an ExpectedSG) or the domain tensor grids of a grid.
const ExpectedSG& tensorGridsOf(const ExpectedSG& expected) { return expected; }
SparseGridBase::TensorGridRange tensorGridsOf(const SparseGridBase& expected) {
  return expected.domainTensorGrids();
}

/**
 * Checks that @p result contains exactly the tensor grids of @p expected (an ExpectedSG or another
 * sparse grid; in any order). Every mismatching tensor grid is reported separately before the
 * overall comparison of two sparse grids.
 */
template <typename Expected>
void checkSG(const SparseGridBase& result, const Expected& expected) {
  BOOST_CHECK_EQUAL(result.nDim(), expected.nDim());
  BOOST_CHECK_EQUAL(result.nTG(), expected.nTG());

  for (const auto& expectedTGData : tensorGridsOf(expected)) {
    BOOST_TEST_CONTEXT("Tensor grid " << toString(expectedTGData.mi)) {
      const auto iter = result.getDomainTensorGrid(expectedTGData.mi);

      if (iter == result.domainTensorGrids().end()) {
        BOOST_ERROR("Tensor grid is missing");
      } else {
        BOOST_CHECK_EQUAL(iter->coefficient, expectedTGData.coefficient);
        BOOST_CHECK(sameTG(iter->tensorGrid, expectedTGData.tensorGrid));
      }
    }
  }

  if constexpr (std::is_base_of_v<SparseGridBase, Expected>) {
    BOOST_CHECK(result == expected);
  }
}

/// Checks the cached meta values of @p sg against values computed from its tensor grids.
void checkMetaValues(const SparseGridBase& sg) {
  size_t maxTGGPCnt = 0;
  size_t maxTGSumOverGPCntsPerDim = 0;

  for (const auto& tg : sg.domainTensorGrids()) {
    maxTGGPCnt = std::max(maxTGGPCnt, tg.tensorGrid.getGPCntPerDim().productofElems<size_t>());
    maxTGSumOverGPCntsPerDim =
        std::max(maxTGSumOverGPCntsPerDim, tg.tensorGrid.getGPCntPerDim().sumOfElems<size_t>());
  }

  BOOST_CHECK_EQUAL(sg.getMaxTGGPCnt(), maxTGGPCnt);
  BOOST_CHECK_EQUAL(sg.getMaxTGSumOverGPCntsPerDim(), maxTGSumOverGPCntsPerDim);
}

/// Sum of all combination coefficients of @p sg.
CTCoeffType sumOfCoeffs(const SparseGridBase& sg) {
  CTCoeffType sum = 0;

  for (const auto& tg : sg.domainTensorGrids()) {
    sum += tg.coefficient;
  }

  return sum;
}

/// Assigns random node families and growth functions per dimension and a random boundary
/// level offset in {0, 1, 2}.
void setRandomSettings(SGGenInstr& genInstr) {
  NodeFamily* const nodeFamilies[] = {equidistantNodes, clenshawCurtisNodes,
                                      firstTypeChebyshevNodes};
  const Lvl2GPCntFunc lvl2GPCntFuncs[] = {linearLvl2GPCntFunction, doublingLvl2GPCntFunction};

  for (size_t dim = 0; dim < genInstr.nDim(); dim++) {
    genInstr.setNodeFamilyForDim(nodeFamilies[randGen.getUniformIndexRN(3)], dim);
    genInstr.setLvl2GPCntFuncForDim(lvl2GPCntFuncs[randGen.getUniformIndexRN(2)], dim);
  }

  genInstr.setBoundaryLevelOffset(static_cast<LvlType>(randGen.getUniformIndexRN(3)));
}

/// Copies domain, node families, growth functions and boundary level offset.
void copySettings(const SGGenInstr& from, SGGenInstr& to) {
  to.setDomain(from.getDomain());
  to.setNodeFamilies(from.getNodeFamilies());
  to.setLvl2GPCntFuncs(from.getLvl2GPCntFuncs());
  to.setBoundaryLevelOffset(from.getBoundaryLevelOffset());
}

/// Checks that @p result has the same settings as @p expected.
void checkSameSettings(const SGCoreAttributes& result, const SGCoreAttributes& expected) {
  BOOST_CHECK_EQUAL(result.nDim(), expected.nDim());
  BOOST_CHECK_EQUAL(result.getBoundaryLevelOffset(), expected.getBoundaryLevelOffset());
  BOOST_CHECK(result.getDomain() == expected.getDomain());
  BOOST_CHECK(result.getNodeFamilies() == expected.getNodeFamilies());
  BOOST_CHECK(result.getLvl2GPCntFuncs() == expected.getLvl2GPCntFuncs());
}

/// Random multi-index with components in [0, @p maxComp].
LvlMI randomMI(const size_t nDim, const LvlType maxComp) {
  LvlMI mi(nDim);

  for (size_t dim = 0; dim < nDim; dim++) {
    mi[dim] = static_cast<LvlType>(randGen.getUniformIndexRN(maxComp + 1));
  }

  return mi;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(SparseGrid_complete_construction)

BOOST_AUTO_TEST_CASE(Zero_Dims) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    const LvlType maxLvl = static_cast<LvlType>(randGen.getUniformIndexRN(10));

    const CompleteSGGenInstr genInstr(maxLvl, 0);
    const SparseGrid result(genInstr);

    checkSG(result, ExpectedSG(0));
    BOOST_CHECK_EQUAL(result.getMaxTGGPCnt(), size_t{0});
    BOOST_CHECK_EQUAL(result.getMaxTGSumOverGPCntsPerDim(), size_t{0});
  }
}

BOOST_AUTO_TEST_CASE(Random_1D) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    const LvlType maxLvl = static_cast<LvlType>(randGen.getUniformIndexRN(10000));

    CompleteSGGenInstr genInstr(maxLvl, 1);
    genInstr.setNodeFamily(equidistantNodes);
    genInstr.setLvl2GPCntFunc(linearLvl2GPCntFunction);
    genInstr.setBoundaryLevelOffset(0);

    // A single full grid of level maxLvl: maxLvl + 1 inner nodes and the boundary
    ExpectedSG expected(1);
    expected.addTensorGrid(
        ExpectedTGData{{maxLvl}, 1, makeTG({expectedNodes(equidistantNodes, maxLvl + 1, true)})});

    const SparseGrid result(genInstr);

    checkSG(result, expected);
    const size_t nNodes = static_cast<size_t>(maxLvl) + 3;
    BOOST_CHECK_EQUAL(result.getMaxTGGPCnt(), nNodes);
    BOOST_CHECK_EQUAL(result.getMaxTGSumOverGPCntsPerDim(), nNodes);
  }
}

BOOST_AUTO_TEST_CASE(Complex_2D) {
  CompleteSGGenInstr genInstr(2, 2);
  genInstr.setNodeFamilies({equidistantNodes, clenshawCurtisNodes});
  genInstr.setLvl2GPCntFuncs({doublingLvl2GPCntFunction, linearLvl2GPCntFunction});
  genInstr.setBoundaryLevelOffset(1);

  // Dimension 0: 2^(l+1) - 1 equidistant inner nodes, dimension 1: l + 1 Clenshaw-Curtis inner
  // nodes. Boundary nodes for every level >= 1. The tensor grid (0, 0) has coefficient 0.
  const NodeFamily* const eq = equidistantNodes;
  const NodeFamily* const cc = clenshawCurtisNodes;

  ExpectedSG expected(2);
  expected.addTensorGrid(ExpectedTGData{
      {2, 0}, 1, makeTG({expectedNodes(eq, 7, true), expectedNodes(cc, 1, false)})});  // 9 x 1
  expected.addTensorGrid(ExpectedTGData{
      {1, 1}, 1, makeTG({expectedNodes(eq, 3, true), expectedNodes(cc, 2, true)})});  // 5 x 4
  expected.addTensorGrid(ExpectedTGData{
      {0, 2}, 1, makeTG({expectedNodes(eq, 1, false), expectedNodes(cc, 3, true)})});  // 1 x 5
  expected.addTensorGrid(ExpectedTGData{
      {1, 0}, -1, makeTG({expectedNodes(eq, 3, true), expectedNodes(cc, 1, false)})});  // 5 x 1
  expected.addTensorGrid(ExpectedTGData{
      {0, 1}, -1, makeTG({expectedNodes(eq, 1, false), expectedNodes(cc, 2, true)})});  // 1 x 4

  const SparseGrid result(genInstr);

  checkSG(result, expected);
  // The two maxima stem from different tensor grids: (1, 1) and (2, 0)
  BOOST_CHECK_EQUAL(result.getMaxTGGPCnt(), size_t{20});
  BOOST_CHECK_EQUAL(result.getMaxTGSumOverGPCntsPerDim(), size_t{10});
}

BOOST_AUTO_TEST_CASE(Level0_3D) {
  CompleteSGGenInstr genInstr(0, 3);
  genInstr.setNodeFamily(equidistantNodes);
  genInstr.setLvl2GPCntFunc(linearLvl2GPCntFunction);
  genInstr.setBoundaryLevelOffset(1);

  // A single tensor grid consisting of the midpoint of the unit cube
  ExpectedSG expected(3);
  expected.addTensorGrid(ExpectedTGData{{0, 0, 0}, 1, ExpectedTG(3, sgpp::base::DataVector{0.5})});

  checkSG(SparseGrid(genInstr), expected);
}

BOOST_AUTO_TEST_CASE(Mixed_Settings_3D) {
  const LvlType maxLvl = 2;

  CompleteSGGenInstr genInstr(maxLvl, 3);
  genInstr.setNodeFamilies({equidistantNodes, clenshawCurtisNodes, firstTypeChebyshevNodes});
  genInstr.setLvl2GPCntFuncs(
      {doublingLvl2GPCntFunction, linearLvl2GPCntFunction, doublingLvl2GPCntFunction});
  genInstr.setBoundaryLevelOffset(1);

  const SparseGrid result(genInstr);

  // All 10 multi-indices with |l|_1 <= 2 have a non-zero coefficient in 3D
  BOOST_CHECK_EQUAL(result.nTG(), size_t{10});
  checkSG(result, genExpectedCompleteSG(genInstr, maxLvl));
}

BOOST_AUTO_TEST_CASE(Random_Settings) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    for (size_t run = 0; run < 20; run++) {
      const size_t nDim = 1 + randGen.getUniformIndexRN(4);
      const LvlType maxLvl = static_cast<LvlType>(randGen.getUniformIndexRN(5));

      CompleteSGGenInstr genInstr(maxLvl, nDim);
      setRandomSettings(genInstr);

      BOOST_TEST_CONTEXT("Run: " << run << ", nDim: " << nDim << ", maxLvl: " << maxLvl) {
        const SparseGrid result(genInstr);

        checkSG(result, genExpectedCompleteSG(genInstr, maxLvl));
        checkMetaValues(result);
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Omits_Zero_Coefficients) {
  const LvlType maxLvl = 4;

  CompleteSGGenInstr genInstr(maxLvl, 3);
  genInstr.setNodeFamily(equidistantNodes);
  genInstr.setLvl2GPCntFunc(linearLvl2GPCntFunction);

  const SparseGrid result(genInstr);

  // In 3D only the 6 + 10 + 15 multi-indices with 2 <= |l|_1 <= 4 have a non-zero coefficient
  BOOST_CHECK_EQUAL(result.nTG(), size_t{31});

  for (const auto& tg : result.domainTensorGrids()) {
    BOOST_TEST_CONTEXT("Tensor grid " << toString(tg.mi)) {
      BOOST_CHECK_NE(tg.coefficient, 0);
      BOOST_CHECK_GE(tg.mi.sumOfElems(), maxLvl - 2);
      BOOST_CHECK_LE(tg.mi.sumOfElems(), maxLvl);
    }
  }

  BOOST_CHECK(result.getDomainTensorGrid(LvlMI{0, 0, 0}) == result.domainTensorGrids().end());
  BOOST_CHECK(result.getDomainTensorGrid(LvlMI{1, 0, 0}) == result.domainTensorGrids().end());
  BOOST_CHECK(result.getDomainTensorGrid(LvlMI{0, 0, 5}) == result.domainTensorGrids().end());
  BOOST_CHECK(result.getDomainTensorGrid(LvlMI{1, 1, 0}) != result.domainTensorGrids().end());
  BOOST_CHECK(result.getDomainTensorGrid(LvlMI{0, 0, 4}) != result.domainTensorGrids().end());
}

BOOST_AUTO_TEST_CASE(Boundary_Level_Offset) {
  const LvlType maxLvl = 3;

  for (const LvlType boundaryLevelOffset : {0u, 1u, 2u, 1000u}) {
    BOOST_TEST_CONTEXT("Boundary level offset: " << boundaryLevelOffset) {
      CompleteSGGenInstr genInstr(maxLvl, 3);
      genInstr.setNodeFamilies({equidistantNodes, clenshawCurtisNodes, firstTypeChebyshevNodes});
      genInstr.setLvl2GPCntFuncs(
          {linearLvl2GPCntFunction, doublingLvl2GPCntFunction, linearLvl2GPCntFunction});
      genInstr.setBoundaryLevelOffset(boundaryLevelOffset);

      const SparseGrid result(genInstr);

      checkSG(result, genExpectedCompleteSG(genInstr, maxLvl));

      // Dimension k contains the boundary nodes 0 and 1 (as first and last node) iff
      // l_k >= boundary level offset
      for (const auto& tg : result.domainTensorGrids()) {
        const GPMI& gpCntPerDim = tg.tensorGrid.getGPCntPerDim();
        const sgpp::base::DataVector& nodesPerDim = tg.tensorGrid.getNodesPerDim();
        size_t firstNodeIdx = 0;

        for (size_t dim = 0; dim < 3; dim++) {
          BOOST_TEST_CONTEXT("Tensor grid " << toString(tg.mi) << ", dimension " << dim) {
            const bool withBoundary = tg.mi[dim] >= boundaryLevelOffset;
            const GPCntType nInnerNodes = genInstr.getLvl2GPCntFuncForDim(dim)(tg.mi[dim]);
            const size_t lastNodeIdx = firstNodeIdx + gpCntPerDim[dim] - 1;

            BOOST_CHECK_EQUAL(gpCntPerDim[dim], withBoundary ? nInnerNodes + 2 : nInnerNodes);
            BOOST_CHECK_EQUAL(nodesPerDim[firstNodeIdx] == 0.0 && nodesPerDim[lastNodeIdx] == 1.0,
                              withBoundary);
          }

          firstNodeIdx += gpCntPerDim[dim];
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Nodes_Mapped_Onto_Domain) {
  // The domain nodes are the nodes of the unit domain mapped onto the domain with
  // tools::mapToDomain (bitwise); multi-indices and coefficients do not depend on the domain
  CompleteSGGenInstr unitGenInstr(3, 2);
  unitGenInstr.setNodeFamilies({clenshawCurtisNodes, equidistantNodes});
  unitGenInstr.setLvl2GPCntFuncs({doublingLvl2GPCntFunction, linearLvl2GPCntFunction});
  unitGenInstr.setBoundaryLevelOffset(1);

  CompleteSGGenInstr scaledGenInstr = unitGenInstr;
  const HyperCubeArea domain{{-2.0, 3.0}, {10.0, 10.5}};
  scaledGenInstr.setDomain(domain);

  const SparseGrid scaledSG(scaledGenInstr);
  const SparseGrid unitSG(unitGenInstr);

  BOOST_REQUIRE_EQUAL(scaledSG.nTG(), unitSG.nTG());
  for (size_t tg = 0; tg < unitSG.nTG(); tg++) {
    const TensorGridCTDataView unitTG = unitSG.getDomainTensorGrid(tg);
    const TensorGridCTDataView scaledTG = scaledSG.getDomainTensorGrid(tg);
    BOOST_CHECK(scaledTG.mi == unitTG.mi);
    BOOST_CHECK_EQUAL(scaledTG.coefficient, unitTG.coefficient);
    for (size_t dim = 0; dim < 2; dim++) {
      const double width = domain[dim].second - domain[dim].first;
      BOOST_REQUIRE_EQUAL(scaledTG.tensorGrid.nGPInDim(dim), unitTG.tensorGrid.nGPInDim(dim));
      for (GPCntType i = 0; i < unitTG.tensorGrid.nGPInDim(dim); i++) {
        const double expected =
            tools::mapToDomain(unitTG.tensorGrid.nodesInDim(dim)[i], domain[dim].first, width);
        BOOST_CHECK(std::bit_cast<uint64_t>(scaledTG.tensorGrid.nodesInDim(dim)[i]) ==
                    std::bit_cast<uint64_t>(expected));
      }
    }
  }
  BOOST_CHECK(scaledSG.getCoreAttributes().getDomain() == domain);
}

BOOST_AUTO_TEST_CASE(Coefficients_Sum_To_One) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    for (size_t run = 0; run < 20; run++) {
      const size_t nDim = 1 + randGen.getUniformIndexRN(6);
      const LvlType maxLvl = static_cast<LvlType>(randGen.getUniformIndexRN(7));

      BOOST_TEST_CONTEXT("Run: " << run << ", nDim: " << nDim << ", maxLvl: " << maxLvl) {
        CompleteSGGenInstr genInstr(maxLvl, nDim);
        genInstr.setNodeFamily(equidistantNodes);
        genInstr.setLvl2GPCntFunc(linearLvl2GPCntFunction);

        BOOST_CHECK_EQUAL(sumOfCoeffs(SparseGrid(genInstr)), 1);
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(SparseGrid_mivec_construction)

BOOST_AUTO_TEST_CASE(Downwards_Closed_2D) {
  const LvlMIVec mis{{0, 0}, {1, 0}, {2, 0}, {0, 1}, {1, 1}};

  MIVecSGGenInstr genInstr(mis);
  genInstr.setNodeFamilies({clenshawCurtisNodes, equidistantNodes});
  genInstr.setLvl2GPCntFuncs({doublingLvl2GPCntFunction, linearLvl2GPCntFunction});
  genInstr.setBoundaryLevelOffset(1);

  // Inclusion-exclusion yields c(2, 0) = c(1, 1) = 1, c(1, 0) = -1 and c(0, 0) = c(0, 1) = 0
  const NodeFamily* const cc = clenshawCurtisNodes;
  const NodeFamily* const eq = equidistantNodes;

  ExpectedSG expected(2);
  expected.addTensorGrid(
      ExpectedTGData{{2, 0}, 1, makeTG({expectedNodes(cc, 7, true), expectedNodes(eq, 1, false)})});
  expected.addTensorGrid(
      ExpectedTGData{{1, 1}, 1, makeTG({expectedNodes(cc, 3, true), expectedNodes(eq, 2, true)})});
  expected.addTensorGrid(ExpectedTGData{
      {1, 0}, -1, makeTG({expectedNodes(cc, 3, true), expectedNodes(eq, 1, false)})});

  const SparseGrid result(genInstr);

  checkSG(result, expected);
  checkMetaValues(result);
}

BOOST_AUTO_TEST_CASE(Non_Downwards_Closed_Input) {
  const LvlMIVec closedMIs{{0, 0}, {1, 0}, {2, 0}, {0, 1}, {1, 1}};
  const LvlMIVec paretoMaxima{{2, 0}, {1, 1}};
  const LvlMIVec partialMIs{{1, 1}, {0, 1}, {2, 0}};

  MIVecSGGenInstr closedGenInstr(closedMIs);
  closedGenInstr.setNodeFamilies({equidistantNodes, firstTypeChebyshevNodes});
  closedGenInstr.setBoundaryLevelOffset(1);

  MIVecSGGenInstr paretoGenInstr(paretoMaxima);
  copySettings(closedGenInstr, paretoGenInstr);
  MIVecSGGenInstr partialGenInstr(partialMIs);
  copySettings(closedGenInstr, partialGenInstr);

  // The input is completed to its downwards closure
  const SparseGrid expected(closedGenInstr);

  checkSG(SparseGrid(paretoGenInstr), expected);
  checkSG(SparseGrid(partialGenInstr), expected);
}

BOOST_AUTO_TEST_CASE(Single_MI_Gives_Full_Grid) {
  // The downwards closure of a single multi-index l is the box [0, l]; only l itself has a
  // non-zero coefficient
  const LvlMI mi{2, 0, 3};
  const LvlMIVec mis{mi};

  MIVecSGGenInstr genInstr(mis);
  genInstr.setNodeFamilies({clenshawCurtisNodes, equidistantNodes, firstTypeChebyshevNodes});
  genInstr.setLvl2GPCntFuncs(
      {linearLvl2GPCntFunction, doublingLvl2GPCntFunction, doublingLvl2GPCntFunction});
  genInstr.setBoundaryLevelOffset(1);

  ExpectedSG expected(3);
  expected.addTensorGrid(ExpectedTGData{mi, 1, expectedTG(mi, genInstr)});

  checkSG(SparseGrid(genInstr), expected);
}

BOOST_AUTO_TEST_CASE(Matches_Complete_SG) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    for (size_t run = 0; run < 20; run++) {
      const size_t nDim = 1 + randGen.getUniformIndexRN(4);
      const LvlType maxLvl = static_cast<LvlType>(randGen.getUniformIndexRN(5));

      BOOST_TEST_CONTEXT("Run: " << run << ", nDim: " << nDim << ", maxLvl: " << maxLvl) {
        CompleteSGGenInstr completeGenInstr(maxLvl, nDim);
        setRandomSettings(completeGenInstr);

        // The multi-indices with |l|_1 = maxLvl span the complete sparse grid
        std::vector<LvlMI> paretoMaxima;
        forEachMIInBox(LvlMI(nDim, maxLvl), [&](const LvlMI& mi) {
          if (mi.sumOfElems() == maxLvl) paretoMaxima.push_back(mi);
        });

        const LvlMIVec mis(paretoMaxima);
        MIVecSGGenInstr miVecGenInstr(mis);
        copySettings(completeGenInstr, miVecGenInstr);

        checkSG(SparseGrid(miVecGenInstr), SparseGrid(completeGenInstr));
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Random_Input) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    for (size_t run = 0; run < 20; run++) {
      const size_t nDim = 1 + randGen.getUniformIndexRN(4);
      const size_t nInputMIs = 1 + randGen.getUniformIndexRN(5);

      std::vector<LvlMI> inputMIs;
      for (size_t i = 0; i < nInputMIs; i++) {
        inputMIs.push_back(randomMI(nDim, 3));
      }

      BOOST_TEST_CONTEXT("Run: " << run << ", nDim: " << nDim << ", nInputMIs: " << nInputMIs) {
        const LvlMIVec mis(inputMIs);
        MIVecSGGenInstr genInstr(mis);
        setRandomSettings(genInstr);

        const SparseGrid result(genInstr);

        checkSG(result, genExpectedMIVecSG(inputMIs, genInstr));
        checkMetaValues(result);
        BOOST_CHECK_EQUAL(sumOfCoeffs(result), 1);
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(SparseGrid_gen_instr)

BOOST_AUTO_TEST_CASE(Consistent_With_Gen_Instr) {
  // The tensor grids are exactly the multi-indices and coefficients generated by the instruction
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    for (size_t run = 0; run < 20; run++) {
      const size_t nDim = 1 + randGen.getUniformIndexRN(4);

      std::vector<LvlMI> inputMIs;
      for (size_t i = 0; i < 3; i++) {
        inputMIs.push_back(randomMI(nDim, 3));
      }
      const LvlMIVec mis(inputMIs);

      CompleteSGGenInstr completeGenInstr(static_cast<LvlType>(randGen.getUniformIndexRN(5)), nDim);
      setRandomSettings(completeGenInstr);
      MIVecSGGenInstr miVecGenInstr(mis);
      setRandomSettings(miVecGenInstr);

      for (const SGGenInstr* const genInstr : {static_cast<const SGGenInstr*>(&completeGenInstr),
                                               static_cast<const SGGenInstr*>(&miVecGenInstr)}) {
        BOOST_TEST_CONTEXT("Run: " << run << ", nDim: " << nDim
                                   << (genInstr == &completeGenInstr ? ", complete" : ", MIVec")) {
          const SparseGrid result(*genInstr);
          // The generated multi-indices with a non-zero coefficient
          const CTCoeffMIClosure closure = genInstr->genCTCoeffMIClosure();
          LvlMIVec miVec(closure.nDim(), 0);
          std::vector<CTCoeffType> coeffs;
          for (size_t idx = 0; idx < closure.size(); idx++) {
            if (closure.getCoefficient(idx) == 0) continue;
            miVec.push_back(closure.getMI(idx));
            coeffs.push_back(closure.getCoefficient(idx));
          }

          BOOST_REQUIRE_EQUAL(result.nTG(), miVec.nMI());

          for (size_t miIdx = 0; miIdx < miVec.nMI(); miIdx++) {
            const LvlMI mi = miVec[miIdx];
            const auto iter = result.getDomainTensorGrid(mi);

            BOOST_TEST_CONTEXT("Tensor grid " << toString(mi)) {
              BOOST_REQUIRE(iter != result.domainTensorGrids().end());
              BOOST_CHECK_EQUAL(iter->coefficient, coeffs[miIdx]);
              BOOST_CHECK(sameTG(iter->tensorGrid, expectedTG(mi, *genInstr)));
            }
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Stores_Core_Attributes_Of_Complete_SG_Gen_Instr) {
  const LvlType maxLvl = 2;

  CompleteSGGenInstr genInstr(maxLvl, 3);
  genInstr.setNodeFamilies({equidistantNodes, clenshawCurtisNodes, firstTypeChebyshevNodes});
  genInstr.setLvl2GPCntFuncs(
      {linearLvl2GPCntFunction, doublingLvl2GPCntFunction, linearLvl2GPCntFunction});
  genInstr.setBoundaryLevelOffset(1);
  genInstr.setDomain(HyperCubeArea{{0.0, 1.0}, {-1.0, 1.0}, {2.0, 5.0}});

  const CompleteSGGenInstr originalGenInstr = genInstr;
  const SparseGrid sg(genInstr);
  const SGCoreAttributes& storedAttributes = sg.getCoreAttributes();

  BOOST_CHECK(&storedAttributes != &genInstr);
  checkSameSettings(storedAttributes, originalGenInstr);

  // Later changes of the original instruction affect neither the stored attributes nor the grid
  genInstr.setMaxLvl(4);
  genInstr.setNodeFamily(clenshawCurtisNodes);
  genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  genInstr.setBoundaryLevelOffset(0);
  genInstr.setDomain({-5.0, 5.0});

  checkSameSettings(storedAttributes, originalGenInstr);
  // The stored attributes and the instruction's multi-index recipe reproduce the grid
  CompleteSGGenInstr rebuiltGenInstr(maxLvl, 3);
  static_cast<SGCoreAttributes&>(rebuiltGenInstr) = storedAttributes;
  checkSG(SparseGrid(rebuiltGenInstr), SparseGrid(originalGenInstr));
  checkSG(sg, genExpectedCompleteSG(originalGenInstr, maxLvl));
}

BOOST_AUTO_TEST_CASE(Stores_Core_Attributes_Of_MIVec_SG_Gen_Instr) {
  const LvlMIVec mis{{3, 0}, {1, 2}};

  MIVecSGGenInstr genInstr(mis);
  genInstr.setNodeFamilies({clenshawCurtisNodes, firstTypeChebyshevNodes});
  genInstr.setLvl2GPCntFuncs({doublingLvl2GPCntFunction, linearLvl2GPCntFunction});
  genInstr.setBoundaryLevelOffset(2);

  const MIVecSGGenInstr originalGenInstr = genInstr;
  const SparseGrid sg(genInstr);
  const SGCoreAttributes& storedAttributes = sg.getCoreAttributes();

  BOOST_CHECK(&storedAttributes != &genInstr);
  checkSameSettings(storedAttributes, originalGenInstr);

  // Later changes of the original instruction affect neither the stored attributes nor the grid
  genInstr.setNodeFamily(equidistantNodes);
  genInstr.setLvl2GPCntFunc(linearLvl2GPCntFunction);
  genInstr.setBoundaryLevelOffset(0);

  checkSameSettings(storedAttributes, originalGenInstr);
  // The stored attributes and the instruction's multi-index recipe reproduce the grid
  MIVecSGGenInstr rebuiltGenInstr(mis);
  static_cast<SGCoreAttributes&>(rebuiltGenInstr) = storedAttributes;
  checkSG(SparseGrid(rebuiltGenInstr), SparseGrid(originalGenInstr));
  checkSG(sg, genExpectedMIVecSG({{3, 0}, {1, 2}}, originalGenInstr));
}

BOOST_AUTO_TEST_SUITE_END()
