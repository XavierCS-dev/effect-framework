#ifndef EFFECT_VULKAN_DESCRIPTOR_SET_H
#define EFFECT_VULKAN_DESCRIPTOR_SET_H

#include "effect_vulkan/device/device.h"
#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

struct DescriptorSetDesc {
    const Device& device;
    vk::DescriptorSetLayoutCreateInfo layout_info{};
};

struct DescriptorSet {
    vk::DescriptorSet set{nullptr};
    vk::DescriptorSetLayout layout{};
    uint32_t slot{};

    static DescriptorSet build(const DescriptorSetDesc& desc);

    void destroy(const Device& device) { device.device().destroy(layout); }
};

} // namespace effect::api::vulkan
#endif
