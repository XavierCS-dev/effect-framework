#include "effect_renderer/common.hpp"
#include "effect_renderer/limits.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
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

    std::array<vk::DescriptorSetLayoutBinding, 2> texture_set_bindings{
        vk::DescriptorSetLayoutBinding{}
            .setBinding(TextureSetBindings::Sampler)
            .setDescriptorCount(limits::MAX_SAMPLERS)
            .setDescriptorType(vk::DescriptorType::eSampler)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment |
                           vk::ShaderStageFlagBits::eCompute),
        vk::DescriptorSetLayoutBinding{}
            .setBinding(TextureSetBindings::Image)
            .setDescriptorCount(limits::MAX_TEXTURES)
            .setDescriptorType(vk::DescriptorType::eSampledImage)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment |
                           vk::ShaderStageFlagBits::eCompute),
    };
    auto colour_attachment_set_binding =
        vk::DescriptorSetLayoutBinding{}
            .setBinding(0)
            .setDescriptorCount(limits::MAX_COLOUR_ATTACHMENTS)
            .setDescriptorType(vk::DescriptorType::eInputAttachment)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment);
    auto depth_attachment_set_binding =
        vk::DescriptorSetLayoutBinding{}
            .setBinding(0)
            .setDescriptorCount(limits::MAX_DEPTH_ATTACHMENTS)
            .setDescriptorType(vk::DescriptorType::eInputAttachment)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment);
    auto storage_image_set_binding =
        vk::DescriptorSetLayoutBinding{}
            .setBinding(0)
            .setDescriptorCount(limits::MAX_STORAGE_IMAGES)
            .setDescriptorType(vk::DescriptorType::eStorageImage)
            .setStageFlags(vk::ShaderStageFlagBits::eCompute |
                           vk::ShaderStageFlagBits::eFragment);

    auto texture_set_layout = device.create_descriptor_set_layout(
        {.layout_info = vk::DescriptorSetLayoutCreateInfo{}
                            .setFlags(vk::DescriptorSetLayoutCreateFlagBits::
                                          eUpdateAfterBindPool)
                            .setBindings(texture_set_bindings)});
    auto texture_set = device.create_descriptor_set(texture_set_layout);
    auto colour_attachment_set_layout = device.create_descriptor_set_layout(
        {.layout_info = vk::DescriptorSetLayoutCreateInfo{}
                            .setFlags(vk::DescriptorSetLayoutCreateFlagBits::
                                          eUpdateAfterBindPool)
                            .setBindings(colour_attachment_set_binding)});
    auto colour_attachment_set =
        device.create_descriptor_set(colour_attachment_set_layout);
    auto depth_attachment_set_layout = device.create_descriptor_set_layout(
        {.layout_info = vk::DescriptorSetLayoutCreateInfo{}
                            .setFlags(vk::DescriptorSetLayoutCreateFlagBits::
                                          eUpdateAfterBindPool)
                            .setBindings(depth_attachment_set_binding)});
    auto depth_attachment_set =
        device.create_descriptor_set(depth_attachment_set_layout);
    auto storage_image_set_layout = device.create_descriptor_set_layout(
        {.layout_info = vk::DescriptorSetLayoutCreateInfo{}
                            .setFlags(vk::DescriptorSetLayoutCreateFlagBits::
                                          eUpdateAfterBindPool)
                            .setBindings(storage_image_set_binding)});
    auto storage_image_set =
        device.create_descriptor_set(storage_image_set_layout);

    std::array<BindingSet, ImageCapabilities::MaxCapabilities>
        descriptor_sets{};
    descriptor_sets[ImageCapabilities::Sampled] =
        BindingSet{.set = texture_set, .layout = texture_set_layout};
    descriptor_sets[ImageCapabilities::ColourAttachment] = BindingSet{
        .set = colour_attachment_set, .layout = colour_attachment_set_layout};
    descriptor_sets[ImageCapabilities::DepthAttachment] = BindingSet{
        .set = depth_attachment_set, .layout = depth_attachment_set_layout};
    descriptor_sets[ImageCapabilities::Storage] = BindingSet{
        .set = storage_image_set, .layout = storage_image_set_layout};

    return std::make_unique<GPUResources>(device, transfer_queue,
                                          desc.swapchain_info,
                                          desc.viewport_info, descriptor_sets);
}
