#include <cassert>
#include <cstdint>
#include <iostream>

#include "../src/StackAllocator.hpp"

struct alignas(16) AlignedStruct {
    std::uint64_t a;
    std::uint64_t b;
};

void testStackAllocator() {
    StackAllocator<128> allocator;

    // Initially the entire buffer should be available.
    assert(allocator.used() == 0);
    assert(allocator.remaining() == 128);

    // Basic allocation.
    void* p1 = allocator.allocate(16, 8);
    assert(p1 != nullptr);
    assert(reinterpret_cast<std::uintptr_t>(p1) % 8 == 0);

    assert(allocator.used() >= 16);
    assert(allocator.remaining() + allocator.used() == 128);

    // Typed allocation.
    AlignedStruct* p2 = allocator.allocate<AlignedStruct>();
    assert(p2 != nullptr);
    assert(reinterpret_cast<std::uintptr_t>(p2) % alignof(AlignedStruct) == 0);

    // Zero-size allocation should fail.
    assert(allocator.allocate(0) == nullptr);

    // Allocate until the buffer is exhausted.
    while (allocator.allocate(8, 8) != nullptr) {
    }

    assert(allocator.remaining() < 8);

    // An allocation that cannot fit should fail.
    assert(allocator.allocate(64, 8) == nullptr);

    // Reset should reclaim the entire buffer.
    allocator.reset();

    assert(allocator.used() == 0);
    assert(allocator.remaining() == 128);

    // Allocation should work again after reset.
    void* p3 = allocator.allocate(32, 16);
    assert(p3 != nullptr);
    assert(reinterpret_cast<std::uintptr_t>(p3) % 16 == 0);

    std::cout << "StackAllocator tests passed\n";
}