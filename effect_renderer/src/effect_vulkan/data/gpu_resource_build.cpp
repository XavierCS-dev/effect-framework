#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/descriptors/descriptor_pool.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>
#include <array>

using namespace effect::renderer::vulkan;
using namespace effect::renderer;

GPUResources GPUResources::build(const Device& device,
                                 const GPUResourcesDesc& desc) {
    auto pool = DescriptorPool::build(
        device,
        {.sizes = {vk::DescriptorPoolSize{vk::DescriptorType::eSampler, 16000},
                   vk::DescriptorPoolSize{vk::DescriptorType::eSampledImage,
                                          16000},
                   vk::DescriptorPoolSize{vk::DescriptorType::eInputAttachment,
                                          1000}},
         .flags = vk::DescriptorPoolCreateFlagBits::eUpdateAfterBind});
    std::array<vk::DescriptorSetLayoutBinding, 2> bindings = {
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
    auto set = device.create_descriptor_set(
        {.layout_info = vk::DescriptorSetLayoutCreateInfo{}
                            .setFlags(vk::DescriptorSetLayoutCreateFlagBits::
                                          eUpdateAfterBindPool)
                            .setBindings(bindings)});
    pool.allocate_descriptor_set(device, set);

    return {device, desc.swapchain_info, desc.viewport_info, std::move(pool),
            std::move(set)};
}
