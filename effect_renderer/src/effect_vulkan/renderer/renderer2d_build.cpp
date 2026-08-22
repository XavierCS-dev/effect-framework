#include "effect_graphics/camera/camera.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/renderer/instance.hpp"
#include "effect_renderer/renderer/vulkan_renderer2d.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/constants.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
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

    GPUResources gpu_resources = GPUResources::build(
        *device, {SwapchainInfo{.extent = swapchain.extent(),
                                .format = swapchain.format()},
                  ViewportInfo{swapchain.extent()}});
    ResourceIDs ids{};

    std::vector<Frame2D> frames{};
    for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        frames.emplace_back(Frame2D::build(*device, queue, gpu_resources));
    }

    std::vector<vk::DescriptorSetLayoutBinding> post_process_bindings{
        vk::DescriptorSetLayoutBinding{}
            .setBinding(0)
            .setDescriptorType(vk::DescriptorType::eInputAttachment)
            .setDescriptorCount(1)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment)};

    auto post_process_set_layout =
        device->create_descriptor_set_layout(DescriptorSetLayoutDesc{
            .layout_info = vk::DescriptorSetLayoutCreateInfo{}.setBindings(
                post_process_bindings)});
    auto post_process_set =
        device->create_descriptor_set(post_process_set_layout);

    auto camera = Camera2D::build({});

    auto sprite_registry = SpriteRegistry::build(
        *device, gpu_resources, {.filter = vk::Filter::eNearest});

    ids.draw_pipeline = gpu_resources.create_pipeline(PipelineDesc{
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
        .layouts = {sprite_registry.sprite_set_layout().layout},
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
        {.out_attachment_format = swapchain.format(),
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
         .layouts = {post_process_set_layout.layout}});

    ids.draw_image = gpu_resources.create_colour_attachment(
        {.scaling_mode = AttachmentScaling::eLockToSwapchain,
         .extent = {},
         .scale = 1.0});

    auto& draw_image = *gpu_resources.get(ids.draw_image);
    ids.draw_image_sampler = gpu_resources.create_sampler(
        SamplerDesc{.min_filter = vk::Filter::eLinear,
                    .mag_filter = vk::Filter::eLinear,
                    .mip_filter = vk::SamplerMipmapMode::eNearest,
                    .border_colour = vk::BorderColor::eFloatOpaqueBlack}

    );
    auto& draw_image_sampler = *gpu_resources.get(ids.draw_image_sampler);

    device->update_descriptor_sets(
        post_process_set, {.type = vk::DescriptorType::eInputAttachment,
                           .binding = 0,
                           .array_element = 0,
                           .image_layout = vk::ImageLayout::eRenderingLocalRead,
                           .image_view = draw_image.image.image_view,
                           .sampler = draw_image_sampler.sampler});

    ids.depth_image = gpu_resources.create_depth_attachment(
        {.scaling_mode = AttachmentScaling::eLockToSwapchain,
         .extent = {},
         .scale = 1.0});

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
        std::move(swapchain), post_process_set, post_process_set_layout,
        std::move(frames), vk::Extent2D{desc.window_width, desc.window_height},
        std::move(sprite_registry), std::move(gpu_resources),
        std::move(transfer_queue), camera, pixel_scaling,
        static_cast<double>(desc.window_width) / desc.window_height, ids);
}
