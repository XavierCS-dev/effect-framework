#ifndef EFFECT_RENDERER_MODEL_DATA_HPP
#define EFFECT_RENDERER_MODEL_DATA_HPP

#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/vector_float2.hpp"
#include "glm/ext/vector_float3.hpp"
#include <effect_common/gen_vec/gen_vec.hpp>
#include <effect_renderer/common.h>
#include <effect_renderer/image/image_data.hpp>
#include <effect_renderer/primitives/vertex.hpp>
#include <fastgltf/types.hpp>
#include <optional>
#include <string>

namespace effect::renderer {

enum class ModelFilter : uint32_t {
    eNearest = 9728,
    eLinear = 9729,
    eNearestMipMapNearest = 9984,
    eLinearMipMapNearest = 9985,
    eNearestMipMapLinear = 9986,
    eLinearMipMapLinear = 9987,
};

struct ModelSampler {
    std::string name;
    ModelFilter mag_filter{};
    ModelFilter min_filter{};
    ModelFilter mip_filter{};
    // Sampler wrap is ignored
};

struct ModelImage {
    std::string name;
    ImageData data;
};

struct ModelTexture {
    std::string name;
    std::optional<size_t> image_index{};
    std::optional<size_t> sampler_index;
};

struct ModelMaterial {
    std::string name;
    std::optional<uint32_t> texture_index{};
    std::optional<EfeTextureID> texture_id{};
    std::optional<EfeSamplerID> sampler_id{};
    float metallic{};
    float roughness{};
};

struct ModelVertex {
    glm::vec3 position{};
    glm::vec3 normal{};
    glm::vec2 uv{};
};

struct ModelPrimitive {
    std::vector<ModelVertex> vertices{};
    std::vector<uint32_t> indices{};
    std::optional<size_t> material_index{};
    std::optional<EfeMaterialID> material_id{};
};

struct ModelMesh {
    std::string name;
    std::vector<ModelPrimitive> primitives{};
};

struct ModelNode {
    glm::mat4 transform{glm::identity<glm::mat4>()};
    std::optional<size_t> mesh_index{};
    std::optional<EfeMeshID> mesh_id{};
};

struct ModelInstance {
    glm::mat4 transform{glm::identity<glm::mat4>()};
};

struct CombinedImage {
    std::string name;
    ImageData data;
};

struct CombinedSampler {
    ModelFilter mag_filter;
    ModelFilter min_filter;
    ModelFilter mip_filter;
};

struct CombinedMaterial {
    std::string name;
    EfeSamplerID sampler;
    EfeTextureID texture;
    float metallic;
    float roughness;
};

struct CombinedPrimitive {
    std::vector<Vertex> vertices{};
    std::vector<Index> indices{};
    EfeMaterialID material{};
};

struct CombinedMesh {
    std::string name;
    std::vector<CombinedPrimitive> primitives;
};

} // namespace effect::renderer

#endif
