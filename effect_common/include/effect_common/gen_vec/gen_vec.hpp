#ifndef EFFECT_COMMON_GEN_VEC_HPP
#define EFFECT_COMMON_GEN_VEC_HPP

#include "effect_common/common.h"
#include <algorithm>
#include <cstdint>
#include <deque>
#include <functional>
#include <optional>
#include <utility>
#include <vector>

namespace effect::common {

template <typename T> struct GenEntry {
    T entry;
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

template <typename T> class GenVec {
  public:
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
    std::vector<GenEntry<T>*> valid();
    void clear();
    bool contains(GenIndex index) const;

    GenEntry<T>* begin() { return m_entries.data(); }
    GenEntry<T>* end() { return m_entries.data() + m_entries.size(); }
    const GenEntry<T>* begin() const { return m_entries.data(); }
    const GenEntry<T>* end() const {
        return m_entries.data() + m_entries.size();
    }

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
    if (entry.generation == index.generation) {
        return entry.entry;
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
    if (entry.generation == index.generation) {
        m_free_indices.push_back(index);
        ++entry.generation;
        return std::optional(std::move(entry.entry));
    }
    return std::nullopt;
}

template <typename T> bool GenVec<T>::contains(GenIndex index) const {
    if (index.index > m_entries.size()) {
        return false;
    }
    auto& entry = m_entries[index.index];
    if (entry.generation == index.generation) {
        return true;
    }
    return false;
}

template <typename T> void GenVec<T>::reserve(uint32_t count) {
    m_entries.reserve(count);
}

template <typename T> std::vector<GenEntry<T>*> GenVec<T>::valid() {
    std::vector<GenEntry<T>*> valid_entries{};
    for (uint32_t i = 0; i < m_entries.size(); ++i) {
        bool valid = true;
        for (auto& free_index : m_free_indices) {
            if (i == free_index.index) {
                valid = false;
                break;
            }
        }
        if (valid) {
            valid_entries.push_back(&m_entries[i]);
        }
    }
    return valid_entries;
}

} // namespace effect::common

#endif
