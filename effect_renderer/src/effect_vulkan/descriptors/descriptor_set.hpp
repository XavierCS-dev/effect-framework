#ifndef EFFECT_VULKAN_DESCRIPTOR_SET_HPP
#define EFFECT_VULKAN_DESCRIPTOR_SET_HPP

#include "effect_vulkan/device/device.hpp"
#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::renderer::vulkan {

class GPUResources;

struct DescriptorSetDesc {
    vk::DescriptorSetLayoutCreateInfo layout_info{};
};

struct DescriptorSet {
    vk::DescriptorSet set{nullptr};
    vk::DescriptorSetLayout layout{};
    uint32_t slot{};

    static DescriptorSet build(const Device& device,
                               const DescriptorSetDesc& desc);

    friend GPUResources;
    void destroy(const Device& device) { device.device().destroy(layout); }
};

} // namespace effect::renderer::vulkan
#endif
