// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sparse_grid_tensor_grid_order_test.cpp
 * @brief Boost.Test cases for the storage order of the tensor grids of @c SparseGrid and
 * @c DeltasSparseGrid (the order contract of @c SparseGridBase): the tensor grids with a non-zero
 * coefficient first, then those with coefficient 0; within each part first the tensor grids with at
 * least 1/4096 of the part's grid points by decreasing number of grid points, then the others in
 * sum-lex order (|l|_1 ascending, then lexicographic, dimension 0 most significant), ties in
 * sum-lex order.
 *
 * Checked against a comparator sort for complete and multi-index-vector grids of all built-in node
 * families, boundary level offsets 0 / 1 / 2, unit and non-unit domains, d = 1, a single tensor
 * grid and tensor grids of equal size; the same set assigned in a shuffled or reversed order (as a
 * refinement may pass it) gives the same grid: levels, coefficients, @c operator== and operator
 * results bitwise (incl. @c interpolate on a deltas sparse grid, whose combination is not
 * compensated); a grid's closure grown by insertions and assigned back gives the grid of the grown
 * set (both grid types).
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <ctime>
#include <numeric>
#include <random>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/functions/growth_functions/doubling_growth.hpp>
#include <sgpp/combigrid/functions/growth_functions/linear_growth.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/first_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/linear_interpolation.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <type_traits>
#include <typeinfo>
#include <utility>
#include <vector>

using sgpp::base::DataVector;
using sgpp::combigrid::CompleteSGGenInstr;
using sgpp::combigrid::CTCoeffType;
using sgpp::combigrid::DeltasSparseGrid;
using sgpp::combigrid::GPCntType;
using sgpp::combigrid::LvlMIVec;
using sgpp::combigrid::LvlType;
using sgpp::combigrid::MIVecSGGenInstr;
using sgpp::combigrid::NodeFamily;
using sgpp::combigrid::SGCoreAttributes;
using sgpp::combigrid::SGGenInstr;
using sgpp::combigrid::SourceFunc;
using sgpp::combigrid::SparseGrid;
using sgpp::combigrid::SparseGridBase;

namespace {

using MIsWithCoeffs = std::pair<LvlMIVec, std::vector<CTCoeffType>>;

/// The multi-indices of the generated closure of @p genInstr with their coefficients, in its
/// order: all or only those with a non-zero coefficient.
MIsWithCoeffs generatedMIs(const SGGenInstr& genInstr, const bool nonZeroOnly) {
  const sgpp::combigrid::CTCoeffMIClosure closure = genInstr.genCTCoeffMIClosure();
  MIsWithCoeffs out{LvlMIVec(closure.nDim(), 0), {}};
  for (size_t idx = 0; idx < closure.size(); idx++) {
    if (nonZeroOnly && closure.getCoefficient(idx) == 0) continue;
    out.first.push_back(closure.getMI(idx));
    out.second.push_back(closure.getCoefficient(idx));
  }
  return out;
}

/// A @c SparseGrid whose closure can be replaced (through @c getClosure, then the update).
class AssignableSG : public SparseGrid {
 public:
  using SparseGrid::SparseGrid;
  void assign(const MIsWithCoeffs& mis) {
    getClosure() = sgpp::combigrid::CTCoeffMIClosure(mis.first);  // Coefficients recomputed
    updateClosureDependentData();
  }
  void assignClosure(sgpp::combigrid::CTCoeffMIClosure closure) {
    getClosure() = std::move(closure);
    updateClosureDependentData();
  }
  static MIsWithCoeffs misOf(const SGGenInstr& genInstr) {
    return generatedMIs(genInstr, /*nonZeroOnly=*/true);
  }
};

/// A @c DeltasSparseGrid whose closure can be replaced (through @c getClosure, then the update).
class AssignableDSG : public DeltasSparseGrid {
 public:
  using DeltasSparseGrid::DeltasSparseGrid;
  void assign(const MIsWithCoeffs& mis) {
    getClosure() = sgpp::combigrid::CTCoeffMIClosure(mis.first);  // Coefficients recomputed
    updateClosureDependentData();
  }
  void assignClosure(sgpp::combigrid::CTCoeffMIClosure closure) {
    getClosure() = std::move(closure);
    updateClosureDependentData();
  }
  static MIsWithCoeffs misOf(const SGGenInstr& genInstr) {
    return generatedMIs(genInstr, /*nonZeroOnly=*/false);
  }
};

/// Grid settings of one test configuration.
struct Settings {
  NodeFamily nodeFamily;
  LvlType boundaryLvlOffset;
  bool unitDomain;
};

void configure(SGCoreAttributes& attributes, const Settings& settings) {
  attributes.setNodeFamily(settings.nodeFamily);
  attributes.setGrowthFunction(sgpp::combigrid::DoublingGrowth());
  attributes.setBoundaryLevelOffset(settings.boundaryLvlOffset);
  attributes.setDomain(settings.unitDomain ? std::pair{0.0, 1.0} : std::pair{-0.5, 1.5});
}

CompleteSGGenInstr completeInstr(const LvlType maxLvl, const size_t nDim,
                                 const Settings& settings) {
  CompleteSGGenInstr genInstr(maxLvl, nDim);
  configure(genInstr, settings);
  return genInstr;
}

/// Grid points of the tensor grids [begin, end) of @p grid (default: the default selection), in
/// storage order.
std::vector<size_t> pointCounts(const SparseGridBase& grid, const size_t begin = 0,
                                size_t end = SIZE_MAX) {
  end = std::min(end, grid.nTG());
  std::vector<size_t> counts(end - begin);
  for (size_t tg = begin; tg < end; tg++)
    counts[tg - begin] = grid.getDomainTensorGrid(tg).tensorGrid.nGP();
  return counts;
}

/// Whether tensor grid @p a precedes @p b in the order contract (strict, a comparator-based oracle
/// independent of the implementation); @p floorPts = total / SMALL_TG_POINT_SHARE_DIVISOR.
bool precedes(const sgpp::combigrid::LvlMIVecView levels, const std::vector<size_t>& nGP,
              const size_t floorPts, const size_t a, const size_t b) {
  const size_t keyA = nGP[a] >= floorPts ? nGP[a] : 0, keyB = nGP[b] >= floorPts ? nGP[b] : 0;
  if (keyA != keyB) return keyA > keyB;
  size_t sumA = 0, sumB = 0;
  for (size_t k = 0; k < levels.nDim(); k++) {
    sumA += levels(a, k);
    sumB += levels(b, k);
  }
  if (sumA != sumB) return sumA < sumB;
  for (size_t k = 0; k < levels.nDim(); k++) {
    if (levels(a, k) != levels(b, k)) return levels(a, k) < levels(b, k);
  }
  return false;
}

/// Number of tensor grids with a non-zero coefficient of @p grid at or above the floor (the exactly
/// sorted head of that part).
size_t headSize(const SparseGridBase& grid) {
  const std::vector<size_t> nGP =
      pointCounts(grid, 0, grid.nTG(sgpp::combigrid::TGSelection::NonZeroCoeff));
  const size_t floorPts =
      std::accumulate(nGP.begin(), nGP.end(), size_t{0}) /
      sgpp::combigrid::constants::sparse_grid_storage::SMALL_TG_POINT_SHARE_DIVISOR;
  return static_cast<size_t>(std::ranges::count_if(nGP, [&](size_t n) { return n >= floorPts; }));
}

/// Checks that the tensor grids [begin, end) of @p grid (one part) are in the order of the
/// contract; returns the number of violations.
size_t partViolations(const SparseGridBase& grid, const size_t begin, const size_t end) {
  const std::vector<size_t> nGP = pointCounts(grid, begin, end);
  const size_t floorPts =
      std::accumulate(nGP.begin(), nGP.end(), size_t{0}) /
      sgpp::combigrid::constants::sparse_grid_storage::SMALL_TG_POINT_SHARE_DIVISOR;
  const sgpp::combigrid::LvlMIVecView levels = grid.getTensorGridMIs().subview(begin, end - begin);
  size_t nViolations = 0;
  for (size_t tg = 1; tg < nGP.size(); tg++) {
    if (!precedes(levels, nGP, floorPts, tg - 1, tg)) nViolations++;
  }
  return nViolations;
}

/// Checks that the tensor grids of @p grid (default selection) are stored in the order of the
/// contract: the non-zero coefficients first, each part in its order.
void checkContract(const SparseGridBase& grid) {
  const size_t nNonZero =
      std::min(grid.nTG(sgpp::combigrid::TGSelection::NonZeroCoeff), grid.nTG());
  for (size_t tg = 0; tg < grid.nTG(); tg++) {
    BOOST_CHECK_EQUAL(grid.getCoefficients()[tg] != 0, tg < nNonZero);
  }
  BOOST_CHECK_EQUAL(partViolations(grid, 0, nNonZero), 0u);
  BOOST_CHECK_EQUAL(partViolations(grid, nNonZero, grid.nTG()), 0u);
}

/// (multi-index, coefficient) pairs of @p levels / @p coeffs, sorted (set comparison).
std::vector<std::pair<std::vector<LvlType>, CTCoeffType>> sortedPairs(
    const sgpp::combigrid::LvlMIVecView levels, const std::span<const CTCoeffType> coeffs) {
  std::vector<std::pair<std::vector<LvlType>, CTCoeffType>> pairs;
  for (size_t i = 0; i < levels.nMI(); i++) {
    std::vector<LvlType> mi(levels.nDim());
    for (size_t k = 0; k < levels.nDim(); k++) mi[k] = levels(i, k);
    pairs.emplace_back(std::move(mi), coeffs[i]);
  }
  std::ranges::sort(pairs);
  return pairs;
}

/// Checks that @p grid holds exactly the tensor grids @p mis (in any order).
void checkSameSet(const SparseGridBase& grid, const MIsWithCoeffs& mis) {
  const std::vector<CTCoeffType> coeffs(grid.getCoefficients().begin(),
                                        grid.getCoefficients().end());
  BOOST_CHECK(sortedPairs(grid.getTensorGridMIs(), coeffs) ==
              sortedPairs(mis.first.getView(), mis.second));
}

MIsWithCoeffs permuted(const MIsWithCoeffs& mis, const std::vector<size_t>& perm) {
  const size_t nDim = mis.first.nDim();
  MIsWithCoeffs out{LvlMIVec(nDim, perm.size()), std::vector<CTCoeffType>(perm.size())};
  for (size_t i = 0; i < perm.size(); i++) {
    for (size_t k = 0; k < nDim; k++) out.first(i, k) = mis.first(perm[i], k);
    out.second[i] = mis.second[perm[i]];
  }
  return out;
}

/// Reversed and two shuffled orders of @p n indices.
std::vector<std::vector<size_t>> permutations(const size_t n) {
  std::vector<size_t> identity(n);
  std::iota(identity.begin(), identity.end(), size_t{0});
  std::vector<std::vector<size_t>> perms{identity, identity, identity};
  std::ranges::reverse(perms[0]);
  std::shuffle(perms[1].begin(), perms[1].end(), std::mt19937_64(42));
  std::shuffle(perms[2].begin(), perms[2].end(), std::mt19937_64(4242));
  return perms;
}

double testFunc(const DataVector& x) {
  double value = 1.0;
  for (size_t k = 0; k < x.size(); k++) value *= std::cos(0.7 * x[k] + 0.1) + 0.3 * x[k];
  return value;
}

/// A point inside the domain of @p grid.
DataVector queryPoint(const SparseGridBase& grid) {
  DataVector point(grid.nDim());
  for (size_t k = 0; k < grid.nDim(); k++) {
    const double lo = grid.getDomainNodes(k, 0).front();
    point[k] = lo + 0.07 * static_cast<double>(k + 1) + 0.13;
  }
  return point;
}

uint64_t bits(const double value) { return std::bit_cast<uint64_t>(value); }

/// Bit patterns of quadrature, global and multilinear interpolation on @p grid.
template <typename Grid>
std::vector<uint64_t> operatorResults(const Grid& grid) {
  const SourceFunc func(testFunc);
  const DataVector point = queryPoint(grid);
  return {bits(sgpp::combigrid::quadrature(func, grid)),
          bits(sgpp::combigrid::interpolate(func, point, grid)),
          bits(sgpp::combigrid::interpolateLinear(func, point, grid))};
}

/// Checks that @p grid is a copy of @p fresh: the same sequence, equal, the same results bitwise.
template <typename Grid>
void checkSameGrid(const Grid& grid, const Grid& fresh, const bool withResults) {
  BOOST_REQUIRE_EQUAL(grid.nTG(), fresh.nTG());
  BOOST_CHECK(grid.getTensorGridMIs() == fresh.getTensorGridMIs());
  BOOST_CHECK(std::ranges::equal(grid.getCoefficients(), fresh.getCoefficients()));
  BOOST_CHECK(grid == fresh);
  BOOST_CHECK(fresh == grid);
  if (!withResults) return;
  const std::vector<uint64_t> results = operatorResults(grid),
                              freshResults = operatorResults(fresh);
  const char* const names[] = {"quadrature", "interpolate", "interpolateLinear"};
  for (size_t op = 0; op < results.size(); op++) {
    BOOST_TEST_CONTEXT((std::is_same_v<Grid, SparseGrid> ? "SparseGrid " : "DeltasSparseGrid ")
                       << names[op]) {
      BOOST_CHECK_EQUAL(results[op], freshResults[op]);
    }
  }
}

/**
 * The grid of @p genInstr follows the contract and holds the generator's set; assigning that set
 * in other orders gives the same grid (the same sequence and nodes). Operator results are compared
 * on small grids, for the first order only: the operators depend on nothing else.
 */
template <typename Assignable, typename Grid>
void checkGridOfInstr(const SGGenInstr& genInstr) {
  const Grid fresh(genInstr);
  const MIsWithCoeffs mis = Assignable::misOf(genInstr);
  checkContract(fresh);
  checkSameSet(fresh, mis);
  bool withResults = fresh.nTG() <= 2000;
  Assignable grid(genInstr);
  for (const std::vector<size_t>& perm : permutations(mis.second.size())) {
    grid.assign(permuted(mis, perm));
    checkSameGrid<Grid>(grid, fresh, withResults);
    withResults = false;
  }
}

/// Both grid types (deltas sparse grids only for nested nodes).
void checkBothGridTypes(const SGGenInstr& genInstr) {
  checkGridOfInstr<AssignableSG, SparseGrid>(genInstr);
  if (genInstr.getNodeFamilyForDim(0) != NodeFamily(sgpp::combigrid::FirstTypeChebyshevNodes())) {
    checkGridOfInstr<AssignableDSG, DeltasSparseGrid>(genInstr);
  }
}

const std::vector<NodeFamily>& allFamilies() {
  static const std::vector<NodeFamily> families{sgpp::combigrid::EquidistantNodes(),
                                                sgpp::combigrid::ClenshawCurtisNodes(),
                                                sgpp::combigrid::FirstTypeChebyshevNodes()};
  return families;
}

/// Every level has a single inner node: all tensor grids of a grid have the same size.
GPCntType oneNodePerLvl(LvlType) { return 1; }

/// Inserts up to @p n random new multi-indices with levels up to @p maxLvl into @p closure
/// (forward neighbours of random members whose backward neighbours are all present).
void insertRandomForwardNeighbours(sgpp::combigrid::CTCoeffMIClosure& closure, const size_t n,
                                   const LvlType maxLvl, std::mt19937& rng) {
  std::vector<LvlType> mi(closure.nDim());
  for (size_t added = 0, draw = 0; added < n && draw < 100 * n; draw++) {
    const size_t idx = std::uniform_int_distribution<size_t>(0, closure.size() - 1)(rng);
    const size_t dim = std::uniform_int_distribution<size_t>(0, closure.nDim() - 1)(rng);
    if (closure.forwardNeighbour(idx, dim) != sgpp::combigrid::CTCoeffMIClosure::NOT_FOUND)
      continue;
    const sgpp::combigrid::LvlMIView row = closure.getMI(idx);
    std::copy(row.begin(), row.end(), mi.begin());
    if (++mi[dim] > maxLvl) continue;
    bool admissible = true;
    for (size_t k = 0; k < mi.size() && admissible; k++) {
      if (mi[k] == 0) continue;
      mi[k]--;
      admissible = closure.find(mi) != sgpp::combigrid::CTCoeffMIClosure::NOT_FOUND;
      mi[k]++;
    }
    if (!admissible) continue;
    closure.insert(mi);
    added++;
  }
}

/**
 * The closure of a grid of @p genInstr grown by insertions (as a refinement step grows it) and
 * assigned back gives the grid of the grown set (the canonical order of a full sort): steps of 0,
 * 1, a few and many multi-indices.
 */
template <typename Assignable, typename Grid>
void checkGrownClosures(const SGGenInstr& genInstr, const Settings& settings, std::mt19937& rng) {
  Assignable grid(genInstr);
  for (const size_t step : {1, 5, 0, 60, 1, 400}) {
    sgpp::combigrid::CTCoeffMIClosure closure = grid.getCTCoeffMIClosure();
    insertRandomForwardNeighbours(closure, step, /*maxLvl=*/5, rng);  // bounds the node lines
    const LvlMIVec mis(closure.getMIs());
    grid.assignClosure(std::move(closure));
    MIVecSGGenInstr freshInstr(mis);
    configure(freshInstr, settings);
    checkSameGrid<Grid>(grid, Grid(freshInstr), /*withResults=*/grid.nTG() <= 300);
    checkContract(grid);
  }
}

}  // namespace

BOOST_AUTO_TEST_SUITE(SparseGridBase_tensor_grid_order)

BOOST_AUTO_TEST_CASE(Complete_Grids_Follow_The_Contract) {
  for (const NodeFamily& family : allFamilies()) {
    for (LvlType offset = 0; offset <= 2; offset++) {
      for (const bool unitDomain : {true, false}) {
        for (const auto& [nDim, maxLvl] :
             std::vector<std::pair<size_t, LvlType>>{{1, 6}, {2, 7}, {3, 5}, {5, 4}, {8, 3}}) {
          BOOST_TEST_CONTEXT("family " << typeid(*family).name() << ", offset " << offset
                                       << ", unit domain " << unitDomain << ", d " << nDim << ", L "
                                       << maxLvl) {
            checkBothGridTypes(completeInstr(maxLvl, nDim, {family, offset, unitDomain}));
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Multi_Index_Vector_Grids_Follow_The_Contract) {
  const LvlMIVec mis{{4, 0, 1}, {0, 5, 0}, {2, 2, 2}, {1, 0, 6}, {3, 3, 0}};
  for (const NodeFamily& family : allFamilies()) {
    for (LvlType offset = 0; offset <= 2; offset++) {
      BOOST_TEST_CONTEXT("family " << typeid(*family).name() << ", offset " << offset) {
        MIVecSGGenInstr genInstr(mis);
        configure(genInstr, {family, offset, false});
        checkBothGridTypes(genInstr);
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Large_Grids_Have_Head_And_Tail) {
  // Many tensor grids: the floor splits them into an exactly sorted head and a sum-lex tail (d10
  // L7: 19448 delta tensor grids, above the threshold of the parallel order check)
  const Settings settings{sgpp::combigrid::EquidistantNodes(), 1, true};
  for (const auto& [nDim, maxLvl] :
       std::vector<std::pair<size_t, LvlType>>{{10, 5}, {6, 8}, {10, 7}}) {
    BOOST_TEST_CONTEXT("d " << nDim << ", L " << maxLvl) {
      const CompleteSGGenInstr genInstr = completeInstr(maxLvl, nDim, settings);
      const DeltasSparseGrid dsg(genInstr);
      const size_t head = headSize(dsg);
      BOOST_CHECK_GT(head, 1u);
      BOOST_CHECK_LT(head, dsg.nTG());
      checkGridOfInstr<AssignableDSG, DeltasSparseGrid>(genInstr);
      checkGridOfInstr<AssignableSG, SparseGrid>(genInstr);
    }
  }
}

BOOST_AUTO_TEST_CASE(Complete_And_Multi_Index_Vector_Grids_Of_The_Same_Set_Are_Equal) {
  const Settings settings{sgpp::combigrid::ClenshawCurtisNodes(), 1, false};
  const CompleteSGGenInstr complete = completeInstr(4, 4, settings);
  const LvlMIVec maxima = generatedMIs(complete, /*nonZeroOnly=*/true).first;
  MIVecSGGenInstr mivec(maxima);
  configure(mivec, settings);
  checkSameGrid<SparseGrid>(SparseGrid(mivec), SparseGrid(complete), true);
  checkSameGrid<DeltasSparseGrid>(DeltasSparseGrid(mivec), DeltasSparseGrid(complete), true);
}

BOOST_AUTO_TEST_CASE(Single_Tensor_Grid) {
  for (const size_t nDim : {1, 3}) {
    BOOST_TEST_CONTEXT("d " << nDim) {
      checkBothGridTypes(completeInstr(0, nDim, {sgpp::combigrid::ClenshawCurtisNodes(), 0, true}));
    }
  }
}

BOOST_AUTO_TEST_CASE(One_Dimension_Largest_First) {
  // d = 1 (equidistant, boundary level offset 0): the delta tensor grids of the levels 0, ..., 5
  // have 3, 2, 4, 8, 16, 32 points, all above the floor: by decreasing number of points
  const Settings settings{sgpp::combigrid::EquidistantNodes(), 0, true};
  const SparseGrid sg(completeInstr(5, 1, settings));
  BOOST_REQUIRE_EQUAL(sg.nTG(), 1u);  // The reduced set of a 1D complete grid: level 5 only
  const DeltasSparseGrid dsg(completeInstr(5, 1, settings));
  const std::vector<size_t> expectedLvls{5, 4, 3, 2, 0, 1};
  BOOST_REQUIRE_EQUAL(dsg.nTG(), expectedLvls.size());
  for (size_t tg = 0; tg < dsg.nTG(); tg++) {
    BOOST_CHECK_EQUAL(static_cast<size_t>(dsg.getTensorGridMIs()(tg, 0)), expectedLvls[tg]);
  }
  checkGridOfInstr<AssignableDSG, DeltasSparseGrid>(completeInstr(5, 1, settings));
}

BOOST_AUTO_TEST_CASE(Equal_Sizes_In_Sum_Lex_Order) {
  // One inner node per level and the boundary on every level: every tensor grid has 3^d points
  CompleteSGGenInstr genInstr(3, 3);
  configure(genInstr, {sgpp::combigrid::EquidistantNodes(), 0, true});
  genInstr.setGrowthFunction(sgpp::combigrid::LinearGrowth(1, 0));
  const SparseGrid grid(genInstr);
  const std::vector<size_t> nGP = pointCounts(grid);
  BOOST_REQUIRE(std::ranges::all_of(nGP, [&](size_t n) { return n == 27; }));
  checkGridOfInstr<AssignableSG, SparseGrid>(genInstr);
  // Ties in sum-lex order: (0,0,1) first (|l| = 1), ..., (3,0,0) last (|l| = 3)
  const sgpp::combigrid::LvlMIVecView levels = grid.getTensorGridMIs();
  const size_t last = grid.nTG() - 1;
  BOOST_CHECK(levels(0, 0) == 0 && levels(0, 1) == 0 && levels(0, 2) == 1);
  BOOST_CHECK(levels(last, 0) == 3 && levels(last, 1) == 0 && levels(last, 2) == 0);
}

BOOST_AUTO_TEST_CASE(Grown_Closures_Equal_Fresh_Grids) {
  std::mt19937 rng(static_cast<unsigned>(std::time(nullptr)));
  for (const Settings& settings : {Settings{sgpp::combigrid::EquidistantNodes(), 1, true},
                                   Settings{sgpp::combigrid::ClenshawCurtisNodes(), 0, false}}) {
    for (const auto& [nDim, maxLvl] :
         std::vector<std::pair<size_t, LvlType>>{{1, 3}, {4, 3}, {9, 2}}) {
      BOOST_TEST_CONTEXT("family " << typeid(*settings.nodeFamily).name() << ", d " << nDim) {
        const CompleteSGGenInstr genInstr = completeInstr(maxLvl, nDim, settings);
        checkGrownClosures<AssignableSG, SparseGrid>(genInstr, settings, rng);
        checkGrownClosures<AssignableDSG, DeltasSparseGrid>(genInstr, settings, rng);
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()
