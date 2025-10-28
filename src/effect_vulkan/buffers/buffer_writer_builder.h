#ifndef EFFECT_VULKAN_BUFFER_WRITER_BUILDER_H
#define EFFECT_VULKAN_BUFFER_WRITER_BUILDER_H

#include "effect_vulkan/buffers/buffer_writer.h"
namespace effect::api::vulkan {

class BufferWriterBuilder {
  public:
    BufferWriter build(const Device& device);

  private:
};
} // namespace effect::api::vulkan

#endif
