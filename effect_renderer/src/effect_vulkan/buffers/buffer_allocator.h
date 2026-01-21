#ifndef EFFECT_VULKAN_BUFFER_ALLOCATOR_H
#define EFFECT_VULKAN_BUFFER_ALLOCATOR_H

#include "effect_renderer/util/util_macros.hpp"
#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/buffers/buffer_builder.h"
#include "effect_vulkan/device/device.h"
#include <cstdint>
#include <cstdlib>
#include <print>
#include <vector>

namespace effect::api::vulkan {
struct MemoryBlock {
    uint64_t element_offset;
    uint64_t element_count;
};

template <typename T> class BufferAllocator {
  public:
    GETTER(end);
    GETTER(end_bytes)
    void realloc_no_copy(const Device& device, UnmanagedBuffer<T>& buffer,
                         uint64_t elements);
    void realloc(const Device& device, const Queue& queue,
                 UnmanagedBuffer<T>& buffer, uint64_t elements);
    [[nodiscard]]
    MemoryBlock allocate_block(const Device& device, const Queue& queue,
                               UnmanagedBuffer<T>& buffer, uint64_t elements);
    [[nodiscard]]
    MemoryBlock grow_block(const Device& device, const Queue& queue,
                           UnmanagedBuffer<T>& buffer, MemoryBlock block,
                           uint64_t elements_required);
    void free_range(MemoryBlock range);

    // Prevent careless copies
    BufferAllocator& operator=(const BufferAllocator&) = delete;
    BufferAllocator(const BufferAllocator&) = delete;
    BufferAllocator(BufferAllocator&&) = default;
    BufferAllocator& operator=(BufferAllocator&&) = default;
    ~BufferAllocator() = default;
    BufferAllocator() = default;

  private:
    [[nodiscard]]
    std::optional<MemoryBlock> m_get_free_block(UnmanagedBuffer<T>& buffer,
                                                uint64_t elements_required);
    [[nodiscard]]
    MemoryBlock m_allocate_elements(const Device& device, const Queue& queue,
                                    UnmanagedBuffer<T>& buffer,
                                    uint64_t elements);

    // The first byte beyond the end of the last valid block of data
    uint64_t m_end_bytes{};
    // The first element beyond the end of the last valid block written
    uint64_t m_end{};
    std::vector<MemoryBlock> m_free_blocks{};
};

template <typename T>
void BufferAllocator<T>::realloc_no_copy(const Device& device,
                                         UnmanagedBuffer<T>& buffer,
                                         uint64_t elements) {
    auto buffer_type = buffer.m_buffer_type;
    auto new_buffer = BufferBuilder<T>{}
                          .set_initial_size(elements)
                          .set_buffer_type(buffer_type)
                          .build_unmanaged(device);
    buffer.destroy(device);
    buffer = std::move(new_buffer);
}

template <typename T>
void BufferAllocator<T>::realloc(const Device& device, const Queue& queue,
                                 UnmanagedBuffer<T>& buffer,
                                 uint64_t elements) {
    assert(elements * sizeof(T) > buffer.m_allocation_info.size &&
           "Shrinking buffers must be done via defragmentation");
    auto new_buffer = BufferBuilder<T>{}
                          .set_buffer_type(buffer.m_buffer_type)
                          .set_initial_size(elements)
                          .build_unmanaged(device);
    queue.instant_submit(device, [&](vk::CommandBuffer cmd) {
        auto buffer_copy =
            vk::BufferCopy2{}.setSrcOffset(0).setDstOffset(0).setSize(
                buffer.m_allocation_info.size);
        auto copy_info = vk::CopyBufferInfo2{}
                             .setSrcBuffer(buffer.m_buffer)
                             .setDstBuffer(new_buffer.m_buffer)
                             .setRegions(buffer_copy);
        cmd.copyBuffer2(copy_info);
    });

    buffer.destroy(device);
    buffer = std::move(new_buffer);
};

// Insert a free range into the free list and merge any free ranges
// Costly in term of performance, but reduces fragmentation, users should avoid
// abusing alloc and free
template <typename T> void BufferAllocator<T>::free_range(MemoryBlock range) {
    auto range_end = range.element_offset + range.element_count;
    auto range_start = range.element_offset;
    // Unsigned ints so > 0 check not needed.
    assert(range_end <= m_end && "Free memory range is invalid!");
    auto merged = false;
    for (auto& free_block : m_free_blocks) {
        auto free_block_end =
            free_block.element_offset + free_block.element_count;
        assert(!((range_start < free_block_end) &&
                 range_start >= free_block.element_offset) &&
               "Overlapping free buffer range detected");
        assert(!((range_end < free_block_end) &&
                 range_end >= free_block.element_offset) &&
               "Overlapping free buffer range detected");
        assert(!((range_start <= free_block.element_offset) &&
                 (range_end >= free_block_end)) &&
               "Overlapping free buffer range detected!");
        if (range.element_offset == free_block_end) {
            free_block.element_count += range.element_count;
            merged = true;
        } else if (range_end == free_block.element_offset) {
            free_block.element_offset -= range.element_count;
            merged = true;
        }
    }

    // Sort to make it easier to perform merges, performance penalty
    if (!merged) {
        auto iter_pos =
            std::upper_bound(m_free_blocks.begin(), m_free_blocks.end(),
                             range_end, [&](auto end, const MemoryBlock& iter) {
                                 return end < iter.element_offset;
                             });
        m_free_blocks.insert(iter_pos, range);
    }

    // All inserts will be merged earlier if possible, therefore 3-way merges
    // won't occur, so only one loop required.
    auto new_free_blocks = std::vector<MemoryBlock>{};
    for (uint64_t i = 0; i + 1 < m_free_blocks.size(); ++i) {
        auto& current_block = m_free_blocks[i];
        auto& next_block = m_free_blocks[i + 1];
        auto current_end =
            current_block.element_offset + current_block.element_count;
        if (current_end == next_block.element_offset) {
            current_block.element_count += next_block.element_count;
            next_block.element_count = 0;
        }
    }

    for (auto& free_block : m_free_blocks) {
        if (free_block.element_count > 0) {
            new_free_blocks.push_back(free_block);
        }
    }

    m_free_blocks = std::move(new_free_blocks);

    // Only need to check the last block, because any other blocks near
    // the end would have been merged into the last block.
    // Due ordering, it is also guarantee to be the closest to end.
    // This might change in the future so using a loop
    while (!m_free_blocks.empty()) {
        auto last_block = m_free_blocks[m_free_blocks.size() - 1];
        auto last_end = last_block.element_offset + last_block.element_count;
        // If it is less than end, it means there is memory ahead using the
        // space.
        assert(!(last_end > m_end) && "Buffer Last free block end is beyond "
                                      "logical end, something has gone wrong");
        if (last_end == m_end) {
            m_end = last_block.element_offset;
            m_free_blocks.pop_back();
        } else {
            break;
        }
    }
}

template <typename T>
MemoryBlock BufferAllocator<T>::grow_block(const Device& device,
                                           const Queue& queue,
                                           UnmanagedBuffer<T>& buffer,
                                           MemoryBlock current_block,
                                           uint64_t elements_required) {
    if (elements_required <= current_block.element_count) {
        return current_block;
    }
    MemoryBlock new_block{};

    uint64_t current_block_end =
        current_block.element_offset + current_block.element_count;
    uint64_t required_end = current_block.element_offset + elements_required;

    // If the block is the last block in buffer, and the buffers allocation size
    // allows the block to expand to a sufficient size, copies can be avoided!
    if (current_block_end == m_end) {
        if ((current_block.element_offset + elements_required) * sizeof(T) <=
            buffer.m_allocation_info.size) {
            new_block.element_offset = current_block.element_offset;
            new_block.element_count = elements_required;
            m_end = new_block.element_offset + new_block.element_count;
            m_end_bytes = m_end * sizeof(T);
            return new_block;
        }
    } else {
        // Similar attempt to grow in place but for non end blocks
        for (uint32_t i = 0; i < m_free_blocks.size(); ++i) {
            auto& adjacent = m_free_blocks[i];
            if (adjacent.element_offset == current_block_end) {
                uint64_t adjacent_end =
                    adjacent.element_offset + adjacent.element_count;
                if (required_end == adjacent_end) {
                    new_block.element_offset = current_block.element_offset;
                    new_block.element_count = elements_required;
                    m_free_blocks.erase(m_free_blocks.begin() + i);
                    return new_block;
                } else if (required_end < adjacent_end) {
                    m_free_blocks[i].element_offset = required_end;
                    new_block.element_offset = current_block.element_offset;
                    new_block.element_count = elements_required;
                    return new_block;
                }
            }
        }
    }

    auto free_block = m_get_free_block(buffer, elements_required);
    if (!free_block) {
        if (current_block_end == m_end) {
            auto necessary_elements =
                elements_required - current_block.element_count;
            [[maybe_unused]]
            auto temp_block =
                m_allocate_elements(device, queue, buffer, necessary_elements);
            new_block.element_offset = current_block.element_offset;
            new_block.element_count = elements_required;
            return new_block; // no copy necessary here since it was in place!
        } else {
            new_block =
                m_allocate_elements(device, queue, buffer, elements_required);
        }
    } else {
        new_block = *free_block;
    }

    new_block = allocate_block(device, queue, buffer, elements_required);
    if (current_block.element_count != new_block.element_offset) {
        queue.instant_submit(device, [&](vk::CommandBuffer cmd) {
            auto buffer_copy =
                vk::BufferCopy2{}
                    .setSrcOffset(current_block.element_offset * sizeof(T))
                    .setDstOffset(new_block.element_offset * sizeof(T))
                    .setSize(current_block.element_count * sizeof(T));
            auto copy_info = vk::CopyBufferInfo2{}
                                 .setSrcBuffer(buffer.m_buffer)
                                 .setDstBuffer(buffer.m_buffer)
                                 .setRegions(buffer_copy);
            cmd.copyBuffer2(copy_info);
        });
    }
    return new_block;
}

template <typename T>
MemoryBlock BufferAllocator<T>::allocate_block(const Device& device,
                                               const Queue& queue,
                                               UnmanagedBuffer<T>& buffer,
                                               uint64_t elements_required) {
    auto free_block = m_get_free_block(buffer, elements_required);
    if (free_block) {
        return *free_block;
    } else {
        return m_allocate_elements(device, queue, buffer, elements_required);
    }
}

template <typename T>
std::optional<MemoryBlock>
BufferAllocator<T>::m_get_free_block(UnmanagedBuffer<T>& buffer,
                                     uint64_t elements_required) {
    MemoryBlock new_block{};
    for (uint32_t i = 0; i < m_free_blocks.size(); ++i) {
        auto& free_block = m_free_blocks[i];
        if (free_block.element_count == elements_required) {
            new_block.element_offset = free_block.element_offset;
            new_block.element_count = elements_required;
            m_free_blocks.erase(m_free_blocks.begin() + i);
            return new_block;
        } else if (free_block.element_count > elements_required) {
            // Take back to front to reduce fragmentation from useless small
            // free blocks (they merge with larger blocks more easily)
            free_block.element_count =
                free_block.element_count - elements_required;
            new_block.element_offset =
                free_block.element_offset + free_block.element_count;
            new_block.element_count = elements_required;
            return new_block;
        }
    }
    if (m_end_bytes + (elements_required * sizeof(T)) <=
        buffer.m_allocation_info.size) {
        new_block.element_offset = m_end;
        new_block.element_count = elements_required;
        m_end = new_block.element_offset + elements_required;
        m_end_bytes = m_end * sizeof(T);
        return new_block;
    }
    return std::nullopt;
}
template <typename T>
MemoryBlock BufferAllocator<T>::m_allocate_elements(
    const Device& device, const Queue& queue, UnmanagedBuffer<T>& buffer,
    uint64_t elements_required) {
    MemoryBlock new_block{};
    uint64_t minimum_required = m_end + elements_required;
    uint32_t allocation_size_elements =
        buffer.m_allocation_info.size / sizeof(T);
    uint64_t normal_growth =
        (allocation_size_elements + (allocation_size_elements / 2));
    realloc(device, queue, buffer,
            normal_growth > minimum_required ? normal_growth
                                             : minimum_required);
    new_block.element_offset = m_end;
    new_block.element_count = elements_required;
    m_end += elements_required;
    m_end_bytes = m_end * sizeof(T);
    return new_block;
}

} // namespace effect::api::vulkan

#endif
