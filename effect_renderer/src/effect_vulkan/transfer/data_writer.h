#ifndef EFFECT_VULKAN_DATA_WRITER_H
#define EFFECT_VULKAN_DATA_WRITER_H

#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/buffers/buffer_allocator.h"
#include "effect_vulkan/buffers/buffer_builder.h"
#include "effect_vulkan/common.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/image/image.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/texture/texture.h"
#include "vulkan/vulkan.hpp"
#include <cassert>
#include <effect_common/debug/logger.hpp>
#include <effect_renderer/image/image_data.hpp>
#include <span>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
namespace effect::api::vulkan {

struct ImageWriteInfo {
    vk::ImageLayout src_layout;
    vk::ImageLayout dst_layout;
    uint32_t target_level;
};

struct ImageBlitInfo {
    vk::ImageLayout src_layout;
    vk::ImageLayout dst_old_layout;
    vk::ImageLayout dst_new_layout;
    uint32_t src_level;
    uint32_t dst_level;
    vk::Filter filter;
    vk::Offset3D src_offset;
    vk::Offset3D dst_offset;
};

struct DataWriterDesc {
    const Device& device;
};

class DataWriter {
  public:
    template <typename T>
    DataWriter(ManagedBuffer<T> staging_buffer)
        : m_staging_buffer{std::move(staging_buffer)} {}

    static DataWriter build(const DataWriterDesc& desc);

    /// Write data to a buffer, to a location which is decided by its allocator
    template <typename T>
    [[nodiscard]]
    MemoryBlock write_data(const Device& device, const Queue& queue,
                           const std::span<T> data, UnmanagedBuffer<T>& dst,
                           BufferAllocator<T>& dst_allocator,
                           MemoryBlock block);
    /// Write data to a buffer, to a location which is decided by its allocator
    template <typename T>
    [[nodiscard]]
    MemoryBlock write_data(const Device& device, const Queue& queue,
                           const std::span<T> data, UnmanagedBuffer<T>& dst,
                           BufferAllocator<T>& dst_allocator);

    /// Write data to a staging buffer
    template <typename T>
    [[nodiscard]]
    MemoryBlock write_bytes(const Device& device, const Queue& queue,
                            const std::span<T> data,
                            UnmanagedBuffer<uint8_t>& dst,
                            BufferAllocator<uint8_t>& dst_allocator);

    /// Write data to a buffer with no checks, not even on size.
    template <typename T>
    void write_unchecked(const Device& device, const Queue& queue,
                         const std::span<T> data, UnmanagedBuffer<T>& dst,
                         uint64_t element_offset);
    void write_image_packed(const Device& device, const Image& image,
                            const renderer::ImageData& data, const Queue& queue,
                            ImageWriteInfo write_info);
    void blit_image(const Device& device, const Queue& queue, const Image& src,
                    const Image& dst, ImageBlitInfo blit_info);
    /// Copy between two unmanaged buffers based on a given region
    template <typename T, typename U>
    void copy_unmanaged_buffers(const Device& device, const Queue& queue,
                                const UnmanagedBuffer<T>& src,
                                UnmanagedBuffer<U>& dst, vk::BufferCopy2 region,
                                size_t block_size);
    /// Write to an unmanaged buffer at a given offset. The buffer will be grown
    /// as necessary
    template <typename T>
    void write_unmanaged(const Device& device, const Queue& queue,
                         std::span<T> data, UnmanagedBuffer<T>& dst,
                         uint64_t element_offset);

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
    if (block.length < data.size()) {
        block = dst_allocator.grow_block(device, queue, dst, block,
                                         data.size() - block.length);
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
    auto block = dst_allocator.allocate_block(device, queue, dst, data.size());
    return write_data<T>(device, queue, data, dst, dst_allocator, block);
}

template <typename T>
void DataWriter::m_write_block_direct(const Device& device,
                                      const std::span<T> data,
                                      UnmanagedBuffer<T>& dst,
                                      MemoryBlock block) {
    vmaCopyMemoryToAllocation(device.allocator(), data.data(), dst.m_allocation,
                              block.offset * sizeof(T), data.size_bytes());
}

template <typename T>
void DataWriter::m_write_block(const Device& device, const Queue& queue,
                               const std::span<T> data, UnmanagedBuffer<T>& dst,
                               MemoryBlock block) {
    if (m_staging_buffer.unmanaged().m_allocation_info.size <
        data.size_bytes()) {
        m_staging_buffer.allocator().grow_allocation(
            device, queue, m_staging_buffer.unmanaged(),
            data.size_bytes() - m_staging_buffer.allocator().capacity());
    }

    vmaCopyMemoryToAllocation(device.allocator(), data.data(),
                              m_staging_buffer.unmanaged().m_allocation, 0,
                              data.size_bytes());
    queue.instant_submit(device, [&](vk::CommandBuffer cmd) {
        auto copy_region = vk::BufferCopy{}
                               .setSrcOffset(0)
                               .setDstOffset(block.offset * sizeof(T))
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
        dst_allocator.allocate_block(device, queue, dst, data.size_bytes());

    vmaCopyMemoryToAllocation(device.allocator(), data.data(), dst.m_allocation,
                              dst_block.offset, data.size_bytes());
    return dst_block;
}

template <typename T, typename U>
void DataWriter::copy_unmanaged_buffers(
    const Device& device, const Queue& queue, const UnmanagedBuffer<T>& src,
    UnmanagedBuffer<U>& dst, vk::BufferCopy2 region, size_t block_size_bytes) {
    auto size_needed = region.dstOffset + block_size_bytes;
    if (dst.m_allocation_info.size < size_needed) {
        auto to_alloc = std::max(
            (dst.m_allocation_info.size + dst.m_allocation_info.size / 2) /
                sizeof(U),
            size_needed / sizeof(U));
        auto new_buffer = BufferBuilder<U>{}
                              .set_buffer_type(dst.m_buffer_type)
                              .set_initial_size(to_alloc)
                              .build_unmanaged(device);
        queue.instant_submit(device, [&](vk::CommandBuffer cmd) {
            auto buffer_copy =
                vk::BufferCopy2{}.setSrcOffset(0).setDstOffset(0).setSize(
                    dst.m_allocation_info.size);
            auto copy_info = vk::CopyBufferInfo2{}
                                 .setSrcBuffer(dst.m_buffer)
                                 .setDstBuffer(new_buffer.m_buffer)
                                 .setRegions(buffer_copy);
            cmd.copyBuffer2(copy_info);
        });

        dst.destroy(device);
        dst = std::move(new_buffer);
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
                                  dst.m_allocation, offset * sizeof(T),
                                  data.size_bytes());
    } else {
        if (m_staging_buffer.unmanaged().m_allocation_info.size <
            data.size_bytes()) {
            m_staging_buffer.allocator().grow_allocation(
                device, queue, m_staging_buffer.unmanaged(),
                data.size_bytes() - m_staging_buffer.allocator().capacity());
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

template <typename T>
void DataWriter::write_unmanaged(const Device& device, const Queue& queue,
                                 const std::span<T> data,
                                 UnmanagedBuffer<T>& dst, uint64_t offset) {
    auto size_needed = data.size_bytes() + (offset * sizeof(T));
    if (dst.m_allocation_info.size < size_needed) {
        auto new_buffer = BufferBuilder<T>{}
                              .set_buffer_type(dst.m_buffer_type)
                              .set_initial_size(data.size() + offset)
                              .build_unmanaged(device);
        queue.instant_submit(device, [&](vk::CommandBuffer cmd) {
            auto region =
                vk::BufferCopy2{}.setSrcOffset(0).setDstOffset(0).setSize(
                    dst.m_allocation_info.size);
            auto copy = vk::CopyBufferInfo2{}
                            .setSrcBuffer(dst.buffer())
                            .setDstBuffer(new_buffer.buffer())
                            .setRegions(region);
            cmd.copyBuffer2(copy);
        });
        dst.destroy(device);
        dst = std::move(new_buffer);
        write_unchecked(device, queue, data, dst, offset);
    }
}

} // namespace effect::api::vulkan

#endif
