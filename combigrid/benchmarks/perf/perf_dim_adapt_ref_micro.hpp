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
 * - refine: SparseGrid::refine from the root grid (engine + the grid's update afterwards; until
 *   WP-119 its assignment);
 * - refine_steps10: the same set grown from the root in 10 refine calls of n/10 multi-indices
 *   each (a user loop; every call starts from the grid of the previous one);
 * - engine: the engine alone (tools::dim_adapt_ref::DimAdaptRefEngine on a copy of the root grid's
 *   closure with its own regular nodes; until WP-119 on the grid, unchanged);
 * - refine_adds_nothing: a refine call that adds nothing on the final grid (state preparation,
 *   indicator over the active multi-indices; the grid stays as it is; until WP-122 named
 *   "reconstruct", until WP-119 with the state reconstruction);
 * - assign_{unsorted,sorted}: the final grid's replacement of its closure (getClosure, then
 *   updateClosureDependentData; until WP-125 assignTensorGrids) with the engine's output order /
 *   the canonical order (difference = the canonical sort; since WP-120 the input is the whole
 *   closure incl. its built index), assign_input_copy: copying the input; assign_grown: the
 *   same with the closure of the grid refined to 90 % of the set grown to the whole set by the
 *   engine (the update after a refinement step: canonical order + appended multi-indices);
 * - closure_insert: inserting the final set into a CTCoeffMIClosure in refinement order
 *   (incremental coefficients and maximal flags included; WP-105's mi_set_insert measured the same
 *   on its MISet); closure_neighbours: forward lookups in every dimension and backward lookups in
 *   every non-zero dimension of every multi-index (WP-105's neighbours);
 * - ct_coeffs_batch: the coefficients of the final set by the closure's batch d sweeps (closure
 *   construction included);
 * - batch_loop/{serial,parallel}: a cheap per-point loop over k tensor grids of p points (cost of
 *   the parallel region of the indicators' batches; run at 16 threads);
 * - dsg_refine, dsg_refine_steps10, dsg_refine_adds_nothing: refine, refine_steps10 and
 *   refine_adds_nothing on a DeltasSparseGrid (engine with call-local regular nodes, then the
 *   grid's update with its delta nodes and canonical re-sort; added with WP-109, whose "before"
 *   snapshot ran the same steps through a subclass, as SparseGridBase::refine does them);
 * - gain/{interp,quad}/<cfg>/n<budget>: a refine call from the root with the interpolation or the
 *   quadrature gain, a cheap Gaussian and maxEvaluations = budget (items: requested points; counter
 *   indicator_ns_per_point); interp_gain_weights/{cc,cheb1}/L<l>: the 1D weights of the
 *   interpolation gain for the levels 0, ..., l of one dimension (items: nodes of all levels);
 * - micro/dsg/index_build/refined/... and micro/dsg/coeff_trie/refined/...: the data of the DSG
 *   quadrature that every closure change discards (misc::DSGQuadIndex: 1D weights in delta order
 *   + misc::CTCoeffTrie) resp. the trie alone, on the DeltasSparseGrid of the final set (WP-109).
 */
#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_interp_gain_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_quad_gain_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/tensor_grid_selection.hpp>
#include <sgpp/combigrid/miscellaneous/ct_coefficient_trie/ct_coefficient_trie.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/deltas_sparse_grid_quadrature_index.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/increment_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/dim_adapt_ref_engine.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/interp_gain_tools.hpp>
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

/// The architecture study's synthetic indicator (see the file documentation), O(d) per MI (dense
/// levels of the context).
class SyntheticProfitIndicator : public DimAdaptRefIndicator {
 public:
  size_t nErrorContributions() const override { return 1; }

  void computeBatch(const DimAdaptRefContext& context, const DimAdaptRefBatch& batch) override {
    for (size_t pos = 0; pos < batch.mis.size(); pos++) {
      double delta = 1.0, newPoints = 1.0;
      const LvlMIView mi = context.closure.getMI(batch.mis[pos]);
      for (size_t k = 0; k < mi.size(); k++) {
        if (mi[k] == 0) continue;
        delta *= std::pow(0.25, static_cast<double>(mi[k]) - 1.0) / static_cast<double>(k + 1);
        newPoints *= static_cast<double>(nNodes(mi[k]) - nNodes(mi[k] - 1));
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

/// A SparseGrid whose closure can be replaced (getClosure, then the update) and that runs the
/// refinement engine on its own closure without the grid's update afterwards (nodes, order).
class AssignableSG : public SparseGrid {
 public:
  using SparseGrid::SparseGrid;
  void assign(CTCoeffMIClosure closure) {
    getClosure() = std::move(closure);
    updateClosureDependentData();
  }
  DimAdaptRefStatistics engineOnly(DimAdaptRefIndicator& indicator,
                                   const DimAdaptRefCriteria& criteria) {
    return runEngine(*this, getClosure(), indicator, criteria);
  }

  /// The engine on @p closure with its own regular nodes (as before WP-122).
  static DimAdaptRefStatistics runEngine(const SparseGridBase& grid, CTCoeffMIClosure& closure,
                                         DimAdaptRefIndicator& indicator,
                                         const DimAdaptRefCriteria& criteria) {
    misc::SGNodeHandler nodes(grid.getNodeCache(), /*deltaNodes=*/false);
    return tools::dim_adapt_ref::DimAdaptRefEngine(grid.getCoreAttributes(), closure, nodes,
                                                   indicator, criteria)
        .run();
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
  suite.addMicro(name("refine_steps10", nDim, nMI), [=](MicroRun& run) {
    const CompleteSGGenInstr genInstr = rootInstr(nDim);
    SyntheticProfitIndicator indicator;
    DimAdaptRefCriteria step = criteria(nMI);
    step.maxTensorGrids = (nMI - 1) / 10;
    size_t nSet = 0;
    run.measure([&]() {
      SparseGrid grid(genInstr);
      for (int call = 0; call < 10; call++) nSet = grid.refine(indicator, step).nMI;
      doNotOptimize(grid.nTG());
    });
    run.setItems(static_cast<double>(nSet));
  });
  suite.addMicro(name("engine", nDim, nMI), [=](MicroRun& run) {
    const SparseGrid grid(rootInstr(nDim));
    SyntheticProfitIndicator indicator;
    size_t nSet = 0;
    run.measure([&]() {
      CTCoeffMIClosure closure = grid.getCTCoeffMIClosure();  // the root: one multi-index
      nSet = AssignableSG::runEngine(grid, closure, indicator, criteria(nMI)).nMI;
      doNotOptimize(closure.getCoefficients().data());
    });
    run.setItems(static_cast<double>(nSet));
  });
}

/// The grid's closure replacement with the engine's output (unsorted) and canonical input (the
/// closure of the final set, its index built).
inline void addAssignCases(Suite& suite, const size_t nDim, const size_t nMI) {
  for (const std::string kind : {"assign_unsorted", "assign_sorted", "assign_input_copy"}) {
    suite.addMicro(name(kind, nDim, nMI), [=](MicroRun& run) {
      AssignableSG grid(rootInstr(nDim));
      SyntheticProfitIndicator indicator;
      grid.engineOnly(indicator, criteria(nMI));
      CTCoeffMIClosure input = grid.getCTCoeffMIClosure();  // in refinement order
      grid.assign(input);
      if (kind == "assign_sorted") input = grid.getCTCoeffMIClosure();
      run.setItems(static_cast<double>(grid.nTG()));
      run.measure([&]() {
        auto copy = input;
        if (kind != "assign_input_copy") grid.assign(std::move(copy));
        doNotOptimize(grid.nTG());
      });
    });
  }
}

/// The grid's update after a refinement step: the closure of the grid refined to 90 % of the set
/// (canonical order), grown by the engine to the whole set (the last 10 % appended), replaces the
/// grid's closure (copying the input included, as in assign_unsorted).
inline void addAssignGrownCase(Suite& suite, const size_t nDim, const size_t nMI) {
  suite.addMicro(name("assign_grown", nDim, nMI), [=](MicroRun& run) {
    AssignableSG grid(rootInstr(nDim));
    SyntheticProfitIndicator indicator;
    grid.refine(indicator, criteria(nMI - nMI / 10));
    CTCoeffMIClosure input = grid.getCTCoeffMIClosure();  // canonical order
    DimAdaptRefCriteria step = criteria(nMI);
    step.maxTensorGrids = nMI - input.size();
    AssignableSG::runEngine(grid, input, indicator, step);  // appends the new multi-indices
    grid.assign(input);
    run.setItems(static_cast<double>(input.size()));
    run.measure([&]() {
      auto copy = input;
      grid.assign(std::move(copy));
      doNotOptimize(grid.nTG());
    });
  });
}

/// Per-call work on the final grid: a call that adds nothing, replacement (with / without the
/// sort).
inline void addPerCallCases(Suite& suite, const size_t nDim, const size_t nMI) {
  suite.addMicro(name("refine_adds_nothing", nDim, nMI), [=](MicroRun& run) {
    SparseGrid grid(rootInstr(nDim));
    SyntheticProfitIndicator indicator;
    grid.refine(indicator, criteria(nMI));
    DimAdaptRefCriteria none = criteria(nMI);
    none.maxTensorGrids = 0;
    DimAdaptRefStatistics stats;
    run.measure([&]() {
      stats = grid.refine(indicator, none);
      doNotOptimize(grid.nTG());
    });
    run.setItems(static_cast<double>(stats.nMI));
    run.setCounter("preparation_ms", 1e3 * stats.preparationSeconds);
    run.setCounter("initial_batch", static_cast<double>(stats.initialBatchSize));
  });
  addAssignCases(suite, nDim, nMI);
  addAssignGrownCase(suite, nDim, nMI);
}

/// The final set in refinement order (the root first, then the added multi-indices).
inline LvlMIVec refinementOrder(const size_t nDim, const size_t nMI) {
  const SparseGrid grid(rootInstr(nDim));
  SyntheticProfitIndicator indicator;
  CTCoeffMIClosure closure = grid.getCTCoeffMIClosure();
  AssignableSG::runEngine(grid, closure, indicator, criteria(nMI));
  return LvlMIVec(closure.getMIs());
}

/// Closure insertion (incremental coefficients, maximal flags) and neighbour lookups.
inline void addClosureCases(Suite& suite, const size_t nDim, const size_t nMI) {
  suite.addMicro(name("closure_insert", nDim, nMI), [=](MicroRun& run) {
    const LvlMIVec order = refinementOrder(nDim, nMI);
    run.setItems(static_cast<double>(order.size()));
    run.measure([&]() {
      CTCoeffMIClosure closure(nDim);
      for (size_t i = 0; i < order.size(); i++) closure.insert(order[i]);
      doNotOptimize(closure.getCoefficients().data());
    });
  });
  suite.addMicro(name("closure_neighbours", nDim, nMI), [=](MicroRun& run) {
    const LvlMIVec order = refinementOrder(nDim, nMI);
    CTCoeffMIClosure closure(nDim);
    size_t nLookups = 0;
    for (size_t i = 0; i < order.size(); i++) {
      closure.insert(order[i]);
      nLookups += nDim + static_cast<size_t>(std::ranges::count_if(
                             order[i], [](const LvlType lvl) { return lvl != 0; }));
    }
    run.setItems(static_cast<double>(nLookups));
    run.measure([&]() {
      size_t found = 0;
      for (size_t idx = 0; idx < closure.size(); idx++) {
        const LvlMIView lvls = closure.getMI(idx);
        for (size_t k = 0; k < nDim; k++) {
          found += closure.forwardNeighbour(idx, k) != CTCoeffMIClosure::NOT_FOUND;
          if (lvls[k] != 0)
            found += closure.backwardNeighbour(idx, k) != CTCoeffMIClosure::NOT_FOUND;
        }
      }
      doNotOptimize(found);
    });
  });
}

/// Coefficients of the final set: the closure's batch d sweeps (closure construction included).
inline void addCTCoeffCases(Suite& suite, const size_t nDim, const size_t nMI) {
  suite.addMicro(name("ct_coeffs_batch", nDim, nMI), [=](MicroRun& run) {
    const LvlMIVec order = refinementOrder(nDim, nMI);
    run.setItems(static_cast<double>(order.size()));
    run.measure([&]() {
      const CTCoeffMIClosure closure(order);
      doNotOptimize(closure.getCoefficients().data());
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
/// (the structure of tools::parallel::forEachWithScratch).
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

/// Whole refine calls on a DeltasSparseGrid (from the root; in 10 steps; a call that adds nothing).
inline void addDSGRefineCases(Suite& suite, const size_t nDim, const size_t nMI) {
  suite.addMicro(name("dsg_refine", nDim, nMI), [=](MicroRun& run) {
    const CompleteSGGenInstr genInstr = rootInstr(nDim);
    SyntheticProfitIndicator indicator;
    DimAdaptRefStatistics stats;
    run.measure([&]() {
      DeltasSparseGrid grid(genInstr);
      stats = grid.refine(indicator, criteria(nMI));
      doNotOptimize(grid.nTG());
    });
    run.setItems(static_cast<double>(stats.nMI));
    run.setCounter("engine_ms", 1e3 * stats.seconds);
  });
  suite.addMicro(name("dsg_refine_steps10", nDim, nMI), [=](MicroRun& run) {
    const CompleteSGGenInstr genInstr = rootInstr(nDim);
    SyntheticProfitIndicator indicator;
    DimAdaptRefCriteria step = criteria(nMI);
    step.maxTensorGrids = (nMI - 1) / 10;
    size_t nSet = 0;
    run.measure([&]() {
      DeltasSparseGrid grid(genInstr);
      for (int call = 0; call < 10; call++) nSet = grid.refine(indicator, step).nMI;
      doNotOptimize(grid.nTG());
    });
    run.setItems(static_cast<double>(nSet));
  });
  suite.addMicro(name("dsg_refine_adds_nothing", nDim, nMI), [=](MicroRun& run) {
    DeltasSparseGrid grid(rootInstr(nDim));
    SyntheticProfitIndicator indicator;
    grid.refine(indicator, criteria(nMI));
    DimAdaptRefCriteria none = criteria(nMI);
    none.maxTensorGrids = 0;
    DimAdaptRefStatistics stats;
    run.measure([&]() {
      stats = grid.refine(indicator, none);
      doNotOptimize(grid.nTG());
    });
    run.setItems(static_cast<double>(stats.nMI));
  });
}

/// The DSG quadrature's data on the DeltasSparseGrid of the final set: index (1D weights + trie)
/// and the trie alone.
inline void addDSGIndexCases(Suite& suite, const size_t nDim, const size_t nMI) {
  const std::string cfg = "/refined/cc/b1/d" + std::to_string(nDim) + "/n" + std::to_string(nMI);
  for (const bool trieOnly : {false, true}) {
    suite.addMicro(std::string(trieOnly ? "micro/dsg/coeff_trie" : "micro/dsg/index_build") + cfg,
                   [=](MicroRun& run) {
                     MIVecSGGenInstr genInstr(refinementOrder(nDim, nMI));
                     configure(genInstr, "cc", 1, unitDomain(nDim));
                     const DeltasSparseGrid dsg(genInstr);
                     run.setItems(static_cast<double>(dsg.nTG(TGSelection::NonZeroCoeff)));
                     run.measure([&]() {
                       if (trieOnly) {
                         const misc::CTCoeffTrie trie(
                             dsg.getTensorGridMIs(TGSelection::NonZeroCoeff),
                             dsg.getCoefficients(TGSelection::NonZeroCoeff));
                         doNotOptimize(trie.leafCoeffs().data());
                       } else {
                         const misc::DSGQuadIndex index(dsg);
                         doNotOptimize(index.coeffTrie().leafCoeffs().data());
                       }
                     });
                   });
  }
}

/// exp(-sum_k a_k^2 (x_k - 0.4)^2), a_k = 4 / (k + 1)^1.5: one exp per evaluation.
inline double gaussian(const base::DataVector& x) {
  double sum = 0.0;
  for (size_t k = 0; k < x.size(); k++) {
    const double a = 16.0 / (static_cast<double>(k + 1) * static_cast<double>(k + 1));
    sum += a / static_cast<double>(k + 1) * (x[k] - 0.4) * (x[k] - 0.4);
  }
  return std::exp(-sum);
}

/// Refinement from the root with a gain indicator.
template <typename Gain>
void addGainCase(Suite& suite, const std::string& kind, const size_t nDim, const size_t budget) {
  suite.addMicro(name("gain/" + kind, nDim, budget), [=](MicroRun& run) {
    const CompleteSGGenInstr genInstr = rootInstr(nDim);
    const SourceFunc func(gaussian);
    DimAdaptRefCriteria budgetOnly;
    budgetOnly.maxBulk = 64;
    budgetOnly.maxEvaluations = budget;
    DimAdaptRefStatistics stats;
    run.measure([&]() {
      Gain gain(func);
      SparseGrid grid(genInstr);
      stats = grid.refine(gain, budgetOnly);
      doNotOptimize(grid.nTG());
    });
    const auto points = static_cast<double>(stats.requestedPoints);
    run.setItems(points);
    run.setCounter("indicator_ns_per_point", 1e9 * stats.indicatorSeconds / points);
    run.setCounter("indicator_mib", static_cast<double>(stats.indicatorMemoryBytes) / 1048576.0);
  });
}

/// The 1D weights of the interpolation gain at its 64 points.
inline void addIncrementWeightCase(Suite& suite, const std::string& nodes, const LvlType maxLvl) {
  suite.addMicro("micro/dim_adapt_ref/interp_gain_weights/" + nodes + "/L" + std::to_string(maxLvl),
                 [=](MicroRun& run) {
                   CompleteSGGenInstr genInstr(maxLvl, 1);
                   configure(genInstr, nodes, 1, unitDomain(1));
                   const SparseGrid grid(genInstr);
                   const auto points = tools::dim_adapt_ref::uniformUnitPoints(64, 1);
                   run.setItems(static_cast<double>(size_t{4} << maxLvl));
                   run.measure([&]() {
                     misc::dim_adapt_ref::IncrementWeightTable table;
                     table.extend(grid.getCoreAttributes(), grid.getSGNodeHandler(), points);
                     doNotOptimize(table.weights(0, maxLvl));
                   });
                 });
}

inline void addGainCases(Suite& suite) {
  for (const auto& [nDim, budget] : {std::pair<size_t, size_t>{10, 200000}, {100, 1000000}}) {
    addGainCase<DimAdaptRefInterpGainIndicator>(suite, "interp", nDim, budget);
    addGainCase<DimAdaptRefQuadGainIndicator>(suite, "quad", nDim, budget);
  }
  for (const LvlType lvl : {3, 6, 7, 8, 9, 10, 12}) addIncrementWeightCase(suite, "cc", lvl);
  for (const LvlType lvl : {3, 6, 7, 8, 9, 10}) addIncrementWeightCase(suite, "cheb1", lvl);
}

/// All micro/dim_adapt_ref cases.
inline void addCases(Suite& suite) {
  for (const auto& [nDim, nMI] : {std::pair<size_t, size_t>{10, 4892}, {50, 17794}, {100, 22033}}) {
    addRefineCases(suite, nDim, nMI);
    addPerCallCases(suite, nDim, nMI);
    addClosureCases(suite, nDim, nMI);
    addCTCoeffCases(suite, nDim, nMI);
    addDSGRefineCases(suite, nDim, nMI);
    addDSGIndexCases(suite, nDim, nMI);
  }
  addGainCases(suite);
  for (const size_t nMI : {2, 8, 32}) {
    for (const size_t nPoints : {32, 128, 512, 2048, 8192}) addBatchLoopCases(suite, nMI, nPoints);
  }
}

}  // namespace dim_adapt_ref_micro
}  // namespace perf
}  // namespace combigrid
}  // namespace sgpp
