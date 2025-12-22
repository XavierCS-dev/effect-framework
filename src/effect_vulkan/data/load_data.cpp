#include "effect/debug/logger.h"
#include "effect/gltf/gltf_loader.h"
#include "effect/primitives/vertex.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/data/load_data.h"
#include "effect_vulkan/pipeline/push_constants.h"
#include "effect_vulkan/scene/scene_data.h"
#include "effect_vulkan/texture/sampler.h"
#include <cassert>
#include <cstddef>
#include <fastgltf/types.hpp>
#include <print>
#include <vector>
#include <vulkan/vulkan_enums.hpp>

using namespace effect::api::vulkan;

LoadedNode
effect::api::vulkan::load_gltf_node(const Device& device, const Queue& queue,
                                    DataWriter& writer, GLTFLoader& loader,
                                    SceneData& data, size_t node_idx) {
    /*
    auto loaded_node = LoadedNode{};
    auto vertices = std::vector<Vertex>{{{1.0, 1.0, 3.0}, {1.0, 1.0}},
                                        {{0.0, 1.0, 3.0}, {0.0, 1.0}},
                                        {{0.0, 0.0, 3.0}, {0.0, 0.0}},
                                        {{1.0, 0.0, 3.0}, {1.0, 0.0}}};
    auto indices = std::vector<uint32_t>{0, 1, 2, 0, 2, 3};

    writer.write_data<Vertex>(device, queue, vertices, data.vertex_buffer, 0);
    writer.write_data<uint32_t>(device, queue, indices, data.index_buffer, 0);
    auto sampler_info = SamplerInfo{};
    sampler_info.mag_filter = vk::Filter::eNearest;
    sampler_info.min_filter = vk::Filter::eNearest;

    auto sampler_id = data.textures.create_sampler(device, sampler_info);

    auto& image = loader.images.at(0);
    [[maybe_unused]]
    auto texure_id =
        data.textures.create_texture(device, queue, writer, image, sampler_id);

    loaded_node.draws.emplace_back(6, 1, 0, 0, 0, 0, 0);
    return loaded_node;
    */

    auto& node = loader.nodes.at(node_idx);
    auto& mesh_index = node.mesh_index.value();
    auto& mesh = loader.meshes.at(mesh_index);

    LoadedNode loaded_node{};

    uint32_t index_off{0};
    uint32_t vertex_off{0};

    for (auto& primitive : mesh.primitives) {
        auto& material_index = primitive.material_index.value();
        auto& material = loader.materials.at(material_index);
        auto& texture_index = material.texture_index.value();
        auto& texture = loader.textures.at(texture_index);
        auto& image_index = texture.image_index.value();
        auto& image = loader.images.at(image_index);
        auto& sampler_index = texture.sampler_index.value();
        auto& sampler = loader.samplers.at(sampler_index);
        auto sampler_info = SamplerInfo{};
        switch (sampler.mag_filter) {
        case fastgltf::Filter::Linear:
            sampler_info.mag_filter = vk::Filter::eLinear;
            break;
        default:
            sampler_info.mag_filter = vk::Filter::eNearest;
            break;
        }
        switch (sampler.min_filter) {
        case fastgltf::Filter::Linear:
            sampler_info.min_filter = vk::Filter::eLinear;
            break;
        default:
            sampler_info.min_filter = vk::Filter::eNearest;
            break;
        }
        // TODO: Sampler bug potentially, they all have the same index, good but
        // the code shouldn't know they share a sampler
        auto sampler_id = data.textures.create_sampler(device, sampler_info);
        loaded_node.samplers.push_back(sampler_id);
        auto texture_id = data.textures.create_texture(device, queue, writer,
                                                       image, sampler_id);
        loaded_node.textures.push_back(texture_id);
        auto index_count = primitive.indices.size();
        auto instance_count = 1;
        auto first_index = index_off;
        auto vertex_offset = vertex_off;
        auto first_instance = 0;
        auto texturing_ids =
            FragmentPushConstants{static_cast<uint32_t>(texture_id.index),
                                  static_cast<uint32_t>(sampler_id.index)};
        auto texture_idx = texture_id.index;
        auto sampler_idx = sampler_id.index;
        loaded_node.draws.emplace_back(index_count, instance_count, first_index,
                                       vertex_offset, first_instance,
                                       texturing_ids);
        std::vector<Vertex> vertices{};
        for (auto& vertex : primitive.vertices) {
            vertices.emplace_back(vertex.position, vertex.uv);
        }
        auto indices = primitive.indices;
        for (auto& index : indices) {
            index += vertex_offset;
        }
        writer.write_data<Vertex>(device, queue, vertices, data.vertex_buffer,
                                  data.vertex_buffer.end());
        writer.write_data<uint32_t>(device, queue, indices, data.index_buffer,
                                    data.index_buffer.end());
        index_off += primitive.indices.size();
        vertex_off += primitive.vertices.size();
        std::print("Vertices: ");
        for (auto& vertex : primitive.vertices) {
            std::print("x: {} y: {} z: {} || ", vertex.position.x,
                       vertex.position.y, vertex.position.z);
        }
        std::println("");
        std::print("Indices: ");
        for (auto& index : primitive.indices) {
            std::print("{}", index);
        }
        std::println("");
    }
    std::println("Vbuffer end: {} Ibuffer end: {}",
                 data.vertex_buffer.end() / sizeof(Vertex),
                 data.index_buffer.end() / sizeof(uint32_t));
    return loaded_node;
}
