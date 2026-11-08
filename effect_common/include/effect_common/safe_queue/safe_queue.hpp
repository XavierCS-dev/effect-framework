#ifndef EFFECT_COMMON_SAFE_QUEUE_HPP
#define EFFECT_COMMON_SAFE_QUEUE_HPP

#include <deque>
#include <functional>
#include <mutex>
#include <shared_mutex>

namespace effect::common {

template <typename T> class SafeQueue {
  public:
    void push_back(T data);
    T pop_front();

    void iter(std::function<void(T& data)> function);

    void clear();

  private:
    std::mutex m_mutex{};
    std::deque<T> m_queue{};
};

template <typename T> void SafeQueue<T>::push_back(T data) {
    m_mutex.lock();
    m_queue.push_back(data);
    m_mutex.unlock();
}

template <typename T> T SafeQueue<T>::pop_front() {
    m_mutex.lock();
    T data = std::move(m_queue.front());
    m_queue.pop_front();
    m_mutex.unlock();
    return data;
}

template <typename T>
void SafeQueue<T>::iter(std::function<void(T& data)> function) {
    m_mutex.lock();
    for (auto& data : m_queue) {
        function(data);
    }
    m_queue.clear();
    m_mutex.unlock();
}

template <typename T> void SafeQueue<T>::clear() {
    std::unique_lock<std::mutex> lock{m_mutex};
    m_queue.clear();
}

} // namespace effect::common
#endif
