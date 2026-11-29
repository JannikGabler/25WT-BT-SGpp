// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <memory>
#include <sgpp/combigrid/miscellaneous/node_storage/node_line_data.hpp>
#include <sgpp/combigrid/node_storage/node_line.hpp>
#include <sgpp/combigrid/node_storage/node_line_key.hpp>
#include <span>
#include <utility>

namespace sgpp {
namespace combigrid {

NodeLine::NodeLine(std::shared_ptr<const misc::NodeLineData> data) noexcept
    : data_(std::move(data)) {
  assert(data_ == nullptr || data_->state.load() == misc::NodeLineData::READY);
}

std::span<const double> NodeLine::nodes(const bool includeBoundary) const noexcept {
  assert(data_ != nullptr);
  const std::span<const double> all(data_->nodes.get(), data_->nNodes);
  return includeBoundary ? all : all.subspan(1, all.size() - 2);
}

size_t NodeLine::nStoredNodes() const noexcept {
  assert(data_ != nullptr);
  return data_->nNodes;
}

const NodeLineKey& NodeLine::key() const noexcept {
  assert(data_ != nullptr);
  return data_->key;
}

NodeLine::operator bool() const noexcept { return data_ != nullptr; }

}  // namespace combigrid
}  // namespace sgpp
