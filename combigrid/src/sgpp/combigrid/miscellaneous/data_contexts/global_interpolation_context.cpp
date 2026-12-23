// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org
#include <cstddef>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/global_interpolation_context.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/tools/collections/vector_bytes.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/global_interpolation_tools.hpp>

namespace sgpp {
namespace combigrid {

namespace misc {

GlobalInterpContext::GlobalInterpContext(const SparseGrid& grid,
                                         const DimOverrides<InterpolationMethod>& method)
    : sparseGrid(grid),
      methodOfDim(method.valuesOr(
          tools::global_interpolation::methodsOfFamilies(grid.getCoreAttributes()))),
      weightTable(grid, NodeWeightFuncs(&tools::global_interpolation::genWeightsOfFamily, method,
                                        grid.nDim())) {}

size_t GlobalInterpContext::memoryBytes() const noexcept {
  return sizeof(*this) - sizeof(weightTable) + tools::vectorBytes(methodOfDim) +
         weightTable.memoryBytes();
}

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
