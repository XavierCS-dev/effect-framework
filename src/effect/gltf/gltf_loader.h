#ifndef EFFECT_RENDERER_GLTF_LOADER_HPP
#define EFFECT_RENDERER_GLTF_LOADER_HPP

#include "fastgltf/core.hpp"
#include "fastgltf/types.hpp"

#include <effect_renderer/primitives/model_data.hpp>
#include <filesystem>
#include <string_view>
#include <vector>
namespace effect::renderer {

// The optionals will potentially damage performance..may be able to calculate
// these, eg create a default material or texture where missing, calculate
// perpendicular normal etc
class GLTFAssetLoader {
  public:
    GLTFAssetLoader() = delete;
    GLTFAssetLoader(std::filesystem::path path) { m_load_data(path); }

    std::vector<ModelSampler> samplers{};
    std::vector<ModelImage> images{};
    std::vector<ModelTexture> textures{};
    std::vector<ModelMaterial> materials{};
    std::vector<ModelMesh> meshes{};
    std::vector<ModelNode> nodes{};

    void destroy();

    // look at destroy func or custom destructor etc to destroy stb image memory

  private:
    // Called by constructor
    void m_load_data(std::filesystem::path asset_path);
    void m_load_samplers(fastgltf::Expected<fastgltf::Asset>& asset);
    void m_load_images(fastgltf::Expected<fastgltf::Asset>& asset,
                       std::string_view asset_path);
    void m_load_textures(fastgltf::Expected<fastgltf::Asset>& asset);
    void m_load_materials(fastgltf::Expected<fastgltf::Asset>& asset);
    void m_load_meshes(fastgltf::Expected<fastgltf::Asset>& asset,
                       std::string_view asset_path);
    void m_load_nodes(fastgltf::Expected<fastgltf::Asset>& asset);
};

} // namespace effect::renderer

#endif
