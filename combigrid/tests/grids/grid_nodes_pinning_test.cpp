// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file grid_nodes_pinning_test.cpp
 * @brief Boost.Test cases pinning the nodes of @c SparseGrid and @c DeltasSparseGrid and of the
 * operator data built from them, independently of how the grids store their nodes: only the
 * tensor-grid views, the operator data and the node families are used.
 *
 * - every tensor-grid view (domain and unit coordinates) has bitwise the nodes of its node family
 *   (regular nodes for a sparse grid, delta nodes for a deltas sparse grid), the domain nodes
 *   mapped with @c tools::mapToDomain;
 * - the weight rows of @c misc::NodeWeightTable are bitwise the weights of the quadrature rules;
 * - the regular nodes of @c misc::DSGGlobalInterpIndex are bitwise those of the node families;
 * - grids constructed concurrently from several threads equal grids constructed serially.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/growth_functions/doubling_growth.hpp>
#include <sgpp/combigrid/functions/growth_functions/growth_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/deltas_sparse_grid_global_interpolation_index.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_table.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_cache/node_line.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/first_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_tools.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/sparse_grid_node_generation.hpp>
#include <string>
#include <thread>
#include <vector>

#include "../operators/weight_test_tools.hpp"

using namespace sgpp::combigrid;
using DataVector = sgpp::base::DataVector;

namespace {

bool bitwiseEqual(const double a, const double b) {
  return std::bit_cast<uint64_t>(a) == std::bit_cast<uint64_t>(b);
}

/// Generation instruction with per-dimension nodes (equi / cc / cheb1 by the letters of
/// @p families: 'e', 'c', 'h'), domain and boundary level offset.
CompleteSGGenInstr makeGenInstr(const LvlType maxLvl, const std::string& families,
                                const HyperCubeArea& domain, const LvlType boundary) {
  CompleteSGGenInstr genInstr(maxLvl, families.size());
  for (size_t dim = 0; dim < families.size(); dim++) {
    genInstr.setNodeFamilyForDim(families[dim] == 'e'   ? NodeFamily(EquidistantNodes())
                                 : families[dim] == 'c' ? NodeFamily(ClenshawCurtisNodes())
                                                        : FirstTypeChebyshevNodes(),
                                 dim);
  }
  genInstr.setGrowthFunction(DoublingGrowth());
  genInstr.setDomain(domain);
  genInstr.setBoundaryLevelOffset(boundary);
  return genInstr;
}

/// Domain of @p nDim dimensions: the unit cube or a shifted box with unequal intervals.
HyperCubeArea makeDomain(const size_t nDim, const bool unit) {
  HyperCubeArea domain;
  for (size_t dim = 0; dim < nDim; dim++) {
    domain.push_back(unit ? std::pair<double, double>{0.0, 1.0}
                          : std::pair<double, double>{-1.0 + 0.5 * static_cast<double>(dim),
                                                      2.0 + static_cast<double>(dim)});
  }
  return domain;
}

/// Expected unit nodes of (dimension @p dim, level @p lvl): the regular nodes (sparse grid) or
/// the delta nodes (deltas sparse grid) of the node family.
DataVector expectedUnitNodes(const SGCoreAttributes& coreAttributes, const size_t dim,
                             const LvlType lvl, const bool deltaNodes) {
  const NodeFamily nodeFamily = coreAttributes.getNodeFamilyForDim(dim);
  const GrowthFunction& growthFunction = coreAttributes.getGrowthFunctionForDim(dim);
  const LvlType offset = coreAttributes.getBoundaryLevelOffset();
  const bool includeBoundary = deltaNodes ? lvl == offset : lvl >= offset;
  const DataVector generated =
      deltaNodes ? nodeFamily->genDeltaNodes(growthFunction->nInnerNodes(lvl),
                                             lvl > 0 ? growthFunction->nInnerNodes(lvl - 1) : 0)
                 : nodeFamily->genInnerNodes(growthFunction->nInnerNodes(lvl));
  if (!includeBoundary) return generated;

  DataVector nodes{0.0};
  for (const double node : generated) nodes.push_back(node);
  nodes.push_back(1.0);
  return nodes;
}

/// Checks that every tensor grid of @p grid has the expected nodes in both coordinates, bitwise.
template <typename Grid>
void checkViewNodes(const Grid& grid, const bool deltaNodes) {
  const SGCoreAttributes& coreAttributes = grid.getCoreAttributes();
  for (size_t idx = 0; idx < grid.nTG(); idx++) {
    const TensorGridCTDataView domainTG = grid.getDomainTensorGrid(idx);
    const TensorGridCTDataView unitTG = grid.getUnitTensorGrid(idx);
    for (size_t dim = 0; dim < grid.nDim(); dim++) {
      const DataVector expected =
          expectedUnitNodes(coreAttributes, dim, domainTG.mi[dim], deltaNodes);
      const auto [lower, upper] = coreAttributes.getDomainForDim(dim);
      BOOST_REQUIRE_EQUAL(domainTG.tensorGrid.nGPInDim(dim), expected.size());
      BOOST_REQUIRE_EQUAL(unitTG.tensorGrid.nGPInDim(dim), expected.size());
      bool equal = true;
      for (size_t i = 0; i < expected.size(); i++) {
        equal = equal && bitwiseEqual(unitTG.tensorGrid.nodesInDim(dim)[i], expected[i]) &&
                bitwiseEqual(domainTG.tensorGrid.nodesInDim(dim)[i],
                             tools::mapToDomain(expected[i], lower, upper - lower));
      }
      BOOST_CHECK_MESSAGE(equal, "tensor grid " << idx << " dim " << dim);
    }
  }
}

/// Maximum level of dimension @p dim over the tensor grids of @p grid.
LvlType maxLvlOfDim(const SparseGridBase& grid, const size_t dim) {
  LvlType result = 0;
  for (const auto& tg : grid.domainTensorGrids()) result = std::max(result, tg.mi[dim]);
  return result;
}

/// Flattened bit patterns of all nodes of all tensor grids of @p grid (domain and unit), in
/// tensor-grid order.
std::vector<uint64_t> nodeBits(const SparseGridBase& grid) {
  std::vector<uint64_t> result;
  for (const bool onDomain : {true, false}) {
    for (const auto& tg : onDomain ? grid.domainTensorGrids() : grid.unitTensorGrids()) {
      for (size_t dim = 0; dim < grid.nDim(); dim++) {
        result.push_back(tg.tensorGrid.nGPInDim(dim));
        for (GPCntType i = 0; i < tg.tensorGrid.nGPInDim(dim); i++) {
          result.push_back(std::bit_cast<uint64_t>(tg.tensorGrid.nodesInDim(dim)[i]));
        }
      }
    }
  }
  return result;
}

/// Whether a deltas sparse grid is possible (doubling growth).
bool nestedNodes(const SGGenInstr& genInstr) {
  return std::ranges::find(genInstr.getNodeFamilies(), NodeFamily(FirstTypeChebyshevNodes())) ==
         genInstr.getNodeFamilies().end();
}

}  // namespace

BOOST_AUTO_TEST_SUITE(grid_nodes_pinning)

BOOST_AUTO_TEST_CASE(Views_Have_The_Nodes_Of_The_Node_Families) {
  for (const LvlType boundary : {0u, 1u, 2u}) {
    for (const std::string families : {"e", "c", "h", "ee", "ceh", "cec", "hce"}) {
      for (const bool unit : {true, false}) {
        BOOST_TEST_CONTEXT(families << " b" << boundary << " unit " << unit) {
          const CompleteSGGenInstr genInstr =
              makeGenInstr(5, families, makeDomain(families.size(), unit), boundary);
          checkViewNodes(SparseGrid(genInstr), false);
          if (families.find('h') == std::string::npos) {
            checkViewNodes(DeltasSparseGrid(genInstr), true);
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Quad_Weight_Table_Rows_Are_The_Weights_Of_The_Rules) {
  for (const LvlType boundary : {0u, 1u, 2u}) {
    for (const std::string families : {"e", "c", "h", "ceh", "cec"}) {
      BOOST_TEST_CONTEXT(families << " b" << boundary) {
        const CompleteSGGenInstr genInstr =
            makeGenInstr(6, families, makeDomain(families.size(), false), boundary);
        const SparseGrid sg(genInstr);
        const misc::NodeWeightTable table(sg, &tools::quadrature::genWeightsOfFamily);
        for (size_t dim = 0; dim < sg.nDim(); dim++) {
          for (LvlType lvl = 0; lvl <= maxLvlOfDim(sg, dim); lvl++) {
            const bool includeBoundary = lvl >= boundary;
            const GPCntType nNodes = DoublingGrowth().nInnerNodes(lvl) + (includeBoundary ? 2 : 0);
            const DataVector expected = weight_test_tools::quadWeights(
                genInstr.getNodeFamilyForDim(dim), nNodes, includeBoundary);
            const double* const weights = table.weights(dim, lvl).data();
            bool equal = true;
            for (GPCntType i = 0; i < nNodes; i++) {
              equal = equal && bitwiseEqual(weights[i], expected[i]);
            }
            BOOST_CHECK_MESSAGE(equal, "dim " << dim << " lvl " << lvl);
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(DSG_Global_Interp_Index_Has_The_Regular_Nodes) {
  for (const LvlType boundary : {0u, 1u, 2u}) {
    for (const std::string families : {"e", "c", "cec", "ee"}) {
      for (const bool unit : {true, false}) {
        BOOST_TEST_CONTEXT(families << " b" << boundary << " unit " << unit) {
          const CompleteSGGenInstr genInstr =
              makeGenInstr(5, families, makeDomain(families.size(), unit), boundary);
          const DeltasSparseGrid dsg(genInstr);
          const misc::DSGGlobalInterpIndex index(dsg);
          BOOST_REQUIRE_EQUAL(index.nDim(), dsg.nDim());
          for (size_t dim = 0; dim < dsg.nDim(); dim++) {
            BOOST_REQUIRE_EQUAL(index.maxLvl(dim), maxLvlOfDim(dsg, dim));
            for (LvlType lvl = 0; lvl <= index.maxLvl(dim); lvl++) {
              const size_t row = index.row(dim, lvl);
              const bool includeBoundary = lvl >= boundary;
              const GPCntType nNodes =
                  DoublingGrowth().nInnerNodes(lvl) + (includeBoundary ? 2 : 0);
              const NodeFamily family = genInstr.getNodeFamilyForDim(dim);
              const DataVector expected = family->genNodes(nNodes, includeBoundary);
              BOOST_CHECK_EQUAL(index.rowDim(row), dim);
              BOOST_REQUIRE_EQUAL(index.nodes(row).size(), expected.size());
              BOOST_CHECK(std::ranges::equal(index.nodes(row), expected, bitwiseEqual));
              // A view into the regular unit line of the grid's cache (no copy)
              const NodeLine line = dsg.getNodeCache().getLine(
                  tools::sparse_grid_node_generation::unitLineKey(genInstr, dim, lvl, false));
              BOOST_CHECK_EQUAL(index.nodes(row).data(), line.nodes(includeBoundary).data());
              std::vector<double> basis(nNodes);
              index.method(row).basisValues(0.3141, index.nodes(row), index.methodWeights(row),
                                            basis);
              const std::vector<double> expectedBasis =
                  weight_test_tools::basisValues(family, includeBoundary, 0.3141, expected);
              BOOST_CHECK(std::ranges::equal(basis, expectedBasis, bitwiseEqual));
            }
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Concurrent_Construction_Gives_The_Serial_Grids) {
  // Overlapping configurations (the same families and levels in several of them), constructed
  // from several threads at once
  std::vector<CompleteSGGenInstr> genInstrs;
  genInstrs.push_back(makeGenInstr(12, "cc", makeDomain(2, true), 0));
  genInstrs.push_back(makeGenInstr(12, "cc", makeDomain(2, false), 1));
  genInstrs.push_back(makeGenInstr(8, "ece", makeDomain(3, true), 0));
  genInstrs.push_back(makeGenInstr(8, "eee", makeDomain(3, false), 2));
  genInstrs.push_back(makeGenInstr(7, "hcc", makeDomain(3, false), 1));

  std::vector<std::vector<uint64_t>> expected;
  for (const CompleteSGGenInstr& genInstr : genInstrs) {
    expected.push_back(nodeBits(SparseGrid(genInstr)));
    const bool nested = nestedNodes(genInstr);
    expected.push_back(nested ? nodeBits(DeltasSparseGrid(genInstr)) : std::vector<uint64_t>{});
  }

  const size_t nThreads = std::max(4u, std::min(16u, std::thread::hardware_concurrency()));
  std::atomic<size_t> nMismatches = 0;
  std::vector<std::thread> threads;
  for (size_t t = 0; t < nThreads; t++) {
    threads.emplace_back([&, t]() {
      for (size_t round = 0; round < 3; round++) {
        for (size_t k = 0; k < genInstrs.size(); k++) {
          const size_t i = (k + t + round) % genInstrs.size();
          if (nodeBits(SparseGrid(genInstrs[i])) != expected[2 * i]) nMismatches++;
          if (nestedNodes(genInstrs[i]) &&
              nodeBits(DeltasSparseGrid(genInstrs[i])) != expected[2 * i + 1]) {
            nMismatches++;
          }
        }
      }
    });
  }
  for (std::thread& thread : threads) thread.join();

  BOOST_CHECK_EQUAL(nMismatches.load(), 0u);
}

BOOST_AUTO_TEST_SUITE_END()
