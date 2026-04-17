#include "effect_renderer/renderer/instance.hpp"
#include "effect_renderer/renderer/vulkan_renderer2d.hpp"
#include "effect_vulkan/constants.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/frame/frame.hpp"
#include "effect_vulkan/queue/queue.hpp"
#include "effect_vulkan/swapchain/swapchain.hpp"
#include "vulkan/vulkan.hpp"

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

    std::vector<Frame> frames{};
    for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        frames.emplace_back(Frame::build({.device = device, .queue = queue}));
    }

    // TODO: Move sprite descriptors into sprite registry where it makes sense

    auto pipeline =

        // TODO: Figure out how much of the below I actually need, eg, do I
        // really need data writer, do I want to get rid of scene data and
        // replace with simpler alternatives? For now I think I will do the bare
        // minimum, blitting a colour to a swapchain image..so..what do I need
        // for that? Build up from there.

        return {std::move(instance), std::move(device),
                std::move(queue),    std::move(swapchain),
                std::move(frames),   {desc.window_width, desc.window_height}};
}
