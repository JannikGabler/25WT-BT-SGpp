// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file batch_loop.hpp
 * @brief Loop over the multi-indices of an indicator batch, in parallel above a work gate, with
 * exceptions carried out of the parallel region.
 */
#pragma once

#include <cstddef>
#include <optional>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

/**
 * @brief Whether @ref forEachInBatch runs @p mis in parallel: at least two multi-indices with at
 * least @c constants::dim_adapt_ref::MIN_BATCH_POINTS_FOR_CONCURRENCY grid points together.
 */
bool runsInParallel(const DimAdaptRefContext& context, std::span<const size_t> mis) noexcept;

/**
 * @brief Calls @p body(pos, scratch) for every position @c pos of @p mis (multi-indices of
 * @p context, e.g. @c DimAdaptRefBatch::mis), for indicators' @c computeBatch.
 *
 * In parallel (@ref runsInParallel): one multi-index per work item, dynamic schedule in the
 * order of @p mis (largest first for a batch), one @p Scratch per thread constructed from
 * @p scratchArgs; an exception of @p body or of a scratch constructor is rethrown after the
 * region (@c tools::parallel::ParallelExceptionCapture; the remaining work items are skipped).
 * Serially otherwise (one scratch). Inside a caller's parallel region the team has one thread.
 *
 * Write results by position (e.g. into the batch's buffers): the order in which positions are
 * processed depends on the threads. Keep the per-point loop of @p body a named function: GCC
 * may stop inlining it or change its FMA contraction when it is written inline in the work item.
 */
template <typename Scratch, typename Body, typename... ScratchArgs>
void forEachInBatch(const DimAdaptRefContext& context, const std::span<const size_t> mis,
                    const Body& body, const ScratchArgs&... scratchArgs) {
  if (!runsInParallel(context, mis)) {
    Scratch scratch(scratchArgs...);
    for (size_t pos = 0; pos < mis.size(); pos++) body(pos, scratch);
    return;
  }
  parallel::ParallelExceptionCapture exceptions;
#pragma omp parallel
  {
    std::optional<Scratch> scratch = exceptions.construct<Scratch>(scratchArgs...);
#pragma omp for schedule(dynamic, 1)
    for (size_t pos = 0; pos < mis.size(); pos++) {
      exceptions.run([&]() { body(pos, *scratch); });
    }
  }
  exceptions.rethrowIfFailed();
}

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
