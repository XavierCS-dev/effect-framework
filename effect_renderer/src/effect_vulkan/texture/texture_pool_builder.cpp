#include "effect_vulkan/descriptors/descriptor_pool.h"
#include "effect_vulkan/descriptors/descriptor_set.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/texture/texture_pool.h"
#include "effect_vulkan/texture/texture_pool_builder.h"
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

TexturePool TexturePoolBuilder::build(const Device& device) {
    auto descriptor_pool = DescriptorPool::build(DescriptorPoolDesc{
        .device = device,
        .sizes = {vk::DescriptorPoolSize{}
                      .setDescriptorCount(texture_limit)
                      .setType(vk::DescriptorType::eSampledImage),
                  vk::DescriptorPoolSize{}
                      .setDescriptorCount(sampler_limit)
                      .setType(vk::DescriptorType::eSampler)},
        .flags = vk::DescriptorPoolCreateFlagBits::eUpdateAfterBind});
    std::vector<vk::DescriptorSetLayoutBinding> bindings{};
    bindings.push_back(vk::DescriptorSetLayoutBinding{}
                           .setBinding(1)
                           .setDescriptorCount(texture_limit)
                           .setDescriptorType(vk::DescriptorType::eSampledImage)
                           .setStageFlags(vk::ShaderStageFlagBits::eFragment));
    bindings.push_back(vk::DescriptorSetLayoutBinding{}
                           .setBinding(0)
                           .setDescriptorCount(sampler_limit)
                           .setDescriptorType(vk::DescriptorType::eSampler)
                           .setStageFlags(vk::ShaderStageFlagBits::eFragment));
    auto descriptor_binding_flags = {
        vk::DescriptorBindingFlagBits::ePartiallyBound |
            vk::DescriptorBindingFlagBits::eUpdateAfterBind,
        vk::DescriptorBindingFlagBits::ePartiallyBound |
            vk::DescriptorBindingFlagBits::eUpdateAfterBind};

    auto binding_flags = vk::DescriptorSetLayoutBindingFlagsCreateInfo{}
                             .setBindingFlags(descriptor_binding_flags)
                             .setBindingCount(bindings.size());
    auto layout_info =
        vk::DescriptorSetLayoutCreateInfo{}
            .setBindings(bindings)
            .setFlags(
                vk::DescriptorSetLayoutCreateFlagBits::eUpdateAfterBindPool)
            .setPNext(&binding_flags);

    auto descriptor_set = DescriptorSet::build(
        DescriptorSetDesc{.device = device, .layout_info = layout_info});
    descriptor_pool.allocate_descriptor_set(device, descriptor_set);

    return TexturePool{std::move(descriptor_pool), descriptor_set,
                       texture_limit, sampler_limit};
}
