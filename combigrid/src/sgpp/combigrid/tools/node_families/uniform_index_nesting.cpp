// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cstddef>
#include <optional>
#include <sgpp/combigrid/tools/node_families/uniform_index_nesting.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace uniform_index_nesting {

bool isNested(const GPCntType nInner, const GPCntType nInnerFiner) {
  return nInner <= nInnerFiner && (size_t{nInnerFiner} + 1) % (size_t{nInner} + 1) == 0;
}

std::optional<std::vector<GPCntType>> positionsInFinerSet(const GPCntType nInner,
                                                          const GPCntType nInnerFiner) {
  if (!isNested(nInner, nInnerFiner)) return std::nullopt;

  // The ratio exceeds GPCntType only for nInner = 0 (no positions)
  const auto ratio = static_cast<GPCntType>((size_t{nInnerFiner} + 1) / (size_t{nInner} + 1));
  std::vector<GPCntType> positions(nInner);
  for (GPCntType i = 0; i < nInner; i++) {
    positions[i] = (i + 1) * ratio - 1;
  }
  return positions;
}

}  // namespace uniform_index_nesting
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
