#include "effect_renderer/common.hpp"
#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_renderer/renderer/instance.hpp"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/descriptors/descriptor_pool_builder.h"
#include "effect_vulkan/descriptors/descriptor_set_builder.h"
#include "effect_vulkan/device/device_builder.h"
#include "effect_vulkan/frame/frame.h"
#include "effect_vulkan/frame/frame_builder.h"
#include "effect_vulkan/image/depth_image_builder.h"
#include "effect_vulkan/pipeline/graphics_pipeline_builder.h"
#include "effect_vulkan/queue/queue_builder.h"
#include "effect_vulkan/renderer/renderer_builder_impl.h"
#include "effect_vulkan/renderer/renderer_impl.h"
#include "effect_vulkan/scene/scene_data_builder.h"
#include "effect_vulkan/swapchain/swapchain_builder.h"
#include "effect_vulkan/transfer/data_writer_builder.h"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/trigonometric.hpp"
#include <effect_renderer/renderer/renderer_builder.hpp>
#include <effect_vulkan/instance/instance_impl.h>
#include <memory>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

effect::renderer::Renderer::Impl effect::renderer::RendererBuilder::Impl::build(
    std::unique_ptr<Instance::Impl> instance) {
    static_assert(FRAMES_IN_FLIGHT > 0);
    auto device =
        DeviceBuilder{}.set_surface(surface).build(instance->vkb_instance());

    auto queue = QueueBuilder{}.build(device);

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

    auto depth_image =
        DepthImageBuilder{}.set_extent(window_dimensions).build(device);

    auto post_process_pool =
        DescriptorPoolBuilder{}
            .add_pool_size(
                vk::DescriptorPoolSize{}.setDescriptorCount(1).setType(
                    vk::DescriptorType::eInputAttachment))
            .build(device);

    auto post_process_bindings =
        vk::DescriptorSetLayoutBinding{}
            .setBinding(0)
            .setDescriptorCount(1)
            .setDescriptorType(vk::DescriptorType::eInputAttachment)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment)
            .setImmutableSamplers(scene_data.target_image().sampler());
    auto post_process_layout_info =
        vk::DescriptorSetLayoutCreateInfo{}.setBindings(post_process_bindings);
    auto post_process_set = DescriptorSetBuilder{}
                                .set_layout_info(post_process_layout_info)
                                .build(device);
    post_process_pool.allocate_descriptor_set(device, post_process_set);

    post_process_pool.write_image_descriptor_set(
        device, post_process_set, vk::ImageLayout::eRenderingLocalRead,
        vk::DescriptorType::eInputAttachment,
        scene_data.target_image().image_view(),
        scene_data.target_image().sampler());

    auto post_process_pipeline =
        GraphicsPipelineBuilder{}
            .add_shader(ShaderStage{}
                            .set_entry_point("vertMain")
                            .set_path("post_process.spv")
                            .set_stage(vk::ShaderStageFlagBits::eVertex))
            .add_shader(ShaderStage{}
                            .set_entry_point("fragMain")
                            .set_path("post_process.spv")
                            .set_stage(vk::ShaderStageFlagBits::eFragment))
            .set_out_attachment_format(swapchain.format())
            .set_pipeline_type(GraphicsPipelineType::ePostProcess)
            .add_layout(post_process_set.layout)
            .build(device);

    auto projection_matrix = glm::perspective(
        glm::radians(60.0f),
        static_cast<float>(window_dimensions.width) / window_dimensions.height,
        10000.0f, 0.1f);

    glm::mat4 view_matrix =
        glm::lookAtLH(glm::vec3{0.0f, 0.0f, -10.0f},
                      glm::vec3{0.0f, 0.0f, 1.0f}, glm::vec3{0.0f, 1.0f, 0.0f});

    auto data_writer = DataWriterBuilder{}.build(device);

    auto uniform_data = effect::renderer::UniformData{};
    uniform_data.projection_matrix = projection_matrix;
    uniform_data.view_matrix = view_matrix;

    for (auto& frame : scene_data.frame_data()) {
        scene_data.update_uniforms(device, queue, data_writer, uniform_data, 0);

        auto uniform_desc_info = vk::DescriptorBufferInfo{}
                                     .setBuffer(frame.uniform_data.buffer())
                                     .setOffset(0)
                                     .setRange(vk::WholeSize);
        auto uniform_desc_write =
            vk::WriteDescriptorSet{}
                .setPBufferInfo(&uniform_desc_info)
                .setDstArrayElement(0)
                .setDstBinding(0)
                .setDescriptorCount(1)
                .setDescriptorType(vk::DescriptorType::eUniformBuffer)
                .setDstSet(frame.descriptor_set.set);
        device.device().updateDescriptorSets(uniform_desc_write, {});
    }

    return {std::move(scene_data),
            std::move(device),
            std::move(queue),
            std::move(swapchain),
            std::move(depth_image),
            std::move(frames),
            std::move(post_process_pipeline),
            std::move(post_process_pool),
            post_process_set,
            std::move(data_writer),
            std::move(instance)};
}

effect::renderer::Renderer effect::renderer::RendererBuilder::build(
    effect::renderer::Instance&& instance) {
    m_impl = std::make_unique<RendererBuilder::Impl>(RendererBuilder::Impl{});
    m_impl->surface = surface;
    m_impl->window_dimensions = vk::Extent2D{window_width, window_height};
    vk::PresentModeKHR vk_present_mode;
    switch (present_mode) {
    case effect::renderer::PresentMode::eUnlocked:
        vk_present_mode = vk::PresentModeKHR::eMailbox;
        break;
    case effect::renderer::PresentMode::eVsync:
        vk_present_mode = vk::PresentModeKHR::eFifo;
        break;
    default:
        vk_present_mode = vk::PresentModeKHR::eFifo;
    }
    m_impl->present_mode = vk_present_mode;
    return std::make_unique<Renderer::Impl>(
        m_impl->build(std::move(instance.m_impl)));
}

effect::renderer::RendererBuilder&
effect::renderer::RendererBuilder::operator=(RendererBuilder&&) = default;
effect::renderer::RendererBuilder::RendererBuilder(RendererBuilder&&) = default;
effect::renderer::RendererBuilder::~RendererBuilder() = default;
effect::renderer::RendererBuilder::RendererBuilder() = default;
