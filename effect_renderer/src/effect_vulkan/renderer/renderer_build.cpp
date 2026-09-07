#include "effect_renderer/renderer/renderer.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/constants.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/frame/frame.hpp"
#include "effect_vulkan/swapchain/swapchain.hpp"
#include "effect_vulkan/transfer/transfer_queue.hpp"
#include <memory>
#include <vector>

using namespace effect::renderer;
using namespace effect::renderer::vulkan;

std::unique_ptr<Renderer> Renderer::build(const RendererDesc& desc,
                                          Instance instance) {
    auto device = Device::build(
        {.surface = desc.surface, .instance = instance.vkb_instance()});

    auto queue = Queue::build(*device);

    auto swapchain = Swapchain::build({
        .device = *device,
        .surface = desc.surface,
        .extent = {desc.window_width, desc.window_height},
        .format = vk::Format::eR8G8B8A8Srgb,
        .present_mode = desc.present_mode,
    });

    auto transfer_queue = TransferQueue::build(*device, queue);

    auto gpu_resources =
        GPUResources::build(*device, *transfer_queue,
                            {SwapchainInfo{.extent = swapchain.extent(),
                                           .format = swapchain.format()},
                             ViewportInfo{swapchain.extent()}});

    std::vector<Frame> frames{};
    for (size_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        frames.emplace_back(Frame::build(*device, queue));
    }

    return std::make_unique<Renderer>(
        std::move(instance), std::move(device), std::move(queue),
        std::move(swapchain), std::move(transfer_queue),
        std::move(gpu_resources), std::move(frames));
}
