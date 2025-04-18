#include "descriptor_pool_builder.h"
#include "descriptor_pool.h"
#include "vulkan_handles.h"
#include <print>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

DescriptorPool DescriptorPoolBuilder::build(VulkanHandles& handles) {
    auto pool_info =
        vk::DescriptorPoolCreateInfo{}
            .setPoolSizes(pool_sizes)
            .setMaxSets(1)
            .setFlags(vk::DescriptorPoolCreateFlagBits::eUpdateAfterBind);
    try {
        return DescriptorPool{handles.device.createDescriptorPool(pool_info)};
    } catch (...) {
        std::println("DescriptorPoolBuilder::build(): Failed to create "
                     "descriptor pool!");
        std::abort();
    }
}
