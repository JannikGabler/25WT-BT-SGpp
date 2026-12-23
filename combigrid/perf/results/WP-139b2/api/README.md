# WP-139b2, part B: protected benchmarks and the new node-family API — how to apply

Six protected benchmark files use the removed getters (`getClenshawCurtisNodes()`, ...) or `NodeFamily*`; they do not compile with the
library change of this WP. The patch only renames (19 lines): includes `node_families/getter/x_nodes_getter.hpp` →
`node_families/x_nodes.hpp`, `getXNodes()` → `XNodes()`, and `perf::nodeFamilyByName` returns a `NodeFamily` instead of a `NodeFamily*`.
Reference values, tolerances and cases are unchanged.

## Apply (owner)

From the repo root, in a terminal outside of Claude Code, with the library change in the working tree:

```bash
git apply combigrid/perf/results/WP-139b2/api/api-benchmarks.patch
python3 combigrid/perf/scripts/perf.py verify     # must list exactly the six files below
python3 combigrid/perf/scripts/perf.py protect --authorized-by-owner
python3 combigrid/perf/scripts/perf.py verify     # passes
```

Files (below `combigrid/benchmarks/`): `perf/perf_problems.hpp`, `bachelor_thesis/comparison/sin_example_template.cpp`,
`bachelor_thesis/comparison/uq_electron_beam_template.cpp`, `dsg_quadrature/template_complete_dsg_quadrature.hpp`,
`quadrature/template_complete_sg_quadrature.hpp`, `multiindex_vector/multiindex_vector_benchmark.cpp`.

Do not commit it on its own: it belongs to the library change. If WP-139b2 is rejected, `perf.py reject --apply` restores these files and
`protected.sha256` together with the library.
