#ifndef EFFECT_VULKAN_BUFFER_ALLOCATOR_H
#define EFFECT_VULKAN_BUFFER_ALLOCATOR_H

#include "effect_common/util/util_macros.hpp"
#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/buffers/buffer_builder.h"
#include "effect_vulkan/device/device.h"
#include <algorithm>
#include <cstdint>
#include <print>
#include <source_location>
#include <utility>
#include <vector>

namespace effect::api::vulkan {
struct MemoryBlock {
    uint64_t offset;
    uint64_t length;
};

template <typename T> class BufferAllocator {
  public:
    GETTER(capacity)
    BufferAllocator(uint64_t initial_capacity) : m_capacity{initial_capacity} {}

    void grow_allocation(const Device& device, const Queue& queue,
                         UnmanagedBuffer<T>& buffer, uint64_t amt);
    [[nodiscard]]
    MemoryBlock allocate_block(const Device& device, const Queue& queue,
                               UnmanagedBuffer<T>& buffer, uint64_t length);
    [[nodiscard]]
    MemoryBlock grow_block(const Device& device, const Queue& queue,
                           UnmanagedBuffer<T>& buffer, MemoryBlock block,
                           uint64_t amt);
    void free_block(MemoryBlock block);

    uint64_t capacity_bytes() const;

    // Prevent careless copies
    BufferAllocator& operator=(const BufferAllocator&) = delete;
    BufferAllocator(const BufferAllocator&) = delete;
    BufferAllocator(BufferAllocator&&) = default;
    BufferAllocator& operator=(BufferAllocator&&) = default;
    ~BufferAllocator() = default;

  private:
    void check_double_free(MemoryBlock left, MemoryBlock right);
    uint64_t m_capacity{};
    std::vector<MemoryBlock> m_free_blocks{};
};

template <typename T>
void BufferAllocator<T>::check_double_free(MemoryBlock left,
                                           MemoryBlock right) {
    auto left_end = left.offset + left.length;
    auto right_end = right.offset + right.length;
    assert((left.offset >= right_end || right.offset >= left_end) &&
           "Double free detected!");
}

template <typename T>
void BufferAllocator<T>::grow_allocation(const Device& device,
                                         const Queue& queue,
                                         UnmanagedBuffer<T>& buffer,
                                         uint64_t amt) {
    auto to_alloc = std::max(m_capacity + amt, m_capacity + (m_capacity / 2));
    auto new_buffer = BufferBuilder<T>{}
                          .set_buffer_type(buffer.m_buffer_type)
                          .set_initial_size(to_alloc)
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
    auto old_capacity = m_capacity;
    buffer.destroy(device);
    buffer = std::move(new_buffer);
    m_capacity = buffer.m_allocation_info.size / sizeof(T);
    auto extra_block = MemoryBlock{.offset = old_capacity + amt,
                                   .length = m_capacity - (old_capacity + amt)};
    if (extra_block.length > 0) {
        free_block(extra_block);
    }
}

template <typename T>
MemoryBlock BufferAllocator<T>::allocate_block(const Device& device,
                                               const Queue& queue,
                                               UnmanagedBuffer<T>& buffer,
                                               uint64_t length) {
    auto new_block = MemoryBlock{};
    for (size_t i = 0; i < m_free_blocks.size(); ++i) {
        auto& free_block = m_free_blocks[i];
        if (free_block.length == length) {
            new_block = free_block;
            m_free_blocks.erase(m_free_blocks.begin() + i);
            return new_block;
        } else if (free_block.length > length) {
            new_block.offset = free_block.offset;
            new_block.length = length;
            free_block.length -= length;
            free_block.offset += length;
            return new_block;
        }
    }
    auto old_cap = m_capacity;
    grow_allocation(device, queue, buffer, length);
    new_block.offset = old_cap;
    new_block.length = length;
    return new_block;
}

template <typename T> void BufferAllocator<T>::free_block(MemoryBlock block) {
    for (auto& free_block : m_free_blocks) {
        check_double_free(free_block, block);
    }
    bool inserted = false;
    auto block_end = block.offset + block.length;
    for (size_t i = 0; i < m_free_blocks.size(); ++i) {
        auto& current_block = m_free_blocks[i];
        auto current_block_end = current_block.offset + current_block.length;
        if (block_end == current_block.offset) {
            current_block.offset = block.offset;
            current_block.length += block.length;
            inserted = true;
            break;
        } else if (block.offset == current_block_end) {
            current_block.length += block.length;
            inserted = true;
            break;
        }
    }
    if (!inserted) {
        for (size_t i = 0; i < m_free_blocks.size(); ++i) {
            auto& current_block = m_free_blocks[i];
            if (current_block.offset > block_end) {
                m_free_blocks.insert(m_free_blocks.begin() + i, block);
                inserted = true;
                break;
            }
        }
    }
    if (!inserted) {
        m_free_blocks.push_back(block);
    }

    std::vector<MemoryBlock> new_free_blocks{};
    new_free_blocks.reserve(m_free_blocks.size());
    for (auto& free_block : m_free_blocks) {
        if (new_free_blocks.empty()) {
            new_free_blocks.push_back(free_block);
            continue;
        }
        auto& prev_block = new_free_blocks.back();
        auto prev_end = prev_block.offset + prev_block.length;
        if (prev_end == free_block.offset) {
            prev_block.length += free_block.length;
        } else {
            new_free_blocks.push_back(free_block);
        }
    }
    m_free_blocks = std::move(new_free_blocks);
}

template <typename T>
MemoryBlock BufferAllocator<T>::grow_block(const Device& device,
                                           const Queue& queue,
                                           UnmanagedBuffer<T>& buffer,
                                           MemoryBlock block, uint64_t amt) {
    for (auto& free_block : m_free_blocks) {
        check_double_free(block, free_block);
    }
    MemoryBlock new_block{};
    auto block_end = block.offset + block.length;
    for (size_t i = 0; i < m_free_blocks.size(); ++i) {
        auto& free_block = m_free_blocks[i];
        if (block_end == free_block.offset) {
            if (free_block.length == amt) {
                m_free_blocks.erase(m_free_blocks.begin() + i);
                new_block.offset = block.offset;
                new_block.length = block.length + amt;
                return new_block;
            } else if (free_block.length > amt) {
                free_block.length -= amt;
                free_block.offset += amt;
                new_block.offset = block.offset;
                new_block.length = block.length + amt;
                return new_block;
            }
        }
    }
    // Unable to grow in place, revert to allocate block.
    new_block = allocate_block(device, queue, buffer, block.length + amt);
    queue.instant_submit(device, [&](vk::CommandBuffer cmd) {
        auto buffer_copy = vk::BufferCopy2{}
                               .setSrcOffset(block.offset * sizeof(T))
                               .setDstOffset(new_block.offset * sizeof(T))
                               .setSize(block.length * sizeof(T));
        auto copy_info = vk::CopyBufferInfo2{}
                             .setSrcBuffer(buffer.m_buffer)
                             .setDstBuffer(buffer.m_buffer)
                             .setRegions(buffer_copy);
        cmd.copyBuffer2(copy_info);
    });
    free_block(block);
    return new_block;
}

template <typename T> uint64_t BufferAllocator<T>::capacity_bytes() const {
    return m_capacity * sizeof(T);
}

} // namespace effect::api::vulkan

#endif
