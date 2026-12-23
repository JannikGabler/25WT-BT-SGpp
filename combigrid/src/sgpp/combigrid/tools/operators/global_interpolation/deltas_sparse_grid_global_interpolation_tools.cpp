// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <memory>
#include <numeric>
#include <optional>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/deltas_sparse_grid_global_interpolation_index.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/generic_dsg_operator_context.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/delta_weighted_sum_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/flat_nested_vector/flat_nested_vector.hpp>
#include <sgpp/combigrid/miscellaneous/tensor_grid/tensor_grid_combination_technique_data.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation_options.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/operators/cross_call/cross_call_operator_data_tools.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/deltas_sparse_grid_global_interpolation_tools.hpp>
#include <sgpp/combigrid/tools/operators/weighted_sum/deltas_sparse_grid_weighted_sum_tools.hpp>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <span>
#include <vector>

using sgpp::combigrid::misc::DeltaWeightedSumScratch;
using sgpp::combigrid::misc::DSGGlobalInterpIndex;
using sgpp::combigrid::misc::FlatNestedVec;
using sgpp::combigrid::misc::GenericDSGOperatorContext;
using sgpp::combigrid::tools::dsg_weighted_sum::processDeltaTensorGrid;

namespace sgpp {
namespace combigrid {
namespace tools {
namespace dsg_global_interpolation {

namespace {

/**
 * The passes of a call in one parallel region: starts the weights of the interpolation methods
 * missing in the index (largest first, no barrier), fills the basis values of the query point into
 * @p weights (all rows, largest first), then, after the barrier of the first loop, calls
 * process(tgIdx, scratch) for every delta tensor grid of
 * @p deltasSparseGrid in the grid's order (largest first; dynamic scheduling as in the deltas
 * sparse grid quadrature: they differ in size by orders of magnitude), with a scratch per thread
 * (m = @p nOutputs, 0 for a scalar source function). The first exception inside the region
 * (interpolation methods, source function, allocations) is rethrown after it; the remaining rows
 * and delta tensor grids are skipped.
 *
 * No work gate: a gate on the number of grid points cannot see the cost of the source function.
 */
template <typename Process>
void runPasses(const DSGGlobalInterpIndex& index, const DeltasSparseGrid& deltasSparseGrid,
               const base::DataVector& normPoint, FlatNestedVec<double, 3>& weights,
               const size_t nOutputs, Process&& process) {
  const std::span<const size_t> rowsBySize = index.rowsBySize();
  const size_t nTG = deltasSparseGrid.nTG();
  tools::parallel::ParallelExceptionCapture exceptions;
  const bool computeRows =
      !index.methodWeightTable().allRowsComputed();  // The same choice in all threads

#pragma omp parallel
  {
    std::optional<std::vector<double>> regular =
        exceptions.construct<std::vector<double>>(index.maxRowSize());

    if (computeRows) index.methodWeightTable().computeAllRows(exceptions);  // Nowait

#pragma omp for schedule(dynamic)
    for (size_t k = 0; k < rowsBySize.size(); k++) {
      exceptions.run(
          [&]() { fillBasisValuesOfRow(index, normPoint, rowsBySize[k], *regular, weights); });
    }

    std::optional<DeltaWeightedSumScratch> scratch = exceptions.construct<DeltaWeightedSumScratch>(
        deltasSparseGrid.nDim(), deltasSparseGrid.getMaxTGSumOverGPCntsPerDim(), nOutputs);

#pragma omp for schedule(dynamic)
    for (size_t tgIdx = 0; tgIdx < nTG; tgIdx++) {
      exceptions.run([&]() { process(tgIdx, *scratch); });
    }
  }
  exceptions.rethrowIfFailed();
}

}  // namespace

// The index with the weights of given methods belongs to the call, not to the grid: never kept.
std::shared_ptr<const DSGGlobalInterpIndex> getIndex(const DeltasSparseGrid& deltasSparseGrid,
                                                     const GlobalInterpolationOptions& options) {
  static constexpr misc::CrossCallOperatorDataDescriptor DESCRIPTOR{
      .operatorName = "interpolate (DeltasSparseGrid)",
      .description =
          "index: trie of the combination coefficients, regular 1D nodes, weights of the "
          "interpolation methods and delta orders per (dimension, level)",
      .key = ""};
  options.method.checkNDim(deltasSparseGrid.nDim());
  return cross_operator_call::getOperatorData<DSGGlobalInterpIndex>(
      deltasSparseGrid, options.useCrossCallOperatorDataCache && options.method.isEmpty(),
      DESCRIPTOR,
      [&]() { return std::make_unique<DSGGlobalInterpIndex>(deltasSparseGrid, options.method); });
}

void fillBasisValuesOfRow(const DSGGlobalInterpIndex& index, const base::DataVector& normPoint,
                          const size_t row, const std::span<double> regular,
                          FlatNestedVec<double, 3>& weights) {
  const std::span<const double> nodes = index.nodes(row);
  const std::span<double> rowValues = regular.first(nodes.size());
  index.method(row).basisValues(normPoint[index.rowDim(row)], nodes, index.methodWeights(row),
                                rowValues);

  const std::span<const GPCntType> deltaOrder = index.deltaOrder(row);
  double* const dst = weights.data() + index.weightStart(row);
  for (size_t k = 0; k < deltaOrder.size(); k++) {
    dst[k] = rowValues[deltaOrder[k]];
  }
}

FlatNestedVec<double, 3> compBasisValues(const DSGGlobalInterpIndex& index,
                                         const base::DataVector& normPoint) {
  assert(normPoint.size() == index.nDim());

  FlatNestedVec<double, 3> weights = index.weightLayout();
  std::vector<double> regular(index.maxRowSize());
  for (size_t row = 0; row < index.nRows(); row++) {
    fillBasisValuesOfRow(index, normPoint, row, regular, weights);
  }
  return weights;
}

double evaluateInterpolant(const DSGGlobalInterpIndex& index,
                           const DeltasSparseGrid& deltasSparseGrid,
                           const base::DataVector& normPoint, const SourceFunc& sourceFunc) {
  assert(normPoint.size() == index.nDim());

  FlatNestedVec<double, 3> weights = index.weightLayout();
  const GenericDSGOperatorContext context{
      .deltasSparseGrid = deltasSparseGrid, .weights1D = weights, .coeffTrie = index.coeffTrie()};
  std::vector<double> tgSums(deltasSparseGrid.nTG());

  runPasses(index, deltasSparseGrid, normPoint, weights, 0,
            [&](const size_t tgIdx, DeltaWeightedSumScratch& scratch) {
              tgSums[tgIdx] = processDeltaTensorGrid(
                  context, sourceFunc, deltasSparseGrid.getDomainTensorGrid(tgIdx), scratch);
            });

  return std::accumulate(tgSums.begin(), tgSums.end(), 0.0);
}

void evaluateInterpolant(const DSGGlobalInterpIndex& index,
                         const DeltasSparseGrid& deltasSparseGrid,
                         const base::DataVector& normPoint, const VectorSourceFunc& sourceFunc,
                         const std::span<double> result) {
  assert(normPoint.size() == index.nDim());
  assert(result.size() == sourceFunc.nOutputs());

  const size_t nOutputs = result.size();
  FlatNestedVec<double, 3> weights = index.weightLayout();
  const GenericDSGOperatorContext context{
      .deltasSparseGrid = deltasSparseGrid, .weights1D = weights, .coeffTrie = index.coeffTrie()};
  std::vector<double> tgSums(deltasSparseGrid.nTG() * nOutputs);

  runPasses(index, deltasSparseGrid, normPoint, weights, nOutputs,
            [&](const size_t tgIdx, DeltaWeightedSumScratch& scratch) {
              processDeltaTensorGrid(context, sourceFunc,
                                     deltasSparseGrid.getDomainTensorGrid(tgIdx), scratch,
                                     std::span<double>(tgSums.data() + tgIdx * nOutputs, nOutputs));
            });

  std::ranges::fill(result, 0.0);
  for (size_t tgIdx = 0; tgIdx < deltasSparseGrid.nTG(); tgIdx++) {
    for (size_t k = 0; k < nOutputs; k++) {
      result[k] += tgSums[tgIdx * nOutputs + k];
    }
  }
}

}  // namespace dsg_global_interpolation
}  // namespace tools
}  // namespace combigrid
}  // namespace sgpp
