#include "effect_graphics/camera/camera.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/renderer/instance.hpp"
#include "effect_renderer/renderer/vulkan_renderer2d.hpp"
#include "effect_vulkan/buffers/buffer_build.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/constants.hpp"
#include "effect_vulkan/descriptors/descriptor_pool.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/frame/frame.hpp"
#include "effect_vulkan/frame/frame2d.hpp"
#include "effect_vulkan/image/depth_image.hpp"
#include "effect_vulkan/image/draw_image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "effect_vulkan/pipeline/push_constants.hpp"
#include "effect_vulkan/queue/queue.hpp"
#include "effect_vulkan/swapchain/swapchain.hpp"
#include "effect_vulkan/texture/sprite_registry.hpp"
#include "effect_vulkan/transfer/transfer_queue.hpp"
#include "vulkan/vulkan.hpp"
#include <array>
#include <filesystem>
#include <print>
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
        .format = vk::Format::eR8G8B8A8Srgb,
        .present_mode = desc.present_mode,
    });

    auto queue = Queue::build({.device = device});

    std::vector<Frame2D> frames{};
    for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        frames.emplace_back(Frame2D::build({.device = device, .queue = queue}));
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

    descriptor_pool.allocate_descriptor_set(device, post_process_set);

    Camera2DDesc camera_desc{.cam_type = CameraType::eOrthographic,
                             .window_width = swapchain.extent().width,
                             .window_height = swapchain.extent().height,
                             .fovy = 0.0,
                             .base_width = desc.pixel_rendering.base_width,
                             .base_height = desc.pixel_rendering.base_height,
                             .scale_factor = desc.pixel_rendering.scale_factor};

    auto camera = Camera2D::build(camera_desc);

    auto sprite_registery =
        SpriteRegistry::build({.device = device,
                               .pool = descriptor_pool,
                               .filter = vk::Filter::eNearest});

    auto draw_pipeline = Pipeline::build(
        {.device = device,
         .type = PipelineType::eGraphics,
         .out_attachment_format = swapchain.format(),
         .enable_alpha = true,
         .src_colour_factor = vk::BlendFactor::eOne,
         .dst_colour_factor = vk::BlendFactor::eOneMinusSrcAlpha,
         .enable_depth_testing = true,
         .shaders = {ShaderStage{.stage = vk::ShaderStageFlagBits::eVertex,
                                 .path = "sprite_pixel.slang",
                                 .entry_point = "vertMain"},
                     ShaderStage{.stage = vk::ShaderStageFlagBits::eFragment,
                                 .path = "sprite_pixel.slang",
                                 .entry_point = "fragMain"}},
         .layouts = {sprite_registery.sprite_set().layout},
         .push_constant_ranges = {
             vk::PushConstantRange{}
                 .setOffset(0)
                 .setSize(sizeof(PushConstants::Pixel2D::Vertex))
                 .setStageFlags(vk::ShaderStageFlagBits::eVertex),
             vk::PushConstantRange{}
                 .setOffset(sizeof(PushConstants::Pixel2D::Vertex))
                 .setSize(
                     sizeof(PushConstants::PushConstants::Pixel2D::Fragment))
                 .setStageFlags(vk::ShaderStageFlagBits::eFragment)}});

    auto post_process_pipeline = Pipeline::build(
        {.device = device,
         .type = PipelineType::eGraphics,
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

    auto transfer_queue =
        TransferQueue::build({.device = device, .queue = queue});

    auto index_buffer = Buffer<uint32_t>::build_unmanaged(
        {.device = device, .initial_size = 6, .type = BufferType::eIndex});

    std::array<uint32_t, 6> sprite_indices = {0, 1, 2, 0, 2, 3};
    transfer_queue->transfer<uint32_t>(device, sprite_indices, index_buffer, 0);
    transfer_queue->wait_idle(device);
    transfer_queue->init();

    return {std::move(instance),
            std::move(device),
            std::move(queue),
            std::move(swapchain),
            std::move(frames),
            {desc.window_width, desc.window_height},
            std::move(draw_pipeline),
            std::move(post_process_pipeline),
            std::move(descriptor_pool),
            std::move(post_process_set),
            std::move(draw_image),
            std::move(depth_image),
            std::move(sprite_registery),
            std::move(transfer_queue),
            std::move(index_buffer),
            camera};
}
