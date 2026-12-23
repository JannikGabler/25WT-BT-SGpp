// WP-139b2: bug 1 (stale nodes of a family at the address of a destroyed one) with the API before WP-139b2.
#include <cmath>
#include <cstdio>
#include <sgpp_combigrid.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
using namespace sgpp::combigrid;
class PowerNodes : public node_families::EquidistantNodes {
 public:
  explicit PowerNodes(double p) : p_(p) {}
  void genNodesWithoutBoundary(GPCntType n, std::span<double> out) const override {
    for (GPCntType i = 0; i < n; i++) out[i] = std::pow((i + 1.0) / (n + 1.0), p_);
  }
 private:
  double p_;
};
double middleNodeOfAGrid(double p) {
  PowerNodes family(p);
  CompleteSGGenInstr instr(3, 2);
  instr.setNodeFamily(&family);
  const SparseGrid grid(instr);
  return grid.getUnitNodes(0, 0)[1];
}
int main() {
  for (const double p : {1.0, 2.0, 3.0}) std::printf("p = %g: middle node %g, expected %g\n", p, middleNodeOfAGrid(p), std::pow(0.5, p));
}
