// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sparse_grid_closure_storage_test.cpp
 * @brief Boost.Test cases for the storage of the grids as a downwards closure with coefficients:
 * both grid types store the whole closure of the generation instruction (complete and
 * multi-index-vector instructions, d = 1 ... 6, boundary offsets 0 / 1) with the non-zero
 * coefficients first; the default selection (@c SparseGrid: the non-zero coefficients, as the
 * reduced instruction output; @c DeltasSparseGrid: all) and the explicit selections agree across
 * all accessors (counts, ranges, multi-indices, coefficients, access by index and by
 * multi-index, also concurrent first lookups); the generation through the closure's strategy
 * equals @c computeCTCoeffs; meta values cover the default selection.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <set>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/grids/tensor_grid_selection.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/combitech_coefficients/combitech_coefficients.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

using sgpp::combigrid::CompleteSGGenInstr;
using sgpp::combigrid::CTCoeffMIClosure;
using sgpp::combigrid::CTCoeffType;
using sgpp::combigrid::DeltasSparseGrid;
using sgpp::combigrid::LvlMIVec;
using sgpp::combigrid::LvlMIVecView;
using sgpp::combigrid::LvlType;
using sgpp::combigrid::MIVecSGGenInstr;
using sgpp::combigrid::SGGenInstr;
using sgpp::combigrid::SparseGrid;
using sgpp::combigrid::SparseGridBase;
using sgpp::combigrid::TGSelection;

namespace {

using MI = std::vector<LvlType>;
using Pairs = std::set<std::pair<MI, CTCoeffType>>;

/// The (multi-index, coefficient) pairs of @p mis / @p coeffs.
Pairs pairsOf(const LvlMIVecView mis, const std::span<const CTCoeffType> coeffs) {
  Pairs pairs;
  for (size_t i = 0; i < mis.size(); i++)
    pairs.emplace(MI(mis[i].begin(), mis[i].end()), coeffs[i]);
  return pairs;
}

Pairs pairsOf(const std::pair<LvlMIVec, std::vector<CTCoeffType>>& mis) {
  return pairsOf(mis.first.getView(), mis.second);
}

/// Anisotropic multi-indices (|l|_1 <= maxSum, a few per dimension pattern).
LvlMIVec anisotropic(const size_t nDim) {
  LvlMIVec mis(nDim, 0);
  for (size_t k = 0; k < nDim; k++) {
    MI mi(nDim, 0);
    mi[k] = static_cast<LvlType>(6 - k);
    mis.push_back(sgpp::combigrid::LvlMIView(mi.data(), nDim));
    if (k + 1 < nDim) {
      mi[k + 1] = 2;
      mis.push_back(sgpp::combigrid::LvlMIView(mi.data(), nDim));
    }
  }
  return mis;
}

void configure(SGGenInstr& genInstr, const LvlType offset) {
  genInstr.setNodeFamily(sgpp::combigrid::getClenshawCurtisNodes());
  genInstr.setLvl2GPCntFunc(sgpp::combigrid::doublingLvl2GPCntFunction);
  genInstr.setBoundaryLevelOffset(offset);
}

/// Checks the storage and all selections of @p grid against the instruction's output.
void checkGrid(const SparseGridBase& grid, const SGGenInstr& genInstr) {
  const auto full = genInstr.genFullMIVecWithCoeffs();
  const auto reduced = genInstr.genReducedMIVecWithCoeffs();
  const size_t nAll = full.first.size(), nNonZero = reduced.first.size();
  BOOST_REQUIRE_EQUAL(grid.nTG(TGSelection::All), nAll);
  BOOST_REQUIRE_EQUAL(grid.nTG(TGSelection::NonZeroCoeff), nNonZero);
  BOOST_CHECK_EQUAL(grid.nTG(), grid.nTG(grid.getDefaultTGSelection()));
  BOOST_CHECK(pairsOf(grid.getTensorGridMIs(TGSelection::All),
                      grid.getCoefficients(TGSelection::All)) == pairsOf(full));
  BOOST_CHECK(pairsOf(grid.getTensorGridMIs(TGSelection::NonZeroCoeff),
                      grid.getCoefficients(TGSelection::NonZeroCoeff)) == pairsOf(reduced));
  BOOST_CHECK(grid.getCTCoeffMIClosure().levels().getView() ==
              grid.getTensorGridMIs(TGSelection::All));

  for (const TGSelection selection : {TGSelection::NonZeroCoeff, TGSelection::All}) {
    const size_t n = grid.nTG(selection);
    BOOST_CHECK_EQUAL(grid.domainTensorGrids(selection).size(), n);
    BOOST_CHECK_EQUAL(grid.unitTensorGrids(selection).size(), n);
    BOOST_CHECK_EQUAL(grid.getTensorGridMIs(selection).size(), n);
    BOOST_CHECK_EQUAL(grid.getCoefficients(selection).size(), n);
  }
  const LvlMIVecView all = grid.getTensorGridMIs(TGSelection::All);
  for (size_t i = 0; i < nAll; i++) {
    const auto tg = grid.getDomainTensorGrid(i);
    BOOST_CHECK(tg.mi == all[i]);
    BOOST_CHECK_EQUAL(tg.coefficient, grid.getCoefficients(TGSelection::All)[i]);
    BOOST_CHECK_EQUAL(tg.coefficient != 0, i < nNonZero);  // non-zero first
    BOOST_CHECK(grid.getUnitTensorGrid(i).mi == all[i]);
    // By multi-index: found in every selection that contains it
    const auto inAll = grid.getUnitTensorGrid(all[i], TGSelection::All);
    BOOST_CHECK(inAll - grid.unitTensorGrids(TGSelection::All).begin() == std::ptrdiff_t(i));
    const auto inNonZero = grid.getDomainTensorGrid(all[i], TGSelection::NonZeroCoeff);
    const auto nonZeroRange = grid.domainTensorGrids(TGSelection::NonZeroCoeff);
    if (i < nNonZero) {
      BOOST_CHECK(inNonZero - nonZeroRange.begin() == std::ptrdiff_t(i));
    } else {
      BOOST_CHECK(inNonZero == nonZeroRange.end());
    }
  }
  // Absent multi-indices and other dimensionalities
  MI absent(grid.nDim(), 0);
  absent[0] = grid.maxLvl(0) + 1;
  BOOST_CHECK(grid.getDomainTensorGrid(sgpp::combigrid::LvlMIView(absent.data(), absent.size()),
                                       TGSelection::All) ==
              grid.domainTensorGrids(TGSelection::All).end());
  const MI tooLong(grid.nDim() + 1, 0);
  BOOST_CHECK(grid.getUnitTensorGrid(sgpp::combigrid::LvlMIView(tooLong.data(), tooLong.size())) ==
              grid.unitTensorGrids().end());
}

/// Meta values: over the default selection.
void checkMetaValues(const SparseGridBase& grid) {
  size_t maxGP = 0;
  for (const auto& tg : grid.unitTensorGrids()) maxGP = std::max(maxGP, tg.tensorGrid.nGP());
  BOOST_CHECK_EQUAL(grid.getMaxTGGPCnt(), maxGP);
}

}  // namespace

BOOST_AUTO_TEST_SUITE(sparse_grid_closure_storage)

BOOST_AUTO_TEST_CASE(grids_store_the_whole_closure) {
  for (const LvlType offset : {0, 1}) {
    for (const auto& [nDim, maxLvl] :
         std::vector<std::pair<size_t, LvlType>>{{1, 0}, {1, 5}, {2, 6}, {3, 4}, {6, 3}}) {
      BOOST_TEST_CONTEXT("complete d " << nDim << " L " << maxLvl << " b" << offset) {
        CompleteSGGenInstr genInstr(maxLvl, nDim);
        configure(genInstr, offset);
        const SparseGrid sg(genInstr);
        const DeltasSparseGrid dsg(genInstr);
        BOOST_CHECK(sg.getDefaultTGSelection() == TGSelection::NonZeroCoeff);
        BOOST_CHECK(dsg.getDefaultTGSelection() == TGSelection::All);
        checkGrid(sg, genInstr);
        checkGrid(dsg, genInstr);
        checkMetaValues(sg);
        checkMetaValues(dsg);
      }
    }
    for (const size_t nDim : {2, 4}) {
      BOOST_TEST_CONTEXT("mivec d " << nDim << " b" << offset) {
        const LvlMIVec mis = anisotropic(nDim);
        MIVecSGGenInstr genInstr(mis);
        configure(genInstr, offset);
        const SparseGrid sg(genInstr);
        const DeltasSparseGrid dsg(genInstr);
        checkGrid(sg, genInstr);
        checkGrid(dsg, genInstr);
        checkMetaValues(sg);
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(generation_through_the_strategy_equals_computeCTCoeffs) {
  for (const size_t nDim : {1, 3, 5}) {
    const LvlMIVec mis = anisotropic(nDim);
    const MIVecSGGenInstr genInstr(mis);
    const CTCoeffMIClosure closure = genInstr.genCTCoeffMIClosure();
    const LvlMIVec expectedMIs = mis.downwardsClosure();
    BOOST_CHECK(closure.levels() == expectedMIs);  // the generator's order
    const std::vector<CTCoeffType> expected = sgpp::combigrid::tools::computeCTCoeffs(expectedMIs);
    BOOST_CHECK(std::ranges::equal(closure.coefficients(), expected));
    // The instruction's own outputs (on top of the closure)
    BOOST_CHECK(genInstr.genFullMIVecWithCoeffs().second == expected);
    std::vector<CTCoeffType> nonZero;
    std::ranges::copy_if(expected, std::back_inserter(nonZero),
                         [](CTCoeffType c) { return c != 0; });
    BOOST_CHECK(genInstr.genReducedMIVecWithCoeffs().second == nonZero);
  }
  // Complete instructions: the closed forms
  CompleteSGGenInstr complete(5, 3);
  const CTCoeffMIClosure closure = complete.genCTCoeffMIClosure();
  BOOST_CHECK(std::ranges::equal(closure.coefficients(),
                                 sgpp::combigrid::tools::computeCTCoeffs(complete.genFullMIVec())));
}

BOOST_AUTO_TEST_CASE(concurrent_first_lookups_by_multi_index) {
  CompleteSGGenInstr genInstr(6, 4);
  configure(genInstr, 1);
  const SparseGrid grid(genInstr);
  const LvlMIVecView all = grid.getTensorGridMIs(TGSelection::All);
  std::vector<std::ptrdiff_t> found(all.size(), -1);
#pragma omp parallel for schedule(dynamic, 1) num_threads(16)
  for (size_t i = 0; i < all.size(); i++) {
    found[i] = grid.getDomainTensorGrid(all[i], TGSelection::All) -
               grid.domainTensorGrids(TGSelection::All).begin();
  }
  for (size_t i = 0; i < all.size(); i++) BOOST_CHECK_EQUAL(found[i], std::ptrdiff_t(i));
}

BOOST_AUTO_TEST_SUITE_END()
