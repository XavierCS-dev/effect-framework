#include "effect_vulkan/descriptors/descriptor_set.hpp"

using namespace effect::renderer::vulkan;

DescriptorSet DescriptorSet::build(const Device& device,
                                   const DescriptorSetDesc& desc) {
    auto layout = device.device().createDescriptorSetLayout(desc.layout_info);
    return DescriptorSet{
        .set = nullptr,
        .layout = layout,
    };
}
