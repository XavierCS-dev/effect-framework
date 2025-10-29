#ifndef EFFECT_VULKAN_BUFFER_BUILDER_H
#define EFFECT_VULKAN_BUFFER_BUILDER_H

#include "effect/util/util_macros.h"
#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/device/device.h"
#include <cstddef>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>

namespace effect::api::vulkan {

enum class BufferType {
    eVertex,
    eIndex,
    eHostStaging,
};

class BufferBuilder {
  public:
    SETTER(size_t, initial_size, size)
    SETTER(BufferType, buffer_type, type)

    size_t initial_size{};
    BufferType buffer_type{};
    Buffer build(const Device& device);

  private:
};

} // namespace effect::api::vulkan

#endif
