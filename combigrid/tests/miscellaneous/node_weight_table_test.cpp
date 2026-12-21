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

#include <atomic>
#include <chrono>
#include <cstddef>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_table.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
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
  genInstr.setNodeFamily(getClenshawCurtisNodes());
  if (mixed) genInstr.setNodeFamilyForDim(getEquidistantNodes(), nDim - 1);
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

BOOST_AUTO_TEST_SUITE_END()
