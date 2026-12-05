#ifndef EFFECT_COMMON_RING_ARRAY_HPP
#define EFFECT_COMMON_RING_ARRAY_HPP

#include <algorithm>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <print>
#include <type_traits>
#include <vector>
namespace effect::common {

/// Ring Array based on std::vector, with std::array semantics. That is, every
/// slot is considered valid and active, so it is important to ensure T is
/// default constructible to a value that makes sense. Ring Array is fixed in
/// size and has no concept of start and end. If these requirements don't fit
/// your needs, RingBuffer is more in line with a classic Ring Buffer.
template <typename T> class RingArray {
  public:
    static_assert(std::is_default_constructible<T>());
    uint32_t size() const { return static_cast<size_t>(m_extent); }

    RingArray(uint32_t extent) : m_data(extent), m_extent{extent} {}

    T* begin() { return m_data.data(); }
    T* end() { return m_data.data() + m_data.size(); }
    const T* begin() const { return m_data.data(); }
    const T* end() const { return m_data.data() + m_data.size(); }

    T& operator[](ptrdiff_t index);
    const T& operator[](ptrdiff_t index) const;

    size_t pos(ptrdiff_t idx) const {
        assert(m_extent != 0 && "Attempted to index Empty RingArray");
        return (idx % m_extent + m_extent) % m_extent;
    }

  private:
    std::vector<T> m_data{};
    ptrdiff_t m_extent{};
};

template <typename T> T& RingArray<T>::operator[](ptrdiff_t index) {
    return m_data[pos(index)];
}

template <typename T> const T& RingArray<T>::operator[](ptrdiff_t index) const {
    return m_data[pos(index)];
}

} // namespace effect::common

#endif
