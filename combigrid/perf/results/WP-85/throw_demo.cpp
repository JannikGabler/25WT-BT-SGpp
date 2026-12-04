// Public-API demo: a source function that throws inside each operator; prints what arrives.
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <sgpp_combigrid.hpp>

using namespace sgpp::combigrid;
using sgpp::base::DataVector;

int main(int argc, char** argv) {
  const char* op = argc > 1 ? argv[1] : "quad_sg";
  CompleteSGGenInstr genInstr(4, 4);
  genInstr.setNodeFamily(getEquidistantNodes());
  genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  genInstr.setBoundaryLevelOffset(0);
  const SparseGrid sg(genInstr);
  const DeltasSparseGrid dsg(genInstr);
  const SourceFunc f([](const DataVector& x) -> double {
    if (x[0] >= 0.7) throw std::runtime_error("user function failed");
    return x[0];
  });
  const DataVector p{0.71, 0.3, 0.55, 0.2};
  try {
    if (!strcmp(op, "quad_sg")) quadrature(f, sg);
    else if (!strcmp(op, "quad_dsg")) quadrature(f, dsg);
    else if (!strcmp(op, "interp_sg")) interpolate(f, p, sg);
    else if (!strcmp(op, "interp_dsg")) interpolate(f, p, dsg);
    else if (!strcmp(op, "lin_sg")) interpolateLinear(f, p, sg);
    else if (!strcmp(op, "lin_dsg")) interpolateLinear(f, p, dsg);
  } catch (const std::runtime_error& e) {
    std::printf("%s: caught runtime_error: %s\n", op, e.what());
    return 0;
  }
  std::printf("%s: no exception\n", op);
  return 1;
}
