#include "effect_vulkan/descriptors/descriptor_pool.h"
#include "effect_vulkan/descriptors/descriptor_pool_builder.h"
#include <print>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

DescriptorPool DescriptorPoolBuilder::build(const Device& device) {
    uint32_t max_sets{0};
    for (auto& pool_size : pool_sizes) {
        max_sets += pool_size.descriptorCount;
    }
    auto pool_info = vk::DescriptorPoolCreateInfo{}
                         .setPoolSizes(pool_sizes)
                         .setMaxSets(max_sets);
    try {
        return device.device().createDescriptorPool(pool_info);
    } catch (const std::exception& error) {
        std::println("{}", error.what());
        std::abort();
    }
}
