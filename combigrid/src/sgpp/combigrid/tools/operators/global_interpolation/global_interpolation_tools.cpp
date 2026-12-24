// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <memory>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/global_interpolation_context.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_funcs.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/global_interpolation_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/weighted_sum_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/flat_nested_vector/flat_nested_vector.hpp>
#include <sgpp/combigrid/miscellaneous/operators/value_types/scalar_values.hpp>
#include <sgpp/combigrid/miscellaneous/operators/value_types/vector_values.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation_options.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/tools/operators/cross_call/cross_call_operator_data_tools.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/global_interpolation_tools.hpp>
#include <sgpp/combigrid/tools/operators/weighted_sum/weighted_sum_tools.hpp>
#include <sgpp/combigrid/tools/parallel/for_each_with_scratch.hpp>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

using sgpp::combigrid::misc::GlobalInterpScratch;
using sgpp::combigrid::misc::WeightedSumScratch;
using sgpp::combigrid::tools::parallel::ParallelExceptionCapture;

namespace sgpp {
namespace combigrid {

namespace tools {
namespace global_interpolation {

namespace {

/**
 * Calls @p process(tgIdx, scratch) for every tensor grid of @p sparseGrid in parallel, with a
 * scratch per thread for m = @p nOutputs (0 for a scalar source function). Before, the threads
 * start the weights of the interpolation methods missing in @p context (largest first, no barrier).
 */
template <typename Process>
void forEachTensorGrid(const SparseGrid& sparseGrid, const misc::GlobalInterpContext& context,
                       const size_t nOutputs, const Process& process) {
  const bool computeRows =
      !context.weightTable.allRowsComputed();  // The same choice in all threads

  parallel::forEachWithScratch(
      sparseGrid.nTG(),
      [&]() {
        return GlobalInterpScratch(sparseGrid.nDim(), sparseGrid.getMaxTGSumOverGPCntsPerDim(),
                                   nOutputs);
      },
      process,
      [&](ParallelExceptionCapture& exceptions) {
        if (computeRows) context.weightTable.computeAllRows(exceptions);
      });
}

/// Prepares the row loop over @p tg with the 1D basis values at @p normPoint as weights.
void prepareTensorGrid(const base::DataVector& normPoint, const TensorGridView& tg,
                       const TensorGridView& unitTG, const misc::GlobalInterpContext& context,
                       GlobalInterpScratch& scratch) {
  fillBasisValues(normPoint, unitTG, context, scratch);

  const double* next = scratch.basisValues.data();
  weighted_sum::setUpIterDims(
      tg, [&](const size_t dim) { return std::exchange(next, next + tg.nGPInDim(dim)); },
      scratch.rows);
}

}  // namespace

std::vector<double> estimateTensorGrids(const SparseGrid& sparseGrid,
                                        const misc::GlobalInterpContext& context,
                                        const SourceFunc& sourceFunc,
                                        const base::DataVector& normPoint) {
  std::vector<double> values(sparseGrid.nTG());
  forEachTensorGrid(sparseGrid, context, 0, [&](const size_t tgIdx, GlobalInterpScratch& scratch) {
    values[tgIdx] =
        processTensorGrid(sourceFunc, normPoint, sparseGrid.getDomainTensorGrid(tgIdx).tensorGrid,
                          sparseGrid.getUnitTensorGrid(tgIdx).tensorGrid, context, scratch);
  });
  return values;
}

misc::FlatNestedVec<double, 2> estimateTensorGrids(const SparseGrid& sparseGrid,
                                                   const misc::GlobalInterpContext& context,
                                                   const VectorSourceFunc& sourceFunc,
                                                   const base::DataVector& normPoint) {
  const size_t nOutputs = sourceFunc.nOutputs();
  misc::FlatNestedVec<double, 2> values(sparseGrid.nTG(), nOutputs);
  forEachTensorGrid(
      sparseGrid, context, nOutputs, [&](const size_t tgIdx, GlobalInterpScratch& scratch) {
        processTensorGrid(sourceFunc, normPoint, sparseGrid.getDomainTensorGrid(tgIdx).tensorGrid,
                          sparseGrid.getUnitTensorGrid(tgIdx).tensorGrid, context, scratch,
                          values[tgIdx]);
      });
  return values;
}

double processTensorGrid(const SourceFunc& sourceFunc, const base::DataVector& normPoint,
                         const TensorGridView& tg, const TensorGridView& unitTG,
                         const misc::GlobalInterpContext& context, GlobalInterpScratch& scratch) {
  if (tg.nDim() == 0 || tg.nGP() == 0) {
    return 0;
  }

  prepareTensorGrid(normPoint, tg, unitTG, context, scratch);

  return weighted_sum::sumOverRows(misc::ScalarValues(sourceFunc), scratch.rows);
}

void processTensorGrid(const VectorSourceFunc& sourceFunc, const base::DataVector& normPoint,
                       const TensorGridView& tg, const TensorGridView& unitTG,
                       const misc::GlobalInterpContext& context, GlobalInterpScratch& scratch,
                       const std::span<double> out) {
  assert(out.size() == sourceFunc.nOutputs());
  assert(scratch.rows.valueBuffer.size() ==
         misc::VectorValues::bufferSize(sourceFunc.nOutputs(), WeightedSumScratch::N_ACCS));

  if (tg.nDim() == 0 || tg.nGP() == 0) {
    std::ranges::fill(out, 0.0);
    return;
  }

  prepareTensorGrid(normPoint, tg, unitTG, context, scratch);

  const misc::VectorValues values(sourceFunc, scratch.rows.valueBuffer);
  values.store(weighted_sum::sumOverRows(values, scratch.rows), out.data());
}

void fillBasisValues(const base::DataVector& normPoint, const TensorGridView& unitTG,
                     const misc::GlobalInterpContext& context, GlobalInterpScratch& scratch) {
  assert(normPoint.size() >= unitTG.nDim());

  base::DataVector& basisValues = scratch.basisValues;
  basisValues.resize(unitTG.sumOfGPCntsPerDim());
  const LvlMIView lvls = unitTG.getLevels();
  size_t offset = 0;

  for (size_t dim = 0; dim < unitTG.nDim(); dim++) {
    // The nodes straight from the grid's node line (no copy)
    const std::span<const double> nodes = unitTG.nodesInDim(dim);
    context.methodOfDim[dim]->basisValues(
        normPoint[dim], nodes, context.weightTable.weights(dim, lvls[dim]),
        std::span<double>(basisValues.data() + offset, nodes.size()));
    offset += nodes.size();
  }
}

void genWeightsOfFamily(const NodeSet& set, const std::span<double> out) {
  set.nodeFamily()->getInterpolationMethod()->genWeights(set, out);
}

std::vector<InterpolationMethod> methodsOfFamilies(const SGCoreAttributes& coreAttributes) {
  std::vector<InterpolationMethod> methods;
  methods.reserve(coreAttributes.nDim());
  for (const NodeFamily& nodeFamily : coreAttributes.getNodeFamilies()) {
    methods.push_back(nodeFamily->getInterpolationMethod());
  }
  return methods;
}

// The context of given methods belongs to the call, not to the grid: never kept.
std::shared_ptr<const misc::GlobalInterpContext> getContext(
    const SparseGrid& sparseGrid, const GlobalInterpolationOptions& options) {
  static constexpr misc::CrossCallOperatorDataDescriptor DESCRIPTOR{
      .operatorName = "interpolate (SparseGrid)",
      .description = "1D interpolation methods and their weights per distinct node set of the grid",
      .key = "interpolation weights"};
  options.method.checkNDim(sparseGrid.nDim());
  return cross_operator_call::getOperatorData<misc::GlobalInterpContext>(
      sparseGrid, options.useCrossCallOperatorDataCache && options.method.isEmpty(), DESCRIPTOR,
      [&]() { return std::make_unique<misc::GlobalInterpContext>(sparseGrid, options.method); });
}

}  // namespace global_interpolation
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
