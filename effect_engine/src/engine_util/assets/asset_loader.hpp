#ifndef EFFECT_ENGINE_ASSET_LOADER_HPP
#define EFFECT_ENGINE_ASSET_LOADER_HPP

#include "effect_common/common.h"
#include "engine_util/gltf/gltf_loader.hpp"
#include <filesystem>
#include <unordered_map>
namespace effect::engine {
class AssetLoader {
  public:
    AssetLoader() = default;

    AssetLoader(const AssetLoader&) = delete;
    AssetLoader& operator=(const AssetLoader&) = delete;
    AssetLoader(AssetLoader&&) = default;
    AssetLoader& operator=(AssetLoader&&) = default;
    ~AssetLoader() = default;

    void load_gltf(std::filesystem::path& path, EfeModelAssetID id);
    void unload_gltf(EfeModelAssetID id);

    bool contains(EfeModelAssetID id);
    const GLTFAssetLoader& get(EfeModelAssetID id);

  private:
    std::unordered_map<EfeModelAssetID, GLTFAssetLoader> m_loaded_assets{};
};
} // namespace effect::engine

#endif
