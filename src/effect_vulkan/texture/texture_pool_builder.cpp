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
    auto sampler_info =
        vk::SamplerCreateInfo{}
            .setMagFilter(filtering)
            .setMinFilter(filtering)
            .setMipmapMode(vk::SamplerMipmapMode::eNearest)
            .setAddressModeU(vk::SamplerAddressMode::eClampToEdge)
            .setAddressModeV(vk::SamplerAddressMode::eClampToEdge)
            .setAddressModeW(vk::SamplerAddressMode::eClampToEdge)
            .setMipLodBias(0)
            .setAnisotropyEnable(anisotropy_enable)
            .setMaxAnisotropy(anisotropy_enable ? 16.0 : 1.0)
            .setCompareEnable(false)
            .setCompareOp(vk::CompareOp::eNever)
            .setMinLod(0)
            .setMaxLod(0)
            .setBorderColor(vk::BorderColor::eFloatOpaqueBlack)
            .setUnnormalizedCoordinates(false);
    auto sampler = device.device().createSampler(sampler_info);
    auto descriptor_pool =
        DescriptorPoolBuilder{}
            .add_pool_size(vk::DescriptorPoolSize{}
                               .setDescriptorCount(texture_limit)
                               .setType(vk::DescriptorType::eSampledImage))
            .add_pool_size(
                vk::DescriptorPoolSize{}.setDescriptorCount(1).setType(
                    vk::DescriptorType::eSampler))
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
        {},
        vk::DescriptorBindingFlagBits::ePartiallyBound |
            // vk::DescriptorBindingFlagBits::eVariableDescriptorCount | Dunno
            // if I need this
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
    auto sampler_img_info = vk::DescriptorImageInfo{}.setSampler(sampler);

    auto sampler_desc_write =
        vk::WriteDescriptorSet{}
            .setDstBinding(1)
            .setDstSet(descriptor_set.set)
            .setDstArrayElement(0)
            .setDescriptorCount(1)
            .setDescriptorType(vk::DescriptorType::eSampler)
            .setImageInfo(sampler_img_info);
    device.device().updateDescriptorSets(sampler_desc_write, {});

    return TexturePool{std::move(descriptor_pool), descriptor_set,
                       texture_limit, sampler};
}
