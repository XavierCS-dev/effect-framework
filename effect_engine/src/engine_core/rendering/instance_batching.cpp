#include "effect_common/debug/debug.hpp"
#include "effect_engine/ecs/builtin_component_ids.h"
#include "effect_engine/ecs/render_components.h"
#include "effect_renderer/common.h"
#include "effect_renderer/primitives/draw_cmd.hpp"
#include "effect_renderer/primitives/render_instance_data.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "instance_batching.hpp"
#include <cassert>
#include <glm/gtc/type_ptr.hpp>
#include <print>
#include <unordered_map>
#include <vector>

using namespace effect::engine;

/*
void effect::engine::create_entity_draws(
    World& ecs_world, renderer::Renderer& renderer,
    std::vector<renderer::RenderInstanceData>& empty_out,
    std::vector<renderer::DrawCmd>& draws_out,
    std::unordered_map<EfeMeshID, std::vector<renderer::RenderInstanceData>>&
        mesh_buckets) {
#ifndef NDEBUG
    effect::verify(empty_out.empty(), std::source_location::current(),
                   "Got non-empty instance data vector");
#endif
    auto& renderables = ecs_world.query_renderable();
    for (auto* archetype : renderables) {
        auto transforms =
            archetype->component_data.get_component(EFE_ECS_COMP_ID_TRANSFORM);
        auto* transform_data =
            static_cast<EfeEcsCompTransform*>(transforms.data);
        auto meshes =
            archetype->component_data.get_component(EFE_ECS_COMP_ID_MESH);
        auto* mesh_ids = static_cast<EfeEcsCompMesh*>(meshes.data);
        for (size_t i = 0; i < archetype->component_data.length(); ++i) {
            if (!mesh_buckets.contains(mesh_ids[i].mesh)) {
                mesh_buckets.insert({mesh_ids[i].mesh, {}});
            }
            mesh_buckets[mesh_ids[i].mesh].push_back(
                {.transformation =
                     glm::make_mat4(&transform_data[i].transform[0][0])});
        }
    }

    for (auto& bucket : mesh_buckets) {
        auto& instances = bucket.second;
        auto instance_offset = empty_out.size();
        auto instance_count = instances.size();
        empty_out.append_range(instances);
        auto& mesh = renderer.get_mesh(bucket.first);
        for (auto& primitive : mesh.surfaces) {
            auto& material = renderer.get_material(primitive.material);
            draws_out.emplace_back(
                primitive.index_count, instance_count, primitive.index_offset,
                primitive.vertex_offset, instance_offset,
                renderer::FragmentPushConstants{material.texture.index,
                                                material.sampler.index});
        }
    }
}
*/
