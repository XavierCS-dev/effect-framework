#include "effect/image/image_data.h"
#define STB_IMAGE_IMPLEMENTATION

#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_video.h"
#include "SDL3/SDL_vulkan.h"
#include "stb_image_write.h"

#include "effect_vulkan/instance/instance.h"
#include "effect_vulkan/instance/instance_builder.h"
#include "effect_vulkan/renderer/renderer_builder.h"

int main(void) {

    // TODO: load image here using stb image

    auto grass_top = effect::ImageData{};
    grass_top.data = stbi_load("test_assets/grass_top.png", &grass_top.width,
                               &grass_top.height, &grass_top.channels, 0);
    grass_top.channel_byte_size = 1;
    auto grass_side = effect::ImageData{};
    grass_side.data = stbi_load("test_assets/grass_side.png", &grass_side.width,
                                &grass_side.height, &grass_side.channels, 0);
    grass_side.channel_byte_size = 1;
    auto grass_bottom = effect::ImageData{};
    grass_bottom.data =
        stbi_load("test_assets/grass_base.png", &grass_bottom.width,
                  &grass_bottom.height, &grass_bottom.channels, 0);
    grass_bottom.channel_byte_size = 1;

    auto instance = effect::api::vulkan::InstanceBuilder{}
                        .set_app_name("My Renderer")
                        .set_debug_enable(false)
#ifndef NDEBUG
                        .set_debug_enable(true)
#endif
                        .build();
    SDL_Init(SDL_INIT_VIDEO);
    auto window = SDL_CreateWindow("Memes", 2560, 1440, SDL_WINDOW_VULKAN);
    vk::SurfaceKHR surface;
    SDL_Vulkan_CreateSurface(window, instance.instance(), nullptr,
                             reinterpret_cast<VkSurfaceKHR*>(&surface));

    // C wrapper API will have custom present mode, extent etc types
    auto renderer = effect::api::vulkan::RendererBuilder()
                        .set_window_dimensions({2560, 1440})
                        .set_present_mode(vk::PresentModeKHR::eMailbox)
                        .set_surface(surface)
                        .build(std::move(instance));

    // TODO: pass pointer to image data here, incl length, dimensions etc
    renderer.init_data(grass_top, grass_side, grass_bottom);

    auto running = true;

    while (running) {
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
        renderer.draw();
    }

    renderer.idle();
    auto [ninstance, nsurface] = renderer.destroy();
    SDL_Vulkan_DestroySurface(ninstance.instance(), nsurface, nullptr);
    ninstance.destroy();
    SDL_DestroyWindow(window);
    SDL_Quit();
    stbi_image_free(grass_top.data);
    stbi_image_free(grass_side.data);
    stbi_image_free(grass_bottom.data);
}
