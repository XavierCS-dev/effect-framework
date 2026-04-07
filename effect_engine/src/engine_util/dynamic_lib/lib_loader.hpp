#ifndef EFFECT_ENGINE_LIB_LOADER_HPP
#define EFFECT_ENGINE_LIB_LOADER_HPP

#include "effect_engine/ecs/ecs.h"
#include "effect_engine/game/game_api.h"
#include <filesystem>
namespace effect::engine {

/// Suports Linux and Windows

// This makes more sense as a json file or similar, switch to that later on.
EfeApiGameConfig load_config_module(std::filesystem::path lib_path);

EfeApiGameScene load_scene_module(std::filesystem::path lib_path);

EfeApiGameSystem load_system_module(std::filesystem::path lib_path);

EfeApiGameComponent load_component_module(std::filesystem::path lib_path);

#if _WIN32

#else

#include "dlfcn.h"

template <typename T> void unload_module(T module) { dlclose(module.handle); }

#endif

} // namespace effect::engine

#endif
