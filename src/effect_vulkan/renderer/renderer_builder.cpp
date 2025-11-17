#include "effect_vulkan/buffers/buffer_builder.h"
#include "effect_vulkan/buffers/buffer_writer_builder.h"
#include "effect_vulkan/common.h"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/descriptors/descriptor_pool_builder.h"
#include "effect_vulkan/descriptors/descriptor_set_builder.h"
#include "effect_vulkan/device/device_builder.h"
#include "effect_vulkan/frame/frame.h"
#include "effect_vulkan/frame/frame_builder.h"
#include "effect_vulkan/image/depth_image_builder.h"
#include "effect_vulkan/image/draw_image_builder.h"
#include "effect_vulkan/pipeline/pipeline_builder.h"
#include "effect_vulkan/queue/queue_builder.h"
#include "effect_vulkan/renderer/renderer.h"
#include "effect_vulkan/renderer/renderer_builder.h"
#include "effect_vulkan/swapchain/swapchain_builder.h"
#include "effect_vulkan/texture/texture_builder.h"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/matrix.hpp"
#include "glm/trigonometric.hpp"
#include <cstdlib>
#include <exception>
#include <print>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

Renderer RendererBuilder::build(Instance&& instance) {
    auto device =
        DeviceBuilder{}.set_surface(surface).build(instance.vkb_instance());

    auto queue = QueueBuilder{}.set_graphics_queue(true).build(device);

    auto swapchain = SwapchainBuilder{}
                         .set_extent(window_dimensions)
                         .set_swapchain_format(vk::Format::eB8G8R8A8Srgb)
                         .set_present_mode(present_mode)
                         .set_surface(surface)
                         .build(device);

    std::vector<Frame> frames{};
    for (uint64_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        frames.emplace_back(FrameBuilder{}.build(device, queue));
    }

    auto descriptor_pool =
        DescriptorPoolBuilder{}
            .add_pool_size(
                vk::DescriptorPoolSize{}.setDescriptorCount(2).setType(
                    vk::DescriptorType::eCombinedImageSampler))
            .build(device);

    auto draw_image = DrawImageBuilder{}
                          .set_extent(swapchain.extent())
                          .set_filtering(vk::Filter::eLinear)
                          .build(device);

    auto binding =
        vk::DescriptorSetLayoutBinding{}
            .setBinding(0)
            .setDescriptorCount(1)
            .setDescriptorType(vk::DescriptorType::eCombinedImageSampler)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment)
            .setImmutableSamplers(draw_image.sampler());
    auto draw_image_set =
        DescriptorSetBuilder{}
            .set_layout_info(
                vk::DescriptorSetLayoutCreateInfo{}.setBindings(binding))
            .build(device);
    descriptor_pool.allocate_descriptor_set(device, draw_image_set);

    descriptor_pool.write_image_descriptor_set(
        device, draw_image_set, vk::ImageLayout::eReadOnlyOptimal,
        vk::DescriptorType::eCombinedImageSampler, draw_image.image_view(),
        draw_image.sampler());

    auto grass_bottom = TextureBuilder{}
                            .set_anisotropy_enable(true)
                            .set_filtering(vk::Filter::eNearest)
                            .set_format(vk::Format::eR8G8B8A8Srgb)
                            .set_extent(vk::Extent2D{32, 32})
                            .build(device);

    auto cube_binding =
        vk::DescriptorSetLayoutBinding{}
            .setBinding(0)
            .setDescriptorCount(1)
            .setDescriptorType(vk::DescriptorType::eCombinedImageSampler)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment)
            .setImmutableSamplers(grass_bottom.sampler());
    auto cube_set =
        DescriptorSetBuilder{}
            .set_layout_info(
                vk::DescriptorSetLayoutCreateInfo{}.setBindings(cube_binding))
            .build(device);
    descriptor_pool.allocate_descriptor_set(device, cube_set);

    descriptor_pool.write_image_descriptor_set(
        device, cube_set, vk::ImageLayout::eReadOnlyOptimal,
        vk::DescriptorType::eCombinedImageSampler, grass_bottom.image_view(),
        grass_bottom.sampler());

    auto draw_pipeline =
        PipelineBuilder{}
            .add_shader(ShaderStage{}
                            .set_entry_point("vertMain")
                            .set_path("triangle.spv")
                            .set_stage(vk::ShaderStageFlagBits::eVertex))
            .add_shader(ShaderStage{}
                            .set_entry_point("fragMain")
                            .set_path("triangle.spv")
                            .set_stage(vk::ShaderStageFlagBits::eFragment))
            .set_out_attachment_format(draw_image.format())
            .add_layout(cube_set.layout)
            .set_pipeline_type(PipelineType::eDraw)
            .build(device);

    auto post_process_pipeline =
        PipelineBuilder{}
            .add_shader(ShaderStage{}
                            .set_entry_point("vertMain")
                            .set_path("post_process.spv")
                            .set_stage(vk::ShaderStageFlagBits::eVertex))
            .add_shader(ShaderStage{}
                            .set_entry_point("fragMain")
                            .set_path("post_process.spv")
                            .set_stage(vk::ShaderStageFlagBits::eFragment))
            .set_out_attachment_format(swapchain.format())
            .set_pipeline_type(PipelineType::ePostProcess)
            .add_layout(draw_image_set.layout)
            .build(device);

    auto vertex_buffer = BufferBuilder{}
                             .set_initial_size(128000)
                             .set_buffer_type(BufferType::eVertexDirect)
                             .build(device);
    auto index_buffer = BufferBuilder{}
                            .set_initial_size(128000)
                            .set_buffer_type(BufferType::eIndexDirect)
                            .build(device);
    auto buffer_writer = BufferWriterBuilder{}.build(device);
    auto projection_matrix =
        glm::perspective(glm::radians(60.0f),
                         static_cast<float>(draw_image.extent().width) /
                             draw_image.extent().height,
                         10.0f, 0.1f);
    auto depth_image =
        DepthImageBuilder{}.set_extent(draw_image.extent()).build(device);

    return {std::move(instance),
            std::move(device),
            std::move(queue),
            std::move(swapchain),
            std::move(frames),
            std::move(draw_pipeline),
            std::move(post_process_pipeline),
            draw_image_set,
            std::move(draw_image),
            std::move(descriptor_pool),
            std::move(vertex_buffer),
            std::move(index_buffer),
            std::move(buffer_writer),
            projection_matrix,
            std::move(depth_image),
            std::move(grass_bottom),
            cube_set};
}
