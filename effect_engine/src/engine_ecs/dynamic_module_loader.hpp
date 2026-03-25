#ifndef EFFECT_ENGINE_DYNAMIC_MODULE_LOADER_HPP
#define EFFECT_ENGINE_DYNAMIC_MODULE_LOADER_HPP

#include "effect_engine/ecs/ecs.h"
#include <filesystem>
#include <string>
#include <unordered_map>
namespace effect::engine {
class DynamicModuleLoader {
  public:
    DynamicModuleLoader();
    std::string load_component(std::filesystem::path module_init_path);
    std::string load_system(std::filesystem::path system_source);
    std::string load_scene(std::filesystem::path scene_source);

  private:
    std::unordered_map<std::string, EfeApiGameComponent> game_components{};
    std::unordered_map<std::string, EfeApiGameSystem> game_systems{};
    std::unordered_map<std::string, EfeApiGameScene> game_scenes{};
};
} // namespace effect::engine

#endif
