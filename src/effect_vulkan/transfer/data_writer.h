#ifndef EFFECT_VULKAN_DATA_WRITER_H
#define EFFECT_VULKAN_DATA_WRITER_H

#include "effect/image/image_data.h"
#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/image/image.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/texture/texture.h"
#include "vulkan/vulkan.hpp"
#include <print>
#include <span>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
namespace effect::api::vulkan {

class DataWriter {
  public:
    DataWriter(Buffer staging_buffer)
        : m_staging_buffer{std::move(staging_buffer)} {}
    template <typename T>
    void write_data_direct(const Device& device, const Queue& queue,
                           std::span<T> data, Buffer& dst, size_t dst_offset);

    template <typename T>
    void write_data(const Device& device, const Queue& queue,
                    const std::span<T> data, Buffer& dst, size_t dst_offset);
    void write_image_packed(const Device& device, Texture& texture,
                            const ImageData& data, const Queue& queue,
                            vk::ImageLayout dst_layout);
    void copy_buffers(const Device& device, const Queue& queue,
                      const Buffer& src, Buffer& dst, vk::BufferCopy2 region);

    void destroy(const Device& device);

  private:
    Buffer m_staging_buffer;
};

template <typename T>
void DataWriter::write_data_direct(const Device& device, const Queue& queue,
                                   std::span<T> data, Buffer& dst,
                                   size_t dst_offset) {
    auto data_size = data.size_bytes();
    auto size_needed = dst_offset + data_size;
    if (dst.m_allocation_info.size < size_needed) {
        dst.realloc(device, queue, size_needed + (size_needed / 2));
    }

    vmaCopyMemoryToAllocation(device.allocator(), data.data(), dst.m_allocation,
                              dst_offset, data_size);
    dst.m_end_bytes = size_needed;
    dst.m_size = data.size();
}

template <typename T>
void DataWriter::write_data(const Device& device, const Queue& queue,
                            const std::span<T> data, Buffer& dst,
                            size_t dst_offset) {
    if (dst.host_visible()) {
        write_data_direct(device, queue, data, dst, dst_offset);
        return;
    }
    auto data_size = data.size_bytes();
    auto size_needed = dst_offset + data_size;
    if (m_staging_buffer.m_allocation_info.size < data_size) {
        m_staging_buffer.realloc_no_copy(device, data_size + (data_size / 2));
    }
    if (dst.m_allocation_info.size < size_needed) {
        dst.realloc(device, queue, size_needed + (size_needed / 2));
    }

    vmaCopyMemoryToAllocation(device.allocator(), data.data(),
                              m_staging_buffer.m_allocation, 0, data_size);
    queue.instant_submit(device, [&](vk::CommandBuffer cmd) {
        auto copy_region = vk::BufferCopy{}
                               .setSrcOffset(0)
                               .setDstOffset(dst_offset)
                               .setSize(data_size);
        cmd.copyBuffer(m_staging_buffer.buffer(), dst.buffer(), copy_region);
    });
    dst.m_end_bytes = size_needed;
    dst.m_size = data.size();
}

} // namespace effect::api::vulkan

#endif
