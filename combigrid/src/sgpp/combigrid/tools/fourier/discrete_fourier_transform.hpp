// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file discrete_fourier_transform.hpp
 * @brief Discrete Fourier transforms by the FFT backend selected at build time (Eigen or
 * Armadillo) and exactly reduced roots of unity.
 *
 * All uses of the FFT backends are in this file's translation unit: without a backend (neither
 * the SCons flag @c USE_EIGEN nor @c USE_ARMADILLO; @c SGPP_COMBIGRID_HAVE_FFT undefined) the
 * transforms throw @c base::dependency_exception.
 */
#pragma once

#include <complex>
#include <cstdint>
#include <span>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace fourier {

/**
 * @brief Throws @c base::dependency_exception if no FFT backend (Eigen or Armadillo) is
 * enabled, else does nothing.
 */
void requireFFTBackend();

/**
 * @brief Returns @f$\pi p / n@f$ for @p p reduced modulo @f$2n@f$ into @f$(-n, n]@f$ in integer
 * arithmetic: the angle of @f$e^{i \pi p / n}@f$ in @f$(-\pi, \pi]@f$, accurate to a few units of
 * eps also for large @p p (an unreduced argument would carry an absolute error of about eps times
 * its size).
 * @param p Exponent (any size).
 * @param n Denominator (@c > 0).
 */
double reducedAngle(uint64_t p, uint64_t n);

/**
 * @brief Returns @f$e^{i \pi p / n}@f$ from @ref reducedAngle.
 * @param p Exponent (any size).
 * @param n Denominator (@c > 0).
 */
std::complex<double> unitRoot(uint64_t p, uint64_t n);

/**
 * @brief Writes the bins @f$0, \ldots, \lfloor N/2 \rfloor@f$ of the unnormalized forward
 * discrete Fourier transform of the real vector @p in (length @f$N \ge 1@f$) to @p spectrum.
 *
 * The cost depends on the prime factors of @f$N@f$ (the backends' mixed-radix FFTs run an
 * @f$O(p^2)@f$ step for a large prime factor @f$p@f$).
 *
 * @param in Input of length @f$N@f$.
 * @param spectrum Output, of length @f$\lfloor N/2 \rfloor + 1@f$.
 * @throws base::dependency_exception without an FFT backend.
 */
void forwardRealDFT(std::span<const double> in, std::span<std::complex<double>> spectrum);

/**
 * @brief Overwrites @p input with the complex conjugate of its cyclic convolution with
 * @p kernel, times the length @f$M@f$ (a power of two).
 *
 * @f$\mathrm{conj}(F(\mathrm{conj}(F b \cdot F h)))@f$ is @f$M@f$ times the inverse transform of
 * @f$F b \cdot F h@f$, so all three transforms are forward ones and share one plan of the
 * backend (Eigen computes the twiddle factors of a length once per plan). Undo with
 * @f$\mathrm{conj}(\cdot) / M@f$ (exact) where the result is used.
 *
 * @param input Input @f$b@f$; output @f$M \, \mathrm{conj}(b \circledast h)@f$.
 * @param kernel Kernel @f$h@f$ of the same length; overwritten (scratch).
 * @throws base::dependency_exception without an FFT backend.
 */
void convolveCyclicallyConjugated(std::span<std::complex<double>> input,
                                  std::span<std::complex<double>> kernel);

}  // namespace fourier
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
