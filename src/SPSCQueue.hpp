#pragma once

#include <cstddef>
#include <atomic>
#include <new>

template <typename T>
class spscQueue { 
private:
    const std::size_t m_capacity;
    T* m_ringBuffer;

    std::atomic<std::size_t> m_pushCursor;
    std::atomic<std::size_t> m_popCursor;

public:
    explicit spscQueue(std::size_t capacity) :
        m_capacity(capacity),
        m_ringBuffer(
                static_cast<T*>( // ::operator new returns void*, so convert to T*
                    ::operator new(sizeof(T) * capacity) // allocate but not construct
                    )
                )
    {};
    ~spscQueue() {
        while (!empty()) {
            m_ringBuffer[m_popCursor % m_capacity].~T();
            ++m_popCursor;
        }

        ::operator delete(m_ringBuffer); 
    }

    spscQueue(const spscQueue&) = delete;
    spscQueue& operator=(const spscQueue&) = delete;


    std::size_t size() const { return m_pushCursor - m_popCursor; }
    bool empty() const { return m_pushCursor == m_popCursor; }
    bool full() const { return size() == m_capacity; }
    
    auto push(const T& value) {
        if (full()) {
            return false;
        }

        m_ringBuffer[m_pushCursor % m_capacity] = value;
        ++m_pushCursor;

        return true;
    }
    auto pop(T& value) {
        if (empty()) {
            return false;
        }
        value = m_ringBuffer[m_popCursor & m_capacity];

        m_ringBuffer[m_popCursor % m_capacity].~T(); // delete now than later
        ++m_popCursor;

        return true;
    }

    static_assert(std::atomic<size_t>::is_always_lock_free);

};


