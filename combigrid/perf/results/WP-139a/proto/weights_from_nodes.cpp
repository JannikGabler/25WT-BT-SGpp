// WP-139a: accuracy and cost of the barycentric weights of the inner Clenshaw-Curtis nodes for large n.
// Variant of weight_accuracy.cpp: the closed form as sin^2(theta_i) and as x_i (1 - x_i), computed from the nodes.
// Interpolates exp(0.7 x) (resolved to round-off from n = 15 on) at fixed points with
//   generic:  the library's weights from the nodes (log sums, O(n^2)),
//   closed:   (-1)^i sin^2(theta_i), O(n),
//   old:      (-1)^i, halved at the ends (what the library used for these nodes before the fix).
// Columns: max. error over the points inside the nodes / at the ends 0, 1 (outside the inner nodes).
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <functional>
#include <sgpp/combigrid/tools/operators/global_interpolation/interpolation_methods/default_methods/barycentric_formula.hpp>
#include <sgpp_combigrid.hpp>
#include <vector>
using namespace sgpp::combigrid;
using Vec = std::vector<double>;

double f(const double x) { return std::exp(0.7 * x); }

double interp(const Vec& nodes, const Vec& w, const double x) {
  double num = 0.0, den = 0.0;
  for (size_t i = 0; i < nodes.size(); i++) {
    if (x == nodes[i]) return f(x);
    const double q = w[i] / (x - nodes[i]);
    num += q * f(nodes[i]);
    den += q;
  }
  return num / den;
}

Vec closed(const size_t n) {
  Vec w(n);
  for (size_t i = 0; i < n; i++) {
    const double s = std::sin(M_PI * static_cast<double>(i + 1) / static_cast<double>(n + 1));
    w[i] = (i % 2 ? -1.0 : 1.0) * s * s;
  }
  return w;
}

Vec old(const size_t n) {
  Vec w(n);
  for (size_t i = 0; i < n; i++) w[i] = (i % 2 ? -1.0 : 1.0) * (i == 0 || i == n - 1 ? 0.5 : 1.0);
  return w;
}

Vec compensated(const Vec& x) {
  const size_t n = x.size();
  Vec l(n), w(n);
#pragma omp parallel for
  for (size_t i = 0; i < n; i++) {
    double sum = 0.0, c = 0.0;
    for (size_t j = 0; j < n; j++) {
      if (j == i) continue;
      const double v = -std::log(std::fabs(x[i] - x[j])), t = sum + v;
      c += std::fabs(sum) >= std::fabs(v) ? (sum - t) + v : (v - t) + sum;
      sum = t;
    }
    l[i] = sum + c;
  }
  const double m = *std::max_element(l.begin(), l.end());
  for (size_t i = 0; i < n; i++) w[i] = ((n - 1 - i) % 2 ? -1.0 : 1.0) * std::exp(l[i] - m);
  return w;
}

Vec fromNodes(const Vec& x) {
  Vec w(x.size());
  for (size_t i = 0; i < x.size(); i++) w[i] = (i % 2 ? -1.0 : 1.0) * x[i] * (1.0 - x[i]);
  return w;
}

int main() {
  std::printf("%6s | %-25s | %-25s | %-25s | %-25s | %10s %10s\n", "n", "generic in / ends",
              "sin^2 in / ends", "x(1-x) in / ends", "old in / ends", "generic ms", "x(1-x) ms");
  for (size_t n = 15; n <= 32767; n = 2 * n + 1) {
    const auto nodesDV = getClenshawCurtisNodes()->genNodes(static_cast<GPCntType>(n), false);
    const Vec nodes(nodesDV.begin(), nodesDV.end());
    double ms[2];
    const auto timed = [&](const std::function<Vec()>& g, double& t) {
      const auto s = std::chrono::steady_clock::now();
      Vec w = g();
      t = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - s).count();
      return w;
    };
    const Vec ws[4] = {timed([&] { return tools::barycentricFormulaWeights(nodes); }, ms[0]),
                       closed(n), timed([&] { return fromNodes(nodes); }, ms[1]), old(n)};
    std::printf("%6zu", n);
    for (const Vec& w : ws) {
      double in = 0.0, ends = 0.0;
      for (int k = 1; k < 200; k++) {
        const double x = k / 200.0 + 1e-4;
        in = std::max(in, std::fabs(interp(nodes, w, x) - f(x)));
      }
      for (const double x : {0.0, 1.0}) ends = std::max(ends, std::fabs(interp(nodes, w, x) - f(x)));
      std::printf(" | %11.1e / %11.1e", in, ends);
    }
    std::printf(" | %10.3f %10.3f\n", ms[0], ms[1]);
    std::fflush(stdout);
  }
}
