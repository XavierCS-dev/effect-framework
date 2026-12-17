#ifndef EFFECT_COMMON_ID_GEN_HPP
#define EFFECT_COMMON_ID_GEN_HPP

#include <cstdint>
#include <set>
#include <span>
#include <vector>
namespace effect::common {

template <typename T> class IdGenerator {
  public:
    IdGenerator() {}
    T next_id();
    // if succeeds, returns true, if fails, returns false
    bool free_id(T id);

  private:
    bool contains(std::span<T> array, uint64_t target);

    std::vector<T> m_free_ids{};
    uint64_t m_next_id{};
};

// Basic linear search for now, will improve later
template <typename T>
bool IdGenerator<T>::contains(std::span<T> array, uint64_t target) {
    for (auto& item : array) {
        if (item == target) {
            return true;
        }
    }
    return false;
}

template <typename T> T IdGenerator<T>::next_id() {
    if (m_free_ids.empty()) {
        return m_next_id++;
    }

    auto id = m_free_ids.back();
    m_free_ids.pop_back();
    return id;
}

template <typename T> bool IdGenerator<T>::free_id(T id) {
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
