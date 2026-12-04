// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <atomic>
#include <exception>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <utility>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace parallel {

void ParallelExceptionCapture::rethrowIfFailed() const {
  if (failed_.load(std::memory_order_acquire)) {
    std::rethrow_exception(exception_);
  }
}

void ParallelExceptionCapture::capture(std::exception_ptr exception) noexcept {
  // Only the first capture writes the exception; the join before rethrowIfFailed publishes it.
  if (!failed_.exchange(true, std::memory_order_acq_rel)) {
    exception_ = std::move(exception);
  }
}

}  // namespace parallel
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
