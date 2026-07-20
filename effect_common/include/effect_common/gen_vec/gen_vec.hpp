#ifndef EFFECT_COMMON_GEN_VEC_HPP
#define EFFECT_COMMON_GEN_VEC_HPP

#include "VkBootstrap.h"
#include "effect_common/common.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <iterator>
#include <optional>
#include <utility>
#include <vector>

namespace effect::common {

template <typename T> struct GenEntry {
    std::optional<T> entry;
    uint32_t generation;
};

struct GenIndex {
    uint32_t index;
    uint32_t generation;
    GenIndex() {}
    GenIndex(uint32_t index, uint32_t generation)
        : index{index}, generation{generation} {}
    GenIndex(const EfeGenIndex& other)
        : index{other.index}, generation{other.generation} {}
    operator EfeGenIndex() const {
        return EfeGenIndex{.index = index, .generation = generation};
    }
};

template <typename T> class GenVecIter {
  public:
    using difference_type = std::ptrdiff_t;
    using value_type = T;
    GenVecIter(std::vector<GenEntry<T>>& entries, bool end);
    GenVecIter() = default;

    operator bool() const;
    GenVecIter<T>& operator++();
    GenVecIter<T> operator++(int);
    T& operator*() const;
    bool operator==(const GenVecIter<T>& other) const;

  private:
    std::vector<T*> m_good_entries{};
    std::vector<GenEntry<T>>* m_base_entries{nullptr};
    T** m_current{nullptr};
    size_t m_pos{0};
};

template <typename T>
GenVecIter<T>::GenVecIter(std::vector<GenEntry<T>>& entries, bool end) {
    m_base_entries = &entries;
    for (auto& entry : entries) {
        if (entry.entry) {
            m_good_entries.push_back(&*entry.entry);
        }
    }
    if (m_good_entries.empty()) {
        return;
    }
    if (end) {
        m_pos = m_good_entries.size();
        m_current = &m_good_entries[m_good_entries.size() - 1] + 1;
    } else {
        m_current = &m_good_entries[0];
    }
}

static_assert(std::forward_iterator<GenVecIter<uint32_t>>);

template <typename T> GenVecIter<T>::operator bool() const {
    if (m_pos >= m_good_entries.size()) {
        return false;
    } else {
        return true;
    }
}

template <typename T> GenVecIter<T>& GenVecIter<T>::operator++() {
    // End is one beyond the last element, so we allow iteratation to one beyond
    // the last element
    if (m_pos < m_good_entries.size()) {
        m_pos++;
        m_current++;
    }
    return *this;
}

template <typename T> GenVecIter<T> GenVecIter<T>::operator++(int) {
    auto temp = *this;
    ++*this;
    return temp;
}

template <typename T> T& GenVecIter<T>::operator*() const {
    return **m_current;
}

template <typename T>
bool GenVecIter<T>::operator==(const GenVecIter<T>& other) const {
    return m_pos == other.m_pos && m_base_entries == other.m_base_entries;
}

template <typename T> class GenVec {
  public:
    using iterator = GenVecIter<T>;

    GenVec() {}

    GenVec(GenVec&& other)
        : m_entries{std::move(other.m_entries)},
          m_free_indices{std::move(other.m_free_indices)} {}
    GenVec& operator=(GenVec&& other) {
        m_entries = std::move(other.m_entries);
        m_free_indices = std::move(other.m_free_indices);
        return *this;
    }
    GenVec(const GenVec& other) = delete;
    GenVec& operator=(const GenVec&) = delete;
    ~GenVec() = default;
    [[nodiscard]]
    GenIndex insert(T value);
    void reserve(uint32_t count);
    [[nodiscard]] std::optional<std::reference_wrapper<T>> get(GenIndex index);
    std::optional<T> pop(GenIndex index);
    void clear();
    bool contains(GenIndex index) const;

    iterator begin() { return GenVecIter<T>(m_entries, false); }
    iterator end() { return GenVecIter<T>(m_entries, true); }

  private:
    std::vector<GenEntry<T>> m_entries{};
    std::deque<GenIndex> m_free_indices{};
};

template <typename T> void GenVec<T>::clear() {
    m_entries.clear();
    m_free_indices.clear();
}

template <typename T>
std::optional<std::reference_wrapper<T>> GenVec<T>::get(GenIndex index) {
    if (index.index >= m_entries.size()) {
        return std::nullopt;
    }
    auto& entry = m_entries[index.index];
    if (auto& val = entry.entry) {
        if (entry.generation == index.generation) {
            return *val;
        }
    }
    return std::nullopt;
}

template <typename T> GenIndex GenVec<T>::insert(T value) {
    if (m_free_indices.size() > 0) {
        // Certain IDs are naturally going to be reused more than others
        // 32 bits should be enough where stale IDs don't become an issue
        auto index = m_free_indices.front();
        m_free_indices.pop_front();
        GenEntry<T> temp{std::move(value), index.generation};
        std::swap(m_entries[index.index], temp);
        return index;
    }
    m_entries.emplace_back(std::move(value), 0);
    return {static_cast<uint32_t>(m_entries.size() - 1), 0};
}

template <typename T> std::optional<T> GenVec<T>::pop(GenIndex index) {
    if (index.index >= m_entries.size()) {
        return std::nullopt;
    }
    auto& entry = m_entries[index.index];
    if (auto& val = entry.entry) {
        if (entry.generation == index.generation) {
            m_free_indices.push_back(index);
            ++entry.generation;
            auto inner = std::move(*val);
            entry.entry = std::nullopt;
            return inner;
        }
    }
    return std::nullopt;
}

template <typename T> bool GenVec<T>::contains(GenIndex index) const {
    if (index.index > m_entries.size()) {
        return false;
    }
    auto& entry = m_entries[index.index];
    if (entry.generation == index.generation && entry.entry) {
        return true;
    }
    return false;
}

template <typename T> void GenVec<T>::reserve(uint32_t count) {
    m_entries.reserve(count);
}

} // namespace effect::common

#endif
