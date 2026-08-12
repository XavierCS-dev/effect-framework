#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/data/uniform_data.hpp"
#include "effect_vulkan/frame/frame.hpp"
#include "effect_vulkan/frame/frame2d.hpp"

using namespace effect::renderer::vulkan;

Frame2D Frame2D::build(const Device& device, const Queue& queue,
                       GPUResources& gpu_resources) {
    auto frame = Frame::build(device, queue);
    auto instance_data =
        gpu_resources.create_buffer({.name = "Frame2D_InstanceData",
                                     .initial_size = 1,
                                     .type = BufferType::eGeneral,
                                     .item_size = sizeof(PixelActor2D)});

    auto uniform_data =
        gpu_resources.create_buffer({.name = "Frame2D_UniformData",
                                     .initial_size = 1,
                                     .type = BufferType::eGeneral,
                                     .item_size = sizeof(UniformData)});

    return {std::move(frame), std::move(instance_data),
            std::move(uniform_data)};
}
