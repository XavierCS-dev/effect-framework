#include "effect/debug/logger.h"
#include "effect/gltf/gltf_loader.h"
#include "effect/primitives/model_data.h"
#include "effect/primitives/render_instance_data.h"
#include "effect/primitives/vertex.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/data/load_data.h"
#include "effect_vulkan/pipeline/push_constants.h"
#include "effect_vulkan/rendering/draw_cmd.h"
#include "effect_vulkan/scene/scene_data.h"
#include "effect_vulkan/texture/sampler.h"
#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <fastgltf/types.hpp>
#include <print>
#include <vector>
#include <vulkan/vulkan_enums.hpp>

using namespace effect::api::vulkan;

LoadedNode
effect::api::vulkan::load_gltf_node(const Device& device, const Queue& queue,
                                    DataWriter& writer, GLTFAssetLoader& loader,
                                    SceneData& data, size_t node_idx) {
    auto& model_node = loader.nodes.at(node_idx);
    auto& model_mesh = loader.meshes.at(model_node.mesh_index.value());
    for (auto& model_primitive : model_mesh.primitives) {
        auto& model_material =
            loader.materials.at(model_primitive.material_index.value());
        auto& model_texture =
            loader.textures.at(model_material.texture_index.value());
        auto& model_image = loader.images.at(model_texture.image_index.value());
        auto& model_sampler =
            loader.samplers.at(model_texture.sampler_index.value());
        model_material.sampler_id = data.insert_sampler(device, model_sampler);
        model_material.texture_id =
            data.insert_texture(device, queue, writer, model_image,
                                model_material.sampler_id.value());
        model_primitive.material_id = data.insert_material(model_material);
    }

    auto mesh_id = data.insert_mesh(device, queue, writer, model_mesh);
    auto render_instance_data = std::vector<RenderInstanceData>{
        RenderInstanceData{model_node.transform}};

    for (auto i = 0; i < 4; ++i) {
        for (auto j = 0; j < 4; ++j) {
            std::print("{} ", model_node.transform[i][j]);
        }
        std::println("");
    }

    [[maybe_unused]]
    auto render_instance_block_id = data.insert_instances(
        device, queue, writer, render_instance_data, mesh_id, 0);
    auto loaded_node = LoadedNode{};
    std::vector<DrawCmd> draws{};
    auto& mesh = data.meshes.get(mesh_id).value().get();
    for (auto& surface : mesh.surfaces) {
        auto& material = data.materials.get(surface.material).value().get();
        draws.emplace_back(surface.index_count, 1, surface.index_offset,
                           surface.vertex_offset,
                           render_instance_block_id.index,
                           FragmentPushConstants{
                               static_cast<uint32_t>(material.texture.index),
                               static_cast<uint32_t>(material.sampler.index)});
    }

    std::println("Total vertices: {}", mesh.vertex_count);
    for (auto& draw : draws) {
        std::println("index count: {}, instance_count: {}, first_index: {}, "
                     "vertex_offset: {}, first_instance: {}",
                     draw.index_count, draw.instance_count, draw.first_index,
                     draw.vertex_offset, draw.first_instance);
    }

    loaded_node.draws = draws;
    loaded_node.mesh = mesh_id;
    return loaded_node;
}
