// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <memory>
#include <optional>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/deltas_sparse_grid_quadrature_index.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/generic_dsg_operator_context.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_funcs.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/delta_weighted_sum_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_overrides/dimension_overrides.hpp>
#include <sgpp/combigrid/miscellaneous/flat_nested_vector/flat_nested_vector.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature_options.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/tools/operators/cross_call/cross_call_operator_data_tools.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/deltas_sparse_grid_quadrature_tools.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_tools.hpp>
#include <sgpp/combigrid/tools/operators/weighted_sum/deltas_sparse_grid_weighted_sum_tools.hpp>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/deltas_sparse_grid_generation.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/sparse_grid_node_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

using sgpp::combigrid::misc::DeltaWeightedSumScratch;
using sgpp::combigrid::misc::FlatNestedVec;
using sgpp::combigrid::misc::GenericDSGOperatorContext;
using sgpp::combigrid::tools::deltas_sparse_grid_generation::compNodeIdxLvlMapFuncs;
using sgpp::combigrid::tools::deltas_sparse_grid_generation::mapDeltaNodeIdxToRegular;
using sgpp::combigrid::tools::dsg_weighted_sum::processDeltaTensorGrid;
using sgpp::combigrid::tools::parallel::ParallelExceptionCapture;

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dsg_quadrature {

std::vector<double> estimateDeltaTensorGrids(const GenericDSGOperatorContext& context,
                                             const SourceFunc& sourceFunc) {
  const DeltasSparseGrid& deltasSparseGrid = context.deltasSparseGrid;
  const size_t nTG = deltasSparseGrid.nTG();

  std::vector<double> values(nTG);
  ParallelExceptionCapture exceptions;  // Exceptions must not leave the region

#pragma omp parallel
  {
    std::optional<DeltaWeightedSumScratch> scratch = exceptions.construct<DeltaWeightedSumScratch>(
        deltasSparseGrid.nDim(), deltasSparseGrid.getMaxTGSumOverGPCntsPerDim());

    // Tensor grids differ in size by orders of magnitude -> Dynamic scheduling; Stored largest
    // first
#pragma omp for schedule(dynamic) nowait
    for (size_t tgIdx = 0; tgIdx < nTG; tgIdx++) {
      exceptions.run([&]() {
        values[tgIdx] = processDeltaTensorGrid(
            context, sourceFunc, deltasSparseGrid.getDomainTensorGrid(tgIdx), *scratch);
      });
    }
  }
  exceptions.rethrowIfFailed();

  return values;
}

FlatNestedVec<double, 2> estimateDeltaTensorGrids(const GenericDSGOperatorContext& context,
                                                  const VectorSourceFunc& sourceFunc) {
  const DeltasSparseGrid& deltasSparseGrid = context.deltasSparseGrid;
  const size_t nTG = deltasSparseGrid.nTG();
  const size_t nOutputs = sourceFunc.nOutputs();

  FlatNestedVec<double, 2> values(nTG, nOutputs);
  ParallelExceptionCapture exceptions;  // Exceptions must not leave the region

#pragma omp parallel
  {
    std::optional<DeltaWeightedSumScratch> scratch = exceptions.construct<DeltaWeightedSumScratch>(
        deltasSparseGrid.nDim(), deltasSparseGrid.getMaxTGSumOverGPCntsPerDim(), nOutputs);

    // Tensor grids differ in size by orders of magnitude -> Dynamic scheduling; Stored largest
    // first
#pragma omp for schedule(dynamic) nowait
    for (size_t tgIdx = 0; tgIdx < nTG; tgIdx++) {
      exceptions.run([&]() {
        processDeltaTensorGrid(context, sourceFunc, deltasSparseGrid.getDomainTensorGrid(tgIdx),
                               *scratch, values[tgIdx]);
      });
    }
  }
  exceptions.rethrowIfFailed();

  return values;
}

// TODO: Functionaly decompose this function if feasible regarding runtime (?)
FlatNestedVec<double, 3> comp1DWeights(const DeltasSparseGrid& deltasSparseGrid,
                                       const DimOverrides<QuadRule>& rule) {
  const size_t nDim = deltasSparseGrid.nDim();
  const SGCoreAttributes& coreAttributes = deltasSparseGrid.getCoreAttributes();
  const std::vector<NodeIdxLvlMapFunc> nodeIdxLvlMapFuncs =
      compNodeIdxLvlMapFuncs(deltasSparseGrid);

  FlatNestedVec<double, 3> weights;
  weights.reserveSubVecs(1, nDim);
  // The weights of the regular nodes, sorted by node position; levels with the same nodes, also of
  // different dimensions, share them
  const misc::NodeWeightTable sortedWeights(
      deltasSparseGrid, misc::NodeWeightFuncs(&quadrature::genWeightsOfFamily, rule, nDim));

  for (size_t dim = 0; dim < nDim; dim++) {
    const Lvl2GPCntFunc lvl2GPCntFunc = coreAttributes.getLvl2GPCntFuncForDim(dim);
    weights.appendSubVec(1);  // weights[dim]

    for (LvlType lvl = 0; lvl <= deltasSparseGrid.maxLvl(dim); lvl++) {
      const bool withBoundary = coreAttributes.includesBoundary(dim, lvl);
      const std::span<const double> sortedWeightsOfLvl = sortedWeights.weights(dim, lvl);
      const auto nNodes = static_cast<GPCntType>(sortedWeightsOfLvl.size());
      weights.appendSubVec(2, nNodes);  // weights[dim][lvl]
      // The sub-vector just appended consists of the last nNodes elements.
      const std::span<double> weightsOfLvl = weights.flat().last(nNodes);
      size_t writeIdx = 0;

      for (LvlType deltaLvl = 0; deltaLvl <= lvl; deltaLvl++) {
        const bool deltaWithBoundary = sparse_grid_node_generation::includesBoundary(
            coreAttributes, dim, deltaLvl, /*deltaNodes=*/true);
        const GPCntType nDeltaNodes =
            tools::getDeltaNodeCnt(deltaLvl, lvl2GPCntFunc, deltaWithBoundary);

        for (GPCntType deltaNodeIdx = 0; deltaNodeIdx < nDeltaNodes; deltaNodeIdx++) {
          const GPCntType nodeIdx =
              mapDeltaNodeIdxToRegular(nDeltaNodes, nNodes, deltaLvl, lvl, deltaNodeIdx,
                                       nodeIdxLvlMapFuncs[dim], deltaWithBoundary, withBoundary);

          assert(nodeIdx < nNodes);
          weightsOfLvl[writeIdx++] = sortedWeightsOfLvl[nodeIdx];
        }
      }

      assert(writeIdx == nNodes);
    }
  }

  return weights;
}

// The index with the weights of given rules belongs to the call, not to the grid: never kept.
std::shared_ptr<const misc::DSGQuadIndex> getIndex(
    const DeltasSparseGrid& deltasSparseGrid, const DeltasSparseGridQuadratureOptions& options) {
  static constexpr misc::CrossCallOperatorDataDescriptor DESCRIPTOR{
      .operatorName = "quadrature (DeltasSparseGrid)",
      .description =
          "1D quadrature weights per (dimension, level) in delta order and the trie of "
          "the combination coefficients",
      .key = ""};
  options.rule.checkNDim(deltasSparseGrid.nDim());
  return cross_operator_call::getOperatorData<misc::DSGQuadIndex>(
      deltasSparseGrid, options.useCrossCallOperatorDataCache && options.rule.isEmpty(), DESCRIPTOR,
      [&]() { return std::make_unique<misc::DSGQuadIndex>(deltasSparseGrid, options.rule); });
}

}  // namespace dsg_quadrature
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
