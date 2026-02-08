#include "SDL3/SDL_init.h"
#include "SDL3/SDL_keyboard.h"
#include "SDL3/SDL_mouse.h"
#include "SDL3/SDL_video.h"
#include "SDL3/SDL_vulkan.h"
#include "effect_common/debug/debug_ui.hpp"
#include "effect_renderer/common.h"
#include "effect_renderer/renderer/instance.hpp"
#include "effect_renderer/renderer/renderer.hpp"
#include "engine_core/engine/engine.hpp"
#include "engine_core/engine/engine_builder.hpp"
#include "engine_core/inputs/input_registry.hpp"
#include "vulkan/vulkan.hpp"
#include <SDL3/SDL_hints.h>
#include <cassert>
#include <effect_common/debug/debug.hpp>
#include <optional>
#include <utility>
#include <vulkan/vulkan_core.h>

using namespace effect::engine;

Engine EngineBuilder::build() {
    effect::verify(desired_extent.width > 0 && desired_extent.height > 0,
                   std::source_location::current(),
                   "Desireed with and height must be greater than 0!");

    bool debug;
#ifndef NDEBUG
    debug = true;
#else
    debug = false;
#endif
    auto instance = effect::renderer::Instance::build(
        {.app_name = app_name, .debug = debug});

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    auto* window = SDL_CreateWindow(app_name.c_str(), desired_extent.width,
                                    desired_extent.height, SDL_WINDOW_VULKAN);
    SDL_SetWindowMouseGrab(window, true);
    SDL_SetWindowRelativeMouseMode(window, true);
    SDL_ShowCursor();
    vk::SurfaceKHR surface;
    SDL_Vulkan_CreateSurface(window, instance.instance(), nullptr,
                             reinterpret_cast<VkSurfaceKHR*>(&surface));
    auto renderer = renderer::Renderer::build(
        renderer::RendererDesc{.window_width = desired_extent.width,
                               .window_height = desired_extent.height,
                               .surface = surface,
                               .present_mode = EFE_PRESENT_MODE_UNLOCKED},
        std::move(instance));

    auto input_registry = InputRegistry{SDL_GetKeyboardState(nullptr)};

    std::optional<renderer::DebugUI> debug_ui{};
    if (enable_debug_ui) {
        debug_ui = renderer.create_debug_ui(window);
    }

    return {std::move(renderer), window, desired_extent, input_registry,
            debug_ui};
}
