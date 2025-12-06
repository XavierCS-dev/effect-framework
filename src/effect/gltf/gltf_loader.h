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
    fastgltf::Filter mag_filter{};
    fastgltf::Filter min_filter{};
    // Sampler wrap is ignored
};

struct GLTFTexture {
    std::optional<size_t> image_index{};
    std::optional<size_t> sampler_index;
};

struct GLTFMaterial {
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
    std::vector<GLTFPrimitive> primitives{};
};

struct GLTFNode {
    glm::mat4 transform{glm::identity<glm::mat4>()};
    std::optional<uint32_t> mesh_index{};
};

// The optionals will potentially damage performance..may be able to calculate
// these, eg create a default material or texture where missing, calculate
// perpendicular normal etc
class GLTFLoader {
  public:
    GLTFLoader() = delete;
    GLTFLoader(std::filesystem::path path) {
        load_data(path);
        load_nodes();
    }

    std::vector<GLTFSampler> samplers{};
    std::vector<ImageData> images{};
    std::vector<GLTFTexture> textures{};
    std::vector<GLTFMaterial> materials{};
    std::vector<GLTFMesh> meshes{};
    std::vector<GLTFNode> nodes{};

    // look at destroy func or custom destructor etc to destroy stb image memory

  private:
    // Called by constructor
    void load_nodes();
    void load_data(std::filesystem::path);
};

} // namespace effect

#endif
