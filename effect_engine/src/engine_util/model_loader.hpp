#ifndef EFFECT_ENGINE_MODEL_LOADER_HPP
#define EFFECT_ENGINE_MODEL_LOADER_HPP

#include "effect_common/common.h"
#include "effect_renderer/common.h"
#include "effect_renderer/renderer/renderer.hpp"
#include "effect_renderer/scene_data/scene_data.hpp"
#include "engine_util/assets/asset_loader.hpp"
namespace effect::engine {

void load_mesh(renderer::Renderer& renderer, AssetLoader& asset_loader,
               EfeModelAssetID asset_id, std::string_view mesh_name,
               EfeMeshID mesh_id, size_t mesh_index = 0);

} // namespace effect::engine

#endif
