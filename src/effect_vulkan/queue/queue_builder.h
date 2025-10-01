#ifndef EFFECT_VULKAN_QUEUE_BUILDER_H
#define EFFECT_VULKAN_QUEUE_BUILDER_H

#include "VkBootstrap.h"
#include "effect/descriptors/queue_descriptors.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/queue/queue.h"
#include <vulkan/vulkan_handles.hpp>
namespace effect::api::vulkan {
class QueueBuilder {
  public:
    SETTER(bool, graphics_queue, enable)

    bool graphics_queue{};

  public:
    Queue build(vk::Device device, const vkb::Device& vkb_device);
};
} // namespace effect::api::vulkan

#endif
