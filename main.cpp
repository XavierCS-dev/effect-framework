/*
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_surface.h"
#include "SDL3/SDL_video.h"
#include "SDL3/SDL_vulkan.h"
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

import EffectRenderer.effect.device;

int main(void) {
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
