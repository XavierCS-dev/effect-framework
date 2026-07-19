#include "effect_common/debug/logger.hpp"
#include "effect_renderer/rendergraph/rendergraph.hpp"
#include "effect_vulkan/data/render_data.hpp"
#include <algorithm>
#include <format>
#include <print>
#include <stack>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

using namespace effect::renderer;

void RenderGraph::add_resource(std::string_view resource) {
    if (auto [_, inserted] = m_resources.insert(std::string(resource));
        !inserted) {
        effect::log_err(std::format("{} resource already exists!", resource),
                        std::source_location::current(), true);
    }
}

void RenderGraph::add_pass(const GraphicsPass& pass) {
    m_graphics_passes.push_back(pass);
}

void RenderGraph::compile(vulkan::RenderData& render_data) {
    auto& _ = render_data;

    // TODO: how do I represent the fact that some jobs can execute out of
    // order? The only thing I can think of is just simply just submitting
    // everything and letting GPU barriers do the job
}
