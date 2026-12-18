// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file ct_coefficient_trie_test.cpp
 * @brief Boost.Test cases for the construction of @c misc::CTCoeffTrie: on sparse multi-index
 * sets in high dimensions (as dimension-adaptive refinement produces them: long chains of level-0
 * nodes), complete sets, single multi-indices, d = 1 and empty input, the trie equals a naive
 * reference built from the lexicographically sorted multi-indices (every node, every leaf
 * coefficient), independently of the input order.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cstddef>
#include <numeric>
#include <random>
#include <sgpp/combigrid/miscellaneous/ct_coefficient_trie/ct_coefficient_trie.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

using sgpp::combigrid::CTCoeffMIClosure;
using sgpp::combigrid::CTCoeffType;
using sgpp::combigrid::LvlMIVec;
using sgpp::combigrid::LvlType;
using sgpp::combigrid::misc::CTCoeffTrie;

namespace {

using MI = std::vector<LvlType>;
using Node = CTCoeffTrie::Node;

/// The nodes of every depth and the leaf coefficients of the trie over @p mis (naive).
struct ReferenceTrie {
  std::vector<std::vector<Node>> nodes;
  std::vector<double> leafCoeffs;
};

/**
 * Builds the trie naively: the nodes of depth k are the distinct prefixes of length k + 1 of the
 * sorted multi-indices; the children of a node are the nodes of depth k + 1 with its prefix.
 */
ReferenceTrie referenceTrie(std::vector<std::pair<MI, CTCoeffType>> mis, const size_t nDim) {
  std::ranges::sort(mis);
  ReferenceTrie ref;
  ref.nodes.resize(nDim);
  for (const auto& [mi, coeff] : mis) ref.leafCoeffs.push_back(static_cast<double>(coeff));

  for (size_t depth = 0; depth < nDim; depth++) {
    for (size_t i = 0; i < mis.size(); i++) {
      const MI& mi = mis[i].first;
      const bool newPrefix =
          i == 0 || !std::equal(mi.begin(), mi.begin() + static_cast<std::ptrdiff_t>(depth + 1),
                                mis[i - 1].first.begin());
      const LvlType suffixSum = std::accumulate(mi.begin() + static_cast<std::ptrdiff_t>(depth + 1),
                                                mi.end(), LvlType{0});
      if (newPrefix) {
        ref.nodes[depth].push_back(Node{mi[depth], suffixSum, 0});
      } else {
        Node& node = ref.nodes[depth].back();
        node.maxSuffixLvlSum = std::max(node.maxSuffixLvlSum, suffixSum);
      }
    }
  }
  // childEnd of a node of depth k: the number of distinct prefixes of length k + 2 up to and
  // including those below it
  for (size_t depth = 0; depth + 1 < nDim; depth++) {
    size_t parent = 0, children = 0;
    for (size_t i = 0; i < mis.size(); i++) {
      const MI& mi = mis[i].first;
      const auto prefixEnd = static_cast<std::ptrdiff_t>(depth + 1);
      const bool newParent =
          i > 0 && !std::equal(mi.begin(), mi.begin() + prefixEnd, mis[i - 1].first.begin());
      const bool newChild =
          i == 0 || !std::equal(mi.begin(), mi.begin() + prefixEnd + 1, mis[i - 1].first.begin());
      if (newParent) parent++;
      if (newChild) children++;
      ref.nodes[depth][parent].childEnd = children;
    }
  }
  return ref;
}

/// Checks that @p trie equals the reference trie of @p mis (with their coefficients).
void checkTrie(const CTCoeffTrie& trie, const std::vector<std::pair<MI, CTCoeffType>>& mis,
               const size_t nDim) {
  const ReferenceTrie ref = referenceTrie(mis, nDim);
  BOOST_REQUIRE_EQUAL(trie.nDim(), nDim);
  BOOST_CHECK_EQUAL(trie.nLeaves(), mis.size());
  for (size_t depth = 0; depth < nDim; depth++) {
    BOOST_TEST_CONTEXT("depth " << depth) {
      BOOST_CHECK(std::ranges::equal(trie.nodesOfDepth(depth), ref.nodes[depth]));
    }
  }
  BOOST_CHECK(std::ranges::equal(trie.leafCoeffs(), ref.leafCoeffs));
}

/// The multi-indices with a non-zero coefficient of the downwards closure of @p seeds.
std::vector<std::pair<MI, CTCoeffType>> nonZeroOfClosure(const std::vector<MI>& seeds,
                                                         const size_t nDim) {
  LvlMIVec vec(nDim, 0);
  for (const MI& mi : seeds) vec.push_back(sgpp::combigrid::LvlMIView(mi.data(), nDim));
  const CTCoeffMIClosure closure(std::move(vec));
  const std::span<const CTCoeffType> coeffs = closure.getCoefficients();
  std::vector<std::pair<MI, CTCoeffType>> result;
  for (size_t i = 0; i < closure.size(); i++) {
    if (coeffs[i] == 0) continue;
    const auto mi = closure.getMI(i);
    result.emplace_back(MI(mi.begin(), mi.end()), coeffs[i]);
  }
  return result;
}

/// Sparse multi-indices: at most @p maxNnz non-zero components of level at most @p maxLvl,
/// concentrated in the first dimensions (as refinement of anisotropic functions grows them).
std::vector<MI> sparseSeeds(std::mt19937& rng, const size_t nDim, const size_t n,
                            const size_t maxNnz, const LvlType maxLvl) {
  std::vector<MI> seeds;
  for (size_t i = 0; i < n; i++) {
    MI mi(nDim, 0);
    const size_t nnz = 1 + rng() % maxNnz;
    for (size_t j = 0; j < nnz; j++) {
      const size_t dim = std::min(rng() % nDim, rng() % nDim);  // smaller dimensions more often
      mi[dim] = static_cast<LvlType>(1 + rng() % maxLvl);
    }
    seeds.push_back(std::move(mi));
  }
  return seeds;
}

/// Builds the trie from @p mis in the given order.
CTCoeffTrie trieOf(const std::vector<std::pair<MI, CTCoeffType>>& mis, const size_t nDim) {
  LvlMIVec vec(nDim, 0);
  std::vector<CTCoeffType> coeffs;
  for (const auto& [mi, coeff] : mis) {
    vec.push_back(sgpp::combigrid::LvlMIView(mi.data(), nDim));
    coeffs.push_back(coeff);
  }
  return CTCoeffTrie(vec.getView(), coeffs);
}

}  // namespace

BOOST_AUTO_TEST_SUITE(ct_coefficient_trie)

BOOST_AUTO_TEST_CASE(Sparse_High_Dimensional_Sets_Equal_The_Reference) {
  std::mt19937 rng(20261217);
  for (const size_t nDim : {1, 2, 3, 7, 40, 100}) {
    for (const size_t nSeeds : {1, 5, 60, 400}) {
      BOOST_TEST_CONTEXT("d" << nDim << ", " << nSeeds << " seeds") {
        std::vector<std::pair<MI, CTCoeffType>> mis =
            nonZeroOfClosure(sparseSeeds(rng, nDim, nSeeds, 4, 5), nDim);
        checkTrie(trieOf(mis, nDim), mis, nDim);
        std::ranges::shuffle(mis, rng);  // any input order
        checkTrie(trieOf(mis, nDim), mis, nDim);
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Complete_Sets_Equal_The_Reference) {
  for (const auto& [nDim, maxLvl] : {std::pair<size_t, LvlType>{1, 6}, {2, 5}, {5, 4}, {9, 3}}) {
    BOOST_TEST_CONTEXT("d" << nDim << " L" << maxLvl) {
      // The complete set {|l|_1 <= L}: the closure of the multi-indices L * e_k ... is larger,
      // so seed with every multi-index of 1-norm L (enumerated by odometer)
      std::vector<MI> seeds;
      MI mi(nDim, 0);
      while (true) {
        if (std::accumulate(mi.begin(), mi.end(), LvlType{0}) == maxLvl) seeds.push_back(mi);
        size_t k = 0;
        while (k < nDim && mi[k] == maxLvl) mi[k++] = 0;
        if (k == nDim) break;
        mi[k]++;
      }
      const std::vector<std::pair<MI, CTCoeffType>> mis = nonZeroOfClosure(seeds, nDim);
      checkTrie(trieOf(mis, nDim), mis, nDim);
    }
  }
}

BOOST_AUTO_TEST_CASE(Single_And_Empty_Inputs) {
  for (const size_t nDim : {1, 4, 64}) {
    BOOST_TEST_CONTEXT("d" << nDim) {
      MI mi(nDim, 0);
      mi[nDim - 1] = 3;
      const std::vector<std::pair<MI, CTCoeffType>> one{{mi, -2}};
      checkTrie(trieOf(one, nDim), one, nDim);
      const CTCoeffTrie empty = trieOf({}, nDim);
      BOOST_CHECK_EQUAL(empty.nLeaves(), 0U);
      for (size_t depth = 0; depth < nDim; depth++) {
        BOOST_CHECK(empty.nodesOfDepth(depth).empty());
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()
