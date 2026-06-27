#ifndef EFFECT_COMMON_SPARSE_SET_HPP
#define EFFECT_COMMON_SPARSE_SET_HPP

#include "effect_common/debug/logger.hpp"
#include "effect_common/gen_vec/gen_vec.hpp"
#include <concepts>
#include <cstddef>
#include <format>
#include <optional>
#include <utility>

namespace effect::common {

template <typename T>
concept SparseElement = std::movable<T>;
using SparseIndex = GenIndex;

template <SparseElement T> class SparseSet {
  public:
    SparseSet() {}

    [[nodiscard]]
    GenIndex insert(T&& item);
    void erase(size_t dense_index);
    void erase(GenIndex sparse_index);
    void clear();
    size_t size() { return m_dense_vec.size(); }
    bool empty() { return m_dense_vec.empty(); }
    std::span<T> dense() { return m_dense_vec; }
    T* begin() { return m_dense_vec.data(); };
    T* end() { return m_dense_vec.data() + m_dense_vec.size(); };
    const T* begin() const { return m_dense_vec.data(); }
    const T* end() const { return m_dense_vec.data() + m_dense_vec.size(); };

    SparseIndex sparse_idx(size_t dense_idx) {
        return m_reverse_map.at(dense_idx);
    }
    size_t dense_idx(SparseIndex sparse_idx) {
        return m_sparse_vec.get(sparse_idx).value();
    }

  private:
    GenVec<size_t> m_sparse_vec{};
    std::vector<SparseIndex> m_reverse_map{};
    std::vector<T> m_dense_vec{};
};

template <SparseElement T> SparseIndex SparseSet<T>::insert(T&& item) {
    m_dense_vec.emplace_back(std::forward<T>(item));
    auto idx = m_sparse_vec.insert(m_dense_vec.size() - 1);
    m_reverse_map.push_back(idx);
    return idx;
}

template <SparseElement T> void SparseSet<T>::erase(size_t dense_index) {
    [[unlikely]]
    if (dense_index >= m_dense_vec.size()) {
        effect::log_err(std::format("Invalid dense index: {}", dense_index),
                        std::source_location::current(), true);
    } else if ((m_dense_vec.size() - 1) == dense_index) {
        auto idx = m_reverse_map.back();
        m_sparse_vec.pop(idx);
        m_dense_vec.pop_back();
        m_reverse_map.pop_back();
    } else {
        auto idx = m_reverse_map[dense_index];
        m_sparse_vec.pop(idx);
        m_dense_vec[dense_index] = std::move(m_dense_vec.back());
        auto nidx = m_reverse_map.back();
        m_sparse_vec.get(nidx)->get() = dense_index;
        m_reverse_map[dense_index] = nidx;
        m_reverse_map.pop_back();
        m_dense_vec.pop_back();
    }
}

template <SparseElement T> void SparseSet<T>::erase(SparseIndex sparse_index) {
    if (!m_sparse_vec.contains(sparse_index)) {
        effect::log_err(std::format("Invalid sparse index: idx: {}, gen: {}",
                                    sparse_index.index,
                                    sparse_index.generation),
                        std::source_location::current(), true);
    } else {
        auto dense_idx = m_sparse_vec.get(sparse_index)->get();
        erase(dense_idx);
    }
}

template <SparseElement T> void SparseSet<T>::clear() {
    m_sparse_vec.clear();
    m_reverse_map.clear();
    m_dense_vec.clear();
}

} // namespace effect::common

#endif
