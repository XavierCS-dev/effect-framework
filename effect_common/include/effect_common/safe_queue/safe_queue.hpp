#ifndef EFFECT_COMMON_SAFE_QUEUE_HPP
#define EFFECT_COMMON_SAFE_QUEUE_HPP

#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <shared_mutex>

namespace effect::common {

template <typename T> class SafeQueue {
  public:
    void push_back(T data);
    T pop_front();

    // Copying the references inside these functions elsewhere will result in
    // UB..
    void iter(std::function<void(T& data)> function);
    void iter(std::function<void(const T& data)> function);
    /// Iter + clear
    void consume(std::function<void(T& data)> function);

    void clear();
    void swap(SafeQueue<T>& other);
    void swap(std::deque<T>& other);

  private:
    std::shared_mutex m_mutex{};
    std::deque<T> m_queue{};
};

template <typename T> void SafeQueue<T>::push_back(T data) {
    std::unique_lock<std::shared_mutex> lock{m_mutex};
    m_queue.push_back(data);
}

template <typename T> T SafeQueue<T>::pop_front() {
    std::unique_lock<std::shared_mutex> lock{m_mutex};
    T data = std::move(m_queue.front());
    m_queue.pop_front();
    return data;
}

template <typename T>
void SafeQueue<T>::iter(std::function<void(T& data)> function) {
    std::unique_lock<std::shared_mutex> lock{m_mutex};
    for (auto& data : m_queue) {
        function(data);
    }
}

template <typename T>
void SafeQueue<T>::consume(std::function<void(T& data)> function) {
    std::unique_lock<std::shared_mutex> lock{m_mutex};
    for (auto& data : m_queue) {
        function(data);
    }
    m_queue.clear();
}

template <typename T>
void SafeQueue<T>::iter(std::function<void(const T& data)> function) {
    std::shared_lock<std::shared_mutex> lock{m_mutex};
    for (auto& data : m_queue) {
        function(data);
    }
}

template <typename T> void SafeQueue<T>::clear() {
    std::unique_lock<std::shared_mutex> lock{m_mutex};
    m_queue.clear();
}

template <typename T> void SafeQueue<T>::swap(SafeQueue<T>& other) {
    std::unique_lock<std::shared_mutex> lock{m_mutex};
    std::unique_lock<std::shared_mutex> other_lock{other.m_mutex};
    std::swap(m_queue, other.m_queue);
}

template <typename T> void SafeQueue<T>::swap(std::deque<T>& other) {
    std::unique_lock<std::shared_mutex> lock{m_mutex};
    std::swap(m_queue, other);
}

template <typename T> void swap(SafeQueue<T>& lhs, SafeQueue<T>& rhs) {
    lhs.swap(rhs);
}

template <typename T> void swap(SafeQueue<T>& lhs, std::deque<T>& rhs) {
    lhs.swap(rhs);
}

} // namespace effect::common
#endif
