#include "effect_vulkan/constants.h"
#include "effect_vulkan/device/device_builder.h"
#include "effect_vulkan/frame/frame.h"
#include "effect_vulkan/frame/frame_builder.h"
#include "effect_vulkan/image/draw_image_builder.h"
#include "effect_vulkan/pipeline/pipeline_builder.h"
#include "effect_vulkan/queue/queue_builder.h"
#include "effect_vulkan/renderer/renderer.h"
#include "effect_vulkan/renderer/renderer_builder.h"
#include "effect_vulkan/swapchain/swapchain_builder.h"
#include <cstdlib>
#include <exception>
#include <print>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

Renderer RendererBuilder::build(Instance&& instance) {
    try {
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
        auto pipeline =
            PipelineBuilder{}
                .add_shader(ShaderStage{}
                                .set_entry_point("vertMain")
                                .set_path("triangle.spv")
                                .set_stage(vk::ShaderStageFlagBits::eVertex))
                .add_shader(ShaderStage{}
                                .set_entry_point("fragMain")
                                .set_path("triangle.spv")
                                .set_stage(vk::ShaderStageFlagBits::eFragment))
                .set_out_attachment_format(swapchain.format())
                .build(device);

        auto draw_image =
            DrawImageBuilder{}.set_extent(swapchain.extent()).build(device);

        return Renderer{instance, device,   queue,     swapchain,
                        frames,   pipeline, draw_image};
    } catch (const std::exception& e) {
        std::println("EFFECT_VULKAN: Failed to create renderer {}", e.what());
        std::abort();
    }
}
