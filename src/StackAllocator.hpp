#include <cstddef>

template <std::size_t Capacity>
class StackAllocator {
public:
    StackAllocator();

    void* allocate(std::size_t size,
                   std::size_t alignment = alignof(std::max_align_t));

    template <typename T>
    T* allocate();

    void reset();

    std::size_t used() const;
    std::size_t remaining() const;
};