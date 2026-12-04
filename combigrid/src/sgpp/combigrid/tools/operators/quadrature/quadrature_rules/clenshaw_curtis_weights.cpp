// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <cmath>
#include <complex>
#include <cstddef>
#include <sgpp/combigrid/tools/defines/dependencies_defines.hpp>
#include <sgpp/combigrid/tools/fourier/discrete_fourier_transform.hpp>
#include <sgpp/combigrid/tools/numerics/compensated_sum.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_rules/chebyshev_integrals.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_rules/clenshaw_curtis_weights.hpp>
#include <span>
#include <vector>

/*
 * Waldvogel's method: the weights on [-1, 1] of the m + 1 nodes are w_k = c_k / m * (1 - s_k)
 * with c_0 = c_m = 1, else 2, and s_k = sum_{j=1..m/2} b_j / (4j^2 - 1) * cos(2 pi j k / m),
 * b_j = 1 for j = m/2 (even m), else 2. Both s_k and the weights are symmetric under k -> m - k,
 * so only k <= m/2 is computed and every weight is written together with its mirror image: the
 * weights are symmetric bitwise, and the weights on [0, 1], w01[i] = w[m - i] / 2, need no
 * reversal.
 */

namespace sgpp {
namespace combigrid {

namespace tools {
namespace quadrature {

namespace {

/**
 * Fills @p c (length m) with the even entries c[j] = A[2j] of the length-2m input of
 * Waldvogel's method (its odd entries are 0): c[0] = 0 and c[j] = c[m - j] = b_j / (4j^2 - 1) for
 * j = 1, ..., m/2. Returns A_N = c[m/2] for even m, else 0.
 */
double buildEvenInput(const std::span<double> c) {
  const size_t m = c.size();
  c[0] = 0.0;

  for (size_t j = 1; j <= m / 2; ++j) {
    const double bj = ((m % 2 == 0) && (j == m / 2)) ? 1.0 : 2.0;
    const double factor = bj * cosineSumCoefficient(j);  // bj / (4j^2 - 1): bj is a power of two

    c[j] = factor;
    c[m - j] = factor;  // The same entry for j = m/2 (even m)
  }

  return (m % 2 == 0) ? c[m / 2] : 0.0;
}

/// Writes the weight on [0, 1] of the node @p k <= m/2 (m = out.size() - 1) from the sum @p s
/// = s_k to @p out and its mirror image.
void writeSymmetricWeight(const size_t k, const double s, const std::span<double> out) {
  const size_t m = out.size() - 1;
  const double ck = (k == 0) ? 1.0 : 2.0;  // c_k = c_{m-k}; k = m/2 < m as m >= 1
  const double weight = 0.5 * (ck / static_cast<double>(m) * (1.0 - s));
  out[k] = weight;
  out[m - k] = weight;
}

/**
 * Returns the table cos(2 pi r / m), r = 0, ..., m - 1. The arguments are reduced exactly
 * (fourier::reducedAngle; the entries r and m - r share 2 pi min(r, m - r) / m), so every entry is
 * accurate to a few units of eps and the table is symmetric bitwise.
 */
std::vector<double> unitRootCosines(const size_t m) {
  std::vector<double> cosines(m);

  for (size_t r = 0; r <= m / 2; r++) {
    const double value = std::cos(fourier::reducedAngle(2 * r, m));
    cosines[r] = value;
    cosines[(m - r) % m] = value;  // The same entry for r = 0 and for r = m/2 (even m)
  }

  return cosines;
}

/**
 * Returns s_k = sum_{j=1..m/2} c[j] cos(2 pi j k / m) for k <= m/2 (m = cosines.size(), c as
 * from buildEvenInput, cosines from unitRootCosines), the cosines looked up at the index
 * (j k) mod m and the terms summed compensated (Neumaier): the error is about one eps
 * independently of m, as for the FFT.
 */
double cosineSum(const size_t k, const std::span<const double> c,
                 const std::span<const double> cosines) {
  const size_t m = cosines.size();
  assert(k <= m / 2 && c.size() == m);

  numerics::CompensatedSum<double> sum;
  size_t r = 0;  // (j k) mod m; r + k < 2 m as k < m
  for (size_t j = 1; j <= m / 2; j++) {
    r += k;
    if (r >= m) r -= m;
    sum.add(c[j] * cosines[r]);
  }

  return sum.value();
}

}  // namespace

void genClenshawCurtisWeights(const std::span<double> out) {
  if (out.empty()) {
    return;
  } else if (out.size() == 1) {
    out[0] = 1.0;
    return;
  }

#ifdef SGPP_COMBIGRID_HAVE_FFT
  genClenshawCurtisWeightsFFT(out);
#else
  genClenshawCurtisWeightsNaive(out);
#endif
}

/**
 * Waldvogel computes s_k from the real parts of the FFT of a length-2m vector A whose odd entries
 * are 0; its even entries c[j] = A[2j] give the same bins by a real FFT of length m:
 * Re DFT_2m(A)[k] = DFT_m(c)[k] = sum_j c[j] cos(2 pi j k / m), which is real and symmetric
 * (DFT_m(c)[m - k] = DFT_m(c)[k]), and s_k = (DFT_m(c)[k] + (-1)^k A_N) / 2 (the sum counts the
 * j = m/2 term of even m twice, s_k once). The input is built in @p out itself.
 */
void genClenshawCurtisWeightsFFT(const std::span<double> out) {
  fourier::requireFFTBackend();
  assert(out.size() >= 2);

  const size_t m = out.size() - 1;
  const double A_N = buildEvenInput(out.first(m));

  std::vector<std::complex<double>> spectrum(m / 2 + 1);
  fourier::forwardRealDFT(out.first(m), spectrum);

  for (size_t k = 0; k <= m / 2; k++) {
    const double sign = (k % 2 == 0) ? 1.0 : -1.0;  // (-1)^k, equal to (-1)^(m-k) if A_N != 0
    writeSymmetricWeight(k, 0.5 * (spectrum[k].real() + sign * A_N), out);
  }
}

/**
 * The cosines come from a table with exactly reduced arguments, not from the Chebyshev recurrence
 * cos((j + 1) phi) = 2 cos(phi) cos(j phi) - cos((j - 1) phi): its error grows with the number of
 * steps (measured against a long double evaluation of the closed form: 70 eps / m at m = 99,
 * 1.4e4 eps / m at m = 2048), the table and the compensated sum stay below 3 eps / m for
 * m <= 4096, like the FFT.
 */
void genClenshawCurtisWeightsNaive(const std::span<double> out) {
  assert(out.size() >= 2);

  const size_t m = out.size() - 1;
  const std::vector<double> cosines = unitRootCosines(m);

  std::vector<double> c(m);
  buildEvenInput(c);

  for (size_t k = 0; k <= m / 2; k++) {
    writeSymmetricWeight(k, cosineSum(k, c, cosines), out);
  }
}

}  // namespace quadrature
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
