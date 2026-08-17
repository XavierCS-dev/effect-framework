#include "effect_common/debug/logger.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/rendergraph/render_resource.hpp"
#include "effect_renderer/rendergraph/rendergraph.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include <algorithm>
#include <format>
#include <print>
#include <stack>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

using namespace effect::renderer;

void RenderGraph::add_pass(const GraphicsPass& pass) {
    m_graphics_passes.push_back(pass);
}

void RenderGraph::compile(vulkan::GPUResources& gpu_resources) {
    auto& _ = gpu_resources;

    // TODO: how do I represent the fact that some jobs can execute out of
    // order? The only thing I can think of is just simply just submitting
    // everything and letting GPU barriers do the job
}
