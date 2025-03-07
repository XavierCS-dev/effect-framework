#ifndef EFFECT_QUEUE_DATA_H
#define EFFECT_QUEUE_DATA_H

#include "VkBootstrap.h"
#include "util_macros.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect {

struct Queue {
    vk::Queue queue;
    uint32_t queue_family;
};

class QueueBuilder {
  public:
    SETTER(vkb::QueueType, queue_type, queue_type)
    vkb::QueueType queue_type{vkb::QueueType::graphics};
    Queue build(vkb::Device& vkb_device);
};

} // namespace effect

#endif
