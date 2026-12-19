// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <memory>
#include <sgpp/combigrid/miscellaneous/node_cache/node_line_data.hpp>
#include <sgpp/combigrid/node_cache/node_line.hpp>
#include <sgpp/combigrid/node_cache/node_line_key.hpp>
#include <span>
#include <utility>

namespace sgpp {
namespace combigrid {

NodeLine::NodeLine(std::shared_ptr<const misc::NodeLineItem> item) noexcept
    : item_(std::move(item)) {
  assert(item_ == nullptr || item_->state.load() == misc::NodeLineItem::READY);
}

std::span<const double> NodeLine::nodes(const bool includeBoundary) const noexcept {
  assert(item_ != nullptr);

  const std::span<const double> all(item_->value.nodes.get(), item_->value.nNodes);
  return includeBoundary ? all : all.subspan(1, all.size() - 2);
}

size_t NodeLine::nStoredNodes() const noexcept {
  assert(item_ != nullptr);
  return item_->value.nNodes;
}

const NodeLineKey& NodeLine::key() const noexcept {
  assert(item_ != nullptr);
  return item_->key;
}

NodeLine::operator bool() const noexcept { return item_ != nullptr; }

}  // namespace combigrid
}  // namespace sgpp
