#include "effect_vulkan/descriptors/descriptor_set.hpp"

using namespace effect::renderer::vulkan;

DescriptorSet DescriptorSet::build(const DescriptorSetDesc& desc) {
    auto layout =
        desc.device.device().createDescriptorSetLayout(desc.layout_info);
    return DescriptorSet{
        .set = nullptr,
        .layout = layout,
    };
}
