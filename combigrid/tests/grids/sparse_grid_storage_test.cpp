// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sparse_grid_storage_test.cpp
 * @brief Boost.Test cases for the storage of the tensor grids shared by @c SparseGrid and
 * @c DeltasSparseGrid (@c SparseGridBase): the struct of arrays (levels, coefficients), the nodes
 * (@c misc::SGNodeHandler: per (dimension, level) a slot into a node line of a @c NodeStorage, on
 * the unit interval and on the domain; lines shared between dimensions, grids and grid types), the
 * views (@c TensorGridView, @c TensorGridCTDataView), the iterator, the cached maxima and the
 * equality.
 *
 * The expected node lists are generated from the node families (and mapped with
 * @c tools::mapToDomain), independently of the generation code of the grids, and compared
 * bitwise.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <numeric>
#include <ranges>
#include <set>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/grids/tensor_grid.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/miscellaneous/tensor_grid/tensor_grid_combination_technique_data.hpp>
#include <sgpp/combigrid/miscellaneous/tensor_grid/tensor_grid_combination_technique_data_view.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/first_type_chebyshev_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_storage/node_line.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/node_storage/node_storage_getter.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/deltas_sparse_grid_generation.hpp>
#include <span>
#include <string>
#include <utility>
#include <vector>

using namespace sgpp::combigrid;
using DataVector = sgpp::base::DataVector;

namespace {

bool bitwiseEqual(const double a, const double b) {
  return std::bit_cast<uint64_t>(a) == std::bit_cast<uint64_t>(b);
}

/// Expected nodes of (dimension @p dim, level @p lvl): the regular nodes (sparse grid) or the
/// delta nodes (deltas sparse grid) of the node family, on the unit interval or
/// mapped onto the domain with tools::mapToDomain (@p onDomain).
DataVector expectedNodes(const SGCoreAttributes& coreAttributes, const size_t dim,
                         const LvlType lvl, const bool deltaNodes, const bool onDomain) {
  const NodeFamily* const nodeFamily = coreAttributes.getNodeFamilyForDim(dim);
  const Lvl2GPCntFunc lvl2GPCntFunc = coreAttributes.getLvl2GPCntFuncForDim(dim);
  const LvlType offset = coreAttributes.getBoundaryLevelOffset();
  DataVector nodes =
      deltaNodes
          ? nodeFamily->genDeltaNodes(lvl2GPCntFunc(lvl), lvl > 0 ? lvl2GPCntFunc(lvl - 1) : 0,
                                      lvl == offset)
          : nodeFamily->genNodes(lvl2GPCntFunc(lvl) + (lvl >= offset ? 2 : 0), lvl >= offset);
  if (onDomain) {
    const auto [lower, upper] = coreAttributes.getDomainForDim(dim);
    for (double& node : nodes) node = tools::mapToDomain(node, lower, upper - lower);
  }
  return nodes;
}

/// Maximum level of dimension @p dim over the tensor grids of @p grid (0 if there are none).
LvlType maxLvlOfTGs(const SparseGridBase& grid, const size_t dim) {
  LvlType maxLvl = 0;
  for (const auto& tg : grid.domainTensorGrids()) maxLvl = std::max(maxLvl, tg.mi[dim]);
  return maxLvl;
}

/// Checks the nodes of @p grid: every (dimension, level up to the maximum level of the levels of
/// the grid) has the expected nodes, bitwise, in both coordinates; on [0, 1] the domain nodes are
/// the unit nodes (the same memory), on other intervals they are not.
template <typename Grid>
void checkNodes(const Grid& grid, const bool deltaNodes) {
  const SGCoreAttributes& coreAttributes = grid.getCoreAttributes();

  for (size_t dim = 0; dim < grid.nDim(); dim++) {
    BOOST_CHECK_EQUAL(grid.maxLvl(dim), maxLvlOfTGs(grid, dim));
    const bool unitInterval = coreAttributes.getDomainForDim(dim) == std::pair{0.0, 1.0};

    for (LvlType lvl = 0; lvl <= grid.maxLvl(dim); lvl++) {
      BOOST_TEST_CONTEXT("dim " << dim << " lvl " << lvl) {
        const std::span<const double> unit = grid.getUnitNodes(dim, lvl);
        const std::span<const double> domain = grid.getDomainNodes(dim, lvl);
        const DataVector expectedUnit = expectedNodes(coreAttributes, dim, lvl, deltaNodes, false);
        const DataVector expectedDomain = expectedNodes(coreAttributes, dim, lvl, deltaNodes, true);
        BOOST_REQUIRE_EQUAL(grid.nNodes(dim, lvl), expectedUnit.size());
        BOOST_REQUIRE_EQUAL(unit.size(), expectedUnit.size());
        BOOST_REQUIRE_EQUAL(domain.size(), expectedUnit.size());
        BOOST_CHECK(std::ranges::equal(unit, expectedUnit, bitwiseEqual));
        BOOST_CHECK(std::ranges::equal(domain, expectedDomain, bitwiseEqual));
        if (!unit.empty()) BOOST_CHECK_EQUAL(domain.data() == unit.data(), unitInterval);
      }
    }
  }
}

/// Checks the nodes of @p grid and that the tensor grids refer to them (no copies).
template <typename Grid>
void checkNodesAndViews(const Grid& grid, const bool deltaNodes) {
  checkNodes(grid, deltaNodes);

  // Each tensor grid refers to the nodes of its levels: the domain variant to the domain nodes,
  // the unit variant to the unit nodes; both have the same levels, coefficient and counts
  for (size_t idx = 0; idx < grid.nTG(); idx++) {
    const TensorGridCTDataView tg = grid.getDomainTensorGrid(idx);
    const TensorGridCTDataView unitTG = grid.getUnitTensorGrid(idx);
    BOOST_CHECK(unitTG.mi == tg.mi);
    BOOST_CHECK_EQUAL(unitTG.coefficient, tg.coefficient);
    for (size_t dim = 0; dim < grid.nDim(); dim++) {
      BOOST_CHECK_EQUAL(tg.tensorGrid.nodesInDim(dim).data(),
                        grid.getDomainNodes(dim, tg.mi[dim]).data());
      BOOST_CHECK_EQUAL(tg.tensorGrid.nGPInDim(dim), grid.nNodes(dim, tg.mi[dim]));
      BOOST_CHECK_EQUAL(unitTG.tensorGrid.nodesInDim(dim).data(),
                        grid.getUnitNodes(dim, tg.mi[dim]).data());
      BOOST_CHECK_EQUAL(unitTG.tensorGrid.nGPInDim(dim), tg.tensorGrid.nGPInDim(dim));
    }
  }
}

/// Start of the node line the unit nodes of (dimension @p dim, level @p lvl) of @p grid lie in.
const double* unitLineStart(const SparseGridBase& grid, const size_t dim, const LvlType lvl) {
  const misc::SGNodeHandler& nodes = grid.getSGNodeHandler();
  return nodes.lines()[nodes.unitLineIdx(dim, lvl)].nodes(true).data();
}

/// Checks that @p slot views the stored nodes of @p line: all of them if @p includeBoundary, else
/// the inner ones.
void checkSlotInLine(const std::span<const double> slot, const NodeLine& line,
                     const bool includeBoundary) {
  const std::span<const double> all = line.nodes(true);
  BOOST_CHECK_EQUAL(slot.data(), all.data() + (includeBoundary ? 0 : 1));
  BOOST_CHECK_EQUAL(slot.size(), all.size() - (includeBoundary ? 0 : 2));
}

/// Checks the slot layout of the nodes handler of @p grid (dimension-major, level 0 of dimension
/// k at firstSlotOfDim[k]) and that every slot views its unit / domain line with the boundary
/// choice of its level (regular nodes: level >= offset, delta nodes: level == offset).
void checkHandlerSlots(const SparseGridBase& grid, const bool deltaNodes) {
  const misc::SGNodeHandler& handler = grid.getSGNodeHandler();
  const SGCoreAttributes& attributes = grid.getCoreAttributes();
  const LvlType boundary = attributes.getBoundaryLevelOffset();
  BOOST_REQUIRE_EQUAL(handler.firstSlotOfDim().size(), grid.nDim());
  size_t slot = 0;

  for (size_t dim = 0; dim < grid.nDim(); dim++) {
    BOOST_CHECK_EQUAL(handler.firstSlotOfDim()[dim], slot);
    const bool unitDomain = attributes.getDomainForDim(dim) == std::pair{0.0, 1.0};
    for (LvlType lvl = 0; lvl <= handler.maxLvl(dim); lvl++, slot++) {
      BOOST_TEST_CONTEXT("dim " << dim << " lvl " << lvl) {
        BOOST_CHECK_EQUAL(handler.slotIdx(dim, lvl), slot);
        const bool includeBoundary = deltaNodes ? (lvl == boundary) : (lvl >= boundary);
        const NodeLine& unitLine = handler.lines()[handler.unitLineIdx(dim, lvl)];
        const NodeLine& domainLine = handler.lines()[handler.domainLineIdx(dim, lvl)];
        checkSlotInLine(handler.unitSlots()[slot], unitLine, includeBoundary);
        checkSlotInLine(handler.domainSlots()[slot], domainLine, includeBoundary);
        BOOST_CHECK(unitLine.key().isUnitLine());
        BOOST_CHECK(domainLine.key().interval == attributes.getDomainForDim(dim));
        // On [0, 1] the domain slot is the unit slot (the same line)
        BOOST_CHECK_EQUAL(handler.unitLineIdx(dim, lvl) == handler.domainLineIdx(dim, lvl),
                          unitDomain);
        BOOST_CHECK_EQUAL(handler.unitNodes(dim, lvl).data(), handler.unitSlots()[slot].data());
        BOOST_CHECK_EQUAL(handler.domainNodes(dim, lvl).data(), handler.domainSlots()[slot].data());
        BOOST_CHECK_EQUAL(handler.nNodes(dim, lvl), handler.unitSlots()[slot].size());
      }
    }
  }

  BOOST_CHECK_EQUAL(handler.nSlots(), slot);
  BOOST_CHECK_EQUAL(handler.unitSlots().size(), slot);
  BOOST_CHECK_EQUAL(handler.domainSlots().size(), slot);
}

/// Generation instruction with per-dimension nodes (equi / cc / cheb1 by the letters of
/// @p families: 'e', 'c', 'h'), domain and boundary level offset.
CompleteSGGenInstr makeGenInstr(const LvlType maxLvl, const std::string& families,
                                const HyperCubeArea& domain, const LvlType boundary) {
  CompleteSGGenInstr genInstr(maxLvl, families.size());
  for (size_t dim = 0; dim < families.size(); dim++) {
    genInstr.setNodeFamilyForDim(families[dim] == 'e'   ? getEquidistantNodes()
                                 : families[dim] == 'c' ? getClenshawCurtisNodes()
                                                        : getFirstTypeChebyshevNodes(),
                                 dim);
  }
  genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  genInstr.setDomain(domain);
  genInstr.setBoundaryLevelOffset(boundary);
  return genInstr;
}

/// Checks the order contract of @c SparseGridBase: tensor grids with at least total / 4096 points
/// first, by decreasing size, then the others in sum-lex order; ties in sum-lex order.
void checkOrderContract(const SparseGridBase& grid) {
  std::vector<size_t> nGP, sums;
  for (const TensorGridCTDataView tg : grid.domainTensorGrids()) {
    nGP.push_back(tg.tensorGrid.nGP());
    sums.push_back(std::accumulate(tg.mi.begin(), tg.mi.end(), size_t{0}));
  }
  const size_t floorPts = std::accumulate(nGP.begin(), nGP.end(), size_t{0}) /
                          constants::sparse_grid_storage::SMALL_TG_POINT_SHARE_DIVISOR;
  for (size_t idx = 1; idx < grid.nTG(); idx++) {
    const size_t keyPrev = nGP[idx - 1] >= floorPts ? nGP[idx - 1] : 0;
    const size_t key = nGP[idx] >= floorPts ? nGP[idx] : 0;
    const LvlMIView prev = grid.getTensorGridMIs()[idx - 1], cur = grid.getTensorGridMIs()[idx];
    BOOST_CHECK(keyPrev > key ||
                (keyPrev == key &&
                 (sums[idx - 1] < sums[idx] || (sums[idx - 1] == sums[idx] &&
                                                std::ranges::lexicographical_compare(prev, cur)))));
  }
}

}  // namespace

BOOST_AUTO_TEST_SUITE(sparse_grid_storage)

BOOST_AUTO_TEST_CASE(Nodes_Of_Sparse_Grids) {
  const HyperCubeArea shifted{{-1.0, 2.0}, {0.5, 0.75}, {-1.0, 2.0}};
  for (const LvlType boundary : {0u, 1u, 2u}) {
    for (const std::string families : {"eee", "ccc", "hhh", "ceh", "cec"}) {
      for (const bool unit : {true, false}) {
        BOOST_TEST_CONTEXT(families << " b" << boundary << " unit " << unit) {
          const CompleteSGGenInstr genInstr =
              makeGenInstr(4, families, unit ? HyperCubeArea(3, {0.0, 1.0}) : shifted, boundary);
          checkNodesAndViews(SparseGrid(genInstr), false);
          if (families.find('h') == std::string::npos) {
            checkNodesAndViews(DeltasSparseGrid(genInstr), true);
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(One_Dimension_And_Empty_Multi_Index_Set) {
  for (const LvlType boundary : {0u, 1u, 2u}) {
    BOOST_TEST_CONTEXT("b" << boundary) {
      const CompleteSGGenInstr genInstr = makeGenInstr(6, "c", {{-2.0, 3.0}}, boundary);
      checkNodesAndViews(SparseGrid(genInstr), false);
      checkNodesAndViews(DeltasSparseGrid(genInstr), true);

      // No tensor grids: the nodes of level 0 of every dimension
      const LvlMIVec empty(2, 0);
      MIVecSGGenInstr emptyInstr(empty);
      emptyInstr.setNodeFamily(getEquidistantNodes());
      emptyInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
      emptyInstr.setBoundaryLevelOffset(boundary);
      const SparseGrid sg(emptyInstr);
      BOOST_CHECK_EQUAL(sg.nTG(), 0u);
      for (size_t dim = 0; dim < 2; dim++) {
        BOOST_CHECK_EQUAL(sg.maxLvl(dim), 0u);
        BOOST_CHECK_EQUAL(sg.nNodes(dim, 0),
                          doublingLvl2GPCntFunction(0) + (boundary == 0 ? 2 : 0));
      }
      checkNodes(sg, false);
    }
  }
}

BOOST_AUTO_TEST_CASE(Each_Distinct_List_Stored_Once) {
  // Dimensions 0 and 2 have the same nodes and domain interval: the same lines; dimension 1
  // another family, dimension 3 the same family as 0 but another interval (the same unit lines,
  // domain lines of its own). On [0, 1] the domain lines are the unit lines.
  const HyperCubeArea domain{{0.0, 1.0}, {0.0, 1.0}, {0.0, 1.0}, {-1.0, 1.0}};
  const CompleteSGGenInstr genInstr = makeGenInstr(5, "cecc", domain, 1);
  const SparseGrid sg(genInstr);
  const DeltasSparseGrid dsg(genInstr);
  for (const SparseGridBase* grid :
       {static_cast<const SparseGridBase*>(&sg), static_cast<const SparseGridBase*>(&dsg)}) {
    // 6 levels: unit lines of cc and equi, domain lines of cc on [-1, 1]
    BOOST_CHECK_EQUAL(grid->getSGNodeHandler().lines().size(), 3u * 6u);
    for (LvlType lvl = 0; lvl <= 5; lvl++) {
      BOOST_CHECK_EQUAL(grid->getDomainNodes(0, lvl).data(), grid->getDomainNodes(2, lvl).data());
      BOOST_CHECK_EQUAL(grid->getUnitNodes(0, lvl).data(), grid->getUnitNodes(3, lvl).data());
      BOOST_CHECK(grid->getDomainNodes(0, lvl).data() != grid->getDomainNodes(3, lvl).data());
      BOOST_CHECK(grid->getUnitNodes(0, lvl).data() != grid->getUnitNodes(1, lvl).data());
    }
  }
  checkNodes(sg, false);
  checkNodes(dsg, true);
}

BOOST_AUTO_TEST_CASE(Dimensions_Have_Their_Own_Maximum_Levels) {
  // One node family: dimensions share the lines of their common levels, each has its own levels
  const LvlMIVec mis{{1, 0, 0}, {0, 4, 0}, {0, 0, 3}};
  MIVecSGGenInstr genInstr(mis);
  genInstr.setNodeFamily(getClenshawCurtisNodes());
  genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  genInstr.setDomain({{0.0, 1.0}, {-1.0, 1.0}, {0.0, 1.0}});
  genInstr.setBoundaryLevelOffset(1);
  const SparseGrid sg(genInstr);
  const DeltasSparseGrid dsg(genInstr);
  for (const SparseGridBase* grid :
       {static_cast<const SparseGridBase*>(&sg), static_cast<const SparseGridBase*>(&dsg)}) {
    BOOST_CHECK_EQUAL(grid->maxLvl(0), 1u);
    BOOST_CHECK_EQUAL(grid->maxLvl(1), 4u);
    BOOST_CHECK_EQUAL(grid->maxLvl(2), 3u);
    BOOST_CHECK_EQUAL(grid->getSGNodeHandler().nSlots(), 2u + 5u + 4u);
    // 5 unit lines (levels 0-4), 5 domain lines of dimension 1
    BOOST_CHECK_EQUAL(grid->getSGNodeHandler().lines().size(), 5u + 5u);
    for (LvlType lvl = 0; lvl <= 3; lvl++) {
      BOOST_CHECK_EQUAL(grid->getUnitNodes(1, lvl).data(), grid->getUnitNodes(2, lvl).data());
    }
  }
  checkNodesAndViews(sg, false);
  checkNodesAndViews(dsg, true);
}

BOOST_AUTO_TEST_CASE(Grids_Share_Node_Lines) {
  NodeStorage storage;
  const HyperCubeArea unit(2, {0.0, 1.0});
  const SparseGrid sg0(makeGenInstr(4, "cc", unit, 0), storage);
  const SparseGrid sg2(makeGenInstr(4, "cc", unit, 2), storage);
  const DeltasSparseGrid dsg(makeGenInstr(4, "cc", unit, 0), storage);

  // Different boundary level offsets: the same lines, the boundary nodes in or out of the view
  for (LvlType lvl = 0; lvl <= 4; lvl++) {
    BOOST_CHECK_EQUAL(unitLineStart(sg0, 0, lvl), unitLineStart(sg2, 0, lvl));
    BOOST_CHECK_EQUAL(sg0.getUnitNodes(0, lvl).data() + (lvl < 2 ? 1 : 0),
                      sg2.getUnitNodes(0, lvl).data());
  }
  // A sparse grid and a deltas sparse grid of one family: the line of level 0 (its delta nodes
  // are its regular nodes); the delta lines of the other levels are lines of their own
  BOOST_CHECK_EQUAL(sg0.getUnitNodes(0, 0).data(), dsg.getUnitNodes(0, 0).data());
  for (LvlType lvl = 1; lvl <= 4; lvl++) {
    BOOST_CHECK(unitLineStart(sg0, 0, lvl) != unitLineStart(dsg, 0, lvl));
  }
  // 5 regular lines + 4 delta lines (level 0 shared)
  BOOST_CHECK_EQUAL(storage.nLines(), 9u);
  BOOST_CHECK_EQUAL(&sg0.getNodeStorage(), &storage);
}

BOOST_AUTO_TEST_CASE(Custom_Storage_And_Clear) {
  // A grid on a custom storage takes all its lines from it (the global storage is not used), and
  // its nodes stay valid after the storage was cleared
  const HyperCubeArea domain{{-0.25, 1.5}, {0.0, 1.0}};
  const CompleteSGGenInstr genInstr = makeGenInstr(5, "ec", domain, 1);
  const size_t nGlobalLines = getGlobalNodeStorage().nLines();
  NodeStorage storage;
  {
    const SparseGrid sg(genInstr, storage);
    const DeltasSparseGrid dsg(genInstr, storage);
    BOOST_CHECK_EQUAL(&sg.getNodeStorage(), &storage);
    BOOST_CHECK_EQUAL(&dsg.getNodeStorage(), &storage);
    BOOST_CHECK_EQUAL(getGlobalNodeStorage().nLines(), nGlobalLines);
    BOOST_CHECK(storage.nLines() > 0);

    storage.clear();
    BOOST_CHECK_EQUAL(storage.nRetainedLines(), 0u);
    // The lines in use stay valid (and findable): the distinct lines of both grids (level 0 is
    // shared, on the unit interval and on the shifted one)
    std::set<const double*> distinct;
    for (const SparseGridBase* grid :
         {static_cast<const SparseGridBase*>(&sg), static_cast<const SparseGridBase*>(&dsg)}) {
      for (const NodeLine& line : grid->getSGNodeHandler().lines())
        distinct.insert(line.nodes(true).data());
    }
    BOOST_CHECK_EQUAL(distinct.size(), sg.getSGNodeHandler().lines().size() +
                                           dsg.getSGNodeHandler().lines().size() - 3);
    BOOST_CHECK_EQUAL(storage.nLines(), distinct.size());
    checkNodesAndViews(sg, false);
    checkNodesAndViews(dsg, true);
  }
  // Without users, only the retained lines are left (none after the clear)
  BOOST_CHECK_EQUAL(storage.nLines(), 0u);

  // The default: the global storage
  const SparseGrid sg(genInstr);
  BOOST_CHECK_EQUAL(&sg.getNodeStorage(), &getGlobalNodeStorage());
}

BOOST_AUTO_TEST_CASE(Struct_Of_Arrays_And_Views) {
  const HyperCubeArea domain{{-1.0, 2.0}, {0.5, 0.75}, {3.0, 4.0}};
  const CompleteSGGenInstr genInstr = makeGenInstr(4, "cec", domain, 1);
  const SparseGrid sg(genInstr);
  const CTCoeffMIClosure closure = genInstr.genCTCoeffMIClosure();

  // The levels and non-zero coefficients are those of the generation, in the grid's order
  std::set<std::pair<std::vector<LvlType>, CTCoeffType>> generated, stored;
  for (size_t idx = 0; idx < closure.size(); idx++) {
    if (closure.getCoefficient(idx) == 0) continue;
    generated.emplace(std::vector<LvlType>(closure.getMI(idx).begin(), closure.getMI(idx).end()),
                      closure.getCoefficient(idx));
  }
  BOOST_REQUIRE_EQUAL(sg.nTG(), generated.size());
  BOOST_REQUIRE_EQUAL(sg.getTensorGridMIs().size(), generated.size());
  for (size_t idx = 0; idx < sg.nTG(); idx++) {
    stored.emplace(
        std::vector<LvlType>(sg.getTensorGridMIs()[idx].begin(), sg.getTensorGridMIs()[idx].end()),
        sg.getCoefficients()[idx]);
  }
  BOOST_CHECK(stored == generated);
  checkOrderContract(sg);

  size_t maxGPCnt = 0, maxSum = 0;
  for (size_t idx = 0; idx < sg.nTG(); idx++) {
    const TensorGridCTDataView tg = sg.getDomainTensorGrid(idx);
    BOOST_CHECK(tg.mi == sg.getTensorGridMIs()[idx]);
    BOOST_CHECK_EQUAL(tg.coefficient, sg.getCoefficients()[idx]);

    // View accessors vs. an owning copy
    const TensorGridCTData copy = tg.toTensorGridCTData();
    BOOST_CHECK(copy.mi == tg.mi);
    BOOST_CHECK_EQUAL(copy.coefficient, tg.coefficient);
    BOOST_CHECK(copy.tensorGrid.getGPCntPerDim() == tg.tensorGrid.getGPCntPerDim());
    BOOST_CHECK(copy.tensorGrid.getNodesPerDim() == tg.tensorGrid.getNodesPerDim());
    BOOST_CHECK_EQUAL(copy.tensorGrid.nGP(), tg.tensorGrid.nGP());
    BOOST_CHECK_EQUAL(tg.tensorGrid.sumOfGPCntsPerDim(), copy.tensorGrid.getNodesPerDim().size());
    for (size_t gp = 0; gp < tg.tensorGrid.nGP(); gp += 7) {
      BOOST_CHECK(tg.tensorGrid.getGridPoint(gp) == copy.tensorGrid.getGridPoint(gp));
    }
    BOOST_CHECK(tg == tg);
    maxGPCnt = std::max(maxGPCnt, tg.tensorGrid.nGP());
    maxSum = std::max(maxSum, tg.tensorGrid.sumOfGPCntsPerDim());
  }
  BOOST_CHECK_EQUAL(sg.getMaxTGGPCnt(), maxGPCnt);
  BOOST_CHECK_EQUAL(sg.getMaxTGSumOverGPCntsPerDim(), maxSum);
}

BOOST_AUTO_TEST_CASE(Domain_And_Unit_Ranges) {
  const CompleteSGGenInstr genInstr = makeGenInstr(3, "ce", {{-1.0, 2.0}, {0.5, 0.75}}, 0);
  const DeltasSparseGrid dsg(genInstr);
  static_assert(std::random_access_iterator<SparseGridBase::const_iterator>);
  static_assert(std::ranges::random_access_range<SparseGridBase::TensorGridRange>);

  for (const bool onDomain : {true, false}) {
    BOOST_TEST_CONTEXT("on domain " << onDomain) {
      const SparseGridBase::TensorGridRange tgs =
          onDomain ? dsg.domainTensorGrids() : dsg.unitTensorGrids();
      const auto getByIdx = [&](const size_t i) {
        return onDomain ? dsg.getDomainTensorGrid(i) : dsg.getUnitTensorGrid(i);
      };
      const auto findByMI = [&](const LvlMI& mi) {
        return onDomain ? dsg.getDomainTensorGrid(mi) : dsg.getUnitTensorGrid(mi);
      };
      const auto nodesOf = [&](const size_t dim, const LvlType lvl) {
        return (onDomain ? dsg.getDomainNodes(dim, lvl) : dsg.getUnitNodes(dim, lvl)).data();
      };

      BOOST_CHECK_EQUAL(tgs.size(), dsg.nTG());
      BOOST_CHECK_EQUAL(static_cast<size_t>(std::distance(tgs.begin(), tgs.end())), dsg.nTG());
      size_t idx = 0;
      for (const auto& tg : tgs) {
        BOOST_CHECK(tg == getByIdx(idx));
        BOOST_CHECK(tgs[static_cast<std::ptrdiff_t>(idx)] == tg);
        BOOST_CHECK_EQUAL((tgs.begin() + static_cast<std::ptrdiff_t>(idx))->coefficient,
                          tg.coefficient);
        BOOST_CHECK_EQUAL(tg.tensorGrid.nodesInDim(0).data(), nodesOf(0, tg.mi[0]));
        idx++;
      }
      BOOST_CHECK_EQUAL(idx, dsg.nTG());

      // Lookup by level multi-index: an iterator into the same range
      const auto found = findByMI(LvlMI{2, 1});
      BOOST_REQUIRE(found != tgs.end());
      BOOST_CHECK(found->mi == LvlMI({2, 1}));
      BOOST_CHECK_EQUAL(found->tensorGrid.nodesInDim(1).data(), nodesOf(1, 1));
      BOOST_CHECK(findByMI(LvlMI{4, 0}) == tgs.end());

      // Algorithms of std::ranges on the proxies
      const auto maxIt = std::ranges::max_element(
          tgs, {}, [](const TensorGridCTDataView& tg) { return tg.tensorGrid.nGP(); });
      BOOST_CHECK_EQUAL(maxIt->tensorGrid.nGP(), dsg.getMaxTGGPCnt());
    }
  }

  // The unit variant of a tensor grid has the unit nodes of the domain variant
  const TensorGridCTDataView domainTG = dsg.getDomainTensorGrid(LvlMI{2, 1})[0];
  const TensorGridCTDataView unitTG = dsg.getUnitTensorGrid(LvlMI{2, 1})[0];
  for (size_t dim = 0; dim < 2; dim++) {
    const auto [lower, upper] = genInstr.getDomainForDim(dim);
    for (GPCntType i = 0; i < domainTG.tensorGrid.nGPInDim(dim); i++) {
      BOOST_CHECK(bitwiseEqual(
          domainTG.tensorGrid.nodesInDim(dim)[i],
          tools::mapToDomain(unitTG.tensorGrid.nodesInDim(dim)[i], lower, upper - lower)));
    }
  }
}

BOOST_AUTO_TEST_CASE(Equality) {
  const HyperCubeArea unit(2, {0.0, 1.0});
  const CompleteSGGenInstr genInstr = makeGenInstr(3, "ce", unit, 1);
  const SparseGrid sg(genInstr);
  BOOST_CHECK(sg == SparseGrid(genInstr));
  BOOST_CHECK(DeltasSparseGrid(genInstr) == DeltasSparseGrid(genInstr));

  // Another domain: other nodes
  const CompleteSGGenInstr shifted = makeGenInstr(3, "ce", {{0.0, 2.0}, {0.0, 1.0}}, 1);
  BOOST_CHECK(!(sg == SparseGrid(shifted)));

  // Another level: other tensor grids
  BOOST_CHECK(!(sg == SparseGrid(makeGenInstr(4, "ce", unit, 1))));

  // The same multi-indices in another order: equal (order-insensitive)
  const LvlMIVec miVec = genInstr.genCTCoeffMIClosure().levels();
  LvlMIVec reversed(2, 0);
  for (size_t i = miVec.size(); i-- > 0;) reversed.push_back(miVec[i]);
  MIVecSGGenInstr reversedInstr(reversed);
  reversedInstr.setNodeFamilies(genInstr.getNodeFamilies());
  reversedInstr.setLvl2GPCntFuncs(genInstr.getLvl2GPCntFuncs());
  reversedInstr.setBoundaryLevelOffset(1);
  BOOST_CHECK(sg == SparseGrid(reversedInstr));
}

BOOST_AUTO_TEST_CASE(Delta_Node_Counts) {
  // The node lists of a deltas sparse grid are the delta nodes of each level, incl. the boundary
  // nodes at the boundary level offset
  for (const LvlType boundary : {0u, 1u, 3u}) {
    const CompleteSGGenInstr genInstr =
        makeGenInstr(4, "e", HyperCubeArea(1, {0.0, 1.0}), boundary);
    const DeltasSparseGrid dsg(genInstr);
    size_t nNodes = 0;
    for (LvlType lvl = 0; lvl <= 4; lvl++) {
      BOOST_CHECK_EQUAL(dsg.nNodes(0, lvl),
                        tools::getDeltaNodeCnt(lvl, doublingLvl2GPCntFunction, lvl == boundary));
      nNodes += dsg.nNodes(0, lvl);
    }
    // Nested nodes: the delta nodes of all levels are the nodes of the finest level
    BOOST_CHECK_EQUAL(nNodes, doublingLvl2GPCntFunction(4) + (boundary <= 4 ? 2 : 0));
  }
}

BOOST_AUTO_TEST_CASE(Handler_Slots_And_Line_Indices) {
  // Slots per (dimension, level), dimension-major; every slot views the line its index names,
  // with the boundary choice of its level; d = 1 and an empty multi-index set included
  const HyperCubeArea shifted{{0.0, 1.0}, {-1.0, 2.0}, {0.5, 0.75}};
  for (const LvlType boundary : {0u, 1u, 2u}) {
    for (const bool unit : {true, false}) {
      BOOST_TEST_CONTEXT("b" << boundary << " unit " << unit) {
        const CompleteSGGenInstr genInstr =
            makeGenInstr(4, "cec", unit ? HyperCubeArea(3, {0.0, 1.0}) : shifted, boundary);
        checkHandlerSlots(SparseGrid(genInstr), false);
        checkHandlerSlots(DeltasSparseGrid(genInstr), true);
        const CompleteSGGenInstr genInstr1D = makeGenInstr(5, "e", {{-2.0, 3.0}}, boundary);
        checkHandlerSlots(SparseGrid(genInstr1D), false);
        checkHandlerSlots(DeltasSparseGrid(genInstr1D), true);
      }
    }
    const LvlMIVec empty(2, 0);
    MIVecSGGenInstr emptyInstr(empty);
    emptyInstr.setNodeFamily(getClenshawCurtisNodes());
    emptyInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
    emptyInstr.setBoundaryLevelOffset(boundary);
    checkHandlerSlots(SparseGrid(emptyInstr), false);
  }
}

BOOST_AUTO_TEST_SUITE_END()
