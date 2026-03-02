#ifndef EFFECT_RENDERER_MODEL_DATA_HPP
#define EFFECT_RENDERER_MODEL_DATA_HPP

#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/vector_float2.hpp"
#include "glm/ext/vector_float3.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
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
    static ModelSampler Default() {
        return {.name = "Default Sampler",
                .mag_filter = ModelFilter::eLinear,
                .min_filter = ModelFilter::eLinear,
                .mip_filter = ModelFilter::eLinear};
    }
    // Sampler wrap is ignored
};

struct ModelImage {
    std::string name;
    ImageData data;

    static ModelImage Default() {
        int width = 250;
        int height = 250;
        int channel_count = 4;
        uint32_t byte_count = width * height * channel_count;
        std::byte* data = reinterpret_cast<std::byte*>(malloc(byte_count));
        std::memset(data, 0b11111111, byte_count);
        auto image_data =
            ImageData{.data = reinterpret_cast<unsigned char*>(data),
                      .width = width,
                      .height = height,
                      .channels = channel_count,
                      .channel_byte_size = 1,
                      .requires_mip_levels = true};
        return {.name = "Default Image", .data = image_data};
    }
};

// Before removing optinal here and elsewhere, add branch if it is missing
struct ModelTexture {
    std::string name;
    size_t image_index{};
    size_t sampler_index{};
    static ModelTexture Default(size_t default_image, size_t default_sampler) {
        return {.name = "Default Texture",
                .image_index = default_image,
                .sampler_index = default_sampler};
    }
};

struct ModelMaterial {
    std::string name;
    size_t texture_index{};
    float metallic{};
    float roughness{};

    static ModelMaterial Default(size_t default_texture) {
        return {.name = "Default Material",
                .texture_index = default_texture,
                .metallic = 0.0,
                .roughness = 1.0};
    }
};

struct ModelVertex {
    glm::vec3 position{};
    glm::vec3 normal{};
    glm::vec2 uv{};
};

struct ModelPrimitive {
    std::vector<ModelVertex> vertices{};
    std::vector<uint32_t> indices{};
    size_t material_index{};
};

struct ModelMesh {
    std::string name;
    std::vector<ModelPrimitive> primitives{};
};

struct ModelNode {
    glm::mat4 transform{glm::identity<glm::mat4>()};
    size_t mesh_index{};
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
