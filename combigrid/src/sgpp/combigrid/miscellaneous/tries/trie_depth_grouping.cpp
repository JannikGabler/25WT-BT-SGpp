// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cstddef>
#include <sgpp/combigrid/miscellaneous/tries/trie_depth_grouping.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

/// Sequential reads of the row-major input; each depth of the grouping then reads one contiguous
/// column instead of every d-th entry of all rows.
void copyColumns(const LvlMIVecView levels, const std::span<const size_t> dims,
                 std::vector<LvlType>& columns, std::vector<LvlType>& maxLvls) {
  const size_t n = levels.nMI();
  columns.resize(dims.size() * n);
  maxLvls.assign(dims.size(), 0);
  for (size_t i = 0; i < n; i++) {
    for (size_t depth = 0; depth < dims.size(); depth++) {
      const LvlType lvl = levels(i, dims[depth]);
      columns[depth * n + i] = lvl;
      maxLvls[depth] = std::max(maxLvls[depth], lvl);
    }
  }
}

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
