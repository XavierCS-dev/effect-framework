#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_video.h"
#include "SDL3/SDL_vulkan.h"
#include "effect/gltf/gltf_loader.h"
#include "effect/primitives/camera.h"
#include "effect_vulkan/data/load_data.h"
#include "glm/ext/matrix_clip_space.hpp"
#include "stb_image.h"
#include <cstdlib>
#include <iostream>
#include <ostream>
#include <print>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "effect/primitives/render_node.h"
#include "stb_image_write.h"

#include "effect_vulkan/instance/instance.h"
#include "effect_vulkan/instance/instance_builder.h"
#include "effect_vulkan/renderer/renderer_builder.h"
int main(void) {
    /* auto loader =
        effect::GLTFAssetLoader{"test_assets/Suzanne/glTF/Suzanne.gltf"}; */
    auto loader = effect::GLTFAssetLoader{"test_assets/cube.glb"};

    auto instance = effect::api::vulkan::InstanceBuilder{}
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
    auto renderer =
        effect::api::vulkan::RendererBuilder()
            .set_window_dimensions({static_cast<uint32_t>(window_width),
                                    static_cast<uint32_t>(window_height)})
            .set_present_mode(vk::PresentModeKHR::eFifo)
            .set_surface(surface)
            .build(std::move(instance));

    auto& scene_data = renderer.scene_data();
    std::vector<effect::RenderNode> render_nodes = {
        effect::api::vulkan::load_gltf_node(renderer.device(), renderer.queue(),
                                            renderer.data_writer(), loader,
                                            renderer.scene_data(), 0)};

    auto running = true;

    uint64_t frame;
    while (running) {
        renderer.begin_frame(frame);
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
        renderer.regenerate_draws(render_nodes);
        renderer.draw(render_nodes);
        ++frame;
    }

    renderer.idle();
    auto [ninstance, nsurface] = renderer.destroy();
    SDL_Vulkan_DestroySurface(ninstance.instance(), nsurface, nullptr);
    ninstance.destroy();
    SDL_DestroyWindow(window);
    SDL_Quit();
    loader.destroy();
}
