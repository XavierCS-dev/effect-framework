#ifndef EFFECT_COMMON_ID_GEN_HPP
#define EFFECT_COMMON_ID_GEN_HPP

#include <concepts>
#include <cstdint>
#include <optional>
#include <set>
#include <span>
#include <vector>
namespace effect::common {

template <std::unsigned_integral T> class IdGenerator {
  public:
    IdGenerator() {}
    std::optional<T> next_id();
    // if succeeds, returns true, if fails, returns false
    bool free_id(T id);

  private:
    bool contains(std::span<T> array, uint64_t target);

    std::vector<T> m_free_ids{};
    T m_next_id{};
};

// Basic linear search for now, will improve later
template <std::unsigned_integral T>
bool IdGenerator<T>::contains(std::span<T> array, uint64_t target) {
    for (auto& item : array) {
        if (item == target) {
            return true;
        }
    }
    return false;
}

template <std::unsigned_integral T> std::optional<T> IdGenerator<T>::next_id() {
    if (m_free_ids.empty()) {
        if (auto id = m_next_id++; m_next_id != 0) {
            return id;
        }
        return std::nullopt;
    }

    auto id = m_free_ids.back();
    m_free_ids.pop_back();
    return id;
}

template <std::unsigned_integral T> bool IdGenerator<T>::free_id(T id) {
    if (id >= m_next_id) {
        return false;
    } else if (contains(m_free_ids, id)) {
        return false;
    }

    m_free_ids.emplace_back(id);
    return true;
}

} // namespace effect::common

#endif
