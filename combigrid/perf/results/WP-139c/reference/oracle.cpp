// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file oracle.cpp
 * @brief Values of reference cases of perf_reference computed by the textbook operators on the SparseGrid.
 *
 * Reads case names <quad|interp|interplin>/<sg|dsg>/<nodes>[-linear]/b<k>|bnone/d<d>/L<L>/<exp|cos>-shifted from the standard
 * input, prints "<case> <value> ..." (interpolation: the 8 points of perf_reference). dsg cases are evaluated on
 * the SparseGrid of the same configuration (the same function in exact arithmetic).
 */

#include <cstdio>
#include <iostream>
#include <limits>
#include <regex>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/operators/textbook/textbook_global_interpolation.hpp>
#include <sgpp/combigrid/operators/textbook/textbook_linear_interpolation.hpp>
#include <sgpp/combigrid/operators/textbook/textbook_quadrature.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <string>

#include "perf_problems.hpp"

using sgpp::combigrid::LvlType;
using sgpp::combigrid::SourceFunc;
namespace perf = sgpp::combigrid::perf;

int main() {
  const std::regex pattern(
      "(quad|interplin|interp)/(sg|dsg)/([a-z0-9]+)(-linear)?/b([0-9]+|none)/d([0-9]+)/L([0-9]+)/(exp|cos)-shifted");
  std::string name;
  while (std::getline(std::cin, name)) {
    std::smatch m;
    if (!std::regex_match(name, m, pattern)) continue;
    const LvlType boundary = m[5] == "none" ? std::numeric_limits<LvlType>::max()
                                            : static_cast<LvlType>(std::stoul(m[5]));
    const size_t nDim = std::stoul(m[6]);
    const auto domain = perf::shiftedDomain(nDim);
    sgpp::combigrid::CompleteSGGenInstr genInstr(static_cast<LvlType>(std::stoul(m[7])), nDim);
    perf::configure(genInstr, m[3], boundary, domain);
    if (m[4].matched) genInstr.setLvl2GPCntFunc(sgpp::combigrid::linearLvl2GPCntFunction);
    const sgpp::combigrid::SparseGrid grid(genInstr);

    std::printf("%s", name.c_str());
    if (m[1] == "quad") {
      std::printf(" %.17g", textbookQuadrature(SourceFunc(perf::expSum), grid));
    } else {
      for (const auto& point : perf::randomPoints(domain, 8, 4000 + nDim)) {
        const SourceFunc f(perf::cosProd);
        std::printf(" %.17g", m[1] == "interp" ? textbookInterpolate(f, point, grid)
                                               : textbookInterpolateLinear(f, point, grid));
      }
    }
    std::printf("\n");
  }
  return 0;
}
