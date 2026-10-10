#ifndef EFFECT_COMMON_RING_ARRAY_HPP
#define EFFECT_COMMON_RING_ARRAY_HPP

#include <algorithm>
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
    RingArray(size_t extent) : m_data(extent), m_extent{extent} {}

    T* begin() { return m_data.begin(); }
    T* end() { return m_data.end(); }
    const T* begin() const { return m_data.begin(); }
    const T* end() const { return m_data.end(); }

    void insert(size_t index, T value);
    T& at(size_t index);
    const T& at(size_t index) const;

    T& operator[](size_t index);
    const T& operator[](size_t index) const;

  private:
    std::vector<T> m_data{};
    size_t m_extent{};
};

template <typename T> void RingArray<T>::insert(size_t index, T value) {
    m_data.at(index % m_extent) = std::move(value);
}

template <typename T> T& RingArray<T>::at(size_t index) {
    return m_data.at(index % m_extent);
}

template <typename T> const T& RingArray<T>::at(size_t index) const {
    return m_data.at(index % m_extent);
}

template <typename T> T& RingArray<T>::operator[](size_t index) {
    return m_data[index % m_extent];
}

template <typename T> const T& RingArray<T>::operator[](size_t index) const {
    return m_data[index % m_extent];
}

} // namespace effect::common

#endif
