#ifndef EFFECT_ENGINE_MODEL_LOADER_HPP
#define EFFECT_ENGINE_MODEL_LOADER_HPP

#include "effect_renderer/primitives/render_node.hpp"
#include "effect_renderer/renderer/renderer.hpp"
#include "effect_renderer/scene_data/scene_data.hpp"
#include <filesystem>
namespace effect::engine {
renderer::RenderNode load_model(renderer::Renderer& renderer,
                                std::filesystem::path path);
}

#endif
