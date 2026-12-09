// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file perf_dim_adapt_ref_micro.hpp
 * @brief Micro-benchmarks of the dimension-adaptive refinement engine (micro/dim_adapt_ref/...),
 * included by perf_micro.cpp. NOT protected.
 *
 * Workload: the synthetic Gerstner-Griebel run of the architecture study (CC nodes, doubling
 * growth, boundary offset 1, unit cube; ranking = |Delta| / new points with
 * |Delta_l| = prod_{l_k > 0} (k + 1)^-1 0.25^(l_k - 1), bulk theta = 0.5, maxBulk = 64) from the
 * root until n multi-indices (4892 / 17794 / 22033 at d = 10 / 50 / 100, the sizes of that study):
 * - refine: SparseGrid::refine from the root grid (engine + the grid's assignment);
 * - engine: the engine alone (tools::dim_adapt_ref::refine, grid unchanged);
 * - reconstruct: a refine call that adds nothing on the final grid (state reconstruction,
 *   indicator over the active multi-indices, result); reconstruct_state: the reconstruction alone;
 * - assign_{unsorted,sorted}: the final grid's assignTensorGrids with the engine's output order /
 *   the canonical order (difference = the canonical sort), assign_input_copy: copying the input;
 * - mi_set_insert: inserting the final set into an MISet in refinement order (incremental
 *   coefficients included); neighbours: forward lookups in every dimension and backward lookups in
 *   every non-zero dimension of every multi-index;
 * - batch_loop/{serial,parallel}: a cheap per-point loop over k tensor grids of p points (work gate
 *   of the indicators' batches; run at 16 threads).
 */
#pragma once

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_key_index.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_set.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/sparse_mi_entry.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/refinement.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/state_reconstruction.hpp>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <string>
#include <utility>
#include <vector>

#include "perf_harness.hpp"
#include "perf_problems.hpp"

namespace sgpp {
namespace combigrid {
namespace perf {
namespace dim_adapt_ref_micro {

using misc::dim_adapt_ref::MISet;
using misc::dim_adapt_ref::SparseMIEntry;

/// The architecture study's synthetic indicator (see the file documentation), O(nnz) per MI.
class SyntheticProfitIndicator : public DimAdaptRefIndicator {
 public:
  size_t nErrorContributions() const override { return 1; }

  void computeBatch(const DimAdaptRefContext& context, const DimAdaptRefBatch& batch) override {
    for (size_t pos = 0; pos < batch.mis.size(); pos++) {
      double delta = 1.0, newPoints = 1.0;
      for (const SparseMIEntry& e :
           context.getMISet().entries(static_cast<uint32_t>(batch.mis[pos]))) {
        delta *= std::pow(0.25, static_cast<double>(e.lvl) - 1.0) / static_cast<double>(e.dim + 1);
        newPoints *= static_cast<double>(nNodes(e.lvl) - nNodes(e.lvl - 1));
      }
      batch.rankingValues[pos] = delta / newPoints;
      batch.errorContributions[pos] = delta;
    }
  }

 private:
  /// Nodes of level @p lvl at offset 1 with doubling growth (level 0: one node).
  static double nNodes(const LvlType lvl) {
    return lvl == 0 ? 1.0 : static_cast<double>((size_t{2} << lvl) + 1);
  }
};

/// A SparseGrid that exposes its assignTensorGrids.
class AssignableSG : public SparseGrid {
 public:
  using SparseGrid::SparseGrid;
  void assign(std::pair<LvlMIVec, std::vector<CTCoeffType>> mis) {
    assignTensorGrids(std::move(mis));
  }
};

inline CompleteSGGenInstr rootInstr(const size_t nDim) {
  CompleteSGGenInstr genInstr(0, nDim);
  configure(genInstr, "cc", 1, unitDomain(nDim));
  return genInstr;
}

inline DimAdaptRefCriteria criteria(const size_t nMI) {
  DimAdaptRefCriteria c;
  c.maxBulk = 64;
  c.maxTensorGrids = nMI - 1;  // the root is in the set from the start
  return c;
}

inline std::string name(const std::string& kind, const size_t nDim, const size_t nMI) {
  return "micro/dim_adapt_ref/" + kind + "/cc/b1/d" + std::to_string(nDim) + "/n" +
         std::to_string(nMI);
}

/// Whole refine calls from the root grid (with and without the grid's assignment).
inline void addRefineCases(Suite& suite, const size_t nDim, const size_t nMI) {
  suite.addMicro(name("refine", nDim, nMI), [=](MicroRun& run) {
    const CompleteSGGenInstr genInstr = rootInstr(nDim);
    SyntheticProfitIndicator indicator;
    DimAdaptRefStatistics stats;
    run.measure([&]() {
      SparseGrid grid(genInstr);
      stats = grid.refine(indicator, criteria(nMI));
      doNotOptimize(grid.nTG());
    });
    run.setItems(static_cast<double>(stats.nMI));
    run.setCounter("rounds", static_cast<double>(stats.rounds));
    run.setCounter("requested_points", static_cast<double>(stats.requestedPoints));
    run.setCounter("engine_ms", 1e3 * stats.seconds);
    run.setCounter("indicator_ms", 1e3 * stats.indicatorSeconds);
  });
  suite.addMicro(name("engine", nDim, nMI), [=](MicroRun& run) {
    const SparseGrid grid(rootInstr(nDim));
    SyntheticProfitIndicator indicator;
    size_t nSet = 0;
    run.measure([&]() {
      const auto result = tools::dim_adapt_ref::refine(grid, false, indicator, criteria(nMI));
      nSet = result.statistics.nMI;
      doNotOptimize(result.tensorGrids.second.data());
    });
    run.setItems(static_cast<double>(nSet));
  });
}

/// The grid's assignTensorGrids with the engine's output (unsorted) and canonical input.
inline void addAssignCases(Suite& suite, const size_t nDim, const size_t nMI) {
  for (const std::string kind : {"assign_unsorted", "assign_sorted", "assign_input_copy"}) {
    suite.addMicro(name(kind, nDim, nMI), [=](MicroRun& run) {
      AssignableSG grid(rootInstr(nDim));
      SyntheticProfitIndicator indicator;
      auto input = tools::dim_adapt_ref::refine(grid, false, indicator, criteria(nMI)).tensorGrids;
      grid.assign(input);
      if (kind == "assign_sorted")
        input = {grid.getLevels(), std::vector<CTCoeffType>(grid.getCoefficients().begin(),
                                                            grid.getCoefficients().end())};
      run.setItems(static_cast<double>(grid.nTG()));
      run.measure([&]() {
        auto copy = input;
        if (kind != "assign_input_copy") grid.assign(std::move(copy));
        doNotOptimize(grid.nTG());
      });
    });
  }
}

/// Per-call work on the final grid: reconstruction, replacement (with / without the sort).
inline void addPerCallCases(Suite& suite, const size_t nDim, const size_t nMI) {
  suite.addMicro(name("reconstruct", nDim, nMI), [=](MicroRun& run) {
    SparseGrid grid(rootInstr(nDim));
    SyntheticProfitIndicator indicator;
    grid.refine(indicator, criteria(nMI));
    DimAdaptRefCriteria none = criteria(nMI);
    none.maxTensorGrids = 0;
    DimAdaptRefStatistics stats;
    run.measure([&]() {
      const auto result = tools::dim_adapt_ref::refine(grid, false, indicator, none);
      stats = result.statistics;
      doNotOptimize(result.tensorGrids.second.data());
    });
    run.setItems(static_cast<double>(stats.nMI));
    run.setCounter("reconstruction_ms", 1e3 * stats.reconstructionSeconds);
    run.setCounter("initial_batch", static_cast<double>(stats.initialBatchSize));
  });
  suite.addMicro(name("reconstruct_state", nDim, nMI), [=](MicroRun& run) {
    SparseGrid grid(rootInstr(nDim));
    SyntheticProfitIndicator indicator;
    grid.refine(indicator, criteria(nMI));
    size_t nSet = 0;
    run.measure([&]() {
      MISet set(nDim);
      std::vector<uint8_t> isMaximal;
      tools::dim_adapt_ref::reconstructState(grid, false, set, isMaximal);
      nSet = set.size();
      doNotOptimize(isMaximal.data());
    });
    run.setItems(static_cast<double>(nSet));
  });
  addAssignCases(suite, nDim, nMI);
}

/// The final set in refinement order (the root first, then the added multi-indices).
inline LvlMIVec refinementOrder(const size_t nDim, const size_t nMI) {
  const SparseGrid grid(rootInstr(nDim));
  SyntheticProfitIndicator indicator;
  return tools::dim_adapt_ref::refine(grid, /*storesZeroCoeffs=*/true, indicator, criteria(nMI))
      .tensorGrids.first;
}

inline std::vector<SparseMIEntry> sparseOf(const LvlMIView mi) {
  std::vector<SparseMIEntry> key;
  for (size_t k = 0; k < mi.size(); k++) {
    if (mi[k] != 0) key.push_back({static_cast<uint32_t>(k), mi[k]});
  }
  return key;
}

/// MISet insertion (incremental coefficients) and neighbour lookups.
inline void addMISetCases(Suite& suite, const size_t nDim, const size_t nMI) {
  suite.addMicro(name("mi_set_insert", nDim, nMI), [=](MicroRun& run) {
    const LvlMIVec order = refinementOrder(nDim, nMI);
    std::vector<std::vector<SparseMIEntry>> keys;
    for (size_t i = 0; i < order.size(); i++) keys.push_back(sparseOf(order[i]));
    run.setItems(static_cast<double>(order.size()));
    run.measure([&]() {
      MISet set(nDim);
      for (const auto& key : keys) set.insert(key, misc::dim_adapt_ref::MIKeyIndex::hashOf(key));
      doNotOptimize(set.coefficients().data());
    });
  });
  suite.addMicro(name("neighbours", nDim, nMI), [=](MicroRun& run) {
    const LvlMIVec order = refinementOrder(nDim, nMI);
    MISet set(nDim);
    size_t nLookups = 0;
    for (size_t i = 0; i < order.size(); i++) {
      const auto key = sparseOf(order[i]);
      set.insert(key, misc::dim_adapt_ref::MIKeyIndex::hashOf(key));
      nLookups += nDim + key.size();
    }
    run.setItems(static_cast<double>(nLookups));
    run.measure([&]() {
      size_t found = 0;
      for (uint32_t idx = 0; idx < set.size(); idx++) {
        const LvlMIView lvls = set.levels(idx);
        for (uint32_t k = 0; k < nDim; k++)
          found += set.findNeighbour(idx, k, lvls[k] + 1) != MISet::NONE;
        for (const SparseMIEntry& e : set.entries(idx))
          found += set.findNeighbour(idx, e.dim, e.lvl - 1) != MISet::NONE;
      }
      doNotOptimize(found);
    });
  });
}

/// Cheap per-point work of a batch item (an exp per point, as the cheap e2e integrands).
inline double pointLoop(const size_t nPoints, const double seed) {
  double sum = 0.0;
  for (size_t i = 0; i < nPoints; i++) sum += std::exp(seed + 1e-6 * static_cast<double>(i));
  return sum;
}

/// A batch of @p nMI tensor grids of @p nPoints points each, serially or in parallel
/// (the structure of tools::dim_adapt_ref::forEachInBatch).
inline void addBatchLoopCases(Suite& suite, const size_t nMI, const size_t nPoints) {
  for (const bool parallel : {false, true}) {
    suite.addMicro("micro/dim_adapt_ref/batch_loop/" +
                       std::string(parallel ? "parallel" : "serial") + "/k" + std::to_string(nMI) +
                       "/p" + std::to_string(nPoints),
                   [=](MicroRun& run) {
                     std::vector<double> out(nMI);
                     run.setItems(static_cast<double>(nMI * nPoints));
                     run.measure([&]() {
                       if (!parallel) {
                         for (size_t i = 0; i < nMI; i++) out[i] = pointLoop(nPoints, 1e-3 * i);
                       } else {
                         tools::parallel::ParallelExceptionCapture exceptions;
#pragma omp parallel
                         {
                           std::optional<int> scratch = exceptions.construct<int>(0);
#pragma omp for schedule(dynamic, 1)
                           for (size_t i = 0; i < nMI; i++) {
                             exceptions.run([&]() { out[i] = pointLoop(nPoints, 1e-3 * i); });
                           }
                         }
                         exceptions.rethrowIfFailed();
                       }
                       doNotOptimize(out.data());
                     });
                   });
  }
}

/// All micro/dim_adapt_ref cases.
inline void addCases(Suite& suite) {
  for (const auto& [nDim, nMI] : {std::pair<size_t, size_t>{10, 4892}, {50, 17794}, {100, 22033}}) {
    addRefineCases(suite, nDim, nMI);
    addPerCallCases(suite, nDim, nMI);
    addMISetCases(suite, nDim, nMI);
  }
  for (const size_t nMI : {2, 8, 32}) {
    for (const size_t nPoints : {32, 128, 512, 2048, 8192}) addBatchLoopCases(suite, nMI, nPoints);
  }
}

}  // namespace dim_adapt_ref_micro
}  // namespace perf
}  // namespace combigrid
}  // namespace sgpp
