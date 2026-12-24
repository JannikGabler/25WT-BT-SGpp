// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file normalization.hpp
 * @brief Affine mapping between @f$[0,1]^d@f$ and an axis-aligned domain.
 */
#pragma once

#include <cmath>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/type_defs.hpp>

namespace sgpp {
namespace combigrid {
namespace tools {

/**
 * @brief Maps the coordinate @p unit from @f$[0,1]@f$ onto
 * @f$[\mathrm{lower}, \mathrm{lower} + \mathrm{width}]@f$: @c std::fma(unit, width, lower)
 * (one rounding).
 *
 * The one mapping of all operators onto the domain: the domain node lines are the
 * unit lines mapped by it, the linear interpolation maps the corners of its cells, so all pass
 * bitwise identical points to the source function, which a source-function cache relies on for hits
 * across operators. Pinned to the fused operation, so that the result does not depend on whether
 * the compiler contracts a multiplication and an addition (without hardware FMA, @c std::fma is
 * a correctly rounded library call).
 *
 * @param unit  Coordinate in @f$[0,1]@f$.
 * @param lower Lower bound of the domain in this dimension.
 * @param width Width of the domain in this dimension (upper - lower).
 * @return Coordinate in the domain.
 */
inline double mapToDomain(const double unit, const double lower, const double width) {
  return std::fma(unit, width, lower);
}

/**
 * @brief Maps @p point from @p area onto @f$[0,1]^d@f$.
 *
 * Component @c k of the result is
 * @c (point[k] - area[k].first) / (area[k].second - area[k].first).
 *
 * The operators normalize their evaluation point with it, so its size check is theirs, too.
 *
 * @param point Point in problem coordinates.
 * @param area  Hyper-rectangular source domain.
 * @return The normalized point.
 * @throws std::invalid_argument if @p point does not have one coordinate per dimension of @p area.
 */
base::DataVector normalizeDataVector(const base::DataVector& point, const HyperCubeArea& area);

/**
 * @brief Maps @p point from @f$[0,1]^d@f$ onto @p area.
 *
 * Component @c k of the result is
 * @c area[k].first + point[k] * (area[k].second - area[k].first), computed by
 * @ref mapToDomain.
 *
 * @param point Normalized point (one coordinate per dimension of @p area).
 * @param area  Hyper-rectangular target domain.
 * @return The point in problem coordinates.
 */
base::DataVector denormalizeDataVector(const base::DataVector& point, const HyperCubeArea& area);

}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
