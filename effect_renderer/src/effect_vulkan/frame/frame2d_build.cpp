#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/uniform_data.hpp"
#include "effect_vulkan/frame/frame.hpp"
#include "effect_vulkan/frame/frame2d.hpp"

using namespace effect::renderer::vulkan;

Frame2D Frame2D::build(const Frame2DDesc& desc) {
    auto frame = Frame::build({.device = desc.device, .queue = desc.queue});
    auto instance_data =
        UnmanagedBuffer::build({.device = desc.device,
                                .name = "Frame2D_InstanceData",
                                .initial_size = 1,
                                .type = BufferType::eGeneral,
                                .item_size = sizeof(PixelActor2D)});

    auto uniform_data =
        UnmanagedBuffer::build({.device = desc.device,
                                .name = "Frame2D_UniformData",
                                .initial_size = 1,
                                .type = BufferType::eGeneral,
                                .item_size = sizeof(UniformData)});

    return {std::move(frame), std::move(instance_data),
            std::move(uniform_data)};
}
