#include "effect_common/debug/logger.hpp"
#include "effect_renderer/common.h"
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
#include "effect_vulkan/scene/scene_data_builder.h"
#include "effect_vulkan/swapchain/swapchain_builder.h"
#include "effect_vulkan/transfer/data_writer_builder.h"
#include "effect_vulkan/transfer/transfer_queue.h"
#include "effect_vulkan/transfer/transfer_queue_builder.h"
#include "glm/ext/matrix_clip_space.hpp"
#include <chrono>
#include <effect_renderer/renderer/renderer.hpp>
#include <effect_renderer/renderer/renderer_builder.hpp>
#include <format>
#include <print>
#include <thread>
#include <unistd.h>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

vk::PresentModeKHR get_present_mode(const Device& device,
                                    vk::SurfaceKHR surface,
                                    EfePresentMode present_mode) {
    auto available_present_modes =
        device.physical_device().getSurfacePresentModesKHR(surface);
    switch (present_mode) {
    case EFE_PRESENT_MODE_UNLOCKED:
        for (auto& mode : available_present_modes) {
            if (mode == vk::PresentModeKHR::eMailbox) {
                return vk::PresentModeKHR::eMailbox;
            }
        }
        effect::log_err("Mailbox present mode not available, using FIFO",
                        std::source_location::current(), false);
        return vk::PresentModeKHR::eFifo;
    case EFE_PRESENT_MODE_VSYNC:
        for (auto& mode : available_present_modes) {
            if (mode == vk::PresentModeKHR::eFifoLatestReady) {
                return vk::PresentModeKHR::eFifoLatestReady;
            }
        }
        return vk::PresentModeKHR::eFifo;
    default:
        effect::log_err(std::format("Invalid present mode: {}",
                                    static_cast<uint32_t>(present_mode)),
                        std::source_location::current(), true);
    }

    // Dead code but compiler is upset without it..sometimes
    return vk::PresentModeKHR::eFifo;
}

effect::renderer::Renderer effect::renderer::RendererBuilder::build(
    effect::renderer::Instance&& instance) {
    static_assert(FRAMES_IN_FLIGHT > 0);
    auto window_dimensions = vk::Extent2D{window_width, window_height};

    auto device =
        DeviceBuilder{}.set_surface(surface).build(instance.vkb_instance());

    vk::PresentModeKHR vk_present_mode =
        get_present_mode(device, surface, present_mode);

    auto queue = QueueBuilder{}.build(device);

    auto swapchain = SwapchainBuilder{}
                         .set_extent(window_dimensions)
                         .set_swapchain_format(vk::Format::eB8G8R8A8Srgb)
                         .set_present_mode(vk_present_mode)
                         .set_surface(surface)
                         .build(device);

    std::vector<Frame> frames{};
    for (uint64_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        frames.emplace_back(FrameBuilder{}.build(device, queue));
    }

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
            .setStageFlags(vk::ShaderStageFlagBits::eFragment);
    auto post_process_layout_info =
        vk::DescriptorSetLayoutCreateInfo{}.setBindings(post_process_bindings);
    auto post_process_set = DescriptorSetBuilder{}
                                .set_layout_info(post_process_layout_info)
                                .build(device);
    post_process_pool.allocate_descriptor_set(device, post_process_set);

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

    auto data_writer = DataWriterBuilder{}.build(device);

    auto transfer_queue = TransferQueueBuilder{}.build(device, queue);
    transfer_queue->init();
    auto scene_data = api::vulkan::SceneDataBuilder{}
                          .set_target_format(vk::Format::eR8G8B8A8Srgb)
                          .set_target_extent({window_dimensions.width,
                                              window_dimensions.height})
                          .build(device);
    post_process_pool.write_image_descriptor_set(
        device, post_process_set, vk::ImageLayout::eRenderingLocalRead,
        vk::DescriptorType::eInputAttachment,
        scene_data.target_image().image_view(),
        scene_data.target_image().sampler());
    auto projection_matrix = glm::perspective(
        glm::radians(60.0f),
        static_cast<float>(window_dimensions.width) / window_dimensions.height,
        10000.0f, 0.1f);

    glm::mat4 view_matrix =
        glm::lookAtLH(glm::vec3{0.0f, 0.0f, -10.0f},
                      glm::vec3{0.0f, 0.0f, 1.0f}, glm::vec3{0.0f, 1.0f, 0.0f});

    auto uniform_data = effect::renderer::UniformData{};
    uniform_data.projection_matrix = projection_matrix;
    uniform_data.view_matrix = view_matrix;

    // TODO: Problem here, move happens before transfer does!
    scene_data.update_uniforms(device, transfer_queue.get(), data_writer,
                               uniform_data, 0);
    transfer_queue->wait_idle(device);

    return {std::move(device),
            std::move(queue),
            std::move(swapchain),
            std::move(depth_image),
            std::move(frames),
            std::move(post_process_pipeline),
            std::move(post_process_pool),
            post_process_set,
            std::move(data_writer),
            std::move(instance),
            std::move(scene_data),
            std::move(transfer_queue)};
}
