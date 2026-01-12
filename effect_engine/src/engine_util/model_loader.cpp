#include "effect_renderer/primitives/model_data.hpp"
#include "effect_renderer/primitives/render_instance_data.hpp"
#include "effect_renderer/primitives/render_node.hpp"
#include "effect_renderer/renderer/renderer.hpp"
#include "effect_renderer/scene_data/scene_data.hpp"
#include "engine_util/gltf/gltf_loader.hpp"
#include <engine_util/model_loader.hpp>

using namespace effect::engine;

effect::renderer::RenderNode
effect::engine::load_model(renderer::Renderer& renderer,
                           renderer::SceneData& scene_data,
                           std::filesystem::path path, uint64_t current_frame) {
    // Only good for loading models with one node
    auto loader = GLTFAssetLoader{path};
    auto render_node = renderer::RenderNode{};
    auto& model_node = loader.nodes.at(0);
    auto& model_mesh = loader.meshes[model_node.mesh_index.value()];
    auto combined_mesh = renderer::CombinedMesh{};
    combined_mesh.name = model_mesh.name;
    combined_mesh.primitives = {};
    for (auto& model_primitive : model_mesh.primitives) {
        renderer::CombinedPrimitive combined_primitive{};
        combined_primitive.indices = std::move(model_primitive.indices);
        for (auto& model_vertex : model_primitive.vertices) {
            combined_primitive.vertices.emplace_back(model_vertex.position,
                                                     model_vertex.uv);
        }
        auto& model_material =
            loader.materials[model_primitive.material_index.value()];
        renderer::CombinedMaterial combined_material{};
        combined_material.name = model_material.name;
        combined_material.metallic = model_material.metallic;
        combined_material.roughness = model_material.roughness;
        auto& model_texture =
            loader.textures[model_material.texture_index.value()];
        auto& model_sampler =
            loader.samplers[model_texture.sampler_index.value()];
        auto sampler_id = scene_data.insert_sampler(
            renderer.device(),
            renderer::CombinedSampler{.mag_filter = model_sampler.mag_filter,
                                      .min_filter = model_sampler.min_filter});
        auto& model_image = loader.images[model_texture.image_index.value()];
        auto combined_image = renderer::CombinedImage{.name = model_image.name,
                                                      .data = model_image.data};
        auto texture_id = scene_data.insert_texture(
            renderer.device(), renderer.queue(), renderer.data_writer(),
            combined_image, sampler_id);
        combined_material.sampler = sampler_id;
        combined_material.texture = texture_id;
        auto material_id = scene_data.insert_material(combined_material);
        combined_primitive.material = material_id;
        combined_mesh.primitives.push_back(combined_primitive);
    }
    auto mesh_id =
        scene_data.insert_mesh(renderer.device(), renderer.queue(),
                               renderer.data_writer(), combined_mesh);
    std::vector<renderer::RenderInstanceData> model_instance_data = {
        {model_node.transform}};
    auto instance_id = scene_data.insert_instances(
        renderer.device(), renderer.queue(), renderer.data_writer(),
        model_instance_data, mesh_id, current_frame);
    render_node.instance_block = instance_id;
    render_node.mesh = mesh_id;
    // TODO: This becomes problematic when transfers are no longer instant
    loader.destroy();
    return render_node;
}
