#include "effect_vulkan/rendering/render_context.h"
#include "vulkan/vulkan.hpp"

using namespace effect::api::vulkan;

RenderContext RenderContext::from_scene(const Device& device,
                                        renderer::SceneData& data,
                                        [[maybe_unused]] Frame& frame,
                                        vk::Extent2D render_extent,
                                        vk::ImageView depth_view,
                                        uint64_t frame_num) {
    auto render_ctx = RenderContext{};
    render_ctx.render_area = vk::Rect2D{vk::Offset2D{0, 0}, render_extent};
    render_ctx.target_view = data.target_image().image_view();
    render_ctx.depth_view = depth_view;
    render_ctx.viewport =
        vk::Viewport{}
            .setX(0)
            .setY(render_extent.height)
            .setMinDepth(0.0)
            .setMaxDepth(1.0)
            .setWidth(render_extent.width)
            .setHeight(-static_cast<int32_t>(render_extent.height));
    render_ctx.scissor = vk::Rect2D{vk::Offset2D{0, 0}, render_extent};
    render_ctx.index_buffer = data.index_buffer().buffer();
    render_ctx.buffer_addresses.entity_buffer =
        data.frame_data()[frame_num].instance_buffer.address(device);
    render_ctx.buffer_addresses.vertex_buffer =
        data.vertex_buffer().unmanaged().address(device);
    render_ctx.buffer_addresses.uniform_buffer =
        frame.uniform_buffer().address(device);
    render_ctx.pipeline = data.pipeline().pipeline();
    render_ctx.pipeline_layout = data.pipeline().layout();
    render_ctx.descriptor_sets = {data.textures().descriptor_set().set};
    return render_ctx;
}
