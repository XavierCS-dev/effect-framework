#include "effect_renderer/renderer/instance.hpp"
#include "effect_renderer/renderer/vulkan_renderer2d.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/constants.hpp"
#include "effect_vulkan/descriptors/descriptor_pool.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/frame/frame.hpp"
#include "effect_vulkan/image/depth_image.hpp"
#include "effect_vulkan/image/draw_image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "effect_vulkan/queue/queue.hpp"
#include "effect_vulkan/swapchain/swapchain.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>
#include <vector>

using namespace effect::renderer::vulkan;

Renderer2D Renderer2D::build(Renderer2DDesc desc) {
    auto instance = std::move(desc.instance);
    auto device = Device::build(
        {.surface = desc.surface, .instance = instance.vkb_instance()});

    auto swapchain = Swapchain::build({
        .device = device,
        .surface = desc.surface,
        .extent = {desc.window_width, desc.window_height},
        .format = vk::Format::eB8G8R8A8Srgb,
        .present_mode = desc.present_mode,
    });

    auto queue = Queue::build({.device = device});

    std::vector<Frame> frames{};
    for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        frames.emplace_back(Frame::build({.device = device, .queue = queue}));
    }

    // TODO: Move sprite descriptors into sprite registry where it makes sense
    std::vector<vk::DescriptorPoolSize> pool_sizes = {
        vk::DescriptorPoolSize{}
            .setType(vk::DescriptorType::eSampler)
            .setDescriptorCount(1),
        vk::DescriptorPoolSize{}
            .setType(vk::DescriptorType::eSampledImage)
            .setDescriptorCount(15000),
        vk::DescriptorPoolSize{}
            .setType(vk::DescriptorType::eInputAttachment)
            .setDescriptorCount(1)};
    auto descriptor_pool = DescriptorPool::build(
        {.device = device,
         .sizes = pool_sizes,
         .flags = vk::DescriptorPoolCreateFlagBits::eUpdateAfterBind});

    std::vector<vk::DescriptorSetLayoutBinding> draw_bindings = {
        vk::DescriptorSetLayoutBinding{}
            .setBinding(0)
            .setDescriptorType(vk::DescriptorType::eSampler)
            .setDescriptorCount(1)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment),
        vk::DescriptorSetLayoutBinding{}
            .setBinding(1)
            .setDescriptorType(vk::DescriptorType::eSampledImage)
            .setDescriptorCount(15000)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment)};
    auto draw_set = DescriptorSet::build(
        {.device = device,
         .layout_info = vk::DescriptorSetLayoutCreateInfo{}
                            .setFlags(vk::DescriptorSetLayoutCreateFlagBits::
                                          eUpdateAfterBindPool)
                            .setBindings(draw_bindings)});

    std::vector<vk::DescriptorSetLayoutBinding> post_process_bindings{
        vk::DescriptorSetLayoutBinding{}
            .setBinding(0)
            .setDescriptorType(vk::DescriptorType::eInputAttachment)
            .setDescriptorCount(1)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment)};

    auto post_process_set = DescriptorSet::build(
        {.device = device,
         .layout_info = vk::DescriptorSetLayoutCreateInfo{}
                            .setFlags(vk::DescriptorSetLayoutCreateFlagBits::
                                          eUpdateAfterBindPool)
                            .setBindings(post_process_bindings)});

    descriptor_pool.allocate_descriptor_set(device, draw_set);
    descriptor_pool.allocate_descriptor_set(device, post_process_set);

    auto draw_pipeline = Pipeline::build(
        {.device = device,
         .type = PipelineType::eDraw,
         .out_attachment_format = swapchain.format(),
         .shaders = {ShaderStage{.stage = vk::ShaderStageFlagBits::eVertex,
                                 .path = "sprite_vert.spv",
                                 .entry_point = "vertMain"},
                     ShaderStage{.stage = vk::ShaderStageFlagBits::eFragment,
                                 .path = "sprite_frag.spv",
                                 .entry_point = "fragMain"}},
         .layouts = {draw_set.layout}});

    auto post_process_pipeline = Pipeline::build(
        {.device = device,
         .type = PipelineType::ePostProcess,
         .out_attachment_format = swapchain.format(),
         .shaders = {ShaderStage{.stage = vk::ShaderStageFlagBits::eVertex,
                                 .path = "post_process.spv",
                                 .entry_point = "vertMain"},
                     ShaderStage{.stage = vk::ShaderStageFlagBits::eFragment,
                                 .path = "post_process.spv",
                                 .entry_point = "fragMain"}},
         .layouts = {post_process_set.layout}});

    auto draw_image = DrawImage::build({.device = device,
                                        .extent = swapchain.extent(),
                                        .format = swapchain.format(),
                                        .filter = vk::Filter::eLinear});

    descriptor_pool.write_image_descriptor_set(
        device, post_process_set, vk::ImageLayout::eRenderingLocalRead,
        vk::DescriptorType::eInputAttachment, draw_image.image_view(),
        draw_image.sampler());

    auto depth_image =
        DepthImage::build({.device = device, .extent = draw_image.extent()});

    return {std::move(instance),
            std::move(device),
            std::move(queue),
            std::move(swapchain),
            std::move(frames),
            {desc.window_width, desc.window_height},
            std::move(draw_pipeline),
            std::move(post_process_pipeline),
            std::move(descriptor_pool),
            std::move(draw_set),
            std::move(post_process_set),
            std::move(draw_image),
            std::move(depth_image)};
}
