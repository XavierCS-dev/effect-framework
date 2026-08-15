#ifndef EFFECT_COMMON_UNIQUE_HPP
#define EFFECT_COMMON_UNIQUE_HPP

#include <algorithm>
#include <optional>
#include <utility>
namespace effect::common {

template <typename T> class Exclusive;
template <typename T, typename... Args>
Exclusive<T> make_exclusive(Args&&... args);

template <typename T> class Exclusive {
  public:
    Exclusive() = delete;
    Exclusive(const Exclusive&) = delete;
    Exclusive& operator=(const Exclusive&) = delete;

    Exclusive(Exclusive&& other) : m_inner{std::move(other.m_inner)} {
        other.m_alive = false;
    }

    Exclusive& operator=(Exclusive&& other) {
        *this = std::swap(other);
        return *this;
    }

    T& operator*() { return m_inner; }
    T* operator->() { return &m_inner; }

    std::optional<T&> get() {
        if (m_alive) {
            return m_inner;
        } else {
            return std::nullopt;
        }
    }

    T&& release() {
        m_alive = false;
        return std::move(m_inner);
    }

    ~Exclusive() = default;

  private:
    template <typename... Args>
    Exclusive(Args&&... args) : m_inner(std::forward<Args...>(args...)) {}
    template <typename I, typename... Args>
    friend Exclusive<I> effect::common::make_exclusive(Args&&... args);

    T m_inner;
    bool m_alive{true};
};

template <typename T, typename... Args>
Exclusive<T> make_exclusive(Args&&... args) {
    return Exclusive<T>(std::forward<Args...>(args...));
}

} // namespace effect::common

#endif
