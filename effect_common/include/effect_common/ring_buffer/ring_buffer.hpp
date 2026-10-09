#ifndef EFFECT_COMMON_RING_BUFFER_HPP
#define EFFECT_COMMON_RING_BUFFER_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <vector>
namespace effect::common {

/// Ring Buffer based on std::vector, with std::array semantics. That is, every
/// slot is considered valid and active, so it is important to ensure T is
/// default constructible to a value that makes sense.
template <typename T> class RingBuffer {
  public:
    static_assert(std::is_default_constructible<T>());
    RingBuffer(size_t extent) : m_data(extent), m_extent{extent} {}

    T* begin() { return m_data.begin(); }
    T* end() { return m_data.end(); }
    const T* begin() const { return m_data.begin(); }
    const T* end() const { return m_data.end(); }

    void insert(size_t index, T value);
    T& at(size_t index);
    const T& at(size_t index) const;

    T& operator[](size_t index);
    const T& operator[](size_t index) const;

    void resize(size_t new_size);

  private:
    std::vector<T> m_data{};
    size_t m_extent{};
};

template <typename T> void RingBuffer<T>::insert(size_t index, T value) {
    m_data.at(index % m_extent) = std::move(value);
}

template <typename T> T& RingBuffer<T>::at(size_t index) {
    return m_data.at(index % m_extent);
}

template <typename T> const T& RingBuffer<T>::at(size_t index) const {
    return m_data.at(index % m_extent);
}

template <typename T> T& RingBuffer<T>::operator[](size_t index) {
    return m_data[index % m_extent];
}

template <typename T> const T& RingBuffer<T>::operator[](size_t index) const {
    return m_data[index % m_extent];
}

template <typename T> void RingBuffer<T>::resize(size_t new_size) {
    m_data.resize(new_size);
    m_extent = new_size;
}

} // namespace effect::common

#endif
