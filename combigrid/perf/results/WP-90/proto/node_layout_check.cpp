// Prototype (WP-90): checks the node-value facts the NodeStorage design relies on, bitwise:
// (1) the inner nodes of a boundary line [0, inner(n), 1] are genNodesWithoutBoundary(n);
// (2) the delta nodes of level l (doubling) are the regular inner nodes of level l at the even
//     0-based positions; level 0 delta == regular;
// (3) mapToDomain(x, 0, 1) == x for every node (identity on [0, 1]).
#include <bit>
#include <cstdint>
#include <cstdio>
#include <sgpp_combigrid.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>

using namespace sgpp::combigrid;
static bool same(double a, double b) { return std::bit_cast<uint64_t>(a) == std::bit_cast<uint64_t>(b); }

int main() {
  struct F { const char* name; NodeFamily* f; bool nested; };
  F fams[] = {{"equi", getEquidistantNodes(), true}, {"cc", getClenshawCurtisNodes(), true},
              {"cheb1", getFirstTypeChebyshevNodes(), false}};
  size_t bad1 = 0, bad2 = 0, bad3 = 0, checked = 0;
  for (const F& fam : fams) {
    for (LvlType l = 0; l <= 20; l++) {
      const GPCntType n = doublingLvl2GPCntFunction(l);
      const auto inner = fam.f->genNodes(n, false);
      const auto bnd = fam.f->genNodes(n + 2, true);
      if (!same(bnd[0], 0.0) || !same(bnd[n + 1], 1.0)) bad1++;
      for (GPCntType i = 0; i < n; i++) { bad1 += !same(bnd[i + 1], inner[i]); }
      for (GPCntType i = 0; i < n + 2; i++) { bad3 += !same(tools::mapToDomain(bnd[i], 0.0, 1.0), bnd[i]); }
      checked += n;
      if (fam.nested) {
        const auto delta = fam.f->genDeltaNodes(l, doublingLvl2GPCntFunction, false);
        const auto deltaB = fam.f->genDeltaNodes(l, doublingLvl2GPCntFunction, true);
        for (size_t k = 0; k < delta.size(); k++) {
          bad2 += !same(delta[k], inner[2 * k]);
          bad2 += !same(deltaB[k + 1], delta[k]);
        }
        bad2 += !same(deltaB[0], 0.0) + !same(deltaB[delta.size() + 1], 1.0);
      }
    }
  }
  std::printf("checked %zu inner nodes (3 families, levels 0..20)\n", checked);
  std::printf("(1) boundary line inner == without-boundary: %zu mismatches\n", bad1);
  std::printf("(2) delta == regular at even positions, delta+boundary inner == delta: %zu mismatches\n", bad2);
  std::printf("(3) mapToDomain(x,0,1) == x: %zu mismatches\n", bad3);
  return (bad1 + bad2 + bad3) != 0;
}
