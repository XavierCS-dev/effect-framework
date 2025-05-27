#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_surface.h"
#include "SDL3/SDL_video.h"
#include "SDL3/SDL_vulkan.h"
/*
#include "command_pool_builder.h"
#include "image.h"
#include "image_builder.h"
#include "image_descriptors.h"
#include "image_writer.h"
#include "src/renderer/renderer_builder.h"
#include "src/renderer/renderer_descriptors.h"
#include "swapchain.h"
#include "swapchain_builder.h"
#include "vma.h"
#include "vulkan_handles.h"
#include <print>
#include <unistd.h>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>
*/

#include "effect/descriptors/descriptors.h"
#include "effect/device/instance.h"
#include "effect/device/instance_builder.h"

int main(void) {
    auto instance_variant = effect::InstanceBuilder{}
                                .set_app_name("Memes")
                                .set_debug_enable(true)
                                .set_graphics_api(effect::GraphicsAPI::Vulkan)
                                .build();
    auto instance = std::move(std::get<0>(instance_variant));
    SDL_Init(SDL_INIT_VIDEO);
    auto window = SDL_CreateWindow("Memes", 1280, 720, SDL_WINDOW_VULKAN);
    vk::SurfaceKHR surface;
    SDL_Vulkan_CreateSurface(window, instance.instance().instance(), nullptr,
                             reinterpret_cast<VkSurfaceKHR*>(&surface));
    instance.instance().set_m_surface(surface);
    auto device = instance.create_device();
    /*
    auto queue = device.create_queue({});
    auto swapchain_desc = SwapchainDesc{}
                              .set_window_extent({1920, 1080})
                              .set_draw_extent({1920, 1080})
                              .set_colour_space(ColourSpace::SRGB)
                              .set_present_mode(PresentMode::FIFO);
    auto swapchain = device.create_swapchain(swapchain_desc);
    auto layout_desc = PipelineLayoutDesc{};
    auto layout = device.create_pipeline_layout(layout_desc)
    auto pipeline_desc = PipelineDesc{}.set_layout(layout);
    auto pipeline = device.create_pipeline(pipeline_desc);
    */

    device.destroy();
    instance.destroy();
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
    SDL_Vulkan_CreateSurface(window, renderer_builder.init_instance(), nullptr,
                             reinterpret_cast<VkSurfaceKHR*>(&surface));
    auto renderer = renderer_builder.set_surface(surface).build();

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
