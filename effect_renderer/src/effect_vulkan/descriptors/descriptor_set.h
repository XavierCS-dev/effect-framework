#ifndef EFFECT_VULKAN_DESCRIPTOR_SET_H
#define EFFECT_VULKAN_DESCRIPTOR_SET_H

#include "effect_vulkan/device/device.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {
struct DescriptorSet {
    vk::DescriptorSet set{nullptr};
    vk::DescriptorSetLayout layout{};
    uint32_t slot{};

    void destroy(const Device& device) { device.device().destroy(layout); }
};

} // namespace effect::api::vulkan
#endif
