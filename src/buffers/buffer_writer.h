#ifndef EFFECT_BUFFER_WRITER_H
#define EFFECT_BUFFER_WRITER_H

#include "buffer.h"
#include "command_pool.h"
#include "vma.h"
#include "vulkan_handles.h"
#include <cstdint>
#include <span>
#include <vulkan/vulkan.hpp>

namespace effect {

struct BufferWriteDescriptor {
    void* data{nullptr};
    uint32_t size{};
    uint32_t buffer_offset{};
    Buffer& dst;
};

// Buffer writer will management writing to buffers, copying between buffers
// and resizing buffers...
// Will need to make it a "friend" of buffer
// Chosen to do it this way as I don't want each class to become too bloated
// Probably should have one per frame to reduce waiting of stuff to happen
class BufferWriter {
  public:
    BufferWriter(Buffer staging_buffer) : m_staging_buffer{staging_buffer} {}

    // Copies data to a staging buffer before the GPU
    void write_data(BufferWriteDescriptor write, VmaAllocator allocator,
                    CommandPool& pool);

  private:
    void resize_buffer(Buffer& buffer, VmaAllocator allocator,
                       CommandPool& pool);
    Buffer m_staging_buffer;
};

} // namespace effect

#endif
