// WP-144: ways of using the refinement that user_inputs.cpp does not cover, with its functions (CC nodes, boundary offset 1).
// Usage: usage_patterns <pattern> <function index>; one line per result, compare old and new library by eye (run_patterns.sh).
#define USAGE_PATTERNS
#include "user_inputs.cpp"

struct Problem {
  CachedSourceFunc f;
  DimAdaptRefQuadGainIndicator quad{f};
  DimAdaptRefInterpGainIndicator interp{f};
  DimAdaptRefNewPointsIndicator cost;
  DimAdaptRefCompositeProductIndicator product{quad, cost};
  explicit Problem(std::function<double(const DataVector&)> func) : f(std::move(func)) {}
  DimAdaptRefIndicator& get(const std::string& g) { return g == "interp" ? static_cast<DimAdaptRefIndicator&>(interp) : g == "quad" ? static_cast<DimAdaptRefIndicator&>(quad) : product; }
};
SparseGrid rootOf(const Func& func, size_t d) {
  CompleteSGGenInstr instr(0, d);
  instr.setDomain({func.lo, func.hi});
  instr.setNodeFamily(ClenshawCurtisNodes());
  instr.setBoundaryLevelOffset(1);
  return SparseGrid(instr);
}
DimAdaptRefCriteria rel(double tolerance, size_t budget = 20000) {
  DimAdaptRefCriteria c;
  c.relTolerance = tolerance; c.maxBulk = 16; c.maxEvaluations = budget;
  return c;
}
char letter(const DimAdaptRefStatistics& s) { return "TNGES"[static_cast<int>(s.stopReason)]; }

int main(int, char** argv) {
  const std::string pattern = argv[1];
  const std::vector<Func> all = functions();
  const Func& func = all.at(std::stoul(argv[2]));
  const char* name = func.name.c_str();
  for (const size_t d : func.dims) for (const std::string g : {"quad", "quad x new", "interp"}) {
    if (d > 5 || (d == 1 && func.dims.size() > 1)) continue;
    if (pattern == "nobudget") {  // only relTolerance: does the call end? (2 s)
      Problem p(func.f); SparseGrid grid = rootOf(func, d);
      DimAdaptRefCriteria c = rel(1e-4, std::numeric_limits<size_t>::max()); c.maxSeconds = 2; if (d == 1) c.maxLevel = {16};
      const auto s = grid.refine(p.get(g), c);
      std::printf("nobudget|%s|%zu|%s|%s\n", name, d, g.c_str(), s.stopReason == DimAdaptRefStopReason::MaxSeconds ? "DOES NOT END" : "ends");
    } else if (pattern == "tighten") {  // 1e-2, 1e-4, 1e-6 on one grid; further call at the end adds nothing; new indicator: the same
      Problem p(func.f); SparseGrid grid = rootOf(func, d);
      std::string text; DimAdaptRefStatistics s;
      for (const double t : {1e-2, 1e-4, 1e-6}) { s = grid.refine(p.get(g), rel(t)); text += letter(s); text += " " + std::to_string(p.f.statistics().inserts) + ", "; }
      const bool done = s.stopReason == DimAdaptRefStopReason::Tolerance;
      Problem other(func.f);
      const size_t again = grid.refine(p.get(g), rel(1e-6)).addedTensorGrids, fresh = grid.refine(other.get(g), rel(1e-6)).addedTensorGrids;
      std::printf("tighten|%s|%zu|%s|%s%s\n", name, d, g.c_str(), text.c_str(), !done ? "budget" : again + fresh == 0 ? "further calls add nothing" : "FURTHER CALLS ADD GRIDS");
    } else if (pattern == "scale") {  // other units of f: a factor 2^k changes nothing
      uint64_t hashes[3]; char stops[3]; int i = 0;
      for (const double factor : {1.0, std::ldexp(1.0, -40), std::ldexp(1.0, 30)}) {
        Problem p([&func, factor](const DataVector& x) { return factor * func.f(x); }); SparseGrid grid = rootOf(func, d);
        stops[i] = letter(grid.refine(p.get(g), rel(1e-4))); hashes[i++] = setHash(grid);
      }
      const bool same = hashes[0] == hashes[1] && hashes[0] == hashes[2] && stops[0] == stops[1] && stops[0] == stops[2];
      std::printf("scale|%s|%zu|%s|%s\n", name, d, g.c_str(), same ? "same grid" : "DEPENDS ON THE UNIT");
    } else if (pattern == "threads") {
      uint64_t hashes[3]; int i = 0;
      for (const int t : {1, 3, 16}) { omp_set_num_threads(t); Problem p(func.f); SparseGrid grid = rootOf(func, d); grid.refine(p.get(g), rel(1e-6)); hashes[i++] = setHash(grid); }
      std::printf("threads|%s|%zu|%s|%s\n", name, d, g.c_str(), hashes[0] == hashes[1] && hashes[0] == hashes[2] ? "same grid" : "DEPENDS ON THE THREADS");
    } else if (pattern == "vector" && g != "quad x new") {  // (f, 1e-6 f^2), relative norm in both places; error of every output relative to its size
      for (const bool relative : {false, true}) {
        const CachedVectorSourceFunc f([&func](const DataVector& x, std::span<double> out) { out[0] = func.f(x); out[1] = 1e-6 * out[0] * out[0]; }, 2);
        DimAdaptRefQuadGainIndicator quad(f); DimAdaptRefInterpGainIndicator interp(f); SparseGrid grid = rootOf(func, d);
        DimAdaptRefCriteria c = rel(1e-4);
        const auto magnitudes = estimateOutputMagnitudes(f, HyperCubeArea(d, {func.lo, func.hi}));
        if (relative) { c.outputNorm = relativeMaxNorm(magnitudes); quad.setOutputNorm(c.outputNorm); interp.setOutputNorm(c.outputNorm); }
        const auto s = g == "quad" ? grid.refine(quad, c) : grid.refine(interp, c);
        const size_t evals = f.statistics().inserts;  // with the 64 points of the magnitudes
        double e[2] = {0, 0};
        std::mt19937_64 gen(5); std::uniform_real_distribution<double> u(func.lo, func.hi);
        SparseGrid fine = rootOf(func, d);  // reference of the integrals: a much finer refinement for both outputs
        if (g == "quad") {
          DimAdaptRefInterpGainIndicator other(f); DimAdaptRefCriteria b = rel(0, 60000); b.bulkThreshold = 0; fine.refine(other, b);
          const DataVector q = quadrature(f, grid), r = quadrature(f, fine);
          for (int k : {0, 1}) e[k] = std::abs(q[k] - r[k]) / std::pow(func.hi - func.lo, d);
        } else for (int i = 0; i < 8; i++) {
          DataVector x(d); for (size_t k = 0; k < d; k++) x[k] = u(gen);
          const DataVector y = interpolate(f, x, grid); const double t = func.f(x);
          e[0] = std::max(e[0], std::abs(y[0] - t)); e[1] = std::max(e[1], std::abs(y[1] - 1e-6 * t * t));
        }
        std::printf("vector|%s|%zu|%s, %s|%c, %zu evaluations, errors %.0e %.0e\n", name, d, g.c_str(), relative ? "relative norm" : "default norm", letter(s), evals,
                    magnitudes[0] > 0 ? e[0] / magnitudes[0] : e[0], magnitudes[1] > 0 ? e[1] / magnitudes[1] : e[1]);
      }
    }
  }
}
