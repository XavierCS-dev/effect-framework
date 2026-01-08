#ifndef EFFECT_VULKAN_DATA_WRITER_H
#define EFFECT_VULKAN_DATA_WRITER_H

#include "effect/debug/logger.h"
#include "effect/image/image_data.h"
#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/buffers/buffer_allocator.h"
#include "effect_vulkan/common.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/image/image.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/texture/texture.h"
#include "vulkan/vulkan.hpp"
#include <cassert>
#include <print>
#include <span>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
namespace effect::api::vulkan {

class DataWriter {
  public:
    template <typename T>
    DataWriter(ManagedBuffer<T> staging_buffer)
        : m_staging_buffer{std::move(staging_buffer)} {}
    template <typename T>
    [[nodiscard]]
    MemoryBlock write_data(const Device& device, const Queue& queue,
                           const std::span<T> data, UnmanagedBuffer<T>& dst,
                           BufferAllocator<T>& dst_allocator,
                           MemoryBlock block);
    template <typename T>
    [[nodiscard]]
    MemoryBlock write_data(const Device& device, const Queue& queue,
                           const std::span<T> data, UnmanagedBuffer<T>& dst,
                           BufferAllocator<T>& dst_allocator);

    template <typename T>
    [[nodiscard]]
    MemoryBlock write_bytes(const Device& device, const Queue& queue,
                            const std::span<T> data,
                            UnmanagedBuffer<uint8_t>& dst,
                            BufferAllocator<uint8_t>& dst_allocator);

    template <typename T>
    void write_unchecked(const Device& device, const Queue& queue,
                         const std::span<T> data, UnmanagedBuffer<T>& dst,
                         uint64_t offset);
    void write_image_packed(const Device& device, Texture& texture,
                            const ImageData& data, const Queue& queue,
                            vk::ImageLayout dst_layout);
    template <typename T, typename U>
    void copy_buffers(const Device& device, const Queue& queue,
                      const UnmanagedBuffer<T>& src, UnmanagedBuffer<U>& dst,
                      BufferAllocator<U>& dst_allocator, vk::BufferCopy2 region,
                      size_t block_size);

    void destroy(const Device& device);

  private:
    template <typename T>
    void m_write_block(const Device& device, const Queue& queue,
                       const std::span<T> data, UnmanagedBuffer<T>& dst,
                       MemoryBlock block);
    template <typename T>
    void m_write_block_direct(const Device& device, const std::span<T> data,
                              UnmanagedBuffer<T>& dst, MemoryBlock block);

    ManagedBuffer<uint8_t> m_staging_buffer;
};

template <typename T>
MemoryBlock
DataWriter::write_data(const Device& device, const Queue& queue,
                       const std::span<T> data, UnmanagedBuffer<T>& dst,
                       BufferAllocator<T>& dst_allocator, MemoryBlock block) {
    if (block.element_count < data.size()) {
        block =
            dst_allocator.grow_block(device, queue, dst, block, data.size());
    }
    if (dst.host_visible()) {
        m_write_block_direct(device, data, dst, block);
    } else {
        m_write_block(device, queue, data, dst, block);
    }
    return block;
}

template <typename T>
MemoryBlock DataWriter::write_data(const Device& device, const Queue& queue,
                                   const std::span<T> data,
                                   UnmanagedBuffer<T>& dst,
                                   BufferAllocator<T>& dst_allocator) {
    auto block =
        dst_allocator.allocate_elements(device, queue, dst, data.size());
    return write_data<T>(device, queue, data, dst, dst_allocator, block);
}

template <typename T>
void DataWriter::m_write_block_direct(const Device& device,
                                      const std::span<T> data,
                                      UnmanagedBuffer<T>& dst,
                                      MemoryBlock block) {
    vmaCopyMemoryToAllocation(device.allocator(), data.data(), dst.m_allocation,
                              block.element_offset * sizeof(T),
                              data.size_bytes());
}

template <typename T>
void DataWriter::m_write_block(const Device& device, const Queue& queue,
                               const std::span<T> data, UnmanagedBuffer<T>& dst,
                               MemoryBlock block) {
    if (m_staging_buffer.unmanaged().m_allocation_info.size <
        data.size_bytes()) {
        m_staging_buffer.allocator().realloc_no_copy(
            device, m_staging_buffer.unmanaged(), data.size_bytes());
    }

    vmaCopyMemoryToAllocation(device.allocator(), data.data(),
                              m_staging_buffer.unmanaged().m_allocation, 0,
                              data.size_bytes());
    queue.instant_submit(device, [&](vk::CommandBuffer cmd) {
        auto copy_region = vk::BufferCopy{}
                               .setSrcOffset(0)
                               .setDstOffset(block.element_offset * sizeof(T))
                               .setSize(data.size_bytes());
        cmd.copyBuffer(m_staging_buffer.unmanaged().m_buffer, dst.buffer(),
                       copy_region);
    });
}

template <typename T>
MemoryBlock DataWriter::write_bytes(const Device& device, const Queue& queue,
                                    const std::span<T> data,
                                    UnmanagedBuffer<uint8_t>& dst,
                                    BufferAllocator<uint8_t>& dst_allocator) {
#ifndef NDEBUG
    if (dst.m_buffer_type != BufferType::eStaging) {
        effect::log_err("Write_bytes is being used to upload data to "
                        "buffers that aren't marked as staging.",
                        std::source_location::current(), true);
    }
#endif
    auto dst_block =
        dst_allocator.allocate_elements(device, queue, dst, data.size_bytes());

    vmaCopyMemoryToAllocation(device.allocator(), data.data(), dst.m_allocation,
                              dst_block.element_offset, data.size_bytes());
    return dst_block;
}

template <typename T, typename U>
void DataWriter::copy_buffers(const Device& device, const Queue& queue,
                              const UnmanagedBuffer<T>& src,
                              UnmanagedBuffer<U>& dst,
                              BufferAllocator<U>& dst_allocator,
                              vk::BufferCopy2 region, size_t block_size_bytes) {
    auto size_needed = region.dstOffset + block_size_bytes;
    if (dst.m_allocation_info.size < size_needed) {
        dst_allocator.realloc(device, queue, dst, size_needed / sizeof(U));
    }
    auto copy_buffer_info = vk::CopyBufferInfo2{}
                                .setRegions(region)
                                .setSrcBuffer(src.buffer())
                                .setDstBuffer(dst.buffer());
    queue.instant_submit(device, [&](vk::CommandBuffer cmd) {
        cmd.copyBuffer2(copy_buffer_info);
    });
}

template <typename T>
void DataWriter::write_unchecked(const Device& device, const Queue& queue,
                                 const std::span<T> data,
                                 UnmanagedBuffer<T>& dst, uint64_t offset) {
    if (dst.host_visible()) {
        vmaCopyMemoryToAllocation(device.allocator(), data.data(),
                                  dst.m_allocation, offset, data.size_bytes());
    } else {
        if (m_staging_buffer.unmanaged().m_allocation_info.size <
            data.size_bytes()) {
            m_staging_buffer.allocator().realloc(
                device, queue, m_staging_buffer.unmanaged(), data.size_bytes());
        }
        vmaCopyMemoryToAllocation(device.allocator(), data.data(),
                                  m_staging_buffer.unmanaged().m_allocation, 0,
                                  data.size_bytes());
        queue.instant_submit(device, [&](vk::CommandBuffer cmd) {
            auto copy_region =
                vk::BufferCopy{}.setSrcOffset(0).setDstOffset(offset).setSize(
                    data.size_bytes());
            cmd.copyBuffer(m_staging_buffer.buffer(), dst.buffer(),
                           copy_region);
        });
    }
}

} // namespace effect::api::vulkan

#endif
