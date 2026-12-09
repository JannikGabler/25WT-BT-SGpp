// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file saturating_arithmetic.hpp
 * @brief Saturating products and sums of unsigned counts (e.g. grid points of tensor grids).
 */
#pragma once

#include <cstddef>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace numerics {

/// @brief Returns @p a times @p b, or the largest @c size_t on overflow.
size_t saturatingMultiply(size_t a, size_t b) noexcept;

/// @brief Returns @p a plus @p b, or the largest @c size_t on overflow.
size_t saturatingAdd(size_t a, size_t b) noexcept;

}  // namespace numerics
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
