#include <cstdint>
#include <cstdio>
#include <cstring>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_rules/clenshaw_curtis_weights.hpp>
#include <vector>
// Prints a hash of the bit patterns of the CC weights per size, and the sizes 2^k+1 individually.
int main() {
  uint64_t all = 1469598103934665603ull;
  for (size_t n = 2; n <= 4097; n++) {
    std::vector<double> w(n);
    sgpp::combigrid::tools::quadrature::genClenshawCurtisWeights(w);
    uint64_t h = 1469598103934665603ull;
    for (double x : w) { uint64_t b; std::memcpy(&b, &x, 8); h = (h ^ b) * 1099511628211ull; }
    all = (all ^ h) * 1099511628211ull;
    if (((n - 1) & (n - 2)) == 0) std::printf("n=%zu %016llx\n", n, (unsigned long long)h);
  }
  std::printf("all %016llx\n", (unsigned long long)all);
}
