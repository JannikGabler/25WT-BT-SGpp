// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file type_defs.hpp
 * @brief Central type aliases used across the @c combigrid module.
 *
 * The integer types used to store levels, grid-point counts, and combination
 * coefficients are configurable here. Larger types should be picked when
 * working with higher levels, larger combination coefficients, or larger
 * numbers of grid points; smaller types reduce memory pressure and may
 * improve performance.
 */
#pragma once

#include <cstdint>
#include <functional>
#include <sgpp/combigrid/multiindices/multiindex.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector_view.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

class NodeFamily;  ///< Forward declaration to avoid circular includes.

/******************************************************************************************
-Variable types-
Can be changed to better suit specific needs.
Larger data types are necessary when dealing with higher levels, coefficients, or number of
gridpoints. Smaller data types may increase performance.
******************************************************************************************/

/**
 * @brief Scalar type used to represent a refinement level in a single
 * dimension.
 */
using LvlType = unsigned int;

/**
 * @brief Multi-index of refinement levels, one entry per dimension
 * (level vector @f$\vec{\ell}@f$).
 */
using LvlMI = MI<LvlType>;

/**
 * @brief Vector of level multi-indices, used to enumerate the tensor grids
 * that participate in a combination-technique sparse grid.
 */
using LvlMIVec = MIVec<LvlType>;

/**
 * @brief Read-only, non-owning view of a contiguous range of the level
 * multi-indices stored in an LvlMIVec (see @c MIVec::getView()).
 */
using LvlMIVecView = MIVecView<LvlType>;

/**
 * @brief Read-only, non-owning view of one level multi-index (e.g. of an LvlMIVec).
 */
using LvlMIView = MIView<LvlType>;

/**
 * @brief Scalar type used to represent counts or per-dimension indices of
 * grid points.
 */
using GPCntType = unsigned int;

/**
 * @brief Multi-index of grid-point indices/counts, one entry per dimension.
 */
using GPMI = MI<GPCntType>;

/**
 * @brief Scalar type used to store combination-technique coefficients
 * (the integer weights @f$c_{\vec{\ell}}@f$ multiplying each tensor grid in
 * the combination sum).
 */
using CTCoeffType = int;

/*********************
-Fixed types-
Should not be changed.
*********************/

/**
 * @brief Axis-aligned hyper-rectangular domain, given as a vector of
 * @c (min, max) intervals (one entry per dimension).
 */
using HyperCubeArea = std::vector<std::pair<double, double>>;
// using SourceFunc =
// std::function<double(const base::DataVector&)>;  // double (*)(const sgpp::base::DataVector&);

// using NodeFamily = sgpp::base::DataVector (*)(GPCntType);

/**
 * @brief Function pointer mapping a refinement level to the number of grid
 * points generated at that level (e.g. linear or doubling growth).
 */
using Lvl2GPCntFunc = GPCntType (*)(LvlType);

/**
 * TODO: Document
 */
using NodeIdxLvlMapFunc = GPCntType (*)(GPCntType, LvlType, LvlType);

/**
 * @brief A norm on vectors of values: maps a vector (e.g. the m per-output values of a
 * vector-valued function) to one value @f$\geq 0@f$.
 *
 * Built-in norms: @c maxNorm, @c sumNorm, @c euclideanNorm, @c weightedMaxNorm
 * (@c functions/norms/default_norms.hpp); any callable with this signature can be used.
 */
using VectorNorm = std::function<double(std::span<const double>)>;

}  // namespace combigrid
}  // namespace sgpp
