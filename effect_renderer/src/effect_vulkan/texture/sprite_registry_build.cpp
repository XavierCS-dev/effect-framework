#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/data/sprite_instance.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/texture/sprite_registry.hpp"
#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan_core.h>

using namespace effect::renderer::vulkan;

SpriteRegistry SpriteRegistry::build(const Device& device,
                                     GPUResources& resources,
                                     SpriteRegistryDesc desc) {
    auto descriptor_bindings = {
        vk::DescriptorSetLayoutBinding{}
            .setBinding(0)
            .setDescriptorCount(16000)
            .setDescriptorType(vk::DescriptorType::eSampler)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment),
        vk::DescriptorSetLayoutBinding{}
            .setBinding(1)
            .setDescriptorCount(16000)
            .setDescriptorType(vk::DescriptorType::eSampledImage)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment)};

    auto sprite_set_layout = device.create_descriptor_set_layout(
        {vk::DescriptorSetLayoutCreateInfo{}
             .setBindings(descriptor_bindings)
             .setFlags(
                 vk::DescriptorSetLayoutCreateFlagBits::eUpdateAfterBindPool)});
    auto sprite_set = device.create_descriptor_set(sprite_set_layout);

    auto sampler =
        resources.create_sampler({.min_filter = desc.filter,
                                  .mag_filter = desc.filter,
                                  .mip_filter = vk::SamplerMipmapMode::eLinear,
                                  .border_colour = {}});

    auto& sampler_val = *resources.get(sampler);

    device.update_descriptor_sets(sprite_set,
                                  {.type = vk::DescriptorType::eSampler,
                                   .binding = 0,
                                   .array_element = 0,
                                   .sampler = sampler_val.sampler});

    return SpriteRegistry(sprite_set, sprite_set_layout, sampler);
}
