#pragma once 

#include <stack>

template <typename T>
class threadSafeStack {
public:

    threadSafeStack() {

    }
    threadSafeStack(const threadSafeStack&) {

    }

    threadSafeStack& operator=(const threadSafeStack&) = delete;


private:
    std::stack<T> m_stack;
};
