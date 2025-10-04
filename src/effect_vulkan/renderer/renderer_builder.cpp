#include "effect_vulkan/constants.h"
#include "effect_vulkan/device/device_builder.h"
#include "effect_vulkan/frame/frame.h"
#include "effect_vulkan/frame/frame_builder.h"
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

        auto swapchain =
            SwapchainBuilder{}
                .set_extent(window_dimensions)
                .set_swapchain_format(vk::Format::eR16G16B16A16Sfloat)
                .set_present_mode(present_mode)
                .set_surface(surface)
                .build(device, queue);

        auto pool_info = vk::CommandPoolCreateInfo{}.setQueueFamilyIndex(
            queue.queue_family());
        std::vector<Frame> frames{};
        for (auto i = 0; i < FRAMES_IN_FLIGHT; ++i) {
            frames.emplace_back(FrameBuilder{}.build(device, queue));
        }
        return Renderer{instance, device, queue, swapchain, frames};
    } catch (const std::exception& e) {
        std::println("EFFECT_VULKAN: Failed to create renderer {}", e.what());
        std::abort();
    }
}
