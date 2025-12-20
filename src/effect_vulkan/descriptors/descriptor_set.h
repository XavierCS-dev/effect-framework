#ifndef EFFECT_VULKAN_DESCRIPTOR_SET_H
#define EFFECT_VULKAN_DESCRIPTOR_SET_H

#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {
struct DescriptorSet {
    vk::DescriptorSet set{nullptr};
    vk::DescriptorSetLayout layout{};
    uint32_t slot{};
};

} // namespace effect::api::vulkan
#endif
