// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cmath>
#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/operators/output_magnitudes/estimate_output_magnitudes.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/interp_gain_tools.hpp>
#include <sgpp/combigrid/tools/parallel/for_each_with_scratch.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace {

// The largest absolute value of output k over the rows of @p values (one row of @p m outputs per
// point); NaN if one is NaN.
double maxAbsOfOutput(const std::span<const double> values, const size_t m, const size_t k) {
  double result = 0.0;
  for (size_t i = k; i < values.size() && !std::isnan(result); i += m) {
    const double absValue = std::abs(values[i]);

    if (!(absValue <= result)) {  // larger or NaN
      result = absValue;
    }
  }
  return result;
}

}  // namespace

std::vector<double> estimateOutputMagnitudes(const VectorSourceFunc& sourceFunc,
                                             const HyperCubeArea& domain, const size_t nPoints) {
  if (domain.empty() || nPoints == 0) {
    throw std::invalid_argument("estimateOutputMagnitudes: empty domain or no points");
  }

  const size_t m = sourceFunc.nOutputs();
  const std::vector<base::DataVector> unitPoints =
      tools::dim_adapt_ref::uniformUnitPoints(nPoints, domain.size());
  std::vector<double> values(nPoints * m);

  tools::parallel::forEachWithScratch(
      nPoints, [&]() { return base::DataVector(domain.size()); },
      [&](const size_t i, base::DataVector& point) {
        for (size_t dim = 0; dim < domain.size(); dim++) {
          const auto& [lower, upper] = domain[dim];
          point[dim] = tools::mapToDomain(unitPoints[i][dim], lower, upper - lower);
        }
        sourceFunc.evaluate(point, std::span<double>(values).subspan(i * m, m));
      });
  sourceFunc.finishOperatorCall();

  std::vector<double> magnitudes(m);
  for (size_t k = 0; k < m; k++) {
    magnitudes[k] = maxAbsOfOutput(values, m, k);
  }
  return magnitudes;
}

}  // namespace combigrid
}  // namespace sgpp
