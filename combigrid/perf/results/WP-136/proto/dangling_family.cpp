// WP-136 phase 1: changing a threshold after a custom family was destroyed while one of its lines is
// retained (ASan; see run_dangling_family.sh).
#include <cstdio>
#include <memory>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>

class CustomNodes : public sgpp::combigrid::node_families::EquidistantNodes {};

int main() {
  sgpp::combigrid::NodeStorage storage;
  auto family = std::make_unique<CustomNodes>();
  (void)storage.getLine({family.get(), 7, 0});
  family.reset();
  std::printf("retained lines of the destroyed family: %zu\n", storage.nRetainedLines());
  std::fflush(stdout);
  storage.setKeepThreshold(100);
  std::printf("setKeepThreshold returned\n");
}
