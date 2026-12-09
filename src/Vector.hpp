#pragma once

#include <cstddef>
#include <stdexcept>

template <typename T>
class Vector {
public:
    Vector() : m_size(0), m_capacity(sizeof(T))
    {
        T* m_data = new T[m_capacity];
    }

    explicit Vector(int n) : m_size(0), m_capacity(n) 
    {
        T* m_data = new T[m_capacity];
    }

    Vector(int n, T x) : m_size(n), m_capacity(2 * n)
    {
        m_data = new T[m_capacity];

        for (std::size_t i = 0; i < m_size; i++) {
            m_data[i] = x;
        }
    }

    Vector(const Vector<T>& rhs) : m_size(rhs.m_size), m_capacity(rhs.m_capacity)
    {
        m_data = new T[m_capacity];
        for (std::size_t i = 0; i < m_size; i++) {
            m_data[i] = rhs[i];
        }
    }

    Vector(Vector<T>&& rhs) noexcept {
        m_capacity = rhs.m_capacity;
        m_size = rhs.m_size;
        m_data = rhs.m_data;

        rhs.m_data = nullptr;
        rhs.m_capacity = 0;
        rhs.m_size = 0;
    }
        
    ~Vector<T>() {
        delete[] m_data;
    }

    Vector<T>& operator=(const Vector<T>& rhs) noexcept {
        if (&rhs == this) {
            return *this;
        }

        m_capacity = rhs.m_capacity;
        m_size = rhs.m_size;

        m_data = new T[m_capacity];
        for (std::size_t i = 0; i < m_size; i++) {
            m_data[i] = rhs[i];
        }
        return *this;
    }

    Vector<T>& operator=(Vector<T>&& rhs) {
        if (&rhs == this) {
            return *this;
        }

        delete[] m_data;

        m_capacity = rhs.m_capacity;
        m_size = rhs.m_size;
        m_data = rhs.m_data;

        rhs.m_data = nullptr;
        rhs.m_capacity = 0;
        rhs.m_size = 0;

        return *this;
    }

    T& operator[](int i) {
        if (i >= m_size) {
            throw std::out_of_range("Out of range access.");
        }
        return m_data[i];
    }

    void push_back(T element) {
        if (m_size > m_capacity) {
            m_capacity *= 2;
            T* ptr = new T[m_capacity];

            for (int i = 0; i < m_size; i++) {
                ptr[i] = m_data[i];
            }
            ptr[m_size] = element; // new element

            delete[] m_data;
            m_data = ptr;
        }
        else {
            m_data[m_size] = element; 
        }

        ++m_size;
    }

    std::size_t size() {
        return m_size;
    }

private:
    std::size_t m_size;
    std::size_t m_capacity;

    T* m_data = nullptr;

};
