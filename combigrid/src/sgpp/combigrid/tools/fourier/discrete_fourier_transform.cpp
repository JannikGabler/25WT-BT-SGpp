// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <bit>
#include <cassert>
#include <cmath>
#include <complex>
#include <cstddef>
#include <cstdint>
#include <numbers>
#include <sgpp/base/exception/dependency_exception.hpp>
#include <sgpp/combigrid/tools/defines/dependencies_defines.hpp>
#include <sgpp/combigrid/tools/fourier/discrete_fourier_transform.hpp>
#include <span>
#include <vector>

// Select the FFT backend from the SCons flags. Eigen is preferred if both are enabled, as its FFT
// is 1.2-3.7x faster than Armadillo's for the real transform lengths of the Clenshaw-Curtis
// weights.
#if defined(USE_EIGEN)
#include <eigen3/unsupported/Eigen/FFT>
#elif defined(USE_ARMADILLO)
#include <armadillo>
#endif

namespace sgpp {
namespace combigrid {

namespace tools {
namespace fourier {

namespace {

#ifdef SGPP_COMBIGRID_HAVE_FFT

/**
 * Unnormalized forward discrete Fourier transforms of complex vectors. One object serves all
 * transforms of a computation: Eigen computes the twiddle factors of a length (one sincos per
 * entry) once per object.
 */
class ForwardComplexDFT {
 public:
  /// Writes the transform of @p in to @p out (both of the same length).
  void operator()(const std::span<const std::complex<double>> in,
                  const std::span<std::complex<double>> out) {
    assert(in.size() == out.size());
    if (in.size() == 1) {  // The identity (Eigen's kissfft fails for length 1)
      out[0] = in[0];
      return;
    }

#if defined(USE_EIGEN)
    fft_.fwd(out.data(), in.data(), static_cast<Eigen::Index>(in.size()));
#elif defined(USE_ARMADILLO)
    arma::cx_vec input(in.size());
    std::ranges::copy(in, input.begin());
    const arma::cx_vec result = arma::fft(input);
    std::ranges::copy(result, out.begin());
#endif
  }

 private:
#if defined(USE_EIGEN)
  Eigen::FFT<double> fft_;
#endif
};

#endif  // SGPP_COMBIGRID_HAVE_FFT

}  // namespace

void requireFFTBackend() {
#ifndef SGPP_COMBIGRID_HAVE_FFT
  throw base::dependency_exception(
      "FFT backend (EIGEN or ARMADILLO) is required but not available. Please make sure SG++ is "
      "built including EIGEN or ARMADILLO.");
#endif
}

double reducedAngle(const uint64_t p, const uint64_t n) {
  const uint64_t r = p % (2 * n);
  const double signedR = (r > n) ? -static_cast<double>(2 * n - r) : static_cast<double>(r);
  return std::numbers::pi * signedR / static_cast<double>(n);
}

std::complex<double> unitRoot(const uint64_t p, const uint64_t n) {
  const double angle = reducedAngle(p, n);
  return {std::cos(angle), std::sin(angle)};
}

void forwardRealDFT(const std::span<const double> in,
                    const std::span<std::complex<double>> spectrum) {
  requireFFTBackend();
  assert(!in.empty() && spectrum.size() == in.size() / 2 + 1);

  if (in.size() == 1) {  // The identity (Eigen's kissfft fails for length 1)
    spectrum[0] = in[0];
    return;
  }

#if defined(USE_EIGEN)
  // Only the first half of the spectrum (the input is real): for lengths divisible by 4, Eigen
  // computes it by a complex transform of half the length
  Eigen::FFT<double> fft;
  fft.SetFlag(Eigen::FFT<double>::HalfSpectrum);
  fft.fwd(spectrum.data(), in.data(), static_cast<Eigen::Index>(in.size()));
#elif defined(USE_ARMADILLO)
  arma::vec input(in.size());
  std::ranges::copy(in, input.begin());
  const arma::cx_vec full = arma::fft(input);
  std::copy_n(full.begin(), spectrum.size(), spectrum.begin());
#endif
}

void convolveCyclicallyConjugated(const std::span<std::complex<double>> input,
                                  const std::span<std::complex<double>> kernel) {
  requireFFTBackend();
  assert(input.size() == kernel.size() && std::has_single_bit(input.size()));

#ifdef SGPP_COMBIGRID_HAVE_FFT
  ForwardComplexDFT forward;
  std::vector<std::complex<double>> kernelSpectrum(kernel.size());
  forward(kernel, kernelSpectrum);
  forward(input, kernel);  // kernel: the spectrum of the input
  for (size_t i = 0; i < kernel.size(); i++) kernel[i] = std::conj(kernel[i] * kernelSpectrum[i]);
  forward(kernel, input);
#endif
}

}  // namespace fourier
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
