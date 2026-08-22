#ifndef EFFECT_VULKAN_DESCRIPTOR_SET_HPP
#define EFFECT_VULKAN_DESCRIPTOR_SET_HPP

#include "effect_vulkan/image/image.hpp"
#include "vulkan/vulkan.hpp"
#include <optional>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::renderer::vulkan {

struct DescriptorSetLayoutDesc {
    vk::DescriptorSetLayoutCreateInfo layout_info{};
};

struct DescriptorSet {
    vk::DescriptorSet set{nullptr};
};

struct DescriptorWriteDesc {
    vk::DescriptorType type{};
    uint32_t binding{};
    uint32_t array_element{};
    vk::ImageLayout image_layout{};
    vk::ImageView image_view{nullptr};
    vk::Sampler sampler{nullptr};
};

struct DescriptorSetLayout {
    vk::DescriptorSetLayout layout;
};

} // namespace effect::renderer::vulkan
#endif
