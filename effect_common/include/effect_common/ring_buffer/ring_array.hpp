#ifndef EFFECT_COMMON_RING_ARRAY_HPP
#define EFFECT_COMMON_RING_ARRAY_HPP

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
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
    size_t extent() { return m_extent; }

    RingArray(size_t extent) : m_data(extent), m_extent{extent} {}

    T* begin() { return m_data.begin(); }
    T* end() { return m_data.end(); }
    const T* begin() const { return m_data.begin(); }
    const T* end() const { return m_data.end(); }

    T& operator[](size_t index);
    const T& operator[](size_t index) const;
    T& operator[](std::signed_integral auto index);
    const T& operator[](std::signed_integral auto index) const;

  private:
    std::vector<T> m_data{};
    size_t m_extent{};
};

template <typename T> T& RingArray<T>::operator[](size_t index) {
    return m_data[index % m_extent];
}

template <typename T> const T& RingArray<T>::operator[](size_t index) const {
    return m_data[index % m_extent];
}

template <typename T>
T& RingArray<T>::operator[](std::signed_integral auto index) {
    return m_data[((index % m_extent) + m_extent) % m_extent];
}

template <typename T>
const T& RingArray<T>::operator[](std::signed_integral auto index) const {
    return m_data[((index % m_extent) + m_extent) % m_extent];
}

} // namespace effect::common

#endif
