// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org
#include <algorithm>
#include <cassert>
#include <memory>
#include <optional>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_funcs.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/quadrature_context.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/quadrature_scratch.hpp>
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
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

using sgpp::combigrid::misc::QuadratureContext;
using sgpp::combigrid::misc::QuadratureScratch;
using sgpp::combigrid::misc::WeightedSumScratch;
using sgpp::combigrid::tools::parallel::ParallelExceptionCapture;

namespace sgpp {
namespace combigrid {

namespace tools {
namespace quadrature {

std::vector<double> estimateTensorGrids(const QuadratureContext& context,
                                        const SourceFunc& sourceFunc) {
  const SparseGrid& sparseGrid = context.sparseGrid;
  const size_t nTG = sparseGrid.nTG();

  std::vector<double> estimates(nTG);
  ParallelExceptionCapture exceptions;  // Exceptions must not leave the parallel region
  const bool computeRows =
      !context.weightTable.allRowsComputed();  // The same choice in all threads

#pragma omp parallel
  {
    std::optional<QuadratureScratch> scratch =
        exceptions.construct<QuadratureScratch>(sparseGrid.nDim());
    if (computeRows) context.weightTable.computeAllRows(exceptions);  // Nowait

    // Tensor grids differ in size by orders of magnitude -> Dynamic scheduling; Stored largest
    // first
#pragma omp for schedule(dynamic) nowait
    for (size_t tgIdx = 0; tgIdx < nTG; tgIdx++) {
      exceptions.run([&]() {
        estimates[tgIdx] = processTensorGrid(
            context, sourceFunc, sparseGrid.getDomainTensorGrid(tgIdx).tensorGrid, *scratch);
      });
    }
  }
  exceptions.rethrowIfFailed();

  return estimates;
}

misc::FlatNestedVec<double, 2> estimateTensorGrids(const QuadratureContext& context,
                                                   const VectorSourceFunc& sourceFunc) {
  const SparseGrid& sparseGrid = context.sparseGrid;
  const size_t nTG = sparseGrid.nTG();
  const size_t nOutputs = sourceFunc.nOutputs();

  misc::FlatNestedVec<double, 2> estimates(nTG, nOutputs);
  ParallelExceptionCapture exceptions;  // Exceptions must not leave the region
  const bool computeRows =
      !context.weightTable.allRowsComputed();  // The same choice in all threads

#pragma omp parallel
  {
    std::optional<QuadratureScratch> scratch =
        exceptions.construct<QuadratureScratch>(sparseGrid.nDim(), nOutputs);
    if (computeRows) context.weightTable.computeAllRows(exceptions);  // Nowait

    // Tensor grids differ in size by orders of magnitude -> Dynamic scheduling; Stored largest
    // first
#pragma omp for schedule(dynamic) nowait
    for (size_t tgIdx = 0; tgIdx < nTG; tgIdx++) {
      exceptions.run([&]() {
        processTensorGrid(context, sourceFunc, sparseGrid.getDomainTensorGrid(tgIdx).tensorGrid,
                          *scratch, estimates[tgIdx]);
      });
    }
  }
  exceptions.rethrowIfFailed();

  return estimates;
}

double processTensorGrid(const QuadratureContext& context, const SourceFunc& sourceFunc,
                         const TensorGridView tg, QuadratureScratch& scratch) {
  assert(tg.nDim() == context.sparseGrid.nDim());

  if (tg.nGP() == 0) {
    return 0;
  }

  prepareTensorGrid(context, tg, scratch);

  return weighted_sum::sumOverRows(misc::ScalarValues(sourceFunc), scratch.rows);
}

void processTensorGrid(const QuadratureContext& context, const VectorSourceFunc& sourceFunc,
                       const TensorGridView tg, QuadratureScratch& scratch,
                       const std::span<double> out) {
  assert(tg.nDim() == context.sparseGrid.nDim());
  assert(out.size() == sourceFunc.nOutputs());
  assert(scratch.rows.valueBuffer.size() ==
         misc::VectorValues::bufferSize(sourceFunc.nOutputs(), WeightedSumScratch::N_ACCS));

  if (tg.nGP() == 0) {
    std::ranges::fill(out, 0.0);
    return;
  }

  prepareTensorGrid(context, tg, scratch);

  const misc::VectorValues values(sourceFunc, scratch.rows.valueBuffer);
  values.store(weighted_sum::sumOverRows(values, scratch.rows), out.data());
}

/**
 * Prepares the row loop over @p tg (weighted_sum::sumOverRows): 1D quadrature weights, iterated
 * dimensions.
 */
void prepareTensorGrid(const QuadratureContext& context, const TensorGridView tg,
                       QuadratureScratch& scratch) {
  getWeights(context, tg, scratch);
  weighted_sum::setUpIterDims(tg, scratch.rows);
}

void getWeights(const QuadratureContext& context, const TensorGridView tg,
                QuadratureScratch& scratch) {
  const LvlMIView lvls = tg.getLevels();
  const double** const weightsOfDim = scratch.rows.weightsOfDim.data();

  for (size_t dim = 0; dim < tg.nDim(); dim++) {
    weightsOfDim[dim] = context.weightTable.weights(dim, lvls[dim]).data();
  }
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
