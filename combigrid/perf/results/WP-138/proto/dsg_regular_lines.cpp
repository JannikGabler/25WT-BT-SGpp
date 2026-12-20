// WP-138: rules that get the nodes as an argument make the DSG quadrature fetch regular node lines (today it needs only
// counts). Cost of the cold lines of all levels vs. the first DSG quadrature call (cold index) on the same grid.
#include <chrono>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <sgpp_combigrid.hpp>
#include <vector>
using namespace sgpp;
using namespace sgpp::combigrid;
template <typename F> double medianMs(const F& f) {
  std::vector<double> t;
  for (int i = 0; i < 9; i++) t.push_back(f());
  std::ranges::sort(t);
  return t[4];
}
double ms(const auto& f) {
  const auto t0 = std::chrono::steady_clock::now(); f();
  return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
}
int main() {
  struct C { const char* n; size_t d; LvlType L, b; };
  const SourceFunc f([](const base::DataVector& x) { double s = 0; for (const double v : x) s += v; return std::exp(-s); });
  double sink = 0;
  std::printf("%-18s %14s %18s\n", "grid", "lines (ms)", "first quad (ms)");
  for (const C c : {C{"cc", 2, 12, 0}, C{"cc", 5, 8, 0}, C{"cc", 5, 12, 0}, C{"equi", 3, 16, 0}, C{"cc", 2, 18, 0}}) {
    CompleteSGGenInstr gi(c.L, c.d);
    gi.setNodeFamily(c.n[0] == 'c' ? getClenshawCurtisNodes() : getEquidistantNodes());
    gi.setBoundaryLevelOffset(c.b);
    const DeltasSparseGrid dsg(gi);
    std::vector<NodeLineKey> keys;
    for (LvlType l = 0; l <= c.L; l++) keys.push_back({gi.getNodeFamilyForDim(0), doublingLvl2GPCntFunction(l)});
    const double lines = medianMs([&] { NodeCache cache; return ms([&] { sink += cache.getLines(keys).size(); }); });
    const double quad = medianMs([&] { dsg.clearCrossCallOperatorDataCache(); return ms([&] { sink += quadrature(f, dsg); }); });
    std::printf("%-4s d%zu L%-2u b%u      %12.3f %18.3f%s\n", c.n, c.d, c.L, c.b, lines, quad, sink < 0 ? "!" : "");
  }
}
