#ifndef EFFECT_VULKAN_DESCRIPTOR_SET_H
#define EFFECT_VULKAN_DESCRIPTOR_SET_H

#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {
struct DescriptorSet {
    uint64_t id{};
    vk::DescriptorSet set{};
    vk::DescriptorSetLayout layout{};
};

} // namespace effect::api::vulkan
#endif
