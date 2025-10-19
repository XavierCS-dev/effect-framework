#include "effect_vulkan/descriptors/descriptor_pool.h"
#include "effect_vulkan/descriptors/descriptor_set.h"
#include <exception>
#include <print>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void DescriptorPool::destroy(const Device& device) {
    device.device().destroyDescriptorPool(m_pool);
}

void DescriptorPool::allocate_descriptor_set(const Device& device,
                                             DescriptorSet& descriptor_set) {
    auto allocate_info = vk::DescriptorSetAllocateInfo{}
                             .setDescriptorPool(m_pool)
                             .setSetLayouts(descriptor_set.layout)
                             .setDescriptorSetCount(1);
    try {
        auto allocated_set =
            device.device().allocateDescriptorSets(allocate_info).back();
        descriptor_set.set = allocated_set;
    } catch (const std::exception& error) {
        std::print("{}", error.what());
        std::abort();
    }
}

void DescriptorPool::write_descriptor_set(const Device& device,
                                          vk::WriteDescriptorSet write) {
    device.device().updateDescriptorSets(write, {});
}
