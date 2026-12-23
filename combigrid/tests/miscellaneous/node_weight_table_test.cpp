// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_weight_table_test.cpp
 * @brief Boost.Test cases for @c misc::NodeWeightTable: one row per distinct node set (shared by
 * levels and dimensions), lazy and eager computation from many threads, and a weight function
 * that throws (also while other threads wait for the same row).
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <omp.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <optional>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_funcs.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_overrides/dimension_overrides.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule_base.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <thread>
#include <vector>

using namespace sgpp::combigrid;
using misc::NodeWeightTable;

namespace {

/// Writes the inner count, the boundary choice and the position; counts the calls; throws (after a
/// pause, so that other threads meanwhile wait for the row) while armed.
struct Recorder {
  std::atomic<size_t> nCalls{0};
  std::atomic<bool> armed{false};

  NodeWeightTable::WeightFunc func() {
    return [this](const NodeSet& set, const std::span<double> out) {
      nCalls++;
      if (armed) {
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        throw std::runtime_error("no weights");
      }
      for (size_t i = 0; i < out.size(); i++) {
        out[i] = 1000.0 * set.nInnerNodes() + 100.0 * set.includesBoundary() + i;
      }
    };
  }
};

CompleteSGGenInstr makeGenInstr(const size_t nDim, const LvlType maxLvl, const bool mixed) {
  CompleteSGGenInstr genInstr(maxLvl, nDim);
  genInstr.setNodeFamily(ClenshawCurtisNodes());
  if (mixed) genInstr.setNodeFamilyForDim(EquidistantNodes(), nDim - 1);
  genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  genInstr.setBoundaryLevelOffset(1);
  return genInstr;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(node_weight_table)

BOOST_AUTO_TEST_CASE(One_Row_Per_Distinct_Node_Set) {
  for (const bool mixed : {false, true}) {
    const CompleteSGGenInstr genInstr = makeGenInstr(3, 4, mixed);
    const SparseGrid sg(genInstr);
    const DeltasSparseGrid dsg(genInstr);  // the regular node sets, as the SparseGrid
    for (const SparseGridBase* grid :
         {static_cast<const SparseGridBase*>(&sg), static_cast<const SparseGridBase*>(&dsg)}) {
      Recorder recorder;
      const NodeWeightTable table(*grid, recorder.func());
      for (LvlType lvl = 0; lvl <= 4; lvl++) {
        const GPCntType nInner = doublingLvl2GPCntFunction(lvl);
        const bool boundary = lvl >= 1;
        BOOST_TEST_CONTEXT("mixed " << mixed << " level " << lvl) {
          BOOST_REQUIRE_EQUAL(table.weights(0, lvl).size(), nInner + (boundary ? 2 : 0));
          const std::span<const double> weights = table.weights(0, lvl);
          BOOST_CHECK_EQUAL(weights.back(),
                            1000.0 * nInner + 100.0 * boundary + (weights.size() - 1));
          BOOST_CHECK_EQUAL(table.weights(1, lvl).data(), table.weights(0, lvl).data());
          BOOST_CHECK_EQUAL(table.weights(2, lvl).data() == table.weights(0, lvl).data(), !mixed);
          BOOST_CHECK_EQUAL(table.weightsOfSlot(grid->getSGNodeHandler().slotIdx(2, lvl)).data(),
                            table.weights(2, lvl).data());
        }
      }
      BOOST_CHECK_EQUAL(recorder.nCalls.load(), mixed ? 10u : 5u);  // once per row
      BOOST_CHECK_GE(table.memoryBytes(), (mixed ? 2 : 1) * (1 + 5 + 9 + 17 + 33) * sizeof(double));
    }
  }
}

BOOST_AUTO_TEST_CASE(Rows_Are_Shared_By_Dimensions_With_The_Same_Rule_Only) {
  class Constant : public QuadRuleBase {
   public:
    explicit Constant(const double value) : value_(value) {}
    void genWeights(const NodeSet&, const std::span<double> out) const override {
      std::ranges::fill(out, value_);
    }

   private:
    double value_;
  };
  const QuadRule one = Constant(1.0), two = Constant(2.0);
  // The nodes of all dimensions are the same
  for (const bool grown : {false, true}) {
    const SparseGrid small(makeGenInstr(5, 1, false)), sg(makeGenInstr(5, 3, false));
    Recorder recorder;
    NodeWeightTable table(misc::NodeWeightFuncs(
        recorder.func(), DimOverrides<QuadRule>{one, std::nullopt, two, one, std::nullopt}, 5));
    if (grown) table.extend(small.getCoreAttributes(), small.getSGNodeHandler());
    table.extend(sg.getCoreAttributes(), sg.getSGNodeHandler());
    for (LvlType lvl = 0; lvl <= 3; lvl++) {
      BOOST_TEST_CONTEXT("grown " << grown << " level " << lvl) {
        BOOST_CHECK_EQUAL(table.weights(0, lvl).back(), 1.0);
        BOOST_CHECK_EQUAL(table.weights(2, lvl).back(), 2.0);
        BOOST_CHECK_GE(table.weights(1, lvl).back(), 1000.0);  // the function of the recorder
        BOOST_CHECK_EQUAL(table.weights(3, lvl).data(), table.weights(0, lvl).data());
        BOOST_CHECK_EQUAL(table.weights(4, lvl).data(), table.weights(1, lvl).data());
      }
    }
    BOOST_CHECK_EQUAL(recorder.nCalls.load(), 4u);  // once per level

    // A copy has the functions of all dimensions
    NodeWeightTable copy(table);
    copy.extend(sg.getCoreAttributes(), sg.getSGNodeHandler());
    for (size_t dim = 0; dim < 5; dim++) {
      BOOST_CHECK(std::ranges::equal(copy.weights(dim, 2), table.weights(dim, 2)));
    }
  }
}

BOOST_AUTO_TEST_CASE(Eager_And_Lazy_From_Many_Threads) {
  const SparseGrid sg(makeGenInstr(2, 10, true));
  Recorder recorder;
  const NodeWeightTable table(sg, recorder.func());
  sgpp::combigrid::tools::parallel::ParallelExceptionCapture exceptions;
#pragma omp parallel num_threads(16)
  {
    // Some threads request rows on their own while the others compute all rows
    const int thread = omp_get_thread_num();
    if (thread % 3 == 0) table.weights(0, static_cast<LvlType>(thread % 11));
    table.computeAllRows(exceptions);
    for (LvlType lvl = 0; lvl <= 10; lvl++) table.weights(1, lvl);
  }
  exceptions.rethrowIfFailed();
  BOOST_CHECK_EQUAL(recorder.nCalls.load(), 22u);  // every row once
}

BOOST_AUTO_TEST_CASE(Failing_Row_Releases_Waiting_Threads_And_Is_Computed_Again) {
  // All threads request the same rows while their computation fails: each thread gets the
  // exception (nobody hangs), the rows stay uncomputed and are computed by the next request
  const SparseGrid sg(makeGenInstr(2, 3, false));
  Recorder recorder;
  const NodeWeightTable table(sg, recorder.func());
  recorder.armed = true;
  std::atomic<size_t> nFailures{0};
  std::atomic<size_t> nThreads{0};
#pragma omp parallel num_threads(8)
  {
    nThreads++;
    try {
      table.weights(0, 3);
    } catch (const std::runtime_error&) {
      nFailures++;
    }
  }
  BOOST_CHECK_EQUAL(nFailures.load(), nThreads.load());
  sgpp::combigrid::tools::parallel::ParallelExceptionCapture exceptions;
#pragma omp parallel num_threads(8)
  table.computeAllRows(exceptions);
  BOOST_CHECK_THROW(exceptions.rethrowIfFailed(), std::runtime_error);

  recorder.armed = false;
  recorder.nCalls = 0;
  BOOST_CHECK_EQUAL(table.weights(1, 3)[0], 1000.0 * 15 + 100.0);
  BOOST_CHECK_EQUAL(recorder.nCalls.load(), 1u);
}

BOOST_AUTO_TEST_CASE(Extending_Takes_Over_The_Computed_Rows) {
  Recorder recorder;
  NodeWeightTable table(recorder.func());
  BOOST_CHECK(table.allRowsComputed());
  const SparseGrid coarse(makeGenInstr(2, 2, false)), fine(makeGenInstr(2, 5, false));
  table.extend(coarse.getCoreAttributes(), coarse.getSGNodeHandler());
  std::vector<const double*> before;
  for (LvlType lvl = 0; lvl <= 2; lvl++) before.push_back(table.weights(0, lvl).data());
  BOOST_CHECK_EQUAL(recorder.nCalls.load(), 3u);

  table.extend(fine.getCoreAttributes(), fine.getSGNodeHandler());
  BOOST_CHECK(!table.allRowsComputed());
  for (size_t dim = 0; dim < 2; dim++) {
    for (LvlType lvl = 0; lvl <= 5; lvl++) {
      const std::span<const double> weights = table.weights(dim, lvl);
      if (lvl <= 2) BOOST_CHECK_EQUAL(weights.data(), before[lvl]);  // not moved
      BOOST_CHECK_EQUAL(weights.size(), fine.nNodes(dim, lvl));
      BOOST_CHECK_EQUAL(weights[0], 1000.0 * doublingLvl2GPCntFunction(lvl) + (lvl >= 1) * 100.0);
    }
  }
  BOOST_CHECK_EQUAL(recorder.nCalls.load(), 6u);  // only the new rows
  BOOST_CHECK(table.allRowsComputed());

  // Serially (nothing left to compute here)
  table.computeAllRowsSerially();
  BOOST_CHECK_EQUAL(recorder.nCalls.load(), 6u);

  // Levels the table has already: nothing changes
  table.extend(coarse.getCoreAttributes(), coarse.getSGNodeHandler());
  BOOST_CHECK(table.allRowsComputed());
  BOOST_CHECK_EQUAL(table.weights(1, 1).data(), before[1]);
  BOOST_CHECK_EQUAL(table.weights(1, 5).size(), 65u);
}

BOOST_AUTO_TEST_CASE(Extending_Keeps_The_Largest_Level_Per_Dimension) {
  // Two grids with as many (dimension, level) pairs, but different ones; node families per
  // dimension
  Recorder recorder;
  NodeWeightTable table(recorder.func());
  for (const LvlMI& mi : {LvlMI{3, 1}, LvlMI{1, 3}, LvlMI{2, 2}}) {
    MIVecSGGenInstr genInstr(LvlMIVec{mi});
    static_cast<SGCoreAttributes&>(genInstr) = makeGenInstr(2, 0, true);
    const SparseGrid sg(genInstr);
    table.extend(sg.getCoreAttributes(), sg.getSGNodeHandler());
    for (size_t dim = 0; dim < 2; dim++) {
      for (LvlType lvl = 0; lvl <= sg.maxLvl(dim); lvl++) {
        BOOST_CHECK_EQUAL(table.weights(dim, lvl).size(), sg.nNodes(dim, lvl));
      }
    }
  }
  BOOST_CHECK_EQUAL(table.weights(0, 3).size(), 17u);
  BOOST_CHECK_EQUAL(table.weights(1, 3).size(), 17u);
  BOOST_CHECK_NE(table.weights(0, 3).data(), table.weights(1, 3).data());  // cc and equidistant
  BOOST_CHECK_EQUAL(recorder.nCalls.load(), 8u);
}

BOOST_AUTO_TEST_CASE(Open_Rows_Use_The_Node_Cache_Of_The_Latest_Call) {
  // A row that failed in a call whose grid and node cache are gone is computed with the nodes of
  // the cache of the next call (run with AddressSanitizer)
  bool armed = true;
  NodeWeightTable table([&armed](const NodeSet& set, const std::span<double> out) {
    if (armed) throw std::runtime_error("no weights");
    std::ranges::copy(set.nodes(), out.begin());
  });
  {
    NodeCache cache;
    const SparseGrid sg(makeGenInstr(2, 3, false), cache);
    table.extend(sg.getCoreAttributes(), sg.getSGNodeHandler());
    BOOST_CHECK_THROW(table.weights(0, 3), std::runtime_error);
  }
  armed = false;
  NodeCache cache;
  const SparseGrid sg(makeGenInstr(2, 3, false), cache);
  table.extend(sg.getCoreAttributes(), sg.getSGNodeHandler());
  const std::span<const double> nodes = sg.getUnitNodes(0, 3), weights = table.weights(0, 3);
  BOOST_CHECK_EQUAL_COLLECTIONS(weights.begin(), weights.end(), nodes.begin(), nodes.end());
}

BOOST_AUTO_TEST_CASE(Copies_Start_Empty) {
  const SparseGrid sg(makeGenInstr(2, 3, false));
  Recorder recorder;
  const NodeWeightTable table(sg, recorder.func());
  table.weights(0, 3);
  NodeWeightTable copy = table;
  copy.extend(sg.getCoreAttributes(), sg.getSGNodeHandler());
  copy.computeAllRowsSerially();
  BOOST_CHECK(copy.allRowsComputed());
  BOOST_CHECK_NE(copy.weights(0, 3).data(), table.weights(0, 3).data());
  BOOST_CHECK_EQUAL(copy.weights(0, 3)[0], table.weights(0, 3)[0]);
  BOOST_CHECK_EQUAL(recorder.nCalls.load(), 1u + 4u);  // one row of the table, all of the copy
  copy = table;
  BOOST_CHECK(copy.allRowsComputed());  // no rows
}

BOOST_AUTO_TEST_SUITE_END()
