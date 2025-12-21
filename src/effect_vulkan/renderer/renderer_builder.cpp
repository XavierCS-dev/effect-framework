#include "effect_vulkan/constants.h"
#include "effect_vulkan/descriptors/descriptor_pool_builder.h"
#include "effect_vulkan/descriptors/descriptor_set.h"
#include "effect_vulkan/descriptors/descriptor_set_builder.h"
#include "effect_vulkan/device/device_builder.h"
#include "effect_vulkan/frame/frame.h"
#include "effect_vulkan/frame/frame_builder.h"
#include "effect_vulkan/image/depth_image_builder.h"
#include "effect_vulkan/pipeline/pipeline_builder.h"
#include "effect_vulkan/queue/queue_builder.h"
#include "effect_vulkan/renderer/renderer.h"
#include "effect_vulkan/renderer/renderer_builder.h"
#include "effect_vulkan/scene/scene_data_builder.h"
#include "effect_vulkan/scene/scene_renderer.h"
#include "effect_vulkan/swapchain/swapchain_builder.h"
#include "effect_vulkan/transfer/data_writer.h"
#include "effect_vulkan/transfer/data_writer_builder.h"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/trigonometric.hpp"
#include <effect/primitives/uniform_data.h>
#include <print>
#include <vector>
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

    auto scene_data = SceneDataBuilder{}
                          .set_target_extent(window_dimensions)
                          .set_target_format(vk::Format::eR8G8B8A8Srgb)
                          .build(device);

    auto scene_renderer = SceneRenderer{};

    auto depth_image =
        DepthImageBuilder{}.set_extent(window_dimensions).build(device);

    auto post_process_pool =
        DescriptorPoolBuilder{}
            .add_pool_size(
                vk::DescriptorPoolSize{}.setDescriptorCount(1).setType(
                    vk::DescriptorType::eCombinedImageSampler))
            .build(device);

    auto post_process_bindings =
        vk::DescriptorSetLayoutBinding{}
            .setBinding(0)
            .setDescriptorCount(1)
            .setDescriptorType(vk::DescriptorType::eCombinedImageSampler)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment)
            .setImmutableSamplers(scene_data.target_image.sampler());
    auto post_process_layout_info =
        vk::DescriptorSetLayoutCreateInfo{}.setBindings(post_process_bindings);
    auto post_process_set = DescriptorSetBuilder{}
                                .set_layout_info(post_process_layout_info)
                                .build(device);
    post_process_pool.allocate_descriptor_set(device, post_process_set);

    post_process_pool.write_image_descriptor_set(
        device, post_process_set, vk::ImageLayout::eReadOnlyOptimal,
        vk::DescriptorType::eCombinedImageSampler,
        scene_data.target_image.image_view(),
        scene_data.target_image.sampler());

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
            .add_layout(post_process_set.layout)
            .build(device);

    auto projection_matrix = glm::perspective(
        glm::radians(60.0f),
        static_cast<float>(window_dimensions.width) / window_dimensions.height,
        10000.0f, 0.1f);

    glm::mat4 view_matrix =
        glm::lookAtLH(glm::vec3{4.0f, 4.0f, -5.0f}, glm::vec3{0.0f, 0.0f, 1.0f},
                      glm::vec3{0.0f, 1.0f, 0.0f});

    auto data_writer = DataWriterBuilder{}.build(device);

    std::array<UniformData, 1> uniform_data = {effect::UniformData{}};
    uniform_data[0].projection_matrix = projection_matrix;
    uniform_data[0].view_matrix = view_matrix;

    data_writer.write_data<UniformData>(device, queue, uniform_data,
                                        scene_data.uniform_data, 0);

    std::vector<glm::mat4> transformation_data = {glm::identity<glm::mat4>()};
    data_writer.write_data<glm::mat4>(device, queue, transformation_data,
                                      scene_data.instance_buffer, 0);
    auto uniform_desc_info = vk::DescriptorBufferInfo{}
                                 .setBuffer(scene_data.uniform_data.buffer())
                                 .setOffset(0)
                                 .setRange(vk::WholeSize);
    auto uniform_desc_write =
        vk::WriteDescriptorSet{}
            .setPBufferInfo(&uniform_desc_info)
            .setDstArrayElement(0)
            .setDstBinding(0)
            .setDescriptorCount(1)
            .setDescriptorType(vk::DescriptorType::eUniformBuffer)
            .setDstSet(scene_data.scene_set.set);
    device.device().updateDescriptorSets(uniform_desc_write, {});

    return {std::move(scene_data),
            scene_renderer,
            std::move(device),
            std::move(queue),
            std::move(swapchain),
            std::move(depth_image),
            std::move(frames),
            std::move(post_process_pipeline),
            std::move(post_process_pool),
            post_process_set,
            projection_matrix,
            view_matrix,
            std::move(data_writer),
            std::move(instance)};
}
