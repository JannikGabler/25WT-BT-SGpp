// Does CompleteSGGenInstr generate the same grid inside a user's parallel region?
#include <omp.h>
#include <cstdio>
#include <sgpp_combigrid.hpp>
using namespace sgpp::combigrid;

static double quad(const SparseGrid& sg) {
  return quadrature(SourceFunc([](const sgpp::base::DataVector& x) { return x[0] + 2 * x[1]; }), sg);
}

int main() {
  auto make = []() {
    CompleteSGGenInstr g(12, 6);  // > 1000 multi-indices: parallel MI population
    g.setNodeFamily(getEquidistantNodes());
    g.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
    g.setBoundaryLevelOffset(1);
    return g;
  };
  CompleteSGGenInstr outsideInstr = make();
  const SparseGrid outside(outsideInstr);
  std::printf("outside: nTG=%zu quad=%.17g\n", outside.nTG(), quad(outside));
#pragma omp parallel num_threads(2)
  {
#pragma omp single
    {
      CompleteSGGenInstr insideInstr = make();
      const SparseGrid inside(insideInstr);
      std::printf("inside (level %d, max threads %d): nTG=%zu equal=%d quad=%.17g\n",
                  omp_get_level(), omp_get_max_threads(), inside.nTG(), inside == outside,
                  quad(inside));
    }
  }
}
