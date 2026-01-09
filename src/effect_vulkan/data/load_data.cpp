#include "effect_renderer/primitives/render_instance_data.hpp"
#include "effect_renderer/primitives/render_node.hpp"
#include "effect_vulkan/data/load_data.h"
#include "effect_vulkan/scene/scene_data.h"
#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <effect_renderer/gltf/gltf_loader.hpp>
#include <fastgltf/types.hpp>
#include <vector>
#include <vulkan/vulkan_enums.hpp>

using namespace effect::api::vulkan;

effect::renderer::RenderNode effect::api::vulkan::load_gltf_node(
    const Device& device, const Queue& queue, DataWriter& writer,
    renderer::GLTFAssetLoader& loader, SceneData& data, size_t node_idx) {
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
    auto render_instance_data = std::vector<renderer::RenderInstanceData>{
        renderer::RenderInstanceData{model_node.transform}};

    auto render_instance_block_id = data.insert_instances(
        device, queue, writer, render_instance_data, mesh_id, 0);
    auto loaded_node = renderer::RenderNode{};
    loaded_node.draws = {};
    loaded_node.mesh = mesh_id;
    loaded_node.instance_block = render_instance_block_id;
    return loaded_node;
}
