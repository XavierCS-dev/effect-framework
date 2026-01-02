#ifndef EFFECT_EFFECT_GEN_VEC_H
#define EFFECT_EFFECT_GEN_VEC_H

#include <cstdint>
#include <deque>
#include <functional>
#include <optional>
#include <tuple>
#include <utility>
#include <vector>
namespace effect {

template <typename T> struct GenEntry {
    GenEntry<T>() = default;
    GenEntry<T>(T&& value, uint32_t gen)
        : entry{std::forward<T>(value)}, generation{gen} {}

    template <typename... Args>
    GenEntry<T>(Args&&... args, uint32_t gen)
        : entry{std::forward<Args>(args)...}, generation{gen} {}
    T entry;
    uint32_t generation;
};

struct GenIndex {
    size_t index;
    uint32_t generation;
};

template <typename T> class GenVec {
  public:
    [[nodiscard]]
    GenIndex insert(T value);
    template <typename... Args>
    [[nodiscard]]
    GenIndex emplace(Args&&... args);
    [[nodiscard]] std::optional<std::reference_wrapper<T>> get(GenIndex index);
    std::optional<T> pop(GenIndex index);
    std::vector<std::optional<GenEntry<T>>> reset();
    std::vector<std::optional<GenEntry<T>>> clear();
    bool contains(GenIndex index);

  private:
    std::vector<std::optional<GenEntry<T>>> m_entries{};
    std::vector<GenIndex> m_free_indices{};
};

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
        m_entries[index.index].emplace(std::move(value), index.generation);
        return index;
    }
    auto index = m_entries.size();
    m_entries.emplace_back(std::in_place, std::move(value), 0);
    return {index, 0};
}

/*
template <typename T>
template <typename... Args>
GenIndex GenVec<T>::emplace(Args&&... args) {
    if (m_free_indices.size() > 0) {
        auto index = m_free_indices.back();
        index.generation += 1;
        m_free_indices.pop_back();
        m_entries[index.index].emplace(
            std::in_place, std::forward<Args>(args)..., index.generation);
        return index;
    }
    auto index = m_entries.size();
    m_entries.emplace_back(std::in_place, std::forward<Args>(args)..., 0);
    return {index, 0};
}
*/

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

} // namespace effect

#endif
