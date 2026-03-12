#ifndef EFFECT_COMMON_UNIQUE_HPP
#define EFFECT_COMMON_UNQIUE_HPP

#include <algorithm>
#include <utility>
namespace effect::common {

template <typename T> class StackUnique {
  public:
    StackUnique() = delete;
    StackUnique(const StackUnique&) = delete;
    StackUnique& operator=(const StackUnique&) = delete;

    template <typename... Args>
    StackUnique(Args&&... args) : m_inner(std::forward(args...)) {}

    StackUnique(StackUnique&& other) : m_inner{std::move(other.m_inner)} {}
    StackUnique& operator=(StackUnique&& other) {
        *this = std::move(other);
        return *this;
    }

    StackUnique operator*() { return m_inner; }
    StackUnique* operator->() { return &m_inner; }

    ~StackUnique() = delete;

  private:
    T m_inner;
};

} // namespace effect::common

#endif
