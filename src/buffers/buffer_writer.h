#ifndef EFFECT_BUFFER_WRITER_H
#define EFFECT_BUFFER_WRITER_H

#include "buffer.h"
#include "commands.h"
#include "vk_mem_alloc.h"
#include "vulkan_handles.h"
#include <cstdint>
#include <optional>
#include <vulkan/vulkan.hpp>

namespace effect {

struct BufferWriteDescriptor {
    void* data;
    uint32_t size;
    uint32_t buffer_offset;
    Buffer& dst;
};

// Buffer writer will management writing to buffers, copying between buffers
// and resizing buffers...
// Will need to make it a "friend" of buffer
// Chosen to do it this way as I don't want each class to become too bloated
// Probably should have one per frame to reduce waiting of stuff to happen
class BufferWriter {
  public:
    BufferWriter(Buffer staging_buffer) : m_staging_buffer{staging_buffer} {};

    // Copies data to a staging buffer before the GPU
    void write_data(BufferWriteDescriptor write, VmaAllocator allocator,
                    CommandPool& pool, VulkanHandles& handles);

    /// Copies data directly to the GPU, requires HOT_VISIBLE | DEVICE_LOCAL
    // Resizable BAR recommended
    // Write data direct will require introducing extra synchronisation
    void write_data_direct();
    // Called at the end of a frame, after reset_buffers
    void reset_staging_buffer_head();

  private:
    void resize_buffer(Buffer& buffer);
    // Probably no need to clear this, as unused data will be overriten or not
    // referenced
    Buffer m_staging_buffer;
    uint32_t m_staging_buffer_head{};
};

class BufferWriterBuilder {
  public:
    BufferWriterBuilder& set_queue_family_indices(std::span<uint32_t> indices);

    std::span<uint32_t> queue_family_indices{};
    BufferWriter build(VmaAllocator allocator);
};

} // namespace effect

#endif
