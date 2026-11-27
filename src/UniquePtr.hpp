#pragma once

template<typename T>
class UniquePtr {
private:
    T* m_ptr = nullptr;

public:
    UniquePtr() = default;

    explicit UniquePtr(T* ptr) : m_ptr(ptr) {}
    
    ~UniquePtr() {
        delete m_ptr;
    }

    UniquePtr(const UniquePtr& other) = delete;
    UniquePtr& operator=(const UniquePtr& other) = delete;

    UniquePtr(UniquePtr&& other) {
        m_ptr = other.m_ptr;
        other.m_ptr = nullptr;
    }
    
    UniquePtr& operator=(UniquePtr&& other) {
        if (&other == this) {
            return *this;
        }
        m_ptr = other.m_ptr;
        other.m_ptr = nullptr;
        return *this;
    }

    T operator*() {
        return *m_ptr;
    }

    T* operator->() {
        return m_ptr;
    }
    explicit operator bool() {
        return m_ptr != nullptr;
    }

    void reset(T* ptr) {
        delete m_ptr;
        m_ptr = ptr;
    }

    T* release() {
        auto ptr = m_ptr;
        m_ptr = nullptr;

        return ptr;
    }

};

