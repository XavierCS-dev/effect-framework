#ifndef EFFECT_BUFFER_WRITER_H
#define EFFECT_BUFFER_WRITER_H

#include "buffer.h"
#include "command_pool.h"
#include "util_macros.h"
#include "vma.h"
#include "vulkan_handles.h"
#include <cstdint>
#include <span>
#include <vulkan/vulkan.hpp>

namespace effect {

struct BufferWriteDescriptor {
    SETTER(void*, data, data)
    SETTER(uint32_t, size, size)
    SETTER(uint32_t, buffer_offset, offset)
    SETTER(Buffer&, dst, dst)

    BufferWriteDescriptor(Buffer& dst) : dst{dst} {};

    void* data{nullptr};
    uint32_t size{};
    uint32_t buffer_offset{};
    Buffer& dst;
};

// For now, I will ignore the staging buffer
class BufferWriter {
  public:
    BufferWriter(Buffer staging_buffer) : m_staging_buffer{staging_buffer} {}

    // Copies data to a staging buffer before the GPU
    void write_data(BufferWriteDescriptor write, VmaAllocator allocator,
                    VulkanHandles& handles);

  private:
    void resize_buffer(Buffer& buffer, VmaAllocator allocator,
                       VulkanHandles& handles, uint32_t new_size);
    Buffer m_staging_buffer;
};

} // namespace effect

#endif
