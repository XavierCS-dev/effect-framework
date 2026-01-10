#ifndef EFFECT_VULKAN_QUEUE_BUILDER_H
#define EFFECT_VULKAN_QUEUE_BUILDER_H

#include "effect_vulkan/device/device.h"
#include "effect_vulkan/queue/queue.h"
#include <vulkan/vulkan_handles.hpp>
namespace effect::api::vulkan {
class QueueBuilder {
  public:
    Queue build(const Device& device);
};
} // namespace effect::api::vulkan

#endif
