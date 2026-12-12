// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file multiindex_vector.hpp
 * @brief Defines the @c MIVec container template that stores a sequence of
 * fixed-dimension multi-indices in a contiguous, cache-friendly layout.
 */
#pragma once

#include <algorithm>
#include <cassert>
#include <concepts>
#include <functional>
#include <initializer_list>
#include <iterator>
#include <ranges>
#include <sgpp/combigrid/multiindices/multiindex.hpp>
#include <sgpp/combigrid/multiindices/multiindex_lexicographic_less.hpp>
#include <sgpp/combigrid/multiindices/multiindex_reference.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector_iterator.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector_view.hpp>
#include <sgpp/combigrid/multiindices/multiindex_view.hpp>
#include <sgpp/combigrid/tools/multiindex_view/multiindex_view_utilities.hpp>
#include <type_traits>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Contiguous storage for many multi-indices that all share the same
 * dimensionality.
 *
 * Internally the entries are stored in a flat @c std::vector using an
 * Array-of-Structures (AoS) layout: the @f$d@f$-th component of the
 * @f$i@f$-th multi-index lives at flat index @f$i \cdot \mathrm{nDim} + d@f$.
 * This layout is well suited to streaming access patterns over whole
 * multi-indices.
 *
 * <b>Element access.</b> The stored multi-indices are not @c MI objects.
 * @c operator[] and the iterators hand out non-owning proxies instead:
 * @c MIView<T> (read-only) from a const @c MIVec and @c MIRef<T> (mutable)
 * from a non-const one. Accessing and comparing elements therefore never
 * creates an @c MI. Assigning to an @c MIRef copies entries into the
 * container; @c auto e = vec[i] creates a proxy (an alias), not a copy. Use
 * @c MI<T> e = vec[i] for an independent copy.
 *
 * <b>Standard algorithms.</b> @c MIVec is a random-access range whose
 * @c value_type is @c MI<T>. The classic @c <algorithm> functions and (from
 * C++20 on) the @c std::ranges algorithms work on it, including mutating ones
 * such as @c sort, @c stable_partition, @c remove_if + @ref erase, @c unique
 * and @c rotate. Note that the comparison operators of multi-indices are the
 * component-wise partial order: ordering algorithms need a strict weak
 * ordering such as @ref MILexLess.
 *
 * <b>Views of ranges.</b> @ref getView returns an @c MIVecView<T>, the
 * read-only counterpart of a @c std::span over the stored multi-indices. It
 * is sliced in constant time (@c first, @c last, @c subview) and passed by
 * value, e.g. @c vec.getView().first(n) for the first @c n multi-indices.
 *
 * <b>Invalidation.</b> Iterators, proxies and views follow the rules of
 * @c std::vector: operations that may reallocate (@ref push_back beyond the
 * capacity, @ref reserve, @ref resize, @ref shrink_to_fit) invalidate all of
 * them; @ref erase and @ref pop_back invalidate those at or after the point
 * of erasure.
 *
 * TODO: Rephrase this paragraph to make it easier to understand
 * <b>Sets.</b> @c MIVec is a plain container (a list: order and duplicates
 * are kept); of the set properties it only checks @ref isDownwardsClosed.
 * The multi-index set itself, i.e. its downwards closure, lookups, the
 * per-dimension maxima and the maximal (Pareto-maximal) multi-indices, is
 * @c MIDownwardsClosure, e.g. @c MIDownwardsClosure(vec).
 *
 * @tparam T Integral element type of the stored multi-indices.
 */
template <typename T>
class MIVec {
 public:
#ifndef SWIG
  /// @name Container types
  /// @{
  using value_type = MI<T>;                       ///< Owning element type.
  using reference = MIRef<T>;                     ///< Mutable proxy to a stored multi-index.
  using const_reference = MIView<T>;              ///< Read-only view of a stored multi-index.
  using iterator = MIVecIterator<T, false>;       ///< Mutable random-access proxy iterator.
  using const_iterator = MIVecIterator<T, true>;  ///< Read-only random-access proxy iterator.
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;
  using size_type = std::size_t;
  using difference_type = std::ptrdiff_t;
  /// @}
#endif

  /**********
  Constructor
  **********/
  /**
   * @brief Constructs an @c MIVec holding @p nMI default-initialized
   * multi-indices of dimension @p nDim.
   *
   * @param nDim Number of dimensions of every stored multi-index.
   * @param nMI  Number of multi-indices to store.
   */
  MIVec(const size_t nDim, const size_t nMI) : nDim_(nDim), nMI_(nMI), data_(nMI * nDim) {}

  /**
   * @brief Constructs an @c MIVec by copying a sequence of multi-indices.
   *
   * The dimensionality is inferred from the first multi-index. All
   * multi-indices in @p mi must share that dimensionality.
   *
   * @param mi Source vector of multi-indices.
   */
  MIVec(const std::vector<MI<T>>& mi)
      : nDim_(mi.size() == 0 ? 0 : mi[0].nDim()), nMI_(mi.size()), data_(nMI_ * nDim_) {
    for (size_t i = 0; i < mi.size(); i++) {
      setMI(i, mi[i]);
    }
  }

  /**
   * @brief Constructs an @c MIVec by copying a sequence of raw vectors.
   *
   * The dimensionality is inferred from the first vector. All vectors must
   * share that dimensionality.
   *
   * @param mi Source vector of raw multi-indices.
   */
  MIVec(const std::vector<std::vector<T>>& mi)
      : nDim_(mi.size() == 0 ? 0 : mi[0].size()), nMI_(mi.size()), data_(nMI_ * nDim_) {
    for (size_t i = 0; i < mi.size(); i++) {
      setMI(i, mi[i]);
    }
  }

  /**
   * @brief Constructs an @c MIVec from a brace-enclosed list of multi-indices.
   * @param initList Initializer list of multi-indices (all of the same dimensionality).
   */
  MIVec(const std::initializer_list<MI<T>> initList)
      : nDim_(initList.size() == 0 ? 0 : initList.begin()->nDim()),
        nMI_(initList.size()),
        data_(nMI_ * nDim_) {
    size_t idx = 0;
    for (const MI<T>& mi : initList) {
      setMI(idx++, mi);
    }
  }

  /**
   * @brief Constructs an @c MIVec holding a copy of the viewed multi-indices (e.g. of
   * @c SparseGridBase::getTensorGridMIs).
   * @param view Multi-indices to copy.
   */
  explicit MIVec(const MIVecView<T> view)
      : nDim_(view.nDim()),
        nMI_(view.nMI()),
        data_(view.data(), view.data() + view.nMI() * view.nDim()) {}

#ifndef SWIG
  /// @brief Copy constructor.
  MIVec(const MIVec& other) = default;

  /**
   * @brief Move constructor: takes over the multi-indices; @p other is left empty (same
   * dimensionality, no multi-indices).
   */
  MIVec(MIVec&& other) noexcept
      : nDim_(other.nDim_), nMI_(other.nMI_), data_(std::move(other.data_)) {
    other.resetAfterMove();
  }

  /// @brief Copy assignment.
  MIVec& operator=(const MIVec& other) = default;

  /// @brief Move assignment; same semantics as the move constructor.
  MIVec& operator=(MIVec&& other) noexcept {
    if (this != &other) {
      nDim_ = other.nDim_;
      nMI_ = other.nMI_;
      data_ = std::move(other.data_);
      other.resetAfterMove();
    }
    return *this;
  }

  ~MIVec() = default;
#endif

  /*****
  Getter
  *****/
  /// @brief Returns the dimensionality of every stored multi-index.
  size_t nDim() const noexcept { return nDim_; }
  /// @brief Returns the number of stored multi-indices.
  size_t nMI() const noexcept { return nMI_; }

  /// @brief Read-only pointer to the underlying flat AoS storage.
  const T* data() const noexcept { return data_.data(); }

  /**
   * @brief Read-only access to a single component of a stored multi-index.
   * @param miIdx Index of the multi-index (0-based).
   * @param dim   Dimension within that multi-index.
   * @return Value of the @p dim -th component of the @p miIdx -th multi-index.
   */
  T operator()(size_t miIdx, size_t dim) const noexcept {
    assert(miIdx < nMI_ && dim < nDim_);
    return data_[miIdx * nDim_ + dim];
  }

  /**
   * @brief Mutable access to a single component.
   * @param miIdx Index of the multi-index.
   * @param dim   Dimension within that multi-index.
   * @return Reference to the addressed component.
   */
  T& operator()(size_t miIdx, size_t dim) noexcept {
    assert(miIdx < nMI_ && dim < nDim_);
    return data_[miIdx * nDim_ + dim];
  }

#ifndef SWIG
  /// @brief Returns the number of stored multi-indices (alias of @ref nMI()).
  size_t size() const noexcept { return nMI_; }
  /// @brief Returns @c true iff no multi-index is stored.
  bool empty() const noexcept { return nMI_ == 0; }

  /// @brief Mutable pointer to the underlying flat AoS storage.
  T* data() noexcept { return data_.data(); }

  /**
   * @brief Read-only view of the @p miIdx -th stored multi-index.
   * @param miIdx Index of the multi-index.
   * @return Non-owning view; no @c MI is created.
   */
  MIView<T> operator[](const size_t miIdx) const noexcept {
    assert(miIdx < nMI_);
    return MIView<T>(data_.data() + miIdx * nDim_, nDim_);
  }

  /**
   * @brief Mutable proxy to the @p miIdx -th stored multi-index.
   * @param miIdx Index of the multi-index.
   * @return Proxy; assigning to it overwrites the stored multi-index (e.g. @c vec[dest] =
   * @c vec[src] copies one stored multi-index onto another).
   */
  MIRef<T> operator[](const size_t miIdx) noexcept {
    assert(miIdx < nMI_);
    return MIRef<T>(data_.data() + miIdx * nDim_, nDim_);
  }

  /// @brief Read-only view of the first multi-index.
  MIView<T> front() const noexcept { return (*this)[0]; }
  /// @brief Mutable proxy to the first multi-index.
  MIRef<T> front() noexcept { return (*this)[0]; }
  /// @brief Read-only view of the last multi-index.
  MIView<T> back() const noexcept { return (*this)[nMI_ - 1]; }
  /// @brief Mutable proxy to the last multi-index.
  MIRef<T> back() noexcept { return (*this)[nMI_ - 1]; }

  /**
   * @brief Read-only, non-owning view of all stored multi-indices.
   *
   * Views of sub-ranges are obtained from it in constant time, e.g.
   * @c getView().first(n) for the first @c n multi-indices. Creating a view
   * neither allocates nor copies multi-indices.
   *
   * @return View of the stored multi-indices. It is invalidated like an
   * iterator and must not outlive this container.
   */
  MIVecView<T> getView() const noexcept { return MIVecView<T>(data_.data(), nDim_, nMI_); }

  /*******
  Iterator
  *******/
  /// @brief Mutable iterator to the first multi-index.
  iterator begin() noexcept { return iterator(data_.data(), nDim_, 0); }
  /// @brief Mutable iterator past the last multi-index.
  iterator end() noexcept {
    return iterator(data_.data(), nDim_, static_cast<difference_type>(nMI_));
  }
  /// @brief Const iterator to the first multi-index.
  const_iterator begin() const noexcept { return const_iterator(data_.data(), nDim_, 0); }
  /// @brief Const iterator past the last multi-index.
  const_iterator end() const noexcept {
    return const_iterator(data_.data(), nDim_, static_cast<difference_type>(nMI_));
  }
  /// @brief Const iterator to the first multi-index.
  const_iterator cbegin() const noexcept { return begin(); }
  /// @brief Const iterator past the last multi-index.
  const_iterator cend() const noexcept { return end(); }

  /// @brief Mutable reverse iterator to the last multi-index.
  reverse_iterator rbegin() noexcept { return reverse_iterator(end()); }
  /// @brief Mutable reverse iterator before the first multi-index.
  reverse_iterator rend() noexcept { return reverse_iterator(begin()); }
  /// @brief Const reverse iterator to the last multi-index.
  const_reverse_iterator rbegin() const noexcept { return const_reverse_iterator(end()); }
  /// @brief Const reverse iterator before the first multi-index.
  const_reverse_iterator rend() const noexcept { return const_reverse_iterator(begin()); }
  /// @brief Const reverse iterator to the last multi-index.
  const_reverse_iterator crbegin() const noexcept { return rbegin(); }
  /// @brief Const reverse iterator before the first multi-index.
  const_reverse_iterator crend() const noexcept { return rend(); }
#endif

  /*****
  Setter
  *****/
  /**
   * @brief Overwrites the @p idx -th stored multi-index with @p mi.
   *
   * @param idx Index of the multi-index slot to overwrite.
   * @param mi  New multi-index. Must have @c nDim_ entries.
   */
  void setMI(const size_t idx, const MI<T>& mi) { setMIImpl(idx, mi.data(), mi.size()); }

  /**
   * @brief Overwrites the @p idx -th stored multi-index with a raw vector.
   *
   * @param idx Index of the multi-index slot to overwrite.
   * @param mi  New multi-index. Must have @c nDim_ entries.
   */
  void setMI(const size_t idx, const std::vector<T>& mi) { setMIImpl(idx, mi.data(), mi.size()); }

#ifndef SWIG
  /**
   * @brief Overwrites the @p idx -th stored multi-index with the entries of a
   * view (@c MIView or @c MIRef), e.g. an element of another @c MIVec.
   *
   * @param idx Index of the multi-index slot to overwrite.
   * @param mi  View of the new multi-index. Must have @c nDim_ entries.
   */
  template <typename View, typename std::enable_if<
                               tools::mi_view::MITypeTraits<View>::IsView::value, int>::type = 0>
  void setMI(const size_t idx, const View& mi) {
    const MIView<T> view(mi);
    setMIImpl(idx, view.data(), view.size());
  }
#endif

#ifndef SWIG
  /**
   * @brief Appends a copy of @p mi (an @c MI, @c MIView or @c MIRef).
   *
   * @p mi may refer to an element of this container.
   *
   * @param mi Multi-index to append. Must have @c nDim_ entries.
   */
  void push_back(const MIView<T> mi) {
    assert(mi.size() == nDim_);

    const size_t oldSize = data_.size();
    const T* const storage = data_.data();
    const std::less<const T*> before;

    if (nDim_ > 0 && !before(mi.data(), storage) && before(mi.data(), storage + oldSize)) {
      // mi refers to an element of this container, which growing data_ may reallocate.
      const size_t offset = static_cast<size_t>(mi.data() - storage);
      data_.resize(oldSize + nDim_);
      std::copy_n(data_.data() + offset, nDim_, data_.data() + oldSize);
    } else {
      data_.insert(data_.end(), mi.data(), mi.data() + nDim_);
    }
    nMI_++;
  }

  /// @brief Removes the last multi-index.
  void pop_back() {
    assert(nMI_ > 0);
    nMI_--;
    data_.resize(nMI_ * nDim_);
  }

  /**
   * @brief Removes the multi-indices in @c [first,last).
   *
   * @param first Iterator to the first multi-index to remove.
   * @param last  Iterator past the last multi-index to remove.
   * @return Iterator to the multi-index that followed the removed ones.
   */
  iterator erase(const const_iterator first, const const_iterator last) {
    assert(first.base() == data_.data() && last.base() == data_.data());
    assert(0 <= first.index() && first.index() <= last.index() &&
           static_cast<size_t>(last.index()) <= nMI_);

    const size_t firstIdx = static_cast<size_t>(first.index());
    const size_t lastIdx = static_cast<size_t>(last.index());
    data_.erase(data_.begin() + static_cast<difference_type>(firstIdx * nDim_),
                data_.begin() + static_cast<difference_type>(lastIdx * nDim_));
    nMI_ -= lastIdx - firstIdx;

    return iterator(data_.data(), nDim_, first.index());
  }

  /**
   * @brief Removes the multi-index at @p pos.
   *
   * @param pos Iterator to the multi-index to remove.
   * @return Iterator to the multi-index that followed the removed one.
   */
  iterator erase(const const_iterator pos) { return erase(pos, pos + 1); }

  /// @brief Removes all multi-indices; the dimensionality is kept.
  void clear() noexcept {
    nMI_ = 0;
    data_.clear();
  }

  /// @brief Swaps the contents of this container and @p other.
  void swap(MIVec& other) noexcept {
    std::swap(nDim_, other.nDim_);
    std::swap(nMI_, other.nMI_);
    data_.swap(other.data_);
  }

  /// @brief Swaps the contents of @p a and @p b (see @ref swap(MIVec&)).
  friend void swap(MIVec& a, MIVec& b) noexcept { a.swap(b); }

  /**
   * @brief Sequence equality: the same dimensionality, the same number of multi-indices and the
   * same multi-indices in the same order (like @c std::vector).
   *
   * Unlike the comparisons of @c MI, different dimensionalities compare unequal instead of
   * throwing. Set semantics (order, duplicates) are not considered; for "the same downwards
   * closure" compare the closures: @c MIDownwardsClosure::sameSet. @c operator!= is its C++20
   * rewrite.
   */
  friend bool operator==(const MIVec& a, const MIVec& b) noexcept {
    return a.nDim_ == b.nDim_ && a.nMI_ == b.nMI_ && a.data_ == b.data_;
  }
#endif

  /**************
  Size operations
  **************/
  /**
   * @brief Resizes the container to hold @p nMI multi-indices.
   *
   * Existing entries with index @c <nMI are preserved. Newly added slots
   * are default-initialized.
   *
   * @param nMI New number of multi-indices.
   */
  void resize(const size_t nMI) {
    nMI_ = nMI;
    data_.resize(nMI * nDim_);
  }

#ifndef SWIG
  /**
   * @brief Reserves storage for at least @p nMI multi-indices.
   * @param nMI Number of multi-indices to reserve storage for.
   */
  void reserve(const size_t nMI) { data_.reserve(nMI * nDim_); }
#endif

  /// @brief Releases unused capacity from the underlying storage.
  void shrink_to_fit() { data_.shrink_to_fit(); }

  /**
   * @brief Returns whether the stored multi-indices are downwards closed (see
   * @c MIVecView::isDownwardsClosed; duplicates allowed).
   */
  bool isDownwardsClosed() const { return getView().isDownwardsClosed(); }

 private:
  size_t nDim_;  ///< Dimensionality of every stored multi-index.
  size_t nMI_;   ///< Number of stored multi-indices.

  /**
   * @brief Flat AoS storage: entry at multi-index @p i and dimension @p d
   * lives at @c data_[i * nDim_ + d]. Invariant: @c data_.size() == nMI_ * nDim_.
   */
  std::vector<T> data_;  // AoS: [idx][dim]

  /// @brief Leaves a moved-from object empty.
  void resetAfterMove() noexcept {
    nMI_ = 0;
    data_.clear();
  }

  /// @brief Copies @p size entries from @p src into slot @p idx (see @ref setMI).
  void setMIImpl(const size_t idx, const T* const src, const size_t size) {
    assert(idx < nMI_ && size == nDim_);
    std::copy_n(src, std::min(size, nDim_), data_.data() + idx * nDim_);
  }
};

#ifndef SWIG
/*************************************************************
Compile-time checks of the iterator and range properties.
Regressions of the proxy machinery fail here instead of in
algorithm instantiations deep inside the standard library.
*************************************************************/
static_assert(std::is_same<std::iterator_traits<MIVec<unsigned int>::iterator>::iterator_category,
                           std::random_access_iterator_tag>::value,
              "MIVec::iterator must dispatch to random-access algorithm implementations");
static_assert(
    std::is_same<std::iterator_traits<MIVec<unsigned int>::const_iterator>::iterator_category,
                 std::random_access_iterator_tag>::value,
    "MIVec::const_iterator must dispatch to random-access algorithm implementations");
static_assert(std::is_same<std::iterator_traits<MIVec<unsigned int>::iterator>::value_type,
                           MI<unsigned int>>::value,
              "The value_type of MIVec::iterator must be the owning MI");
static_assert(std::is_same<std::iterator_traits<MIVec<unsigned int>::iterator>::reference,
                           MIRef<unsigned int>>::value,
              "The reference of MIVec::iterator must be the proxy MIRef");
static_assert(std::is_convertible<MIRef<unsigned int>, MI<unsigned int>>::value,
              "Classic algorithms create value_type temporaries from dereferenced iterators");
static_assert(std::is_convertible<MIRef<unsigned int>, MIView<unsigned int>>::value &&
                  std::is_convertible<const MI<unsigned int>&, MIView<unsigned int>>::value,
              "MIView must be constructible from every multi-index type");

#if defined(__cpp_lib_ranges)
static_assert(std::random_access_iterator<MIVec<unsigned int>::iterator>);
static_assert(std::random_access_iterator<MIVec<unsigned int>::const_iterator>);
static_assert(std::same_as<std::iter_value_t<MIVec<unsigned int>::iterator>, MI<unsigned int>>);
static_assert(
    std::same_as<std::iter_reference_t<MIVec<unsigned int>::iterator>, MIRef<unsigned int>>);
static_assert(std::same_as<std::iter_common_reference_t<MIVec<unsigned int>::iterator>,
                           MIView<unsigned int>>);
static_assert(std::indirectly_writable<MIVec<unsigned int>::iterator, MI<unsigned int>>);
static_assert(std::indirectly_writable<MIVec<unsigned int>::iterator, const MI<unsigned int>&>);
static_assert(std::indirectly_writable<MIVec<unsigned int>::iterator, MIRef<unsigned int>>);
static_assert(std::indirectly_writable<MIVec<unsigned int>::iterator, MIView<unsigned int>>);
static_assert(!std::indirectly_writable<MIVec<unsigned int>::const_iterator, MI<unsigned int>>);
static_assert(std::indirectly_swappable<MIVec<unsigned int>::iterator>);
static_assert(std::permutable<MIVec<unsigned int>::iterator>);
static_assert(std::sortable<MIVec<unsigned int>::iterator, MILexLess>);
static_assert(std::ranges::random_access_range<MIVec<unsigned int>>);
static_assert(std::ranges::random_access_range<const MIVec<unsigned int>>);
static_assert(std::ranges::sized_range<MIVec<unsigned int>>);
static_assert(std::ranges::common_range<MIVec<unsigned int>>);
static_assert(std::equality_comparable_with<MIRef<unsigned int>, MI<unsigned int>>);
static_assert(std::equality_comparable_with<MIView<unsigned int>, MIRef<unsigned int>>);
#endif
#endif

}  // namespace combigrid
}  // namespace sgpp
