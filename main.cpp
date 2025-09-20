#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_video.h"
#include "SDL3/SDL_vulkan.h"

#include "effect/instance/instance_builder.h"
#include "effect_vulkan/device/instance.h"
#include "effect_vulkan/renderer/renderer_builder.h"

int main(void) {
    auto instance = effect::InstanceBuilder<effect::api::vulkan::Instance>{}
                        .set_app_name("Memes")
                        .set_debug_enable(true)
                        .build();
    SDL_Init(SDL_INIT_VIDEO);
    auto window = SDL_CreateWindow("Memes", 1280, 720, SDL_WINDOW_VULKAN);
    vk::SurfaceKHR surface;
    SDL_Vulkan_CreateSurface(window, instance.instance(), nullptr,
                             reinterpret_cast<VkSurfaceKHR*>(&surface));

    auto renderer = effect::api::vulkan::RendererBuilder()
                        .set_desc(effect::api::vulkan::RendererDescriptor{}
                                      .set_app_name("My Renderer")
                                      .set_window_dimensions({1920, 1080}))
                        .build();

    auto running = true;

    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
            case SDL_EVENT_QUIT:
                running = false;
                break;
            default:
                break;
            }
            renderer.draw();
        }
    }

    renderer.destroy();
    SDL_DestroyWindowSurface(window);
    SDL_DestroyWindowSurface(window);
    SDL_Quit();
}
