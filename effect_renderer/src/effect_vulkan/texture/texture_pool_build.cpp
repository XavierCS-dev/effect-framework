#include "effect_vulkan/texture/texture_pool.hpp"

using namespace effect::renderer::vulkan;

TexturePool TexturePool::build(const TexturePoolDesc& desc) {
    auto descriptor_pool = DescriptorPool::build(DescriptorPoolDesc{
        .device = desc.device,
        .sizes = {vk::DescriptorPoolSize{}
                      .setDescriptorCount(desc.texture_limit)
                      .setType(vk::DescriptorType::eSampledImage),
                  vk::DescriptorPoolSize{}
                      .setDescriptorCount(desc.sampler_limit)
                      .setType(vk::DescriptorType::eSampler)},
        .flags = vk::DescriptorPoolCreateFlagBits::eUpdateAfterBind});
    std::vector<vk::DescriptorSetLayoutBinding> bindings{};
    bindings.push_back(vk::DescriptorSetLayoutBinding{}
                           .setBinding(1)
                           .setDescriptorCount(desc.texture_limit)
                           .setDescriptorType(vk::DescriptorType::eSampledImage)
                           .setStageFlags(vk::ShaderStageFlagBits::eFragment));
    bindings.push_back(vk::DescriptorSetLayoutBinding{}
                           .setBinding(0)
                           .setDescriptorCount(desc.sampler_limit)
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
        DescriptorSetDesc{.device = desc.device, .layout_info = layout_info});
    descriptor_pool.allocate_descriptor_set(desc.device, descriptor_set);

    return TexturePool{std::move(descriptor_pool), descriptor_set,
                       desc.texture_limit, desc.sampler_limit};
}
