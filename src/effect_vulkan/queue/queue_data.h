#ifndef EFFECT_VULKAN_QUEUE_DATA_H
#define EFFECT_VULKAN_QUEUE_DATA_H

#include "VkBootstrap.h"
#include "effect/util/util_macros.h"
#include <cstdint>
#include <vulkan/vulkan.hpp>

namespace effect::api::vulkan {
struct QueueData {
    vk::Queue queue;
    uint32_t queue_family;
};

class QueueDataBuilder {
  public:
    SETTER(vkb::QueueType, queue_type, queue_type)
    vkb::QueueType queue_type{vkb::QueueType::graphics};
    QueueData build(vkb::Device& vkb_device);
};

} // namespace effect::api::vulkan

#endif
