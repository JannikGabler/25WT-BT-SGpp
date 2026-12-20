// WP-138: one basis-value kernel with precomputed weights for all families, instead of
// OptBarycentricFormula (closed-form weights inside) + BarycentricFormula. Bitwise? Speed?
#include <algorithm>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <random>
#include <sgpp/combigrid/operators/global_interpolation/methods/getters/optimized_barycentric_formula_getter.hpp>
#include <sgpp/combigrid/tools/comparison/nearly_equal.hpp>
#include <sgpp_combigrid.hpp>
#include <vector>
using namespace sgpp;
using namespace sgpp::combigrid;

/// Copy of tools::nearlyEqual (the library inlines it through LTO, a prototype cannot)
static inline bool nearlyEqual(const double a, const double b) {
  const double diff = std::fabs(a - b);
  return diff < 1e-12 || diff < 1e-12 * std::max(std::fabs(a), std::fabs(b));
}

[[gnu::noinline]] void basisValues(const double pos, const std::span<const double> nodes,
                                   const std::span<const double> weights, const std::span<double> out) {
  const size_t n = nodes.size();
  const double* const x = nodes.data();
  const double* const w = weights.data();
  double* const o = out.data();
  if (n == 1) { o[0] = 1.0; return; }
  if (n == 2) { const double t = (pos - x[0]) / (x[1] - x[0]); o[0] = 1.0 - t; o[1] = t; return; }
  for (size_t i = 0; i < n; i++) {
    if (nearlyEqual(pos, x[i])) { std::fill_n(o, n, 0.0); o[i] = 1.0; return; }
  }
  for (size_t i = 0; i < n; i++) o[i] = w[i] / (pos - x[i]);
  double sum = 0.0;
  for (size_t i = 0; i < n; i++) sum += o[i];
  const double inverse = 1.0 / sum;
  for (size_t i = 0; i < n; i++) o[i] *= inverse;
}

template <typename F>
double nsPerCall(const F& f, const std::vector<double>& points) {
  double best = 1e30;
  for (int rep = 0; rep < 15; rep++) {
    const auto t0 = std::chrono::steady_clock::now();
    size_t calls = 0;
    do { for (const double p : points) f(p); calls += points.size(); }
    while (std::chrono::steady_clock::now() - t0 < std::chrono::milliseconds(8));
    best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - t0).count() / calls);
  }
  return best;
}

int main() {
  std::mt19937_64 rng(1);
  std::uniform_real_distribution<double> uni(0.0, 1.0);
  std::vector<double> points(64);
  for (double& p : points) p = uni(rng);
  std::printf("%-6s %6s %10s %10s %8s %12s\n", "nodes", "n", "today ns", "unified ns", "bitwise", "max rel diff");
  for (const char* name : {"cc", "equi", "cheb1"}) {
    const NodeFamily* const family = name[0] == 'e' ? getEquidistantNodes() : name[1] == 'c' ? getClenshawCurtisNodes() : getFirstTypeChebyshevNodes();
    for (const unsigned n : {3u, 5u, 9u, 17u, 33u, 65u, 129u, 1025u, 4097u}) {
      const base::DataVector nodes = family->genNodesWithBoundary(n);
      const auto method = family->getInterpolationMethod(n, true);
      std::vector<double> weights(n);
      if (name[1] == 'c') {
        for (unsigned i = 0; i < n; i++) weights[i] = (i % 2 ? -1.0 : 1.0) * ((i == 0 || i == n - 1) ? 0.5 : 1.0);
      } else {
        weights = *getGlobalBarycentricWeightCache().getWeights({family, n - 2, true});
      }
      std::vector<double> a(n), b(n);
      bool bitwise = true;
      double maxDiff = 0;
      for (int k = 0; k < 2000; k++) {
        const double p = uni(rng);
        method->basisValues(p, nodes, a);
        basisValues(p, nodes, weights, b);
        for (unsigned i = 0; i < n; i++) {
          bitwise = bitwise && std::bit_cast<uint64_t>(a[i]) == std::bit_cast<uint64_t>(b[i]);
          if (a[i] != 0) maxDiff = std::max(maxDiff, std::fabs(a[i] - b[i]) / std::fabs(a[i]));
        }
      }
      const double clock = nsPerCall([](double) { asm volatile("" : : : "memory"); }, points);
      const double t1 = -clock + nsPerCall([&](const double p) { method->basisValues(p, nodes, a); }, points);
      const double t2 = -clock + nsPerCall([&](const double p) { basisValues(p, nodes, weights, b); }, points);
      std::printf("%-6s %6u %10.1f %10.1f %8s %12.1e\n", name, n, t1, t2, bitwise ? "yes" : "no", maxDiff);
    }
  }
}
