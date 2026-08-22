#include "effect_vulkan/data/gpu_resources.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>
#include <array>

using namespace effect::renderer::vulkan;
using namespace effect::renderer;

GPUResources GPUResources::build(const Device& device,
                                 const GPUResourcesDesc& desc) {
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
    auto set_layout = device.create_descriptor_set_layout(
        {.layout_info = vk::DescriptorSetLayoutCreateInfo{}
                            .setFlags(vk::DescriptorSetLayoutCreateFlagBits::
                                          eUpdateAfterBindPool)
                            .setBindings(bindings)});
    auto set = device.create_descriptor_set(set_layout);

    return {device, desc.swapchain_info, desc.viewport_info, set, set_layout};
}
