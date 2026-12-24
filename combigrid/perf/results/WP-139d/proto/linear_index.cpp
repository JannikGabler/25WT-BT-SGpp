// Is MI::toLinearIndex the inverse of the grids' linear index (dimension 0 fastest)?
#include <cstdio>
#include <sgpp/combigrid/multiindices/multiindex.hpp>
using MI = sgpp::combigrid::MI<unsigned int>;
int main() {
  for (const MI& n : {MI{3, 3}, MI{3, 5}, MI{2, 3, 4}}) {
    size_t nGP = 1, wrong = 0;
    for (const unsigned k : n) nGP *= k;
    for (size_t idx = 0; idx < nGP; idx++) {
      MI mi(n.size());
      size_t rest = idx;
      for (size_t dim = 0; dim < n.size(); dim++) { mi[dim] = rest % n[dim]; rest /= n[dim]; }
      wrong += mi.toLinearIndex(n) != idx;
    }
    std::printf("%zu dims, n0 = %u, n1 = %u: %zu of %zu wrong\n", n.size(), n[0], n[1], wrong, nGP);
  }
}
