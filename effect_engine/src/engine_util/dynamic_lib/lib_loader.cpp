#include "effect_engine/game/game_api.h"
#include <cerrno>
#include <engine_util/dynamic_lib/lib_loader.hpp>
#include <filesystem>
#include <print>

using namespace effect::engine;

#ifdef _WIN32

#else
#include <dlfcn.h>

EfeApiGameConfig
effect::engine::load_config_module(std::filesystem::path lib_path) {
    lib_path.replace_extension(".so");
    auto config = EfeApiGameConfig{};
    config.handle = dlopen(lib_path.c_str(), RTLD_LAZY);
    auto error = dlerror();
    if (error != nullptr) {
        std::println("Failed to load {}: {}", lib_path.c_str(), error);
    }
    config.init_app =
        reinterpret_cast<AppInitPtr>(dlsym(config.handle, "init_app"));
    error = dlerror();
    if (error != nullptr) {
        std::println("Failed to load init_app in {}: {}", lib_path.c_str(),
                     error);
    }
    return config;
}

EfeApiGameScene
effect::engine::load_scene_module(std::filesystem::path lib_path);

EfeApiGameSystem
effect::engine::load_system_module(std::filesystem::path lib_path);

EfeApiGameComponent
effect::engine::load_component_module(std::filesystem::path lib_path);

#endif
