#ifndef EFFECT_EFFECT_GEN_VEC_H
#define EFFECT_EFFECT_GEN_VEC_H

#include <cstdint>
#include <deque>
#include <functional>
#include <optional>
#include <vector>
namespace effect {

template <typename T> struct GenEntry {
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
    [[nodiscard]]
    std::optional<std::reference_wrapper<T>> get(GenIndex index);
    std::optional<T> pop(GenIndex index);
    std::vector<std::optional<GenEntry<T>>> reset();
    std::vector<std::optional<GenEntry<T>>> clear();
    bool contains(GenIndex index);

  private:
    std::vector<std::optional<GenEntry<T>>> m_entries{};
    std::vector<GenIndex> m_free_indices{};
};

} // namespace effect

#endif
