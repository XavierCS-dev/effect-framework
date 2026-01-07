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
#include <algorithm>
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

    auto render_instance_block_id = data.insert_instances(
        device, queue, writer, render_instance_data, mesh_id, 0);
    auto loaded_node = LoadedNode{};
    loaded_node.draws = {};
    loaded_node.mesh = mesh_id;
    loaded_node.instance_block = render_instance_block_id;
    loaded_node.regenerate_draws(data);
    return loaded_node;
}

void LoadedNode::regenerate_draws(SceneData& data) {
    draws.clear();
#ifndef NDEBUG
    assert(data.meshes().contains(mesh));
    assert(data.instances().contains(instance_block));
    auto& mesh_data = data.meshes().get(mesh).value().get();
    auto& render_instance = data.instances().get(instance_block).value().get();
#else
    auto& mesh_data = (*data.meshes.get(mesh)).get();
    auto& render_instance = (*data.instances.get(instance_block)).get();
#endif
    for (auto& surface : mesh_data.surfaces) {
#ifndef NDEBUG
        assert(data.materials().contains(surface.material));
        auto& material = data.materials().get(surface.material).value().get();
#else
        auto& material = (*data.materials.get(surface.material)).get();
#endif
#ifndef NDEBUG
        assert(data.textures().contains_texture(material.texture));
        assert(data.textures().contains_sampler(material.sampler));
#endif
        draws.emplace_back(surface.index_count, render_instance.count,
                           surface.index_offset, surface.vertex_offset,
                           render_instance.first_instance,
                           FragmentPushConstants{
                               static_cast<uint32_t>(material.texture.index),
                               static_cast<uint32_t>(material.sampler.index)});
    }
}
