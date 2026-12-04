// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file discrete_fourier_transform_test.cpp
 * @brief Boost.Test cases for @c tools::fourier: exactly reduced angles and roots of unity
 * against long double references, the real DFT and the conjugated cyclic convolution against
 * direct long double sums (with an FFT backend), and the exceptions of every transform and FFT
 * weight generator without one.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <cmath>
#include <complex>
#include <cstddef>
#include <cstdint>
#include <numbers>
#include <random>
#include <sgpp/base/exception/dependency_exception.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/fejer_first_quadrature_rule.hpp>
#include <sgpp/combigrid/tools/defines/dependencies_defines.hpp>
#include <sgpp/combigrid/tools/fourier/discrete_fourier_transform.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_rules/clenshaw_curtis_weights.hpp>
#include <vector>

namespace {

namespace fourier = sgpp::combigrid::tools::fourier;
using Complex = std::complex<double>;
using LongComplex = std::complex<long double>;

constexpr long double PI_L = std::numbers::pi_v<long double>;

/// e^{i 2 pi a / N} in long double, the argument reduced in integers
LongComplex longUnitRoot(const uint64_t a, const uint64_t N) {
  const long double angle = 2.0L * PI_L * static_cast<long double>(a % N) / N;
  return {std::cos(angle), std::sin(angle)};
}

std::vector<Complex> randomComplex(const size_t n, std::mt19937& rng) {
  std::uniform_real_distribution<double> dist(-1.0, 1.0);
  std::vector<Complex> v(n);
  for (Complex& z : v) z = {dist(rng), dist(rng)};
  return v;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(tools_fourier_discrete_fourier_transform)

BOOST_AUTO_TEST_CASE(reduced_angles_and_unit_roots) {
  const uint64_t big = (uint64_t{1} << 40) + 12345;
  for (const uint64_t n : {1u, 2u, 3u, 7u, 64u, 131071u}) {
    for (const uint64_t p : {uint64_t{0}, uint64_t{1}, n, 2 * n, 3 * n + 1, big, big * 7 + n}) {
      // Reference: the residue in (-n, n] times pi / n in long double
      const uint64_t r = p % (2 * n);
      const long double signedR = (r > n) ? -static_cast<long double>(2 * n - r) : r;
      const long double reference = PI_L * signedR / n;

      const double angle = fourier::reducedAngle(p, n);
      BOOST_CHECK(angle > -std::numbers::pi && angle <= std::numbers::pi);
      BOOST_CHECK_SMALL(static_cast<double>(angle - reference), 1e-15);

      const Complex root = fourier::unitRoot(p, n);
      BOOST_CHECK_SMALL(static_cast<double>(root.real() - std::cos(reference)), 1e-15);
      BOOST_CHECK_SMALL(static_cast<double>(root.imag() - std::sin(reference)), 1e-15);
    }
  }
}

#ifdef SGPP_COMBIGRID_HAVE_FFT

BOOST_AUTO_TEST_CASE(real_dft_matches_direct_sum) {
  std::mt19937 rng(42);
  std::uniform_real_distribution<double> dist(-1.0, 1.0);
  for (const size_t N : {1u, 2u, 3u, 4u, 5u, 15u, 16u, 31u, 64u, 81u, 97u, 128u}) {
    std::vector<double> in(N);
    for (double& x : in) x = dist(rng);
    std::vector<Complex> spectrum(N / 2 + 1);
    fourier::forwardRealDFT(in, spectrum);

    for (size_t k = 0; k <= N / 2; k++) {
      LongComplex reference = 0.0L;
      for (size_t j = 0; j < N; j++)
        reference += static_cast<long double>(in[j]) * std::conj(longUnitRoot(j * k, N));
      const double error = static_cast<double>(std::abs(LongComplex(spectrum[k]) - reference));
      BOOST_CHECK_MESSAGE(error <= 1e-14 * static_cast<double>(N),
                          "N = " << N << ", k = " << k << ": " << error);
    }
  }
}

BOOST_AUTO_TEST_CASE(conjugated_cyclic_convolution_matches_direct_sum) {
  std::mt19937 rng(7);
  for (const size_t M : {1u, 2u, 4u, 8u, 64u, 256u}) {
    const std::vector<Complex> b = randomComplex(M, rng);
    const std::vector<Complex> h = randomComplex(M, rng);
    std::vector<Complex> input = b;
    std::vector<Complex> kernel = h;
    fourier::convolveCyclicallyConjugated(input, kernel);

    for (size_t k = 0; k < M; k++) {
      LongComplex convolution = 0.0L;
      for (size_t j = 0; j < M; j++) {
        convolution += LongComplex(b[j]) * LongComplex(h[(k + M - j) % M]);
      }
      const LongComplex expected = static_cast<long double>(M) * std::conj(convolution);
      const double error = static_cast<double>(std::abs(LongComplex(input[k]) - expected));
      BOOST_CHECK_MESSAGE(error <= 1e-13 * static_cast<double>(M),
                          "M = " << M << ", k = " << k << ": " << error);
    }
  }
}

BOOST_AUTO_TEST_CASE(fft_backend_is_available) {
  BOOST_CHECK_NO_THROW(fourier::requireFFTBackend());
}

#else

BOOST_AUTO_TEST_CASE(transforms_throw_without_fft_backend) {
  using sgpp::base::dependency_exception;
  BOOST_CHECK_THROW(fourier::requireFFTBackend(), dependency_exception);

  std::vector<double> real(8, 1.0);
  std::vector<Complex> spectrum(5);
  BOOST_CHECK_THROW(fourier::forwardRealDFT(real, spectrum), dependency_exception);

  std::vector<Complex> input(8, 1.0), kernel(8, 1.0);
  BOOST_CHECK_THROW(fourier::convolveCyclicallyConjugated(input, kernel), dependency_exception);

  // The FFT weight generators throw before writing, for every size
  for (const size_t n : {1u, 2u, 9u}) {
    std::vector<double> weights(n, -1.0);
    BOOST_CHECK_THROW(sgpp::combigrid::tools::quadrature::genClenshawCurtisWeightsFFT(weights),
                      dependency_exception);
    BOOST_CHECK_THROW(
        sgpp::combigrid::quadrature_rules::FejerFirstQuadRule::genFejerWeightsFFTInplace(weights),
        dependency_exception);
    for (const double w : weights) BOOST_CHECK_EQUAL(w, -1.0);
  }
}

#endif  // SGPP_COMBIGRID_HAVE_FFT

BOOST_AUTO_TEST_SUITE_END()
