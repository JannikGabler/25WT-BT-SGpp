// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <stdexcept>
#include <string>

namespace sgpp {
namespace combigrid {

namespace tools {

base::DataVector normalizeDataVector(const base::DataVector& point, const HyperCubeArea& area) {
  if (point.size() != area.size()) {
    throw std::invalid_argument("The point has " + std::to_string(point.size()) +
                                " coordinates, but the domain has " + std::to_string(area.size()) +
                                " dimensions.");
  }

  base::DataVector result(point);

  for (size_t dim = 0; dim < result.size(); dim++) {
    result[dim] -= area[dim].first;
    result[dim] /= area[dim].second - area[dim].first;
  }

  return result;
}

base::DataVector denormalizeDataVector(const base::DataVector& point, const HyperCubeArea& area) {
  assert(point.size() == area.size());

  base::DataVector result(point);

  for (size_t dim = 0; dim < point.size(); dim++) {  // Transform on to the area
    result[dim] = mapToDomain(result[dim], area[dim].first, area[dim].second - area[dim].first);
  }

  return result;
}

}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
