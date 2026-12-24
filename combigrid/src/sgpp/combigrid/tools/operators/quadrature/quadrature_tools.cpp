// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <memory>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_funcs.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/weighted_sum_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/flat_nested_vector/flat_nested_vector.hpp>
#include <sgpp/combigrid/miscellaneous/operators/value_types/scalar_values.hpp>
#include <sgpp/combigrid/miscellaneous/operators/value_types/vector_values.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_options.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/tools/operators/cross_call/cross_call_operator_data_tools.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_tools.hpp>
#include <sgpp/combigrid/tools/operators/weighted_sum/weighted_sum_tools.hpp>
#include <sgpp/combigrid/tools/parallel/for_each_with_scratch.hpp>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

using sgpp::combigrid::misc::NodeWeightTable;
using sgpp::combigrid::misc::WeightedSumScratch;
using sgpp::combigrid::tools::parallel::ParallelExceptionCapture;

namespace sgpp {
namespace combigrid {

namespace tools {
namespace quadrature {

namespace {

/**
 * Calls @p process(tgIdx, scratch) for every tensor grid of @p sparseGrid in parallel, with a
 * scratch per thread for m = @p nOutputs (0 for a scalar source function). Before, the threads
 * start the weights missing in @p weightTable (largest first, no barrier).
 */
template <typename Process>
void forEachTensorGrid(const SparseGrid& sparseGrid, const NodeWeightTable& weightTable,
                       const size_t nOutputs, const Process& process) {
  const bool computeRows = !weightTable.allRowsComputed();  // The same choice in all threads

  parallel::forEachWithScratch(
      sparseGrid.nTG(), [&]() { return WeightedSumScratch(sparseGrid.nDim(), nOutputs); }, process,
      [&](ParallelExceptionCapture& exceptions) {
        if (computeRows) weightTable.computeAllRows(exceptions);
      });
}

// Prepares the row loop over @p tg with its 1D quadrature weights.
void prepareTensorGrid(const TensorGridView tg, const NodeWeightTable& weightTable,
                       WeightedSumScratch& scratch) {
  const LvlMIView lvls = tg.getLevels();
  weighted_sum::setUpIterDims(
      tg, [&](const size_t dim) { return weightTable.weights(dim, lvls[dim]).data(); }, scratch);
}

}  // namespace

std::vector<double> estimateTensorGrids(const SparseGrid& sparseGrid,
                                        const NodeWeightTable& weightTable,
                                        const SourceFunc& sourceFunc) {
  std::vector<double> estimates(sparseGrid.nTG());
  forEachTensorGrid(sparseGrid, weightTable, 0,
                    [&](const size_t tgIdx, WeightedSumScratch& scratch) {
                      const TensorGridView tg = sparseGrid.getDomainTensorGrid(tgIdx).tensorGrid;
                      estimates[tgIdx] = processTensorGrid(sourceFunc, tg, weightTable, scratch);
                    });
  return estimates;
}

misc::FlatNestedVec<double, 2> estimateTensorGrids(const SparseGrid& sparseGrid,
                                                   const NodeWeightTable& weightTable,
                                                   const VectorSourceFunc& sourceFunc) {
  const size_t nOutputs = sourceFunc.nOutputs();
  misc::FlatNestedVec<double, 2> estimates(sparseGrid.nTG(), nOutputs);
  forEachTensorGrid(sparseGrid, weightTable, nOutputs,
                    [&](const size_t tgIdx, WeightedSumScratch& scratch) {
                      const TensorGridView tg = sparseGrid.getDomainTensorGrid(tgIdx).tensorGrid;
                      processTensorGrid(sourceFunc, tg, weightTable, scratch, estimates[tgIdx]);
                    });
  return estimates;
}

double processTensorGrid(const SourceFunc& sourceFunc, const TensorGridView tg,
                         const NodeWeightTable& weightTable, WeightedSumScratch& scratch) {
  if (tg.nGP() == 0) return 0.0;

  prepareTensorGrid(tg, weightTable, scratch);
  return weighted_sum::sumOverRows(misc::ScalarValues(sourceFunc), scratch);
}

void processTensorGrid(const VectorSourceFunc& sourceFunc, const TensorGridView tg,
                       const NodeWeightTable& weightTable, WeightedSumScratch& scratch,
                       const std::span<double> out) {
  assert(out.size() == sourceFunc.nOutputs());
  assert(scratch.valueBuffer.size() ==
         misc::VectorValues::bufferSize(sourceFunc.nOutputs(), WeightedSumScratch::N_ACCS));

  if (tg.nGP() == 0) {
    std::ranges::fill(out, 0.0);
    return;
  }

  prepareTensorGrid(tg, weightTable, scratch);
  const misc::VectorValues values(sourceFunc, scratch.valueBuffer);
  values.store(weighted_sum::sumOverRows(values, scratch), out.data());
}

void genWeightsOfFamily(const NodeSet& set, const std::span<double> out) {
  set.nodeFamily()->getQuadRule()->genWeights(set, out);
}

// The interpolation keeps a table of the same type: the keys tell them apart. The weights of
// given rules belong to the call, not to the grid: never kept.
std::shared_ptr<const misc::NodeWeightTable> getWeightTable(const SparseGrid& sparseGrid,
                                                            const QuadratureOptions& options) {
  static constexpr misc::CrossCallOperatorDataDescriptor DESCRIPTOR{
      .operatorName = "quadrature (SparseGrid)",
      .description = "1D quadrature weights per distinct node set of the grid",
      .key = "quadrature weights"};
  options.rule.checkNDim(sparseGrid.nDim());
  return cross_operator_call::getOperatorData<misc::NodeWeightTable>(
      sparseGrid, options.useCrossCallOperatorDataCache && options.rule.isEmpty(), DESCRIPTOR,
      [&]() {
        return std::make_unique<misc::NodeWeightTable>(
            sparseGrid,
            misc::NodeWeightFuncs(&genWeightsOfFamily, options.rule, sparseGrid.nDim()));
      });
}

}  // namespace quadrature
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
