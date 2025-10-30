#ifndef EFFECT_VULKAN_BUFFER_WRITER_H
#define EFFECT_VULKAN_BUFFER_WRITER_H

#include "effect_vulkan/buffers/buffer.h"
#include <span>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
namespace effect::api::vulkan {

class BufferWriter {
  public:
    BufferWriter(Buffer staging_buffer) : m_staging_buffer{staging_buffer} {}
    template <typename T>
    void write_data(vk::CommandBuffer cmd, const Device& device,
                    std::span<T> data, Buffer& dst);

    void destroy(const Device& device);

  private:
    Buffer m_staging_buffer;
};

} // namespace effect::api::vulkan

#endif
