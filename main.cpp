#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_video.h"
#include "SDL3/SDL_vulkan.h"

#include "effect/descriptors/descriptors.h"
#include "effect/descriptors/image_descriptors.h"
#include "effect/descriptors/pipeline_descriptors.h"
#include "effect/descriptors/renderpass_descriptors.h"
#include "effect/descriptors/swapchain_descriptors.h"
#include "effect/instance/instance_builder.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/device/instance.h"

int main(void) {
    /*
    auto instance = effect::InstanceBuilder<effect::api::vulkan::Instance>{}
                        .set_app_name("Memes")
                        .set_debug_enable(true)
                        .build();
    SDL_Init(SDL_INIT_VIDEO);
    auto window = SDL_CreateWindow("Memes", 1280, 720, SDL_WINDOW_VULKAN);
    vk::SurfaceKHR surface;
    SDL_Vulkan_CreateSurface(window, instance.instance(), nullptr,
                             reinterpret_cast<VkSurfaceKHR*>(&surface));
    // There is no real way to get around this, SDL is exposing vulkan specific
    // code..unavoidable
    instance.set_surface(surface);
    auto device = instance.create_device({});
    auto queue =
        device.create_queue(effect::QueueDesc{}.set_graphics_queue(true));

    auto swapchain_desc =
        effect::SwapchainDesc{}
            .set_extent({1280, 720})
            .set_swapchain_format(effect::Format::B8G8R8A8Srgb)
            .set_present_mode(effect::PresentMode::Unlocked);
    auto swapchain = device.create_swapchain(swapchain_desc, queue)
    auto draw_image = device.create_image(
        effect::ImageDesc{}
            .set_usage(effect::ImageUsage::DrawImage)
            .set_extent(
                effect::Extent3D{}.set_width(1280).set_height(720).set_depth(1))
            .set_format(effect::Format::R16G16B16A16Sfloat));
    auto pipeline_desc =
        effect::GraphicsPipelineDesc{}
            .set_depth_test_enable(false)
            .set_front_face(effect::FrontFace::CounterClockwise)
            .set_polygon_mode(effect::PolygonMode::Fill)
            .set_primitive_topology(effect::PrimitiveTopology::TriangleList)
            .add_shader(effect::ShaderDesc{}
                            .set_shader_path("triangle_vert.spv")
                            .set_entry_point("main")
                            .set_stage(effect::ShaderStage::Vertex))
            .add_shader(effect::ShaderDesc{}
                            .set_shader_path("triangle_frag.spv")
                            .set_entry_point("main")
                            .set_stage(effect::ShaderStage::Fragment))
            .set_layout(effect::PipelineLayoutDesc{})
            .set_pipeline_type(effect::PipelineType::Draw);
    auto pipeline = device.create_pipeline(pipeline_desc);
    auto post_desc =
        effect::GraphicsPipelineDesc{}
            .set_depth_test_enable(false)
            .set_front_face(effect::FrontFace::Clockwise)
            .set_polygon_mode(effect::PolygonMode::Fill)
            .set_primitive_topology(effect::PrimitiveTopology::TriangleList)
            .add_shader(effect::ShaderDesc{}
                            .set_shader_path("fulllscreen_triangle_vert.spv")
                            .set_entry_point("main")
                            .set_stage(effect::ShaderStage::Vertex))
            .add_shader(effect::ShaderDesc{}
                            .set_shader_path("fulllscreen_triangle_frag.spv")
                            .set_entry_point("main")
                            .set_stage(effect::ShaderStage::Fragment))
            .set_layout(effect::PipelineLayoutDesc{})
            .set_pipeline_type(effect::PipelineType::PostProcess);

    auto post_pipeline = device.create_pipeline(post_desc);
    auto running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }
        auto colour_attachment = swapchain.next_image();
        // Creating and using renderpass twice will currently cause problems as
        // only one command buffer is currently supported
        auto renderpass = queue.create_renderpass(
            effect::RenderPassDesc{}.set_render_area(
                effect::Rect2D{}
                    .set_extent(
                        effect::Extent2D{}.set_width(1280).set_height(720))
                    .set_offset(effect::Offset2D{}.set_x(0).set_y(0))),
            colour_attachment);

        renderpass.bind_pipeline(pipeline, effect::PipelineBindPoint::Graphics);
        renderpass.set_scissor(
            effect::Rect2D{}
                .set_offset(effect::Offset2D{}.set_x(0).set_y(0))
                .set_extent(
                    effect::Extent2D{}.set_width(1280).set_height(720)));
        renderpass.set_viewport(effect::Viewport{}
                                    .set_width(1280)
                                    .set_height(720)
                                    .set_max_depth(1.0)
                                    .set_min_depth(0.0)
                                    .set_x(0)
                                    .set_y(0));
        renderpass.draw(3, 1, 0, 0);
        queue.consume_renderpass(std::move(renderpass));

        queue.submit();
        swapchain.present();
    }

    queue.idle();
    device.destroy_pipeline(post_pipeline);
    device.destroy_pipeline(pipeline);
    device.destroy_image(draw_image);
    device.destroy_queue(queue);
    device.destroy_swapchain(swapchain);
    device.destroy();
    instance.destroy();
    SDL_DestroyWindow(window);
    SDL_Quit();
    */
}
