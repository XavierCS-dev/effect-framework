#include "effect/gen_vec/gen_vec.h"
#include <functional>
#include <optional>
#include <vector>

using namespace effect;

template <typename T>
std::vector<std::optional<GenEntry<T>>> GenVec<T>::reset() {
    auto old_vec = std::move(m_entries);
    m_entries = std::vector<std::optional<GenEntry<T>>>{};
    m_free_indices.clear();
    return old_vec;
}

template <typename T>
std::vector<std::optional<GenEntry<T>>> GenVec<T>::clear() {
    auto old_vec = std::move(m_entries);
    for (auto i = 0; i < m_entries.size(); ++i) {
        if (m_entries[i]) {
            m_free_indices.push_back(GenIndex{i, m_entries[i]->generation});
        }
    }
    m_entries = std::vector<std::optional<GenEntry<T>>>{};
    return old_vec;
}

template <typename T>
std::optional<std::reference_wrapper<T>> GenVec<T>::get(GenIndex index) {
    if (index.index >= m_entries.size()) {
        return std::nullopt;
    }
    if (auto& entry = m_entries[index.index]) {
        if (entry->generation == index.generation) {
            return entry->entry;
        }
    }
    return std::nullopt;
}

template <typename T> GenIndex GenVec<T>::insert(T value) {
    if (m_free_indices.size() > 0) {
        // Certain IDs are naturally going to be reused more than others
        // 32 bits should be enough where stale IDs don't become an issue
        auto index = m_free_indices.back();
        index.generation += 1;
        m_free_indices.pop_back();
        m_entries[index.index] =
            std::optional(GenEntry<T>{value, index.generation});
        return index;
    }
    auto index = m_entries.size();
    m_entries.emplace_back(GenEntry<T>{value, 0});
    return {index, 0};
}

template <typename T> std::optional<T> GenVec<T>::pop(GenIndex index) {
    if (index.index >= m_entries.size()) {
        return std::nullopt;
    }
    if (auto& entry = m_entries[index.index]) {
        if (entry->generation == index.generation) {
            m_free_indices.push_back(index);
            auto value = std::optional(std::move(entry->entry));
            m_entries[index.index] = std::nullopt;
            return value;
        }
    }
    return std::nullopt;
}

template <typename T> bool GenVec<T>::contains(GenIndex index) {
    if (index.index > m_entries.size()) {
        return false;
    }
    if (auto& entry = m_entries[index.index]) {
        if (entry->generation == index.generation) {
            return true;
        }
    }
    return false;
}
