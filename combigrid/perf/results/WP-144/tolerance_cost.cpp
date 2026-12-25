// WP-144: cost of the tolerance check: refinement at d = 100 with a tolerance that is never met (checked every round), indicator = new points only
// with synthetic error contributions, so that the engine dominates. Median of 15 runs in ms. Run against both snapshots (LD_LIBRARY_PATH).
#include <omp.h>

#include <algorithm>
#include <cstdio>
#include <sgpp_combigrid.hpp>
#include <vector>

using namespace sgpp::combigrid;  // NOLINT

class Synthetic : public DimAdaptRefIndicator {
 public:
  size_t nErrorContributions() const override { return 1; }
  void computeBatch(const DimAdaptRefContext& c, const DimAdaptRefBatch& b) override {
    for (size_t i = 0; i < b.mis.size(); i++) {
      double v = 1;
      const auto mi = c.closure.getMI(b.mis[i]);
      for (size_t k = 0; k < mi.size(); k++) if (mi[k] != 0) v *= std::pow(0.5 / (1 + 0.05 * k), mi[k]);
      b.rankingValues[i] = b.errorContributions[i] = v;
    }
  }
};

int main() {
  for (const double tolerance : {0.0, 1e-30}) for (const size_t calls : {1, 10}) {
    std::vector<double> ms;
    for (int run = 0; run < 15; run++) {
      CompleteSGGenInstr instr(0, 100);
      instr.setNodeFamily(ClenshawCurtisNodes());
      instr.setBoundaryLevelOffset(1);
      SparseGrid grid(instr);
      Synthetic indicator;
      DimAdaptRefCriteria c;
      c.relTolerance = tolerance; c.maxTensorGrids = 20000 / calls; c.maxBulk = 64;
      const double begin = omp_get_wtime();
      for (size_t i = 0; i < calls; i++) grid.refine(indicator, c);
      ms.push_back(1e3 * (omp_get_wtime() - begin));
    }
    std::ranges::sort(ms);
    std::printf("tolerance %s, %2zu calls: %.2f ms\n", tolerance > 0 ? "set  " : "unset", calls, ms[7]);
  }
}
