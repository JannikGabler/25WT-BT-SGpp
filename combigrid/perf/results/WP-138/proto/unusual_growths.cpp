// WP-138: do today's DeltasSparseGrid operators work for unusual nested growths once the family answers nestedness from the nodes?
// Custom family: built-in nodes + isNested / delta nodes / index map from node comparison. Reference: SparseGrid, same nodes.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <functional>
#include <memory>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/first_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/node_families/second_type_chebyshev_nodes.hpp>
#include <sgpp_combigrid.hpp>
#include <stdexcept>
#include <vector>
using namespace sgpp;
using namespace sgpp::combigrid;
std::vector<GPCntType> positions(const base::DataVector& c, const base::DataVector& f) {
  std::vector<GPCntType> pos; size_t k = 0;
  for (const double x : c) {
    while (k < f.size() && f[k] < x - 4e-15) k++;
    if (k == f.size() || f[k] > x + 4e-15) throw std::invalid_argument("not nested");
    pos.push_back(GPCntType(k++));
  }
  return pos;
}
const NodeFamily* gFamily; Lvl2GPCntFunc gGrowth;  // the index map is a plain function pointer today
std::vector<GPCntType> newPositions(GPCntType n, GPCntType nCoarse) {
  std::vector<GPCntType> result; const auto old = nCoarse ? positions(gFamily->genNodesWithoutBoundary(nCoarse), gFamily->genNodesWithoutBoundary(n)) : std::vector<GPCntType>{};
  for (GPCntType i = 0; i < n; i++) if (!std::ranges::binary_search(old, i)) result.push_back(i);
  return result;
}
GPCntType mapIdx(GPCntType idx, LvlType from, LvlType to) {
  const GPCntType p = newPositions(gGrowth(from), from ? gGrowth(from - 1) : 0)[idx];
  return positions(gFamily->genNodesWithoutBoundary(gGrowth(from)), gFamily->genNodesWithoutBoundary(gGrowth(to)))[p];
}
template <typename Base> struct ByNodes : Base {
  using NodeFamily::genDeltaNodesWithoutBoundary;
  bool isNested(Lvl2GPCntFunc) const override { return true; }
  NodeIdxLvlMapFunc getNodeIdxMapFromDeltaTGLvlToRegularLvl(Lvl2GPCntFunc) const override { return mapIdx; }
  void genDeltaNodesWithoutBoundary(GPCntType n, GPCntType m, std::span<double> out) const override {
    const base::DataVector all = this->genNodesWithoutBoundary(n); size_t k = 0;
    for (const GPCntType i : newPositions(n, m)) out[k++] = all[i];
  }
};
GPCntType doubling(LvlType l) { return (2u << l) - 1; }
GPCntType standardCC(LvlType l) { return l == 0 ? 1 : (1u << l) - 1; }  // 1 1 3 7: with offset 1 the usual 1, 3, 5, 9 points
GPCntType slow(LvlType l) { GPCntType n = 1; while (2 * l + 1 > n) n = 2 * n + 1; return n; }  // 1 3 7 7 15 ...
GPCntType slower(LvlType l) { return doubling(l / 2); }  // 1 1 3 3 7 7
GPCntType tripling(LvlType l) { GPCntType n = 3; while (l--) n *= 3; return n - 1; }  // 2 8 26
GPCntType timesThree(LvlType l) { GPCntType n = 1; while (l--) n *= 3; return n; }  // 1 3 9 27
int main() {
  static ByNodes<node_families::SecondTypeChebyshevNodes> cc; static ByNodes<node_families::EquidistantNodes> equi; static ByNodes<node_families::FirstTypeChebyshevNodes> cheb1;
  struct G { const char* name; Lvl2GPCntFunc f; LvlType L; };
  const SourceFunc f([](const base::DataVector& x) { double s = 0.3; for (size_t k = 0; k < x.size(); k++) s += double(k + 1) * x[k]; return std::exp(-s) + std::cos(s); });
  std::printf("%-6s %-12s %-3s %-3s  relative difference DSG - SG: %10s %10s %10s  %s\n", "nodes", "growth", "d", "b", "quad", "interp", "interplin", "#points dsg / sg");
  const auto run = [&](const char* nodes, NodeFamily* fam, const G& g, size_t d, LvlType b) {
    gFamily = fam; gGrowth = g.f;
    CompleteSGGenInstr gi(g.L, d); gi.setNodeFamily(fam); gi.setLvl2GPCntFunc(g.f); gi.setBoundaryLevelOffset(b); gi.setDomain({-1, 2});
    std::printf("%-6s %-12s %-3zu %-3u ", nodes, g.name, d, b);
    try {
      NodeCache c1, c2; const SparseGrid sg(gi, c1); const DeltasSparseGrid dsg(gi, c2);
      base::DataVector p(d); for (size_t k = 0; k < d; k++) p[k] = -0.7 + 0.83 * double(k);
      const auto rel = [](double a, double r) { return std::fabs(a - r) / std::fabs(r); };
      size_t nd = 0, ns = 0; for (size_t i = 0; i < dsg.nTG(); i++) nd += dsg.getDomainTensorGrid(i).tensorGrid.nGP(); for (size_t i = 0; i < sg.nTG(); i++) ns += sg.getDomainTensorGrid(i).tensorGrid.nGP();
      std::printf("%39.1e %10.1e %10.1e  %zu / %zu\n", rel(quadrature(f, dsg), quadrature(f, sg)), rel(interpolate(f, p, dsg), interpolate(f, p, sg)), rel(interpolateLinear(f, p, dsg), interpolateLinear(f, p, sg)), nd, ns);
    } catch (const std::exception& e) { std::printf("  EXCEPTION %s\n", e.what()); }
  };
  for (const size_t d : {1u, 3u}) for (const LvlType b : {0u, 1u, 2u}) {
    for (const G& g : {G{"doubling", doubling, 4}, G{"standardCC", standardCC, 5}, G{"slow", slow, 5}, G{"slower", slower, 6}, G{"tripling", tripling, 2}}) { run("cc", &cc, g, d, b); if (b == 1) run("equi", &equi, g, d, b); }
    run("cheb1", &cheb1, G{"timesThree", timesThree, 3}, d, b);
  }
}
