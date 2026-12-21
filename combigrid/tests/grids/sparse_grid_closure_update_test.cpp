// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sparse_grid_closure_update_test.cpp
 * @brief Boost.Test cases for changing the tensor grids of a grid (the protected
 * @c SparseGridBase::getClosure and @c SparseGridBase::updateClosureDependentData, through test
 * subclasses that replace the closure with it): after the update the grid equals a fresh grid of
 * the same tensor grids (structure incl. the order of the tensor grids, node lines, meta values,
 * operator results bitwise) for growing and shrinking sets, coefficients that turn zero or
 * non-zero, all built-in node families, boundary level offsets 0 / 1 / 2, unit and non-unit
 * domains and a custom @c NodeCache; node spans of kept (dimension, level) pairs stay valid;
 * the cross-call operator data cache is empty afterwards; after an exception during the node
 * generation the nodes are unchanged and the grid can be updated again (at one and at all
 * threads). A grid type derived from @c SparseGrid with its own state (the pattern for new grid
 * types) updates through its own override at construction, rebuilds its state with every update
 * and can be updated again after that fails.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <omp.h>

#include <algorithm>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/first_type_chebyshev_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/operators/cross_call/cross_call_operator_data_tools.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using sgpp::base::DataVector;
using sgpp::combigrid::CompleteSGGenInstr;
using sgpp::combigrid::CTCoeffType;
using sgpp::combigrid::DeltasSparseGrid;
using sgpp::combigrid::GPCntType;
using sgpp::combigrid::LvlMIVec;
using sgpp::combigrid::LvlType;
using sgpp::combigrid::MIVecSGGenInstr;
using sgpp::combigrid::NodeCache;
using sgpp::combigrid::NodeFamily;
using sgpp::combigrid::QuadratureOptions;
using sgpp::combigrid::SGCoreAttributes;
using sgpp::combigrid::SGGenInstr;
using sgpp::combigrid::SourceFunc;
using sgpp::combigrid::SparseGrid;
using sgpp::combigrid::SparseGridBase;
using sgpp::combigrid::TensorGridCTDataView;
using sgpp::combigrid::tools::cross_operator_call::nOperatorDataBuilds;

namespace {

/// A @c SparseGrid whose closure can be replaced (through @c getClosure, then the update).
class AssignableSG : public SparseGrid {
 public:
  using SparseGrid::SparseGrid;

  /// Replaces the tensor grids by those of @p genInstr (as a @c SparseGrid of it has them).
  void assign(const SGGenInstr& genInstr) {
    getClosure() = genInstr.genCTCoeffMIClosure();
    updateClosureDependentData();
  }
};

/// A @c DeltasSparseGrid whose closure can be replaced (through @c getClosure, then the update).
class AssignableDSG : public DeltasSparseGrid {
 public:
  using DeltasSparseGrid::DeltasSparseGrid;

  /// Replaces the tensor grids by those of @p genInstr (as a @c DeltasSparseGrid of it has them).
  void assign(const SGGenInstr& genInstr) {
    getClosure() = genInstr.genCTCoeffMIClosure();
    updateClosureDependentData();
  }
};

/**
 * A grid type derived from @c SparseGrid with its own state (the number of grid points of every
 * tensor grid, read from the new node slots), built as @c SparseGridBase prescribes: protected
 * parent constructor without tensor grids, the generated closure, then its own
 * @c updateClosureDependentData, which calls the parent's and rebuilds the own state.
 */
class OwnStateSG : public SparseGrid {
 public:
  explicit OwnStateSG(const SGGenInstr& genInstr)
      : SparseGrid(static_cast<const SGCoreAttributes&>(genInstr),
                   sgpp::combigrid::getGlobalNodeCache()) {
    getClosure() = genInstr.genCTCoeffMIClosure();
    OwnStateSG::updateClosureDependentData();
  }

  void assign(const SGGenInstr& genInstr) {
    getClosure() = genInstr.genCTCoeffMIClosure();
    updateClosureDependentData();
  }

  std::vector<size_t> tgPointCounts;  ///< Own state: grid points per tensor grid.
  size_t nUpdates = 0;                ///< Calls of the own updateClosureDependentData.
  bool failOwnState = false;          ///< Makes the rebuild of the own state throw.

 protected:
  void updateClosureDependentData() override {
    nUpdates++;
    SparseGrid::updateClosureDependentData();
    rebuildOwnState();  // If it throws, the grid may only be destroyed or updated again
  }

 private:
  void rebuildOwnState() {
    if (failOwnState) throw std::runtime_error("own state failed");
    std::vector<size_t> counts;
    for (const TensorGridCTDataView tg : unitTensorGrids()) {
      size_t count = 1;
      for (size_t dim = 0; dim < nDim(); dim++) count *= tg.tensorGrid.nGPInDim(dim);
      counts.push_back(count);
    }
    tgPointCounts = std::move(counts);
  }
};

/// Grid points per tensor grid of @\p grid, from its node counts.
std::vector<size_t> pointCountsOf(const SparseGridBase& grid) {
  std::vector<size_t> counts;
  for (size_t tg = 0; tg < grid.nTG(); tg++) {
    size_t count = 1;
    for (size_t dim = 0; dim < grid.nDim(); dim++) {
      count *= grid.nNodes(dim, grid.getTensorGridMIs()[tg][dim]);
    }
    counts.push_back(count);
  }
  return counts;
}

/// Equidistant nodes whose generation throws for more than @c throwAbove inner
/// nodes (0: never).
class ThrowingEquidistantNodes : public sgpp::combigrid::node_families::EquidistantNodes {
 public:
  using NodeFamily::genDeltaNodesWithoutBoundary;
  using NodeFamily::genNodesWithoutBoundary;

  void genNodesWithoutBoundary(const GPCntType nNodes, std::span<double> out) const override {
    throwIfAbove(nNodes);
    EquidistantNodes::genNodesWithoutBoundary(nNodes, out);
  }

  void genDeltaNodesWithoutBoundary(const GPCntType nInnerNodes,
                                    const GPCntType nInnerNodesOfCoarserSet,
                                    std::span<double> out) const override {
    throwIfAbove(nInnerNodes);
    EquidistantNodes::genDeltaNodesWithoutBoundary(nInnerNodes, nInnerNodesOfCoarserSet, out);
  }

  std::atomic<GPCntType> throwAbove{0};  ///< Inner node count above which generation throws.

 private:
  void throwIfAbove(const GPCntType nNodes) const {
    const GPCntType limit = throwAbove.load();
    if (limit != 0 && nNodes > limit) throw std::runtime_error("node generation failed");
  }
};

ThrowingEquidistantNodes throwingNodes;  ///< A node family singleton (its address is its key).

/// The doubling count function, throwing above level 2.
GPCntType throwingAboveLvl2(const LvlType lvl) {
  if (lvl > 2) throw std::runtime_error("level-to-grid-point-count failed");
  return sgpp::combigrid::doublingLvl2GPCntFunction(lvl);
}

/// Sets the number of OpenMP threads for its lifetime.
class ThreadCount {
 public:
  explicit ThreadCount(const int nThreads) : previous(omp_get_max_threads()) {
    omp_set_num_threads(nThreads);
  }
  ~ThreadCount() { omp_set_num_threads(previous); }
  ThreadCount(const ThreadCount&) = delete;
  ThreadCount& operator=(const ThreadCount&) = delete;

 private:
  int previous;
};

/// Grid settings of one test configuration.
struct Settings {
  NodeFamily* nodeFamily;
  LvlType boundaryLvlOffset;
  bool unitDomain;
};

void configure(SGCoreAttributes& attributes, const Settings& settings) {
  attributes.setNodeFamily(settings.nodeFamily);
  attributes.setLvl2GPCntFunc(sgpp::combigrid::doublingLvl2GPCntFunction);
  attributes.setBoundaryLevelOffset(settings.boundaryLvlOffset);
  attributes.setDomain(settings.unitDomain ? std::pair{0.0, 1.0} : std::pair{-0.5, 1.5});
}

CompleteSGGenInstr completeInstr(const LvlType maxLvl, const size_t nDim,
                                 const Settings& settings) {
  CompleteSGGenInstr genInstr(maxLvl, nDim);
  configure(genInstr, settings);
  return genInstr;
}

double testFunc(const DataVector& x) {
  double value = 1.0;
  for (size_t k = 0; k < x.size(); k++) value *= std::exp(0.3 * x[k]) + 0.2 * x[k] * x[k];
  return value;
}

/// A point inside the domain of @p grid.
DataVector queryPoint(const SparseGridBase& grid) {
  DataVector point(grid.nDim());
  for (size_t k = 0; k < grid.nDim(); k++) {
    const double lo = grid.getDomainNodes(k, 0).front();  // Inside: an inner node or a bound
    point[k] = lo + 0.11 * static_cast<double>(k + 1) + 0.05;
  }
  return point;
}

uint64_t bits(const double value) { return std::bit_cast<uint64_t>(value); }

/// Bit patterns of quadrature and global interpolation on @p grid.
std::vector<uint64_t> operatorResults(const SparseGrid& grid) {
  const SourceFunc func(testFunc);
  return {bits(sgpp::combigrid::quadrature(func, grid)),
          bits(sgpp::combigrid::interpolate(func, queryPoint(grid), grid))};
}

std::vector<uint64_t> operatorResults(const DeltasSparseGrid& grid) {
  const SourceFunc func(testFunc);
  return {bits(sgpp::combigrid::quadrature(func, grid)),
          bits(sgpp::combigrid::interpolate(func, queryPoint(grid), grid))};
}

/// Checks that @p assigned has exactly the state of @p fresh (built from the
/// same cache).
void checkStructureEqual(const SparseGridBase& assigned, const SparseGridBase& fresh) {
  BOOST_REQUIRE_EQUAL(assigned.nDim(), fresh.nDim());
  BOOST_REQUIRE_EQUAL(assigned.nTG(), fresh.nTG());
  BOOST_CHECK(assigned.getTensorGridMIs() == fresh.getTensorGridMIs());
  BOOST_CHECK_EQUAL_COLLECTIONS(assigned.getCoefficients().begin(),
                                assigned.getCoefficients().end(), fresh.getCoefficients().begin(),
                                fresh.getCoefficients().end());
  BOOST_CHECK(assigned.getCoreAttributes() == fresh.getCoreAttributes());
  BOOST_CHECK(&assigned.getNodeCache() == &fresh.getNodeCache());
  for (size_t dim = 0; dim < fresh.nDim(); dim++) {
    BOOST_REQUIRE_EQUAL(assigned.maxLvl(dim), fresh.maxLvl(dim));
    for (LvlType lvl = 0; lvl <= fresh.maxLvl(dim); lvl++) {
      BOOST_CHECK_EQUAL(assigned.nNodes(dim, lvl), fresh.nNodes(dim, lvl));
      // Same cache, lines alive in both grids: the same node lines
      BOOST_CHECK(assigned.getDomainNodes(dim, lvl).data() ==
                  fresh.getDomainNodes(dim, lvl).data());
      BOOST_CHECK(assigned.getUnitNodes(dim, lvl).data() == fresh.getUnitNodes(dim, lvl).data());
    }
  }
  BOOST_CHECK_EQUAL(assigned.getMaxTGGPCnt(), fresh.getMaxTGGPCnt());
  BOOST_CHECK_EQUAL(assigned.getMaxTGSumOverGPCntsPerDim(), fresh.getMaxTGSumOverGPCntsPerDim());
  BOOST_CHECK(assigned == fresh);
}

/// Assigns the tensor grids of @p genInstr to @p grid and compares it with a
/// fresh grid of them.
template <typename Assignable, typename Grid>
void assignAndCompare(Assignable& grid, const SGGenInstr& genInstr) {
  grid.assign(genInstr);
  const Grid fresh(genInstr, grid.getNodeCache());
  checkStructureEqual(grid, fresh);
  const std::vector<uint64_t> assignedResults = operatorResults(grid);
  const std::vector<uint64_t> freshResults = operatorResults(fresh);
  BOOST_CHECK_EQUAL_COLLECTIONS(assignedResults.begin(), assignedResults.end(),
                                freshResults.begin(), freshResults.end());
}

/// Grows a grid of level 2 to level 4, then shrinks it to level 1; compares
/// after each step.
template <typename Assignable, typename Grid>
void checkGrowAndShrink(const size_t nDim, const Settings& settings, NodeCache& cache) {
  Assignable grid(completeInstr(2, nDim, settings), cache);
  assignAndCompare<Assignable, Grid>(grid, completeInstr(4, nDim, settings));
  assignAndCompare<Assignable, Grid>(grid, completeInstr(1, nDim, settings));
}

/// Coefficient of the tensor grid with level multi-index @p mi in @p grid, if it has one.
std::optional<CTCoeffType> coefficientOf(const SparseGridBase& grid,
                                         const std::vector<LvlType>& mi) {
  for (const TensorGridCTDataView tg : grid.domainTensorGrids()) {
    if (std::ranges::equal(std::span(tg.mi.data(), tg.mi.nDim()), mi)) return tg.coefficient;
  }
  return std::nullopt;
}

/// Checks that @p grid has the tensor grid @p mi with coefficient @p coeff (or lacks it).
void checkTG(const SparseGridBase& grid, const std::vector<LvlType>& mi, const bool present,
             const CTCoeffType coeff) {
  const std::optional<CTCoeffType> actual = coefficientOf(grid, mi);
  BOOST_CHECK_EQUAL(actual.has_value(), present);
  if (present && actual.has_value()) BOOST_CHECK_EQUAL(*actual, coeff);
}

/// Snapshot of the observable state of a grid.
struct GridState {
  LvlMIVec levels;
  std::vector<CTCoeffType> coefficients;
  std::vector<const double*> domainNodes;
  std::vector<const double*> unitNodes;
  size_t maxTGGPCnt;
  size_t maxTGSum;
  size_t cacheEntries;
  std::vector<uint64_t> results;
};

/// The operators run first: the cache holds the data they keep.
template <typename Grid>
GridState stateOf(const Grid& grid) {
  std::vector<uint64_t> results = operatorResults(grid);
  GridState state{LvlMIVec(grid.getTensorGridMIs()),
                  {grid.getCoefficients().begin(), grid.getCoefficients().end()},
                  {},
                  {},
                  grid.getMaxTGGPCnt(),
                  grid.getMaxTGSumOverGPCntsPerDim(),
                  grid.getCrossCallOperatorDataCacheEntries().size(),
                  std::move(results)};
  for (size_t dim = 0; dim < grid.nDim(); dim++) {
    for (LvlType lvl = 0; lvl <= grid.maxLvl(dim); lvl++) {
      state.domainNodes.push_back(grid.getDomainNodes(dim, lvl).data());
      state.unitNodes.push_back(grid.getUnitNodes(dim, lvl).data());
    }
  }
  return state;
}

/// Checks that the node spans of @p grid are those recorded in @p before.
void checkNodesEqual(const SparseGridBase& grid, const GridState& before) {
  std::vector<const double*> domainNodes, unitNodes;
  for (size_t dim = 0; dim < grid.nDim(); dim++) {
    for (LvlType lvl = 0; lvl <= grid.maxLvl(dim); lvl++) {
      domainNodes.push_back(grid.getDomainNodes(dim, lvl).data());
      unitNodes.push_back(grid.getUnitNodes(dim, lvl).data());
    }
  }
  BOOST_CHECK(domainNodes == before.domainNodes);
  BOOST_CHECK(unitNodes == before.unitNodes);
}

void checkStatesEqual(const GridState& after, const GridState& before) {
  BOOST_CHECK(after.levels == before.levels);
  BOOST_CHECK(after.coefficients == before.coefficients);
  BOOST_CHECK(after.domainNodes == before.domainNodes);
  BOOST_CHECK(after.unitNodes == before.unitNodes);
  BOOST_CHECK_EQUAL(after.maxTGGPCnt, before.maxTGGPCnt);
  BOOST_CHECK_EQUAL(after.maxTGSum, before.maxTGSum);
  BOOST_CHECK_EQUAL(after.cacheEntries, before.cacheEntries);
  BOOST_CHECK(after.results == before.results);
}

/// A failing update (node generation throws) leaves the nodes of @p grid unchanged (the closure
/// is already the new one); the grid can be updated again.
template <typename Assignable, typename Grid>
void checkUpdateAgainAfterFailure(const Settings& settings) {
  NodeCache cache;
  Assignable grid(completeInstr(2, 3, settings), cache);
  operatorResults(grid);  // Fills the cross-call cache (DSG defaults)
  const GridState before = stateOf(grid);

  throwingNodes.throwAbove = 7;  // Level 2 has 7 inner nodes: level 3 throws
  BOOST_CHECK_THROW(grid.assign(completeInstr(4, 3, settings)), std::runtime_error);
  throwingNodes.throwAbove = 0;
  checkNodesEqual(grid, before);

  assignAndCompare<Assignable, Grid>(grid, completeInstr(4, 3, settings));
}

const std::vector<NodeFamily*>& allFamilies() {
  static const std::vector<NodeFamily*> families{sgpp::combigrid::getFirstTypeChebyshevNodes(),
                                                 sgpp::combigrid::getEquidistantNodes(),
                                                 sgpp::combigrid::getClenshawCurtisNodes()};
  return families;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(SparseGridBase_updateClosureDependentData)

BOOST_AUTO_TEST_CASE(Update_Equals_Fresh_Grid) {
  for (NodeFamily* family : allFamilies()) {
    const bool nested = family->isNested(sgpp::combigrid::doublingLvl2GPCntFunction);
    for (LvlType offset = 0; offset <= 2; offset++) {
      for (const bool unitDomain : {true, false}) {
        for (size_t nDim = 1; nDim <= 3; nDim++) {
          BOOST_TEST_CONTEXT("family " << family << ", offset " << offset << ", unit domain "
                                       << unitDomain << ", nDim " << nDim) {
            const Settings settings{family, offset, unitDomain};
            checkGrowAndShrink<AssignableSG, SparseGrid>(nDim, settings,
                                                         sgpp::combigrid::getGlobalNodeCache());
            if (nested) {
              checkGrowAndShrink<AssignableDSG, DeltasSparseGrid>(
                  nDim, settings, sgpp::combigrid::getGlobalNodeCache());
            }
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Coefficients_Turning_Zero_And_Non_Zero) {
  // Closure of {(2,0), (0,2)}: c(0,0) = -1, c(1,0) = c(0,1) = 0; adding (1,1)
  // turns c(0,0) to 0 and c(1,0), c(0,1) to -1
  const LvlMIVec oldMIs{{2, 0}, {0, 2}};
  const LvlMIVec newMIs{{2, 0}, {0, 2}, {1, 1}};
  const Settings settings{sgpp::combigrid::getClenshawCurtisNodes(), 1, false};
  MIVecSGGenInstr oldInstr(oldMIs), newInstr(newMIs);
  configure(oldInstr, settings);
  configure(newInstr, settings);

  AssignableSG sg(oldInstr);
  checkTG(sg, {0, 0}, true, -1);
  checkTG(sg, {1, 0}, false, 0);
  assignAndCompare<AssignableSG, SparseGrid>(sg, newInstr);
  checkTG(sg, {0, 0}, false, 0);  // A SparseGrid stores no zero coefficients
  checkTG(sg, {1, 0}, true, -1);
  checkTG(sg, {0, 1}, true, -1);
  checkTG(sg, {1, 1}, true, 1);

  AssignableDSG dsg(oldInstr);
  checkTG(dsg, {1, 0}, true, 0);
  assignAndCompare<AssignableDSG, DeltasSparseGrid>(dsg, newInstr);
  checkTG(dsg, {0, 0}, true,
          0);  // A DeltasSparseGrid keeps the whole downwards closure
  checkTG(dsg, {1, 0}, true, -1);

  // Back to the old set
  assignAndCompare<AssignableSG, SparseGrid>(sg, oldInstr);
  checkTG(sg, {0, 0}, true, -1);
  assignAndCompare<AssignableDSG, DeltasSparseGrid>(dsg, oldInstr);
}

BOOST_AUTO_TEST_CASE(Custom_Node_Cache) {
  const Settings settings{sgpp::combigrid::getEquidistantNodes(), 0, false};
  NodeCache cache;
  AssignableSG sg(completeInstr(1, 2, settings), cache);
  AssignableDSG dsg(completeInstr(1, 2, settings), cache);
  const size_t nLinesBefore = cache.nLines();

  assignAndCompare<AssignableSG, SparseGrid>(sg, completeInstr(3, 2, settings));
  assignAndCompare<AssignableDSG, DeltasSparseGrid>(dsg, completeInstr(3, 2, settings));
  BOOST_CHECK(&sg.getNodeCache() == &cache);
  BOOST_CHECK(&dsg.getNodeCache() == &cache);
  BOOST_CHECK_GT(cache.nLines(),
                 nLinesBefore);  // The new levels' lines come from it
}

BOOST_AUTO_TEST_CASE(Node_Spans_Of_Kept_Levels_Stay_Valid) {
  const Settings settings{sgpp::combigrid::getClenshawCurtisNodes(), 1, false};
  NodeCache cache(0);  // Retains no line: a released line would be generated anew
  AssignableSG grid(completeInstr(3, 2, settings), cache);
  std::vector<std::span<const double>> domainSpans, unitSpans;
  std::vector<std::vector<double>> domainCopies;
  for (size_t dim = 0; dim < 2; dim++) {
    for (LvlType lvl = 0; lvl <= 3; lvl++) {
      domainSpans.push_back(grid.getDomainNodes(dim, lvl));
      unitSpans.push_back(grid.getUnitNodes(dim, lvl));
      domainCopies.emplace_back(domainSpans.back().begin(), domainSpans.back().end());
    }
  }

  for (const LvlType newMaxLvl : {LvlType{5}, LvlType{2}}) {
    grid.assign(completeInstr(newMaxLvl, 2, settings));
    for (size_t dim = 0; dim < 2; dim++) {
      for (LvlType lvl = 0; lvl <= 2; lvl++) {  // Kept in both assignments
        const size_t idx = dim * 4 + lvl;
        BOOST_CHECK(grid.getDomainNodes(dim, lvl).data() == domainSpans[idx].data());
        BOOST_CHECK(grid.getUnitNodes(dim, lvl).data() == unitSpans[idx].data());
        BOOST_CHECK(std::ranges::equal(domainSpans[idx], domainCopies[idx]));
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Cross_Call_Operator_Data_Cache_Is_Cleared) {
  const Settings settings{sgpp::combigrid::getClenshawCurtisNodes(), 1, true};
  const SourceFunc func(testFunc);

  AssignableDSG dsg(completeInstr(2, 3, settings));
  operatorResults(dsg);  // Defaults keep the DSG operator data
  BOOST_REQUIRE(!dsg.getCrossCallOperatorDataCacheEntries().empty());
  dsg.assign(completeInstr(3, 3, settings));
  BOOST_CHECK(dsg.getCrossCallOperatorDataCacheEntries().empty());
  BOOST_CHECK_EQUAL(dsg.getCrossCallOperatorDataCacheBytes(), 0u);
  const size_t buildsBefore = nOperatorDataBuilds();
  const double value = sgpp::combigrid::quadrature(func, dsg);
  BOOST_CHECK_EQUAL(nOperatorDataBuilds() - buildsBefore,
                    1u);  // Built anew for the new set
  const DeltasSparseGrid fresh(completeInstr(3, 3, settings));
  BOOST_CHECK_EQUAL(bits(value), bits(sgpp::combigrid::quadrature(func, fresh)));

  AssignableSG sg(completeInstr(2, 3, settings));
  sgpp::combigrid::quadrature(func, sg, QuadratureOptions{.useCrossCallOperatorDataCache = true});
  BOOST_REQUIRE(!sg.getCrossCallOperatorDataCacheEntries().empty());
  sg.assign(completeInstr(3, 3, settings));
  BOOST_CHECK(sg.getCrossCallOperatorDataCacheEntries().empty());
}

BOOST_AUTO_TEST_CASE(Failed_Node_Generation_Keeps_Nodes_And_Allows_Update) {
  const Settings settings{&throwingNodes, 1, false};
  for (const int nThreads : {1, omp_get_max_threads()}) {
    BOOST_TEST_CONTEXT("threads " << nThreads) {
      const ThreadCount threads(nThreads);
      checkUpdateAgainAfterFailure<AssignableSG, SparseGrid>(settings);
      checkUpdateAgainAfterFailure<AssignableDSG, DeltasSparseGrid>(settings);
    }
  }
}

BOOST_AUTO_TEST_CASE(Failed_Level_To_Grid_Point_Count_Keeps_Nodes_And_Allows_Update) {
  const Settings settings{sgpp::combigrid::getClenshawCurtisNodes(), 0, true};
  CompleteSGGenInstr oldInstr = completeInstr(2, 2, settings);
  CompleteSGGenInstr newInstr = completeInstr(3, 2, settings);
  oldInstr.setLvl2GPCntFunc(throwingAboveLvl2);
  newInstr.setLvl2GPCntFunc(throwingAboveLvl2);
  AssignableSG grid(oldInstr);
  const GridState before = stateOf(grid);
  BOOST_CHECK_THROW(grid.assign(newInstr), std::runtime_error);
  checkNodesEqual(grid, before);
  assignAndCompare<AssignableSG, SparseGrid>(grid, oldInstr);
  checkStatesEqual(stateOf(grid), before);
}

BOOST_AUTO_TEST_CASE(Derived_Grid_Type_Rebuilds_Its_State_With_Every_Update) {
  const Settings settings{sgpp::combigrid::getClenshawCurtisNodes(), 1, false};
  OwnStateSG grid(completeInstr(2, 3, settings));
  BOOST_CHECK_EQUAL(grid.nUpdates, 1u);  // Its own override ran at construction
  BOOST_CHECK(grid.tgPointCounts == pointCountsOf(grid));
  checkStructureEqual(grid, SparseGrid(completeInstr(2, 3, settings)));

  grid.assign(completeInstr(4, 3, settings));
  BOOST_CHECK_EQUAL(grid.nUpdates, 2u);
  BOOST_CHECK(grid.tgPointCounts == pointCountsOf(grid));
  checkStructureEqual(grid, SparseGrid(completeInstr(4, 3, settings)));
}

BOOST_AUTO_TEST_CASE(Derived_Grid_Type_Can_Be_Updated_Again_After_Failure) {
  const Settings settings{sgpp::combigrid::getClenshawCurtisNodes(), 1, false};
  OwnStateSG grid(completeInstr(2, 3, settings));
  grid.failOwnState = true;
  BOOST_CHECK_THROW(grid.assign(completeInstr(3, 3, settings)), std::runtime_error);

  grid.failOwnState = false;
  grid.assign(completeInstr(4, 3, settings));
  BOOST_CHECK(grid.tgPointCounts == pointCountsOf(grid));
  checkStructureEqual(grid, SparseGrid(completeInstr(4, 3, settings)));
}

BOOST_AUTO_TEST_SUITE_END()
