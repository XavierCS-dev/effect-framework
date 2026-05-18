#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/sprite_instance.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/texture/sprite_registry.hpp"
#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan_core.h>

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

    auto sampler_info =
        vk::SamplerCreateInfo{}
            .setMagFilter(desc.filter)
            .setMinFilter(desc.filter)
            .setMipmapMode(vk::SamplerMipmapMode::eLinear)
            .setAddressModeU(vk::SamplerAddressMode::eClampToBorder)
            .setAddressModeV(vk::SamplerAddressMode::eClampToBorder)
            .setAddressModeW(vk::SamplerAddressMode::eClampToBorder)
            .setMipLodBias(0)
            .setAnisotropyEnable(false)
            .setMaxAnisotropy(1.0)
            .setCompareEnable(false)
            .setCompareOp(vk::CompareOp::eNever)
            .setMinLod(0.0)
            .setMaxLod(VK_LOD_CLAMP_NONE)
            .setUnnormalizedCoordinates(false)
            .setBorderColor({});
    auto sampler = desc.device.device().createSampler(sampler_info);

    auto descriptor_info = vk::DescriptorImageInfo{}.setSampler(sampler);
    auto write = vk::WriteDescriptorSet{}
                     .setDescriptorType(vk::DescriptorType::eSampler)
                     .setDescriptorCount(1)
                     .setDstArrayElement(0)
                     .setDstBinding(0)
                     .setDstSet(sprite_set.set)
                     .setImageInfo(descriptor_info);
    desc.device.device().updateDescriptorSets(write, {});

    auto uv_buffer =
        Buffer<SpriteUV>::build_unmanaged({.device = desc.device,
                                           .initial_size = 10,
                                           .type = BufferType::eGeneral});

    return SpriteRegistry(std::move(sprite_set), sampler, std::move(uv_buffer));
}
