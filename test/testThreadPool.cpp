
#include <cassert>
#include <chrono>
#include <iostream>
#include <stdexcept>
#include <thread>
#include <vector>
#include <atomic>

#include "../src/ThreadPool.hpp"

void testThreadPool() {
    using namespace std::chrono_literals;

    {  // 1. Construction
        ThreadPool pool(4);
        assert(pool.size() == 4);
    }

    { // 2. Submit a task returning an integer
        ThreadPool pool(2);

        auto result = pool.submit([] {
            return 42;
        });

        assert(result.get() == 42);
    }

    // 3. Submit a task with arguments
    {
        ThreadPool pool(2);

        auto result = pool.submit(
            [](int a, int b) {
                return a + b;
            },
            10, 20
        );

        assert(result.get() == 30);
    }

    // 4. Submit multiple tasks
    {
        ThreadPool pool(4);

        std::vector<std::future<int>> futures;

        for (int i = 0; i < 100; ++i) {
            futures.push_back(
                pool.submit([i] {
                    return i * i;
                })
            );
        }

        for (int i = 0; i < 100; ++i) {
            assert(futures[i].get() == i * i);
        }
    }

    // 5. Verify concurrent execution
    {
        ThreadPool pool(4);

        std::atomic<int> counter{0};

        std::vector<std::future<void>> futures;

        for (int i = 0; i < 4; ++i) {
            futures.push_back(pool.submit([&counter] {
                std::this_thread::sleep_for(50ms);
                ++counter;
            }));
        }

        for (auto& future : futures) {
            future.get();
        }

        assert(counter == 4);
    }

    // 6. Exception propagation
    {
        ThreadPool pool(2);

        auto result = pool.submit([]() -> int {
            throw std::runtime_error("Task failed");
        });

        bool exceptionCaught = false;

        try {
            result.get();
        } catch (const std::runtime_error&) {
            exceptionCaught = true;
        }

        assert(exceptionCaught);

        // Pool should remain operational.
        auto next = pool.submit([] {
            return 100;
        });

        assert(next.get() == 100);
    }

    // 7. Graceful shutdown
    {
        std::atomic<int> counter{0};

        {
            ThreadPool pool(2);

            for (int i = 0; i < 10; ++i) {
                pool.submit([&counter] {
                    std::this_thread::sleep_for(10ms);
                    ++counter;
                });
            }
        }

        // All previously submitted tasks must finish.
        assert(counter == 10);
    }

    std::cout << "ThreadPool tests passed\n";
}
