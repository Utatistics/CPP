#include <cassert>
#include <iostream>
#include <thread>

#include "../src/threadSafeQueue.hpp"

void testThreadSafeQueue() {
    ThreadSafeQueue<int> q;

    std::thread producer([&]() {
            for (int i = 0; i < 5; i++) {
                q.push(i);
            }
    });

    std::thread consumer([&]() {
            while (true) {
                auto value = q.pop(); // std::optinal<T>

                if (!value.has_value()) {
                    break;
                }

                std::cout << *value << "\n"; // * for accessing the contained value
            }
    });

    producer.join();
    consumer.join();

}
