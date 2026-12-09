// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_hash.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_key_index.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_set.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/sparse_mi_entry.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/state_reconstruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

namespace {

using misc::dim_adapt_ref::MISet;
using misc::dim_adapt_ref::SparseMIEntry;

/// Inserts the tensor grids of @p grid with their coefficients.
void insertStoredMIs(const SparseGridBase& grid, MISet& set) {
  const LvlMIVec& levels = grid.getLevels();
  const std::span<const CTCoeffType> coefficients = grid.getCoefficients();
  std::vector<SparseMIEntry> key;
  for (size_t tg = 0; tg < grid.nTG(); tg++) {
    const LvlMIView mi = levels[tg];
    key.clear();
    for (size_t dim = 0; dim < mi.size(); dim++) {
      if (mi[dim] != 0) key.push_back({static_cast<uint32_t>(dim), mi[dim]});
    }
    set.insertWithCoefficient(key, misc::dim_adapt_ref::MIKeyIndex::hashOf(key), coefficients[tg]);
  }
}

/// Inserts the backward neighbour of @p idx in the dimension of @p key[pos] (coefficient 0).
uint32_t insertBackwardNeighbour(MISet& set, const uint32_t idx,
                                 const std::span<const SparseMIEntry> key, const size_t pos,
                                 std::vector<SparseMIEntry>& scratch) {
  scratch.assign(key.begin(), key.end());
  const SparseMIEntry e = key[pos];
  const uint64_t hash = misc::dim_adapt_ref::changedHash(set.hash(idx), e.dim, e.lvl, e.lvl - 1);
  if (e.lvl == 1) {
    scratch.erase(scratch.begin() + static_cast<std::ptrdiff_t>(pos));
  } else {
    scratch[pos].lvl--;
  }
  return set.insertWithCoefficient(scratch, hash, 0);
}

}  // namespace

void reconstructState(const SparseGridBase& grid, const bool storesZeroCoeffs, MISet& set,
                      std::vector<uint8_t>& isMaximal) {
  assert(set.size() == 0);
  insertStoredMIs(grid, set);
  isMaximal.assign(set.size(), 1);
  std::vector<SparseMIEntry> key, scratch;
  for (uint32_t idx = 0; idx < set.size(); idx++) {
    const std::span<const SparseMIEntry> stored = set.entries(idx);
    key.assign(stored.begin(), stored.end());  // insertions below may move the stored keys
    for (size_t pos = 0; pos < key.size(); pos++) {
      uint32_t j = set.findNeighbour(idx, key[pos].dim, key[pos].lvl - 1);
      if (j == MISet::NONE) {
        if (storesZeroCoeffs) {
          throw std::invalid_argument("refine: the grid's multi-index set is not downwards closed");
        }
        j = insertBackwardNeighbour(set, idx, key, pos, scratch);
        isMaximal.push_back(1);
      }
      isMaximal[j] = 0;
    }
  }
}

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
