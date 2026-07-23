#include "effect_vulkan/descriptors/descriptor_pool.hpp"

using namespace effect::renderer::vulkan;

DescriptorPool DescriptorPool::build(const Device& device,
                                     const DescriptorPoolDesc& desc) {
    uint32_t max_sets{0};
    for (auto& pool_size : desc.sizes) {
        max_sets += pool_size.descriptorCount;
    }
    auto pool_info = vk::DescriptorPoolCreateInfo{}
                         .setPoolSizes(desc.sizes)
                         .setMaxSets(max_sets)
                         .setFlags(desc.flags);
    return device.device().createDescriptorPool(pool_info);
}
