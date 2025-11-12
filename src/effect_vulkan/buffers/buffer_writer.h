#ifndef EFFECT_VULKAN_BUFFER_WRITER_H
#define EFFECT_VULKAN_BUFFER_WRITER_H

#include "effect_vulkan/buffers/buffer.h"
#include <span>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
namespace effect::api::vulkan {

class BufferWriter {
  public:
    BufferWriter(Buffer staging_buffer)
        : m_staging_buffer{std::move(staging_buffer)} {}
    template <typename T>
    void write_data_direct(const Device& device, std::span<T> data,
                           Buffer& dst);

    void destroy(const Device& device);

  private:
    Buffer m_staging_buffer;
};

template <typename T>
void BufferWriter::write_data_direct(const Device& device, std::span<T> data,
                                     Buffer& dst) {
    auto data_size = data.size_bytes();
    if (dst.m_allocation_info.size < data_size) {
        dst.realloc_no_copy(device, data_size);
    }

    vmaCopyMemoryToAllocation(device.allocator(), data.data(), dst.m_allocation,
                              0, data_size);
}

} // namespace effect::api::vulkan

#endif
