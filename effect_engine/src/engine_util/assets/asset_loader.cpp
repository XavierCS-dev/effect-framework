#include "effect_common/common.h"
#include "engine_util/assets/asset_loader.hpp"
#include "engine_util/gltf/gltf_loader.hpp"
#include <filesystem>

using namespace effect::engine;

void AssetLoader::load_gltf(std::filesystem::path& path, EfeModelAssetID id) {
    m_loaded_assets.insert({id, GLTFAssetLoader{path}});
}

void AssetLoader::unload_gltf(EfeModelAssetID id) { m_loaded_assets.erase(id); }

bool AssetLoader::contains(EfeModelAssetID id) {
    return m_loaded_assets.contains(id);
}

const GLTFAssetLoader& AssetLoader::get(EfeModelAssetID id) {
    return m_loaded_assets.at(id);
}
