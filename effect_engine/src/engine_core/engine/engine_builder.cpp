#include "SDL3/SDL_init.h"
#include "SDL3/SDL_keyboard.h"
#include "SDL3/SDL_mouse.h"
#include "SDL3/SDL_video.h"
#include "SDL3/SDL_vulkan.h"
#include "effect_common/debug/debug_ui.hpp"
#include "effect_renderer/common.h"
#include "effect_renderer/renderer/instance_builder.hpp"
#include "effect_renderer/renderer/renderer_builder.hpp"
#include "engine_core/engine/engine.hpp"
#include "engine_core/engine/engine_builder.hpp"
#include "engine_core/inputs/input_registry.hpp"
#include "vulkan/vulkan.hpp"
#include <SDL3/SDL_hints.h>
#include <cassert>
#include <effect_common/debug/debug.hpp>
#include <optional>
#include <vulkan/vulkan_core.h>

using namespace effect::engine;

Engine EngineBuilder::build() {
    effect::verify(desired_extent.width > 0 && desired_extent.height > 0,
                   std::source_location::current(),
                   "Desireed with and height must be greater than 0!");
    auto instance = effect::renderer::InstanceBuilder{}
                        .set_app_name(app_name)
#ifndef NDEBUG
                        .set_debug_enable(true)
#else
                        .set_debug_enable(false)
#endif
                        .build();

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    auto* window = SDL_CreateWindow(app_name.c_str(), desired_extent.width,
                                    desired_extent.height, SDL_WINDOW_VULKAN);
    SDL_SetWindowMouseGrab(window, true);
    SDL_SetWindowRelativeMouseMode(window, true);
    SDL_ShowCursor();
    vk::SurfaceKHR surface;
    SDL_Vulkan_CreateSurface(window, instance.instance(), nullptr,
                             reinterpret_cast<VkSurfaceKHR*>(&surface));
    auto renderer = renderer::RendererBuilder{}
                        .set_present_mode(EFE_PRESENT_MODE_UNLOCKED)
                        .set_surface(surface)
                        .set_window_width(desired_extent.width)
                        .set_window_height(desired_extent.height)
                        .build(std::move(instance));

    auto input_registry = InputRegistry{SDL_GetKeyboardState(nullptr)};

    std::optional<renderer::DebugUI> debug_ui{};
    if (enable_debug_ui) {
        debug_ui = renderer.create_debug_ui(window);
    }

    return {std::move(renderer), window, desired_extent, input_registry,
            debug_ui};
}
