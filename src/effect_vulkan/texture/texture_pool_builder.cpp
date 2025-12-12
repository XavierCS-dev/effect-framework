#include "effect_vulkan/descriptors/descriptor_pool_builder.h"
#include "effect_vulkan/descriptors/descriptor_set_builder.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/texture/texture_pool.h"
#include "effect_vulkan/texture/texture_pool_builder.h"
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

TexturePool TexturePoolBuilder::build(const Device& device) {
    auto descriptor_pool =
        DescriptorPoolBuilder{}
            .add_pool_size(vk::DescriptorPoolSize{}
                               .setDescriptorCount(texture_limit)
                               .setType(vk::DescriptorType::eSampledImage))
            .add_pool_size(vk::DescriptorPoolSize{}
                               .setDescriptorCount(sampler_limit)
                               .setType(vk::DescriptorType::eSampler))
            .add_pool_size(
                vk::DescriptorPoolSize{}.setDescriptorCount(1).setType(
                    vk::DescriptorType::eUniformBuffer))
            .set_flags(vk::DescriptorPoolCreateFlagBits::eUpdateAfterBind)
            .build(device);
    std::vector<vk::DescriptorSetLayoutBinding> bindings{};
    bindings.push_back(vk::DescriptorSetLayoutBinding{}
                           .setBinding(2)
                           .setDescriptorCount(texture_limit)
                           .setDescriptorType(vk::DescriptorType::eSampledImage)
                           .setStageFlags(vk::ShaderStageFlagBits::eFragment));
    bindings.push_back(vk::DescriptorSetLayoutBinding{}
                           .setBinding(1)
                           .setDescriptorCount(sampler_limit)
                           .setDescriptorType(vk::DescriptorType::eSampler)
                           .setStageFlags(vk::ShaderStageFlagBits::eFragment));
    bindings.push_back(
        vk::DescriptorSetLayoutBinding{}
            .setBinding(0)
            .setDescriptorCount(1)
            .setDescriptorType(vk::DescriptorType::eUniformBuffer)
            .setStageFlags(vk::ShaderStageFlagBits::eVertex));
    bindings.push_back(vk::DescriptorSetLayoutBinding{}
                           .setBinding(1)
                           .setDescriptorCount(1)
                           .setDescriptorType(vk::DescriptorType::eSampler)
                           .setStageFlags(vk::ShaderStageFlagBits::eFragment));
    auto descriptor_binding_flags = {
        {},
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
    auto descriptor_set =
        DescriptorSetBuilder{}.set_layout_info(layout_info).build(device);
    descriptor_pool.allocate_descriptor_set(device, descriptor_set);

    return TexturePool{std::move(descriptor_pool), descriptor_set,
                       texture_limit, sampler_limit};
}
