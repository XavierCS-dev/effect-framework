#include "effect_graphics/camera/camera.hpp"
#include "effect_renderer/renderer/instance.hpp"
#include "effect_renderer/renderer/vulkan_renderer2d.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/constants.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/descriptors/descriptor_pool.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/frame/frame.hpp"
#include "effect_vulkan/frame/frame2d.hpp"
#include "effect_vulkan/image/depth_image.hpp"
#include "effect_vulkan/image/draw_image.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "effect_vulkan/pipeline/push_constants.hpp"
#include "effect_vulkan/queue/queue.hpp"
#include "effect_vulkan/swapchain/swapchain.hpp"
#include "effect_vulkan/texture/sprite_registry.hpp"
#include "effect_vulkan/transfer/transfer_queue.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>
#include <array>
#include <bits/utility.h>
#include <effect_common/util/util.hpp>
#include <print>
#include <span>
#include <unistd.h>
#include <vector>

using namespace effect::renderer::vulkan;

std::unique_ptr<Renderer2D> Renderer2D::build(Renderer2DDesc desc) {
    auto instance = std::move(desc.instance);
    auto device = Device::build(
        {.surface = desc.surface, .instance = instance.vkb_instance()});

    auto swapchain = Swapchain::build({
        .device = *device,
        .surface = desc.surface,
        .extent = {desc.window_width, desc.window_height},
        .format = vk::Format::eR8G8B8A8Srgb,
        .present_mode = desc.present_mode,
    });

    auto queue = Queue::build(*device);

    GPUResources gpu_resources{*device,
                               SwapchainInfo{.extent = swapchain.extent(),
                                             .format = swapchain.format()},
                               ViewportInfo{swapchain.extent()}};
    ResourceIDs ids{};

    std::vector<Frame2D> frames{};
    for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        frames.emplace_back(Frame2D::build(*device, queue, gpu_resources));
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
        *device, {.sizes = pool_sizes,
                  .flags = vk::DescriptorPoolCreateFlagBits::eUpdateAfterBind});

    std::vector<vk::DescriptorSetLayoutBinding> post_process_bindings{
        vk::DescriptorSetLayoutBinding{}
            .setBinding(0)
            .setDescriptorType(vk::DescriptorType::eInputAttachment)
            .setDescriptorCount(1)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment)};

    ids.post_process_set = gpu_resources.create_descriptor_set(
        {.layout_info = vk::DescriptorSetLayoutCreateInfo{}
                            .setFlags(vk::DescriptorSetLayoutCreateFlagBits::
                                          eUpdateAfterBindPool)
                            .setBindings(post_process_bindings)});

    descriptor_pool.allocate_descriptor_set(
        *device, *gpu_resources.get(ids.post_process_set));

    auto camera = Camera2D::build({});

    auto sprite_registery = SpriteRegistry::build(
        *device, gpu_resources,
        {.pool = descriptor_pool, .filter = vk::Filter::eNearest});

    auto& sprite_registry_set =
        *gpu_resources.get(sprite_registery.sprite_set());

    ids.draw_pipeline = gpu_resources.create_pipeline(
        {.type = PipelineType::eGraphics,
         .out_attachment_format = swapchain.format(),
         .enable_alpha = true,
         .src_colour_factor = vk::BlendFactor::eOne,
         .dst_colour_factor = vk::BlendFactor::eOneMinusSrcAlpha,
         .enable_depth_testing = true,
         .shaders = {ShaderStage{.stage = vk::ShaderStageFlagBits::eVertex,
                                 .path = "sprite_pixel.spv",
                                 .entry_point = "vertMain"},
                     ShaderStage{.stage = vk::ShaderStageFlagBits::eFragment,
                                 .path = "sprite_pixel.spv",
                                 .entry_point = "fragMain"}},
         .layouts = {sprite_registry_set.layout},
         .push_constant_ranges = {
             vk::PushConstantRange{}
                 .setOffset(0)
                 .setSize(sizeof(PushConstants::Pixel2D::Vertex))
                 .setStageFlags(vk::ShaderStageFlagBits::eVertex),
             vk::PushConstantRange{}
                 .setOffset(sizeof(PushConstants::Pixel2D::Vertex))
                 .setSize(sizeof(PushConstants::Pixel2D::Fragment))
                 .setStageFlags(vk::ShaderStageFlagBits::eFragment)}});

    ids.post_process_pipeline = gpu_resources.create_pipeline(
        {.type = PipelineType::eGraphics,
         .out_attachment_format = swapchain.format(),
         .enable_alpha = false,
         .src_colour_factor = vk::BlendFactor::eSrcAlpha,
         .dst_colour_factor = vk::BlendFactor::eOneMinusSrcAlpha,
         .enable_depth_testing = false,
         .shaders = {ShaderStage{.stage = vk::ShaderStageFlagBits::eVertex,
                                 .path = "post_process.spv",
                                 .entry_point = "vertMain"},
                     ShaderStage{.stage = vk::ShaderStageFlagBits::eFragment,
                                 .path = "post_process.spv",
                                 .entry_point = "fragMain"}},
         .layouts = {gpu_resources.get(ids.post_process_set).value().layout}});

    auto draw_image_desc = ImageDesc{
        .memory_usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
        .mip_levels = 1,
        .aspect_mask = vk::ImageAspectFlagBits::eColor,
        .usages = vk::ImageUsageFlagBits::eColorAttachment |
                  vk::ImageUsageFlagBits::eInputAttachment |
                  vk::ImageUsageFlagBits::eTransientAttachment,
        .format = swapchain.format(),
        .extent = {swapchain.extent().width, swapchain.extent().height, 1}};
    ids.draw_image = gpu_resources.create_image(draw_image_desc);
    auto& draw_image = *gpu_resources.get(ids.draw_image);
    ids.draw_image_sampler = gpu_resources.create_sampler(
        SamplerDesc{.min_filter = vk::Filter::eLinear,
                    .mag_filter = vk::Filter::eLinear,
                    .mip_filter = vk::SamplerMipmapMode::eNearest,
                    .border_colour = vk::BorderColor::eFloatOpaqueBlack}

    );
    auto& draw_image_sampler = *gpu_resources.get(ids.draw_image_sampler);

    descriptor_pool.write_image_descriptor_set(
        *device, *gpu_resources.get(ids.post_process_set),
        vk::ImageLayout::eRenderingLocalRead,
        vk::DescriptorType::eInputAttachment, draw_image.image_view,
        draw_image_sampler.sampler);

    auto depth_image_desc = ImageDesc{
        .memory_usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
        .mip_levels = 1,
        .aspect_mask = vk::ImageAspectFlagBits::eDepth,
        .usages = vk::ImageUsageFlagBits::eDepthStencilAttachment |
                  vk::ImageUsageFlagBits::eInputAttachment,
        .format = vk::Format::eD32Sfloat,
        .extent = {swapchain.extent().width, swapchain.extent().height, 1}};
    ids.depth_image = gpu_resources.create_image(depth_image_desc);

    ids.depth_image_sampler = gpu_resources.create_sampler(
        {.min_filter = vk::Filter::eNearest,
         .mag_filter = vk::Filter::eNearest,
         .mip_filter = vk::SamplerMipmapMode::eNearest,
         .border_colour = vk::BorderColor::eFloatOpaqueBlack});

    auto transfer_queue = TransferQueue::build(*device, queue);

    ids.index_buffer =
        gpu_resources.create_buffer({.initial_size = 6,
                                     .type = BufferType::eIndex,
                                     .item_size = sizeof(uint32_t)});

    auto& index_buffer = *gpu_resources.get(ids.index_buffer);

    std::array<uint32_t, 3> sprite_indices = {0, 1, 2};
    transfer_queue->transfer(*device, std::as_bytes(std::span(sprite_indices)),
                             index_buffer, 0);
    transfer_queue->wait_idle(*device);

    PixelScaling pixel_scaling = {
        .base_width = desc.pixel_rendering.base_width,
        .base_height = desc.pixel_rendering.base_height,
        .sprite_scaling = desc.pixel_rendering.scale_factor,
        .resolution_scaling = 1.0f,
        .black_bars = false};

    pixel_scaling.resolution_scaling = util::get_resolution_scale(
        pixel_scaling.base_width, pixel_scaling.base_height, desc.window_width,
        desc.window_height);

    return std::make_unique<Renderer2D>(
        std::move(instance), std::move(device), std::move(queue),
        std::move(swapchain), std::move(frames),
        vk::Extent2D{desc.window_width, desc.window_height},

        std::move(descriptor_pool), std::move(sprite_registery),
        std::move(gpu_resources), std::move(transfer_queue), camera,
        pixel_scaling,
        static_cast<double>(desc.window_width) / desc.window_height, ids,
        draw_image_desc, depth_image_desc);
}
