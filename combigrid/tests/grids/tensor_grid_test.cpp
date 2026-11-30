// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file tensor_grid_test.cpp
 * @brief Boost.Test cases for stand-alone @c TensorGrid objects copied from the tensor grids of a
 * sparse grid (@c TensorGridView::toTensorGrid, @c TensorGridCTDataView::toTensorGridCTData):
 * golden grid points (d = 1, boundary and inner-only dimensions, shifted domain and unit
 * interval), the agreement of every accessor and iterator with the view, the sharing of the node
 * lines (no node copy; the copy outlives the grid and its storage), and the construction from
 * node lines.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <cstddef>
#include <memory>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/grids/tensor_grid.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/iterators/tensor_grid_iterator.hpp>
#include <sgpp/combigrid/miscellaneous/tensor_grid/tensor_grid_combination_technique_data.hpp>
#include <sgpp/combigrid/miscellaneous/tensor_grid/tensor_grid_combination_technique_data_view.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/first_type_chebyshev_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_storage/node_line.hpp>
#include <sgpp/combigrid/node_storage/node_line_key.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/node_storage/node_storage_getter.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace sgpp::combigrid;
using DataVector = sgpp::base::DataVector;

namespace {

using Points = std::vector<std::vector<double>>;

/// Complete sparse grid instruction with equidistant nodes and the doubling growth.
CompleteSGGenInstr equiGenInstr(const LvlType maxLvl, const HyperCubeArea& domain,
                                const LvlType boundaryLevelOffset) {
  CompleteSGGenInstr genInstr(maxLvl, domain.size());
  genInstr.setDomain(domain);
  genInstr.setNodeFamily(getEquidistantNodes());
  genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  genInstr.setBoundaryLevelOffset(boundaryLevelOffset);
  return genInstr;
}

/// The grid points of @p tg in the order of its read-only iterator.
Points iteratedPoints(const TensorGrid& tg) {
  Points result;
  for (const misc::TensorGridIteratorElement& point : tg.gridPointsImmutable()) {
    result.emplace_back(point.gp.begin(), point.gp.end());
  }
  return result;
}

/// The grid points of @p tg in the order of its mutable iterator.
Points mutablyIteratedPoints(const TensorGrid& tg) {
  Points result;
  for (misc::TensorGridIteratorElement& point : tg.gridPointsMutable()) {
    result.emplace_back(point.gp.begin(), point.gp.end());
    point.gp[0] = -1e300;  // Must not leak into the next grid point
  }
  return result;
}

/// The grid points of @p tg by linear index.
Points indexedPoints(const TensorGridView tg) {
  Points result;
  for (size_t idx = 0; idx < tg.nGP(); idx++) {
    const DataVector gp = tg.getGridPoint(idx);
    result.emplace_back(gp.begin(), gp.end());
  }
  return result;
}

/// Checks the stand-alone copy of the tensor grid of level @p mi of @p sg (domain or unit
/// nodes) against the golden grid points @p expected (exact: the nodes are dyadic fractions).
void checkGolden(const SparseGridBase& sg, const LvlMI& mi, const bool onDomain,
                 const Points& expected) {
  const auto it = onDomain ? sg.getDomainTensorGrid(mi) : sg.getUnitTensorGrid(mi);
  BOOST_REQUIRE(it != (onDomain ? sg.domainTensorGrids().end() : sg.unitTensorGrids().end()));
  const TensorGrid tg = (*it).tensorGrid.toTensorGrid();

  BOOST_CHECK_EQUAL(tg.nGP(), expected.size());
  BOOST_CHECK(iteratedPoints(tg) == expected);
  BOOST_CHECK(mutablyIteratedPoints(tg) == expected);
  BOOST_CHECK(indexedPoints((*it).tensorGrid) == expected);
  for (size_t idx = 0; idx < expected.size(); idx++) {
    const DataVector gp = tg.getGridPoint(idx);
    BOOST_CHECK(std::vector<double>(gp.begin(), gp.end()) == expected[idx]);
  }
}

/// Checks that the stand-alone copies of all tensor grids of @p sg share the nodes of the views
/// (same addresses) and hold the lines the slots point into.
void checkCopiesShareLines(const SparseGridBase& sg) {
  for (const bool onDomain : {true, false}) {
    for (size_t tgIdx = 0; tgIdx < sg.nTG(); tgIdx++) {
      const TensorGridView view =
          (onDomain ? sg.getDomainTensorGrid(tgIdx) : sg.getUnitTensorGrid(tgIdx)).tensorGrid;
      const TensorGrid tg = view.toTensorGrid();
      BOOST_REQUIRE_EQUAL(tg.nDim(), view.nDim());
      BOOST_REQUIRE_EQUAL(tg.getLines().size(), view.nDim());
      for (size_t dim = 0; dim < view.nDim(); dim++) {
        BOOST_TEST_CONTEXT("Tensor grid " << tgIdx << ", dimension " << dim
                                          << (onDomain ? " (domain)" : " (unit)")) {
          BOOST_CHECK_EQUAL(tg.nGPInDim(dim), view.nGPInDim(dim));
          BOOST_CHECK_EQUAL(tg.nodesInDim(dim).data(), view.nodesInDim(dim).data());
          BOOST_CHECK_EQUAL(tg.nodesInDim(dim).size(), view.nodesInDim(dim).size());
          const NodeLine& line = tg.getLines()[dim];
          const std::span<const double> lineNodes = line.nodes(tg.includesBoundaryInDim(dim));
          BOOST_CHECK_EQUAL(lineNodes.data(), view.nodesInDim(dim).data());
          const bool unitInterval =
              sg.getCoreAttributes().getDomainForDim(dim) == std::pair<double, double>(0.0, 1.0);
          BOOST_CHECK_EQUAL(line.key().isUnitLine(), !onDomain || unitInterval);
        }
      }
    }
  }
}

/// Checks that the stand-alone copies of all tensor grids of @p sg (domain and unit nodes) agree
/// bitwise with the views in every accessor.
void checkCopiesMatchViews(const SparseGridBase& sg) {
  for (const bool onDomain : {true, false}) {
    for (size_t tgIdx = 0; tgIdx < sg.nTG(); tgIdx++) {
      const TensorGridCTDataView view =
          onDomain ? sg.getDomainTensorGrid(tgIdx) : sg.getUnitTensorGrid(tgIdx);
      const TensorGridCTData copy = view.toTensorGridCTData();
      const TensorGrid& tg = copy.tensorGrid;
      BOOST_TEST_CONTEXT("Tensor grid " << tgIdx << (onDomain ? " (domain)" : " (unit)")) {
        BOOST_CHECK(copy.mi == view.mi);
        BOOST_CHECK_EQUAL(copy.coefficient, view.coefficient);
        BOOST_CHECK_EQUAL(tg.nDim(), view.tensorGrid.nDim());
        BOOST_CHECK_EQUAL(tg.nGP(), view.tensorGrid.nGP());
        BOOST_CHECK(tg.getGPCntPerDim() == view.tensorGrid.getGPCntPerDim());
        const DataVector tgNodes = tg.getNodesPerDim();
        const DataVector viewNodes = view.tensorGrid.getNodesPerDim();
        BOOST_CHECK(static_cast<const std::vector<double>&>(tgNodes) ==
                    static_cast<const std::vector<double>&>(viewNodes));
        BOOST_CHECK(iteratedPoints(tg) == indexedPoints(view.tensorGrid));
        BOOST_CHECK(mutablyIteratedPoints(tg) == indexedPoints(view.tensorGrid));
        BOOST_CHECK(copy == view.toTensorGridCTData());
      }
    }
  }
}

}  // namespace

BOOST_AUTO_TEST_SUITE(TensorGrid_copied_from_a_view)

// d = 1, boundary nodes on every level, shifted domain [2, 4]: the only tensor grid is level 2
// (7 inner nodes i / 8 and the boundary, mapped to 2 + 2 x).
BOOST_AUTO_TEST_CASE(Golden_Points_1D) {
  const CompleteSGGenInstr genInstr = equiGenInstr(2, {{2.0, 4.0}}, 0);
  const SparseGrid sg(genInstr);
  BOOST_REQUIRE_EQUAL(sg.nTG(), 1u);

  checkGolden(sg, {2}, true, {{2.0}, {2.25}, {2.5}, {2.75}, {3.0}, {3.25}, {3.5}, {3.75}, {4.0}});
  checkGolden(sg, {2}, false,
              {{0.0}, {0.125}, {0.25}, {0.375}, {0.5}, {0.625}, {0.75}, {0.875}, {1.0}});
}

// d = 2, boundary nodes from level 1 on: level 0 is inner-only (0.5), level 1 has the boundary
// (0, 0.25, 0.5, 0.75, 1). Dimension 0 on the shifted domain [-1, 3], dimension 1 on [0, 1].
BOOST_AUTO_TEST_CASE(Golden_Points_2D_Boundary_And_Inner_Dimensions) {
  const CompleteSGGenInstr genInstr = equiGenInstr(1, {{-1.0, 3.0}, {0.0, 1.0}}, 1);
  const SparseGrid sg(genInstr);
  BOOST_REQUIRE_EQUAL(sg.nTG(), 3u);

  checkGolden(sg, {1, 0}, true, {{-1.0, 0.5}, {0.0, 0.5}, {1.0, 0.5}, {2.0, 0.5}, {3.0, 0.5}});
  checkGolden(sg, {0, 1}, true, {{1.0, 0.0}, {1.0, 0.25}, {1.0, 0.5}, {1.0, 0.75}, {1.0, 1.0}});
  checkGolden(sg, {0, 0}, true, {{1.0, 0.5}});
  checkGolden(sg, {1, 0}, false, {{0.0, 0.5}, {0.25, 0.5}, {0.5, 0.5}, {0.75, 0.5}, {1.0, 0.5}});
  checkGolden(sg, {0, 1}, false, {{0.5, 0.0}, {0.5, 0.25}, {0.5, 0.5}, {0.5, 0.75}, {0.5, 1.0}});
}

// d = 2, offset 2: level 1 is inner-only as well (0.25, 0.5, 0.75); first dimension fastest.
BOOST_AUTO_TEST_CASE(Golden_Points_2D_Inner_Only) {
  const CompleteSGGenInstr genInstr = equiGenInstr(2, {{0.0, 1.0}, {0.0, 2.0}}, 2);
  const SparseGrid sg(genInstr);

  checkGolden(sg, {1, 1}, true,
              {{0.25, 0.5},
               {0.5, 0.5},
               {0.75, 0.5},
               {0.25, 1.0},
               {0.5, 1.0},
               {0.75, 1.0},
               {0.25, 1.5},
               {0.5, 1.5},
               {0.75, 1.5}});
  checkGolden(sg, {1, 1}, false,
              {{0.25, 0.25},
               {0.5, 0.25},
               {0.75, 0.25},
               {0.25, 0.5},
               {0.5, 0.5},
               {0.75, 0.5},
               {0.25, 0.75},
               {0.5, 0.75},
               {0.75, 0.75}});
}

BOOST_AUTO_TEST_CASE(Copies_Match_Views) {
  const std::vector<NodeFamily*> families = {getEquidistantNodes(), getClenshawCurtisNodes(),
                                             getFirstTypeChebyshevNodes()};
  const std::vector<HyperCubeArea> domains = {{{0.0, 1.0}, {0.0, 1.0}, {0.0, 1.0}},
                                              {{-1.0, 2.0}, {0.5, 0.75}, {3.0, 4.0}}};
  for (NodeFamily* const family : families) {
    for (const HyperCubeArea& domain : domains) {
      for (const LvlType offset : {0, 1}) {
        CompleteSGGenInstr genInstr(3, domain.size());
        genInstr.setDomain(domain);
        genInstr.setNodeFamily(family);
        genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
        genInstr.setBoundaryLevelOffset(offset);
        BOOST_TEST_CONTEXT("Offset " << offset << ", domain lower " << domain[0].first) {
          checkCopiesMatchViews(SparseGrid(genInstr));
          if (family != getFirstTypeChebyshevNodes()) {  // Deltas grids need nested nodes
            checkCopiesMatchViews(DeltasSparseGrid(genInstr));
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Copy_Of_A_1D_Grid_Matches_The_View) {
  checkCopiesMatchViews(SparseGrid(equiGenInstr(3, {{-2.0, -1.0}}, 1)));
  checkCopiesMatchViews(DeltasSparseGrid(equiGenInstr(3, {{-2.0, -1.0}}, 1)));
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(TensorGrid_on_node_lines)

BOOST_AUTO_TEST_CASE(Copies_Share_The_Lines_Of_The_Grid) {
  for (const LvlType offset : {0, 1, 2}) {
    BOOST_TEST_CONTEXT("Offset " << offset) {
      const CompleteSGGenInstr shifted =
          equiGenInstr(3, {{-1.0, 3.0}, {0.0, 1.0}, {2.0, 2.5}}, offset);
      checkCopiesShareLines(SparseGrid(shifted));
      checkCopiesShareLines(DeltasSparseGrid(shifted));
      checkCopiesShareLines(SparseGrid(equiGenInstr(4, {{0.0, 1.0}}, offset)));
      checkCopiesShareLines(DeltasSparseGrid(equiGenInstr(4, {{0.0, 1.0}}, offset)));
    }
  }
}

// A copy holds its lines: it stays valid after the grid and even its (custom) storage are gone.
// The storage retains no line (keep threshold 0), so the lines live only through the copies.
BOOST_AUTO_TEST_CASE(Copy_Outlives_The_Grid_And_Its_Storage) {
  std::vector<TensorGridCTData> copies;
  std::vector<Points> expected;
  {
    auto storage = std::make_unique<NodeStorage>(0, 0);
    CompleteSGGenInstr genInstr(4, 2);
    genInstr.setDomain({{-1.0, 3.0}, {0.0, 1.0}});
    genInstr.setNodeFamily(getClenshawCurtisNodes());
    genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
    genInstr.setBoundaryLevelOffset(1);
    const auto sg = std::make_unique<SparseGrid>(genInstr, *storage);
    for (const bool onDomain : {true, false}) {
      for (size_t tgIdx = 0; tgIdx < sg->nTG(); tgIdx++) {
        const TensorGridCTDataView view =
            onDomain ? sg->getDomainTensorGrid(tgIdx) : sg->getUnitTensorGrid(tgIdx);
        copies.push_back(view.toTensorGridCTData());
        expected.push_back(indexedPoints(view.tensorGrid));
      }
    }
    BOOST_CHECK_EQUAL(storage->nRetainedLines(), 0u);
  }  // Grid, then storage destroyed

  for (size_t i = 0; i < copies.size(); i++) {
    BOOST_CHECK(iteratedPoints(copies[i].tensorGrid) == expected[i]);
  }
}

BOOST_AUTO_TEST_CASE(Construction_From_Lines) {
  NodeStorage storage;
  const std::vector<NodeLineKey> keys = {{getEquidistantNodes(), 3, 0, {0.0, 1.0}},
                                         {getClenshawCurtisNodes(), 1, 0, {-2.0, 2.0}},
                                         {getEquidistantNodes(), 3, 1, {0.0, 1.0}}};
  const std::vector<NodeLine> lines = storage.getLines(keys);
  const TensorGrid tg(lines, {true, false, false});

  BOOST_CHECK_EQUAL(tg.nDim(), 3u);
  BOOST_CHECK(tg.getGPCntPerDim() == GPMI({5, 1, 2}));
  BOOST_CHECK_EQUAL(tg.nGP(), 10u);
  BOOST_CHECK(tg.includesBoundaryInDim(0));
  BOOST_CHECK(!tg.includesBoundaryInDim(1));
  BOOST_CHECK(!tg.includesBoundaryInDim(2));
  for (size_t dim = 0; dim < 3; dim++) {
    BOOST_CHECK_EQUAL(tg.nodesInDim(dim).data(), lines[dim].nodes(dim == 0).data());
    BOOST_CHECK(tg.getLines()[dim].key() == keys[dim]);
  }
  // Equidistant regular line with 3 inner nodes; inner node of CC on [-2, 2]; delta nodes of 3
  // equidistant inner nodes over 1
  const DataVector nodes = tg.getNodesPerDim();
  BOOST_CHECK(static_cast<const std::vector<double>&>(nodes) ==
              std::vector<double>({0.0, 0.25, 0.5, 0.75, 1.0, 0.0, 0.25, 0.75}));
  BOOST_CHECK(tg.getGridPoint(9) == DataVector({1.0, 0.0, 0.75}));

  // Copies share the lines; equality compares the nodes
  const TensorGrid copy = tg;
  BOOST_CHECK_EQUAL(copy.nodesInDim(1).data(), tg.nodesInDim(1).data());
  BOOST_CHECK(copy == tg);
  BOOST_CHECK(!(TensorGrid(lines, {true, true, false}) == tg));
}

BOOST_AUTO_TEST_CASE(Empty_Tensor_Grids) {
  const TensorGrid empty;
  BOOST_CHECK_EQUAL(empty.nDim(), 0u);
  BOOST_CHECK_EQUAL(empty.nGP(), 0u);
  BOOST_CHECK_EQUAL(empty.getNodesPerDim().size(), 0u);
  BOOST_CHECK(empty.gridPointsImmutable().begin() == std::default_sentinel);
  BOOST_CHECK(TensorGrid(std::vector<NodeLine>{}, {}) == empty);

  // A dimension without nodes: the inner part of a line without inner nodes
  const TensorGrid noPoints(getGlobalNodeStorage().getLines(std::vector<NodeLineKey>{
                                {getEquidistantNodes(), 0}, {getEquidistantNodes(), 1}}),
                            {false, true});
  BOOST_CHECK(noPoints.getGPCntPerDim() == GPMI({0, 3}));
  BOOST_CHECK_EQUAL(noPoints.nGP(), 0u);
  BOOST_CHECK(noPoints.gridPointsMutable().begin() == std::default_sentinel);
}

BOOST_AUTO_TEST_CASE(Invalid_Arguments_Throw) {
  const std::vector<NodeLine> lines = getGlobalNodeStorage().getLines(
      std::vector<NodeLineKey>{{getEquidistantNodes(), 1}, {getEquidistantNodes(), 3}});
  BOOST_CHECK_THROW(TensorGrid(lines, {true}), std::invalid_argument);
  BOOST_CHECK_THROW(TensorGrid(lines, {true, true, true}), std::invalid_argument);
  BOOST_CHECK_THROW(TensorGrid({lines[0], NodeLine()}, {true, true}), std::invalid_argument);

  // A view constructed without the nodes of a grid cannot be copied
  const std::vector<std::span<const double>> slots = {lines[0].nodes(true)};
  const size_t firstSlotOfDim[] = {0};
  const LvlMI lvls = {0};
  BOOST_CHECK_THROW(TensorGridView(lvls, firstSlotOfDim, slots.data(), nullptr).toTensorGrid(),
                    std::logic_error);
}

BOOST_AUTO_TEST_SUITE_END()
