// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <memory>
#include <sgpp/combigrid/functions/growth_functions/doubling_growth.hpp>
#include <sgpp/combigrid/functions/growth_functions/growth_function.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_strategy.hpp>
#include <sgpp/combigrid/multiindices/regular_ct_coeff_strategy.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <stdexcept>
#include <string>
#include <typeinfo>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace {

/// The default strategy, one prototype for all attributes (immutable; cloning is const).
const std::shared_ptr<const CTCoeffStrategy>& regularStrategy() {
  static const std::shared_ptr<const CTCoeffStrategy> prototype =
      std::make_shared<const RegularCTCoeffStrategy>();
  return prototype;
}

/// The default node family, one object for all attributes.
const NodeFamily& defaultNodeFamily() {
  static const NodeFamily family = EquidistantNodes();
  return family;
}

/// The default growth function, one object for all attributes.
const GrowthFunction& defaultGrowthFunction() {
  static const GrowthFunction growthFunction = DoublingGrowth();
  return growthFunction;
}

/// Checks a list passed to a setter.
void checkOneEntryPerDim(const size_t nEntries, const size_t nDim) {
  if (nEntries != nDim) {
    throw std::invalid_argument("The list has " + std::to_string(nEntries) +
                                " entries, but there are " + std::to_string(nDim) + " dimensions.");
  }
}

}  // namespace

/***********
Constructors
***********/

SGCoreAttributes::SGCoreAttributes(const size_t nDim)
    : boundaryLevelOffset(0),
      domain(nDim, {0, 1}),
      nodeFamilies(nDim, defaultNodeFamily()),
      growthFunctions(nDim, defaultGrowthFunction()),
      ctCoeffStrategy(regularStrategy()) {}

/******
Getters
******/

size_t SGCoreAttributes::nDim() const { return this->domain.size(); }

LvlType SGCoreAttributes::getBoundaryLevelOffset() const { return boundaryLevelOffset; }

const HyperCubeArea& SGCoreAttributes::getDomain() const { return domain; }

std::pair<double, double> SGCoreAttributes::getDomainForDim(const size_t dim) const {
  return domain[dim];
}

const std::vector<NodeFamily>& SGCoreAttributes::getNodeFamilies() const { return nodeFamilies; }

const NodeFamily& SGCoreAttributes::getNodeFamilyForDim(const size_t dim) const {
  return nodeFamilies[dim];
}

const std::vector<GrowthFunction>& SGCoreAttributes::getGrowthFunctions() const {
  return growthFunctions;
}

const GrowthFunction& SGCoreAttributes::getGrowthFunctionForDim(const size_t dim) const {
  return growthFunctions[dim];
}

bool SGCoreAttributes::includesBoundary(const size_t dim, const LvlType lvl) const {
  return lvl >= boundaryLevelOffset;
}

size_t SGCoreAttributes::nNodes(const size_t dim, const LvlType lvl) const {
  return size_t{growthFunctions[dim]->nInnerNodes(lvl)} + (includesBoundary(dim, lvl) ? 2 : 0);
}

const CTCoeffStrategy& SGCoreAttributes::getCTCoeffStrategy() const { return *ctCoeffStrategy; }

std::unique_ptr<CTCoeffStrategy> SGCoreAttributes::getNewCTCoeffStrategyInstance() const {
  return ctCoeffStrategy->clone();
}

/******
Setters
******/

void SGCoreAttributes::setBoundaryLevelOffset(const LvlType boundaryLevelOffset) {
  this->boundaryLevelOffset = boundaryLevelOffset;
}

void SGCoreAttributes::setDomainForDim(const std::pair<double, double> interval, const size_t dim) {
  domain.at(dim) = interval;
}

void SGCoreAttributes::setDomain(const std::pair<double, double> interval) {
  std::fill(domain.begin(), domain.end(), interval);
}

void SGCoreAttributes::setDomain(const std::vector<std::pair<double, double>>& domain) {
  checkOneEntryPerDim(domain.size(), nDim());
  this->domain = domain;
}

void SGCoreAttributes::setNodeFamilyForDim(const NodeFamily& nodeFamily, const size_t dim) {
  nodeFamilies.at(dim) = nodeFamily;
}

void SGCoreAttributes::setNodeFamily(const NodeFamily& nodeFamily) {
  std::fill(nodeFamilies.begin(), nodeFamilies.end(), nodeFamily);
}

void SGCoreAttributes::setNodeFamilies(const std::vector<NodeFamily>& nodeFamilies) {
  checkOneEntryPerDim(nodeFamilies.size(), nDim());
  this->nodeFamilies = nodeFamilies;
}

void SGCoreAttributes::setGrowthFunctionForDim(const GrowthFunction& growthFunction,
                                               const size_t dim) {
  growthFunctions.at(dim) = growthFunction;
}

void SGCoreAttributes::setGrowthFunction(const GrowthFunction& growthFunction) {
  std::fill(growthFunctions.begin(), growthFunctions.end(), growthFunction);
}

void SGCoreAttributes::setGrowthFunctions(const std::vector<GrowthFunction>& growthFunctions) {
  checkOneEntryPerDim(growthFunctions.size(), nDim());
  this->growthFunctions = growthFunctions;
}

void SGCoreAttributes::setCTCoeffStrategy(std::shared_ptr<const CTCoeffStrategy> strategy) {
  if (strategy == nullptr) {
    throw std::invalid_argument("The strategy of the combination coefficients must not be null.");
  }
  ctCoeffStrategy = std::move(strategy);
}

/****************
Helper operations
****************/
double SGCoreAttributes::getVolumeOfDomain() const {
  if (nDim() == 0) {
    return 0;
  }

  double volume = 1;
  for (size_t dim = 0; dim < nDim(); dim++) {
    volume *= domain[dim].second - domain[dim].first;
  }

  return volume;
}

/********
Operators
********/

bool SGCoreAttributes::operator==(const SGCoreAttributes& other) const {
  return boundaryLevelOffset == other.boundaryLevelOffset && domain == other.domain &&
         nodeFamilies == other.nodeFamilies && growthFunctions == other.growthFunctions &&
         typeid(*ctCoeffStrategy) == typeid(*other.ctCoeffStrategy);
}

}  // namespace combigrid
}  // namespace sgpp
