# WP-139d, item 2: protected patch (unused include)

`benchmarks/dsg_quadrature/template_complete_dsg_quadrature.hpp` includes `tools/math/power.hpp` without using it (it calls `std::pow`). Nothing else
uses the header. Until the patch is applied, `power.hpp` stays in the tree.

From the repo root, in a terminal outside of Claude Code:

```bash
git apply combigrid/perf/results/WP-139d/power/protected.patch
rm combigrid/src/sgpp/combigrid/tools/math/power.hpp
python3 combigrid/perf/scripts/perf.py verify    # must list exactly this file as modified
python3 combigrid/perf/scripts/perf.py protect --authorized-by-owner
```
