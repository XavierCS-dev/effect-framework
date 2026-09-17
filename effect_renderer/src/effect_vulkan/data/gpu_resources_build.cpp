#include "effect_renderer/common.hpp"
#include "effect_renderer/limits.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/transfer/transfer_queue.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>
#include <array>
#include <memory>

using namespace effect::renderer::vulkan;
using namespace effect::renderer;

std::unique_ptr<GPUResources>
GPUResources::build(const Device& device, TransferQueue& transfer_queue,
                    const GPUResourcesDesc& desc) {
    std::array<vk::DescriptorSetLayoutBinding, 2> bindings = {
        vk::DescriptorSetLayoutBinding{}
            .setBinding(SAMPLER_BINDING)
            .setDescriptorCount(limits::MAX_SAMPLERS)
            .setDescriptorType(vk::DescriptorType::eSampler)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment),
        vk::DescriptorSetLayoutBinding{}
            .setBinding(TEXTURE_BINDING)
            .setDescriptorCount(limits::MAX_TEXTURES)
            .setDescriptorType(vk::DescriptorType::eSampledImage)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment)};
    auto tex_sampler_set_layout = device.create_descriptor_set_layout(
        {.layout_info = vk::DescriptorSetLayoutCreateInfo{}
                            .setFlags(vk::DescriptorSetLayoutCreateFlagBits::
                                          eUpdateAfterBindPool)
                            .setBindings(bindings)});
    auto tex_sampler_set = device.create_descriptor_set(tex_sampler_set_layout);

    std::array<vk::DescriptorSetLayoutBinding, 2> attachment_bindings = {
        vk::DescriptorSetLayoutBinding{}
            .setBinding(COLOUR_ATTACHMENT_BINDING)
            .setDescriptorCount(limits::MAX_COLOUR_ATTACHMENTS)
            .setDescriptorType(vk::DescriptorType::eInputAttachment)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment),
        vk::DescriptorSetLayoutBinding{}
            .setBinding(DEPTH_ATTACHMENT_BINDING)
            .setDescriptorCount(limits::MAX_DEPTH_ATTACHMENTS)
            .setDescriptorType(vk::DescriptorType::eInputAttachment)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment)};

    auto attachment_set_layout = device.create_descriptor_set_layout(
        {.layout_info = vk::DescriptorSetLayoutCreateInfo{}
                            .setFlags(vk::DescriptorSetLayoutCreateFlagBits::
                                          eUpdateAfterBindPool)
                            .setBindings(attachment_bindings)});

    auto attachment_set = device.create_descriptor_set(attachment_set_layout);

    return std::make_unique<GPUResources>(
        device, transfer_queue, desc.swapchain_info, desc.viewport_info,
        tex_sampler_set, tex_sampler_set_layout, attachment_set,
        attachment_set_layout);
}
