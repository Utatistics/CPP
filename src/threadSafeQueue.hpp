#pragma once

#include <queue>
#include <mutex>
#include <optional>

template<typename T>
class ThreadSafeQueue {

private:
    std::queue<T> m_queue;
    mutable std::mutex m_mutex; // const method changes

public:
    ThreadSafeQueue() = default;

    ThreadSafeQueue(const ThreadSafeQueue& rhs) = delete;
    ThreadSafeQueue& operator=(const ThreadSafeQueue& rhs) = delete;
    ThreadSafeQueue(const ThreadSafeQueue&& rhs) = delete;
    ThreadSafeQueue& operator=(const ThreadSafeQueue&& rhs) = delete;
    
    std::optional<T> pop() { // ensure atomicity of queue-removal operation
        std::lock_guard<std::mutex> lk(m_mutex);

        if (empty()) {
            return std::nullopt;
        }

        T value = std::move(m_queue.front());

        return value;
    }
    
    void push(const T& value) {
        std::lock_guard<std::mutex> lk(m_mutex);
        m_queue.push(value);
    };

    bool empty() const {
        std::lock_guard<std::mutex> lk(m_mutex);
        return size() == 0;
    }

    std::size_t size() const {
        std::lock_guard<std::mutex> lk(m_mutex);
        return m_queue.size();
    }
};

