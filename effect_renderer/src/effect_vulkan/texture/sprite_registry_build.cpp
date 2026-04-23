#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/texture/sprite_registry.hpp"
#include "vulkan/vulkan.hpp"

using namespace effect::renderer::vulkan;

SpriteRegistry SpriteRegistry::build(SpriteRegistryDesc desc) {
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
    auto sprite_set = DescriptorSet::build(
        {.device = desc.device, .layout_info = layout_info});

    desc.pool.allocate_descriptor_set(desc.device, sprite_set);

    return SpriteRegistry(std::move(sprite_set));
}
