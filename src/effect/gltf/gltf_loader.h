#ifndef EFFECT_GLTF_LOADER_H
#define EFFECT_GLTF_LOADER_H

#include "effect/image/image_data.h"
#include "fastgltf/core.hpp"
#include "fastgltf/types.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/vector_float2.hpp"
#include "glm/ext/vector_float3.hpp"

#include <cstddef>
#include <filesystem>
#include <optional>
#include <string_view>
#include <vector>
namespace effect {
// TODO: Reorganise to enable instancing easily
// Also figure out what is going on with the memory...
// Consider using vectors and indices into those instead of pointers

enum class FilterType {
    eNearest = 9728,
    eLinear = 9729,
    eNearestMipmapNearest = 9984,
    eLinearMipmapNearest = 9985,
    eNearestMipmapLinear = 9986,
    eLinearMipmapLinear = 9987
};

struct GLTFSampler {
    std::string name;
    fastgltf::Filter mag_filter{};
    fastgltf::Filter min_filter{};
    // Sampler wrap is ignored
};

struct GLTFImage {
    std::string name;
    ImageData data;
};

struct GLTFTexture {
    std::string name;
    std::optional<size_t> image_index{};
    std::optional<size_t> sampler_index;
};

struct GLTFMaterial {
    std::string name;
    std::optional<uint32_t> texture_index{};
    float metallic{};
    float roughness{};
};

struct GLTFVertex {
    glm::vec3 position{};
    glm::vec3 normal{};
    glm::vec2 uv{};
};

struct GLTFPrimitive {
    std::vector<GLTFVertex> vertices{};
    std::vector<uint32_t> indices{};
    std::optional<size_t> material_index{};
};

struct GLTFMesh {
    std::string name;
    std::vector<GLTFPrimitive> primitives{};
};

struct GLTFNode {
    glm::mat4 transform{glm::identity<glm::mat4>()};
    std::optional<size_t> mesh_index{};
};

// The optionals will potentially damage performance..may be able to calculate
// these, eg create a default material or texture where missing, calculate
// perpendicular normal etc
class GLTFAssetLoader {
  public:
    GLTFAssetLoader() = delete;
    GLTFAssetLoader(std::filesystem::path path) { m_load_data(path); }

    std::vector<GLTFSampler> samplers{};
    std::vector<GLTFImage> images{};
    std::vector<GLTFTexture> textures{};
    std::vector<GLTFMaterial> materials{};
    std::vector<GLTFMesh> meshes{};
    std::vector<GLTFNode> nodes{};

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

} // namespace effect

#endif
