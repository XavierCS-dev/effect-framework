#include "effect_vulkan/descriptors/descriptor_set.h"
#include "effect_vulkan/descriptors/descriptor_set_builder.h"

using namespace effect::api::vulkan;

DescriptorSet DescriptorSetBuilder::build(const Device& device) {
    auto layout = device.device().createDescriptorSetLayout(layout_info);
    return DescriptorSet{
        .set = nullptr,
        .layout = layout,
    };
}
