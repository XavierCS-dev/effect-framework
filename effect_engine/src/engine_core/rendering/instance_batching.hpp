#ifndef EFFECT_ENGINE_INSTANCE_BATCHING_HPP
#define EFFECT_ENGINE_INSTANCE_BATCHING_HPP

#include "effect_renderer/primitives/draw_cmd.hpp"
#include "effect_renderer/primitives/render_instance_data.hpp"
#include "effect_renderer/renderer/renderer.hpp"
#include "engine_ecs/world.hpp"
namespace effect::engine {

/// TODO: Optimise....
/// Empty out is expected to be empty
/// Transform components are assumed to be column major
std::vector<renderer::DrawCmd>
create_entity_draws(World& ecs_world, renderer::Renderer& renderer,
                    std::vector<renderer::RenderInstanceData>& empty_out);
} // namespace effect::engine

#endif
