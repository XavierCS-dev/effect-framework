#ifndef EFFECT_COMMON_SAFE_QUEUE_HPP
#define EFFECT_COMMON_SAFE_QUEUE_HPP

#include <atomic>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <utility>

namespace effect::common {

template <typename T> class SafeQueue {
  public:
    bool empty() { return m_empty.load(); };

    void push_back(T data);
    std::optional<T> pop_front();

    /// Copying the references inside these functions elsewhere will result in
    /// UB..
    void iter(std::function<void(T& data)> function);
    void iter(std::function<void(const T& data)> function);
    /// Iter + clear
    void consume(std::function<void(T& data)> function);

    void clear();
    void swap(SafeQueue<T>& other);
    void swap(std::deque<T>& other);

    bool try_swap(SafeQueue<T>& other);
    bool try_swap(std::deque<T>& other);

  private:
    std::shared_mutex m_mutex{};
    std::deque<T> m_queue{};
    // Required to prevent blocking via mutex aquisition
    std::atomic<bool> m_empty{};
};

template <typename T> void SafeQueue<T>::push_back(T data) {
    std::unique_lock<std::shared_mutex> lock{m_mutex};
    m_queue.push_back(std::move(data));
    // Due to synchronisation reasons, wait until the queue is actually
    // populated to claim not empty. In theory with the curret functions and the
    // mutex, it shouldn't be an necessary, but just in case for the future...
    if (m_queue.size() == 1) {
        m_empty.store(false);
    }
}

template <typename T> std::optional<T> SafeQueue<T>::pop_front() {
    std::unique_lock<std::shared_mutex> lock{m_mutex};
    if (m_queue.empty()) {
        return std::nullopt;
    }
    T data = std::move(m_queue.front());
    m_queue.pop_front();
    if (m_queue.empty()) {
        m_empty.store(true);
    }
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
    m_empty.store(true);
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
    m_empty.store(true);
}

template <typename T> void SafeQueue<T>::swap(SafeQueue<T>& other) {
    std::scoped_lock lock{m_mutex, other.m_mutex};
    std::swap(m_queue, other.m_queue);
    m_empty.store(m_queue.empty());
    other.m_empty.store(other.m_queue.empty());
}

template <typename T> void SafeQueue<T>::swap(std::deque<T>& other) {
    std::unique_lock<std::shared_mutex> lock{m_mutex};
    std::swap(m_queue, other);
    m_empty.store(m_queue.empty());
}

template <typename T> bool SafeQueue<T>::try_swap(SafeQueue<T>& other) {
    auto acquired = std::try_lock(m_mutex, other.m_mutex);
    if (acquired != -1) {
        return false;
    }
    std::swap(m_queue, other.m_queue);
    m_empty.store(m_queue.empty());
    other.m_empty.store(other.m_queue.empty());
    m_mutex.unlock();
    other.m_mutex.unlock();
    return true;
}

template <typename T> bool SafeQueue<T>::try_swap(std::deque<T>& other) {
    auto acquired = m_mutex.try_lock();
    if (acquired != -1) {
        return false;
    }
    std::swap(m_queue, other);
    m_empty.store(m_queue.empty());
    m_mutex.unlock();
    return true;
}

template <typename T> void swap(SafeQueue<T>& lhs, SafeQueue<T>& rhs) {
    lhs.swap(rhs);
}

template <typename T> void swap(SafeQueue<T>& lhs, std::deque<T>& rhs) {
    lhs.swap(rhs);
}

} // namespace effect::common
#endif
