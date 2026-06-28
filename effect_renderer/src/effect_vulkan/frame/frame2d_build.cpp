#include "effect_vulkan/buffers/buffer_build.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/uniform_data.hpp"
#include "effect_vulkan/frame/frame.hpp"
#include "effect_vulkan/frame/frame2d.hpp"
#include "glm/ext/matrix_float4x4.hpp"

using namespace effect::renderer::vulkan;

Frame2D Frame2D::build(const Frame2DDesc& desc) {
    auto frame = Frame::build({.device = desc.device, .queue = desc.queue});
    auto instance_data =
        Buffer<PixelActor2D>::build_unmanaged({.device = desc.device,
                                               .initial_size = 1,
                                               .type = BufferType::eGeneral});

    auto uniform_data =
        Buffer<UniformData>::build_unmanaged({.device = desc.device,
                                              .initial_size = 1,
                                              .type = BufferType::eGeneral});

    return {std::move(frame), std::move(instance_data),
            std::move(uniform_data)};
}
