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

void DescriptorPool::write_image_descriptor_set(
    const Device& device, DescriptorSet& set, vk::ImageLayout layout,
    vk::DescriptorType descriptor_type, vk::ImageView view,
    vk::Sampler sampler) {
    auto image_descriptor_info = vk::DescriptorImageInfo{}
                                     .setImageLayout(layout)
                                     .setImageView(view)
                                     .setSampler(sampler);

    auto write = vk::WriteDescriptorSet{}
                     .setDescriptorCount(0)
                     .setDescriptorType(descriptor_type)
                     .setDstBinding(0)
                     .setDstSet(set.set)
                     .setImageInfo(image_descriptor_info);

    device.device().updateDescriptorSets(write, {});
}
