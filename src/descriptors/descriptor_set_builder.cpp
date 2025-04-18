#include "descriptor_set_builder.h"
#include "descriptor_set.h"
#include "vulkan_handles.h"
#include <print>
#include <ranges>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

DescriptorSet DescriptorSetBuilder::build(VulkanHandles& handles,
                                          vk::DescriptorPool pool) {
    std::vector<vk::DescriptorSetLayoutBinding> bindings{};
    std::vector<vk::DescriptorBindingFlags> bindings_flags{};

    for (auto descriptor : descriptors) {
        bindings.emplace_back(
            vk::DescriptorSetLayoutBinding{}
                .setDescriptorType(descriptor.descriptor_type)
                .setDescriptorCount(descriptor.descriptor_count)
                .setStageFlags(descriptor.shader_stage));
        bindings_flags.emplace_back(
            vk::DescriptorBindingFlagBits::ePartiallyBound |
            vk::DescriptorBindingFlagBits::eUpdateAfterBind);
    }

    auto bindings_flags_info = vk::DescriptorSetLayoutBindingFlagsCreateInfo{}
                                   .setBindingCount(bindings.size())
                                   .setBindingFlags(bindings_flags);
    auto layout_info =
        vk::DescriptorSetLayoutCreateInfo{}
            .setBindings(bindings)
            .setFlags(
                vk::DescriptorSetLayoutCreateFlagBits::eUpdateAfterBindPool)
            .setPNext(&bindings_flags_info);
    vk::DescriptorSetLayout layout;
    try {
        layout = handles.device.createDescriptorSetLayout(layout_info);
    } catch (...) {
        std::println("DescriptorSetBuilder::build(): Failed to create "
                     "descriptor set layout!");
        std::abort();
    }

    auto allocate_info = vk::DescriptorSetAllocateInfo{}
                             .setDescriptorPool(pool)
                             .setDescriptorSetCount(1)
                             .setSetLayouts(layout);

    vk::DescriptorSet set;
    try {
        set = handles.device.allocateDescriptorSets(allocate_info).front();
    } catch (...) {
        std::println("DescriptorSetBuilder::build(): Failed to allocate "
                     "descriptor set!");
        std::abort();
    }

    return DescriptorSet{set, layout};
}
