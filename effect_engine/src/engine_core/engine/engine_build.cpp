#include "SDL3/SDL_init.h"
#include "SDL3/SDL_vulkan.h"
#include "effect_common/debug/debug.hpp"
#include "effect_engine/ecs/ecs.h"
#include "engine_core/engine/engine.hpp"
#include "engine_ecs/world.hpp"
#include <memory>

using namespace effect::engine;

Engine Engine::build(const EngineDesc& desc) {
    effect::verify(desc.desired_extent.width > 0 &&
                       desc.desired_extent.height > 0,
                   std::source_location::current(),
                   "Desireed with and height must be greater than 0!");

    bool debug;
#ifndef NDEBUG
    debug = true;
#else
    debug = false;
#endif
    auto instance = effect::renderer::Instance::build(
        {.app_name = desc.app_name, .debug = debug});

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    auto* window =
        SDL_CreateWindow(desc.app_name.c_str(), desc.desired_extent.width,
                         desc.desired_extent.height, SDL_WINDOW_VULKAN);
    SDL_SetWindowMouseGrab(window, true);
    SDL_SetWindowRelativeMouseMode(window, true);
    SDL_ShowCursor();
    vk::SurfaceKHR surface;
    SDL_Vulkan_CreateSurface(window, instance.instance(), nullptr,
                             reinterpret_cast<VkSurfaceKHR*>(&surface));
    auto renderer = renderer::Renderer::build(
        renderer::RendererDesc{.window_width = desc.desired_extent.width,
                               .window_height = desc.desired_extent.height,
                               .surface = surface,
                               .present_mode = desc.present_mode},
        std::move(instance));

    auto input_registry = InputRegistry{SDL_GetKeyboardState(nullptr)};

    std::optional<renderer::DebugUI> debug_ui{};
    if (desc.debug_ui) {
        debug_ui = renderer.create_debug_ui(window);
    }

    auto ecs_world = EfeEcsWorld{.world = std::make_unique<World>()};

    return {std::move(renderer), window,   desc.desired_extent,
            input_registry,      debug_ui, std::move(ecs_world)};
}
