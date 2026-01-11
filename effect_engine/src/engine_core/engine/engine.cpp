#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_vulkan.h"
#include "engine_core/engine/engine.hpp"
#include "engine_util/model_loader.hpp"
#include <expected>

using namespace effect::engine;

void Engine::init() {
    m_scene_data.emplace(m_renderer.allocate_scene_data(
        m_desired_extent.width, m_desired_extent.height));
    // temporary model to test inputs.
    m_render_nodes.push_back(
        load_model(m_renderer, *m_scene_data, "./cube.glb", 0));
    m_initialised = true;
}

std::expected<int, std::string> Engine::run() {
    if (!m_initialised) {
        return std::unexpected<std::string>("Engine was not initialised!");
    }

    auto running = true;

    auto& scene_data = *m_scene_data;

    uint64_t frame{0};
    while (running) {
        m_renderer.begin_frame(frame, scene_data);
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
            case SDL_EVENT_QUIT:
                running = false;
                break;
            case SDL_EVENT_WINDOW_RESIZED:
                int width;
                int height;
                SDL_GetWindowSizeInPixels(m_window, &width, &height);
                m_renderer.resize(width, height);
                break;
            default:
                break;
            }
        }
        m_renderer.regenerate_draws(m_render_nodes, scene_data);
        m_renderer.draw(m_render_nodes, scene_data);
        ++frame;
    }
    m_renderer.idle();
    m_renderer.destroy_scene_data(std::move(scene_data));
    auto [ninstance, nsurface] = m_renderer.destroy();
    SDL_Vulkan_DestroySurface(ninstance.instance(), nsurface, nullptr);
    ninstance.destroy();
    SDL_DestroyWindow(m_window);
    SDL_Quit();

    return 0;
}
