#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_video.h"
#include "SDL3/SDL_vulkan.h"
#include "effect_renderer/common.hpp"
#include "effect_renderer/renderer/instance.hpp"
#include "stb_image.h"
#include "vulkan/vulkan.hpp"
#include <effect_renderer/gltf/gltf_loader.hpp>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include <effect_renderer/renderer/instance_builder.hpp>
#include <effect_renderer/renderer/renderer_builder.hpp>

int main(void) {
    auto instance = effect::renderer::InstanceBuilder{}
                        .set_app_name("My Renderer")
                        .set_debug_enable(false)
#ifndef NDEBUG
                        .set_debug_enable(true)
#endif
                        .build();
    SDL_Init(SDL_INIT_VIDEO);
    auto window = SDL_CreateWindow("Memes", 1920, 1080, SDL_WINDOW_VULKAN);
    vk::SurfaceKHR surface;
    SDL_Vulkan_CreateSurface(window, instance.instance(), nullptr,
                             reinterpret_cast<VkSurfaceKHR*>(&surface));

    // C wrapper API will have custom present mode, extent etc types
    int window_width;
    int window_height;
    SDL_GetWindowSize(window, &window_width, &window_height);
    auto renderer = effect::renderer::RendererBuilder{}
                        .set_window_width(static_cast<uint32_t>(window_width))
                        .set_window_height(static_cast<uint32_t>(window_height))
                        .set_present_mode(effect::renderer::PresentMode::eVsync)
                        .set_surface(surface)
                        .build(std::move(instance));
    auto scene_data = renderer.allocate_scene_data(1920, 1080);

    auto running = true;

    uint64_t frame{0};
    while (running) {
        renderer.begin_frame(frame, scene_data);
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
            case SDL_EVENT_QUIT:
                running = false;
                break;
            case SDL_EVENT_WINDOW_RESIZED:
                int width;
                int height;
                SDL_GetWindowSizeInPixels(window, &width, &height);
                renderer.resize(width, height);
                break;
            default:
                break;
            }
        }
        renderer.regenerate_draws({}, scene_data);
        renderer.draw({}, scene_data);
        ++frame;
    }
    renderer.idle();
    renderer.destroy_scene_data(std::move(scene_data));
    auto [ninstance, nsurface] = renderer.destroy();
    SDL_Vulkan_DestroySurface(ninstance.instance(), nsurface, nullptr);
    ninstance.destroy();
    SDL_DestroyWindow(window);
    SDL_Quit();
}
