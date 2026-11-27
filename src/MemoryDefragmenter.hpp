#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <optional>
#include <vector>
#include <unordered_map>

class MemoryDefragmenter {
public:
    using Handle = std::uint64_t;
    using Bytes = std::vector<std::uint8_t>;
    using Region = std::tuple<std::size_t, std::size_t, Handle>;

    struct Allocation {
        std::size_t offset;
        std::size_t size;

        bool allocated;
    };

private:
    const std::size_t m_capacity;
    const std::unique_ptr<std::uint8_t[]> m_arena;
    std::size_t m_used_bytes;
   
    Handle m_handle;
    
    std::unordered_map<Handle, Allocation> m_allocations;

public:
    explicit MemoryDefragmenter(size_t capacity) :
        m_capacity(capacity),
        m_arena(std::make_unique<std::uint8_t[]>(capacity)),
        m_used_bytes(0),
        m_handle(0)
    {}

    std::optional<Handle> allocate(size_t size) {
        if (size == 0) {
            return {}; // not valid allocation
        }
        if (m_capacity - m_used_bytes < size) {
            return {}; // not enough space left
        }

        /* reuse the previous allocation */
        std::size_t high_water_mark = 0; // for later use
        for (auto it = m_allocations.begin(); it != m_allocations.end(); ++it) {
            auto alloc = it->second;

            if (alloc.allocated) {
                high_water_mark = std::max(high_water_mark, alloc.offset + alloc.size);  
            }
            if (!alloc.allocated && alloc.size >= size) {

                const auto offset = alloc.offset;
                m_allocations.erase(it); // returns the next element

                m_allocations[++m_handle] = Allocation{offset, size, true};
                m_used_bytes += size;

                return m_handle;
            }
        }

        /* allocate at highest watermark */
        if (m_capacity - high_water_mark >= size) {
            m_allocations[++m_handle] = Allocation{high_water_mark, size, true};
            m_used_bytes += size;

            return m_handle;
        }

        /* defragment and allocate  */
        return {};
    }

    std::size_t defragment() {
        std::vector<Region> regions;
        for (const auto& [handle, alloc] : m_allocations) {
            if (alloc.allocated) {
                regions.emplace_back(alloc.offset, alloc.size, handle);
            }
        }
        std::sort(regions.begin(), regions.end());

        std::size_t high_water_mark = 0;
        for (const auto& region : regions) {
            const auto offset = std::get<0>(region);
            const auto size = std::get<1>(region);
            const auto handle = std::get<2>(region);

            if (offset != high_water_mark) {
                std::memmove(
                    m_arena.get() + high_water_mark,
                    m_arena.get() + offset,
                    size
                );

                m_allocations.at(handle).offset = high_water_mark;
            }
            high_water_mark += size;
        }

        return high_water_mark;
    }    

    bool write(Handle h, Bytes bytes) {
        auto it = m_allocations.find(h);
        if (it == m_allocations.end()) {
            return false;
        }

        const auto& alloc = it->second; // first is handle

        if (alloc.size != bytes.size() || !alloc.allocated) {
            return false;
        }

        std::uint8_t* ptr = m_arena.get() + alloc.offset;
        std::copy(
            bytes.begin(),
            bytes.end(),
            ptr
        );

        return true;
    }

    std::optional<Bytes> read(Handle h) {
        auto it = m_allocations.find(h);
        if (it == m_allocations.end() || !it->second.allocated) {
            return {}; 
        }

        const auto& alloc = it->second;
        const std::uint8_t* ptr = m_arena.get() + alloc.offset;
        
        return Bytes(ptr, ptr + alloc.size); // A raw pointer is also an iterator in C++
    }

    bool release(Handle h) {
        auto it = m_allocations.find(h);

        if (it == m_allocations.end() || !it->second.allocated) {
            return false;
        }

        auto& alloc = it->second;

        alloc.allocated = false;
        m_used_bytes -= alloc.size;

        return true;
    }

    size_t capacity() {
        return m_capacity;
    }

    size_t used_bytes() {
        return m_used_bytes;
    }
};
