// WP-138: O(n) closed-form barycentric weights of all built-in families (with / without boundary nodes)
// instead of the generic O(n^2) ones. Error = max over i of |w_i / w_ref_i - 1| after scaling both to
// max |w| = 1, reference: products in __float128 of nodes computed in __float128.
//   equidistant (either node set): w_i = (-1)^i C(n-1, i)
//   Chebyshev 2nd kind, with boundary: (-1)^i, halved at both ends; without: (-1)^i sin^2(theta_i)
//   Chebyshev 1st kind, without boundary: (-1)^i sin(theta_i); with: (-1)^i / (m sin(theta_i)), ends 1/2
#include <quadmath.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <sgpp/combigrid/tools/operators/global_interpolation/interpolation_methods/default_methods/barycentric_formula.hpp>
#include <sgpp_combigrid.hpp>
#include <string>
#include <vector>
using namespace sgpp;
using namespace sgpp::combigrid;
using Q = __float128;

void equi(const std::span<double> w) {  // from the center outwards, so the largest weight is 1
  const size_t n = w.size(), N = n - 1, mid = N / 2;
  w[mid] = 1.0;
  for (size_t i = mid; i < N; i++) w[i + 1] = -w[i] * static_cast<double>(N - i) / static_cast<double>(i + 1);
  for (size_t i = mid; i > 0; i--) w[i - 1] = -w[i] * static_cast<double>(i) / static_cast<double>(N - i + 1);
}
void cheb2(const std::span<double> w, const bool b) {
  const size_t n = w.size();
  double sign = 1.0;
  for (size_t i = 0; i < n; i++, sign = -sign) {
    const double s = b ? 1.0 : std::sin(M_PI * static_cast<double>(std::min(i, n - 1 - i) + 1) / static_cast<double>(n + 1));
    w[i] = sign * s * s;
  }
  if (b) { w[0] *= 0.5; w[n - 1] *= 0.5; }
}
void cheb1(const std::span<double> w, const bool b) {
  const size_t n = w.size(), m = b ? n - 2 : n;
  double sign = 1.0;
  for (size_t i = 0; i < n; i++, sign = -sign) {
    if (b && (i == 0 || i == n - 1)) { w[i] = 0.5 * sign; continue; }
    const size_t k = b ? i - 1 : i;
    const double s = std::sin(M_PI * static_cast<double>(2 * std::min(k, m - 1 - k) + 1) / static_cast<double>(2 * m));
    w[i] = b ? sign / (static_cast<double>(m) * s) : sign * s;
  }
}
std::vector<Q> nodesQ(const std::string& f, const size_t n, const bool b) {
  std::vector<Q> x;
  const size_t m = b ? n - 2 : n;
  if (b) x.push_back(0);
  for (size_t i = 1; i <= m; i++) {
    if (f == "equi") x.push_back(Q(i) / Q(m + 1));
    if (f == "cheb2") x.push_back((1 - cosq(M_PIq * Q(i) / Q(m + 1))) / 2);
    if (f == "cheb1") x.push_back((1 - cosq(M_PIq * Q(2 * i - 1) / Q(2 * m))) / 2);
  }
  if (b) x.push_back(1);
  return x;
}
template <typename T>
double maxErr(const std::vector<T>& w, const std::vector<Q>& ref, const double floor) {
  Q mw = 0, mr = 0;
  for (size_t i = 0; i < w.size(); i++) { mw = std::max(mw, fabsq(Q(w[i]))); mr = std::max(mr, fabsq(ref[i])); }
  const Q sign = (Q(w[w.size() / 2]) > 0) == (ref[w.size() / 2] > 0) ? 1 : -1;
  double e = 0;
  for (size_t i = 0; i < w.size(); i++)
    if (fabsq(ref[i]) / mr > floor) e = std::max(e, static_cast<double>(fabsq(sign * Q(w[i]) / mw / (ref[i] / mr) - 1)));
  return e;
}
int main() {
  std::printf("%-6s %-3s %5s %12s %12s %12s %12s\n", "nodes", "bd", "n", "err generic", "err closed", "ns generic", "ns closed");
  for (const std::string f : {"equi", "cheb2", "cheb1"})
    for (const bool b : {true, false})
      for (const size_t n : {3u, 5u, 9u, 33u, 129u, 513u}) {
        const NodeFamily* fam = f == "equi" ? getEquidistantNodes() : f == "cheb2" ? getClenshawCurtisNodes() : getFirstTypeChebyshevNodes();
        const base::DataVector nodes = fam->genNodes(n, b);
        const std::vector<Q> xq = nodesQ(f, n, b);
        std::vector<Q> ref(n, 1);
        for (size_t i = 0; i < n; i++) for (size_t k = 0; k < n; k++) if (k != i) ref[i] /= 4 * (xq[i] - xq[k]);
        std::vector<double> generic, closed(n);
        const auto closedForm = [&] { if (f == "equi") equi(closed); else if (f == "cheb2") cheb2(closed, b); else cheb1(closed, b); };
        const auto ns = [](const auto& g) {
          const auto t0 = std::chrono::steady_clock::now(); size_t c = 0;
          do { g(); c++; } while (std::chrono::steady_clock::now() - t0 < std::chrono::milliseconds(20));
          return std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - t0).count() / c;
        };
        const double clock = ns([] { asm volatile("" : : : "memory"); });
        const double tg = -clock + ns([&] { generic = tools::barycentricFormulaWeights(nodes); });
        const double tc = -clock + ns([&] { closedForm(); asm volatile("" : : "r"(closed.data()) : "memory"); });
        std::printf("%-6s %-3s %5zu %12.1e %12.1e %12.0f %12.0f\n", f.c_str(), b ? "yes" : "no", n, maxErr(generic, ref, 1e-290), maxErr(closed, ref, 1e-290), tg, tc);
      }
}
