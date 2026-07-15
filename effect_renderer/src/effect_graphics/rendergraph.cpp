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

void RenderGraph::add_pass(const RenderPass& pass) {
    if (auto [_, inserted] = m_passes.insert({std::string(pass.name), pass});
        !inserted) {
        effect::log_err(std::format("{} pass already exists!", pass.name),
                        std::source_location::current(), true);
    } else {
        for (auto& output : pass.outputs) {
            if (auto [_, inserted] = m_resource_producers.insert(
                    {std::string(output.name), std::string(pass.name)});
                !inserted) {
                effect::log_err(
                    std::format("{} resource already output by another pass!",
                                output.name),
                    std::source_location::current(), true);
            }
        }
    }
}

void RenderGraph::compile(vulkan::RenderData& render_data) {

    // TODO: Optimise by reducing copies of strings etc
    auto& _ = render_data;

    // TODO: Steps
    // NOTE: The key is to minimise copies and number of nested loops. But we
    // also want this to be convenient...
    // STEP 0: Validate that all resources have been declared (catch typos)
    //
    // STEP 1: Create graph based on input /
    // output dependencies
    //
    // Step 2:
    // Flatten graph based on the dependencies

    // First, must assemble a directed acylical graph based on resource
    // dependencies (inputs and outputs). Next, traverse the draph (with cycle
    // detection to get final order)
    //
    // Problem, what happens if two passes depend on the same resource? This is
    // an issue because one pass may transform the resource to have a different
    // name, how do we know that transfer is occuring? You could say if the
    // resource in the output is not in the output, the resource must have been
    // transformed. But what if there are two inputs and one has been
    // transformed but the other hasn't, how do we know which one was
    // transformed? Read/write specifications!
    //
    // Pipelines and samplers are assumped to be always read only, therefore
    // they don't need to be considered
    //
    // Another thing, when creating a renderpass, user specifies inputs and
    // outputs only via their name, this is problematic as it tells us nothing
    // about the type which we need to know, therefore, resource type enum is
    // needed
    //
    // Samplers will be bound for the user
}
