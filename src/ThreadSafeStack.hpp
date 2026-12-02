#pragma once 

#include <stack>

template <typename T>
class ThreadSafeStack {
public:

    ThreadSafeStack() {

    }
    ThreadSafeStack(const ThreadSafeStack&) {

    }

    ThreadSafeStack& operator=(const ThreadSafeStack&) = delete;


private:
    std::stack<T> m_stack;
};
