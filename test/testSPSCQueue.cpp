#include <cassert>
#include <thread>

#include "../src/SPSCQueue.hpp"

void testSPSCQueue() {
    constexpr int N = 1'000'000;

    spscQueue<int> q(64);

    auto producer = [&]() {
        for (int i = 0; i < N; i++) {
            while (!q.push(i)) {
                std::this_thread::yield();
            }
        }
    };

    auto consumer = [&]() {
        for (int i = 0; i < N; i++) { 
            int value;

            while (!q.pop(value)) {
                std::this_thread::yield();
            }

            assert(value == i);
        }
    };


    std::thread tp(producer);
    std::thread tc(consumer);

    tp.join();
    tc.join();

}

