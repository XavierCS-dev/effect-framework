#ifndef EFFECT_QUEUE_DATA_H
#define EFFECT_QUEUE_DATA_H

#include "VkBootstrap.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect {

struct QueueData {
    vk::Queue queue;
    uint32_t queue_family;
};

namespace init {

QueueData get_queue_data(const vkb::Device &vkb_device,
                         vkb::QueueType queue_type);

}

} // namespace effect

#endif
