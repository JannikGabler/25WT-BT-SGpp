// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file perf_problems.hpp
 * @brief Test problems of the combigrid performance suite: integrands with exact integrals,
 * interpolation targets, deterministic evaluation points and multi-index sets.
 *
 * PROTECTED FILE (see combigrid/perf/README.md): the end-to-end benchmarks and the reference
 * results are defined in terms of these problems. Uses the public API of the module only.
 */
#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <complex>
#include <cstddef>
#include <cstdint>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/first_type_chebyshev_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {
namespace perf {

using DataVector = sgpp::base::DataVector;

/// @brief Deterministic 64-bit generator (SplitMix64), identical on every platform.
class Rng {
 public:
  explicit Rng(const uint64_t seed) : state_(seed) {}

  uint64_t next() {
    uint64_t z = (state_ += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
  }

  /// @brief Uniform double in [0, 1).
  double uniform() { return static_cast<double>(next() >> 11) * 0x1.0p-53; }

  /// @brief Uniform double in [a, b).
  double uniform(const double a, const double b) { return a + (b - a) * uniform(); }

  /// @brief Uniform integer in [0, n).
  uint64_t index(const uint64_t n) { return next() % n; }

 private:
  uint64_t state_;
};

/// @brief Node family by short name: "equi", "cc" (Clenshaw-Curtis = Chebyshev 2nd kind),
/// "cheb1" (Chebyshev 1st kind).
inline NodeFamily* nodeFamilyByName(const std::string& name) {
  if (name == "equi") return getEquidistantNodes();
  if (name == "cc") return getClenshawCurtisNodes();
  if (name == "cheb1") return getFirstTypeChebyshevNodes();
  throw std::invalid_argument("Unknown node family " + name);
}

/// @brief Applies the common settings (doubling growth) to a generation instruction.
inline void configure(SGGenInstr& genInstr, const std::string& nodes,
                      const LvlType boundaryLvlOffset, const HyperCubeArea& domain) {
  genInstr.setNodeFamily(nodeFamilyByName(nodes));
  genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  genInstr.setBoundaryLevelOffset(boundaryLvlOffset);
  genInstr.setDomain(domain);
}

inline HyperCubeArea unitDomain(const size_t nDim) { return HyperCubeArea(nDim, {0.0, 1.0}); }

/// @brief Fixed non-unit box: dimension k is [-0.5 + 0.1 k, 1.0 + 0.2 k].
inline HyperCubeArea shiftedDomain(const size_t nDim) {
  HyperCubeArea domain(nDim);
  for (size_t k = 0; k < nDim; k++) {
    const double kd = static_cast<double>(k);
    domain[k] = {-0.5 + 0.1 * kd, 1.0 + 0.2 * kd};
  }
  return domain;
}

/*******************************************************************************
Integrands (all with exact integrals over arbitrary boxes or the unit cube)
*******************************************************************************/

/// @brief f(x) = prod_k sin(x_k). Exact integral over a box: prod_k (cos a_k - cos b_k).
inline double sinProd(const DataVector& x) {
  double result = 1.0;
  for (size_t k = 0; k < x.size(); k++) result *= std::sin(x[k]);
  return result;
}

inline double sinProdIntegral(const HyperCubeArea& domain) {
  long double result = 1.0L;
  for (const auto& [a, b] : domain)
    result *= std::cos(static_cast<long double>(a)) - std::cos(static_cast<long double>(b));
  return static_cast<double>(result);
}

/// @brief f(x) = exp(0.5 * sum_k x_k) (cheap: one exp per evaluation).
/// Exact integral over a box: prod_k 2 (exp(b_k / 2) - exp(a_k / 2)).
inline double expSum(const DataVector& x) {
  double sum = 0.0;
  for (size_t k = 0; k < x.size(); k++) sum += x[k];
  return std::exp(0.5 * sum);
}

inline double expSumIntegral(const HyperCubeArea& domain) {
  long double result = 1.0L;
  for (const auto& [a, b] : domain) {
    result *= 2.0L * (std::exp(0.5L * static_cast<long double>(b)) -
                      std::exp(0.5L * static_cast<long double>(a)));
  }
  return static_cast<double>(result);
}

/**
 * @brief Integrand of the forward-UQ example of the thesis (Sections 6.3 and 7):
 * f(x) = prod_k 4 (1 - x_k)^3 * exp(-sum_k x_k / d) on [0, 1]^d (one exp per evaluation, as in
 * combigrid/benchmarks/bachelor_thesis/comparison/uq_electron_beam_template.cpp).
 */
inline double uqIntegrand(const DataVector& x) {
  const size_t nDim = x.size();
  double prod = 1.0;
  double sum = 0.0;
  for (size_t k = 0; k < nDim; k++) {
    const double v = 1.0 - x[k];
    prod *= 4.0 * v * v * v;
    sum += x[k];
  }
  return prod * std::exp(-sum / static_cast<double>(nDim));
}

/// @brief Exact integral of @ref uqIntegrand over [0, 1]^d, computed with a stable series
/// (the closed form of the thesis cancels catastrophically for larger d).
inline double uqIntegral(const size_t nDim) {
  // int_0^1 4 (1-x)^3 e^{-a x} dx = 4 e^{-a} int_0^1 t^3 e^{a t} dt
  //                               = 4 e^{-a} sum_{k>=0} a^k / (k! (k + 4)),   a = 1/d
  const long double a = 1.0L / static_cast<long double>(nDim);
  long double term = 1.0L;  // a^k / k!
  long double sum = 0.0L;
  for (int k = 0; k < 60; k++) {
    sum += term / static_cast<long double>(k + 4);
    term *= a / static_cast<long double>(k + 1);
  }
  const long double oneDim = 4.0L * std::exp(-a) * sum;
  return static_cast<double>(std::pow(oneDim, static_cast<long double>(nDim)));
}

/*******************************************************************************
Interpolation targets (exact value = function value)
*******************************************************************************/

/// @brief Smooth, non-polynomial interpolation target: prod_k cos(1.5 x_k + 0.2 k).
inline double cosProd(const DataVector& x) {
  double result = 1.0;
  for (size_t k = 0; k < x.size(); k++) {
    result *= std::cos(1.5 * x[k] + 0.2 * static_cast<double>(k));
  }
  return result;
}

/// @brief @p nPoints deterministic points, uniformly distributed in @p domain.
inline std::vector<DataVector> randomPoints(const HyperCubeArea& domain, const size_t nPoints,
                                            const uint64_t seed) {
  Rng rng(seed);
  std::vector<DataVector> points(nPoints, DataVector(domain.size()));
  for (DataVector& point : points) {
    for (size_t k = 0; k < domain.size(); k++) {
      point[k] = rng.uniform(domain[k].first, domain[k].second);
    }
  }
  return points;
}

/*******************************************************************************
Expensive source functions (value of a cheap function + a fixed amount of burned work)
*******************************************************************************/

/**
 * @brief Iterations of @ref burnChain for a nominal cost of 1 us and 100 us per evaluation.
 *
 * One iteration is one dependent FMA: its latency (4 cycles on Zen 3, Skylake and later) at the
 * benchmarking machine's fixed 2.0 GHz gives 2.04 ns per iteration. Measured per evaluation of
 * perf::expSum at d = 10 in a loop, 1 thread: 0.90 us (consecutive evaluations overlap out of
 * order by about 100 ns) and 99.8 us; 16 threads with SMT: +1.5 % at 100 us. The cost is work,
 * not time: it scales with the clock like real code and does not depend on the compiler (a
 * latency chain cannot be reordered or vectorized).
 */
inline constexpr uint64_t COST_1US_ITERATIONS = 490;
inline constexpr uint64_t COST_100US_ITERATIONS = 49000;

/**
 * @brief Burns @p iterations steps of a dependent FMA chain starting at @p seed.
 *
 * The empty asm statement makes every intermediate value opaque to the compiler, so the chain is
 * neither folded, vectorized, reassociated nor removed; @c noinline keeps the loop identical in
 * every caller. Requires an FMA instruction (-mfma / -march=native), else std::fma is a libm call.
 */
[[gnu::noinline]] inline void burnChain(double seed, const uint64_t iterations) {
  for (uint64_t i = 0; i < iterations; i++) {
    seed = std::fma(seed, 0.99999999, 1e-9);
#if defined(__x86_64__) || defined(__i386__)
    asm volatile("" : "+x"(seed));
#elif defined(__aarch64__)
    asm volatile("" : "+w"(seed));
#else
    asm volatile("" : "+r,m"(seed));
#endif
  }
}

/// @brief Distribution of the cost over the domain.
enum class CostShape {
  uniform,  ///< every evaluation burns the same work
  ramp      ///< factor 0.1 + 2.7 x_0^2 on the unit cube (mean 1, range 0.1-2.8)
};

/**
 * @brief Expensive source function on the unit cube: returns exactly @p F(x) (so the exact
 * integrals and values of the cheap function stay valid) and burns @p ITERATIONS iterations of
 * @ref burnChain beside it, scaled by the cost shape.
 */
template <double (*F)(const DataVector&), uint64_t ITERATIONS, CostShape SHAPE>
double expensive(const DataVector& x) {
  const double value = F(x);
  uint64_t iterations = ITERATIONS;
  if constexpr (SHAPE == CostShape::ramp) {
    const double t = std::clamp(x[0], 0.0, 1.0);
    iterations = static_cast<uint64_t>(static_cast<double>(ITERATIONS) * (0.1 + 2.7 * t * t));
  }
  burnChain(x[0], iterations);
  return value;
}

/*******************************************************************************
Genz test functions (anisotropic; dimension-adaptive refinement)
*******************************************************************************/

/// @brief Largest dimension of the Genz functions.
inline constexpr size_t GENZ_MAX_DIM = 256;

/**
 * @brief Coefficients a_k and shifts u_k (k < GENZ_MAX_DIM) of a Genz function: a_k = scale /
 * (k + 1)^power (decaying: anisotropic, low effective dimension), u_k = 0.2 + 0.6 frac(0.5 +
 * 0.618... k + offset) in [0.2, 0.8]. They depend on k only, so a function serves every d.
 */
struct GenzCoefficients {
  std::array<double, GENZ_MAX_DIM> a{};
  std::array<double, GENZ_MAX_DIM> u{};
};

inline GenzCoefficients makeGenzCoefficients(const double scale, const double power,
                                             const double offset) {
  GenzCoefficients c;
  for (size_t k = 0; k < GENZ_MAX_DIM; k++) {
    c.a[k] = scale / std::pow(static_cast<double>(k + 1), power);
    c.u[k] = 0.2 + 0.6 * std::fmod(0.5 + 0.6180339887498949 * static_cast<double>(k) + offset, 1.0);
  }
  return c;
}

inline const GenzCoefficients GENZ_OSC = makeGenzCoefficients(4.0, 2.0, 0.0);
inline const GenzCoefficients GENZ_PPEAK = makeGenzCoefficients(6.0, 2.0, 0.0);
inline const GenzCoefficients GENZ_CONT = makeGenzCoefficients(4.0, 2.0, 0.0);
inline const GenzCoefficients GENZ_GAUSS = makeGenzCoefficients(4.0, 1.5, 0.0);

/// @brief Maximum number of outputs of @ref genzGaussVector.
inline constexpr size_t GENZ_MAX_OUTPUTS = 16;

/// @brief Output j of @ref genzGaussVector: the shifts moved by 0.37 j (peaks at other points).
inline const std::array<GenzCoefficients, GENZ_MAX_OUTPUTS> GENZ_GAUSS_OUTPUTS = [] {
  std::array<GenzCoefficients, GENZ_MAX_OUTPUTS> c;
  for (size_t j = 0; j < GENZ_MAX_OUTPUTS; j++) {
    c[j] = makeGenzCoefficients(4.0, 1.5, 0.37 * static_cast<double>(j));
  }
  return c;
}();

/// @brief Oscillatory Genz function cos(2 pi u_0 + sum_k a_k x_k), a_k = 4 / (k + 1)^2.
inline double genzOsc(const DataVector& x) {
  double sum = 2.0 * M_PI * GENZ_OSC.u[0];
  for (size_t k = 0; k < x.size(); k++) sum += GENZ_OSC.a[k] * x[k];
  return std::cos(sum);
}

inline double genzGaussWith(const GenzCoefficients& c, const DataVector& x) {
  double sum = 0.0;
  for (size_t k = 0; k < x.size(); k++) {
    const double t = c.a[k] * (x[k] - c.u[k]);
    sum += t * t;
  }
  return std::exp(-sum);
}

/// @brief Gaussian Genz function exp(-sum_k a_k^2 (x_k - u_k)^2), a_k = 4 / (k + 1)^1.5.
inline double genzGauss(const DataVector& x) { return genzGaussWith(GENZ_GAUSS, x); }

/// @brief m outputs (m = out.size() <= GENZ_MAX_OUTPUTS): output j is the Gaussian Genz function
/// with the shifts of @ref GENZ_GAUSS_OUTPUTS [j].
inline void genzGaussVector(const DataVector& x, std::span<double> out) {
  for (size_t j = 0; j < out.size(); j++) out[j] = genzGaussWith(GENZ_GAUSS_OUTPUTS[j], x);
}

/// @brief Product-peak Genz function prod_k 1 / (1 + a_k^2 (x_k - u_k)^2), a_k = 6 / (k + 1)^2.
inline double genzPPeak(const DataVector& x) {
  double product = 1.0;
  for (size_t k = 0; k < x.size(); k++) {
    const double t = GENZ_PPEAK.a[k] * (x[k] - GENZ_PPEAK.u[k]);
    product /= 1.0 + t * t;
  }
  return product;
}

/// @brief Continuous Genz function exp(-sum_k a_k |x_k - u_k|) (kink at u), a_k = 4 / (k + 1)^2.
inline double genzCont(const DataVector& x) {
  double sum = 0.0;
  for (size_t k = 0; k < x.size(); k++) sum += GENZ_CONT.a[k] * std::abs(x[k] - GENZ_CONT.u[k]);
  return std::exp(-sum);
}

inline void checkGenzDim(const size_t nDim) {
  if (nDim > GENZ_MAX_DIM) throw std::invalid_argument("Genz functions: d > GENZ_MAX_DIM");
}

/// @brief Exact integral of @ref genzOsc over [0, 1]^d: Re(e^{2 pi i u_0} prod_k (e^{i a_k} - 1)
/// / (i a_k)).
inline double genzOscIntegral(const size_t nDim) {
  checkGenzDim(nDim);
  std::complex<long double> result = std::polar(1.0L, 2.0L * M_PIl * GENZ_OSC.u[0]);
  for (size_t k = 0; k < nDim; k++) {
    const std::complex<long double> ia(0.0L, GENZ_OSC.a[k]);
    result *= (std::exp(ia) - 1.0L) / ia;
  }
  return static_cast<double>(result.real());
}

inline double genzPPeakIntegral(const size_t nDim) {
  checkGenzDim(nDim);
  long double result = 1.0L;
  for (size_t k = 0; k < nDim; k++) {
    const long double a = GENZ_PPEAK.a[k], u = GENZ_PPEAK.u[k];
    result *= (std::atan(a * (1.0L - u)) + std::atan(a * u)) / a;
  }
  return static_cast<double>(result);
}

inline double genzContIntegral(const size_t nDim) {
  checkGenzDim(nDim);
  long double result = 1.0L;
  for (size_t k = 0; k < nDim; k++) {
    const long double a = GENZ_CONT.a[k], u = GENZ_CONT.u[k];
    result *= (2.0L - std::exp(-a * u) - std::exp(-a * (1.0L - u))) / a;
  }
  return static_cast<double>(result);
}

/// @brief Exact integral of the Gaussian Genz function with coefficients @p c over [0, 1]^d:
/// prod_k sqrt(pi) / (2 a_k) (erf(a_k (1 - u_k)) + erf(a_k u_k)).
inline double genzGaussIntegral(const size_t nDim, const GenzCoefficients& c = GENZ_GAUSS) {
  checkGenzDim(nDim);
  long double result = 1.0L;
  for (size_t k = 0; k < nDim; k++) {
    const long double a = c.a[k], u = c.u[k];
    result *= std::sqrt(M_PIl) / (2.0L * a) * (std::erf(a * (1.0L - u)) + std::erf(a * u));
  }
  return static_cast<double>(result);
}

/*******************************************************************************
Multi-index sets for MIVecSGGenInstr (adaptive-like, not downwards closed)
*******************************************************************************/

/**
 * @brief @p nMI deterministic random multi-indices of dimension @p nDim, each with a 1-norm of at
 * most @p maxSum, biased towards the first dimensions (anisotropic, like the result of a
 * dimension-adaptive refinement). Duplicates are possible; the set is not downwards closed.
 */
inline LvlMIVec anisotropicMIs(const size_t nDim, const size_t nMI, const LvlType maxSum,
                               const uint64_t seed) {
  Rng rng(seed);
  std::vector<std::vector<LvlType>> raw(nMI, std::vector<LvlType>(nDim, 0));
  for (std::vector<LvlType>& mi : raw) {
    const LvlType sum = static_cast<LvlType>(rng.index(maxSum + 1));
    for (LvlType unit = 0; unit < sum; unit++) {
      // dimension k is chosen with probability ~ 1 / (k + 1)
      size_t dim = 0;
      while (dim + 1 < nDim && rng.uniform() < 0.6) dim += 1 + rng.index(2);
      mi[std::min(dim, nDim - 1)]++;
    }
  }
  return LvlMIVec(raw);
}

}  // namespace perf
}  // namespace combigrid
}  // namespace sgpp
