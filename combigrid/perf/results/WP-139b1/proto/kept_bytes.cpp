#include <cstdio>
#include <sgpp_combigrid.hpp>
using namespace sgpp::combigrid;
int main() {
  struct C { const char* n; NodeFamily* f; size_t d; LvlType L; };
  for (const C c : {C{"cc", getClenshawCurtisNodes(), 2, 12}, C{"cc", getClenshawCurtisNodes(), 3, 9}, C{"cc", getClenshawCurtisNodes(), 5, 6}, C{"cc", getClenshawCurtisNodes(), 7, 4}, C{"cc", getClenshawCurtisNodes(), 10, 2}, C{"cheb1", getFirstTypeChebyshevNodes(), 5, 4}, C{"equi", getEquidistantNodes(), 3, 5}, C{"cc", getClenshawCurtisNodes(), 2, 20}}) {
    CompleteSGGenInstr gi(c.L, c.d); gi.setNodeFamily(c.f); gi.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
    const SparseGrid sg(gi);
    const SourceFunc f([](const sgpp::base::DataVector& x) { return x[0]; });
    interpolate(f, sgpp::base::DataVector(c.d, 0.3), sg);
    size_t dsgBytes = 0;
    if (c.f != getFirstTypeChebyshevNodes()) { const DeltasSparseGrid dsg(gi); interpolate(f, sgpp::base::DataVector(c.d, 0.3), dsg); dsgBytes = dsg.getCrossCallOperatorDataCacheBytes(); }
    std::printf("%s d%zu L%u: SG interpolate keeps %zu bytes, DSG interpolate %zu bytes\n", c.n, c.d, c.L, sg.getCrossCallOperatorDataCacheBytes(), dsgBytes);
  }
}
