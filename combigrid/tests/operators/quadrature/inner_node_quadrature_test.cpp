// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file inner_node_quadrature_test.cpp
 * @brief Boost.Test cases for the sparse-grid quadrature with equidistant and Clenshaw-Curtis
 * nodes at boundary level offsets >= 2 (levels with inner nodes only): exactness of the
 * combination technique on the spaces of its 1D rules (Fejér's second rule / Clenshaw-Curtis:
 * polynomials; composite Simpson with and without boundary nodes: cubics and the piecewise
 * quadratics of the panels), for SparseGrid (quadrature, textbookQuadrature, vector-valued) and
 * DeltasSparseGrid, and agreement of the operators.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/growth_functions/doubling_growth.hpp>
#include <sgpp/combigrid/functions/growth_functions/growth_function.hpp>
#include <sgpp/combigrid/functions/growth_functions/linear_growth.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/operators/textbook/textbook_quadrature.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <string>
#include <vector>

using sgpp::base::DataVector;
using sgpp::combigrid::CompleteSGGenInstr;
using sgpp::combigrid::DeltasSparseGrid;
using sgpp::combigrid::GrowthFunction;
using sgpp::combigrid::HyperCubeArea;
using sgpp::combigrid::LvlMI;
using sgpp::combigrid::LvlMIVec;
using sgpp::combigrid::LvlType;
using sgpp::combigrid::MIVecSGGenInstr;
using sgpp::combigrid::SGGenInstr;
using sgpp::combigrid::SourceFunc;
using sgpp::combigrid::SparseGrid;
using sgpp::combigrid::VectorSourceFunc;

namespace {

/// Dimension i: [-0.5 + 0.1 i, 1.0 + 0.2 i].
HyperCubeArea shiftedDomain(const size_t nDim) {
  HyperCubeArea domain(nDim);
  for (size_t i = 0; i < nDim; i++) {
    domain[i] = {-0.5 + 0.1 * static_cast<double>(i), 1.0 + 0.2 * static_cast<double>(i)};
  }
  return domain;
}

/// One 1D factor of the test functions on [0, 1]: a function of the space on which the 1D rule of
/// a level is exact (nested over the levels), and its mean.
struct Factor {
  bool cc;        ///< Chebyshev polynomial part (Clenshaw-Curtis) or Simpson's space (equi).
  size_t degree;  ///< cc: polynomial degree; equi: 0 (constant) or 3 (cubic).
  bool kink;      ///< equi: plus 2 (u - 1/2)_+^2 (a panel boundary of the level).
  double operator()(double u) const;
  double mean() const;
};

double Factor::operator()(const double u) const {
  if (cc) {  // T_k(t) + T_{k/2}(t) / 2 + 1/4, t = 2u - 1
    const double theta = std::acos(std::clamp(2.0 * u - 1.0, -1.0, 1.0));
    return std::cos(static_cast<double>(degree) * theta) +
           0.5 * std::cos(static_cast<double>(degree / 2) * theta) + 0.25;
  }
  const double cubic = (degree == 0) ? 0.7 : ((u - 0.4) * u + 0.3) * u + 0.2;
  return cubic + (kink && u > 0.5 ? 2.0 * (u - 0.5) * (u - 0.5) : 0.0);
}

double Factor::mean() const {
  if (cc) {
    const auto meanOfT = [](const size_t j) {
      const double jDouble = static_cast<double>(j);
      return (j % 2 == 1) ? 0.0 : 1.0 / (1.0 - jDouble * jDouble);
    };
    return meanOfT(degree) + 0.5 * meanOfT(degree / 2) + 0.25;
  }
  const double cubic = (degree == 0) ? 0.7 : 0.25 - 0.4 / 3.0 + 0.15 + 0.2;
  return cubic + (kink ? 2.0 / 24.0 : 0.0);
}

/**
 * The factor of level @p lvl: Clenshaw-Curtis with n inner nodes is exact for degree n + 1 with
 * the boundary nodes (n + 2 nodes) and n - 1 without them (Fejér's second rule). Equidistant
 * (doubling): constants for a single inner node; else cubics, plus the panel boundary 1/2 from
 * level 1 with the boundary nodes and from level 2 without them (panels [2ih, 2(i+1)h]; without
 * boundary nodes 1/2 must lie outside the end panels [0, 2h], [1 - 2h, 1]).
 */
Factor factorOfLevel(const bool cc, const GrowthFunction& growth, const LvlType lvl,
                     const LvlType boundary) {
  const size_t nInner = growth->nInnerNodes(lvl);
  const bool withBoundary = lvl >= boundary;
  if (cc) return {true, withBoundary ? nInner + 1 : nInner - 1, false};
  if (!withBoundary && nInner == 1) return {false, 0, false};
  return {false, 3, withBoundary ? lvl >= 1 : lvl >= 2};
}

void configure(SGGenInstr& genInstr, const bool cc, const GrowthFunction& growth,
               const LvlType boundary, const HyperCubeArea& domain) {
  genInstr.setNodeFamily(cc ? sgpp::combigrid::NodeFamily(sgpp::combigrid::ClenshawCurtisNodes())
                            : sgpp::combigrid::EquidistantNodes());
  genInstr.setGrowthFunction(growth);
  genInstr.setBoundaryLevelOffset(boundary);
  genInstr.setDomain(domain);
}

/// Checks the SG (scalar, vector-valued, textbook) and, for nested nodes, the DSG quadrature of
/// the product of the factors of the levels @p ell (a member of @p genInstr's set) against its
/// exact integral.
void checkExact(SGGenInstr& genInstr, const bool cc, const GrowthFunction& growth, const LvlMI& ell,
                const LvlType boundary, const bool shifted) {
  const size_t nDim = ell.size();
  const HyperCubeArea domain = shifted ? shiftedDomain(nDim) : HyperCubeArea(nDim, {0.0, 1.0});
  configure(genInstr, cc, growth, boundary, domain);

  std::vector<Factor> factors;
  double exact = 1.0;
  for (size_t j = 0; j < nDim; j++) {
    factors.push_back(factorOfLevel(cc, growth, ell[j], boundary));
    exact *= (domain[j].second - domain[j].first) * factors[j].mean();
  }
  const auto f = [&](const DataVector& x) {
    double value = 1.0;
    for (size_t j = 0; j < nDim; j++) {
      value *= factors[j]((x[j] - domain[j].first) / (domain[j].second - domain[j].first));
    }
    return value;
  };
  const SourceFunc sourceFunc(f);
  const VectorSourceFunc vectorFunc(
      [&](const DataVector& x, std::span<double> out) {
        out[0] = f(x);
        out[1] = -3.0 * f(x);
      },
      2);

  const double tol = 1e-12 * std::max(1.0, std::abs(exact));
  const SparseGrid sg(genInstr);
  BOOST_CHECK_SMALL(sgpp::combigrid::quadrature(sourceFunc, sg) - exact, tol);
  BOOST_CHECK_SMALL(sgpp::combigrid::textbookQuadrature(sourceFunc, sg) - exact, tol);
  const DataVector vectorResult = sgpp::combigrid::quadrature(vectorFunc, sg);
  BOOST_CHECK_SMALL(vectorResult[0] - exact, tol);
  BOOST_CHECK_SMALL(vectorResult[1] + 3.0 * exact, 3.0 * tol);
  if (growth == sgpp::combigrid::DoublingGrowth()) {  // Nested: deltas sparse grid
    const DeltasSparseGrid dsg(genInstr);
    BOOST_CHECK_SMALL(sgpp::combigrid::quadrature(sourceFunc, dsg) - exact, tol);
    const DataVector dsgVector = sgpp::combigrid::quadrature(vectorFunc, dsg);
    BOOST_CHECK_SMALL(dsgVector[1] + 3.0 * exact, 3.0 * tol);
  }
}

/// Runs checkExact for every tensor grid of the largest level sum of complete grids (all mass in
/// one dimension, or split between two) up to the given maximum level per dimension count.
void checkCompleteGrids(const bool cc, const GrowthFunction& growth,
                        const std::vector<LvlType>& maxLevel) {
  for (size_t nDim = 1; nDim <= maxLevel.size(); nDim++) {
    for (LvlType level = 0; level <= maxLevel[nDim - 1]; level++) {
      for (const LvlType boundary : {0u, 1u, 2u, 3u}) {
        for (const bool shifted : {false, true}) {
          for (size_t heavyDim = 0; heavyDim < nDim; heavyDim++) {
            BOOST_TEST_CONTEXT((cc ? "cc" : "equi")
                               << " d" << nDim << " level " << level << " b" << boundary
                               << (shifted ? " shifted" : "") << " heavy dim " << heavyDim) {
              LvlMI ell(nDim, 0);
              ell[heavyDim] = level;
              CompleteSGGenInstr genInstr(level, nDim);
              checkExact(genInstr, cc, growth, ell, boundary, shifted);
              if (nDim >= 2 && level >= 1) {
                LvlMI split(nDim, 0);
                split[heavyDim] = level - level / 2;
                split[(heavyDim + 1) % nDim] = level / 2;
                CompleteSGGenInstr splitInstr(level, nDim);
                checkExact(splitInstr, cc, growth, split, boundary, shifted);
              }
            }
          }
        }
      }
    }
  }
}

}  // namespace

BOOST_AUTO_TEST_SUITE(inner_node_quadrature)

BOOST_AUTO_TEST_CASE(complete_grids_are_exact_on_the_spaces_of_their_rules) {
  // d 1-4, boundary level offsets 0-3 (2 / 3: levels with inner nodes only), unit and shifted
  // domains, SG (scalar, vector, textbook) and DSG
  for (const bool cc : {true, false}) {
    checkCompleteGrids(cc, sgpp::combigrid::DoublingGrowth(), {6, 5, 4, 3});
  }
  // Linear growth (Clenshaw-Curtis: the degrees grow with the level; SG only, not nested)
  checkCompleteGrids(true, sgpp::combigrid::LinearGrowth(), {8, 6, 4});
}

BOOST_AUTO_TEST_CASE(anisotropic_grids_are_exact_on_the_spaces_of_their_rules) {
  LvlMIVec miVec(std::vector<LvlMI>{{4, 0, 1}, {1, 3, 0}, {0, 1, 3}});
  for (const bool cc : {true, false}) {
    for (const LvlType boundary : {2u, 3u, 4u}) {
      for (const LvlMI& ell : {LvlMI{4, 0, 1}, LvlMI{1, 3, 0}, LvlMI{0, 1, 3}, LvlMI{1, 1, 0}}) {
        BOOST_TEST_CONTEXT((cc ? "cc" : "equi") << " b" << boundary) {
          MIVecSGGenInstr genInstr(miVec);
          checkExact(genInstr, cc, sgpp::combigrid::DoublingGrowth(), ell, boundary, true);
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(operators_agree_at_offsets_2_and_3) {
  // A generic smooth function: SG quadrature == textbook quadrature == DSG quadrature
  const SourceFunc f([](const DataVector& x) {
    double value = 1.0;
    for (size_t j = 0; j < x.size(); j++) value *= std::exp(0.3 * x[j] + 0.1) + std::sin(x[j]);
    return value;
  });
  for (const bool cc : {true, false}) {
    for (const LvlType boundary : {2u, 3u}) {
      for (size_t nDim = 1; nDim <= 5; nDim++) {
        BOOST_TEST_CONTEXT((cc ? "cc" : "equi") << " b" << boundary << " d" << nDim) {
          CompleteSGGenInstr genInstr(static_cast<LvlType>(7 - nDim), nDim);
          configure(genInstr, cc, sgpp::combigrid::DoublingGrowth(), boundary, shiftedDomain(nDim));
          const SparseGrid sg(genInstr);
          const DeltasSparseGrid dsg(genInstr);
          const double result = sgpp::combigrid::quadrature(f, sg);
          const double tol = 1e-12 * (1.0 + std::abs(result));
          BOOST_CHECK_SMALL(sgpp::combigrid::textbookQuadrature(f, sg) - result, tol);
          BOOST_CHECK_SMALL(sgpp::combigrid::quadrature(f, dsg) - result, tol);
        }
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()
