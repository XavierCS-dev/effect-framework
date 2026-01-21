#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_keycode.h"
#include "SDL3/SDL_mouse.h"
#include "SDL3/SDL_timer.h"
#include "SDL3/SDL_vulkan.h"
#include "effect_engine/engine/engine_handle.h"
#include "effect_engine/game/game_api.h"
#include "effect_vulkan/constants.h"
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
    bool show_cursor = false;
    double accumulated_time = 0.0;
    while (running) {
        engine.m_renderer.begin_frame(frame, scene_data);
        engine.m_input_registry.refresh();
        SDL_Event event;
        current_time = SDL_GetTicksNS();
        delta_time =
            static_cast<double>(current_time - previous_time) / 1000000000;
        accumulated_time += delta_time;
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
            case SDL_EVENT_KEY_DOWN:
                if (event.key.key == SDLK_TAB) {
                    show_cursor = !show_cursor;
                }
            default:
                break;
            }
            engine.m_input_registry.process_event(event);
            if (engine.m_debug_ui) {
                engine.m_debug_ui->process_event(&event);
            }
        }
        if (engine.m_debug_ui) {
            m_debug_info.node_count = engine.m_render_nodes.size();
            m_debug_info.world_position = engine.m_camera.eye;
            if (accumulated_time > 1.0) {
                m_debug_info.fps = 1.0 / delta_time;
                accumulated_time = 0.0;
            }
            m_debug_info.instance_count = 0;
            for (auto& node : engine.m_render_nodes) {
                auto block = *scene_data.instances().get(node.instance_block);
                m_debug_info.instance_count += block.get().count;
            }
            m_debug_info.instance_buffer_bytes =
                scene_data.instance_buffer_allocator().end_bytes();
            m_debug_info.instance_buffer_end =
                scene_data.instance_buffer_allocator().end();
            m_debug_info.instance_buffer_size = scene_data.instance_buffer_size(
                frame % api::vulkan::FRAMES_IN_FLIGHT);
            engine.m_debug_ui->begin_render_frame(m_debug_info);
            engine.m_renderer.set_debug_ui(*engine.m_debug_ui);
        }
        if (show_cursor) {
            SDL_SetWindowRelativeMouseMode(engine.m_window, false);
            SDL_ShowCursor();
        } else {
            SDL_SetWindowRelativeMouseMode(engine.m_window, true);
            engine.m_input_registry.process_keyboard_state();
            engine.m_camera_controller.move(engine.m_input_registry,
                                            engine.m_camera, delta_time);
        }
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
    if (engine.m_debug_ui) {
        engine.m_renderer.destroy_debug_ui(*engine.m_debug_ui);
    }
    auto [ninstance, nsurface] = engine.m_renderer.destroy();
    SDL_Vulkan_DestroySurface(ninstance.instance(), nsurface, nullptr);
    ninstance.destroy();
    SDL_DestroyWindow(engine.m_window);
    SDL_Quit();

    return 0;
}
