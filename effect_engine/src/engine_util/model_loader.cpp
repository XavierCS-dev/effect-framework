#include "effect_common/common.h"
#include "effect_common/debug/logger.hpp"
#include "effect_renderer/common.h"
#include "effect_renderer/primitives/model_data.hpp"
#include "effect_renderer/primitives/render_node.hpp"
#include "effect_renderer/renderer/renderer.hpp"
#include "effect_renderer/scene_data/scene_data.hpp"
#include "engine_util/gltf/gltf_loader.hpp"
#include "vulkan/vulkan.hpp"
#include <engine_util/model_loader.hpp>
#include <print>
#include <vulkan/vulkan_core.h>

using namespace effect::engine;

void effect::engine::load_mesh(renderer::Renderer& renderer,
                               AssetLoader& asset_loader,
                               EfeModelAssetID asset_id,
                               std::string_view mesh_name, EfeMeshID mesh_id,
                               size_t mesh_index) {
    // TODO: PROBLEM: loading this way will cause duplicated textures, samplers
    // etc..
    auto& loader = asset_loader.get(asset_id);
    auto mesh_name_str = std::string{mesh_name};
    if (!loader.mesh_map.contains(mesh_name_str)) {
        effect::log_err(std::format("Asset: {} does not contain mesh: {}",
                                    loader.path(), mesh_name),
                        std::source_location::current(), true);
    }
    auto& mesh_vec = loader.mesh_map.at(mesh_name_str);
    auto mesh_idx = mesh_vec[mesh_index];
    auto& mesh = loader.meshes[mesh_idx];
    renderer::CombinedMesh combined_mesh{.name = mesh.name, .primitives = {}};
    for (auto& primitive : mesh.primitives) {
        renderer::CombinedPrimitive combined_primitive{};
        combined_primitive.vertices.reserve(primitive.vertices.size());
        combined_primitive.indices.append_range(primitive.indices);
        for (auto& vertex : primitive.vertices) {
            combined_primitive.vertices.emplace_back(vertex.position,
                                                     vertex.uv);
        }
        auto& material = loader.materials[primitive.material_index];
        auto& texture = loader.textures[material.texture_index];
        auto& image = loader.images[texture.image_index];
        auto& sampler = loader.samplers[texture.sampler_index];
        auto sampler_id =
            renderer.insert_sampler({.mag_filter = sampler.mag_filter,
                                     .min_filter = sampler.min_filter,
                                     .mip_filter = sampler.mip_filter});
        auto texture_id = renderer.insert_texture(
            {.name = image.name, .data = image.data}, sampler_id);

        auto material_id =
            renderer.insert_material({.name = material.name,
                                      .sampler = sampler_id,
                                      .texture = texture_id,
                                      .metallic = material.metallic,
                                      .roughness = material.roughness});
        combined_primitive.material = material_id;

        combined_mesh.primitives.emplace_back(std::move(combined_primitive));
    }
    renderer.insert_mesh(combined_mesh, mesh_id);
}
