/**
 * @file paretoMaxima.hpp
 * @brief Computation of Pareto-maximal multi-indices in an @c MIVec.
 *
 * A multi-index @f$\vec a@f$ is dominated by @f$\vec b@f$ iff
 * @f$a_k \le b_k@f$ in every dimension and @f$\vec a \ne \vec b@f$. The
 * Pareto-maximal entries are those that are not dominated by any other
 * entry. They are needed in several combination-technique steps (e.g.
 * locating the "active set" of leaf tensor grids).
 *
 * Two algorithmic regimes are implemented:
 * - downwards-closed input ("DWC"): a multi-index is Pareto-maximal iff
 *   none of its component-wise successors is contained in @c miVec; this
 *   admits a fast hash-based test;
 * - arbitrary input ("non-DWC"): the classical pairwise comparison algorithm.
 *
 * Each regime has serial and OpenMP-parallel implementations; the latter
 * are activated above the size threshold in @c constants::mi_vec.
 */
#pragma once

#include <omp.h>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/miscellaneous/hashing/mi_vec_neighbour_index.hpp>
#include <sgpp/combigrid/multiindices/multiindex.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector_view.hpp>
#include <sgpp/combigrid/tools/concurrency.hpp>

namespace sgpp {
namespace combigrid {

// Forward declaration
template <typename T>
class MIVec;

namespace tools {

/**
 * @brief Tests if @p candidateIdx is Pareto-maximal in the general case.
 *
 * Compares the candidate against the running list @p paretoMaxima: drops
 * any entries the candidate dominates and only appends the candidate if
 * it is not itself dominated.
 *
 * @tparam T          Multi-index element type.
 * @param miVec       Source vector of multi-indices.
 * @param paretoMaxima In/out: running list of Pareto-maximal indices.
 * @param candidateIdx Index of the candidate inside @p miVec.
 */
template <typename T>
void updateParetoMaximaNonDWC(const MIVec<T>& miVec, std::vector<size_t>& paretoMaxima,
                              const size_t candidateIdx) {
  bool dominated = false;

  for (auto iter = paretoMaxima.begin(); iter != paretoMaxima.end(); iter++) {
    if (miVec[*iter] >= miVec[candidateIdx]) {  // Does miVec[*iter] dominate miVec[candidateIdx]?
      dominated = true;
      break;
    }
    if (miVec[candidateIdx] >= miVec[*iter]) {  // Does miVec[candidateIdx] dominate miVec[*iter]?
      iter = paretoMaxima.erase(iter) - 1;
    }
  }

  if (!dominated) {
    paretoMaxima.push_back(candidateIdx);
  }
}

/**
 * @brief Merges per-thread non-DWC Pareto-maxima lists into a single list.
 *
 * Sequentially feeds every entry of every local list through
 * @ref updateParetoMaximaNonDWC, so that the final list contains only
 * globally Pareto-maximal indices.
 *
 * @tparam T              Multi-index element type.
 * @param miVec           Source vector of multi-indices.
 * @param localParetoMaxima Per-thread Pareto maxima.
 * @return Globally Pareto-maximal indices.
 */
template <typename T>
std::vector<size_t> mergeParetoMax(const combigrid::MIVec<T>& miVec,
                                   std::vector<std::vector<size_t>>& localParetoMaxima) {
  std::vector<size_t> merged;

  for (const std::vector<size_t>& local : localParetoMaxima) {
    for (const size_t candidateIdx : local) {
      updateParetoMaximaNonDWC(miVec, merged, candidateIdx);
    }
  }

  return merged;
}

/**
 * @brief Pareto maxima of a downwards-closed set: the multi-indices none of whose forward
 * neighbours @f$\vec{\ell} + \vec e_k@f$ is in the set (@f$d@f$ hash lookups per multi-index,
 * @c misc::MIVecNeighbourIndex), in index order; OpenMP-parallel above
 * @c constants::mi_vec::PM_MIN_MIVEC_LENGTH_FOR_CONCURRENCY.
 *
 * @tparam T    Multi-index element type (defined for @c LvlType).
 * @param miVec Downwards-closed source set.
 * @return Indices of the Pareto-maximal multi-indices, ascending.
 */
template <typename T>
std::vector<size_t> computeParetoMaxDWC(const combigrid::MIVec<T>& miVec) {
  const MIVecView<T> mis = miVec.getView();
  const size_t nMI = mis.nMI(), nDim = mis.nDim();
  const misc::MIVecNeighbourIndex<T> index(mis);
  std::vector<uint8_t> maximal(nMI);

#pragma omp parallel for schedule( \
        static) if (nMI >= constants::mi_vec::PM_MIN_MIVEC_LENGTH_FOR_CONCURRENCY)
  for (size_t idx = 0; idx < nMI; idx++) {
    bool isMaximal = true;
    for (size_t dim = 0; dim < nDim && isMaximal; dim++) {
      isMaximal = !index.containsNeighbour(idx, dim, mis.data()[idx * nDim + dim] + 1);
    }
    maximal[idx] = isMaximal ? 1 : 0;
  }

  std::vector<size_t> result;
  for (size_t idx = 0; idx < nMI; idx++) {
    if (maximal[idx] != 0) result.push_back(idx);
  }
  return result;
}

/**
 * @brief Parallel non-DWC Pareto-maxima computation (OpenMP).
 *
 * Splits @p miVec into batches sized so that each thread processes at
 * least @c PM_MIN_MIVEC_BATCH_LENGTH_PER_THREAD entries; per-thread
 * Pareto sets are merged at the end with @ref mergeParetoMax.
 *
 * @tparam T   Multi-index element type.
 * @param miVec Source set.
 * @return Indices of Pareto-maximal multi-indices.
 */
template <typename T>
std::vector<size_t> computeParetoMaxNonDWC(const combigrid::MIVec<T>& miVec) {
  const size_t minBatchSize =
      (constants::mi_vec::PM_MIN_MIVEC_BATCH_LENGTH_PER_THREAD + miVec.nDim() - 1) / miVec.nDim();

  const std::vector<size_t> partitioning = tools::partitionRange(miVec.nMI(), minBatchSize);
  const size_t nPartitions = partitioning.size() - 1;
  std::vector<std::vector<size_t>> localParetoMaxima(nPartitions);

  // num_threads is only a request: the team may be smaller. Distributing the partitions with a
  // worksharing loop (instead of one partition per thread ID) guarantees all are processed.
#pragma omp parallel for num_threads(nPartitions) schedule(static) if (nPartitions > 1)
  for (size_t partIdx = 0; partIdx < nPartitions; partIdx++) {
    const size_t startIdx = partitioning[partIdx];
    const size_t endIdx = partitioning[partIdx + 1];

    std::vector<size_t>& paretoMaxima = localParetoMaxima[partIdx];

    for (size_t candidateIdx = startIdx; candidateIdx < endIdx; candidateIdx++) {
      updateParetoMaximaNonDWC(miVec, paretoMaxima, candidateIdx);
    }
  }

  return mergeParetoMax(miVec, localParetoMaxima);
}

/**
 * @brief Public entry point: dispatches to the DWC or the non-DWC implementation.
 *
 * @tparam T                  Multi-index element type.
 * @param miVec               Source set.
 * @param isDownwardsClosed    Set this to @c true when @p miVec is known to
 *                            be downwards closed (allows the faster DWC path).
 * @return Indices of Pareto-maximal multi-indices.
 */
template <typename T>
std::vector<size_t> computeParetoMaxima(const combigrid::MIVec<T>& miVec,
                                        const bool isDownwardsClosed) {
  const size_t length = miVec.nMI() * miVec.nDim();
  if (length == 0) {
    return std::vector<size_t>{};
  }

  if (isDownwardsClosed) {
    return computeParetoMaxDWC<T>(miVec);
  } else {
    return computeParetoMaxNonDWC<T>(miVec);
  }
}

}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp