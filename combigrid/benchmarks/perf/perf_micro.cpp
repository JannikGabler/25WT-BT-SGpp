// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file perf_micro.cpp
 * @brief Micro-benchmarks of the combigrid performance suite: single internal functions at the
 * hot spots (one tensor grid, one 1D rule, one multi-index set operation, ...).
 *
 * NOT protected: work packages add cases for the spot they optimize and may adapt existing cases
 * when an internal signature changes (the summary must say so). Existing case names keep their
 * meaning; a case whose meaning changes gets a new name.
 *
 * Runs single-threaded by default in perf.py (--threads 1). Each case reports the time per call
 * and, via MicroRun::setItems, the time per item (grid point, node, multi-index, ...).
 *
 * Case names: micro/<area>/<function>/<configuration>. Cases named micro/sol/... are
 * "speed of light" references: minimal hand-written loops for the same task, used to estimate
 * the remaining potential of the spot.
 */

#include <malloc.h>
#include <omp.h>

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <memory>
#include <optional>
#include <random>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/global_caches/clear_global_caches.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/tensor_grid_selection.hpp>
#include <sgpp/combigrid/miscellaneous/ct_coefficient_trie/ct_coefficient_trie.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/deltas_sparse_grid_global_interpolation_index.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/deltas_sparse_grid_linear_interpolation_index.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/generic_dsg_operator_context.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/global_interpolation_context.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/quadrature_context.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/delta_weighted_sum_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/linear_interpolation_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/quadrature_scratch.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_cache/node_line.hpp>
#include <sgpp/combigrid/node_cache/node_line_key.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation_options.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/barycentric_formula.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/linear_interpolation.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/operators/textbook/textbook_global_interpolation.hpp>
#include <sgpp/combigrid/operators/textbook/textbook_linear_interpolation.hpp>
#include <sgpp/combigrid/operators/textbook/textbook_quadrature.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>
#include <sgpp/combigrid/tools/numerics/compensated_sum_tools.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/global_interpolation_tools.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/interpolation_methods/default_methods/barycentric_formula.hpp>
#include <sgpp/combigrid/tools/operators/linear_interpolation/linear_interpolation_tools.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/deltas_sparse_grid_quadrature_tools.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_rules/clenshaw_curtis_weights.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_rules/fejer_first_weights.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_tools.hpp>
#include <sgpp/combigrid/tools/operators/weighted_sum/deltas_sparse_grid_weighted_sum_tools.hpp>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <string>
#include <utility>
#include <vector>

#include "perf_cache.hpp"
#include "perf_cache_proto.hpp"
#include "perf_dim_adapt_ref_micro.hpp"
#include "perf_harness.hpp"
#include "perf_interp_sol.hpp"
#include "perf_problems.hpp"

using sgpp::combigrid::CompleteSGGenInstr;
using sgpp::combigrid::CTCoeffType;
using sgpp::combigrid::DeltasSparseGrid;
using sgpp::combigrid::GPCntType;
using sgpp::combigrid::HyperCubeArea;
using sgpp::combigrid::LvlMIVec;
using sgpp::combigrid::LvlType;
using sgpp::combigrid::NodeCache;
using sgpp::combigrid::NodeFamily;
using sgpp::combigrid::NodeLine;
using sgpp::combigrid::NodeLineKey;
using sgpp::combigrid::SourceFunc;
using sgpp::combigrid::SparseGrid;
using sgpp::combigrid::TensorGrid;
using sgpp::combigrid::TensorGridCTData;
using sgpp::combigrid::TensorGridCTDataView;
using sgpp::combigrid::perf::DataVector;
using sgpp::combigrid::perf::doNotOptimize;
using sgpp::combigrid::perf::MicroRun;
using sgpp::combigrid::perf::Suite;

namespace cg = sgpp::combigrid;
namespace perf = sgpp::combigrid::perf;
namespace sol = sgpp::combigrid::perf::interp_sol;

namespace {

std::string cfg(const std::string& nodes, const LvlType boundary, const size_t nDim,
                const LvlType maxLvl) {
  return nodes + "/b" + std::to_string(boundary) + "/d" + std::to_string(nDim) + "/L" +
         std::to_string(maxLvl);
}

/// Index of the tensor grid with the most grid points.
template <typename Grid>
size_t largestTGIdx(const Grid& grid) {
  size_t largest = 0;
  for (size_t tg = 1; tg < grid.nTG(); tg++) {
    if (grid.getDomainTensorGrid(tg).tensorGrid.nGP() >
        grid.getDomainTensorGrid(largest).tensorGrid.nGP()) {
      largest = tg;
    }
  }
  return largest;
}

/// The tensor grid with the most grid points, with its domain nodes (view into the grid).
template <typename Grid>
TensorGridCTDataView largestDomainTensorGrid(const Grid& grid) {
  return grid.getDomainTensorGrid(largestTGIdx(grid));
}

/// Tensor grids processed by a quadrature case: the largest one, or all (allTGs).
template <typename Grid>
std::vector<TensorGridCTDataView> selectTGs(const Grid& grid, const bool allTGs) {
  if (!allTGs) return {largestDomainTensorGrid(grid)};
  const auto tgs = grid.domainTensorGrids();
  return std::vector<TensorGridCTDataView>(tgs.begin(), tgs.end());
}

/// Output k of the vector integrands: exp(1/2 sum_i s_k x_i) with s_k = 1 + k/64 (output 0 is
/// perf::expSum). The factor inside the sum keeps the compiler from sharing work between outputs:
/// an m-output evaluation costs m scalar evaluations.
double expSumK(const DataVector& x, const size_t k) {
  const double scale = 1.0 + static_cast<double>(k) / 64.0;
  double sum = 0.0;
  for (size_t i = 0; i < x.size(); i++) sum += x[i] * scale;
  return std::exp(0.5 * sum);
}

/// Output k of the vector interpolation targets: perf::cosProd shifted by 0.01 k.
double cosProdK(const DataVector& x, const size_t k) {
  const double shift = 0.01 * static_cast<double>(k);
  double result = 1.0;
  for (size_t i = 0; i < x.size(); i++) {
    result *= std::cos(1.5 * x[i] + 0.2 * static_cast<double>(i) + shift);
  }
  return result;
}

/// Sets the counters bitwise_equal (1 if vec equals scalars bitwise) and max_ulp (largest
/// distance in units in the last place) of a case; reports distances above 16 ulp on stderr.
void compareResults(MicroRun& run, const std::string& name, const std::vector<double>& vec,
                    const std::vector<double>& scalars) {
  double maxUlp = 0.0;
  for (size_t k = 0; k < vec.size(); k++) {
    const int64_t a = std::bit_cast<int64_t>(vec[k]);
    const int64_t b = std::bit_cast<int64_t>(scalars[k]);
    maxUlp = std::max(maxUlp, std::abs(static_cast<double>(a - b)));
  }
  if (maxUlp > 16.0) std::fprintf(stderr, "WARN %s: %.0f ulp\n", name.c_str(), maxUlp);
  run.setCounter("bitwise_equal", (maxUlp == 0.0) ? 1.0 : 0.0);
  run.setCounter("max_ulp", maxUlp);
}

/// Number of grid points of all tensor grids of @p grid.
template <typename Grid>
double sumOfGridPoints(const Grid& grid) {
  double sum = 0.0;
  for (const auto& tgData : grid.domainTensorGrids())
    sum += static_cast<double>(tgData.tensorGrid.nGP());
  return sum;
}

/*******************************************************************************
Complete sparse grid quadrature
*******************************************************************************/

/// WP-05: the whole quadrature() call (1D weights of all tensor grids and the weighted sums), one
/// thread (perf::expSum).
void addQuadOperator(Suite& suite, const std::string& nodes, const LvlType boundary,
                     const size_t nDim, const LvlType maxLvl) {
  suite.addMicro("micro/quad/operator/" + cfg(nodes, boundary, nDim, maxLvl), [=](MicroRun& run) {
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, nodes, boundary, perf::unitDomain(nDim));
    const SparseGrid sg(genInstr);
    const SourceFunc sourceFunc(perf::expSum);

    run.setItems(sumOfGridPoints(sg));
    run.setCounter("nTG", static_cast<double>(sg.nTG()));
    run.measure([&]() { doNotOptimize(cg::quadrature(sourceFunc, sg)); });
  });
}

/// tools::quadrature::processTensorGrid on the largest tensor grid (perf::expSum).
void addProcessTG(Suite& suite, const std::string& nodes, const LvlType boundary, const size_t nDim,
                  const LvlType maxLvl) {
  suite.addMicro("micro/quad/process_tg/" + cfg(nodes, boundary, nDim, maxLvl), [=](MicroRun& run) {
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, nodes, boundary, perf::unitDomain(nDim));
    const SparseGrid sg(genInstr);
    const SourceFunc sourceFunc(perf::expSum);
    const cg::misc::NodeWeightTable weightTable(sg, &cg::tools::quadrature::genWeightsOfFamily);
    const cg::misc::QuadratureContext context{.sparseGrid = sg, .weightTable = weightTable};
    cg::misc::QuadratureScratch scratch(nDim);
    const cg::TensorGridView tg = largestDomainTensorGrid(sg).tensorGrid;

    run.setItems(static_cast<double>(tg.nGP()));
    run.measure([&]() {
      doNotOptimize(cg::tools::quadrature::processTensorGrid(context, sourceFunc, tg, scratch));
    });
  });
}

/// tools::quadrature::processTensorGrid over all tensor grids, serially (regime of many
/// small tensor grids, where per-tensor-grid costs matter).
void addProcessAllTGs(Suite& suite, const std::string& nodes, const LvlType boundary,
                      const size_t nDim, const LvlType maxLvl) {
  suite.addMicro(
      "micro/quad/process_all_tgs/" + cfg(nodes, boundary, nDim, maxLvl), [=](MicroRun& run) {
        CompleteSGGenInstr genInstr(maxLvl, nDim);
        perf::configure(genInstr, nodes, boundary, perf::unitDomain(nDim));
        const SparseGrid sg(genInstr);
        const SourceFunc sourceFunc(perf::expSum);
        const cg::misc::NodeWeightTable weightTable(sg, &cg::tools::quadrature::genWeightsOfFamily);
        const cg::misc::QuadratureContext context{.sparseGrid = sg, .weightTable = weightTable};
        cg::misc::QuadratureScratch scratch(nDim);
        size_t nGP = 0;
        for (const auto& tgData : sg.domainTensorGrids()) nGP += tgData.tensorGrid.nGP();

        run.setItems(static_cast<double>(nGP));
        run.setCounter("nTG", static_cast<double>(sg.nTG()));
        run.measure([&]() {
          double sum = 0.0;
          for (const auto& tgData : sg.domainTensorGrids()) {
            sum += tgData.coefficient * cg::tools::quadrature::processTensorGrid(
                                            context, sourceFunc, tgData.tensorGrid, scratch);
          }
          doNotOptimize(sum);
        });
      });
}

/**
 * WP-61: the serial combination of quadrature() (scalar): tools::numerics::compensatedDotProduct
 * of the coefficients with one estimate per tensor grid, in the order of the tensor grids; ns per
 * tensor grid. The estimates are fixed values (the combination's cost does not depend on them).
 */
void addCompensatedCombination(Suite& suite, const std::string& nodes, const LvlType boundary,
                               const size_t nDim, const LvlType maxLvl) {
  suite.addMicro("micro/quad/compensated_combination/" + cfg(nodes, boundary, nDim, maxLvl),
                 [=](MicroRun& run) {
                   CompleteSGGenInstr genInstr(maxLvl, nDim);
                   perf::configure(genInstr, nodes, boundary, perf::unitDomain(nDim));
                   const SparseGrid sg(genInstr);
                   const size_t nTG = sg.nTG();
                   std::vector<double> estimates(nTG);
                   for (size_t tgIdx = 0; tgIdx < nTG; tgIdx++) {
                     estimates[tgIdx] = 1.0 / static_cast<double>(tgIdx + 1);
                   }

                   run.setItems(static_cast<double>(nTG));
                   run.setCounter("nTG", static_cast<double>(nTG));
                   run.measure([&]() {
                     doNotOptimize(cg::tools::numerics::compensatedDotProduct<double>(
                         sg.getCoefficients(), estimates));
                   });
                 });
}

/**
 * WP-48: the serial combination of quadrature() on a DeltasSparseGrid (scalar): the compensated
 * sum (tools::numerics::compensatedSum) of one value per delta tensor grid, in the order of the
 * delta tensor grids; ns per delta tensor grid. The values are fixed (the cost does not depend on
 * them).
 */
void addDeltaCompensatedCombination(Suite& suite, const std::string& nodes, const LvlType boundary,
                                    const size_t nDim, const LvlType maxLvl) {
  suite.addMicro(
      "micro/dsg/compensated_combination/" + cfg(nodes, boundary, nDim, maxLvl),
      [=](MicroRun& run) {
        CompleteSGGenInstr genInstr(maxLvl, nDim);
        perf::configure(genInstr, nodes, boundary, perf::unitDomain(nDim));
        const DeltasSparseGrid dsg(genInstr);
        const size_t nTG = dsg.nTG();
        std::vector<double> values(nTG);
        for (size_t tgIdx = 0; tgIdx < nTG; tgIdx++) {
          values[tgIdx] = 1.0 / static_cast<double>(tgIdx + 1);
        }

        run.setItems(static_cast<double>(nTG));
        run.setCounter("nTG", static_cast<double>(nTG));
        run.measure([&]() { doNotOptimize(cg::tools::numerics::compensatedSum<double>(values)); });
      });
}

/// WP-48: the whole quadrature() call on a DeltasSparseGrid (perf::expSum, default options: the
/// per-grid data stay in the cross-call cache), one call per sample.
void addDeltaQuadOperator(Suite& suite, const std::string& nodes, const LvlType boundary,
                          const size_t nDim, const LvlType maxLvl) {
  suite.addMicro("micro/dsg/operator/" + cfg(nodes, boundary, nDim, maxLvl), [=](MicroRun& run) {
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, nodes, boundary, perf::unitDomain(nDim));
    const DeltasSparseGrid dsg(genInstr);
    const SourceFunc sourceFunc(perf::expSum);

    run.setItems(sumOfGridPoints(dsg));
    run.setCounter("nTG", static_cast<double>(dsg.nTG()));
    run.measure([&]() { doNotOptimize(cg::quadrature(sourceFunc, dsg)); });
  });
}

/// Tensor grids and context of the vector-valued quadrature cases (addVectorQuad).
struct VectorQuadSetup {
  VectorQuadSetup(const std::string& nodes, const LvlType boundary, const size_t nDim,
                  const LvlType maxLvl, const bool allTGs)
      : genInstr(maxLvl, nDim) {
    perf::configure(genInstr, nodes, boundary, perf::unitDomain(nDim));
    sg.emplace(genInstr);
    weightTable.emplace(*sg, &cg::tools::quadrature::genWeightsOfFamily);
    tgs = selectTGs(*sg, allTGs);
    for (const auto& tgData : tgs) nGP += static_cast<double>(tgData.tensorGrid.nGP());
  }

  cg::misc::QuadratureContext context() const {
    return {.sparseGrid = *sg, .weightTable = *weightTable};
  }

  CompleteSGGenInstr genInstr;
  std::optional<SparseGrid> sg;
  std::optional<cg::misc::NodeWeightTable> weightTable;
  std::vector<TensorGridCTDataView> tgs;  ///< The largest tensor grid or all of them.
  double nGP = 0.0;
};

/**
 * WP-29a: SG quadrature of a vector-valued source function with the production kernels, ns per
 * grid point and output: micro/quad/<kernel>_vec/<cfg>/m<m> (one VectorSourceFunc with the m
 * outputs expSumK) vs. micro/quad/<kernel>_scalar_x_m/<cfg>/m<m> (m scalar runs, one
 * SourceFunc per output); <kernel> = process_tg (largest tensor grid) or process_all_tgs (all,
 * serially, with the combination). Counter max_ulp: vector vs. scalar results per tensor grid.
 */
void addVectorQuad(Suite& suite, const std::string& nodes, const LvlType boundary,
                   const size_t nDim, const LvlType maxLvl, const bool allTGs, const size_t m) {
  const std::string name = cfg(nodes, boundary, nDim, maxLvl) + "/m" + std::to_string(m);
  const std::string kernel = allTGs ? "micro/quad/process_all_tgs" : "micro/quad/process_tg";

  suite.addMicro(kernel + "_scalar_x_m/" + name, [=](MicroRun& run) {
    const VectorQuadSetup s(nodes, boundary, nDim, maxLvl, allTGs);
    const cg::misc::QuadratureContext context = s.context();
    cg::misc::QuadratureScratch scratch(nDim);
    std::vector<SourceFunc> funcs;
    for (size_t k = 0; k < m; k++) {
      funcs.emplace_back([k](const DataVector& x) { return expSumK(x, k); });
    }

    run.setItems(s.nGP * static_cast<double>(m));
    run.measure([&]() {
      for (const SourceFunc& f : funcs) {
        double sum = 0.0;
        for (const auto& tgData : s.tgs) {
          sum += tgData.coefficient *
                 cg::tools::quadrature::processTensorGrid(context, f, tgData.tensorGrid, scratch);
        }
        doNotOptimize(sum);
      }
    });
  });

  suite.addMicro(kernel + "_vec/" + name, [=](MicroRun& run) {
    const VectorQuadSetup s(nodes, boundary, nDim, maxLvl, allTGs);
    const cg::misc::QuadratureContext context = s.context();
    cg::misc::QuadratureScratch scratch(nDim, m);
    const cg::VectorSourceFunc f(
        [](const DataVector& x, std::span<double> out) {
          for (size_t k = 0; k < out.size(); k++) out[k] = expSumK(x, k);
        },
        m);
    std::vector<double> tgResult(m), sum(m);

    // Vector vs. scalar results tensor grid by tensor grid (tensor grid-major, output-minor)
    std::vector<double> vecPerTG, scalarPerTG;
    for (const auto& tgData : s.tgs) {
      cg::tools::quadrature::processTensorGrid(context, f, tgData.tensorGrid, scratch, tgResult);
      vecPerTG.insert(vecPerTG.end(), tgResult.begin(), tgResult.end());
      cg::misc::QuadratureScratch scalarScratch(nDim);
      for (size_t k = 0; k < m; k++) {
        const SourceFunc fk([k](const DataVector& x) { return expSumK(x, k); });
        scalarPerTG.push_back(cg::tools::quadrature::processTensorGrid(
            context, fk, tgData.tensorGrid, scalarScratch));
      }
    }
    compareResults(run, name, vecPerTG, scalarPerTG);

    run.setItems(s.nGP * static_cast<double>(m));
    run.measure([&]() {
      std::fill(sum.begin(), sum.end(), 0.0);
      for (const auto& tgData : s.tgs) {
        cg::tools::quadrature::processTensorGrid(context, f, tgData.tensorGrid, scratch, tgResult);
        for (size_t k = 0; k < m; k++) sum[k] += tgData.coefficient * tgResult[k];
      }
      doNotOptimize(sum.data());
      perf::clobberMemory();
    });
  });
}

/**
 * Speed of light for addProcessTG: the same weighted sum over the same tensor grid with the same
 * integrand call (SourceFunc::evaluate), but with nodes mapped onto the domain once and the
 * tensor-product weight updated per row (dimension 0 fastest).
 */
void addSolQuadTG(Suite& suite, const std::string& nodes, const LvlType boundary, const size_t nDim,
                  const LvlType maxLvl) {
  suite.addMicro("micro/sol/quad_tg/" + cfg(nodes, boundary, nDim, maxLvl), [=](MicroRun& run) {
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, nodes, boundary, perf::unitDomain(nDim));
    const SparseGrid sg(genInstr);
    const SourceFunc sourceFunc(perf::expSum);
    const TensorGridCTData tgData = sg.getUnitTensorGrid(largestTGIdx(sg)).toTensorGridCTData();
    const HyperCubeArea& domain = sg.getCoreAttributes().getDomain();
    const cg::GPMI& nPerDim = tgData.tensorGrid.getGPCntPerDim();

    // Per-dimension nodes on the domain and 1D weights
    std::vector<std::vector<double>> x(nDim), w(nDim);
    for (size_t k = 0; k < nDim; k++) {
      const GPCntType n = nPerDim[k];
      x[k].resize(n);
      w[k].resize(n);
      for (GPCntType i = 0; i < n; i++) {
        x[k][i] = tgData.tensorGrid.nodesInDim(k)[i] * (domain[k].second - domain[k].first) +
                  domain[k].first;
      }
      const bool includeBoundary = tgData.mi[k] >= boundary;
      cg::tools::quadrature::genWeightsOfFamily(
          cg::NodeSet(sg.getCoreAttributes().getNodeFamilyForDim(k), n - (includeBoundary ? 2 : 0),
                      includeBoundary),
          w[k]);
    }

    run.setItems(static_cast<double>(tgData.tensorGrid.nGP()));
    run.measure([&]() {
      std::vector<GPCntType> idx(nDim, 0);
      DataVector gp(nDim);
      for (size_t k = 0; k < nDim; k++) gp[k] = x[k][0];
      double sum = 0.0;
      while (true) {
        double rowWeight = 1.0;
        for (size_t k = 1; k < nDim; k++) rowWeight *= w[k][idx[k]];
        double rowSum = 0.0;
        for (GPCntType i = 0; i < nPerDim[0]; i++) {
          gp[0] = x[0][i];
          rowSum += w[0][i] * sourceFunc.evaluate(gp);
        }
        sum += rowWeight * rowSum;
        size_t k = 1;
        for (; k < nDim; k++) {
          if (++idx[k] < nPerDim[k]) {
            gp[k] = x[k][idx[k]];
            break;
          }
          idx[k] = 0;
          gp[k] = x[k][0];
        }
        if (k >= nDim) break;
      }
      doNotOptimize(sum);
    });
  });
}

/// Iterating all grid points of the largest tensor grid with the mutable range (as quadrature).
void addIterateTG(Suite& suite, const size_t nDim, const LvlType maxLvl) {
  suite.addMicro("micro/tg/iterate_mutable/" + cfg("equi", 0, nDim, maxLvl), [=](MicroRun& run) {
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, "equi", 0, perf::unitDomain(nDim));
    const SparseGrid sg(genInstr);
    const TensorGrid tg = largestDomainTensorGrid(sg).tensorGrid.toTensorGrid();

    run.setItems(static_cast<double>(tg.nGP()));
    run.measure([&]() {
      double sum = 0.0;
      for (auto& [mi, gp] : tg.gridPointsMutable()) sum += gp[0] + static_cast<double>(mi[0]);
      doNotOptimize(sum);
    });
  });
}

/// SourceFunc::evaluateNormalizedInPlace (affine map + std::function call), per point.
void addEvalNormalized(Suite& suite, const size_t nDim) {
  suite.addMicro(
      "micro/sourcefunc/eval_normalized_in_place/d" + std::to_string(nDim), [=](MicroRun& run) {
        const SourceFunc sourceFunc(perf::expSum);
        const HyperCubeArea domain = perf::shiftedDomain(nDim);
        const std::vector<DataVector> points = perf::randomPoints(perf::unitDomain(nDim), 1024, 7);
        DataVector gp(nDim);

        run.setItems(static_cast<double>(points.size()));
        run.measure([&]() {
          double sum = 0.0;
          for (const DataVector& point : points) {
            std::copy(point.begin(), point.end(), gp.begin());
            sum += sourceFunc.evaluateNormalizedInPlace(gp, domain);
          }
          doNotOptimize(sum);
        });
      });
}

/// 1D Clenshaw-Curtis weights (generated once per tensor grid and dimension by quadrature()).
void addCCWeights(Suite& suite, const GPCntType nNodes) {
  suite.addMicro("micro/quadrule/cc_weights/n" + std::to_string(nNodes), [=](MicroRun& run) {
    std::vector<double> weights(nNodes);

    run.setItems(static_cast<double>(nNodes));
    run.measure([&]() {
      cg::tools::quadrature::genClenshawCurtisWeights(weights);
      doNotOptimize(weights.data());
    });
  });
}

/// 1D weights of the first-kind Chebyshev nodes (WP-83), at the node counts of the
/// Clenshaw-Curtis cases: with the boundary nodes ("cheb1": Fejér's first rule of n - 2 nodes plus
/// the closed-form endpoint correction, as used by grids with boundary nodes) or without
/// ("fejer1": Fejér's first rule of n nodes, Bluestein FFT of the next power of two).
void addCheb1Weights(Suite& suite, const GPCntType nNodes, const bool includeBoundary) {
  const std::string name = includeBoundary ? "cheb1_weights" : "fejer1_weights";
  suite.addMicro("micro/quadrule/" + name + "/n" + std::to_string(nNodes), [=](MicroRun& run) {
    std::vector<double> weights(nNodes);

    run.setItems(static_cast<double>(nNodes));
    run.measure([&]() {
      cg::tools::quadrature::genFejerFirstWeights(weights, includeBoundary);
      doNotOptimize(weights.data());
    });
  });
}

/// 1D weights of the levels below a boundary level offset (inner nodes only; WP-84) as the
/// quadrature operators obtain them (the rule of the family for n inner nodes), at the inner node
/// counts 2^(l+1) - 1 of the doubling growth: Fejér's second rule for "cc", the composite Simpson
/// rule without boundary nodes for "equi" (before WP-84: the rules of the nodes with boundary).
void addInnerWeights(Suite& suite, const std::string& nodes, const GPCntType nNodes) {
  suite.addMicro("micro/quadrule/inner_weights/" + nodes + "/n" + std::to_string(nNodes),
                 [=](MicroRun& run) {
                   const cg::NodeFamily family =
                       (nodes == "cc") ? cg::NodeFamily(cg::ClenshawCurtisNodes()) : cg::EquidistantNodes();
                   const cg::QuadRule rule = family->getQuadRule();
                   const cg::NodeSet set(family, nNodes, false);
                   std::vector<double> weights(nNodes);

                   run.setItems(static_cast<double>(nNodes));
                   run.measure([&]() {
                     rule->genWeights(set, weights);
                     doNotOptimize(weights.data());
                   });
                 });
}

/*******************************************************************************
Deltas sparse grid quadrature
*******************************************************************************/

/// tools::dsg_weighted_sum::processDeltaTensorGrid on the largest delta tensor grid.
void addProcessDeltaTG(Suite& suite, const std::string& nodes, const LvlType boundary,
                       const size_t nDim, const LvlType maxLvl) {
  suite.addMicro(
      "micro/dsg/process_delta_tg/" + cfg(nodes, boundary, nDim, maxLvl), [=](MicroRun& run) {
        CompleteSGGenInstr genInstr(maxLvl, nDim);
        perf::configure(genInstr, nodes, boundary, perf::unitDomain(nDim));
        const DeltasSparseGrid dsg(genInstr);
        const SourceFunc sourceFunc(perf::expSum);
        const cg::misc::FlatNestedVec<double, 3> weights1D =
            cg::tools::dsg_quadrature::comp1DWeights(dsg);
        const cg::misc::CTCoeffTrie coeffTrie(dsg.getTensorGridMIs(cg::TGSelection::NonZeroCoeff),
                                              dsg.getCoefficients(cg::TGSelection::NonZeroCoeff));
        const cg::misc::GenericDSGOperatorContext context{
            .deltasSparseGrid = dsg, .weights1D = weights1D, .coeffTrie = coeffTrie};
        cg::misc::DeltaWeightedSumScratch scratch(nDim, dsg.getMaxTGSumOverGPCntsPerDim());
        const TensorGridCTDataView tgData = largestDomainTensorGrid(dsg);

        run.setItems(static_cast<double>(tgData.tensorGrid.nGP()));
        run.measure([&]() {
          doNotOptimize(cg::tools::dsg_weighted_sum::processDeltaTensorGrid(context, sourceFunc,
                                                                            tgData, scratch));
        });
      });
}

/// Preparation of the deltas quadrature: 1D weights in delta order and coefficient trie.
void addDeltaPrep(Suite& suite, const std::string& nodes, const LvlType boundary, const size_t nDim,
                  const LvlType maxLvl) {
  suite.addMicro("micro/dsg/prepare/" + cfg(nodes, boundary, nDim, maxLvl), [=](MicroRun& run) {
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, nodes, boundary, perf::unitDomain(nDim));
    const DeltasSparseGrid dsg(genInstr);

    run.setItems(static_cast<double>(dsg.nTG()));
    run.measure([&]() {
      const cg::misc::FlatNestedVec<double, 3> weights1D =
          cg::tools::dsg_quadrature::comp1DWeights(dsg);
      const cg::misc::CTCoeffTrie coeffTrie(dsg.getTensorGridMIs(cg::TGSelection::NonZeroCoeff),
                                            dsg.getCoefficients(cg::TGSelection::NonZeroCoeff));
      doNotOptimize(weights1D.flat().data());
      doNotOptimize(coeffTrie.leafCoeffs().data());
    });
  });
}

/// tools::dsg_weighted_sum::compSubTrie (the per-delta-tensor-grid trie work) for every
/// @p stride -th delta tensor grid (all of them take minutes at d20).
void addSubTries(Suite& suite, const std::string& nodes, const LvlType boundary, const size_t nDim,
                 const LvlType maxLvl, const size_t stride) {
  suite.addMicro(
      "micro/dsg/sub_tries/" + cfg(nodes, boundary, nDim, maxLvl) + "/s" + std::to_string(stride),
      [=](MicroRun& run) {
        CompleteSGGenInstr genInstr(maxLvl, nDim);
        perf::configure(genInstr, nodes, boundary, perf::unitDomain(nDim));
        const DeltasSparseGrid dsg(genInstr);
        const cg::misc::FlatNestedVec<double, 3> weights1D =
            cg::tools::dsg_quadrature::comp1DWeights(dsg);
        const cg::misc::CTCoeffTrie coeffTrie(dsg.getTensorGridMIs(cg::TGSelection::NonZeroCoeff),
                                              dsg.getCoefficients(cg::TGSelection::NonZeroCoeff));
        const cg::misc::GenericDSGOperatorContext context{
            .deltasSparseGrid = dsg, .weights1D = weights1D, .coeffTrie = coeffTrie};
        cg::misc::DeltaWeightedSumScratch scratch(nDim, dsg.getMaxTGSumOverGPCntsPerDim());

        run.setItems(static_cast<double>((dsg.nTG() + stride - 1) / stride));
        run.measure([&]() {
          size_t nNodes = 0;
          for (size_t tg = 0; tg < dsg.nTG(); tg += stride) {
            cg::tools::dsg_weighted_sum::compSubTrie(context, dsg.getDomainTensorGrid(tg).mi,
                                                     scratch);
            nNodes += scratch.trieNodes[0].size();
          }
          doNotOptimize(nNodes);
        });
      });
}

/// tools::dsg_weighted_sum::processDeltaTensorGrid (sub-trie, global weights, integrand
/// perf::expSum) for every @p stride -th delta tensor grid: the whole per-delta-tensor-grid work
/// of the operator at 1 thread, as opposed to process_delta_tg on the largest grid only.
/// @p constant: micro/dsg/row_loop/...: the same with a constant integrand, i.e. the row loop
/// (global weights, grid points, sub-tries) plus the call of the source function only.
void addProcessDeltaTGs(Suite& suite, const std::string& nodes, const LvlType boundary,
                        const size_t nDim, const LvlType maxLvl, const size_t stride,
                        const bool constant = false) {
  suite.addMicro(
      std::string(constant ? "micro/dsg/row_loop/" : "micro/dsg/process_delta_tgs/") +
          cfg(nodes, boundary, nDim, maxLvl) + "/s" + std::to_string(stride),
      [=](MicroRun& run) {
        CompleteSGGenInstr genInstr(maxLvl, nDim);
        perf::configure(genInstr, nodes, boundary, perf::unitDomain(nDim));
        const DeltasSparseGrid dsg(genInstr);
        const SourceFunc sourceFunc =
            constant ? SourceFunc([](const DataVector&) { return 1.0; }) : SourceFunc(perf::expSum);
        const cg::misc::FlatNestedVec<double, 3> weights1D =
            cg::tools::dsg_quadrature::comp1DWeights(dsg);
        const cg::misc::CTCoeffTrie coeffTrie(dsg.getTensorGridMIs(cg::TGSelection::NonZeroCoeff),
                                              dsg.getCoefficients(cg::TGSelection::NonZeroCoeff));
        const cg::misc::GenericDSGOperatorContext context{
            .deltasSparseGrid = dsg, .weights1D = weights1D, .coeffTrie = coeffTrie};
        cg::misc::DeltaWeightedSumScratch scratch(nDim, dsg.getMaxTGSumOverGPCntsPerDim());

        size_t nGP = 0;
        for (size_t tg = 0; tg < dsg.nTG(); tg += stride) {
          nGP += dsg.getDomainTensorGrid(tg).tensorGrid.nGP();
        }
        run.setItems(static_cast<double>(nGP));
        run.measure([&]() {
          double result = 0.0;
          for (size_t tg = 0; tg < dsg.nTG(); tg += stride) {
            result += cg::tools::dsg_weighted_sum::processDeltaTensorGrid(
                context, sourceFunc, dsg.getDomainTensorGrid(tg), scratch);
          }
          doNotOptimize(result);
        });
      });
}

/// Delta tensor grids and context of the vector-valued DSG quadrature cases (addVectorDeltaQuad).
struct VectorDeltaQuadSetup {
  /// @p stride 0: the largest delta tensor grid; else every @p stride -th one.
  VectorDeltaQuadSetup(const std::string& nodes, const LvlType boundary, const size_t nDim,
                       const LvlType maxLvl, const size_t stride)
      : genInstr(maxLvl, nDim) {
    perf::configure(genInstr, nodes, boundary, perf::unitDomain(nDim));
    dsg.emplace(genInstr);
    weights1D.emplace(cg::tools::dsg_quadrature::comp1DWeights(*dsg));
    coeffTrie.emplace(dsg->getTensorGridMIs(cg::TGSelection::NonZeroCoeff),
                      dsg->getCoefficients(cg::TGSelection::NonZeroCoeff));
    if (stride == 0) {
      tgs.push_back(largestDomainTensorGrid(*dsg));
    } else {
      for (size_t tg = 0; tg < dsg->nTG(); tg += stride)
        tgs.push_back(dsg->getDomainTensorGrid(tg));
    }
    for (const auto& tgData : tgs) nGP += static_cast<double>(tgData.tensorGrid.nGP());
  }

  cg::misc::GenericDSGOperatorContext context() const {
    return {.deltasSparseGrid = *dsg, .weights1D = *weights1D, .coeffTrie = *coeffTrie};
  }

  CompleteSGGenInstr genInstr;
  std::optional<DeltasSparseGrid> dsg;
  std::optional<cg::misc::FlatNestedVec<double, 3>> weights1D;
  std::optional<cg::misc::CTCoeffTrie> coeffTrie;
  std::vector<TensorGridCTDataView> tgs;
  double nGP = 0.0;
};

/**
 * WP-29b: DSG quadrature of a vector-valued source function with the production kernels, ns per
 * grid point and output: micro/dsg/<kernel>_vec/<cfg>/m<m> (one VectorSourceFunc with the m
 * outputs expSumK) vs. micro/dsg/<kernel>_scalar_x_m/<cfg>/m<m> (m scalar runs, one
 * SourceFunc per output); <kernel> = process_delta_tg (largest delta tensor grid, @p stride 0) or
 * process_delta_tgs (every @p stride -th one, cfg suffix /s<stride>: incl. the sub-tries, which
 * the vector run builds once for all outputs). Counter max_ulp: vector vs. scalar results per
 * delta tensor grid.
 */
void addVectorDeltaQuad(Suite& suite, const std::string& nodes, const LvlType boundary,
                        const size_t nDim, const LvlType maxLvl, const size_t stride,
                        const size_t m) {
  const std::string name = cfg(nodes, boundary, nDim, maxLvl) +
                           (stride == 0 ? "" : "/s" + std::to_string(stride)) + "/m" +
                           std::to_string(m);
  const std::string kernel =
      stride == 0 ? "micro/dsg/process_delta_tg" : "micro/dsg/process_delta_tgs";

  suite.addMicro(kernel + "_scalar_x_m/" + name, [=](MicroRun& run) {
    const VectorDeltaQuadSetup s(nodes, boundary, nDim, maxLvl, stride);
    const cg::misc::GenericDSGOperatorContext context = s.context();
    cg::misc::DeltaWeightedSumScratch scratch(nDim, s.dsg->getMaxTGSumOverGPCntsPerDim());
    std::vector<SourceFunc> funcs;
    for (size_t k = 0; k < m; k++) {
      funcs.emplace_back([k](const DataVector& x) { return expSumK(x, k); });
    }

    run.setItems(s.nGP * static_cast<double>(m));
    run.measure([&]() {
      for (const SourceFunc& f : funcs) {
        double sum = 0.0;
        for (const auto& tgData : s.tgs) {
          sum += cg::tools::dsg_weighted_sum::processDeltaTensorGrid(context, f, tgData, scratch);
        }
        doNotOptimize(sum);
      }
    });
  });

  suite.addMicro(kernel + "_vec/" + name, [=](MicroRun& run) {
    const VectorDeltaQuadSetup s(nodes, boundary, nDim, maxLvl, stride);
    const cg::misc::GenericDSGOperatorContext context = s.context();
    cg::misc::DeltaWeightedSumScratch scratch(nDim, s.dsg->getMaxTGSumOverGPCntsPerDim(), m);
    const cg::VectorSourceFunc f(
        [](const DataVector& x, std::span<double> out) {
          for (size_t k = 0; k < out.size(); k++) out[k] = expSumK(x, k);
        },
        m);
    std::vector<double> tgResult(m), sum(m);

    // Vector vs. scalar results delta tensor grid by delta tensor grid (grid-major, output-minor)
    std::vector<double> vecPerTG, scalarPerTG;
    cg::misc::DeltaWeightedSumScratch scalarScratch(nDim, s.dsg->getMaxTGSumOverGPCntsPerDim());
    for (const auto& tgData : s.tgs) {
      cg::tools::dsg_weighted_sum::processDeltaTensorGrid(context, f, tgData, scratch, tgResult);
      vecPerTG.insert(vecPerTG.end(), tgResult.begin(), tgResult.end());
      for (size_t k = 0; k < m; k++) {
        const SourceFunc fk([k](const DataVector& x) { return expSumK(x, k); });
        scalarPerTG.push_back(cg::tools::dsg_weighted_sum::processDeltaTensorGrid(
            context, fk, tgData, scalarScratch));
      }
    }
    compareResults(run, name, vecPerTG, scalarPerTG);

    run.setItems(s.nGP * static_cast<double>(m));
    run.measure([&]() {
      std::fill(sum.begin(), sum.end(), 0.0);
      for (const auto& tgData : s.tgs) {
        cg::tools::dsg_weighted_sum::processDeltaTensorGrid(context, f, tgData, scratch, tgResult);
        for (size_t k = 0; k < m; k++) sum[k] += tgResult[k];
      }
      doNotOptimize(sum.data());
      perf::clobberMemory();
    });
  });
}

/*******************************************************************************
Interpolation
*******************************************************************************/

/// global_interpolation::interpolate on the largest tensor grid (perf::cosProd).
void addInterpTG(Suite& suite, const std::string& nodes, const size_t nDim, const LvlType maxLvl) {
  suite.addMicro("micro/interp/global_tg/" + cfg(nodes, 0, nDim, maxLvl), [=](MicroRun& run) {
    const HyperCubeArea domain = perf::shiftedDomain(nDim);
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, nodes, 0, domain);
    const SparseGrid sg(genInstr);
    const SourceFunc sourceFunc(perf::cosProd);
    const DataVector point = perf::randomPoints(domain, 1, 99)[0];
    const DataVector normPoint = cg::tools::normalizeDataVector(point, domain);
    const TensorGridCTDataView tgData = largestDomainTensorGrid(sg);
    const cg::TensorGridView unitTG = sg.getUnitTensorGrid(largestTGIdx(sg)).tensorGrid;
    const cg::misc::GlobalInterpContext methods(sg);

    run.setItems(static_cast<double>(tgData.tensorGrid.nGP()));
    run.measure([&]() {
      doNotOptimize(cg::tools::global_interpolation::processTensorGrid(
          sourceFunc, normPoint, tgData.tensorGrid, unitTG, methods));
    });
  });
}

/**
 * The complete global interpolation operator interpolate on a SparseGrid at one query point
 * (perf::cosProd on the shifted domain, boundary level offset 0; items = grid points of all
 * tensor grids). Control case of the deltas sparse grid operator micro/interp/dsg/...
 */
void addGlobalSGOperator(Suite& suite, const std::string& nodes, const size_t nDim,
                         const LvlType maxLvl) {
  suite.addMicro("micro/interp/sg/" + cfg(nodes, 0, nDim, maxLvl), [=](MicroRun& run) {
    const HyperCubeArea domain = perf::shiftedDomain(nDim);
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, nodes, 0, domain);
    const SparseGrid sg(genInstr);
    const SourceFunc sourceFunc(perf::cosProd);
    const DataVector point = perf::randomPoints(domain, 1, 97)[0];

    run.setItems(sumOfGridPoints(sg));
    run.measure([&]() { doNotOptimize(sgpp::combigrid::interpolate(sourceFunc, point, sg)); });
  });
}

/**
 * One call of the global interpolation operator without data kept by earlier calls (the grid exists
 * and holds its nodes): micro/interp/sg_cold and micro/interp/dsg_cold clear the process-wide
 * caches (clearGlobalCaches) before every call, micro/interp/sg_fresh_table and
 * micro/interp/dsg_fresh_index do not; no operator reuses data kept on the grid. Counterparts of
 * micro/interp/sg and micro/interp/dsg (repeated calls) on small grids.
 */
void addGlobalOperatorFirstCall(Suite& suite, const std::string& nodes, const size_t nDim,
                                const LvlType maxLvl) {
  const auto add = [&](const std::string& kind, const bool deltas, const bool clear) {
    suite.addMicro("micro/interp/" + kind + "/" + cfg(nodes, 0, nDim, maxLvl), [=](MicroRun& run) {
      const HyperCubeArea domain = perf::shiftedDomain(nDim);
      CompleteSGGenInstr genInstr(maxLvl, nDim);
      perf::configure(genInstr, nodes, 0, domain);
      const SparseGrid sg(genInstr);
      const SourceFunc sourceFunc(perf::cosProd);
      const DataVector point = perf::randomPoints(domain, 1, 97)[0];
      run.setItems(sumOfGridPoints(sg));
      if (deltas) {
        const DeltasSparseGrid dsg(genInstr);
        const cg::GlobalInterpolationOptions options{.useCrossCallOperatorDataCache = false};
        run.measure([&]() {
          if (clear) cg::clearGlobalCaches();
          doNotOptimize(cg::interpolate(sourceFunc, point, dsg, options));
        });
      } else {
        const cg::GlobalInterpolationOptions options{.useCrossCallOperatorDataCache = false};
        run.measure([&]() {
          if (clear) cg::clearGlobalCaches();
          doNotOptimize(cg::interpolate(sourceFunc, point, sg, options));
        });
      }
    });
  };
  add("sg_cold", false, true);
  add("sg_fresh_table", false, false);
  if (nodes != "cheb1") {  // not nested
    add("dsg_cold", true, true);
    add("dsg_fresh_index", true, false);
  }
}

/**
 * The 1D basis values of one query point on every tensor grid of a SparseGrid, as the global
 * interpolation operator computes them per tensor grid before its row loop
 * (global_interpolation::fillBasisValues: one InterpolationMethod::basisValues call per tensor
 * grid and dimension; items = sum over the tensor grids of their nodes per dimension). Isolates
 * the per-call node handling of the operator (shifted domain, boundary level offset 0).
 */
void addSGBasisValues(Suite& suite, const std::string& nodes, const size_t nDim,
                      const LvlType maxLvl) {
  suite.addMicro("micro/interp/basis_values_sg/" + cfg(nodes, 0, nDim, maxLvl), [=](MicroRun& run) {
    const HyperCubeArea domain = perf::shiftedDomain(nDim);
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, nodes, 0, domain);
    const SparseGrid sg(genInstr);
    const DataVector point = perf::randomPoints(domain, 1, 97)[0];
    const DataVector normPoint = cg::tools::normalizeDataVector(point, domain);
    std::vector<cg::TensorGridView> unitTGs;
    size_t maxSum = 0;
    double items = 0.0;
    for (size_t i = 0; i < sg.nTG(); i++) {
      unitTGs.push_back(sg.getUnitTensorGrid(i).tensorGrid);
      maxSum = std::max<size_t>(maxSum, unitTGs.back().sumOfGPCntsPerDim());
      items += static_cast<double>(unitTGs.back().sumOfGPCntsPerDim());
    }
    cg::misc::GlobalInterpScratch scratch(nDim, maxSum);
    const cg::misc::GlobalInterpContext methods(sg);

    run.setItems(items);
    run.measure([&]() {
      for (const cg::TensorGridView& unitTG : unitTGs) {
        cg::tools::global_interpolation::fillBasisValues(normPoint, unitTG, methods, scratch);
        doNotOptimize(scratch.basisValues.data());
      }
      perf::clobberMemory();
    });
  });
}

/**
 * One 1D barycentric interpolation, weights included (generic formula: cheb1 nodes, O(n^2) weights
 * from the nodes; optimized: cc nodes with boundary, closed-form weights): the weights
 * (InterpolationMethodBase::genWeights), the basis values and their dot product with the values.
 */
void addBarycentric1D(Suite& suite, const bool optimized, const GPCntType nNodes) {
  suite.addMicro(
      std::string("micro/interp/barycentric_1d/") + (optimized ? "opt_cc" : "generic") + "/n" +
          std::to_string(nNodes),
      [=](MicroRun& run) {
        const cg::NodeFamily nodeFamily = perf::nodeFamilyByName(optimized ? "cc" : "cheb1");
        const cg::InterpolationMethod method =
            optimized ? nodeFamily->getInterpolationMethod()
                      : cg::InterpolationMethod(cg::global_interpolation::BarycentricFormula());
        const cg::NodeSet set(nodeFamily, nNodes - (optimized ? 2 : 0), optimized);
        const std::span<const double> nodes = set.nodes();
        std::vector<double> values(nNodes), weights(nNodes), basis(nNodes);
        for (GPCntType i = 0; i < nNodes; i++) values[i] = std::cos(3.0 * nodes[i]);

        run.setItems(static_cast<double>(nNodes));
        run.measure([&]() {
          method->genWeights(set, weights);
          method->basisValues(0.3141, nodes, weights, basis);
          double sum = 0.0;
          for (GPCntType i = 0; i < nNodes; i++) sum += basis[i] * values[i];
          doNotOptimize(sum);
        });
      });
}

/// linear_interpolation::interpolate on the largest tensor grid (2^d corners).
void addLinearTG(Suite& suite, const size_t nDim, const LvlType maxLvl) {
  suite.addMicro("micro/interplin/tg/" + cfg("equi", 1, nDim, maxLvl), [=](MicroRun& run) {
    const HyperCubeArea domain = perf::shiftedDomain(nDim);
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, "equi", 1, domain);
    const SparseGrid sg(genInstr);
    const SourceFunc sourceFunc(perf::cosProd);
    const DataVector point = perf::randomPoints(domain, 1, 98)[0];
    const DataVector normPoint = cg::tools::normalizeDataVector(point, domain);
    const cg::TensorGridView unitTG = sg.getUnitTensorGrid(largestTGIdx(sg)).tensorGrid;
    cg::misc::LinInterpScratch scratch(nDim);

    run.setItems(std::pow(2.0, static_cast<double>(nDim)));
    run.measure([&]() {
      doNotOptimize(cg::tools::lin_interpolation::processTensorGrid(
          sourceFunc, normPoint, unitTG, sg.getCoreAttributes(), scratch));
    });
  });
}

/**
 * The complete linear interpolation operator interpolateLinear on a SparseGrid at one query point
 * (the micro/interplin/tg configurations; 2^d corners per tensor grid, items = corners of all
 * tensor grids). Control case of the deltas sparse grid operator micro/interplin/dsg/...
 */
void addLinearSGOperator(Suite& suite, const size_t nDim, const LvlType maxLvl) {
  suite.addMicro("micro/interplin/sg/" + cfg("equi", 1, nDim, maxLvl), [=](MicroRun& run) {
    const HyperCubeArea domain = perf::shiftedDomain(nDim);
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, "equi", 1, domain);
    const SparseGrid sg(genInstr);
    const SourceFunc sourceFunc(perf::cosProd);
    const DataVector point = perf::randomPoints(domain, 1, 98)[0];

    run.setItems(static_cast<double>(sg.nTG()) * std::pow(2.0, static_cast<double>(nDim)));
    run.measure(
        [&]() { doNotOptimize(sgpp::combigrid::interpolateLinear(sourceFunc, point, sg)); });
  });
}

/**
 * Speed of light for addInterpTG (perf_interp_sol.hpp): the same source-function calls and 1D
 * rules on the same tensor grid and point, with the nodes mapped onto the domain once, grid
 * points assembled incrementally and scratch reused; integrandOnly: the source-function calls
 * alone (sum of the values).
 */
void addSolInterpTG(Suite& suite, const std::string& nodes, const size_t nDim, const LvlType maxLvl,
                    const bool integrandOnly) {
  const std::string kind = integrandOnly ? "interp_tg_integrand/" : "interp_tg/";
  suite.addMicro("micro/sol/" + kind + cfg(nodes, 0, nDim, maxLvl), [=](MicroRun& run) {
    const HyperCubeArea domain = perf::shiftedDomain(nDim);
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, nodes, 0, domain);
    const SparseGrid sg(genInstr);
    const SourceFunc sourceFunc(perf::cosProd);
    const DataVector point = perf::randomPoints(domain, 1, 99)[0];
    const DataVector normPoint = cg::tools::normalizeDataVector(point, domain);
    const TensorGrid tg = sg.getUnitTensorGrid(largestTGIdx(sg)).tensorGrid.toTensorGrid();
    sol::NodesPerDim unit, mapped;
    sol::tgNodes(tg, domain, unit, mapped);
    const sol::ProductionRule rule(sg.getCoreAttributes(), unit,
                                   sg.getUnitTensorGrid(largestTGIdx(sg)).mi);
    sol::GlobalScratch scratch(nDim);

    run.setItems(static_cast<double>(tg.nGP()));
    if (integrandOnly) {
      run.measure([&]() {
        double sum = 0.0;
        sol::forEachValue(sourceFunc, mapped, scratch, [&](size_t, const double v) { sum += v; });
        doNotOptimize(sum);
      });
    } else {
      run.measure([&]() {
        doNotOptimize(
            sol::globalKernelTG(sourceFunc, unit, mapped, rule, tg.nGP(), normPoint, scratch));
      });
    }
  });
}

/**
 * Speed of light for addBarycentric1D (generic formula): the weights computed once in the setup,
 * O(n) per call (the formula of BarycentricFormula without the weights and without the
 * trivial-result scan).
 */
void addSolBarycentricCached(Suite& suite, const GPCntType nNodes) {
  suite.addMicro("micro/sol/barycentric_1d/generic_cached_weights/n" + std::to_string(nNodes),
                 [=](MicroRun& run) {
                   const cg::NodeFamily nodeFamily = perf::nodeFamilyByName("cheb1");
                   const DataVector nodesVec = nodeFamily->genNodes(nNodes, false);
                   const std::vector<double> x(nodesVec.begin(), nodesVec.end());
                   std::vector<double> w(nNodes);
                   cg::tools::genBarycentricWeights(x, w);
                   std::vector<double> values(nNodes);
                   for (GPCntType i = 0; i < nNodes; i++) values[i] = std::cos(3.0 * x[i]);

                   run.setItems(static_cast<double>(nNodes));
                   run.measure([&]() {
                     double numerator = 0.0, denominator = 0.0;
                     for (GPCntType i = 0; i < nNodes; i++) {
                       const double factor = w[i] / (0.3141 - x[i]);
                       numerator += factor * values[i];
                       denominator += factor;
                     }
                     doNotOptimize(numerator / denominator);
                   });
                 });
}

/**
 * Speed of light for addLinearTG (perf_interp_sol.hpp): the same 2^d source-function calls,
 * corners in Gray-code order, weights from a table built by doubling; integrandOnly: the
 * source-function calls alone (bracketing and mapping of the neighbors included).
 */
void addSolLinearTG(Suite& suite, const size_t nDim, const LvlType maxLvl,
                    const bool integrandOnly) {
  const std::string kind = integrandOnly ? "interplin_tg_integrand/" : "interplin_tg/";
  suite.addMicro("micro/sol/" + kind + cfg("equi", 1, nDim, maxLvl), [=](MicroRun& run) {
    const HyperCubeArea domain = perf::shiftedDomain(nDim);
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, "equi", 1, domain);
    const SparseGrid sg(genInstr);
    const SourceFunc sourceFunc(perf::cosProd);
    const DataVector point = perf::randomPoints(domain, 1, 98)[0];
    const DataVector normPoint = cg::tools::normalizeDataVector(point, domain);
    const TensorGrid tg = sg.getUnitTensorGrid(largestTGIdx(sg)).tensorGrid.toTensorGrid();
    sol::LinScratch scratch(nDim);

    run.setItems(std::pow(2.0, static_cast<double>(nDim)));
    run.measure([&]() {
      doNotOptimize(
          sol::linearKernelTG(sourceFunc, tg, normPoint, domain, !integrandOnly, scratch));
    });
  });
}

/// The m scalar functions cosProdK(., k) and the VectorSourceFunc of all of them.
std::vector<SourceFunc> cosProdScalarFuncs(const size_t m) {
  std::vector<SourceFunc> funcs;
  for (size_t k = 0; k < m; k++) {
    funcs.emplace_back([k](const DataVector& x) { return cosProdK(x, k); });
  }
  return funcs;
}

cg::VectorSourceFunc cosProdVectorFunc(const size_t m) {
  return cg::VectorSourceFunc(
      [](const DataVector& x, std::span<double> out) {
        for (size_t k = 0; k < out.size(); k++) out[k] = cosProdK(x, k);
      },
      m);
}

/**
 * The linear interpolation operator interpolateLinear on a DeltasSparseGrid (every distinct corner
 * evaluated once) at the query point of addLinearSGOperator (items: corners of all combination
 * tensor grids, as there); m > 0: a VectorSourceFunc with m outputs (micro/interplin/dsg_vec, with
 * the SparseGrid operator as micro/interplin/sg_vec).
 */
void addLinearDSGOperator(Suite& suite, const size_t nDim, const LvlType maxLvl, const size_t m) {
  const std::string suffix = m == 0 ? "" : "/m" + std::to_string(m);
  for (const bool deltas : {false, true}) {
    if (!deltas && m == 0) continue;  // micro/interplin/sg (addLinearSGOperator)
    const std::string kind = std::string(deltas ? "dsg" : "sg") + (m == 0 ? "/" : "_vec/");
    suite.addMicro(
        "micro/interplin/" + kind + cfg("equi", 1, nDim, maxLvl) + suffix, [=](MicroRun& run) {
          const HyperCubeArea domain = perf::shiftedDomain(nDim);
          CompleteSGGenInstr genInstr(maxLvl, nDim);
          perf::configure(genInstr, "equi", 1, domain);
          const SparseGrid sg(genInstr);
          const DeltasSparseGrid dsg(genInstr);
          const SourceFunc sourceFunc(perf::cosProd);
          const cg::VectorSourceFunc vecFunc = cosProdVectorFunc(std::max<size_t>(m, 1));
          const DataVector point = perf::randomPoints(domain, 1, 98)[0];
          std::vector<double> out(m);

          run.setItems(static_cast<double>(sg.nTG()) * std::pow(2.0, static_cast<double>(nDim)));
          run.measure([&]() {
            if (m == 0) {
              doNotOptimize(cg::interpolateLinear(sourceFunc, point, dsg));
            } else if (deltas) {
              cg::interpolateLinear(vecFunc, point, dsg, out);
              doNotOptimize(out[0]);
            } else {
              cg::interpolateLinear(vecFunc, point, sg, out);
              doNotOptimize(out[0]);
            }
          });
        });
  }
}

/**
 * The global interpolation operator interpolate on a DeltasSparseGrid (every grid point evaluated
 * once, weighted with its global weight) at the query point of addGlobalSGOperator (items: grid
 * points of all tensor grids of the SparseGrid, as there); m > 0: a VectorSourceFunc with m
 * outputs (micro/interp/dsg_vec, with the SparseGrid operator as micro/interp/sg_vec).
 */
void addGlobalDSGOperator(Suite& suite, const std::string& nodes, const size_t nDim,
                          const LvlType maxLvl, const size_t m) {
  const std::string suffix = m == 0 ? "" : "/m" + std::to_string(m);
  for (const bool deltas : {false, true}) {
    if (!deltas && m == 0) continue;  // micro/interp/sg (addGlobalSGOperator)
    const std::string kind = std::string(deltas ? "dsg" : "sg") + (m == 0 ? "/" : "_vec/");
    suite.addMicro("micro/interp/" + kind + cfg(nodes, 0, nDim, maxLvl) + suffix,
                   [=](MicroRun& run) {
                     const HyperCubeArea domain = perf::shiftedDomain(nDim);
                     CompleteSGGenInstr genInstr(maxLvl, nDim);
                     perf::configure(genInstr, nodes, 0, domain);
                     const SparseGrid sg(genInstr);
                     const DeltasSparseGrid dsg(genInstr);
                     const SourceFunc sourceFunc(perf::cosProd);
                     const cg::VectorSourceFunc vecFunc = cosProdVectorFunc(std::max<size_t>(m, 1));
                     const DataVector point = perf::randomPoints(domain, 1, 97)[0];
                     std::vector<double> out(m);

                     run.setItems(sumOfGridPoints(sg));
                     run.measure([&]() {
                       if (m == 0) {
                         doNotOptimize(cg::interpolate(sourceFunc, point, dsg));
                       } else if (deltas) {
                         cg::interpolate(vecFunc, point, dsg, out);
                         doNotOptimize(out[0]);
                       } else {
                         cg::interpolate(vecFunc, point, sg, out);
                         doNotOptimize(out[0]);
                       }
                     });
                   });
  }
}

/// Sparse grid, query point and largest tensor grid of the vector-valued interpolation cases.
struct VectorInterpSetup {
  VectorInterpSetup(const std::string& nodes, const LvlType boundary, const size_t nDim,
                    const LvlType maxLvl, const unsigned seed)
      : domain(perf::shiftedDomain(nDim)), genInstr(maxLvl, nDim) {
    perf::configure(genInstr, nodes, boundary, domain);
    sg.emplace(genInstr);
    const DataVector point = perf::randomPoints(domain, 1, seed)[0];
    normPoint = cg::tools::normalizeDataVector(point, domain);
    tg.emplace(largestDomainTensorGrid(*sg).tensorGrid);
    unitTG.emplace(sg->getUnitTensorGrid(largestTGIdx(*sg)).tensorGrid);
  }

  HyperCubeArea domain;
  CompleteSGGenInstr genInstr;
  std::optional<SparseGrid> sg;
  DataVector normPoint;
  std::optional<cg::TensorGridView> tg;      ///< The largest tensor grid (nodes on the domain).
  std::optional<cg::TensorGridView> unitTG;  ///< The same with its nodes on the unit interval.
};

/**
 * WP-29c: global interpolation of a vector-valued source function with the production kernels
 * on the largest tensor grid (the micro/interp/global_tg configurations), ns per grid point and
 * output: micro/interp/global_tg_vec/<cfg>/m<m> (one VectorSourceFunc with the m outputs
 * cosProdK) vs. micro/interp/global_tg_scalar_x_m/<cfg>/m<m> (m scalar runs). Counter
 * max_ulp: vector vs. scalar results.
 */
void addVectorInterpTG(Suite& suite, const std::string& nodes, const size_t nDim,
                       const LvlType maxLvl, const size_t m) {
  const std::string name = cfg(nodes, 0, nDim, maxLvl) + "/m" + std::to_string(m);

  suite.addMicro("micro/interp/global_tg_scalar_x_m/" + name, [=](MicroRun& run) {
    const VectorInterpSetup s(nodes, 0, nDim, maxLvl, 99);
    const std::vector<SourceFunc> funcs = cosProdScalarFuncs(m);
    const cg::misc::GlobalInterpContext methods(*s.sg);

    run.setItems(static_cast<double>(s.tg->nGP() * m));
    run.measure([&]() {
      for (const SourceFunc& f : funcs) {
        doNotOptimize(cg::tools::global_interpolation::processTensorGrid(f, s.normPoint, *s.tg,
                                                                         *s.unitTG, methods));
      }
    });
  });

  suite.addMicro("micro/interp/global_tg_vec/" + name, [=](MicroRun& run) {
    const VectorInterpSetup s(nodes, 0, nDim, maxLvl, 99);
    const cg::VectorSourceFunc f = cosProdVectorFunc(m);
    const cg::misc::GlobalInterpContext methods(*s.sg);
    std::vector<double> result(m), scalars;

    cg::tools::global_interpolation::processTensorGrid(f, s.normPoint, *s.tg, *s.unitTG, methods,
                                                       result);
    for (const SourceFunc& fk : cosProdScalarFuncs(m)) {
      scalars.push_back(cg::tools::global_interpolation::processTensorGrid(fk, s.normPoint, *s.tg,
                                                                           *s.unitTG, methods));
    }
    compareResults(run, name, result, scalars);

    run.setItems(static_cast<double>(s.tg->nGP() * m));
    run.measure([&]() {
      cg::tools::global_interpolation::processTensorGrid(f, s.normPoint, *s.tg, *s.unitTG, methods,
                                                         result);
      doNotOptimize(result.data());
      perf::clobberMemory();
    });
  });
}

/**
 * WP-29c: linear interpolation of a vector-valued source function with the production kernels
 * on the largest tensor grid (the micro/interplin/tg configurations), ns per corner and output:
 * micro/interplin/tg_vec/<cfg>/m<m> vs. micro/interplin/tg_scalar_x_m/<cfg>/m<m> (as
 * addVectorInterpTG).
 */
void addVectorLinearTG(Suite& suite, const size_t nDim, const LvlType maxLvl, const size_t m) {
  const std::string name = cfg("equi", 1, nDim, maxLvl) + "/m" + std::to_string(m);
  const double nCorners = std::pow(2.0, static_cast<double>(nDim));

  suite.addMicro("micro/interplin/tg_scalar_x_m/" + name, [=](MicroRun& run) {
    const VectorInterpSetup s("equi", 1, nDim, maxLvl, 98);
    const std::vector<SourceFunc> funcs = cosProdScalarFuncs(m);
    const cg::SGCoreAttributes& coreAttributes = s.sg->getCoreAttributes();
    cg::misc::LinInterpScratch scratch(nDim);

    run.setItems(nCorners * static_cast<double>(m));
    run.measure([&]() {
      for (const SourceFunc& f : funcs) {
        doNotOptimize(cg::tools::lin_interpolation::processTensorGrid(f, s.normPoint, *s.unitTG,
                                                                      coreAttributes, scratch));
      }
    });
  });

  suite.addMicro("micro/interplin/tg_vec/" + name, [=](MicroRun& run) {
    const VectorInterpSetup s("equi", 1, nDim, maxLvl, 98);
    const cg::VectorSourceFunc f = cosProdVectorFunc(m);
    const cg::SGCoreAttributes& coreAttributes = s.sg->getCoreAttributes();
    cg::misc::LinInterpScratch scratch(nDim, m), scalarScratch(nDim);
    std::vector<double> result(m), scalars;

    cg::tools::lin_interpolation::processTensorGrid(f, s.normPoint, *s.unitTG, coreAttributes,
                                                    scratch, result);
    for (const SourceFunc& fk : cosProdScalarFuncs(m)) {
      scalars.push_back(cg::tools::lin_interpolation::processTensorGrid(
          fk, s.normPoint, *s.unitTG, coreAttributes, scalarScratch));
    }
    compareResults(run, name, result, scalars);

    run.setItems(nCorners * static_cast<double>(m));
    run.measure([&]() {
      cg::tools::lin_interpolation::processTensorGrid(f, s.normPoint, *s.unitTG, coreAttributes,
                                                      scratch, result);
      doNotOptimize(result.data());
      perf::clobberMemory();
    });
  });
}

/*******************************************************************************
Generation
*******************************************************************************/

/// The generated closure of a complete sparse grid: all level multi-indices with |l|_1 <= L and
/// their closed-form coefficients (taken over by the closure; its index stays unbuilt).
void addCompleteMIs(Suite& suite, const size_t nDim, const LvlType maxLvl) {
  suite.addMicro(
      "micro/gen/complete_closure/d" + std::to_string(nDim) + "/L" + std::to_string(maxLvl),
      [=](MicroRun& run) {
        const CompleteSGGenInstr genInstr(maxLvl, nDim);
        const size_t nMI = genInstr.genCTCoeffMIClosure().size();

        run.setItems(static_cast<double>(nMI));
        run.measure([&]() {
          const cg::CTCoeffMIClosure closure = genInstr.genCTCoeffMIClosure();
          doNotOptimize(closure.getCoefficients().data());
        });
      });
}

/// Construction of a complete SparseGrid (multi-indices, coefficients, tensor grids).
void addSparseGridConstruction(Suite& suite, const std::string& nodes, const LvlType boundary,
                               const size_t nDim, const LvlType maxLvl) {
  suite.addMicro("micro/gen/sparse_grid/" + cfg(nodes, boundary, nDim, maxLvl), [=](MicroRun& run) {
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, nodes, boundary, perf::unitDomain(nDim));
    run.setItems(static_cast<double>(SparseGrid(genInstr).nTG()));
    run.measure([&]() {
      const SparseGrid sg(genInstr);
      doNotOptimize(sg.nTG());
    });
  });
}

/// Bytes allocated on the heap and not yet freed (glibc: chunks of the arenas and mmap-ed ones).
double heapBytesInUse() {
  const struct mallinfo2 info = mallinfo2();
  return static_cast<double>(info.uordblks + info.hblkhd);
}

/// Construction of a complete sparse grid of type Grid (SparseGrid or DeltasSparseGrid); the
/// counter grid_heap_bytes is the heap memory held by one grid after its construction.
/// With @p shifted, on perf::shiftedDomain (name suffix "/shifted": domain lines of their own).
template <typename Grid>
void addGridConstruction(Suite& suite, const std::string& gridName, const std::string& nodes,
                         const LvlType boundary, const size_t nDim, const LvlType maxLvl,
                         const bool shifted = false) {
  suite.addMicro("micro/gen/" + gridName + "/" + cfg(nodes, boundary, nDim, maxLvl) +
                     (shifted ? "/shifted" : ""),
                 [=](MicroRun& run) {
                   CompleteSGGenInstr genInstr(maxLvl, nDim);
                   perf::configure(genInstr, nodes, boundary,
                                   shifted ? perf::shiftedDomain(nDim) : perf::unitDomain(nDim));
                   const double before = heapBytesInUse();
                   {
                     const Grid grid(genInstr);
                     run.setCounter("grid_heap_bytes", heapBytesInUse() - before);
                     run.setItems(static_cast<double>(grid.nTG()));
                   }
                   run.measure([&]() {
                     const Grid grid(genInstr);
                     doNotOptimize(grid.nTG());
                   });
                 });
}

/// Construction of small sparse grids by all threads of a team at once, from one shared generation
/// instruction and on one shared node cache (its lines are held): the contention on the data the
/// grids share (reference counts of the node families and lines, lock of the cache). To be run with
/// 16 threads. Items: grids.
template <typename Grid>
void addConcurrentGridConstruction(Suite& suite, const std::string& gridName,
                                   const std::string& nodes, const LvlType boundary,
                                   const size_t nDim, const LvlType maxLvl) {
  suite.addMicro("micro/gen/" + gridName + "_concurrent/" + cfg(nodes, boundary, nDim, maxLvl),
                 [=](MicroRun& run) {
                   constexpr size_t GRIDS_PER_THREAD = 32;
                   CompleteSGGenInstr genInstr(maxLvl, nDim);
                   perf::configure(genInstr, nodes, boundary, perf::unitDomain(nDim));
                   const Grid holder(genInstr);  // Keeps the node lines alive
                   run.setItems(static_cast<double>(GRIDS_PER_THREAD) * omp_get_max_threads());
                   run.measure([&]() {
#pragma omp parallel
                     for (size_t i = 0; i < GRIDS_PER_THREAD; i++) {
                       const Grid grid(genInstr);
                       doNotOptimize(grid.nTG());
                     }
                   });
                 });
}

/// Construction of a grid of type Grid from an MIVecSGGenInstr (closure, coefficients, tensor
/// grids) of the anisotropic set of the mivec e2e cases.
template <typename Grid>
void addMIVecGridConstruction(Suite& suite, const std::string& gridName, const std::string& nodes,
                              const LvlType boundary, const size_t nDim, const LvlType maxSum,
                              const size_t nMI) {
  suite.addMicro("micro/gen/mivec_" + gridName + "/" + nodes + "/b" + std::to_string(boundary) +
                     "/d" + std::to_string(nDim) + "/S" + std::to_string(maxSum) + "/n" +
                     std::to_string(nMI),
                 [=](MicroRun& run) {
                   const LvlMIVec mis = perf::anisotropicMIs(nDim, nMI, maxSum, 2000 + nDim);
                   cg::MIVecSGGenInstr genInstr(mis);
                   perf::configure(genInstr, nodes, boundary, perf::unitDomain(nDim));
                   run.setItems(static_cast<double>(Grid(genInstr).nTG()));
                   run.measure([&]() {
                     const Grid grid(genInstr);
                     doNotOptimize(grid.nTG());
                   });
                 });
}

/// A DeltasSparseGrid whose closure can be replaced (protected getClosure, then the update).
class AssignableDSG : public DeltasSparseGrid {
 public:
  using DeltasSparseGrid::DeltasSparseGrid;

  /// Assigns the closed set @p mis (copied: the copy is timed) with its coefficients; the
  /// closure's index stays unbuilt, as for a generated grid.
  void assign(const std::pair<LvlMIVec, std::vector<CTCoeffType>>& mis) {
    getClosure() = cg::CTCoeffMIClosure(mis.first, mis.second);
    updateClosureDependentData();
  }
};

/// Assignment of the tensor grids of a complete deltas sparse grid to a grid: in the generator's
/// order or randomly shuffled (fixed seed). The copy of the multi-indices and coefficients passed
/// in is timed too (O(nTG * d), small against the node generation).
void addDSGAssignment(Suite& suite, const std::string& nodes, const LvlType boundary,
                      const size_t nDim, const LvlType maxLvl, const bool shuffled) {
  suite.addMicro("micro/gen/dsg_assign_" + std::string(shuffled ? "shuffled" : "generated") + "/" +
                     cfg(nodes, boundary, nDim, maxLvl),
                 [=](MicroRun& run) {
                   CompleteSGGenInstr genInstr(maxLvl, nDim);
                   perf::configure(genInstr, nodes, boundary, perf::unitDomain(nDim));
                   const cg::CTCoeffMIClosure generated = genInstr.genCTCoeffMIClosure();
                   const size_t nTG = generated.size();
                   std::vector<size_t> perm(nTG);
                   for (size_t i = 0; i < nTG; i++) perm[i] = i;
                   if (shuffled) std::shuffle(perm.begin(), perm.end(), std::mt19937_64(7));
                   std::pair<LvlMIVec, std::vector<CTCoeffType>> input{
                       LvlMIVec(nDim, nTG), std::vector<CTCoeffType>(nTG)};
                   for (size_t i = 0; i < nTG; i++) {
                     for (size_t k = 0; k < nDim; k++)
                       input.first(i, k) = generated.getMI(perm[i])[k];
                     input.second[i] = generated.getCoefficient(perm[i]);
                   }
                   AssignableDSG grid(genInstr);
                   run.setItems(static_cast<double>(nTG));
                   run.measure([&]() {
                     grid.assign(input);
                     doNotOptimize(grid.nTG());
                   });
                 });
}

/*******************************************************************************
Node cache
*******************************************************************************/

/// Keys of the regular unit lines of levels 0 ... maxLvl of one node family (doubling growth),
/// optionally followed by the same lines on a shifted interval.
std::vector<NodeLineKey> regularLineKeys(const NodeFamily& nodeFamily, const LvlType maxLvl,
                                         const bool alsoShifted) {
  std::vector<NodeLineKey> keys;
  for (LvlType lvl = 0; lvl <= maxLvl; lvl++) {
    keys.push_back({nodeFamily, cg::DoublingGrowth().nInnerNodes(lvl), 0, {0.0, 1.0}});
  }
  if (alsoShifted) {
    for (LvlType lvl = 0; lvl <= maxLvl; lvl++) {
      keys.push_back({nodeFamily, cg::DoublingGrowth().nInnerNodes(lvl), 0, {-0.5, 1.25}});
    }
  }
  return keys;
}

/// A batch query whose lines all exist (held by the benchmark): the lookup cost per grid
/// construction (the keys of a d-dimensional grid of one family; d20L6: unit and shifted lines of
/// levels 0-6, d2L20: unit lines of levels 0-20). Items: keys.
void addNodeCacheLookupHit(Suite& suite, const std::string& name, const LvlType maxLvl,
                           const bool alsoShifted) {
  suite.addMicro("micro/node_storage/lookup_hit/" + name, [=](MicroRun& run) {
    NodeCache cache;
    const std::vector<NodeLineKey> keys =
        regularLineKeys(cg::ClenshawCurtisNodes(), maxLvl, alsoShifted);
    const std::vector<NodeLine> held = cache.getLines(keys);
    run.setItems(static_cast<double>(keys.size()));
    run.measure([&]() {
      const std::vector<NodeLine> lines = cache.getLines(keys);
      doNotOptimize(lines.data());
    });
  });
}

/// The same lookup (all lines exist) by all threads of a team at once, each with batches of its own
/// on one shared cache: the contention of concurrent user calls (worst case: the threads do
/// nothing but look up). To be run with 16 threads; with 1 thread it equals lookup_hit. Items: keys
/// of all threads, i.e. the reported time per item is the inverse throughput.
void addNodeCacheLookupHitConcurrent(Suite& suite, const std::string& name,
                                     const std::vector<NodeLineKey>& keys) {
  suite.addMicro("micro/node_storage/lookup_hit_concurrent/" + name, [=](MicroRun& run) {
    constexpr size_t BATCHES_PER_THREAD = 256;
    NodeCache cache;
    const std::vector<NodeLine> held = cache.getLines(keys);
    run.setItems(static_cast<double>(keys.size() * BATCHES_PER_THREAD) * omp_get_max_threads());
    run.measure([&]() {
#pragma omp parallel
      for (size_t i = 0; i < BATCHES_PER_THREAD; i++) {
        const std::vector<NodeLine> lines = cache.getLines(keys);
        doNotOptimize(lines.data());
      }
    });
  });
}

/// Cold generation of the regular unit lines of levels 0-20 (the unit nodes of a d = 2, L = 20
/// grid with boundary level offset 0) in a fresh cache per call; to be run with 16 threads and
/// compared with micro/gen/sg/cc/b0/d2/L20 (which also maps the domain table). Items: nodes.
void addNodeCacheCold(Suite& suite, const std::string& nodes) {
  suite.addMicro("micro/node_storage/cold/" + nodes + "/d2L20", [=](MicroRun& run) {
    const std::vector<NodeLineKey> keys = regularLineKeys(perf::nodeFamilyByName(nodes), 20, false);
    size_t nNodes = 0;
    for (const NodeLineKey& key : keys) nNodes += key.nStoredNodes();
    run.setItems(static_cast<double>(nNodes));
    run.measure([&]() {
      NodeCache cache;
      const std::vector<NodeLine> lines = cache.getLines(keys);
      doNotOptimize(lines.back().nodes(true).data());
    });
  });
}

/// Closing constructor of MIDownwardsClosure on an anisotropic, not downwards-closed set: drops
/// duplicates, appends the missing backward neighbours, builds the index, the per-dimension maxima
/// and per-multi-index data (fresh copy of the input per call).
void addClosingCtor(Suite& suite, const size_t nDim, const LvlType maxSum, const size_t nMI) {
  suite.addMicro("micro/mivec/closing_ctor/d" + std::to_string(nDim) + "/S" +
                     std::to_string(maxSum) + "/n" + std::to_string(nMI),
                 [=](MicroRun& run) {
                   const LvlMIVec pristine = perf::anisotropicMIs(nDim, nMI, maxSum, 2000 + nDim);
                   run.setItems(static_cast<double>(cg::MIDownwardsClosure(pristine).size()));
                   run.measure([&]() {
                     const cg::MIDownwardsClosure closure{LvlMIVec(pristine)};
                     doNotOptimize(closure.size());
                   });
                 });
}

}  // namespace

/*******************************************************************************
Expensive source functions (e2e group expensive/)
*******************************************************************************/

/**
 * Cost monitor of the expensive integrands of the e2e group expensive/: time per evaluation of
 * perf::expensive<perf::expSum, ITERATIONS> through SourceFunc at d = 10. Nominal 1 us / 100 us at
 * the benchmarking machine's 2.0 GHz; a drift (compiler, code placement, clock) shows up here.
 */
template <uint64_t ITERATIONS>
void addExpensiveIntegrand(Suite& suite, const std::string& cost) {
  suite.addMicro("micro/expensive/integrand/exp/d10/" + cost, [](MicroRun& run) {
    const std::vector<DataVector> points = perf::randomPoints(perf::unitDomain(10), 64, 77);
    const SourceFunc f(perf::expensive<perf::expSum, ITERATIONS, perf::CostShape::uniform>);
    size_t i = 0;
    run.setItems(1.0);
    run.measure([&]() { doNotOptimize(f.evaluate(points[i++ % points.size()])); });
  });
}

/**
 * Vector-valued expensive source function, quadrature operator (time per call): one
 * VectorSourceFunc whose evaluation burns the cost once and returns m outputs expSumK (a simulation
 * with m quantities of interest), micro/expensive/quad_vec/<grid>/<cfg>/m<m>/<cost>, vs. m scalar
 * expensive functions (m times the cost), micro/expensive/quad_scalar_x_m/... Grid:
 * Clenshaw-Curtis, boundary offset 1, [0, 1]^d (as the e2e group expensive/).
 */
template <typename Grid, uint64_t ITERATIONS>
void addExpensiveVectorQuad(Suite& suite, const std::string& gridName, const size_t nDim,
                            const LvlType maxLvl, const size_t m, const std::string& cost) {
  const std::string name =
      gridName + "/" + cfg("cc", 1, nDim, maxLvl) + "/m" + std::to_string(m) + "/" + cost;
  auto makeGrid = [=]() {
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, "cc", 1, perf::unitDomain(nDim));
    return Grid(genInstr);
  };

  suite.addMicro("micro/expensive/quad_scalar_x_m/" + name, [=](MicroRun& run) {
    const Grid grid = makeGrid();
    std::vector<SourceFunc> funcs;
    for (size_t k = 0; k < m; k++) {
      funcs.emplace_back([k](const DataVector& x) {
        perf::burnChain(x[0], ITERATIONS);
        return expSumK(x, k);
      });
    }
    run.measure([&]() {
      for (const SourceFunc& f : funcs) doNotOptimize(quadrature(f, grid));
    });
  });

  suite.addMicro("micro/expensive/quad_vec/" + name, [=](MicroRun& run) {
    const Grid grid = makeGrid();
    const cg::VectorSourceFunc f(
        [](const DataVector& x, std::span<double> out) {
          perf::burnChain(x[0], ITERATIONS);
          for (size_t k = 0; k < out.size(); k++) out[k] = expSumK(x, k);
        },
        m);
    run.measure([&]() { doNotOptimize(quadrature(f, grid)); });
  });
}

/**
 * Data that an operator builds independently of the query (per grid) and could keep across calls:
 * micro/crosscall/<operator>/build/<cfg> builds it once (counter data_heap_bytes: its heap
 * memory), micro/crosscall/<operator>/call/<cfg> is one operator call with the default options
 * (DSG operators: with the data kept on the grid, as after the first call; SparseGrid quadrature:
 * built per call) and micro/crosscall/<operator>/call_flipped/<cfg> one call with
 * useCrossCallOperatorDataCache flipped (SparseGrid quadrature: reused from the grid; DSG
 * operators: built per call). Operators:
 * quad_sg (1D weight table),
 * quad_dsg (1D weights in delta order + coefficient trie), interp_dsg / interplin_dsg (the
 * operators' indices). Integrands: perf::expSum (quadrature), perf::cosProd (interpolation).
 */
template <typename Grid, typename Build, typename Call>
void addCrossCall(Suite& suite, const std::string& op, const std::string& nodes,
                  const LvlType boundary, const size_t nDim, const LvlType maxLvl, Build build,
                  Call call, const bool withCall) {
  const std::string config = cfg(nodes, boundary, nDim, maxLvl);
  suite.addMicro("micro/crosscall/" + op + "/build/" + config, [=](MicroRun& run) {
    const HyperCubeArea domain = perf::shiftedDomain(nDim);
    CompleteSGGenInstr genInstr(maxLvl, nDim);
    perf::configure(genInstr, nodes, boundary, domain);
    const Grid grid(genInstr);
    const double before = heapBytesInUse();
    {
      const auto data = build(grid);
      run.setCounter("data_heap_bytes", heapBytesInUse() - before);
    }
    run.setItems(static_cast<double>(grid.nTG()));
    run.measure([&]() { doNotOptimize(build(grid)); });
  });
  if (!withCall) return;
  for (const bool flipped : {false, true}) {
    suite.addMicro("micro/crosscall/" + op + (flipped ? "/call_flipped/" : "/call/") + config,
                   [=](MicroRun& run) {
                     const HyperCubeArea domain = perf::shiftedDomain(nDim);
                     CompleteSGGenInstr genInstr(maxLvl, nDim);
                     perf::configure(genInstr, nodes, boundary, domain);
                     const Grid grid(genInstr);
                     const DataVector point = perf::randomPoints(domain, 1, 97)[0];
                     run.setItems(static_cast<double>(grid.nTG()));
                     run.measure([&]() { doNotOptimize(call(grid, point, flipped)); });
                   });
  }
}

void addCrossCallQuadSG(Suite& suite, const std::string& nodes, const LvlType boundary,
                        const size_t nDim, const LvlType maxLvl, const bool withCall) {
  addCrossCall<SparseGrid>(
      suite, "quad_sg", nodes, boundary, nDim, maxLvl,
      [](const SparseGrid& sg) {
        auto table = std::make_unique<cg::misc::NodeWeightTable>(
            sg, &cg::tools::quadrature::genWeightsOfFamily);
        cg::tools::parallel::ParallelExceptionCapture exceptions;
        table->computeAllRows(exceptions);
        exceptions.rethrowIfFailed();
        return table;
      },
      [](const SparseGrid& sg, const DataVector&, const bool flipped) {
        return cg::quadrature(SourceFunc(perf::expSum), sg,
                              cg::QuadratureOptions{.useCrossCallOperatorDataCache = flipped});
      },
      withCall);
}

void addCrossCallQuadDSG(Suite& suite, const std::string& nodes, const LvlType boundary,
                         const size_t nDim, const LvlType maxLvl) {
  addCrossCall<DeltasSparseGrid>(
      suite, "quad_dsg", nodes, boundary, nDim, maxLvl,
      [](const DeltasSparseGrid& dsg) {
        return std::make_pair(
            cg::tools::dsg_quadrature::comp1DWeights(dsg),
            cg::misc::CTCoeffTrie(dsg.getTensorGridMIs(cg::TGSelection::NonZeroCoeff),
                                  dsg.getCoefficients(cg::TGSelection::NonZeroCoeff)));
      },
      [](const DeltasSparseGrid& dsg, const DataVector&, const bool flipped) {
        return cg::quadrature(
            SourceFunc(perf::expSum), dsg,
            cg::DeltasSparseGridQuadratureOptions{.useCrossCallOperatorDataCache = !flipped});
      },
      true);
}

void addCrossCallInterpDSG(Suite& suite, const std::string& nodes, const size_t nDim,
                           const LvlType maxLvl, const bool withCall) {
  addCrossCall<DeltasSparseGrid>(
      suite, "interp_dsg", nodes, 0, nDim, maxLvl,
      [](const DeltasSparseGrid& dsg) {
        return std::make_unique<cg::misc::DSGGlobalInterpIndex>(dsg);
      },
      [](const DeltasSparseGrid& dsg, const DataVector& point, const bool flipped) {
        return cg::interpolate(
            SourceFunc(perf::cosProd), point, dsg,
            cg::GlobalInterpolationOptions{.useCrossCallOperatorDataCache = !flipped});
      },
      withCall);
}

/// The weights of the interpolation methods kept by interpolate on a SparseGrid (WP-139b1).
void addCrossCallInterpSG(Suite& suite, const std::string& nodes, const size_t nDim,
                          const LvlType maxLvl) {
  addCrossCall<SparseGrid>(
      suite, "interp_sg", nodes, 0, nDim, maxLvl,
      [](const SparseGrid& sg) {
        auto table = std::make_unique<cg::misc::NodeWeightTable>(
            sg, &cg::tools::global_interpolation::genWeightsOfFamily);
        cg::tools::parallel::ParallelExceptionCapture exceptions;
        table->computeAllRows(exceptions);
        exceptions.rethrowIfFailed();
        return table;
      },
      [](const SparseGrid& sg, const DataVector& point, const bool flipped) {
        return cg::interpolate(
            SourceFunc(perf::cosProd), point, sg,
            cg::GlobalInterpolationOptions{.useCrossCallOperatorDataCache = !flipped});
      },
      true);
}

void addCrossCallInterpLinDSG(Suite& suite, const size_t nDim, const LvlType maxLvl) {
  addCrossCall<DeltasSparseGrid>(
      suite, "interplin_dsg", "equi", 1, nDim, maxLvl,
      [](const DeltasSparseGrid& dsg) {
        return std::make_unique<cg::misc::DSGLinInterpIndex>(dsg);
      },
      [](const DeltasSparseGrid& dsg, const DataVector& point, const bool flipped) {
        return cg::interpolateLinear(
            SourceFunc(perf::cosProd), point, dsg,
            cg::LinearInterpolationOptions{.useCrossCallOperatorDataCache = !flipped});
      },
      true);
}

/**
 * WP-85: cost of tools::parallel::ParallelExceptionCapture::run per work item, serially (1 thread):
 * micro/parallel/exception_capture/{captured,plain}/n<N>: N work items, each one call of a cheap
 * source function (an opaque call, as in a tensor grid of one grid point), with and without
 * run(). The difference per item is the overhead the operators pay per tensor grid / chunk.
 */
void addExceptionCapture(Suite& suite, const size_t nItems) {
  for (const bool captured : {true, false}) {
    const std::string name = std::string("micro/parallel/exception_capture/") +
                             (captured ? "captured" : "plain") + "/n" + std::to_string(nItems);
    suite.addMicro(name, [=](MicroRun& run) {
      const SourceFunc f(perf::expSum);
      const std::vector<DataVector> points = perf::randomPoints(perf::unitDomain(2), nItems, 5);
      std::vector<double> out(nItems);
      run.setItems(static_cast<double>(nItems));
      run.measure([&]() {
        cg::tools::parallel::ParallelExceptionCapture exceptions;
        for (size_t i = 0; i < nItems; i++) {
          if (captured) {
            exceptions.run([&]() { out[i] = f.evaluate(points[i]); });
          } else {
            out[i] = f.evaluate(points[i]);
          }
        }
        exceptions.rethrowIfFailed();
        doNotOptimize(out.data());
      });
    });
  }
}

/**
 * Textbook operator vs. optimized operator on the same SparseGrid (perf::cosProd on the shifted
 * domain; interpolation at one query point; items = grid points of all tensor grids, for
 * interplin corners of all tensor grids): micro/textbook/<op>/{textbook,optimized}/<cfg>. A
 * speed reference for the documentation of the textbook operators (1 thread).
 */
void addTextbookOperator(Suite& suite, const std::string& op, const std::string& nodes,
                         const LvlType boundary, const size_t nDim, const LvlType maxLvl) {
  for (const bool textbook : {true, false}) {
    const std::string name = "micro/textbook/" + op + (textbook ? "/textbook/" : "/optimized/") +
                             cfg(nodes, boundary, nDim, maxLvl);
    suite.addMicro(name, [=](MicroRun& run) {
      const HyperCubeArea domain = perf::shiftedDomain(nDim);
      CompleteSGGenInstr genInstr(maxLvl, nDim);
      perf::configure(genInstr, nodes, boundary, domain);
      const SparseGrid sg(genInstr);
      const SourceFunc f(perf::cosProd);
      const DataVector point = perf::randomPoints(domain, 1, 99)[0];

      if (op == "quad") {
        run.setItems(sumOfGridPoints(sg));
        run.measure([&]() {
          doNotOptimize(textbook ? cg::textbookQuadrature(f, sg) : cg::quadrature(f, sg));
        });
      } else if (op == "interp") {
        run.setItems(sumOfGridPoints(sg));
        run.measure([&]() {
          doNotOptimize(textbook ? cg::textbookInterpolate(f, point, sg)
                                 : cg::interpolate(f, point, sg));
        });
      } else {
        run.setItems(static_cast<double>(sg.nTG()) * std::pow(2.0, static_cast<double>(nDim)));
        run.measure([&]() {
          doNotOptimize(textbook ? cg::textbookInterpolateLinear(f, point, sg)
                                 : cg::interpolateLinear(f, point, sg));
        });
      }
    });
  }
}

int main(int argc, char** argv) {
  Suite suite("micro", 5, 0);  // the batch calibration doubles as warm-up

  // Complete sparse grid quadrature
  addProcessTG(suite, "equi", 0, 2, 16);
  addProcessTG(suite, "equi", 0, 5, 10);
  addProcessTG(suite, "equi", 0, 10, 4);
  addProcessTG(suite, "cc", 0, 2, 16);
  addProcessTG(suite, "cc", 0, 10, 4);
  addProcessAllTGs(suite, "equi", 1, 20, 4);
  addProcessAllTGs(suite, "cc", 1, 10, 5);  // WP-01: many short rows (levels 0 have 1 node)
  addQuadOperator(suite, "cc", 0, 2, 16);
  addQuadOperator(suite, "equi", 0, 2, 16);
  addQuadOperator(suite, "cc", 1, 10, 5);
  addQuadOperator(suite, "equi", 1, 20, 4);
  addCompensatedCombination(suite, "equi", 1, 15, 6);  // Largest nTG of the e2e suite: 54264
  addCompensatedCombination(suite, "equi", 1, 20, 5);  // 53130
  // WP-48: DSG quadrature, serial compensated combination (largest nTG of the e2e suite) and the
  // whole call
  addDeltaCompensatedCombination(suite, "equi", 1, 20, 6);
  addDeltaCompensatedCombination(suite, "equi", 1, 15, 7);
  addDeltaQuadOperator(suite, "equi", 0, 3, 12);
  addDeltaQuadOperator(suite, "equi", 0, 5, 8);
  addDeltaQuadOperator(suite, "equi", 1, 15, 4);
  addSolQuadTG(suite, "equi", 0, 5, 10);
  addSolQuadTG(suite, "equi", 0, 10, 4);
  addIterateTG(suite, 10, 4);
  addEvalNormalized(suite, 10);
  addCCWeights(suite, 33);
  addCCWeights(suite, 1025);
  addCCWeights(suite, 32769);
  addCCWeights(suite, 131073);   // 2^17 + 1
  addCCWeights(suite, 1048577);  // 2^20 + 1 (level 19 with boundary)
  for (const GPCntType nNodes : {33u, 1025u, 32769u, 131073u, 1048577u}) {  // As addCCWeights
    addCheb1Weights(suite, nNodes, true);
    addCheb1Weights(suite, nNodes, false);
  }
  addCheb1Weights(suite, 131071, false);  // 2^17 - 1, prime (level 16 without boundary)
  // WP-84: rules of the levels below a boundary level offset >= 2 (inner nodes only)
  for (const GPCntType nNodes : {31u, 1023u, 32767u, 131071u, 1048575u}) {
    addInnerWeights(suite, "cc", nNodes);
  }
  addInnerWeights(suite, "equi", 1023);
  addInnerWeights(suite, "equi", 131071);
  addQuadOperator(suite, "cc", 2, 2, 16);
  addQuadOperator(suite, "cc", 3, 5, 6);
  addQuadOperator(suite, "equi", 3, 5, 6);
  // WP-83: SG quadrature with first-kind Chebyshev nodes and the Clenshaw-Curtis counterparts
  addQuadOperator(suite, "cheb1", 0, 2, 16);
  addQuadOperator(suite, "cheb1", 0, 3, 8);
  addQuadOperator(suite, "cc", 0, 3, 8);
  addQuadOperator(suite, "cheb1", 1, 5, 6);
  addQuadOperator(suite, "cc", 1, 5, 6);

  // Deltas sparse grid quadrature
  addProcessDeltaTG(suite, "equi", 0, 5, 12);
  addProcessDeltaTG(suite, "equi", 0, 10, 7);
  addProcessDeltaTG(suite, "equi", 1, 20, 6);
  addDeltaPrep(suite, "equi", 1, 20, 6);
  addSubTries(suite, "equi", 1, 20, 6, 256);  // WP-20: FlatNestedVec reads of the trie work
  addSubTries(suite, "equi", 0, 10, 7, 16);
  addProcessDeltaTGs(suite, "equi", 1, 20, 6, 256);  // WP-02: sub-tries + per-row updates
  addProcessDeltaTGs(suite, "equi", 1, 15, 7, 128);
  addProcessDeltaTGs(suite, "equi", 0, 10, 6, 64);
  // WP-04: the b0 row loop (rows of 2-4 grid points) at the e2e configurations, and b1
  addProcessDeltaTGs(suite, "equi", 0, 10, 7, 256);
  addProcessDeltaTGs(suite, "equi", 0, 10, 7, 256, true);
  addProcessDeltaTGs(suite, "equi", 0, 7, 10, 64, true);
  addProcessDeltaTGs(suite, "cc", 0, 7, 10, 64, true);
  addProcessDeltaTGs(suite, "equi", 1, 20, 6, 256, true);

  // Interpolation
  addInterpTG(suite, "cc", 5, 6);
  addInterpTG(suite, "cheb1", 5, 4);
  addInterpTG(suite, "cc", 10, 2);  // WP-29c: high / low d, equi (generic formula)
  addInterpTG(suite, "cc", 2, 12);
  addInterpTG(suite, "equi", 3, 5);
  // WP-45: the whole operator at one query point (SparseGrid; control of micro/interp/dsg)
  addGlobalSGOperator(suite, "cc", 8, 2);
  addGlobalSGOperator(suite, "cc", 5, 5);
  addGlobalSGOperator(suite, "cc", 3, 8);
  addGlobalSGOperator(suite, "cc", 2, 12);
  addGlobalSGOperator(suite, "equi", 3, 5);
  addGlobalSGOperator(suite, "cheb1", 5, 4);  // WP-06: generic formula, many tensor grids
  // WP-48: small grids (parallel-region overhead per call)
  addGlobalSGOperator(suite, "cc", 1, 6);
  addGlobalSGOperator(suite, "cc", 2, 4);
  addGlobalSGOperator(suite, "cc", 3, 3);
  // Tiny grids of the generic formula (1 to 10 tensor grids: what a call costs beside its
  // tensor grids), with cc controls, and higher levels
  for (const std::string nodes : {"equi", "cheb1", "cc"}) {
    addGlobalSGOperator(suite, nodes, 1, 0);
    addGlobalSGOperator(suite, nodes, 2, 1);
    addGlobalSGOperator(suite, nodes, 3, 2);
  }
  addGlobalSGOperator(suite, "equi", 2, 3);
  addGlobalSGOperator(suite, "equi", 2, 7);
  addGlobalSGOperator(suite, "cheb1", 3, 6);
  addGlobalDSGOperator(suite, "equi", 1, 0, 0);
  addGlobalDSGOperator(suite, "equi", 2, 1, 0);
  addGlobalDSGOperator(suite, "equi", 3, 2, 0);
  addGlobalDSGOperator(suite, "equi", 2, 7, 0);
  addGlobalOperatorFirstCall(suite, "equi", 1, 0);
  addGlobalOperatorFirstCall(suite, "equi", 2, 1);
  addGlobalOperatorFirstCall(suite, "equi", 3, 2);
  addGlobalOperatorFirstCall(suite, "equi", 2, 7);
  addGlobalOperatorFirstCall(suite, "cheb1", 2, 1);
  // WP-94: the 1D basis values of all tensor grids (operator configurations: per-call node
  // handling of the SparseGrid operator)
  addSGBasisValues(suite, "cc", 8, 2);
  addSGBasisValues(suite, "cc", 5, 5);
  addSGBasisValues(suite, "cc", 2, 12);
  addSGBasisValues(suite, "cc", 2, 4);
  addSGBasisValues(suite, "equi", 3, 5);
  addSGBasisValues(suite, "cheb1", 5, 4);
  // WP-45: the deltas sparse grid operator (same configurations), vector-valued with m = 4
  addGlobalDSGOperator(suite, "cc", 8, 2, 0);
  addGlobalDSGOperator(suite, "cc", 5, 5, 0);
  addGlobalDSGOperator(suite, "cc", 3, 8, 0);
  addGlobalDSGOperator(suite, "cc", 2, 12, 0);
  addGlobalDSGOperator(suite, "equi", 3, 5, 0);
  addGlobalDSGOperator(suite, "cc", 5, 5, 4);
  addGlobalDSGOperator(suite, "cc", 2, 12, 4);
  addBarycentric1D(suite, false, 9);
  addBarycentric1D(suite, false, 65);
  addBarycentric1D(suite, true, 9);
  addBarycentric1D(suite, true, 65);
  addLinearTG(suite, 8, 5);
  addLinearTG(suite, 10, 5);  // WP-29c: high / low d
  addLinearTG(suite, 2, 16);
  addLinearTG(suite, 5, 8);
  addLinearTG(suite, 16, 2);  // 2^16 corners per tensor grid
  // WP-47: the whole operator at one query point (SparseGrid; control of micro/interplin/dsg)
  addLinearSGOperator(suite, 10, 5);
  addLinearSGOperator(suite, 8, 5);
  addLinearSGOperator(suite, 5, 8);
  addLinearSGOperator(suite, 2, 16);
  // WP-48: small grids (few tensor grids or corners per call: parallel-region overhead)
  addLinearSGOperator(suite, 1, 10);
  addLinearSGOperator(suite, 2, 8);
  addLinearSGOperator(suite, 3, 6);
  addLinearSGOperator(suite, 3, 10);
  addLinearSGOperator(suite, 4, 6);
  // WP-47: the deltas sparse grid operator (same configurations), vector-valued with m = 4
  addLinearDSGOperator(suite, 10, 5, 0);
  addLinearDSGOperator(suite, 8, 5, 0);
  addLinearDSGOperator(suite, 5, 8, 0);
  addLinearDSGOperator(suite, 2, 16, 0);
  addLinearDSGOperator(suite, 8, 5, 4);
  addLinearDSGOperator(suite, 2, 16, 4);
  // Speed of light of the per-TG interpolation kernels and of the generic barycentric formula
  // with cached weights (perf_interp_sol.hpp)
  for (const bool integrandOnly : {false, true}) {
    addSolInterpTG(suite, "cc", 10, 2, integrandOnly);
    addSolInterpTG(suite, "cc", 5, 6, integrandOnly);
    addSolInterpTG(suite, "cheb1", 5, 4, integrandOnly);
    addSolInterpTG(suite, "cc", 2, 12, integrandOnly);
    addSolLinearTG(suite, 10, 5, integrandOnly);
    addSolLinearTG(suite, 8, 5, integrandOnly);
    addSolLinearTG(suite, 2, 16, integrandOnly);
    addSolLinearTG(suite, 5, 8, integrandOnly);
    addSolLinearTG(suite, 16, 2, integrandOnly);
  }
  addSolBarycentricCached(suite, 9);
  addSolBarycentricCached(suite, 65);

  // Generation
  addCompleteMIs(suite, 20, 6);
  // WP-113: moderate size (> 1000 multi-indices: partitioned population at several threads)
  addCompleteMIs(suite, 6, 12);
  addSparseGridConstruction(suite, "cc", 1, 20, 5);
  // WP-18: grid construction time and heap memory (shared node lists, struct of arrays)
  addGridConstruction<SparseGrid>(suite, "sg", "cc", 1, 20, 5);
  addGridConstruction<SparseGrid>(suite, "sg", "cc", 0, 2, 20);
  addGridConstruction<SparseGrid>(suite, "sg", "equi", 0, 5, 10);
  addGridConstruction<DeltasSparseGrid>(suite, "dsg", "equi", 1, 20, 6);
  addGridConstruction<DeltasSparseGrid>(suite, "dsg", "equi", 1, 15, 7);
  addGridConstruction<DeltasSparseGrid>(suite, "dsg", "equi", 0, 3, 16);
  // Many dimensions, few levels: per-dimension data dominates
  addGridConstruction<SparseGrid>(suite, "sg", "cc", 1, 100, 0);
  addGridConstruction<SparseGrid>(suite, "sg", "cc", 1, 100, 1);
  addGridConstruction<SparseGrid>(suite, "sg", "cc", 1, 100, 2);
  addGridConstruction<SparseGrid>(suite, "sg", "cc", 1, 100, 2, true);
  addGridConstruction<DeltasSparseGrid>(suite, "dsg", "cc", 1, 100, 2);
  addConcurrentGridConstruction<SparseGrid>(suite, "sg", "cc", 1, 100, 1);
  addConcurrentGridConstruction<SparseGrid>(suite, "sg", "cc", 1, 5, 1);
  addConcurrentGridConstruction<DeltasSparseGrid>(suite, "dsg", "cc", 1, 100, 1);
  addGridConstruction<DeltasSparseGrid>(suite, "dsg", "cc", 1, 100, 0);
  addGridConstruction<DeltasSparseGrid>(suite, "dsg", "cc", 1, 100, 1);
  // Long 1D node sets: check of the nestedness and delta order next to the node generation
  for (const std::string nodes : {"equi", "cc"}) {
    addGridConstruction<DeltasSparseGrid>(suite, "dsg", nodes, 0, 2, 20);
    addDeltaPrep(suite, nodes, 0, 2, 20);
  }
  // WP-77: the grid also computes the largest-first tensor-grid order (19448 tensor grids)
  addGridConstruction<SparseGrid>(suite, "sg", "equi", 1, 10, 7);
  // WP-92: grids on the node cache ([0, 1]: the domain nodes are the unit lines; shifted: domain
  // lines of their own)
  addGridConstruction<SparseGrid>(suite, "sg", "equi", 0, 2, 20);
  addGridConstruction<SparseGrid>(suite, "sg", "cc", 0, 2, 20, true);
  // WP-117: grids sort their tensor grids on every assignment (canonical largest-first order):
  // grids of MIVecSGGenInstr (colex closure as input), assignments in the generator's order
  // (complete grids: already sum-lex) and shuffled (worst case of the sort)
  addMIVecGridConstruction<SparseGrid>(suite, "sg", "cc", 1, 10, 12, 1000);
  addMIVecGridConstruction<DeltasSparseGrid>(suite, "dsg", "cc", 1, 10, 12, 1000);
  addMIVecGridConstruction<DeltasSparseGrid>(suite, "dsg", "cc", 1, 20, 10, 300);
  for (const bool shuffled : {false, true}) {
    addDSGAssignment(suite, "equi", 1, 15, 7, shuffled);
    addDSGAssignment(suite, "equi", 1, 20, 6, shuffled);
  }
  // WP-91: node cache (lookup of existing lines; cold generation, run with 16 threads)
  addNodeCacheLookupHit(suite, "d20L6", 6, true);
  addNodeCacheLookupHit(suite, "d2L20", 20, false);
  addNodeCacheLookupHitConcurrent(suite, "d20L6",
                                  regularLineKeys(cg::ClenshawCurtisNodes(), 6, true));
  addNodeCacheLookupHitConcurrent(suite, "n1",
                                  regularLineKeys(cg::ClenshawCurtisNodes(), 0, false));
  addNodeCacheCold(suite, "cc");
  addNodeCacheCold(suite, "equi");
  // The closing constructor of MIDownwardsClosure (WP-126; replaces the retired cases
  // micro/mivec/downwards_closure (MIVec::downwardsClosure) and micro/mivec/pareto_maxima of the
  // same multi-index sets)
  addClosingCtor(suite, 10, 10, 300);
  addClosingCtor(suite, 20, 6, 100);
  addClosingCtor(suite, 5, 16, 1000);  // the MI sets of the mivec e2e cases
  addClosingCtor(suite, 10, 12, 1000);
  addClosingCtor(suite, 15, 10, 300);
  addClosingCtor(suite, 20, 7, 300);

  // WP-29a: vector-valued SG quadrature, production kernels (the WP-24 configurations)
  for (const size_t m : {1, 2, 4, 8, 32}) {
    addVectorQuad(suite, "equi", 0, 2, 16, false, m);
    addVectorQuad(suite, "equi", 0, 10, 4, false, m);
    addVectorQuad(suite, "equi", 1, 20, 4, true, m);
  }

  // WP-29b: vector-valued DSG quadrature, production kernels (the WP-24 configurations, b1 d20
  // also over every 256th delta tensor grid, as micro/dsg/process_delta_tgs)
  for (const size_t m : {1, 2, 4, 8, 32}) {
    addVectorDeltaQuad(suite, "equi", 0, 10, 7, 0, m);
    addVectorDeltaQuad(suite, "equi", 1, 20, 6, 0, m);
    addVectorDeltaQuad(suite, "equi", 1, 20, 6, 256, m);
  }

  // WP-29c: vector-valued global / linear interpolation, production kernels (the
  // micro/interp/global_tg and micro/interplin/tg configurations)
  for (const size_t m : {1, 2, 4, 8, 32}) {
    addVectorInterpTG(suite, "cc", 2, 12, m);
    addVectorInterpTG(suite, "cc", 5, 6, m);
    addVectorInterpTG(suite, "cheb1", 5, 4, m);
    addVectorInterpTG(suite, "cc", 10, 2, m);
    addVectorLinearTG(suite, 2, 16, m);
    addVectorLinearTG(suite, 8, 5, m);
    addVectorLinearTG(suite, 10, 5, m);
  }

  // WP-25: source-function cache, references (micro/cache/{hash,lookup,insert}/..., the
  // flat-file disk tier; the WP-24 / WP-25 prototypes were removed in WP-40)
  perf::cache_proto::addCacheProtoCases(suite);

#ifdef SGPP_COMBIGRID_COMPILE_BOOST_POINT_VALUE_TABLE
  // WP-26: the production source-function cache (micro/cache/.../production...)
  perf::cache_production::addCacheProductionCases(suite);
#endif

  // Expensive source functions (e2e group expensive/): integrand cost, vector-valued functions
  addExpensiveIntegrand<perf::COST_1US_ITERATIONS>(suite, "c1us");
  addExpensiveIntegrand<perf::COST_100US_ITERATIONS>(suite, "c100us");
  addExpensiveVectorQuad<SparseGrid, perf::COST_1US_ITERATIONS>(suite, "sg", 7, 4, 4, "c1us");
  addExpensiveVectorQuad<DeltasSparseGrid, perf::COST_1US_ITERATIONS>(suite, "dsg", 7, 4, 4,
                                                                      "c1us");
  addExpensiveVectorQuad<SparseGrid, perf::COST_100US_ITERATIONS>(suite, "sg", 5, 3, 4, "c100us");
  addExpensiveVectorQuad<DeltasSparseGrid, perf::COST_100US_ITERATIONS>(suite, "dsg", 5, 3, 4,
                                                                        "c100us");

  // Per-grid operator data: build cost and memory vs. one call (inventory of cross-call data)
  addCrossCallQuadSG(suite, "cc", 0, 2, 20, true);
  addCrossCallQuadSG(suite, "cc", 0, 5, 10, true);
  addCrossCallQuadSG(suite, "equi", 1, 20, 4, true);
  addCrossCallQuadDSG(suite, "cc", 0, 5, 10);
  addCrossCallQuadDSG(suite, "equi", 1, 15, 5);
  addCrossCallQuadDSG(suite, "equi", 0, 3, 14);
  addCrossCallInterpDSG(suite, "cc", 7, 4, true);
  addCrossCallInterpDSG(suite, "cc", 2, 12, true);
  addCrossCallInterpDSG(suite, "equi", 3, 5, true);
  addCrossCallInterpDSG(suite, "cc", 10, 2, true);
  addCrossCallInterpSG(suite, "cc", 7, 4);
  addCrossCallInterpSG(suite, "cc", 2, 12);
  addCrossCallInterpSG(suite, "equi", 3, 5);
  addCrossCallInterpSG(suite, "cc", 10, 2);
  addCrossCallInterpLinDSG(suite, 2, 16);
  addCrossCallInterpLinDSG(suite, 10, 5);
  addCrossCallInterpLinDSG(suite, 5, 8);

  // Textbook operators vs. optimized operators (small grids; speed reference, not judged)
  addTextbookOperator(suite, "quad", "cc", 0, 3, 6);
  addTextbookOperator(suite, "quad", "equi", 1, 5, 5);
  addTextbookOperator(suite, "interp", "cc", 0, 3, 5);
  addTextbookOperator(suite, "interp", "cc", 0, 5, 4);
  addTextbookOperator(suite, "interplin", "equi", 1, 5, 5);
  addTextbookOperator(suite, "interplin", "equi", 1, 8, 4);

  // Overhead of the exception capture of the operators' parallel regions per work item
  addExceptionCapture(suite, 1024);

  // WP-105: dimension-adaptive refinement engine (bookkeeping, per-call reconstruction and
  // replacement, multi-index set, batch work gate)
  perf::dim_adapt_ref_micro::addCases(suite);

  return suite.main(argc, argv);
}
