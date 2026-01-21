#ifndef EFFECT_VULKAN_BUFFER_ALLOCATOR_H
#define EFFECT_VULKAN_BUFFER_ALLOCATOR_H

#include "effect_renderer/util/util_macros.hpp"
#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/buffers/buffer_builder.h"
#include "effect_vulkan/device/device.h"
#include <cstdint>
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
    MemoryBlock allocate_elements(const Device& device, const Queue& queue,
                                  UnmanagedBuffer<T>& buffer,
                                  uint64_t elements);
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

// Allocate the number of requested elements
template <typename T>
MemoryBlock BufferAllocator<T>::allocate_elements(const Device& device,
                                                  const Queue& queue,
                                                  UnmanagedBuffer<T>& buffer,
                                                  uint64_t elements) {
    size_t smallest_suitable_idx{0};
    size_t smallest_suitable_size{SIZE_MAX};
    bool suitable_found{false};
    for (size_t i = 0; i < m_free_blocks.size(); ++i) {
        auto& free_block = m_free_blocks[i];
        if (free_block.element_count >= elements) {
            suitable_found = true;
            if (free_block.element_count < smallest_suitable_size) {
                smallest_suitable_idx = i;
                smallest_suitable_size = free_block.element_count;
            }
        }
    }
    if (suitable_found) {
        if (smallest_suitable_size == elements) {
            auto smallest_suitable = m_free_blocks[smallest_suitable_idx];
            m_free_blocks.erase(m_free_blocks.begin() + smallest_suitable_idx);
            return smallest_suitable;
        } else {
            // Take memory from the front first rather than the back.
            auto memory_block = MemoryBlock{};
            auto& smallest_suitable = m_free_blocks[smallest_suitable_idx];
            memory_block.element_count = elements;
            memory_block.element_offset = (smallest_suitable.element_offset +
                                           smallest_suitable.element_count) -
                                          memory_block.element_count;
            smallest_suitable.element_count -= memory_block.element_count;
            return memory_block;
        }
    } else {
        auto memory_block = MemoryBlock{};
        memory_block.element_offset = m_end;
        memory_block.element_count = elements;
        // Check if the new elements can be fit in free space at the end of the
        // buffer
        if ((buffer.m_allocation_info.size / sizeof(T)) <
            (m_end + memory_block.element_count)) {
            uint64_t regular_increase = m_end + (m_end / 2);
            uint64_t minimum_increase =
                memory_block.element_offset + memory_block.element_count;
            uint64_t elements_needed = minimum_increase > regular_increase
                                           ? minimum_increase
                                           : regular_increase;
            realloc(device, queue, buffer, elements_needed);
            m_end = minimum_increase;
            m_end_bytes = m_end * sizeof(T);
        } else {
            m_end += memory_block.element_count;
            m_end_bytes = m_end * sizeof(T);
        }
        return memory_block;
    }
}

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

// Look at free blocks list. Grow in place if possible.
// Otherwise realloc and then free.
template <typename T>
MemoryBlock
BufferAllocator<T>::grow_block(const Device& device, const Queue& queue,
                               UnmanagedBuffer<T>& buffer, MemoryBlock block,
                               uint64_t elements_required) {
    if (elements_required <= block.element_count) {
        return block;
    }
    auto new_block = MemoryBlock{};
    uint64_t current_block_end = block.element_offset + block.element_count;
    for (uint64_t i = 0; i < m_free_blocks.size(); ++i) {
        auto& free_block = m_free_blocks[i];
        if (current_block_end == free_block.element_offset) {
            if ((free_block.element_count + block.element_count) >=
                elements_required) {
                new_block.element_count = elements_required;
                new_block.element_offset = block.element_offset;
                auto growth_delta = elements_required - block.element_count;
#ifndef NDEBUG
                assert(free_block.element_count >= growth_delta &&
                       "Chose inappropriately sized free block, check grow "
                       "block allocator code");
#endif
                free_block.element_count -= growth_delta;
                if (free_block.element_count == 0) {
                    m_free_blocks.erase(m_free_blocks.begin() + i);
                }
                return new_block;
            }
        }
    }
    // Fix for Off by 1 leak
    if (current_block_end == m_end) {
        m_end = block.element_offset;
        m_end_bytes = m_end * sizeof(T);
    }
    new_block = allocate_elements(device, queue, buffer, elements_required);
    auto buffer_copy = vk::BufferCopy2{}
                           .setSrcOffset(block.element_offset * sizeof(T))
                           .setDstOffset(new_block.element_offset * sizeof(T))
                           .setSize(block.element_count * sizeof(T));
    auto copy_buffer = vk::CopyBufferInfo2{}
                           .setSrcBuffer(buffer.m_buffer)
                           .setDstBuffer(buffer.m_buffer)
                           .setRegions(buffer_copy);
    queue.instant_submit(
        device, [&](vk::CommandBuffer cmd) { cmd.copyBuffer2(copy_buffer); });
    free_range(block);
    return new_block;
}

} // namespace effect::api::vulkan

#endif
