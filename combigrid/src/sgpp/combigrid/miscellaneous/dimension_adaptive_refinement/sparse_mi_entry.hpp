// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sparse_mi_entry.hpp
 * @brief One non-zero component of a level multi-index in sparse form.
 */
#pragma once

#include <cstdint>
#include <sgpp/combigrid/type_defs.hpp>

namespace sgpp {
namespace combigrid {

namespace misc {
namespace dim_adapt_ref {

/**
 * @brief One component (dimension, level) of a level multi-index in sparse form.
 *
 * A sparse key lists the non-zero components of a multi-index by increasing dimension. Probes
 * (keys being searched for) may also contain components with level 0, which count as absent.
 */
struct SparseMIEntry {
  uint32_t dim;  ///< Dimension of the component.
  LvlType lvl;   ///< Level of the component.

  /// @brief Component-wise equality.
  bool operator==(const SparseMIEntry&) const = default;
};

}  // namespace dim_adapt_ref
}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
