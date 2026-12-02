#pragma once

#include <cstddef>
#include <future>
#include <type_traits>

#include <queue>

struct IWork { // interface for type erasure

    virtual void execute() = 0;
    virtual ~IWork() = default; // must define own override
};

template <typename F, typename... Args>
struct Work : IWork {
    F f;
    std::tuple<Args...> args;

    void execute() override {
        f(args);   
    }
};

class ThreadPool {

public:
    ThreadPool(std::size_t n) : m_size(n) {};

    ThreadPool(const ThreadPool& other) = delete;
    ThreadPool& operator=(const ThreadPool& other) = delete;

    std::size_t size() {
        return m_size;
    }

    template <typename T, typename... Args>
    auto submit(T&& f, Args&&... args) -> std::future<std::invoke_result_t<T, Args...>> 
    {
        using ReturnType = std::invoke_result_t<T, Args...>;
        std::future<ReturnType> fut;

        auto ptr = std::make_unique<Work<T, Args...>>(
            std::forward<T>(f),
            std::forward<Args>(args)...
        );
        m_work_queue.push(std::move(ptr));

        return fut;
    }

private:
    std::size_t m_size;
    std::queue<std::unique_ptr<IWork>> m_work_queue; // needs to be thread safe queue...
};
