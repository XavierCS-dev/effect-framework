#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/data/sprite_instance.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/texture/sprite_registry.hpp"
#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan_core.h>

using namespace effect::renderer::vulkan;

SpriteRegistry SpriteRegistry::build(const Device& device,
                                     GPUResources& gpu_resources,
                                     SpriteRegistryDesc desc) {
    auto descriptor_bindings = {
        vk::DescriptorSetLayoutBinding{}
            .setBinding(0)
            .setDescriptorCount(1)
            .setDescriptorType(vk::DescriptorType::eSampler)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment),
        vk::DescriptorSetLayoutBinding{}
            .setBinding(1)
            .setDescriptorCount(15000)
            .setDescriptorType(vk::DescriptorType::eSampledImage)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment)};
    auto layout_info =
        vk::DescriptorSetLayoutCreateInfo{}
            .setFlags(
                vk::DescriptorSetLayoutCreateFlagBits::eUpdateAfterBindPool)
            .setBindings(descriptor_bindings);

    auto sprite_set =
        gpu_resources.create_descriptor_set({.layout_info = layout_info});

    auto& desc_set = *gpu_resources.get(sprite_set);

    desc.pool.allocate_descriptor_set(device, desc_set);

    auto sampler = gpu_resources.create_sampler(
        {.min_filter = desc.filter,
         .mag_filter = desc.filter,
         .mip_filter = vk::SamplerMipmapMode::eLinear,
         .border_colour = {}});
    auto& sampler_val = *gpu_resources.get(sampler);

    auto descriptor_info =
        vk::DescriptorImageInfo{}.setSampler(sampler_val.sampler());
    auto write = vk::WriteDescriptorSet{}
                     .setDescriptorType(vk::DescriptorType::eSampler)
                     .setDescriptorCount(1)
                     .setDstArrayElement(0)
                     .setDstBinding(0)
                     .setDstSet(desc_set.set)
                     .setImageInfo(descriptor_info);
    device.device().updateDescriptorSets(write, {});

    return SpriteRegistry(sprite_set, sampler);
}
