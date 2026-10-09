#ifndef EFFECT_COMMON_RING_VECTOR_HPP
#define EFFECT_COMMON_RING_VECTOR_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <vector>
namespace effect::common {

/// Ring Buffer based on std::vector, with std::array semantics. That is, every
/// slot is considered valid and active, so it is important to ensure T is
/// default constructible to a value that makes sense.
template <typename T, size_t Extent> class RingVector {
  public:
    static_assert(std::is_default_constructible<T>());
    RingVector() : m_data(Extent) {}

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
};

template <typename T, size_t Extent>
void RingVector<T, Extent>::insert(size_t index, T value) {
    m_data.at(index % Extent) = std::move(value);
}

template <typename T, size_t Extent>
T& RingVector<T, Extent>::at(size_t index) {
    return m_data.at(index % Extent);
}

template <typename T, size_t Extent>
const T& RingVector<T, Extent>::at(size_t index) const {
    return m_data.at(index % Extent);
}

template <typename T, size_t Extent>
T& RingVector<T, Extent>::operator[](size_t index) {
    return m_data[index % Extent];
}

template <typename T, size_t Extent>
const T& RingVector<T, Extent>::operator[](size_t index) const {
    return m_data[index % Extent];
}

} // namespace effect::common

#endif
