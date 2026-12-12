// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file downwards_closedness.hpp
 * @brief The downwards-closedness check of multi-index lists behind
 * @c MIVecView::isDownwardsClosed.
 *
 * Defined in the header for every element type. It includes no multi-index list header (only a
 * forward declaration of @c MIVecView, the body is dependent): @c multiindex_vector_view.hpp
 * includes it before defining @c MIVecView, so an include of a list header here, or of
 * @c type_defs.hpp (which needs the complete list headers), would form an include cycle.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/miscellaneous/hashing/mi_hash_index.hpp>
#include <sgpp/combigrid/tools/multiindex/multiindex_utilities.hpp>

namespace sgpp {
namespace combigrid {

// Forward declaration
template <typename T>
class MIVecView;

namespace tools {
namespace mi {

/**
 * @brief Returns whether the multi-index list @p mis is downwards closed (see
 * @c MIVecView::isDownwardsClosed).
 * @tparam T Element type; instantiated for @c unsigned @c int (@c LvlType) in the @c .cpp.
 */
template <typename T>
bool isDownwardsClosed(MIVecView<T> mis) {
  const size_t nMI = mis.nMI(), nDim = mis.nDim();
  const T* const rows = mis.data();
  misc::MIHashIndex index;
  index.reserve(nMI);
  for (size_t idx = 0; idx < nMI; idx++) index.append(hashOf(mis[idx]));
  bool closed = true;

#pragma omp parallel for schedule(static) if (nMI >= constants::mi_vec::DWC_MIN_MI_FOR_CONCURRENCY)
  for (size_t idx = 0; idx < nMI; idx++) {
    bool stillClosed;
#pragma omp atomic read
    stillClosed = closed;
    if (!stillClosed) continue;

    for (size_t dim = 0; dim < nDim; dim++) {
      const T lvl = rows[idx * nDim + dim];
      if (lvl > 0 && findNeighbourRow(index, rows, nDim, idx, dim, static_cast<T>(lvl - 1)) ==
                         misc::MIHashIndex::NOT_FOUND) {
#pragma omp atomic write
        closed = false;
        break;
      }
    }
  }
  return closed;
}

}  // namespace mi
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
