#pragma once

#include <cstddef>

struct ControlBlock {
    std::size_t reference_counter = 0;        
};
    
template<typename T>
class SharedPtr {
private:
    T* m_ptr = nullptr;
    ControlBlock* m_cbptr = nullptr;

public:
    SharedPtr() {};

    explicit SharedPtr(T* ptr) : m_ptr(ptr) {
        m_cbptr = new ControlBlock();
        m_cbptr->reference_counter++;
    }

    SharedPtr(const SharedPtr& other) : m_ptr(other.m_ptr), m_cbptr(other.m_cbptr)
    {
        m_cbptr->reference_counter++;
    }

    ~SharedPtr() {
        if (--m_cbptr->reference_counter == 0) {
            delete m_ptr;
            delete m_cbptr;
        }
    }

    /* operator overload */
    T operator*() {
        return *m_ptr;
    }

    SharedPtr& operator=(const SharedPtr& other) {
        if (this == &other) {
            return *this;
        }
        
        if (m_cbptr) {
            if (--m_cbptr->reference_counter == 0) {
                delete m_ptr;
                delete m_cbptr;
            }
        }   

        m_ptr = other.m_ptr;
        m_cbptr = other.m_cbptr;
        m_cbptr->reference_counter++;

        return *this;
    }

    /* member functions */
    size_t use_count() {
        return m_cbptr->reference_counter;
    }

    void reset(T* ptr) {
        --m_cbptr->reference_counter;

        m_ptr = ptr;
        m_cbptr = new ControlBlock();
        m_cbptr->reference_counter++;
    }

};


