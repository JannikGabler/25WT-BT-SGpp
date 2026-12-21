// WP-139b1: max. interpolation error of exp(0.7 x) with closed-form barycentric weights of the Chebyshev nodes, computed
// from sines of the angles or from the nodes themselves (sin(theta) = 2 sqrt(x (1 - x))), 199 points inside / both ends.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <functional>
#include <sgpp_combigrid.hpp>
#include <vector>
using namespace sgpp::combigrid;
using Vec = std::vector<double>;

double f(const double x) { return std::exp(0.7 * x); }
double interp(const Vec& x, const Vec& w, const double pos) {
  double num = 0.0, den = 0.0;
  for (size_t i = 0; i < x.size(); i++) {
    if (std::fabs(pos - x[i]) < 1e-12) return f(x[i]);  // as the library
    const double q = w[i] / (pos - x[i]);
    num += q * f(x[i]);
    den += q;
  }
  return num / den;
}
int main() {
  std::printf("%-22s %8s | %-23s | %-23s\n", "nodes", "n", "from sines: in / ends", "from nodes: in / ends");
  for (const bool first : {true, false})
    for (const bool b : {false, true}) {
      if (!first && b) continue;  // (-1)^i, nothing to choose
      for (const size_t m : {3, 15, 127, 1023, 8191, 32767, 131071, 1048575}) {
        const size_t n = m + (b ? 2 : 0);
        const auto dv = (first ? getFirstTypeChebyshevNodes() : getClenshawCurtisNodes())->genNodes(static_cast<GPCntType>(n), b);
        const Vec x(dv.begin(), dv.end());
        Vec sines(n), nodes(n);
        for (size_t i = 0; i < n; i++) {
          const double sign = i % 2 ? -1.0 : 1.0;
          if (b && (i == 0 || i == n - 1)) { sines[i] = nodes[i] = 0.5 * sign; continue; }
          const size_t k = i - (b ? 1 : 0);
          const double s = first ? std::sin(M_PI * double(2 * std::min(k, m - 1 - k) + 1) / double(2 * m)) : std::sin(M_PI * double(std::min(k, m - 1 - k) + 1) / double(m + 1));
          const double q = 2.0 * std::sqrt(x[i] * (1.0 - x[i]));
          const auto w = [&](const double v) { return sign * (b ? 1.0 / (double(m) * v) : first ? v : v * v); };
          sines[i] = w(s);
          nodes[i] = w(q);
        }
        std::printf("%-22s %8zu |", first ? (b ? "cheb1 with boundary" : "cheb1 inner") : "cheb2 inner", n);
        for (const Vec* w : {&sines, &nodes}) {
          double in = 0.0, ends = 0.0;
          for (int k = 1; k < 200; k++) in = std::max(in, std::fabs(interp(x, *w, k / 200.0 + 1e-5) - f(k / 200.0 + 1e-5)));
          for (const double p : {0.0, 1.0, x[b ? 1 : 0] / 2, 1.0 - x[b ? 1 : 0] / 2, 1e-7, 1 - 1e-7}) ends = std::max(ends, std::fabs(interp(x, *w, p) - f(p)));
          std::printf("   %8.1e / %8.1e   |", in, ends);
        }
        std::printf("\n");
      }
    }
}
