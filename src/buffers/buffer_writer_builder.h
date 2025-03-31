#ifndef EFFECT_BUFFER_WRITER_BUILDER_H
#define EFFECT_BUFFER_WRITER_BUILDER_H

#include "buffer_writer.h"
#include "vma.h"
#include "vulkan_handles.h"
namespace effect {
class BufferWriterBuilder {
  public:
    BufferWriter build(VulkanHandles& handles, VmaAllocator allocator);
};
} // namespace effect

#endif
