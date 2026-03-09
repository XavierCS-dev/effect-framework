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
#include <vector>

using namespace effect::engine;

std::vector<effect::renderer::DrawCmd> effect::engine::create_entity_draws(
    World& ecs_world, renderer::Renderer& renderer,
    std::vector<renderer::RenderInstanceData>& empty_out) {
#ifndef NDEBUG
    effect::verify(empty_out.empty(), std::source_location::current(),
                   "Got non-empty instance data vector");
#endif
    std::vector<renderer::DrawCmd> draw_cmds{};
    auto& renderables = ecs_world.query_renderable();
    std::unordered_map<EfeMeshID, std::vector<renderer::RenderInstanceData>>
        mesh_bucket{};
    for (auto* archetype : renderables) {
        auto transforms =
            archetype->component_data.get_component(EFE_ECS_COMP_ID_TRANSFORM);
        auto* transform_data =
            static_cast<EfeECSTransformComp*>(transforms.data);
        auto meshes =
            archetype->component_data.get_component(EFE_ECS_COMP_ID_MESH);
        auto* mesh_ids = static_cast<EfeECSMeshComp*>(meshes.data);
        for (size_t i = 0; i < archetype->component_data.length(); ++i) {
            if (!mesh_bucket.contains(mesh_ids[i].mesh)) {
                mesh_bucket.insert({mesh_ids[i].mesh, {}});
            }
            mesh_bucket[mesh_ids[i].mesh].push_back(
                {.transformation =
                     glm::make_mat4(&transform_data[i].transform[0][0])});
        }
    }

    // Now for each bucket, copy instance data into empty out, and create the
    // draw cmds
    for (auto& bucket : mesh_bucket) {
        auto& instances = bucket.second;
        auto begin = empty_out.size();
        auto instance_count = instances.size();
        empty_out.append_range(instances);
        auto& mesh = renderer.get_mesh(bucket.first);
        for (auto& primtive : mesh.surfaces) {
            auto& material = renderer.get_material(primtive.material);
            std::println("Index count: {}, Instance count: {}",
                         primtive.index_count, instance_count);
            draw_cmds.emplace_back(
                primtive.index_count, instance_count, primtive.index_offset,
                mesh.vertex_offset, begin,
                renderer::FragmentPushConstants{material.texture.index,
                                                material.sampler.index});
        }
    }
    return draw_cmds;
}
