#ifndef EFFECT_VULKAN_DATA_WRITER_H
#define EFFECT_VULKAN_DATA_WRITER_H

#include "effect/debug/logger.h"
#include "effect/image/image_data.h"
#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/common.h"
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
    DataWriter(Buffer<T> staging_buffer)
        : m_staging_buffer{std::move(staging_buffer)} {}
    template <typename T>
    void write_data(const Device& device, const Queue& queue,
                    const std::span<T> data, Buffer<T>& dst, size_t dst_offset);
    template <typename T>
    void write_block(const Device& device, const Queue& queue,
                     const std::span<T> data, Buffer<T>& dst, size_t block_size,
                     size_t dst_offset);
    template <typename T>
    void write_block_direct(const Device& device, const Queue& queue,
                            const std::span<T> data, Buffer<T>& dst,
                            size_t block_size, size_t dst_offset);
    template <typename T, typename U>
    void write_bytes(const Device& device, const Queue& queue,
                     const std::span<T> data, Buffer<U>& dst,
                     size_t dst_offset_bytes);
    void write_image_packed(const Device& device, Texture& texture,
                            const ImageData& data, const Queue& queue,
                            vk::ImageLayout dst_layout);
    template <typename T, typename U>
    void copy_buffers(const Device& device, const Queue& queue,
                      const Buffer<T>& src, Buffer<U>& dst,
                      vk::BufferCopy2 region, size_t block_size);

    void destroy(const Device& device);

  private:
    Buffer<uint8_t> m_staging_buffer;
};

template <typename T>
void DataWriter::write_block_direct(const Device& device, const Queue& queue,
                                    const std::span<T> data, Buffer<T>& dst,
                                    size_t block_size, size_t element_offset) {
    assert(data.size() <= block_size);
    auto data_size = data.size_bytes();
    auto element_size = element_offset + block_size;
    auto size_needed = element_size * sizeof(T);
    if (dst.m_allocation_info.size < size_needed) {
        dst.realloc(device, queue, size_needed);
    }

    vmaCopyMemoryToAllocation(device.allocator(), data.data(), dst.m_allocation,
                              element_offset * sizeof(T), data_size);
    if (dst.m_end_bytes < size_needed) {
        dst.m_end_bytes = size_needed;
        dst.m_end = element_size;
    }
}

template <typename T>
void DataWriter::write_block(const Device& device, const Queue& queue,
                             const std::span<T> data, Buffer<T>& dst,
                             size_t block_size, size_t element_offset) {
    assert(data.size() <= block_size);
    if (dst.host_visible()) {
        write_block_direct(device, queue, data, dst, block_size,
                           element_offset);
        return;
    }
    auto data_size = data.size_bytes();
    auto element_size = element_offset + block_size;
    auto size_needed = element_size * sizeof(T);
    if (m_staging_buffer.m_allocation_info.size < data_size) {
        m_staging_buffer.realloc_no_copy(device, data_size);
    }
    if (dst.m_allocation_info.size < size_needed) {
        dst.realloc(device, queue, size_needed);
    }

    vmaCopyMemoryToAllocation(device.allocator(), data.data(),
                              m_staging_buffer.m_allocation, 0, data_size);
    queue.instant_submit(device, [&](vk::CommandBuffer cmd) {
        auto copy_region = vk::BufferCopy{}
                               .setSrcOffset(0)
                               .setDstOffset(element_offset * sizeof(T))
                               .setSize(data_size);
        cmd.copyBuffer(m_staging_buffer.buffer(), dst.buffer(), copy_region);
    });
    if (dst.m_end_bytes < size_needed) {
        dst.m_end_bytes = size_needed;
        dst.m_end = element_size;
    }
}

template <typename T>
void DataWriter::write_data(const Device& device, const Queue& queue,
                            const std::span<T> data, Buffer<T>& dst,
                            size_t element_offset) {
    write_block(device, queue, data, dst, data.size(), element_offset);
}

template <typename T, typename U>
void DataWriter::write_bytes(const Device& device, const Queue& queue,
                             const std::span<T> data, Buffer<U>& dst,
                             size_t dst_offset_bytes) {
#ifndef NDEBUG
    if (dst.m_buffer_type != BufferType::eStaging) {
        effect::log_err("Write_bytes is being used to upload data to "
                        "buffers that aren't marked as staging.",
                        std::source_location::current(), true);
    }
#endif
    auto data_size = data.size_bytes();
    auto element_size =
        (dst_offset_bytes / sizeof(U)) + (data_size / sizeof(U));
    auto size_needed = dst_offset_bytes + data.size_bytes();
    if (dst.m_allocation_info.size < size_needed) {
        dst.realloc(device, queue, size_needed / sizeof(U));
    }

    vmaCopyMemoryToAllocation(device.allocator(), data.data(), dst.m_allocation,
                              dst_offset_bytes, data_size);
    if (dst.m_end_bytes < size_needed) {
        dst.m_end_bytes = size_needed;
        dst.m_end = element_size;
    }
}

template <typename T, typename U>
void DataWriter::copy_buffers(const Device& device, const Queue& queue,
                              const Buffer<T>& src, Buffer<U>& dst,
                              vk::BufferCopy2 region, size_t block_size_bytes) {
    auto element_size =
        (block_size_bytes / sizeof(U)) + (region.dstOffset / sizeof(U));
    auto size_needed = region.dstOffset + block_size_bytes;
    if (dst.m_allocation_info.size < size_needed) {
        dst.realloc(device, queue, size_needed / sizeof(U));
    }
    auto copy_buffer_info = vk::CopyBufferInfo2{}
                                .setRegions(region)
                                .setSrcBuffer(src.buffer())
                                .setDstBuffer(dst.buffer());
    queue.instant_submit(device, [&](vk::CommandBuffer cmd) {
        cmd.copyBuffer2(copy_buffer_info);
    });

    if (dst.m_end_bytes < size_needed) {
        dst.m_end_bytes = size_needed;
        dst.m_end = element_size;
    }
}

} // namespace effect::api::vulkan

#endif
