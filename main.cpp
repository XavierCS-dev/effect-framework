#include "SDL3/SDL_init.h"
#include "SDL3/SDL_surface.h"
#include "SDL3/SDL_video.h"
#include "SDL3/SDL_vulkan.h"

#include "effect/descriptors/descriptors.h"
#include "effect/device/instance.h"
#include "effect/device/instance_builder.h"
#include "effect/pipeline/pipeline_descriptor.h"
#include "effect/queue/queue_descriptor.h"
#include "effect/swapchain/swapchain_desc.h"

int main(void) {
    auto instance_variant = effect::InstanceBuilder{}
                                .set_app_name("Memes")
                                .set_debug_enable(true)
                                .set_graphics_api(effect::GraphicsAPI::VULKAN)
                                .build();
    auto instance = std::move(std::get<0>(instance_variant));
    SDL_Init(SDL_INIT_VIDEO);
    auto window = SDL_CreateWindow("Memes", 1280, 720, SDL_WINDOW_VULKAN);
    vk::SurfaceKHR surface;
    SDL_Vulkan_CreateSurface(window, instance.instance().instance(), nullptr,
                             reinterpret_cast<VkSurfaceKHR*>(&surface));
    // There is no real way to get around this, SDL is exposing vulkan specific
    // code..unavoidable
    instance.instance().set_m_surface(surface);
    auto device = instance.create_device();

    auto queue =
        device.create_queue(effect::QueueDesc{}.set_graphics_queue(true));
    auto swapchain_desc =
        effect::SwapchainDesc{}
            .set_extent({1280, 720})
            .set_swapchain_format(effect::Format::B8G8R8A8SRGB)
            .set_present_mode(effect::PresentMode::VSYNC);
    auto swapchain = device.create_swapchain(swapchain_desc);
    auto layout_desc = effect::PipelineLayoutDesc{};
    auto pipeline_desc = effect::PipelineDesc{}.set_layout(layout_desc);
    // auto pipeline = device.create_pipeline(pipeline_desc);
    while (false) {
        /*
        auto render_image = swapchain.next_frame();
        auto render_pass = queue.create_renderpass({});
        render_pass.set_pipeline(pipeline);
        render_pass.set_descriptors({});
        render_pass.push_constants({});
        render_pass.set_viewport(effect::Extent2D{1920, 1080}, 0, 0);
        render_pass.set_scissor(effect::Extent2D{1920, 1080}, 0, 0);
        render_pass.set_index_buffer();
        render_pass.set_vertex_buffer();
        render_pass.draw_indexed(6, 1, 0, 0, 0);
        queue.consume_renderpass(std::move(render_pass));
        queue.submit();
        swapchain.present();
        */
    }

    device.destroy_queue(queue);
    device.destroy_swapchain(swapchain);
    device.destroy();
    instance.destroy();
    SDL_DestroyWindow(window);
    SDL_Quit();

    // GAP HERE, everything below..ignore

    /*
    SDL_Init(SDL_INIT_VIDEO);
    auto window = SDL_CreateWindow("Memes", 1280, 720, SDL_WINDOW_VULKAN);
    auto renderer_builder =
        effect::RendererBuilder{}
            .set_window_dimensions({1280, 720})
            .set_render_dimensions({1280, 720})
            .set_app_name("Hoi")
            .set_blend_mode(effect::BlendMode::ADDITIVE)
            .set_present_mode(effect::PresentMode::UNLOCKED);
    vk::SurfaceKHR surface;
    SDL_Vulkan_CreateSurface(window, renderer_builder.init_instance(),
    nullptr, reinterpret_cast<VkSurfaceKHR*>(&surface)); auto renderer =
    renderer_builder.set_surface(surface).build();

    auto running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }
        renderer.draw();
    }
    renderer.destroy();
    SDL_DestroyWindow(window);
    SDL_Quit();
    */
}
