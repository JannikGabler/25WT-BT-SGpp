#include <cmath>
#include <cstdio>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_rules/clenshaw_curtis_weights.hpp>
#include <vector>
// Writes the CC weights of all sizes 2..4097 as raw doubles to stdout.
int main() {
  for (size_t n = 2; n <= 4097; n++) {
    std::vector<double> w(n);
    sgpp::combigrid::tools::quadrature::genClenshawCurtisWeights(w);
    std::fwrite(w.data(), sizeof(double), n, stdout);
  }
}
