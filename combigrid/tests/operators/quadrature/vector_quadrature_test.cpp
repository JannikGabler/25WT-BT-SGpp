// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file vector_quadrature_test.cpp
 * @brief Boost.Test cases for the sparse-grid and deltas-sparse-grid quadrature of vector-valued
 * source functions (@c VectorSourceFunc): output k equals the scalar quadrature of output k up to
 * round-off.
 *
 * The vector and the scalar kernels perform the same operations per output, but the compiler may
 * contract them differently to FMAs (memory vs. register accumulators), and the thread results
 * are combined in a different order. The test integrands are positive and all quadrature weights
 * of a tensor grid are positive, so the sums of a tensor grid do not cancel and round-off is
 * relative to them. The global weights of the deltas sparse grid have both signs (they contain
 * the combination coefficients): there, round-off is relative to the sum of the absolute terms.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/old/interface.hpp>
#include <boost/test/unit_test.hpp>
#include <boost/test/unit_test_suite.hpp>

#include <algorithm>
#include <cmath>
#include <limits>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/growth_functions/doubling_growth.hpp>
#include <sgpp/combigrid/functions/growth_functions/growth_function.hpp>
#include <sgpp/combigrid/functions/growth_functions/linear_growth.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/tensor_grid.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/ct_coefficient_trie/ct_coefficient_trie.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/generic_dsg_operator_context.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/quadrature_context.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/delta_weighted_sum_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/quadrature_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/flat_nested_vector/flat_nested_vector.hpp>
#include <sgpp/combigrid/miscellaneous/tensor_grid/tensor_grid_combination_technique_data.hpp>
#include <sgpp/combigrid/miscellaneous/tensor_grid/tensor_grid_combination_technique_data_view.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/deltas_sparse_grid_quadrature_tools.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_tools.hpp>
#include <sgpp/combigrid/tools/operators/weighted_sum/deltas_sparse_grid_weighted_sum_tools.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>

using namespace sgpp::combigrid;
using DataVector = sgpp::base::DataVector;

namespace {

/// Allowed distance between vector and scalar results, in units of eps times the scale.
constexpr double ULP_TOL = 16.0;
constexpr double EPS = std::numeric_limits<double>::epsilon();

/// Output k: exp(-|x - c_k|^2) * (1 + 0.5 k x_0) + 1 + k with c_k = 0.2 + 0.15 k (positive on
/// the test domains, not separable).
double component(const DataVector& x, const size_t k) {
  const double center = 0.2 + 0.15 * static_cast<double>(k);
  double sqDist = 0.0;
  for (const double v : x) sqDist += (v - center) * (v - center);
  const double kd = static_cast<double>(k);
  return std::exp(-sqDist) * (1.0 + 0.5 * kd * x[0]) + 1.0 + kd;
}

void components(const DataVector& x, std::span<double> out) {
  for (size_t k = 0; k < out.size(); k++) out[k] = component(x, k);
}

/// Dimension i: [-0.5 + 0.1 i, 1.0 + 0.2 i].
HyperCubeArea shiftedDomain(const size_t nDim) {
  HyperCubeArea domain(nDim);
  for (size_t i = 0; i < nDim; i++) {
    domain[i] = {-0.5 + 0.1 * static_cast<double>(i), 1.0 + 0.2 * static_cast<double>(i)};
  }
  return domain;
}

/// Anisotropic MIs (closure computed by MIVecSGGenInstr): 3 e_0, (1, ..., 1), 2 e_{d-1}.
LvlMIVec anisotropicMIs(const size_t nDim) {
  LvlMI first(nDim, 0), ones(nDim, 1), last(nDim, 0);
  first[0] = 3;
  last[nDim - 1] = 2;
  return LvlMIVec(std::vector<LvlMI>{first, ones, last});
}

void configure(SGGenInstr& genInstr, const std::string& nodes, const GrowthFunction& growthFunction,
               const LvlType boundary, const bool unitDomain) {
  const size_t nDim = genInstr.nDim();
  for (size_t dim = 0; dim < nDim; dim++) {
    const bool equi = nodes == "equidistant" || (nodes == "mixed" && dim % 2 == 0);
    genInstr.setNodeFamilyForDim(equi ? NodeFamily(EquidistantNodes()) : ClenshawCurtisNodes(),
                                 dim);
  }
  genInstr.setGrowthFunction(growthFunction);
  genInstr.setBoundaryLevelOffset(boundary);
  genInstr.setDomain(unitDomain ? HyperCubeArea(nDim, {0.0, 1.0}) : shiftedDomain(nDim));
}

/**
 * Compares the vector processTensorGrid with the scalar one of every output, tensor grid by
 * tensor grid (same points in the same order, results within round-off), and returns the scale
 * of the combined results: per output, volume * sum of |coefficient| * estimate of the tensor
 * grid.
 */
std::vector<double> checkTensorGrids(const SparseGrid& sg, const size_t nOutputs) {
  const misc::NodeWeightTable weightTable(sg, &tools::quadrature::genWeightsOfFamily);
  const misc::QuadratureContext context{.sparseGrid = sg, .weightTable = weightTable};
  misc::QuadratureScratch scalarScratch(sg.nDim());
  misc::QuadratureScratch vectorScratch(sg.nDim(), nOutputs);

  std::vector<DataVector> vectorPoints, scalarPoints;
  const VectorSourceFunc vectorFunc(
      [&vectorPoints, nOutputs](const DataVector& x, std::span<double> out) {
        BOOST_REQUIRE_EQUAL(out.size(), nOutputs);
        vectorPoints.push_back(x);
        components(x, out);
      },
      nOutputs);

  std::vector<double> scales(nOutputs, 0.0);

  for (const auto& tgData : sg.domainTensorGrids()) {
    std::vector<double> out(nOutputs, std::numeric_limits<double>::quiet_NaN());
    vectorPoints.clear();
    tools::quadrature::processTensorGrid(context, vectorFunc, tgData.tensorGrid, vectorScratch,
                                         out);
    BOOST_CHECK_EQUAL(vectorPoints.size(), tgData.tensorGrid.nGP());

    for (size_t k = 0; k < nOutputs; k++) {
      const SourceFunc scalarFunc([&scalarPoints, k](const DataVector& x) {
        scalarPoints.push_back(x);
        return component(x, k);
      });
      scalarPoints.clear();
      const double scalar = tools::quadrature::processTensorGrid(context, scalarFunc,
                                                                 tgData.tensorGrid, scalarScratch);

      BOOST_CHECK(scalarPoints == vectorPoints);
      BOOST_CHECK_MESSAGE(
          std::abs(out[k] - scalar) <= ULP_TOL * EPS * scalar,
          "tensor grid, output " << k << ": vector " << out[k] << ", scalar " << scalar);
      scales[k] += std::abs(static_cast<double>(tgData.coefficient)) * scalar;
    }
  }

  for (double& scale : scales) scale *= sg.getCoreAttributes().getVolumeOfDomain();
  return scales;
}

/**
 * Compares both vector quadrature overloads with the scalar quadrature of every output (and the
 * kernels tensor grid by tensor grid, checkTensorGrids).
 */
void checkVectorQuadrature(const SGGenInstr& genInstr, const size_t nOutputs) {
  const SparseGrid sg(genInstr);
  const std::vector<double> scales = checkTensorGrids(sg, nOutputs);
  const VectorSourceFunc vectorFunc(components, nOutputs);

  std::vector<double> viaSpan(nOutputs, std::numeric_limits<double>::quiet_NaN());
  quadrature(vectorFunc, sg, viaSpan);
  const DataVector viaDataVector = quadrature(vectorFunc, sg);
  BOOST_REQUIRE_EQUAL(viaDataVector.size(), nOutputs);

  for (size_t k = 0; k < nOutputs; k++) {
    const double scalar =
        quadrature(SourceFunc([k](const DataVector& x) { return component(x, k); }), sg);
    const double tol = ULP_TOL * EPS * scales[k];

    BOOST_CHECK_MESSAGE(std::abs(viaSpan[k] - scalar) <= tol,
                        "output " << k << ": vector (span) " << viaSpan[k] << ", scalar " << scalar
                                  << ", difference " << viaSpan[k] - scalar);
    BOOST_CHECK_MESSAGE(
        std::abs(viaDataVector[k] - scalar) <= tol,
        "output " << k << ": vector (DataVector) " << viaDataVector[k] << ", scalar " << scalar);
  }
}

/// Node slots with empty node lists (level 1 of dimension 0 and 2, level 0 of dimension 1;
/// slots of dimension d start at FIRST_SLOT_OF_DIM[d]): the tensor grids of the levels (0, 0, 0),
/// (1, 1, 0), (0, 1, 1) have the counts (3, 0, 5), (0, 3, 5), (3, 3, 0).
const size_t FIRST_SLOT_OF_DIM[] = {0, 2, 4};
std::vector<std::span<const double>> slotsWithEmptyLists() {
  static const double nodes[] = {0.1, 0.3, 0.5, 0.7, 0.9};
  return {{nodes, 3}, {nodes, 0}, {nodes, 0}, {nodes, 3}, {nodes, 5}, {nodes, 0}};
}

}  // namespace

BOOST_AUTO_TEST_SUITE(vector_quadrature)

BOOST_AUTO_TEST_CASE(Outputs_Equal_Scalar_Quadrature) {
  // Node families with a quadrature rule (first-kind Chebyshev nodes have none), growth
  // functions, boundary level offsets 0 / 1, d = 1, ..., 4, unit and shifted domains, complete
  // (levels 0 and 3: single-point grids at b1 / level 0) and MI-vector grids, m = 1 / 3
  for (const std::string nodes : {"equidistant", "Clenshaw-Curtis", "mixed"}) {
    for (const GrowthFunction& growthFunction :
         {GrowthFunction(DoublingGrowth()), GrowthFunction(LinearGrowth())}) {
      for (const LvlType boundary : {0u, 1u}) {
        for (size_t nDim = 1; nDim <= 4; nDim++) {
          for (const bool unitDomain : {true, false}) {
            for (const size_t nOutputs : {1u, 3u}) {
              const LvlMIVec mis = anisotropicMIs(nDim);
              CompleteSGGenInstr level0(0, nDim);
              CompleteSGGenInstr level3(3, nDim);
              MIVecSGGenInstr miVec(mis);

              for (SGGenInstr* const genInstr :
                   {static_cast<SGGenInstr*>(&level0), static_cast<SGGenInstr*>(&level3),
                    static_cast<SGGenInstr*>(&miVec)}) {
                configure(*genInstr, nodes, growthFunction, boundary, unitDomain);
                BOOST_TEST_CONTEXT(
                    nodes << " nodes, "
                          << (growthFunction == GrowthFunction(DoublingGrowth()) ? "doubling"
                                                                                 : "linear")
                          << " growth, boundary level offset " << boundary << ", nDim " << nDim
                          << (unitDomain ? ", unit" : ", shifted") << " domain, "
                          << (genInstr == &miVec ? "MIVec" : "complete") << ", m = " << nOutputs) {
                  checkVectorQuadrature(*genInstr, nOutputs);
                }
              }
            }
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Zero_Point_Tensor_Grid) {
  // A tensor grid without grid points contributes 0 to every output and does not evaluate the
  // source function
  CompleteSGGenInstr genInstr(2, 3);
  const SparseGrid sg(genInstr);

  size_t nEvaluations = 0;
  const VectorSourceFunc sourceFunc(
      [&nEvaluations](const DataVector&, std::span<double> out) {
        nEvaluations++;
        for (double& value : out) value = 1.0;
      },
      3);
  const misc::NodeWeightTable weightTable(sg, &tools::quadrature::genWeightsOfFamily);
  const misc::QuadratureContext context{.sparseGrid = sg, .weightTable = weightTable};
  misc::QuadratureScratch scratch(3, 3);

  const std::vector<std::span<const double>> slots = slotsWithEmptyLists();
  for (const LvlMI& lvls : {LvlMI{0, 0, 0}, LvlMI{1, 1, 0}, LvlMI{0, 1, 1}}) {
    const TensorGridView tg(lvls, FIRST_SLOT_OF_DIM, slots.data(), nullptr);
    BOOST_REQUIRE_EQUAL(tg.nGP(), 0u);
    std::vector<double> out(3, std::numeric_limits<double>::quiet_NaN());
    tools::quadrature::processTensorGrid(context, sourceFunc, tg, scratch, out);
    for (const double value : out) BOOST_CHECK_EQUAL(value, 0.0);
  }

  BOOST_CHECK_EQUAL(nEvaluations, 0u);
}

BOOST_AUTO_TEST_CASE(Wrong_Result_Size_Is_Rejected) {
  CompleteSGGenInstr genInstr(2, 2);
  const SparseGrid sg(genInstr);
  const VectorSourceFunc sourceFunc(components, 3);

  for (const size_t size : {0u, 2u, 4u}) {
    std::vector<double> result(size);
    BOOST_CHECK_THROW(quadrature(sourceFunc, sg, result), std::invalid_argument);
  }
}

BOOST_AUTO_TEST_SUITE_END()

namespace {

/// Relative tolerance of the comparison of the deltas sparse grid quadrature with the sparse grid
/// quadrature (different algorithms: round-off of the combination), as in delta_quadrature_test.
constexpr double DSG_VS_SG_TOL = 1e-11;

/// Anisotropic MIs for high dimensions (closure computed by MIVecSGGenInstr; unlike
/// anisotropicMIs without (1, ..., 1), whose full grid has 3^d to 5^d points): 4 e_0,
/// e_0 + e_1 + e_2, e_{d-2} + 2 e_{d-1}.
LvlMIVec sparseAnisotropicMIs(const size_t nDim) {
  LvlMI first(nDim, 0), mixed(nDim, 0), last(nDim, 0);
  first[0] = 4;
  mixed[0] = mixed[1] = mixed[2] = 1;
  last[nDim - 2] = 1;
  last[nDim - 1] = 2;
  return LvlMIVec(std::vector<LvlMI>{first, mixed, last});
}

/// Data that the deltas sparse grid quadrature precomputes, assembled with the internal helpers.
struct DeltaQuadratureData {
  explicit DeltaQuadratureData(const DeltasSparseGrid& dsg)
      : weights1D(tools::dsg_quadrature::comp1DWeights(dsg)),
        coeffTrie(dsg.getTensorGridMIs(TGSelection::NonZeroCoeff),
                  dsg.getCoefficients(TGSelection::NonZeroCoeff)),
        context{.deltasSparseGrid = dsg, .weights1D = weights1D, .coeffTrie = coeffTrie} {}

  const misc::FlatNestedVec<double, 3> weights1D;
  const misc::CTCoeffTrie coeffTrie;
  const misc::GenericDSGOperatorContext context;
};

/**
 * Compares the vector processDeltaTensorGrid with the scalar one of every output, delta tensor
 * grid by delta tensor grid (same points in the same order, results within round-off of the sum
 * of |global weight * value|), and returns the scale of the combined results: per output, volume
 * * sum of |global weight * value| over all grid points.
 */
std::vector<double> checkDeltaTensorGrids(const DeltasSparseGrid& dsg, const size_t nOutputs) {
  const DeltaQuadratureData data(dsg);
  const size_t maxSum = dsg.getMaxTGSumOverGPCntsPerDim();
  misc::DeltaWeightedSumScratch scalarScratch(dsg.nDim(), maxSum);
  misc::DeltaWeightedSumScratch vectorScratch(dsg.nDim(), maxSum, nOutputs);

  std::vector<DataVector> vectorPoints, scalarPoints;
  const VectorSourceFunc vectorFunc(
      [&vectorPoints, nOutputs](const DataVector& x, std::span<double> out) {
        BOOST_REQUIRE_EQUAL(out.size(), nOutputs);
        vectorPoints.push_back(x);
        components(x, out);
      },
      nOutputs);

  std::vector<double> scales(nOutputs, 0.0);

  for (const auto& tgData : dsg.domainTensorGrids()) {
    std::vector<double> out(nOutputs, std::numeric_limits<double>::quiet_NaN());
    vectorPoints.clear();
    tools::dsg_weighted_sum::processDeltaTensorGrid(data.context, vectorFunc, tgData, vectorScratch,
                                                    out);
    BOOST_CHECK_EQUAL(vectorPoints.size(), tgData.tensorGrid.nGP());

    for (size_t k = 0; k < nOutputs; k++) {
      const SourceFunc scalarFunc([&scalarPoints, k](const DataVector& x) {
        scalarPoints.push_back(x);
        return component(x, k);
      });
      scalarPoints.clear();
      const double scalar = tools::dsg_weighted_sum::processDeltaTensorGrid(
          data.context, scalarFunc, tgData, scalarScratch);
      BOOST_CHECK(scalarPoints == vectorPoints);

      double scale = 0.0;
      tools::dsg_weighted_sum::forEachGPWithGlobalWeight(
          data.context, tgData, scalarScratch,
          [&scale, k](const DataVector& x, const double globalWeight) {
            scale += std::abs(globalWeight * component(x, k));
          });

      BOOST_CHECK_MESSAGE(std::abs(out[k] - scalar) <= ULP_TOL * EPS * scale,
                          "delta tensor grid, output " << k << ": vector " << out[k] << ", scalar "
                                                       << scalar << ", scale " << scale);
      scales[k] += scale;
    }
  }

  for (double& scale : scales) scale *= dsg.getCoreAttributes().getVolumeOfDomain();
  return scales;
}

/**
 * Compares both vector deltas sparse grid quadrature overloads with the scalar deltas sparse grid
 * quadrature of every output (and the kernels delta tensor grid by delta tensor grid,
 * checkDeltaTensorGrids), and with the vector sparse grid quadrature.
 */
void checkVectorDeltaQuadrature(const SGGenInstr& genInstr, const size_t nOutputs) {
  const DeltasSparseGrid dsg(genInstr);
  const SparseGrid sg(genInstr);
  const std::vector<double> scales = checkDeltaTensorGrids(dsg, nOutputs);
  const VectorSourceFunc vectorFunc(components, nOutputs);

  std::vector<double> viaSpan(nOutputs, std::numeric_limits<double>::quiet_NaN());
  quadrature(vectorFunc, dsg, viaSpan);
  const DataVector viaDataVector = quadrature(vectorFunc, dsg);
  BOOST_REQUIRE_EQUAL(viaDataVector.size(), nOutputs);
  const DataVector viaSG = quadrature(vectorFunc, sg);

  // Round-off of the combination grows with the sum of the absolute coefficients
  double sumOfAbsCoeffs = 0.0;
  for (const auto& tgData : sg.domainTensorGrids()) {
    sumOfAbsCoeffs += std::abs(static_cast<double>(tgData.coefficient));
  }
  const double sgTol = std::max(DSG_VS_SG_TOL, 64.0 * EPS * sumOfAbsCoeffs);

  for (size_t k = 0; k < nOutputs; k++) {
    const double scalar =
        quadrature(SourceFunc([k](const DataVector& x) { return component(x, k); }), dsg);
    const double tol = ULP_TOL * EPS * scales[k];

    BOOST_CHECK_MESSAGE(std::abs(viaSpan[k] - scalar) <= tol,
                        "output " << k << ": vector (span) " << viaSpan[k] << ", scalar " << scalar
                                  << ", difference " << viaSpan[k] - scalar);
    BOOST_CHECK_MESSAGE(
        std::abs(viaDataVector[k] - scalar) <= tol,
        "output " << k << ": vector (DataVector) " << viaDataVector[k] << ", scalar " << scalar);
    BOOST_CHECK_MESSAGE(
        std::abs(viaSpan[k] - viaSG[k]) <= sgTol * std::max(1.0, std::abs(viaSG[k])),
        "output " << k << ": vector DSG " << viaSpan[k] << ", vector SG " << viaSG[k]);
  }
}

}  // namespace

BOOST_AUTO_TEST_SUITE(vector_delta_quadrature)

BOOST_AUTO_TEST_CASE(Outputs_Equal_Scalar_Quadrature) {
  // Nested node families (equidistant / Clenshaw-Curtis / mixed with doubling growth; linear
  // growth is not nested, DeltasSparseGrid rejects it), boundary level offsets 0 / 1 / 2 (>= 1:
  // projected sub-tries), d = 1, ..., 4, unit and shifted domains, complete (levels 0 and 3) and
  // MI-vector grids, m = 1 / 3
  for (const std::string nodes : {"equidistant", "Clenshaw-Curtis", "mixed"}) {
    for (const LvlType boundary : {0u, 1u, 2u}) {
      for (size_t nDim = 1; nDim <= 4; nDim++) {
        for (const bool unitDomain : {true, false}) {
          for (const size_t nOutputs : {1u, 3u}) {
            const LvlMIVec mis = anisotropicMIs(nDim);
            CompleteSGGenInstr level0(0, nDim);
            CompleteSGGenInstr level3(3, nDim);
            MIVecSGGenInstr miVec(mis);

            for (SGGenInstr* const genInstr :
                 {static_cast<SGGenInstr*>(&level0), static_cast<SGGenInstr*>(&level3),
                  static_cast<SGGenInstr*>(&miVec)}) {
              configure(*genInstr, nodes, DoublingGrowth(), boundary, unitDomain);
              BOOST_TEST_CONTEXT(nodes << " nodes, boundary level offset " << boundary << ", nDim "
                                       << nDim << (unitDomain ? ", unit" : ", shifted")
                                       << " domain, "
                                       << (genInstr == &miVec    ? "MIVec"
                                           : genInstr == &level0 ? "complete, level 0"
                                                                 : "complete, level 3")
                                       << ", m = " << nOutputs) {
                checkVectorDeltaQuadrature(*genInstr, nOutputs);
              }
            }
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Outputs_Equal_Scalar_Quadrature_High_Dimensions) {
  // Deep projected sub-tries (most dimensions of most delta tensor grids have a single node) with
  // projected coefficients in double-double arithmetic
  for (const std::string nodes : {"equidistant", "Clenshaw-Curtis"}) {
    for (const LvlType boundary : {1u, 2u}) {
      for (const size_t nDim : {8u, 10u}) {
        BOOST_TEST_CONTEXT(nodes << " nodes, boundary level offset " << boundary << ", nDim "
                                 << nDim) {
          const LvlMIVec mis = sparseAnisotropicMIs(nDim);
          CompleteSGGenInstr complete(3, nDim);
          MIVecSGGenInstr miVec(mis);

          for (SGGenInstr* const genInstr :
               {static_cast<SGGenInstr*>(&complete), static_cast<SGGenInstr*>(&miVec)}) {
            configure(*genInstr, nodes, DoublingGrowth(), boundary, false);
            checkVectorDeltaQuadrature(*genInstr, 3);
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Outputs_Equal_Scalar_Quadrature_Boundary_Offset_0) {
  // Boundary level offset 0 in higher dimensions: every dimension is projected (rows of 2, 3, 4,
  // ... grid points, deep sub-tries with many leaves)
  for (const std::string nodes : {"equidistant", "Clenshaw-Curtis"}) {
    for (const size_t nDim : {5u, 6u}) {
      BOOST_TEST_CONTEXT(nodes << " nodes, nDim " << nDim) {
        const LvlMIVec mis = sparseAnisotropicMIs(nDim);
        CompleteSGGenInstr complete(3, nDim);
        MIVecSGGenInstr miVec(mis);

        for (SGGenInstr* const genInstr :
             {static_cast<SGGenInstr*>(&complete), static_cast<SGGenInstr*>(&miVec)}) {
          configure(*genInstr, nodes, DoublingGrowth(), 0, false);
          checkVectorDeltaQuadrature(*genInstr, 3);
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Zero_Point_Tensor_Grid) {
  // A delta tensor grid without grid points contributes 0 to every output and does not evaluate
  // the source function
  CompleteSGGenInstr genInstr(2, 3);
  const DeltasSparseGrid dsg(genInstr);
  const DeltaQuadratureData data(dsg);

  size_t nEvaluations = 0;
  const VectorSourceFunc sourceFunc(
      [&nEvaluations](const DataVector&, std::span<double> out) {
        nEvaluations++;
        for (double& value : out) value = 1.0;
      },
      3);
  misc::DeltaWeightedSumScratch scratch(3, dsg.getMaxTGSumOverGPCntsPerDim(), 3);

  const std::vector<std::span<const double>> slots = slotsWithEmptyLists();
  for (const LvlMI& lvls : {LvlMI{0, 0, 0}, LvlMI{1, 1, 0}, LvlMI{0, 1, 1}}) {
    const TensorGridCTDataView tgData{
        lvls, 1, TensorGridView(lvls, FIRST_SLOT_OF_DIM, slots.data(), nullptr)};
    BOOST_REQUIRE_EQUAL(tgData.tensorGrid.nGP(), 0u);
    std::vector<double> out(3, std::numeric_limits<double>::quiet_NaN());
    tools::dsg_weighted_sum::processDeltaTensorGrid(data.context, sourceFunc, tgData, scratch, out);
    for (const double value : out) BOOST_CHECK_EQUAL(value, 0.0);
  }

  BOOST_CHECK_EQUAL(nEvaluations, 0u);
}

BOOST_AUTO_TEST_CASE(Wrong_Result_Size_Is_Rejected) {
  CompleteSGGenInstr genInstr(2, 2);
  const DeltasSparseGrid dsg(genInstr);
  const VectorSourceFunc sourceFunc(components, 3);

  for (const size_t size : {0u, 2u, 4u}) {
    std::vector<double> result(size);
    BOOST_CHECK_THROW(quadrature(sourceFunc, dsg, result), std::invalid_argument);
  }
}

BOOST_AUTO_TEST_SUITE_END()
