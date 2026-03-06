#ifndef EFFECT_GLTF_LOADER_H
#define EFFECT_GLTF_LOADER_H

#include "effect_common/util/util_macros.hpp"
#include "fastgltf/core.hpp"
#include "fastgltf/types.hpp"
#include "stb_image.h"
#include <effect_common/debug/logger.hpp>
#include <effect_renderer/image/image_data.hpp>
#include <effect_renderer/primitives/model_data.hpp>
#include <fastgltf/glm_element_traits.hpp>
#include <fastgltf/math.hpp>
#include <fastgltf/util.hpp>
#include <filesystem>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace effect::engine {

struct DefaultIndices {
    std::optional<size_t> sampler{};
    std::optional<size_t> image{};
    std::optional<size_t> texture{};
    std::optional<size_t> material{};
};

// The optionals will potentially damage performance..may be able to calculate
// these, eg create a default material or texture where missing, calculate
// perpendicular normal etc
class GLTFAssetLoader {
  public:
    GETTER(path)

    GLTFAssetLoader() = delete;
    GLTFAssetLoader(std::filesystem::path& path) {
        m_load_data(path);
        m_path = path;
    }
    GLTFAssetLoader(const GLTFAssetLoader&) = delete;
    GLTFAssetLoader& operator=(const GLTFAssetLoader&) = delete;
    GLTFAssetLoader(GLTFAssetLoader&&) = default;
    GLTFAssetLoader& operator=(GLTFAssetLoader&&) = default;
    ~GLTFAssetLoader();

    std::vector<renderer::ModelSampler> samplers{};
    std::vector<renderer::ModelImage> images{};
    std::vector<renderer::ModelTexture> textures{};
    std::vector<renderer::ModelMaterial> materials{};
    std::vector<renderer::ModelMesh> meshes{};
    std::unordered_map<std::string, std::vector<size_t>> mesh_map{};
    std::vector<renderer::ModelNode> nodes{};

    // look at destroy func or custom destructor etc to destroy stb image memory

  private:
    // Called by constructor
    void m_load_data(std::filesystem::path& asset_path);
    void m_load_samplers(fastgltf::Expected<fastgltf::Asset>& asset);
    void m_load_images(fastgltf::Expected<fastgltf::Asset>& asset,
                       std::string_view asset_path);
    void m_load_textures(fastgltf::Expected<fastgltf::Asset>& asset);
    void m_load_materials(fastgltf::Expected<fastgltf::Asset>& asset);
    renderer::ModelPrimitive
    m_load_primitive(fastgltf::Expected<fastgltf::Asset>& asset,
                     fastgltf::Mesh& asset_mesh, std::string_view asset_path,
                     fastgltf::Primitive& asset_primitive);
    void m_load_meshes(fastgltf::Expected<fastgltf::Asset>& asset,
                       std::string_view asset_path);
    void m_load_nodes(fastgltf::Expected<fastgltf::Asset>& asset);

    DefaultIndices m_defaults{};
    std::string m_path{};
};

} // namespace effect::engine

#endif
