// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method_base.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/increment_weights.hpp>
#include <sgpp/combigrid/tools/parallel/for_each_with_scratch.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

namespace {

constexpr size_t NONE = std::numeric_limits<size_t>::max();
// Points per work item: their weights of one node fill a cache line.
constexpr size_t POINT_BLOCK = 8;
// Per node: its weights at the points of a block.
using PointBlockWeights = std::vector<std::array<double, POINT_BLOCK>>;

// Per node of the level: the index of the bitwise equal node of the coarser level, or NONE.
std::vector<size_t> matchNodes(const std::span<const double> nodes,
                               const std::span<const double> coarseNodes) {
  std::vector<size_t> coarseOfNode(nodes.size(), NONE);
  size_t i = 0;

  for (size_t j = 0; j < nodes.size(); j++) {
    while (i < coarseNodes.size() && coarseNodes[i] < nodes[j]) {
      i++;
    }

    if (i < coarseNodes.size() && coarseNodes[i] == nodes[j]) {
      coarseOfNode[j] = i;
    }
  }

  return coarseOfNode;
}

// The coarse nodes @p matched (per node of the level, or NONE) does not contain.
std::vector<size_t> unmatchedNodes(const std::span<const size_t> matched, const size_t nCoarse) {
  std::vector<size_t> unmatched;
  size_t next = 0;
  for (const size_t i : matched) {
    if (i == NONE) continue;
    for (; next < i; next++) unmatched.push_back(next);
    next = i + 1;
  }
  for (; next < nCoarse; next++) unmatched.push_back(next);
  return unmatched;
}

// The basis values of @p nodes at the coordinates @p dim of the block @p points, point after
// point; 0 for the missing points of an incomplete block (so all loops over a block have a fixed
// length).
std::vector<double> basisAt(const InterpolationMethodBase& method,
                            const std::span<const double> nodes,
                            const std::span<const double> methodWeights, const size_t dim,
                            const std::span<const base::DataVector> points) {
  std::vector<double> basis(POINT_BLOCK * nodes.size());
  if (nodes.empty()) return basis;

  for (size_t p = 0; p < points.size(); p++) {
    method.basisValues(points[p][dim], nodes, methodWeights,
                       std::span<double>(basis).subspan(p * nodes.size(), nodes.size()));
  }
  return basis;
}

// Subtracts byNode[j] * byPoint[p] from the weight of node j at point p of the block.
void subtractProducts(const std::span<const double> byNode,
                      const std::array<double, POINT_BLOCK>& byPoint, PointBlockWeights& weights) {
  for (size_t j = 0; j < byNode.size(); j++) {
    for (size_t p = 0; p < POINT_BLOCK; p++) {
      weights[j][p] -= byNode[j] * byPoint[p];
    }
  }
}

// The level, the level below and how their nodes match.
struct LevelPair {
  const InterpolationMethodBase& method;
  std::span<const double> nodes, methodWeights;
  std::span<const double> coarseNodes, coarseMethodWeights;
  size_t dim;
  std::vector<size_t> coarseOfNode;  ///< See @ref matchNodes.
  std::vector<size_t> unmatched;     ///< See @ref unmatchedNodes.
};

// Computes the weights of all nodes at a block of points.
void computeBlock(const LevelPair& level, const std::span<const base::DataVector> points,
                  PointBlockWeights& weights) {
  const size_t n = level.nodes.size(), nCoarse = level.coarseNodes.size();
  std::vector<double> basis =
      basisAt(level.method, level.nodes, level.methodWeights, level.dim, points);
  const std::vector<double> coarse =
      basisAt(level.method, level.coarseNodes, level.coarseMethodWeights, level.dim, points);

  for (size_t j = 0; j < n; j++) {
    const size_t i = level.coarseOfNode[j];
    for (size_t p = 0; p < POINT_BLOCK; p++) {
      weights[j][p] = basis[p * n + j] - ((i == NONE) ? 0.0 : coarse[p * nCoarse + i]);
    }
  }

  const std::span<double> atCoarseNode(basis.data(), n);  // The basis is not needed anymore
  for (const size_t i : level.unmatched) {
    level.method.basisValues(level.coarseNodes[i], level.nodes, level.methodWeights, atCoarseNode);
    std::array<double, POINT_BLOCK> atPoints{};
    for (size_t p = 0; p < POINT_BLOCK; p++) {
      atPoints[p] = coarse[p * nCoarse + i];
    }
    subtractProducts(atCoarseNode, atPoints, weights);
  }
}

}  // namespace

// A work item is a block of points, computed in buffers of its own of a few node lines:
// contiguous, so that the loops over the unmatched nodes stay in the cache, and the threads write
// common cache lines only when they copy their results to @p out.
void incrementWeights(const InterpolationMethodBase& method, const std::span<const double> nodes,
                      const std::span<const double> methodWeights,
                      const std::span<const double> coarseNodes,
                      const std::span<const double> coarseMethodWeights, const size_t dim,
                      const std::span<const base::DataVector> unitPoints, double* const out) {
  const size_t n = nodes.size(), nPoints = unitPoints.size();
  if (n == 0) return;

  LevelPair level{method, nodes, methodWeights, coarseNodes, coarseMethodWeights, dim, {}, {}};
  level.coarseOfNode = matchNodes(nodes, coarseNodes);
  level.unmatched = unmatchedNodes(level.coarseOfNode, coarseNodes.size());

  const auto process = [&](const size_t block, PointBlockWeights& weights) {
    const size_t begin = block * POINT_BLOCK, size = std::min(POINT_BLOCK, nPoints - begin);
    computeBlock(level, unitPoints.subspan(begin, size), weights);
    for (size_t j = 0; j < n; j++) {
      for (size_t p = 0; p < size; p++) {
        out[j * nPoints + begin + p] = weights[j][p];
      }
    }
  };

  const size_t nBlocks = (nPoints + POINT_BLOCK - 1) / POINT_BLOCK;
  if (n < constants::dim_adapt_ref::INCREMENT_WEIGHTS_MIN_NODES_FOR_CONCURRENCY) {
    PointBlockWeights weights(n);
    for (size_t block = 0; block < nBlocks; block++) {
      process(block, weights);
    }
  } else {
    parallel::forEachWithScratch(nBlocks, [&]() { return PointBlockWeights(n); }, process);
  }
}

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
