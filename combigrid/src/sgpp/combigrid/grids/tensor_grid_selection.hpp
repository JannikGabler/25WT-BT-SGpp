// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file tensor_grid_selection.hpp
 * @brief Selects which tensor grids of a sparse grid an accessor covers: those with a non-zero
 * combination coefficient or all of the stored downwards closure.
 */
#pragma once

namespace sgpp {
namespace combigrid {

/**
 * @brief Selects which tensor grids of a sparse grid an accessor of @c SparseGridBase covers.
 *
 * A grid stores the whole downwards closure of its tensor grids, those with a non-zero
 * combination coefficient first. The accessors without a selection use the grid type's default
 * (@c SparseGridBase::getDefaultTGSelection: @c NonZeroCoeff for a @c SparseGrid, whose operators
 * combine only those, @c All for a @c DeltasSparseGrid, whose operators use every multi-index).
 *
 * @code
 * const SparseGrid grid(genInstr);
 * grid.nTG();                       // tensor grids with a non-zero coefficient (the default)
 * grid.nTG(TGSelection::All);       // the whole stored downwards closure
 * @endcode
 */
enum class TGSelection {
  NonZeroCoeff,  ///< The tensor grids with a non-zero combination coefficient (a prefix).
  All            ///< All tensor grids of the stored downwards closure.
};

}  // namespace combigrid
}  // namespace sgpp
