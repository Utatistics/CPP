#include <cassert>
#include <cstdint>
#include <iostream>
#include <optional>
#include <vector>

#include "../src/MemoryDefragmenter.hpp"

void testMemoryDefragmenter() {
    using Handle = MemoryDefragmenter::Handle;
    using Bytes = std::vector<std::uint8_t>;

    MemoryDefragmenter memory(20);

    // Initial state
    assert(memory.capacity() == 20);
    assert(memory.used_bytes() == 0);

    // Allocate three blocks of 4 bytes each.
    auto a = memory.allocate(4);
    auto b = memory.allocate(4);
    auto c = memory.allocate(4);

    assert(a.has_value());
    assert(b.has_value());
    assert(c.has_value());

    assert(memory.used_bytes() == 12);

    // Write data into each allocation.
    assert(memory.write(*a, Bytes{1, 2, 3, 4}));
    assert(memory.write(*b, Bytes{5, 6, 7, 8}));
    assert(memory.write(*c, Bytes{9, 10, 11, 12}));

    // Verify the data.
    assert(memory.read(*a).value() == Bytes({1, 2, 3, 4}));
    assert(memory.read(*b).value() == Bytes({5, 6, 7, 8}));
    assert(memory.read(*c).value() == Bytes({9, 10, 11, 12}));

    // Invalid operations.
    assert(!memory.allocate(0).has_value());
    assert(!memory.allocate(21).has_value());

    assert(!memory.write(*a, Bytes{1, 2}));
    assert(!memory.read(static_cast<Handle>(999)).has_value());
    assert(!memory.release(static_cast<Handle>(999)));

    // Release the middle allocation.
    assert(memory.release(*b));
    assert(memory.used_bytes() == 8);

    // The released handle is no longer valid.
    assert(!memory.read(*b).has_value());
    assert(!memory.write(*b, Bytes{5, 6, 7, 8}));
    assert(!memory.release(*b));

    // The arena has 12 free bytes in total.
    // However, the largest contiguous free block is only 8 bytes.
    //
    // The following allocation of 12 bytes must fail.
    // It must not modify any existing allocation.
    assert(!memory.allocate(12).has_value());

    assert(memory.used_bytes() == 8);
    assert(memory.read(*a).value() == Bytes({1, 2, 3, 4}));
    assert(memory.read(*c).value() == Bytes({9, 10, 11, 12}));

    // Defragment the arena.
    memory.defragment();

    // Defragmentation must not change the total amount of used memory.
    assert(memory.used_bytes() == 8);

    // The existing handles must remain valid.
    assert(memory.read(*a).value() == Bytes({1, 2, 3, 4}));
    assert(memory.read(*c).value() == Bytes({9, 10, 11, 12}));

    // The released handle must remain invalid.
    assert(!memory.read(*b).has_value());

    // A new allocation of 12 bytes should now succeed.
    auto d = memory.allocate(12);

    assert(d.has_value());
    assert(memory.used_bytes() == 20);

    // The new allocation must not corrupt the existing allocations.
    assert(memory.write(*d, Bytes{
        13, 14, 15, 16,
        17, 18, 19, 20,
        21, 22, 23, 24
    }));

    assert(memory.read(*a).value() == Bytes({1, 2, 3, 4}));
    assert(memory.read(*c).value() == Bytes({9, 10, 11, 12}));

    // The arena is now full.
    assert(!memory.allocate(1).has_value());

    // Release another allocation and defragment again.
    assert(memory.release(*a));
    assert(memory.used_bytes() == 16);

    memory.defragment();

    // The remaining allocations must retain their data.
    assert(memory.read(*c).value() == Bytes({9, 10, 11, 12}));

    assert(memory.read(*d).value() == Bytes({
        13, 14, 15, 16,
        17, 18, 19, 20,
        21, 22, 23, 24
    }));

    // The freed space should now be available for a new allocation.
    auto e = memory.allocate(4);

    assert(e.has_value());
    assert(memory.used_bytes() == 20);

    assert(memory.write(*e, Bytes{25, 26, 27, 28}));

    assert(memory.read(*e).value() == Bytes({25, 26, 27, 28}));

    // Defragmentation should also work when no space is free.
    memory.defragment();

    assert(memory.used_bytes() == 20);

    assert(memory.read(*c).value() == Bytes({9, 10, 11, 12}));
    assert(memory.read(*d).has_value());
    assert(memory.read(*e).value() == Bytes({25, 26, 27, 28}));

    std::cout << "MemoryDefragmenter tests passed\n";
}