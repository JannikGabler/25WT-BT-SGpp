// WP-138: nestedness decided from the nodes themselves (default of the family base class): are all nodes of the coarser set
// nodes of the finer one, and where? No assumption about the growth. Compared with today's isNested(growth).
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <functional>
#include <optional>
#include <random>
#include <sgpp_combigrid.hpp>
#include <string>
#include <vector>
using namespace sgpp;
using namespace sgpp::combigrid;
using Gen = std::function<std::vector<double>(GPCntType)>;
double worst = 0;  // largest |coarse node - matched fine node|

std::optional<std::vector<GPCntType>> positionsInFinerSet(const std::vector<double>& c, const std::vector<double>& f) {
  constexpr double TOL = 4e-15;  // absolute, nodes in [0, 1]
  std::vector<GPCntType> pos;
  size_t k = 0;
  for (const double x : c) {
    while (k < f.size() && f[k] < x - TOL) k++;
    if (k == f.size() || f[k] > x + TOL) return std::nullopt;
    worst = std::max(worst, std::fabs(f[k] - x));
    pos.push_back(static_cast<GPCntType>(k++));
  }
  return pos;
}
int main() {
  const auto builtIn = [](const NodeFamily* f) { return Gen([f](GPCntType n) { const base::DataVector v = f->genNodesWithoutBoundary(n); return std::vector<double>(v.begin(), v.end()); }); };
  const Gen corput = [](GPCntType n) {  // a sequence: nested for every growth (like Leja)
    std::vector<double> x;
    for (GPCntType i = 1; i <= n; i++) { double v = 0, b = 0.5; for (GPCntType k = i; k; k >>= 1, b /= 2) if (k & 1) v += b; x.push_back(v); }
    std::ranges::sort(x); return x; };
  const std::vector<std::pair<std::string, std::function<GPCntType(LvlType)>>> growths = {
      {"doubling 1 3 7 15", [](LvlType l) { return (2u << l) - 1; }},
      {"linear 1 2 3 4", [](LvlType l) { return l + 1; }},
      {"tripling 2 8 26 80", [](LvlType l) { return static_cast<GPCntType>(std::lround(std::pow(3, l + 1))) - 1; }},
      {"times three 1 3 9 27", [](LvlType l) { return static_cast<GPCntType>(std::lround(std::pow(3, l))); }},
      {"mixed ratio 1 3 11 23", [](LvlType l) { GPCntType m = 2; for (LvlType i = 1; i <= l; i++) m *= i % 2 ? 2 : 3; return m - 1; }},
      {"slow 1 3 3 7 7 7 15", [](LvlType l) { GPCntType n = 1; while (2 * l + 1 > n) n = 2 * n + 1; return n; }},
      {"odd 1 3 5 7", [](LvlType l) { return 2 * l + 1; }}};
  std::printf("%-24s %12s %12s %12s %12s\n", "growth (inner nodes)", "equi", "cheb2", "cheb1", "sequence");
  for (const auto& [name, g] : growths) {
    std::printf("%-24s", name.c_str());
    for (const Gen& gen : {builtIn(getEquidistantNodes()), builtIn(getClenshawCurtisNodes()), builtIn(getFirstTypeChebyshevNodes()), corput}) {
      int firstBad = -1;
      for (LvlType l = 1; l <= 12 && firstBad < 0; l++) {
        if (g(l) > 600000) break;
        const auto c = gen(g(l - 1)), f = gen(g(l));
        if (!positionsInFinerSet(c, f)) firstBad = static_cast<int>(l);
      }
      std::printf(" %12s", firstBad < 0 ? "nested" : ("no, l=" + std::to_string(firstBad)).c_str());
    }
    std::printf("\n");
  }
  std::printf("largest mismatch of matched nodes: %.1e\n", worst);
  worst = 0;
  const Gen cc = builtIn(getClenshawCurtisNodes());
  for (LvlType l = 13; l <= 20; l++) std::printf("cc doubling l=%u: %s\n", l, positionsInFinerSet(cc((1u << l) - 1), cc((2u << l) - 1)) ? "nested" : "NOT RECOGNIZED");
  std::printf("largest mismatch: %.1e; smallest cc gap at l=20: %.1e\n", worst, cc((2u << 20) - 1)[1] - cc((2u << 20) - 1)[0]);
}
