// WP-138: whole SG / DSG interpolate with today's generic weights vs. closed-form equidistant weights
// (custom family with a BarycentricFormula holding them): maximum error against the exact function.
#include <cmath>
#include <cstdio>
#include <memory>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/barycentric_formula.hpp>
#include <sgpp_combigrid.hpp>
#include <vector>
using namespace sgpp;
using namespace sgpp::combigrid;
struct ClosedEqui : node_families::EquidistantNodes {
  std::shared_ptr<const InterpolationMethod> getInterpolationMethod(GPCntType n, bool b) const override {
    if (n <= 2) return EquidistantNodes::getInterpolationMethod(n, b);
    std::vector<double> w(n);
    const size_t N = n - 1, mid = N / 2;
    w[mid] = 1.0;
    for (size_t i = mid; i < N; i++) w[i + 1] = -w[i] * double(N - i) / double(i + 1);
    for (size_t i = mid; i > 0; i--) w[i - 1] = -w[i] * double(i) / double(N - i + 1);
    return std::make_shared<global_interpolation::BarycentricFormula>(
        std::make_shared<const std::vector<double>>(w));
  }
};
int main() {
  static ClosedEqui closed;
  std::printf("%-4s %-3s %-3s %12s %12s %12s\n", "grid", "d", "L", "err today", "err closed", "|diff|");
  for (const size_t d : {1u, 2u, 3u})
    for (const LvlType L : {3u, 4u, 5u, 6u}) {
      const SourceFunc f([](const base::DataVector& x) {
        double s = 0;
        for (const double v : x) s += v;
        return std::cos(s);
      });
      double e[2][2] = {}, diff[2] = {};
      for (int k = 1; k <= 64; k++) {
        base::DataVector p(d);
        double s = 0;
        for (size_t j = 0; j < d; j++) { p[j] = std::fmod(0.5 + k * std::sqrt(2.0 + 3 * j), 1.0); s += p[j]; }
        double v[2][2];
        for (int c = 0; c < 2; c++) {
          CompleteSGGenInstr gi(L, d);
          gi.setNodeFamily(c ? static_cast<NodeFamily*>(&closed) : getEquidistantNodes());
          v[0][c] = interpolate(f, p, SparseGrid(gi));
          v[1][c] = interpolate(f, p, DeltasSparseGrid(gi));
          for (int g = 0; g < 2; g++) e[g][c] = std::max(e[g][c], std::fabs(v[g][c] - std::cos(s)));
        }
        for (int g = 0; g < 2; g++) diff[g] = std::max(diff[g], std::fabs(v[g][0] - v[g][1]));
      }
      for (int g = 0; g < 2; g++)
        std::printf("%-4s %-3zu %-3u %12.2e %12.2e %12.2e\n", g ? "dsg" : "sg", d, L, e[g][0], e[g][1], diff[g]);
    }
}
