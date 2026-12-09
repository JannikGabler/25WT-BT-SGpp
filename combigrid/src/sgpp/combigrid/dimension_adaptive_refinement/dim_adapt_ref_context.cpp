// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cstddef>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/tools/numerics/saturating_arithmetic.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

size_t DimAdaptRefContext::nGP(const size_t idx) const noexcept {
  const LvlMIView mi = getMI(idx);

  size_t product = 1;
  for (size_t dim = 0; dim < mi.size(); dim++) {
    product = tools::numerics::saturatingMultiply(product, nodeHandler_.nNodes(dim, mi[dim]));
  }

  return product;
}

size_t DimAdaptRefContext::find(const std::span<const LvlType> mi) const noexcept {
  return mi.size() == nDim() ? closure_.find(mi) : NOT_FOUND;
}

}  // namespace combigrid
}  // namespace sgpp
