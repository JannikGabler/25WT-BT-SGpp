// WP-138: is the interpolation with Clenshaw-Curtis nodes correct on levels without boundary nodes?
// Compares interpolate (library) with textbookInterpolate (product formula) for a polynomial that the
// interpolant of the level must reproduce, d = 1, per level and boundary level offset.
#include <cmath>
#include <cstdio>
#include <limits>
#include <sgpp_combigrid.hpp>
using namespace sgpp;
using namespace sgpp::combigrid;

int main() {
  const SourceFunc f([](const base::DataVector& x) { return std::pow(x[0], 3) - 0.3 * x[0]; });
  const double x = 0.3217;
  const double exact = std::pow(x, 3) - 0.3 * x;
  std::printf("%-8s %-6s %-3s %12s %12s\n", "nodes", "offset", "L", "err interp", "err textbook");
  for (const bool cc : {true, false}) {
    for (const LvlType offset : {LvlType{0}, LvlType{2}, LvlType{3}, std::numeric_limits<LvlType>::max()}) {
      for (LvlType lvl = 1; lvl <= 5; lvl++) {
        CompleteSGGenInstr instr(lvl, 1);
        instr.setNodeFamily(cc ? getClenshawCurtisNodes() : getFirstTypeChebyshevNodes());
        instr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
        instr.setBoundaryLevelOffset(offset);
        const SparseGrid sg(instr);
        const base::DataVector point(1, x);
        std::printf("%-8s %-6d %-3u %12.2e %12.2e\n", cc ? "cc" : "cheb1",
                    offset == std::numeric_limits<LvlType>::max() ? -1 : static_cast<int>(offset), lvl,
                    std::fabs(interpolate(f, point, sg) - exact),
                    std::fabs(textbookInterpolate(f, point, sg) - exact));
      }
    }
  }
}
