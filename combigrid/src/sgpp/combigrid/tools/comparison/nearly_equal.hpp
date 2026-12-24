// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file nearly_equal.hpp
 * @brief Floating-point equality with combined absolute and relative tolerances.
 */
#pragma once

namespace sgpp {
namespace combigrid {
namespace tools {

/**
 * @brief Tests if two values are nearly equal.
 *
 * Returns @c true if @c |a - b| is at most @p abs_tol or at most @c rel_tol *
 * @c max(|a|,|b|). Combining absolute and relative tolerance avoids
 * pathological behavior near zero (where pure relative tolerances fail)
 * and at large magnitudes (where pure absolute tolerances fail).
 *
 * @param a       First value.
 * @param b       Second value.
 * @param abs_tol Absolute tolerance.
 * @param rel_tol Relative tolerance.
 */
bool nearlyEqual(double a, double b, double abs_tol = 1e-12, double rel_tol = 1e-12);

}  // namespace tools
}  // namespace combigrid
}  // namespace sgpp
