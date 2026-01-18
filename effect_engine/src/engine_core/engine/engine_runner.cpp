#include "SDL3/SDL_init.h"
#include "SDL3/SDL_timer.h"
#include "SDL3/SDL_vulkan.h"
#include "effect_engine/engine/engine_handle.h"
#include "effect_engine/game/game_api.h"
#include "engine_core/engine/engine_handler.hpp"
#include "engine_core/engine/engine_runner.hpp"
#include "engine_util/dynamic_lib/lib_loader.hpp"
#include <dlfcn.h>
#include <expected>
#include <print>

using namespace effect::engine;

void EngineRunner::init() {
    m_engine_handle.engine.init();
    m_engine_api.set_camera_speed = EfeSetCameraSpeed;
    m_game_api = load_game_lib("./libgame");
    m_game_api.init_game(&m_engine_handle, &m_engine_api);
}

std::expected<int, std::string> EngineRunner::run() {
    auto& engine = m_engine_handle.engine;
    if (!engine.m_initialised) {
        return std::unexpected<std::string>("Engine was not initialised!");
    }
    // TODO: Temporary for FPS camera testing
    m_engine_handle.engine.m_camera.eye = glm::vec3{0.0, 202.0, 10.0};

    auto running = true;

    auto& scene_data = *engine.m_scene_data;

    renderer::UniformData data{engine.m_camera.projection, engine.m_camera.view,
                               glm::mat4{}, glm::mat4{}};
    uint64_t frame{0};
    auto previous_time = SDL_GetTicksNS();
    auto current_time = SDL_GetTicksNS();
    double delta_time =
        static_cast<double>((SDL_GetTicksNS() - previous_time)) / 1000000000;
    while (running) {
        engine.m_renderer.begin_frame(frame, scene_data);
        engine.m_input_registry.refresh();
        SDL_Event event;
        current_time = SDL_GetTicksNS();
        delta_time =
            static_cast<double>(current_time - previous_time) / 1000000000;
        previous_time = current_time;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
            case SDL_EVENT_QUIT:
                running = false;
                break;
            case SDL_EVENT_WINDOW_RESIZED:
                int width;
                int height;
                SDL_GetWindowSizeInPixels(engine.m_window, &width, &height);
                engine.m_desired_extent.width = width;
                engine.m_desired_extent.height = height;
                engine.m_renderer.resize(scene_data, width, height);
                break;
            default:
                break;
            }
            engine.m_input_registry.process_event(event);
        }
        engine.m_input_registry.process_keyboard_state();
        engine.m_camera_controller.move(engine.m_input_registry,
                                        engine.m_camera, delta_time);
        m_game_api.run_game(&m_engine_handle, &m_engine_api);

        data.view_matrix = engine.m_camera.view;
        scene_data.update_uniforms(engine.m_renderer.device(),
                                   engine.m_renderer.queue(),
                                   engine.m_renderer.data_writer(), data,
                                   frame % api::vulkan::FRAMES_IN_FLIGHT);
        engine.m_renderer.regenerate_draws(engine.m_render_nodes, scene_data);
        engine.m_renderer.draw(engine.m_render_nodes, scene_data);
        ++frame;
    }
    engine.m_renderer.idle();
    m_game_api.cleanup_game(&m_engine_handle, &m_engine_api);
    unload_game_lib(m_game_api);
    engine.m_renderer.destroy_scene_data(std::move(scene_data));
    auto [ninstance, nsurface] = engine.m_renderer.destroy();
    SDL_Vulkan_DestroySurface(ninstance.instance(), nsurface, nullptr);
    ninstance.destroy();
    SDL_DestroyWindow(engine.m_window);
    SDL_Quit();

    return 0;
}
