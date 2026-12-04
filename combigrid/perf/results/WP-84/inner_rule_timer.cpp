// Times NodeFamily::getQuadRule(n, false)->genWeightsInplace (one call, cold) for the CC family.
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
int main(int argc, char** argv) {
  const unsigned n = std::atoi(argv[1]);
  std::vector<double> w(n);
  auto* rule = sgpp::combigrid::getClenshawCurtisNodes()->getQuadRule(n, false);
  double best = 1e30;
  for (int rep = 0; rep < 3; rep++) {
    const auto t0 = std::chrono::steady_clock::now();
    rule->genWeightsInplace(w);
    best = std::min(best, std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count());
  }
  double s = 0; for (double x : w) s += x;
  std::printf("n %u: best of 3 %.6f s (sum %.15f)\n", n, best, s);
}
