#ifndef EFFECT_VULKAN_BUFFER_BUILDER_H
#define EFFECT_VULKAN_BUFFER_BUILDER_H

#include "effect/util/util_macros.h"
#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/device/device.h"
#include <cstddef>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>

namespace effect::api::vulkan {

class BufferBuilder {
  public:
    SETTER(vk::BufferUsageFlags, usage, usage)
    SETTER(size_t, initial_size, size)

    vk::BufferUsageFlags usage{};
    size_t initial_size{};
    Buffer build(const Device& device);

  private:
};

} // namespace effect::api::vulkan

#endif
