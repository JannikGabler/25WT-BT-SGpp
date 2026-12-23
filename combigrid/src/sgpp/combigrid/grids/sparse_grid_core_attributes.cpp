// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <memory>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_strategy.hpp>
#include <sgpp/combigrid/multiindices/regular_ct_coeff_strategy.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <stdexcept>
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

}  // namespace

/***********
Constructors
***********/

SGCoreAttributes::SGCoreAttributes(const size_t nDim)
    : boundaryLevelOffset(0),
      domain(nDim, {0, 1}),
      nodeFamilies(nDim, defaultNodeFamily()),
      lvl2GPCntFuncs(nDim, doublingLvl2GPCntFunction),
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

const std::vector<Lvl2GPCntFunc>& SGCoreAttributes::getLvl2GPCntFuncs() const {
  return lvl2GPCntFuncs;
}

Lvl2GPCntFunc SGCoreAttributes::getLvl2GPCntFuncForDim(const size_t dim) const {
  return lvl2GPCntFuncs[dim];
}

bool SGCoreAttributes::includesBoundary(const size_t dim, const LvlType lvl) const {
  return lvl >= boundaryLevelOffset;
}

size_t SGCoreAttributes::nNodes(const size_t dim, const LvlType lvl) const {
  return size_t{lvl2GPCntFuncs[dim](lvl)} + (includesBoundary(dim, lvl) ? 2 : 0);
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
  domain[dim] = interval;
}

void SGCoreAttributes::setDomain(const std::pair<double, double> interval) {
  std::fill(domain.begin(), domain.end(), interval);
}

void SGCoreAttributes::setDomain(const std::vector<std::pair<double, double>>& domain) {
  const size_t nElemsToCopy = std::min(this->domain.size(), domain.size());
  std::copy_n(domain.begin(), nElemsToCopy, this->domain.begin());
}

void SGCoreAttributes::setNodeFamilyForDim(const NodeFamily& nodeFamily, const size_t dim) {
  nodeFamilies[dim] = nodeFamily;
}

void SGCoreAttributes::setNodeFamily(const NodeFamily& nodeFamily) {
  std::fill(nodeFamilies.begin(), nodeFamilies.end(), nodeFamily);
}

void SGCoreAttributes::setNodeFamilies(const std::vector<NodeFamily>& nodeFamilies) {
  const size_t nElemsToCopy = std::min(this->nodeFamilies.size(), nodeFamilies.size());
  std::copy_n(nodeFamilies.begin(), nElemsToCopy, this->nodeFamilies.begin());
}

void SGCoreAttributes::setLvl2GPCntFuncForDim(const Lvl2GPCntFunc lvl2GPCntFunc, const size_t dim) {
  this->lvl2GPCntFuncs.at(dim) = lvl2GPCntFunc;
}

void SGCoreAttributes::setLvl2GPCntFunc(const Lvl2GPCntFunc lvl2GPCntFunc) {
  std::fill(lvl2GPCntFuncs.begin(), lvl2GPCntFuncs.end(), lvl2GPCntFunc);
}

void SGCoreAttributes::setLvl2GPCntFuncs(const std::vector<Lvl2GPCntFunc>& lvl2GPCntFuncs) {
  const size_t nElemsToCopy = std::min(this->lvl2GPCntFuncs.size(), lvl2GPCntFuncs.size());
  std::copy_n(lvl2GPCntFuncs.begin(), nElemsToCopy, this->lvl2GPCntFuncs.begin());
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
void SGCoreAttributes::resize(const size_t newDimCnt) {
  domain.resize(newDimCnt);
  nodeFamilies.resize(newDimCnt, defaultNodeFamily());
  lvl2GPCntFuncs.resize(newDimCnt);
}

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

std::vector<NodeFamily> SGCoreAttributes::getUniqueNodeFamilies() const {
  std::vector<NodeFamily> uniqueNodeFamilies;

  for (const NodeFamily& candidate : nodeFamilies) {
    if (std::ranges::find(uniqueNodeFamilies, candidate) == uniqueNodeFamilies.end()) {
      uniqueNodeFamilies.push_back(candidate);
    }
  }

  return uniqueNodeFamilies;
}

bool SGCoreAttributes::areNodesOfAllDimsNested() const {
  for (size_t dim = 0; dim < nDim(); dim++) {
    if (!nodeFamilies[dim]->isNested(lvl2GPCntFuncs[dim])) {
      return false;
    }
  }

  return true;
}

/********
Operators
********/

bool SGCoreAttributes::operator==(const SGCoreAttributes& other) const {
  return boundaryLevelOffset == other.boundaryLevelOffset && domain == other.domain &&
         nodeFamilies == other.nodeFamilies && lvl2GPCntFuncs == other.lvl2GPCntFuncs &&
         typeid(*ctCoeffStrategy) == typeid(*other.ctCoeffStrategy);
}

}  // namespace combigrid
}  // namespace sgpp
